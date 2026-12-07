#!/usr/bin/env python3
"""AI rewrite track: ask a model to turn decompiled functions back into the developer's C.

Conditions
  oneshot    decompiled function only, one call
  feedback   oneshot, then up to N rounds of the project compiler's errors (never test results)

The model never sees the original source or the tests. Every request, reply, token count,
latency and refusal is logged, so a run can be audited and repeated.

Providers (API keys come from environment variables only; never pass them as arguments):
  anthropic:<model>   ANTHROPIC_API_KEY
  openai:<model>      OPENAI_API_KEY
  google:<model>      GEMINI_API_KEY
  mock:decompiler     returns the decompiler output unchanged (harness test, no network)

Usage:
  refine.py <opt> <funcmap.json> <decompiled.json> <provider:model> <condition>
            [--rounds 3] [--only a,b] [--limit N] [--jobs 2]
Writes work/refine-<tag>-<opt>.json (candidates) and logs/refine-<tag>-<opt>.jsonl
"""
import argparse
import json
import os
import re
import time
import urllib.error
import urllib.request
from concurrent.futures import ThreadPoolExecutor

import swap_eval

ROOT = swap_eval.ROOT
PROMPT_VERSION = "v1"
SYSTEM = (
    "You are an expert reverse engineer. You are given one C function produced by a "
    "decompiler from an optimised x86-64 binary of a C library. Rewrite it as the C source "
    "the original developer most likely wrote: the same behaviour, natural types, meaningful "
    "names, and idiomatic control flow without gotos or redundant casts where possible. "
    "Keep the function's name exactly as given. The function will be compiled inside the "
    "library's own source file, which already includes the library's headers, so use the "
    "library's real types and helpers where you can infer them. Reply with the function "
    "only, in a single ```c code block, with no explanation."
)


def user_prompt(name, decompiled):
    return f"Function name: {name}\n\nDecompiled code:\n```c\n{decompiled}\n```"


def feedback_prompt(errors):
    return ("That version does not compile in the project. Compiler output:\n```\n"
            f"{errors[-3000:]}\n```\nFix it. Reply with the whole function only, in one "
            "```c code block.")


def extract_code(text):
    blocks = re.findall(r"```(?:c|C)?\s*\n(.*?)```", text or "", flags=re.S)
    return max(blocks, key=len).strip() if blocks else None


def _post(url, headers, body, timeout=600):
    req = urllib.request.Request(url, data=json.dumps(body).encode(),
                                 headers={"content-type": "application/json", **headers})
    for attempt in range(4):
        try:
            with urllib.request.urlopen(req, timeout=timeout) as r:
                return json.loads(r.read())
        except urllib.error.HTTPError as e:
            if e.code in (429, 500, 502, 503, 529) and attempt < 3:
                time.sleep(10 * (attempt + 1))
                continue
            raise RuntimeError(f"HTTP {e.code}: {e.read()[:500]!r}") from None


def call(provider, model, messages):
    """Return (text, input_tokens, output_tokens, stop_reason)."""
    text, u, stop = call_usage(provider, model, messages)
    return text, u["input"], u["output"], stop


def call_usage(provider, model, messages):
    """Return (text, usage, stop_reason). usage: input and output tokens, plus cache reads
    and writes and reasoning tokens where the provider reports them (None otherwise)."""
    text, raw, stop = _call(provider, model, messages)
    u = {"input": None, "output": None, "cache_read": None, "cache_write": None,
         "reasoning": None}
    if provider == "anthropic":
        u.update(input=raw.get("input_tokens"), output=raw.get("output_tokens"),
                 cache_read=raw.get("cache_read_input_tokens"),
                 cache_write=raw.get("cache_creation_input_tokens"))
    elif provider == "openai":
        u.update(input=raw.get("input_tokens"), output=raw.get("output_tokens"),
                 cache_read=(raw.get("input_tokens_details") or {}).get("cached_tokens"),
                 reasoning=(raw.get("output_tokens_details") or {}).get("reasoning_tokens"))
    elif provider == "google":
        u.update(input=raw.get("promptTokenCount"), output=raw.get("candidatesTokenCount"),
                 cache_read=raw.get("cachedContentTokenCount"),
                 reasoning=raw.get("thoughtsTokenCount"))
    else:
        u.update(input=raw.get("input"), output=raw.get("output"))
    return text, u, stop


def _call(provider, model, messages):
    """Return (text, the provider's raw usage record, stop_reason)."""
    if provider == "anthropic":
        r = _post("https://api.anthropic.com/v1/messages",
                  {"x-api-key": os.environ["ANTHROPIC_API_KEY"],
                   "anthropic-version": "2023-06-01"},
                  {"model": model, "max_tokens": 16000, "system": SYSTEM,
                   "messages": messages})
        text = "".join(b.get("text", "") for b in r.get("content", []))
        return text, r.get("usage", {}), r.get("stop_reason")
    if provider == "openai":
        r = _post("https://api.openai.com/v1/responses",
                  {"authorization": "Bearer " + os.environ["OPENAI_API_KEY"]},
                  {"model": model, "instructions": SYSTEM,
                   "input": [{"role": m["role"], "content": m["content"]} for m in messages]})
        text = "".join(c.get("text", "") for o in r.get("output", [])
                       for c in o.get("content", []) or [] if c.get("type") == "output_text")
        return text, r.get("usage", {}), r.get("status")
    if provider == "google":
        url = (f"https://generativelanguage.googleapis.com/v1beta/models/{model}"
               f":generateContent?key={os.environ['GEMINI_API_KEY']}")
        contents = [{"role": "model" if m["role"] == "assistant" else "user",
                     "parts": [{"text": m["content"]}]} for m in messages]
        r = _post(url, {}, {"systemInstruction": {"parts": [{"text": SYSTEM}]},
                            "contents": contents})
        cand = (r.get("candidates") or [{}])[0]
        text = "".join(p.get("text", "") for p in cand.get("content", {}).get("parts", []))
        return text, r.get("usageMetadata", {}), cand.get("finishReason")
    if provider == "mock":
        last = messages[-1]["content"]
        code = re.findall(r"```c\n(.*?)```", messages[0]["content"], flags=re.S)[0]
        return f"```c\n{code}```", {"input": len(last) // 4, "output": len(code) // 4}, "mock"
    raise ValueError(f"unknown provider {provider}")


def compile_errors(opt, rec, code):
    """Compile and link the candidate inside the project; return None if it builds."""
    res = swap_eval.evaluate_build_only(opt, rec, code)
    return None if res["links"] else (res["error"] or "unknown build error")


def refine_one(args, rec, decompiled, log):
    provider, model = args.model.split(":", 1)
    messages = [{"role": "user", "content": user_prompt(rec["name"], decompiled)}]
    out = {"code": None, "rounds": 0, "input_tokens": 0, "output_tokens": 0,
           "seconds": 0.0, "error": None, "compiles": None}
    rounds = 1 + (args.rounds if args.condition == "feedback" else 0)
    for i in range(rounds):
        t0 = time.time()
        try:
            text, tin, tout, stop = call(provider, model, messages)
        except Exception as e:  # keep going; the failure is part of the result
            out["error"] = f"{type(e).__name__}: {e}"[:500]
            break
        dt = time.time() - t0
        out["rounds"] = i + 1
        out["input_tokens"] += tin or 0
        out["output_tokens"] += tout or 0
        out["seconds"] = round(out["seconds"] + dt, 2)
        code = extract_code(text)
        log.write(json.dumps({"name": rec["name"], "round": i + 1, "model": args.model,
                              "prompt_version": PROMPT_VERSION, "stop": stop,
                              "messages": messages, "reply": text, "seconds": round(dt, 2),
                              "input_tokens": tin, "output_tokens": tout}) + "\n")
        log.flush()
        if code is None:
            out["error"] = f"no code block in reply (stop reason: {stop})"
            break
        out["code"] = code
        if args.condition != "feedback":
            break
        errs = compile_errors(args.opt, rec, code)
        out["compiles"] = errs is None
        if errs is None:
            break
        messages += [{"role": "assistant", "content": text},
                     {"role": "user", "content": feedback_prompt(errs)}]
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("opt")
    ap.add_argument("funcmap")
    ap.add_argument("decompiled")
    ap.add_argument("model")
    ap.add_argument("condition", choices=["oneshot", "feedback"])
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--only")
    ap.add_argument("--limit", type=int)
    ap.add_argument("--jobs", type=int, default=2)
    args = ap.parse_args()
    dec = json.load(open(args.decompiled))
    recs = [r for r in json.load(open(args.funcmap))
            if r["in_binary"] and (dec.get(r["name"]) or {}).get("code")]
    if args.only:
        keep = set(args.only.split(","))
        recs = [r for r in recs if r["name"] in keep]
    if args.limit:
        recs = recs[:args.limit]
    tag = re.sub(r"[^A-Za-z0-9._-]+", "_", f"{args.model}-{args.condition}")
    os.makedirs(os.path.join(ROOT, "logs"), exist_ok=True)
    log = open(os.path.join(ROOT, "logs", f"refine-{tag}-{args.opt}.jsonl"), "w")
    with ThreadPoolExecutor(args.jobs) as ex:
        res = list(ex.map(lambda r: refine_one(args, r, dec[r["name"]]["code"], log), recs))
    out = {r["name"]: x for r, x in zip(recs, res)}
    path = os.path.join(ROOT, "work", f"refine-{tag}-{args.opt}.json")
    json.dump(out, open(path, "w"), indent=1)
    got = sum(1 for x in out.values() if x["code"])
    tin = sum(x["input_tokens"] for x in out.values())
    tout = sum(x["output_tokens"] for x in out.values())
    print(f"{tag} {args.opt}: {got}/{len(out)} functions returned code | "
          f"{tin} input tokens, {tout} output tokens | wrote {path}")


if __name__ == "__main__":
    main()
