"""Optional single-request adapter. Explicit --send is required for network access."""
import argparse
import json
import os
import sys
from urllib.parse import urlsplit
from urllib.request import build_opener, HTTPRedirectHandler, Request
from urllib.error import HTTPError

import providers


class NoRedirect(HTTPRedirectHandler):
    def redirect_request(self, *args, **kwargs):
        return None


def payload(provider, base, model, prompt):
    messages = [{"role": "system", "content": ""}, {"role": "user", "content": prompt}]
    url, body = providers.request(provider, base, model, messages, 16384, None)
    # The frozen agent task includes the instructions in the prompt itself.
    if provider == "openai":
        body["messages"] = messages[1:]
    elif provider == "anthropic":
        del body["system"]
    else:
        del body["systemInstruction"]
    return url, body


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("provider", choices=("gemini", "anthropic", "openai"))
    parser.add_argument("model")
    parser.add_argument("--base-url", help="Required for OpenAI-compatible endpoints. Include /v1.")
    actions = parser.add_mutually_exclusive_group(required=True)
    actions.add_argument("--send", action="store_true")
    actions.add_argument("--preview", action="store_true")
    args = parser.parse_args()
    if (args.provider == "openai") != bool(args.base_url):
        parser.error("Specify --base-url only for the openai adapter, where it is required")
    base = args.base_url or providers.BASE_URLS[args.provider]
    parsed = urlsplit(base)
    if (not parsed.hostname or parsed.username or parsed.password or parsed.query or parsed.fragment
            or not (parsed.scheme == "https" or
                    (parsed.scheme == "http" and parsed.hostname in ("127.0.0.1", "localhost", "::1")))):
        parser.error("Use HTTPS or local HTTP without URL credentials, query or fragment")
    prompt = sys.stdin.buffer.read().decode("utf-8")
    if not prompt:
        parser.error("Expected a frozen prompt on stdin")
    url, body = payload(args.provider, base, args.model, prompt)
    if args.preview:
        print(json.dumps({"url": url, "body": body}, indent=2))
        return
    key_name = {"gemini": "GEMINI_API_KEY", "anthropic": "ANTHROPIC_API_KEY",
                "openai": "DECOMPBENCH_API_KEY"}[args.provider]
    key = os.environ.get(key_name)
    if not key and args.provider != "openai":
        parser.error(f"Set {key_name} in the environment")
    request = Request(url, data=json.dumps(body).encode(), headers=providers.headers(args.provider, key))
    try:
        with build_opener(NoRedirect()).open(request, timeout=1700) as response:
            answer = providers.parse(args.provider, json.load(response))
    except HTTPError as error:
        raise SystemExit(f"HTTP {error.code} from {parsed.hostname}") from None
    print(json.dumps(dict(model=answer.model, finish=answer.finish, usage=answer.usage)), file=sys.stderr)
    sys.stdout.buffer.write(answer.text.encode("utf-8"))


if __name__ == "__main__":
    main()
