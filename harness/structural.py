#!/usr/bin/env python3
"""Structural similarity (L5) between ground-truth C sources and a reconstruction.

  py -3.13 harness/structural.py --prog p00_calib --candidate path/to/candidate.c

The v1 scorer is structure.py applied to normalized source. See normalize.py.
`raw` skips the normalization. The `legacy` diagnostic combines four continuous components (all in [0, 1]):

  ast_similarity   0.40  per-function normalized AST node-type sequence and
                         normalized token sequence similarity (difflib ratio,
                         autojunk disabled), aligned greedily by similarity and
                         weighted symmetrically by sequence length.
  cfg_similarity   0.20  per-function control-flow features derived from the AST
                         (basic blocks + branch/loop/return edge-kind counts),
                         compared on the AST-aligned function pairs.
  identifier_f1    0.20  0.6 * declared-identifier set F1 + 0.4 * function-name
                         match among semantically aligned functions.
  type_accuracy    0.20  0.75 * function signature (return/parameter coarse type)
                         score on aligned pairs + 0.25 * declared-type histogram
                         distribution similarity.

The comparison is order-insensitive at the function level (functions are
aligned between ground truth and candidate) and independent of file splits.
Comments are ignored; literal values are kept (normalized numerically for
integers so 0x10 == 16).
"""
from __future__ import annotations

import argparse
import difflib
import heapq
import json
import re
import sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

import tree_sitter
import tree_sitter_c

ROOT = Path(__file__).resolve().parent.parent
_LANG = tree_sitter.Language(tree_sitter_c.language())
_PARSER = tree_sitter.Parser(_LANG)

L5_WEIGHTS = {"ast": 0.40, "cfg": 0.20, "identifier": 0.20, "type": 0.20}

INT_TYPES = {
    "int", "short", "long", "signed", "unsigned", "size_t", "ssize_t",
    "ptrdiff_t", "intptr_t", "uintptr_t", "intmax_t", "uintmax_t",
    "int8_t", "uint8_t", "int16_t", "uint16_t", "int32_t", "uint32_t",
    "int64_t", "uint64_t", "DWORD", "WORD", "BOOL", "UINT", "INT",
    "LONG", "ULONG", "SIZE_T", "QWORD", "DWORD64", "DWORD32", "LONG64",
    "ULONGLONG", "LONGLONG", "ULONG_PTR", "LONG_PTR", "DWORD_PTR", "INT_PTR",
    "UINT_PTR", "ATOM", "WPARAM", "LPARAM", "LRESULT", "NTSTATUS",
}
CHAR_TYPES = {"char", "BYTE", "CHAR", "UCHAR", "WCHAR", "int8_t", "uint8_t"}
FLOAT_TYPES = {"float", "double", "__int128", "LONG_DOUBLE", "long double"}
PTR_TYPES = {
    "HANDLE", "LPVOID", "PVOID", "LPSTR", "LPCSTR", "LPWSTR", "LPCWSTR",
    "HMODULE", "HINSTANCE", "FARPROC", "LPLPVOID", "LPHANDLE", "HWND",
    "HDC", "HBRUSH", "HPEN", "HFONT", "HICON", "HCURSOR", "HMENU",
}
QUALIFIERS = {
    "const", "volatile", "restrict", "__restrict", "static", "extern",
    "register", "inline", "__inline", "__forceinline", "auto", "_Noreturn",
    "thread_local", "_Thread_local", "__cdecl", "__stdcall", "__fastcall",
    "__vectorcall", "WINAPI", "APIENTRY", "CALLBACK",
}

NUM_RE = re.compile(r"^(0[xX][0-9a-fA-F]+|0[bB][01]+|0[0-7]*|[1-9][0-9]*|0)([uUlL]*)$")


def _text(node) -> str:
    return node.text.decode("utf-8", "replace")


def _field_children(node, name: str):
    out = []
    for i, c in enumerate(node.children):
        if node.field_name_for_child(i) == name:
            out.append(c)
    return out


def _walk(node):
    """Iterative pre-order traversal."""
    stack = [node]
    while stack:
        n = stack.pop()
        yield n
        ch = n.children
        if ch:
            stack.extend(reversed(ch))


def _first_descendant(node, types):
    for n in _walk(node):
        if n.type in types:
            return n
    return None


def canon_number(raw: str) -> str:
    s = raw.strip()
    m = NUM_RE.match(s)
    if m:
        body = m.group(1)
        try:
            if body.lower().startswith("0x"):
                v = int(body, 16)
            elif body.lower().startswith("0b"):
                v = int(body, 2)
            elif body.startswith("0") and len(body) > 1:
                v = int(body, 8)
            else:
                v = int(body, 10)
            return f"N:{v}"
        except ValueError:
            return "N:" + s.lower()
    try:
        v = float(s.rstrip("fFlL"))
        return f"F:{v!r}"
    except ValueError:
        return "NUM:" + s


def strip_qualifiers(type_text: str) -> str:
    t = re.sub(r"\s+", " ", type_text).strip()
    toks = [x for x in re.split(r"\s+", t) if x and x not in QUALIFIERS]
    return " ".join(toks)


def type_category(type_text: str, aliases: dict[str, str], depth: int = 0) -> str:
    t = strip_qualifiers(type_text)
    if not t:
        return "other"
    if "*" in t or "[" in t:
        return "ptr"
    if depth > 6:
        return "other"
    words = re.findall(r"[A-Za-z_][A-Za-z0-9_]*", t)
    if not words:
        return "other"
    # split vocabulary for typedef resolution
    for w in words:
        if w in aliases:
            return type_category(aliases[w], aliases, depth + 1)
    if "void" in words:
        return "void"
    if any(w in FLOAT_TYPES for w in words):
        return "float"
    if "_Bool" in words or "bool" in words:
        return "bool"
    if any(w in ("struct", "union", "enum") for w in words):
        return "struct"
    if any(w in PTR_TYPES for w in words):
        return "ptr"
    if any(w in CHAR_TYPES for w in words):
        return "char"
    if any(w in INT_TYPES for w in words):
        return "int"
    return "other"


# ---------------------------------------------------------------------------
# Parsing and per-function features
# ---------------------------------------------------------------------------

@dataclass
class ParamInfo:
    name: str | None
    type_cat: str


@dataclass
class FuncInfo:
    name: str
    file: str
    ret_cat: str
    params: list[ParamInfo]
    types: list[str]
    tokens: list[str]
    cfg: dict[str, int]
    n_blocks: int
    idents: set[str] = field(default_factory=set)
    var_types: list[str] = field(default_factory=list)


def _unwrap_func_declarator(decl):
    """Return (function_declarator, pointer_count) or (None, 0)."""
    ptrs = 0
    d = decl
    guard = 0
    while d is not None and guard < 64:
        guard += 1
        if d.type == "function_declarator":
            return d, ptrs
        if d.type == "pointer_declarator":
            ptrs += 1
            d = d.child_by_field_name("declarator")
        elif d.type in ("parenthesized_declarator", "attributed_declarator"):
            d = d.child_by_field_name("declarator") or _first_descendant(
                d, {"identifier", "function_declarator"})
        elif d.type == "init_declarator":
            d = d.child_by_field_name("declarator")
        else:
            f = _first_descendant(d, {"function_declarator"})
            if f is not None:
                return f, ptrs
            return None, 0
    return None, 0


def _declarator_leaf_name(decl) -> str | None:
    d = decl
    guard = 0
    while d is not None and guard < 64:
        guard += 1
        t = d.type
        if t in ("identifier", "field_identifier", "type_identifier"):
            return _text(d)
        if t in ("pointer_declarator", "array_declarator", "function_declarator",
                 "parenthesized_declarator", "attributed_declarator",
                 "init_declarator"):
            d = d.child_by_field_name("declarator")
        else:
            break
    for n in _walk(decl):
        if n.type in ("identifier", "field_identifier"):
            return _text(n)
    return None


def _declarator_kind(decl) -> str:
    """Classify a declarator path: ptr / array / function / scalar."""
    if decl is None:
        return "scalar"
    has_arr = False
    has_fn = False
    d = decl
    guard = 0
    while d is not None and guard < 64:
        guard += 1
        t = d.type
        if t == "pointer_declarator":
            return "pointer"
        if t == "array_declarator":
            has_arr = True
            d = d.child_by_field_name("declarator")
        elif t == "function_declarator":
            has_fn = True
            d = d.child_by_field_name("declarator")
        elif t in ("parenthesized_declarator", "attributed_declarator", "init_declarator"):
            d = d.child_by_field_name("declarator")
        else:
            break
    if has_fn:
        return "function"
    if has_arr:
        return "array"
    return "scalar"


def _decl_type_cat(node, decl, aliases: dict[str, str], for_param: bool = False) -> str:
    t_field = node.child_by_field_name("type")
    base = strip_qualifiers(_text(t_field)) if t_field is not None else ""
    kind = _declarator_kind(decl)
    if kind == "pointer":
        return "ptr"
    if kind == "array":
        return "ptr" if for_param else "array"
    if kind == "function":
        return "ptr"
    return type_category(base, aliases)


def _return_type_cat(fn_node, func_decl, aliases: dict[str, str]) -> str:
    t_field = fn_node.child_by_field_name("type")
    base = strip_qualifiers(_text(t_field)) if t_field is not None else "int"
    # count pointer_declarator wrappers above function_declarator
    ptrs = 0
    d = fn_node.child_by_field_name("declarator")
    guard = 0
    while d is not None and d is not func_decl and guard < 64:
        guard += 1
        if d.type == "pointer_declarator":
            ptrs += 1
            d = d.child_by_field_name("declarator")
        elif d.type in ("parenthesized_declarator", "attributed_declarator"):
            d = d.child_by_field_name("declarator")
        else:
            break
    if ptrs:
        return "ptr"
    return type_category(base, aliases)


def _parse_params(func_decl, aliases: dict[str, str]) -> list[ParamInfo]:
    params: list[ParamInfo] = []
    plist = func_decl.child_by_field_name("parameters")
    if plist is None:
        return params
    decls = [c for c in plist.named_children if c.type == "parameter_declaration"]
    if len(decls) == 1 and decls[0].child_by_field_name("declarator") is None:
        t = decls[0].child_by_field_name("type")
        if t is not None and strip_qualifiers(_text(t)) == "void":
            return []
    for p in decls:
        d = p.child_by_field_name("declarator")
        name = _declarator_leaf_name(d) if d is not None else None
        cat = _decl_type_cat(p, d, aliases, for_param=True)
        params.append(ParamInfo(name=name, type_cat=cat))
    return params


def _norm_types(fn_node) -> list[str]:
    out = []
    stack = [fn_node]
    while stack:
        n = stack.pop()
        t = n.type
        if t == "comment":
            continue
        if n.is_named:
            if t in ("identifier", "field_identifier", "type_identifier"):
                out.append("ID")
            elif t == "number_literal":
                out.append("NUM")
            elif t == "string_literal":
                out.append("STR")
            elif t == "char_literal":
                out.append("CH")
            elif t in ("true", "false"):
                out.append("BOOL")
            else:
                out.append(t)
        ch = n.children
        if ch:
            stack.extend(reversed(ch))
    return out


def _norm_tokens(fn_node) -> list[str]:
    out = []
    stack = [fn_node]
    while stack:
        n = stack.pop()
        t = n.type
        if t == "comment":
            continue
        if n.child_count == 0:
            if not n.is_named:
                out.append(t)
            elif t in ("identifier", "field_identifier", "type_identifier"):
                out.append("ID")
            elif t == "number_literal":
                out.append(canon_number(_text(n)))
            elif t == "string_literal":
                raw = _text(n).replace("\r", "\\r").replace("\n", "\\n")
                out.append("STR:" + raw)
            elif t == "char_literal":
                out.append("CH:" + _text(n))
            elif t in ("true", "false"):
                out.append(t)
            elif t == "primitive_type":
                out.append("PT:" + _text(n))
            else:
                out.append(t)
        else:
            stack.extend(reversed(n.children))
    return out


class CFGBuilder:
    def __init__(self) -> None:
        self.n_blocks = 0
        self.kinds: Counter[str] = Counter()
        self.break_stack: list[int] = []
        self.continue_stack: list[int] = []
        self.start = self.new_block()
        self.exit = self.new_block()

    def new_block(self) -> int:
        self.n_blocks += 1
        return self.n_blocks - 1

    def edge(self, src, dst, kind: str) -> None:
        if src is None or dst is None:
            return
        self.kinds[kind] += 1

    def build_stmt(self, node, cur):
        if node is None:
            return cur
        t = node.type
        if t == "comment":
            return cur
        if t == "compound_statement":
            for c in node.named_children:
                cur = self.build_stmt(c, cur)
                if cur is None:
                    break
            return cur
        if t == "if_statement":
            cond_block = cur
            then_b = self.new_block()
            self.edge(cond_block, then_b, "true")
            end_then = self.build_stmt(node.child_by_field_name("consequence"), then_b)
            alt = node.child_by_field_name("alternative")
            end_else = None
            if alt is not None:
                else_b = self.new_block()
                self.edge(cond_block, else_b, "false")
                if alt.type == "else_clause":
                    inner = alt.named_children[0] if alt.named_children else None
                    end_else = self.build_stmt(inner, else_b)
                else:
                    end_else = self.build_stmt(alt, else_b)
            else:
                else_b = None
            join = self.new_block()
            if end_then is not None:
                self.edge(end_then, join, "flow")
            if alt is not None:
                if end_else is not None:
                    self.edge(end_else, join, "flow")
            else:
                self.edge(cond_block, join, "false")
            return join
        if t in ("while_statement", "for_statement"):
            cond = self.new_block()
            self.edge(cur, cond, "flow")
            body = self.new_block()
            self.edge(cond, body, "true")
            exit_b = self.new_block()
            self.edge(cond, exit_b, "false")
            self.break_stack.append(exit_b)
            self.continue_stack.append(cond)
            end_body = self.build_stmt(node.child_by_field_name("body"), body)
            self.continue_stack.pop()
            self.break_stack.pop()
            if end_body is not None:
                self.edge(end_body, cond, "back")
            return exit_b
        if t == "do_statement":
            body = self.new_block()
            self.edge(cur, body, "flow")
            cond = self.new_block()
            exit_b = self.new_block()
            self.break_stack.append(exit_b)
            self.continue_stack.append(cond)
            end_body = self.build_stmt(node.child_by_field_name("body"), body)
            self.continue_stack.pop()
            self.break_stack.pop()
            if end_body is not None:
                self.edge(end_body, cond, "flow")
            self.edge(cond, body, "back")
            self.edge(cond, exit_b, "false")
            return exit_b
        if t == "switch_statement":
            sw = cur
            exit_b = self.new_block()
            body = node.child_by_field_name("body")
            chunks = []
            if body is not None:
                for c in body.named_children:
                    if c.type == "case_statement":
                        chunks.append(c)
            if not chunks:
                self.edge(sw, exit_b, "flow")
                return exit_b
            case_blocks = []
            for _ in chunks:
                cb = self.new_block()
                self.edge(sw, cb, "case")
                case_blocks.append(cb)
            self.break_stack.append(exit_b)
            for idx, (ch, cb) in enumerate(zip(chunks, case_blocks)):
                end_c = cb
                for i, c in enumerate(ch.children):
                    if not c.is_named:
                        continue
                    if ch.field_name_for_child(i) == "value":
                        continue
                    end_c = self.build_stmt(c, end_c)
                    if end_c is None:
                        break
                next_b = case_blocks[idx + 1] if idx + 1 < len(case_blocks) else exit_b
                if end_c is not None:
                    self.edge(end_c, next_b, "flow")
            self.break_stack.pop()
            return exit_b
        if t == "return_statement":
            self.edge(cur, self.exit, "return")
            return None
        if t == "break_statement":
            target = self.break_stack[-1] if self.break_stack else self.exit
            self.edge(cur, target, "break")
            return None
        if t == "continue_statement":
            target = self.continue_stack[-1] if self.continue_stack else self.exit
            self.edge(cur, target, "continue")
            return None
        if t == "goto_statement":
            self.edge(cur, self.exit, "goto")
            return None
        if t == "labeled_statement":
            for i, c in enumerate(node.children):
                if c.is_named and node.field_name_for_child(i) != "label":
                    return self.build_stmt(c, cur)
            return cur
        if t == "else_clause":
            inner = node.named_children[0] if node.named_children else None
            return self.build_stmt(inner, cur)
        # expression_statement, declaration, null_statement, preproc_*, etc.
        return cur


def _cfg_features(fn_node) -> tuple[dict[str, int], int]:
    b = CFGBuilder()
    body = fn_node.child_by_field_name("body")
    end = b.build_stmt(body, b.start)
    if end is not None:
        b.edge(end, b.exit, "fallthrough")
    feats = {
        "true": b.kinds.get("true", 0),
        "false": b.kinds.get("false", 0),
        "back": b.kinds.get("back", 0),
        "flow": b.kinds.get("flow", 0),
        "return": b.kinds.get("return", 0),
        "break": b.kinds.get("break", 0),
        "continue": b.kinds.get("continue", 0),
        "case": b.kinds.get("case", 0),
        "fallthrough": b.kinds.get("fallthrough", 0),
        "goto": b.kinds.get("goto", 0),
    }
    return feats, b.n_blocks


def _collect_typedefs(trees) -> dict[str, str]:
    aliases: dict[str, str] = {}
    for tree, _path in trees:
        for n in _walk(tree.root_node):
            if n.type == "type_definition":
                t = n.child_by_field_name("type")
                d = n.child_by_field_name("declarator")
                if t is not None and d is not None and d.type == "type_identifier":
                    alias = strip_qualifiers(_text(d))
                    base = strip_qualifiers(_text(t))
                    if alias and alias != base:
                        aliases[alias] = base
    return aliases


def analyze_sources(files: list[Path], prepare=bytes) -> dict:
    """Parse C/H files and return functions + identifier/type aggregates."""
    trees = []
    parse_errors = 0
    total_nodes = 0
    for p in files:
        data = prepare(p.read_bytes())
        tree = _PARSER.parse(data)
        trees.append((tree, p))
        for n in _walk(tree.root_node):
            total_nodes += 1
            if n.type == "ERROR" or n.is_missing:
                parse_errors += 1
    aliases = _collect_typedefs(trees)

    funcs: list[FuncInfo] = []
    all_idents: set[str] = set()
    type_hist: Counter[str] = Counter()

    def add_ident(name: str | None) -> None:
        if not name:
            return
        if name.startswith("_"):
            return
        all_idents.add(name)

    for tree, path in trees:
        for n in _walk(tree.root_node):
            t = n.type
            if t == "function_definition":
                decl = n.child_by_field_name("declarator")
                fdecl, _ptrs = _unwrap_func_declarator(decl)
                if fdecl is None:
                    continue
                name_node = fdecl.child_by_field_name("declarator")
                name = _declarator_leaf_name(name_node) if name_node is not None else None
                if not name:
                    name = "?"
                add_ident(name)
                ret_cat = _return_type_cat(n, fdecl, aliases)
                params = _parse_params(fdecl, aliases)
                fn_idents: set[str] = set()
                for p in params:
                    if p.name:
                        fn_idents.add(p.name)
                        add_ident(p.name)
                var_types: list[str] = [ret_cat]
                type_hist[ret_cat] += 1
                feats, blocks = _cfg_features(n)
                fi = FuncInfo(
                    name=name, file=str(path), ret_cat=ret_cat, params=params,
                    types=_norm_types(n), tokens=_norm_tokens(n),
                    cfg=feats, n_blocks=blocks, idents=fn_idents,
                    var_types=var_types,
                )
                funcs.append(fi)
            elif t in ("parameter_declaration", "declaration", "field_declaration"):
                if t == "declaration" and any(
                        c.type == "function_declarator" or
                        _first_descendant(c, {"function_declarator"}) is not None
                        for c in _field_children(n, "declarator")):
                    # function prototype: record its name only
                    for d in _field_children(n, "declarator"):
                        add_ident(_declarator_leaf_name(d))
                    continue
                for d in _field_children(n, "declarator"):
                    add_ident(_declarator_leaf_name(d))
                    cat = _decl_type_cat(n, d, aliases, for_param=(t == "parameter_declaration"))
                    type_hist[cat] += 1
            elif t == "type_definition":
                d = n.child_by_field_name("declarator")
                add_ident(_declarator_leaf_name(d))
                tt = n.child_by_field_name("type")
                if tt is not None:
                    type_hist[type_category(_text(tt), aliases)] += 1
            elif t in ("struct_specifier", "union_specifier", "enum_specifier"):
                nm = n.child_by_field_name("name")
                if nm is not None:
                    add_ident(_text(nm))
            elif t == "enumerator":
                nm = n.child_by_field_name("name")
                if nm is not None:
                    add_ident(_text(nm))
            elif t == "function_declarator":
                # prototype inside a plain declaration not caught above (rare)
                pass

    return {
        "files": [str(p) for p in files],
        "functions": funcs,
        "identifiers": all_idents,
        "type_hist": dict(type_hist),
        "parse_errors": parse_errors,
        "total_nodes": total_nodes,
    }


# ---------------------------------------------------------------------------
# Comparison
# ---------------------------------------------------------------------------

def _ratio(a: list[str], b: list[str]) -> float:
    if not a and not b:
        return 1.0
    if not a or not b:
        return 0.0
    return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


def _cfg_sim(fa: dict[str, int], ba: int, fb: dict[str, int], bb: int) -> float:
    keys = sorted(set(fa) | set(fb))
    sa = sum(fa.values())
    sb = sum(fb.values())
    if sa == 0 and sb == 0:
        edge_sim = 1.0
    else:
        common = sum(min(fa.get(k, 0), fb.get(k, 0)) for k in keys)
        edge_sim = 2.0 * common / (sa + sb)
    if ba == 0 and bb == 0:
        block_sim = 1.0
    else:
        block_sim = 2.0 * min(ba, bb) / (ba + bb)
    return 0.5 * edge_sim + 0.5 * block_sim


def _f1(a: set[str], b: set[str]) -> tuple[float, float, float]:
    if not a and not b:
        return 1.0, 1.0, 1.0
    if not a or not b:
        return 0.0, 0.0, 0.0
    inter = len(a & b)
    prec = inter / len(b) if b else 0.0
    rec = inter / len(a) if a else 0.0
    f1 = 2 * prec * rec / (prec + rec) if (prec + rec) else 0.0
    return f1, prec, rec


def compare_analyses(gt: dict, cand: dict) -> dict:
    gfuncs: list[FuncInfo] = gt["functions"]
    cfuncs: list[FuncInfo] = cand["functions"]
    g_total = sum(len(f.types) for f in gfuncs)
    c_total = sum(len(f.types) for f in cfuncs)

    # --- AST alignment (greedy maximum similarity) ---
    pairs = []
    for gi, gf in enumerate(gfuncs):
        for ci, cf in enumerate(cfuncs):
            sim = 0.5 * _ratio(gf.types, cf.types) + 0.5 * _ratio(gf.tokens, cf.tokens)
            pairs.append((sim, gi, ci))
    # deterministic: highest sim first, then lower indices
    pairs.sort(key=lambda x: (-x[0], x[1], x[2]))
    used_g: set[int] = set()
    used_c: set[int] = set()
    align: list[tuple[int, int, float]] = []
    for sim, gi, ci in pairs:
        if gi in used_g or ci in used_c:
            continue
        used_g.add(gi)
        used_c.add(ci)
        align.append((gi, ci, sim))

    # --- AST similarity (symmetric, size-weighted) ---
    if g_total == 0 and c_total == 0:
        ast_sim = 1.0
    elif g_total == 0 or c_total == 0:
        ast_sim = 0.0
    else:
        m = sum(sim * (len(gfuncs[gi].types) + len(cfuncs[ci].types)) / 2.0
                for gi, ci, sim in align)
        ast_sim = 2.0 * m / (g_total + c_total)

    # --- CFG similarity on aligned pairs with meaningful AST match ---
    g_blocks_total = sum(max(f.n_blocks, 1) for f in gfuncs)
    c_blocks_total = sum(max(f.n_blocks, 1) for f in cfuncs)
    if g_blocks_total == 0 and c_blocks_total == 0:
        cfg_sim = 1.0
    elif g_blocks_total == 0 or c_blocks_total == 0:
        cfg_sim = 0.0
    else:
        mc = 0.0
        for gi, ci, sim in align:
            if sim < 0.25:
                continue
            gf, cf = gfuncs[gi], cfuncs[ci]
            s = _cfg_sim(gf.cfg, gf.n_blocks, cf.cfg, cf.n_blocks)
            mc += s * (max(gf.n_blocks, 1) + max(cf.n_blocks, 1)) / 2.0
        cfg_sim = 2.0 * mc / (g_blocks_total + c_blocks_total)

    # --- Identifiers ---
    decl_f1, decl_prec, decl_rec = _f1(gt["identifiers"], cand["identifiers"])
    g_names = {f.name for f in gfuncs if not f.name.startswith("_")}
    c_names = {f.name for f in cfuncs if not f.name.startswith("_")}
    fname_f1, fname_prec, fname_rec = _f1(g_names, c_names)
    # semantic function-name match on aligned pairs
    if g_total + c_total == 0:
        sem_name = 1.0
    else:
        num = 0.0
        matched = 0
        for gi, ci, sim in align:
            if sim < 0.35:
                continue
            gf, cf = gfuncs[gi], cfuncs[ci]
            matched += 1
            if gf.name == cf.name:
                num += (len(gf.types) + len(cf.types)) / 2.0
        sem_name = 2.0 * num / (g_total + c_total)
    identifier_f1 = 0.60 * decl_f1 + 0.40 * sem_name

    # --- Types ---
    n_sig_pairs = 0
    if g_total + c_total == 0:
        sig_score = 1.0
    else:
        num = 0.0
        for gi, ci, sim in align:
            if sim < 0.25:
                continue
            gf, cf = gfuncs[gi], cfuncs[ci]
            n_sig_pairs += 1
            ret_match = 1.0 if gf.ret_cat == cf.ret_cat else 0.0
            maxp = max(len(gf.params), len(cf.params))
            if maxp == 0:
                param_sim = 1.0
                count_match = 1.0
            else:
                pos_matches = sum(1 for a, b in zip(gf.params, cf.params)
                                  if a.type_cat == b.type_cat)
                param_sim = pos_matches / maxp
                count_match = 1.0 if len(gf.params) == len(cf.params) else 0.0
            score = 0.4 * ret_match + 0.4 * param_sim + 0.2 * count_match
            num += score * (len(gf.types) + len(cf.types)) / 2.0
        sig_score = 2.0 * num / (g_total + c_total)

    gh = gt["type_hist"]
    ch = cand["type_hist"]
    gsum = sum(gh.values())
    csum = sum(ch.values())
    if gsum == 0 and csum == 0:
        hist_sim = 1.0
    elif gsum == 0 or csum == 0:
        hist_sim = 0.0
    else:
        keys = set(gh) | set(ch)
        hist_sim = sum(min(gh.get(k, 0) / gsum, ch.get(k, 0) / csum) for k in keys)
    type_accuracy = 0.75 * sig_score + 0.25 * hist_sim

    l5 = (L5_WEIGHTS["ast"] * ast_sim +
          L5_WEIGHTS["cfg"] * cfg_sim +
          L5_WEIGHTS["identifier"] * identifier_f1 +
          L5_WEIGHTS["type"] * type_accuracy)

    return {
        "score": round(l5, 6),
        "weights": L5_WEIGHTS,
        "ast": round(ast_sim, 6),
        "cfg": round(cfg_sim, 6),
        "identifier": round(identifier_f1, 6),
        "type": round(type_accuracy, 6),
        "details": {
            "declared_identifiers": {"f1": round(decl_f1, 6),
                                     "precision": round(decl_prec, 6),
                                     "recall": round(decl_rec, 6),
                                     "gt_count": len(gt["identifiers"]),
                                     "candidate_count": len(cand["identifiers"])},
            "function_names": {"f1": round(fname_f1, 6),
                               "semantic_aligned_match": round(sem_name, 6),
                               "gt_count": len(g_names),
                               "candidate_count": len(c_names)},
            "types": {"signature_score": round(sig_score, 6),
                      "histogram_similarity": round(hist_sim, 6),
                      "gt_histogram": dict(sorted(gh.items())),
                      "candidate_histogram": dict(sorted(ch.items()))},
            "functions": {"gt_count": len(gfuncs),
                          "candidate_count": len(cfuncs),
                          "aligned_pairs": len(align),
                          "meaningfully_aligned": n_sig_pairs},
            "parse_errors": {"gt": gt["parse_errors"], "candidate": cand["parse_errors"]},
            "source_sizes": {"gt_nodes": gt["total_nodes"], "candidate_nodes": cand["total_nodes"]},
        },
    }


def collect_sources(path: Path) -> list[Path]:
    path = Path(path)
    if path.is_dir():
        files = [p for p in sorted(path.rglob("*")) if p.suffix.lower() in (".c", ".h")]
    else:
        files = [path]
    return files


def structural_score(gt_src_dir: Path, candidate_path: Path, *, version="v1") -> dict:
    gt_files = collect_sources(Path(gt_src_dir))
    cand_files = collect_sources(Path(candidate_path))
    if not gt_files or not cand_files:
        raise ValueError("L5 requires C source files for both reference and candidate")
    if version not in ("v1", "raw", "legacy"):
        raise ValueError(version)
    prepare = bytes
    if version == "v1":
        from normalize import normalize as prepare
    gt = analyze_sources(gt_files, prepare)
    if not gt["functions"]:
        raise ValueError(f"L5 found no reference functions in {gt_src_dir}")
    cand = analyze_sources(cand_files, prepare)
    res = compare_analyses(gt, cand)
    if version != "legacy":
        import structure
        res = structure.compare(gt_files, cand_files, res, prepare)
        res["version"] = version
    res["gt_files"] = [str(p) for p in gt_files]
    res["candidate_files"] = [str(p) for p in cand_files]
    return res


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", choices=("v1","raw","legacy"), default="v1")
    ap.add_argument("--prog", help="program id (ground truth programs/<prog>/src)")
    ap.add_argument("--gt", help="explicit ground-truth source dir/file")
    ap.add_argument("--candidate", required=True)
    ap.add_argument("--out", default=None)
    args = ap.parse_args()
    gt = Path(args.gt) if args.gt else ROOT / "programs" / args.prog / "src"
    if not gt.exists():
        raise SystemExit(f"ground truth not found: {gt}")
    res = structural_score(gt, Path(args.candidate), version=args.version)
    if args.out:
        Path(args.out).write_text(json.dumps(res, indent=2), encoding="utf-8")
    print(f"L5 {args.version}={res['score']:.4f}", " ".join(
        f"{k}={res[k]:.4f}" for k in res["weights"]))
    print(json.dumps(res["details"], indent=2))


if __name__ == "__main__":
    main()
