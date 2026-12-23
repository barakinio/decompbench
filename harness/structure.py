"""L5. Compare structure without requiring recovery of private symbol names.

All feature bags are multisets, with symmetric overlap (Dice). Function-local
and program-wide evidence are mixed to allow for inlining and outlining.
These are static similarity measures, not proofs of behavioral equivalence.
"""
from collections import Counter, defaultdict
import re

import structural as c

WEIGHTS = {"ast": .30, "cfg": .25, "dataflow": .15, "type": .15, "constants": .15}


def dice(a, b):
    n = sum(a.values()) + sum(b.values())
    return 2 * sum((a & b).values()) / n if n else 1.0


def kind(node):
    if node is None:
        return "none"
    op = node.child_by_field_name("operator")
    return node.type + (":" + c._text(op) if op else "")


class Graph:
    """Build a statement graph backwards from continuations, including labels."""
    def __init__(self):
        self.nodes = {}
        self.edges = []
        self.labels = {}
        self.gotos = []
        self.exit = self.node("exit")

    def node(self, label):
        idx = len(self.nodes)
        self.nodes[idx] = label
        return idx

    def statement(self, n, follow, brk=None, cont=None):
        if n is None or n.type == "comment":
            return follow
        t = n.type
        field = n.child_by_field_name
        if t in ("compound_statement", "else_clause", "case_statement", "labeled_statement"):
            start = follow
            for i in reversed(range(n.child_count)):
                child = n.child(i)
                if child.is_named and n.field_name_for_child(i) not in ("label", "value"):
                    start = self.statement(child, start, brk, cont)
            if t == "labeled_statement" and field("label"):
                self.labels[c._text(field("label"))] = start
            return start
        here = self.node(t)
        if t == "if_statement":
            for edge, child in (("true", "consequence"), ("false", "alternative")):
                self.edges.append((here, edge, self.statement(field(child), follow, brk, cont)))
        elif t in ("for_statement", "while_statement", "do_statement"):
            step = here
            if field("update"):
                step = self.node("update")
                self.edges.append((step, "back", here))
            body = self.statement(field("body"), step, follow, step)
            self.edges.append((here, "true", body))
            if field("condition"):
                self.edges.append((here, "false", follow))
            if t == "do_statement":
                return body
            if field("initializer"):
                return self.statement(field("initializer"), here, brk, cont)
        elif t == "switch_statement" and field("body"):
            start = follow
            default = False
            for arm in reversed(field("body").named_children):
                start = self.statement(arm, start, follow, cont)
                if arm.type == "case_statement":
                    edge = "case" if arm.child_by_field_name("value") else "default"
                    default |= edge == "default"
                    self.edges.append((here, edge, start))
            if not default:
                self.edges.append((here, "default", follow))
        elif t == "goto_statement" and field("label"):
            self.gotos.append((here, c._text(field("label"))))
        else:
            dest = {"return_statement": self.exit, "break_statement": brk,
                    "continue_statement": cont}.get(t, follow)
            self.edges.append((here, "flow", self.exit if dest is None else dest))
        return here

    def features(self, body):
        start = self.statement(body, self.exit)
        self.edges.append((self.node("entry"), "flow", start))
        self.edges.extend((src, "goto", self.labels.get(label, self.exit)) for src,label in self.gotos)
        incoming, outgoing = defaultdict(list), defaultdict(list)
        bag = Counter()
        for src, edge, dst in self.edges:
            incoming[dst].append((self.nodes[src], edge))
            outgoing[src].append((edge, self.nodes[dst]))
            bag[("edge", self.nodes[src], edge, self.nodes[dst])] += 1
        for i, label in self.nodes.items():
            bag[("neighbors", label, tuple(sorted(incoming[i])), tuple(sorted(outgoing[i])))] += 1
        return bag


def flow_features(fn, bag):
    """Local, lexical definition/use contexts. No pointer or path analysis."""
    origins = {}
    for i, p in enumerate(x for x in c._walk(fn) if x.type == "parameter_declaration"):
        name = c._declarator_leaf_name(p.child_by_field_name("declarator")) if p.child_by_field_name("declarator") else None
        if name:
            origins[name] = ("param", i)
    body = fn.child_by_field_name("body")
    if body is None:
        return
    # Evaluate RHS uses before installing their new definitions.
    def visit(n, context, slot):
        if n.type in ("assignment_expression", "init_declarator"):
            lhs = n.child_by_field_name("left") or n.child_by_field_name("declarator")
            rhs = n.child_by_field_name("right") or n.child_by_field_name("value")
            if lhs and rhs and lhs.type == "identifier":
                op = kind(n)
                if op not in ("assignment_expression:=", "init_declarator"):
                    visit(lhs, op, 0)
                visit(rhs, op, 1)
                origins[c._text(lhs)] = ("def", op, kind(rhs))
                bag[origins[c._text(lhs)]] += 1
                return
        if n.type == "identifier":
            name = c._text(n)
            if name in origins:
                bag[("use", origins[name], context, slot)] += 1
            return
        if n.type == "comment":
            return
        for i, child in enumerate(n.named_children):
            visit(child, kind(n), i if n.type != "compound_statement" else 0)
    visit(body, "body", 0)


def literals(node):
    if node.parent and node.parent.type == "preproc_include":
        return
    if node.type == "number_literal":
        yield c.canon_number(c._text(node))
    elif node.type in ("string_literal", "char_literal"):
        yield c._text(node)
    elif node.type == "preproc_arg" and node.parent.type == "preproc_def":
        # Tree-sitter leaves object-like macro bodies opaque. Reparse as C.
        expr = c._PARSER.parse(b"void f(void){return (" + node.text + b");}")
        for child in c._walk(expr.root_node):
            if child.type in ("number_literal", "string_literal", "char_literal"):
                yield from literals(child)


WIDTH = {"char":8, "short":16, "int":32, "long":32, "long long":64,
         "__int64":64, "size_t":64, "ptrdiff_t":64, "float":32, "double":64}


def type_key(n, decl, aliases):
    ty = n.child_by_field_name("type")
    base = c.strip_qualifiers(c._text(ty)) if ty else "int"
    base = aliases.get(base, base)
    match = re.fullmatch(r"(u?)int(8|16|32|64)_t", base)
    unsigned = base.startswith("unsigned") or base == "size_t"
    short = re.sub(r"^(?:signed|unsigned)\s*", "", base) or "int"
    short = re.sub(r" int$", "", short)
    if match:
        tykey = ("integer", int(match[2]), bool(match[1]))
    elif short in WIDTH:
        tykey = ("float" if short in ("float","double") else "integer", WIDTH[short], unsigned)
    else:
        tykey = (c.type_category(base, {}),)
    wrappers = []
    while decl:
        if decl.type in ("pointer_declarator","abstract_pointer_declarator"):
            wrappers.append("*")
        elif decl.type == "array_declarator":
            size = decl.child_by_field_name("size")
            wrappers.append(c.canon_number(c._text(size)) if size and size.type=="number_literal" else "[]")
        decl = decl.child_by_field_name("declarator")
    return tykey, tuple(wrappers)


def features(files, prepare=bytes):
    trees = [(c._PARSER.parse(prepare(f.read_bytes())),f) for f in files]
    aliases = c._collect_typedefs(trees)
    bags = {k:Counter() for k in WEIGHTS}
    for tree, _ in trees:
        for n in c._walk(tree.root_node):
            for literal in literals(n):
                bags["constants"][literal] += 1
            if n.type == "initializer_list":
                # Literal bags alone cannot distinguish permuted lookup tables.
                values = [v for ch in n.named_children for v in literals(ch)]
                bags["constants"].update(("next",a,b) for a,b in zip(values,values[1:]))
            if n.type == "function_definition":
                body = n.child_by_field_name("body")
                bags["cfg"].update(Graph().features(body))
                flow_features(n,bags["dataflow"])
                for node in c._walk(body) if body else ():
                    if not node.is_named or node.type == "comment":
                        continue
                    children = tuple(kind(ch) for ch in node.named_children if ch.type!="comment")
                    if children:
                        bags["ast"][(kind(node),children)] += 1
                bags["type"][("return",type_key(n,n.child_by_field_name("declarator"),aliases))] += 1
            elif n.type in ("parameter_declaration","declaration","field_declaration"):
                for decl in c._field_children(n,"declarator"):
                    if decl.type != "function_declarator":
                        bags["type"][(n.type,type_key(n,decl,aliases))] += 1
            elif n.type in ("struct_specifier","union_specifier") and n.child_by_field_name("body"):
                shape = tuple(type_key(field,d,aliases) for field in n.child_by_field_name("body").named_children
                              for d in c._field_children(field,"declarator"))
                bags["type"][("layout",n.type,shape)] += 1
    return bags


def compare(gt_files, candidate_files, legacy, prepare=bytes):
    left, right = features(gt_files, prepare), features(candidate_files, prepare)
    scores = {k:dice(left[k],right[k]) for k in WEIGHTS}
    details = legacy["details"]
    details["legacy"] = {k:legacy[k] for k in ("ast","cfg","identifier","type","score")}
    details["feature_overlap"] = {k:round(v,6) for k,v in scores.items()}
    # Give partial credit for matching structure across split or inlined functions.
    scores["ast"] = .5 * scores["ast"] + .5 * legacy["ast"]
    scores["type"] = .65 * scores["type"] + .35 * legacy["type"]
    if not details["functions"]["candidate_count"]:
        scores = dict.fromkeys(WEIGHTS, 0.)
    result = {k:round(v,6) for k,v in scores.items()}
    result.update(weights=WEIGHTS, identifier=legacy["identifier"],
                  score=round(sum(scores[k]*w for k,w in WEIGHTS.items()),6), details=details)
    return result
