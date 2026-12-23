"""Translate the same two benchmark messages to native, single-turn API requests."""
from __future__ import annotations

from dataclasses import dataclass
from urllib.parse import quote

BASE_URLS = {
    "openai": "http://localhost:8000/v1",
    "anthropic": "https://api.anthropic.com/v1",
    "gemini": "https://generativelanguage.googleapis.com/v1beta",
}
KEY_NAMES = {
    "openai": ("DECOMPBENCH_API_KEY", "OPENAI_API_KEY"),
    "anthropic": ("ANTHROPIC_API_KEY",),
    "gemini": ("GEMINI_API_KEY", "GOOGLE_API_KEY"),
}


def headers(provider, key):
    h = {"Content-Type": "application/json"}
    if provider == "anthropic":
        h.update({"anthropic-version": "2023-06-01", "x-api-key": key})
    elif provider == "gemini":
        h["x-goog-api-key"] = key
    elif key:
        h["Authorization"] = f"Bearer {key}"
    return h


def request(provider, base_url, model, messages, max_tokens, temperature):
    base = base_url.rstrip("/")
    system, user = messages
    if (system["role"], user["role"]) != ("system", "user"):
        raise ValueError("expected one system message and one user message")
    sampling = {} if temperature is None else {"temperature": temperature}
    if provider == "anthropic":
        return base + "/messages", {
            "model": model, "system": system["content"], "messages": [user],
            "max_tokens": max_tokens, **sampling,
        }
    if provider == "gemini":
        model_id = quote(model.removeprefix("models/"), safe="")
        return f"{base}/models/{model_id}:generateContent", {
            "systemInstruction": {"parts": [{"text": system["content"]}]},
            "contents": [{"role": "user", "parts": [{"text": user["content"]}]}],
            "generationConfig": {"maxOutputTokens": max_tokens, **sampling},
        }
    if provider != "openai":
        raise ValueError(f"unknown provider: {provider}")
    return base + "/chat/completions", {
        "model": model, "messages": messages, "max_tokens": max_tokens,
        "n": 1, "stream": False, **sampling,
    }


@dataclass
class Response:
    text: str
    finish: str | None
    usage: dict
    model: str | None
    id: str | None


def parse(provider, data):
    """Extract only final text."""
    if provider == "anthropic":
        text = "".join(b["text"] for b in data["content"] if b["type"] == "text")
        counts = data.get("usage") or {}
        usage = {"prompt_tokens": counts.get("input_tokens"),
                 "completion_tokens": counts.get("output_tokens")}
        return Response(text, data.get("stop_reason"), usage, data.get("model"), data.get("id"))
    if provider == "gemini":
        candidates = data.get("candidates") or []
        if not candidates and not data.get("promptFeedback"):
            raise ValueError("missing Gemini candidates and prompt feedback")
        candidate = candidates[0] if candidates else {}
        parts = (candidate.get("content") or {}).get("parts", [])
        text = "".join(p.get("text", "") for p in parts if not p.get("thought"))
        counts = data.get("usageMetadata") or {}
        usage = {"prompt_tokens": counts.get("promptTokenCount"),
                 "completion_tokens": counts.get("candidatesTokenCount"),
                 "reasoning_tokens": counts.get("thoughtsTokenCount"),
                 "total_tokens": counts.get("totalTokenCount")}
        finish = candidate.get("finishReason") or (data.get("promptFeedback") or {}).get("blockReason")
        return Response(text, finish, usage, data.get("modelVersion"), data.get("responseId"))
    choice = data["choices"][0]
    text = choice["message"].get("content") or ""
    if isinstance(text, list):
        text = "".join(p.get("text", "") if isinstance(p, dict) else str(p) for p in text)
    return Response(text, choice.get("finish_reason"), data.get("usage") or {},
                    data.get("model"), data.get("id"))
