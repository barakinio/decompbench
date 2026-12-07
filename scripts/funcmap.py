#!/usr/bin/env python3
"""Map binary functions to source functions.

Linux pilot: the answer key is DWARF in the unstripped build (on Windows it is the PDB).
Output JSON: one record per function that survives as its own function in the binary,
with its address, size, source file and the byte range of its definition in that file.

Usage: funcmap.py <debug_binary> <src_dir> <out.json>
"""
import json
import os
import sys

import tree_sitter_c
from elftools.elf.elffile import ELFFile
from tree_sitter import Language, Parser

C = Language(tree_sitter_c.language())
PARSER = Parser(C)


def dwarf_functions(path):
    """Return {(name, file_basename): {addr, size, external}} from DWARF subprograms."""
    out = {}
    with open(path, "rb") as fh:
        elf = ELFFile(fh)
        dw = elf.get_dwarf_info()
        for cu in dw.iter_CUs():
            lp = dw.line_program_for_CU(cu)
            files = {}
            if lp:
                ver = lp.header.version
                for i, fe in enumerate(lp.header.file_entry):
                    files[i if ver >= 5 else i + 1] = fe.name.decode()
            for die in cu.iter_DIEs():
                if die.tag != "DW_TAG_subprogram":
                    continue
                a = die.attributes
                if "DW_AT_low_pc" not in a or "DW_AT_name" not in a:
                    continue  # declarations, or inlined away entirely
                low = a["DW_AT_low_pc"].value
                hp = a["DW_AT_high_pc"]
                high = hp.value if hp.form == "DW_FORM_addr" else low + hp.value
                fidx = a.get("DW_AT_decl_file")
                fname = files.get(fidx.value, "?") if fidx else "?"
                name = a["DW_AT_name"].value.decode()
                out[(name, os.path.basename(fname))] = {
                    "addr": low,
                    "size": high - low,
                    "external": bool(a.get("DW_AT_external") and a["DW_AT_external"].value),
                }
    return out


def declarator_name(node):
    """Walk a declarator chain down to the identifier."""
    while node is not None:
        if node.type == "identifier":
            return node.text.decode()
        node = node.child_by_field_name("declarator")
    return None


# Per-project attribute macros the parser can't see through. Blanked to spaces of the
# same length before parsing, so byte offsets into the real file stay exact.
ATTR_MACROS = {
    "zlib": ["ZEXPORTVA", "ZEXPORT", "ZLIB_INTERNAL", "FAR", "local"],
    # Storage/linkage macros in front of definitions, which tree-sitter cannot parse.
    # l_noret is kept: it stands for the return type (void).
    "lua": ["LUA_API", "LUALIB_API", "LUAMOD_API", "LUAI_FUNC", "LUAI_DDEF",
            "l_sinline", "l_inline"],
    # NAME() entries take an argument list, blanked with the name.
    "libxml2": ["LIBXML_ATTR_FORMAT()", "ATTRIBUTE_NO_SANITIZE()",
                "ATTRIBUTE_NO_SANITIZE_INTEGER", "WINAPI"],
}


def blank_macros(data, macros):
    import re
    for m in macros:
        if m.endswith("()"):
            pat = rb"\b" + m[:-2].encode() + rb"\s*\([^()]*\)"
        else:
            pat = rb"\b" + m.encode() + rb"\b"
        data = re.sub(pat, lambda x: b" " * len(x.group(0)), data)
    return data


def source_functions(src_dir, project="zlib"):
    """Return {(name, file_basename): {file, start, end}} for every function definition."""
    out = {}
    for fn in sorted(os.listdir(src_dir)):
        if not fn.endswith(".c"):
            continue
        path = os.path.join(src_dir, fn)
        data = blank_macros(open(path, "rb").read(), ATTR_MACROS.get(project, []))
        tree = PARSER.parse(data)
        stack = [tree.root_node]
        while stack:  # walk into #if blocks, but not into function bodies
            node = stack.pop()
            if node.type == "function_definition":
                name = declarator_name(node.child_by_field_name("declarator"))
                if name and (name, fn) not in out:
                    out[(name, fn)] = {"file": fn, "start": node.start_byte,
                                       "end": node.end_byte}
                continue
            stack.extend(reversed(node.children))
    return out


ZLIB_CFLAGS = ["-D_LARGEFILE64_SOURCE=1", "-DHAVE_HIDDEN"]


def compiled_source_functions(src_dir, cflags):
    """Function definitions as the compiler builds them (see srcfuncs.py)."""
    from srcfuncs import compiled_functions
    out = {}
    for fn in sorted(os.listdir(src_dir)):
        if not fn.endswith(".c"):
            continue
        for f in compiled_functions(os.path.join(src_dir, fn), ["-I" + src_dir, *cflags]):
            out[(f["name"], fn)] = {"file": fn, "start": f["start"], "end": f["end"],
                                    "body_start": f.get("body_start")}
    return out


def main():
    binary, src_dir, out_path = sys.argv[1:4]
    bin_funcs = dwarf_functions(binary)
    src_funcs = compiled_source_functions(src_dir, ZLIB_CFLAGS)
    records = []
    for key, s in sorted(src_funcs.items()):
        b = bin_funcs.get(key)
        rec = {"name": key[0], **s, "in_binary": b is not None}
        if b:
            rec.update(b)
        records.append(rec)
    json.dump(records, open(out_path, "w"), indent=1)
    kept = sum(r["in_binary"] for r in records)
    print(f"{len(records)} source functions, {kept} present in the binary, "
          f"{len(records) - kept} inlined away or not built")


if __name__ == "__main__":
    main()
