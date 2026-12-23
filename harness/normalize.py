"""Source normalization, applied equally to the reference and the candidate.

Two layout choices carry no information about the original program but would move the score:
  * Declaring a loop variable inside `for (...)` or before it.
  * Repeating a function's signature in a prototype.
Only the text used for scoring changes. Submitted code is compiled untouched.
"""
import tree_sitter
import tree_sitter_c

_PARSER = tree_sitter.Parser(tree_sitter.Language(tree_sitter_c.language()))


def _walk(node):
    stack = [node]
    while stack:
        n = stack.pop()
        yield n
        stack.extend(reversed(n.children))


def _declarators(node):
    return [c for i, c in enumerate(node.children) if node.field_name_for_child(i) == "declarator"]


def _leaf(d):
    while d is not None and d.type in ("init_declarator", "pointer_declarator"):
        d = d.child_by_field_name("declarator")
    return d


def _is_prototype(node):
    """`int f(int);`, but not `int (*f)(int);`."""
    ds = _declarators(node)
    if not ds:
        return False
    for d in ds:
        d = _leaf(d)
        if d is None or d.type != "function_declarator":
            return False
        name = d.child_by_field_name("declarator")
        if name is None or name.type != "identifier":
            return False
    return True


def _hoist(init):
    """Split `T a = x, *b = y;` into declarations and assignments."""
    ty = init.child_by_field_name("type")
    if ty is None:
        return None
    decls, sets = [], []
    for d in _declarators(init):
        name = _leaf(d)
        if name is None or name.type != "identifier":
            return None
        if d.type == "init_declarator":
            value = d.child_by_field_name("value")
            if value is None or value.type == "initializer_list":
                return None
            sets.append(name.text + b" = " + value.text)
            d = d.child_by_field_name("declarator")
        decls.append(ty.text + b" " + d.text + b";")
    return decls, b", ".join(sets) + b";"


def normalize(data: bytes) -> bytes:
    edits = []
    for n in _walk(_PARSER.parse(data).root_node):
        if n.type == "declaration" and _is_prototype(n):
            edits.append((n.start_byte, n.end_byte, b""))
        elif n.type == "function_definition" and n.child_by_field_name("body"):
            body = n.child_by_field_name("body")
            seen = {}
            for loop in _walk(body):
                init = loop.child_by_field_name("initializer") if loop.type == "for_statement" else None
                if init is None or init.type != "declaration":
                    continue
                split = _hoist(init)
                if split:
                    seen.update(dict.fromkeys(split[0]))
                    edits.append((init.start_byte, init.end_byte, split[1]))
            if seen:
                at = body.start_byte + 1
                edits.append((at, at, b"\n" + b"\n".join(seen) + b"\n"))
    for a, b, new in sorted(edits, reverse=True):
        data = data[:a] + new + data[b:]
    return data
