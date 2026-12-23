"""Build the reference programs on Linux to draft and probe test cases.

Only the platform layer is swapped: fibers become ucontext, the guarded null
read becomes a range check, and p05's 32-bit Windows `long` becomes `int`.
The Windows build stays authoritative. Use `bench.py confirm` there.
"""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "harness"))
BINARY = {"p01_wire", "p02_vm", "p03_crypt", "p09_pack"}
UNTERMINATED = {"p04_obj", "p06_sched", "p07_gc"}

SEH = """#include "plat_win.h"
int plat_peek(unsigned idx, unsigned char *out)
{ if (idx >= 64u) return 0; *out = (unsigned char)((idx * 37u + 11u) & 0x3Fu); return 1; }
"""
FIBER = """#include "plat_win.h"
#include <stdlib.h>
#include <ucontext.h>
struct plat_fiber { ucontext_t c; plat_fiber_fn fn; void *arg; void *stack; };
static struct plat_fiber self_, *cur_ = &self_;
plat_fiber *plat_self(void) { return &self_; }
static void entry(void) { cur_->fn(cur_->arg); for (;;) plat_switch(&self_); }
plat_fiber *plat_create(plat_fiber_fn fn, void *arg)
{ struct plat_fiber *f = calloc(1, sizeof *f); f->fn = fn; f->arg = arg; getcontext(&f->c);
  f->stack = malloc(262144); f->c.uc_stack.ss_sp = f->stack; f->c.uc_stack.ss_size = 262144;
  makecontext(&f->c, entry, 0); return f; }
void plat_switch(plat_fiber *to) { struct plat_fiber *o = cur_; cur_ = to; swapcontext(&o->c, &to->c); }
void plat_delete(plat_fiber *f) { if (f && f != &self_) { free(f->stack); free(f); } }
"""


def sources(prog):
    return {f.name: f.read_text() for f in sorted((ROOT / "programs" / prog / "src").iterdir())}


def build(prog, folder, src=None, flags=()):
    src_default = src is None
    src = dict(src or sources(prog))
    if prog == "p05_exc":
        src["plat_win.c"] = SEH
        for n in ("core.c", "core.h", "main.c"):
            src[n] = re.sub(r"\blong\b", "int", src[n]).replace("%ld", "%d").replace("LONG_MIN", "INT_MIN").replace("0UL", "0U")
    if prog == "p06_sched":
        src["plat_win.c"] = FIBER
    folder.mkdir(parents=True)
    for n, text in src.items():
        (folder / n).write_text(text)
    cs = [str(folder / n) for n in src if n.endswith(".c")]
    r = subprocess.run(["gcc", "-O1", "-w", "-std=gnu11", *flags, *cs, "-lm", "-o", str(folder / "ref")],
                       capture_output=True, text=True)
    if r.returncode and src_default:
        raise RuntimeError(r.stderr)
    return folder / "ref" if r.returncode == 0 else None


def run(exe, prog, argv, stdin, timeout=5):
    try:
        p = subprocess.run([str(exe), *map(str, argv)], input=stdin, capture_output=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return b"<TIMEOUT>", 124, b""
    out = p.stdout
    # Text-mode stdout. p09 reports a usage error before it selects binary mode.
    if prog not in BINARY or (prog == "p09_pack" and list(argv) not in (["c"], ["d"])):
        out = out.replace(b"\n", b"\r\n")
    return out, p.returncode, p.stderr
