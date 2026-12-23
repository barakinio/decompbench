import re


def extract_code(text: str) -> tuple[str | None, dict]:
    """Extract the reconstructed C source from a model response."""
    if not text:
        return None, {"strategy": "empty", "fences": 0}
    fence_re = re.compile(r"```[ \t]*([A-Za-z0-9_+.-]*)[ \t]*\r?\n(.*?)(?:```|$)", re.S)
    blocks = [(m.group(1).strip().lower(), m.group(2)) for m in fence_re.finditer(text)]
    if blocks:
        c_blocks = [b for lang, b in blocks if lang in ("c", "c11", "h")]
        if c_blocks:
            code = max(c_blocks, key=len)
            return code.strip() + "\n", {"strategy": "fenced_c", "fences": len(blocks)}
        code = max((b for _, b in blocks), key=len)
        return code.strip() + "\n", {"strategy": "fenced_untagged", "fences": len(blocks)}
    # No fences: accept only if it looks like C source
    if re.search(r"(?m)^\s*#\s*include\b", text) or re.search(r"\bint\s+main\s*\(", text):
        return text.strip() + "\n", {"strategy": "raw_c_like", "fences": 0}
    return None, {"strategy": "no_code", "fences": 0}
