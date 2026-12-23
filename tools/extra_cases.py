"""Draft the boundary cases in cases/extra. Run on Linux with gcc.

Expected outputs come from the reference source. A case is dropped if the
reference shows undefined behavior under ASan or UBSan.
"""
import base64
from concurrent.futures import ThreadPoolExecutor
import gzip
import json
from pathlib import Path
import random
import tempfile

import linux_ref as lr

OUT = lr.ROOT / "cases" / "extra"


def calib():
    for h in ("00", "7f", "80", "8000", "8001", "ff01", "ffffffffffffffffff01", "ffffffffffffffffff02", "ffffffffffffffffff7f",
              "80808080808080808001", "8080808080808080808001", "ff"*10, "ff"*20, "ff"*21, "01"+"ab"*19, "01"+"ab"*20,
              "0A", "aBcD01", "0", "0g", "g0", "/0", ":0", "@0", "`0", "0G", "0/", "0:"):
        yield [h], b""
    yield ["01", "02"], b""
    yield [""], b""


def crc(d):
    c = 0xFFFF
    for b in d:
        c ^= b << 8
        for _ in range(8):
            c = ((c << 1) ^ 0x8BB7 if c & 0x8000 else c << 1) & 0xFFFF
    return c


def frame(body, t=0, fl=0, ln=None, ext=None, bad=0):
    n = len(body) if ln is None else ln
    e = (n >= 256) if ext is None else ext
    v, x = b"", n
    while True:
        v += bytes([(x & 127) | (128 if x > 127 else 0)])
        x >>= 7
        if not x:
            break
    d = bytes([t | fl << 3 | (32 if e else 0)]) + v + body
    return d + (crc(d) ^ bad).to_bytes(2, "little")


def wire():
    yield ["enc"], "".join(f"{t} {u} {a} {p}\n" for t in range(6) for u in (0, 1) for a in (0, 1) for p in ("-", "00ff", "ABcd")).encode()
    for s in ("6 0 0 -", "0 2 0 -", "0 0 2 -", "0 9 0 00", "0 0 7 00", "1 0 0", "1 0 0 - x", "1 0 0 - x y z", "1 0 0 0", "1 0 0 0g", "1 0 0 g0",
              "x 0 0 -", "0 x 0 -", "0 0 x -", "1x 0 0 -", "0 1x 0 -", "0 0 1x -", "  1  1  1   aa  ", "1 0 0 --", "\n\n1 0 0 -\n\n9 0 0 -", "1 0 0 aa\r\n2 0 1 bb\r"):
        yield ["enc"], s.encode() + b"\n"
        yield ["enc"], b"5 1 1 0102\n" + s.encode()
    for n in (1, 127, 128, 129, 255, 256, 257, 4096, 16383, 16384, 65535, 65536, 65537):
        body = bytes((i * 7 + n) & 255 for i in range(n))
        yield ["enc"], b"3 1 0 " + body.hex().encode() + b"\n"
        if n <= 65536:
            yield ["dec"], frame(body, 5, 3) + frame(b"", 1, 0)
    ok = frame(b"hello", 2, 1)
    bads = [frame(b"a", 6), frame(b"a", 7), bytes([0x40]) + ok[1:], bytes([0x80]) + ok[1:], b"\x00", b"\x00\x80\x00", b"\x00\x80\x80\x80\x80\x80\x01",
            b"\x00\xff\xff\xff\xff\x0f", b"\x20\x81\x80\x04", b"\x20\x80\x80\x04", frame(b"ab", ext=True), frame(b"z"*256, ext=False),
            frame(b"ab", bad=1), frame(b"ab", bad=0x8000), frame(b"ab", bad=0x100), *[ok[:i] for i in range(len(ok))]]
    for b in bads:
        yield ["dec"], b
        yield ["dec"], ok + b
    yield ["dec"], b"".join(frame(bytes([i]) * i, i % 6, i % 4) for i in range(40))
    for a in ([], ["x"], ["enc", "x"], ["dec", "x"], ["ENC"]):
        yield a, b""


def vm():
    names = "halt push push16 dup drop add sub mul div mod neg and or xor shl shr not lt eq jmp jz jnz load store print call ret swap over rot".split()
    op = {n: i for i, n in enumerate(names)}
    arg = {"push": "7", "push16": "300", "load": "3", "store": "3", "jmp": "e", "jz": "e", "jnz": "e", "call": "e"}

    def code(s):
        out = b""
        for tok in s.split():
            n, _, v = tok.partition(":")
            out += bytes([op[n]])
            if v:
                out += int(v).to_bytes(1 if n in ("push", "load", "store") else 2, "little")
        return out
    asm = lambda s: (["asm"], s.encode())
    yield asm("".join(f"{n} {arg.get(n, '')}\n" for n in names) + "e: halt\n")
    for n in names:
        yield asm(f"{n} {arg.get(n, '')}\ne: halt")
        yield asm(f"{n}\n" if n in arg else f"{n} 1\n")
    for v in ("0", "255", "256", "257", "511", "4660", "65535", "65536", "0x10", "0xffff", "010", "08", "-1", "+1", "1x", "18446744073709551616", "a"):
        yield asm(f"push {v}\npush16 {v}\n")
        yield asm(f"push16 {v}\n")
        yield asm(f"push {v}\n")
    for v in (0, 14, 15, 16, 255):
        yield asm(f"load {v}\nstore {v}\n")
        yield asm(f"store {v}\n")
    for k in (100, 126, 127, 128, 129, 200, 5000):
        for j in ("jmp", "jz", "jnz", "call"):
            yield asm(f"{j} e\n" + "push 1\n" * k + "e: halt\n")
            yield asm("push 1\n" * k + f"e: {j} e\n")
    for k in (95, 96, 97):
        yield asm("".join(f"L{i}: push {i}\n" for i in range(k)) + f"jmp L{k-1}\njmp L0\n")
    for k in (22, 23, 24, 30):
        yield asm("a" * k + ":\njmp " + "a" * k + "\n")
    for k in (65532, 65535, 65536, 65538):
        q, r = divmod(k, 3)
        yield asm("push16 1\n" * q + "halt\n" * r)
        yield asm("push16 1\n" * q + "halt\n" * r + "e: jmp e\n")
    for s in ("", "\n", "# c\n; c\n", "a:\n", "a:a:halt\n", "1a: halt\n", "_a1: jmp _a1", ": halt\n", "a b: halt\n", "a: halt\na: dup\njmp a\n",
              "jmp nope\n", "jmp 1\n", "jmp\n", "frob\n", "HALT\n", "halt;x\n", "push 1#x\n", "  push\t5  \r\n\thalt\r\n", "push 1 2\n", "\n\n\nfrob", "a:   \n  b:halt\njz b\njnz a",
              "halt " + " " * 249 + "\n", "halt " + " " * 250 + "\n", "halt " + " " * 251 + "\n", "#" * 254, "#" * 255, "#" * 300):
        yield asm(s)
    runs = ["", "halt", "push:9 print halt", "push:9 print", "push16:4660 print halt", "push:3 push:4 swap print print halt",
            "push:3 push:4 over print print print halt", "push:1 push:2 push:3 rot print print print halt",
            "push:1 push:2 push:3 push:4 rot print print print print halt", "push:5 neg print push:0 neg print halt", "push:5 not print push:0 not print halt",
            "push:5 dup mul dup print print halt", "push:1 push:2 drop print halt", "push:7 store:0 load:0 print load:15 print halt",
            "push:7 store:15 load:15 print load:14 print halt", "push:7 store:15 store:16", "load:16 halt", "load:255 halt", "push:1 store:16 halt",
            "call:4 halt push:8 print ret", "call:7 push:1 print halt push:2 print ret", "ret", "call:0", "push:0 jz:6 halt push:1 print halt", "push:1 jz:6 halt push:1 print halt",
            "push:0 jnz:6 halt push:1 print halt", "push:1 jnz:6 halt push:1 print halt", "push:2 jnz:6 halt push:1 print halt",
            "jmp:3", "jmp:4", "jmp:65535", "push:0 jz:5", "push:0 jz:6", "push:1 jz:99 halt", "push:1 jnz:5", "push:1 jnz:6", "push:0 jnz:99 halt", "call:3", "call:4",
            "push:5 store:0 load:0 print load:0 push:1 sub store:0 load:0 jnz:4 halt"]
    for a, b in ((7, 3), (3, 7), (5, 5), (0, 5), (5, 0), (255, 255), (1, 63), (1, 64), (1, 65), (255, 8), (0, 0)):
        for o in ("add", "sub", "mul", "div", "mod", "and", "or", "xor", "shl", "shr", "lt", "eq"):
            runs.append(f"push:{a} push:{b} {o} print halt")
            runs.append(f"push:{a} neg push:{b} {o} print halt")
    for n in names:
        a = {"push": ":1", "load": ":0", "store": ":0", "push16": ":1", "jmp": ":0", "jz": ":0", "jnz": ":0", "call": ":0"}.get(n, "")
        for d in (0, 1, 2, 3):
            if n not in ("jmp", "call"):
                runs.append("push:1 " * d + n + a + " halt")
        for d in (254, 255, 256):
            if n not in ("jmp", "call", "jz", "jnz"):
                runs.append("push:1 " * d + n + a + " print print print halt")
        if a:
            for cut in (1, 2):
                yield ["run"], b"\x01\x01\x01\x01" + code(n + a)[:-cut]
    for d in (62, 63, 64, 65):
        runs.append(" ".join(f"call:{3*(i+1)}" for i in range(d)) + " push:1 print halt")
        runs.append(" ".join(f"push:{i} print call:{7*(i+1)}" for i in range(d)) + " halt")
    for r in runs:
        yield ["run"], code(r)
    yield ["run"], code("push:1 print jmp:300 " + "halt " * 293 + "push:2 print halt")
    yield ["run"], code("push:1 print call:300 push:3 print halt " + "halt " * 288 + "push:2 print ret")
    for b in (30, 31, 127, 128, 255):
        yield ["run"], bytes([1, 5, 24, b])
    for a in ([], ["x"], ["asm", "x"], ["run", "x"]):
        yield a, b""


def crypt():
    data = bytes((i * 73 + 5) & 255 for i in range(9000))
    for k in ("0", "1", "0123456789abcdef", "FEDCBA9876543210", "ffffffffffffffff", "8000000000000000", "abc"):
        for n in (0, 1, 7, 8, 9, 15, 16, 24, 64):
            yield ["enc", k], data[:n]
            yield ["dec", k], data[:n]
    for n in (4095, 4096, 4097, 8192, 8193):
        yield ["enc", "a5"], data[:n]
        yield ["dec", "a5"], data[:n]
    for k in ("", "00000000000000001", "g", "12x4", "/", ":", "@", "G", "`"):
        yield ["enc", k], b"x"
        yield ["dec", k], b"x"
    m = 2**127
    vals = [0, 1, 2, 3, 15, 16, 255, 2**31, 2**32-1, 2**32, 2**63, 2**64-1, 2**64, 2**96-1, 2**96, 2**126, m-1, m-2, m-3, m//3, 0x123456789abcdef0fedcba987654321]
    for a in vals:
        for b in (0, 1, 2, 3, 65537, 2**64+1, m-2, m-1):
            yield ["pow", f"{a:x}", f"{b:x}"], b""
    for h in ("", "g", "8"+"0"*31, "f"*32, "7"+"F"*31, "0"*32, "0"*33, "1"*33, "0"*31+"5"):
        yield ["pow", h, "3"], b""
        yield ["pow", "3", h], b""
    for a in ([], ["x"], ["enc"], ["dec"], ["pow", "1"], ["enc", "1", "2"], ["pow", "1", "2", "3"], ["pow", "1", "2", "3", "4"]):
        yield a, b""


def obj():
    o = lambda s: ([], s.encode())
    full = "new accum\n" * 64
    for ix in ("-1", "0", "1", "62", "63", "64", "65", "1000", "4294967296", "-4294967296", "x", "1x"):
        for pre in ("new scale 3\n", full):
            for c in (f"step {ix} 5", f"reset {ix}", f"info {ix}", f"release {ix}", f"new mix 0 {ix}", f"new mix {ix} 0"):
                yield o(pre + ("release 5\n" if "mix" in c and pre is full else "") + c + "\nstats\n")
    yield o(full + "stats\nnew accum\n")
    yield o(full + "release 7\nrelease 3\nnew offset 1\nnew scale 2\nstats\n")
    base = "new accum\nnew scale 3\n"
    for c in ("new", "new accum 1", "new scale", "new scale 1 2", "new offset", "new offset x", "new scale x", "new mix 0", "new mix 0 1 2", "new mix 0 x", "new mix x 0", "new foo", "step 0", "step 0 1 2",
              "step 0 x", "reset", "reset 0 1", "info", "info 0 1", "release", "release 0 1", "stats 1", "STATS", "bogus", "step 0 9223372036854775808", "step 0 -9223372036854775808",
              "step 0 9223372036854775807", "  step\t0   4  ", "step 0 +4", "step 0 1 2 3 4 5 6 7", "step 0 1 2 3 4 5 6 7 8 9", "", "   "):
        yield o(base + c + "\nstats\n")
        yield o(base + c)
    yield o(base + "new mix 0 1\nnew mix 2 2\ninfo 0\ninfo 1\ninfo 2\ninfo 3\nstep 3 5\nstep 3 5\nreset 3\nstep 3 1\nstep 0 1\nrelease 0\ninfo 1\nstats\nrelease 3\nstats\nrelease 2\nstats\nrelease 1\nstats\n")
    yield o(base + "new mix 0 1\nrelease 0\nrelease 1\nstats\nstep 2 4\ninfo 2\nrelease 2\nstats\nrelease 2\n")
    yield o("new scale 9223372036854775807\nstep 0 3\nnew offset -9223372036854775808\nstep 1 -1\nnew accum\nstep 2 9223372036854775807\nstep 2 1\nreset 2\nstep 2 1\n")
    yield o("new scale -2\r\nstep 0 5\r\nstats\r\n")
    yield o("new mix 0 0\n")
    yield o("new accum\nnew mix 0 0\ninfo 0\nstep 1 3\nstep 1 3\nrelease 1\ninfo 0\nstats\n")
    yield o("")


def exc():
    L = ["", " ", "\t1\t", "0", "65535", "65536", "0065535", "1+2*3", "(1+2)*3", "10-3-2", "100/7/2", "100%7%4", "-7/2", "-7%3", "7/-2", "7%-3", "--5", "-+-5", "- 5", "1/0", "1%0", "5 * 2 / 0", "1/(2-2)",
         "@0", "@1", "@63", "@64", "@65535", "@65536", "@", "@x", "@ 5", "@  64", "@-1", "@5+@6*2", "1+", "1 2", "1+*2", "*1", ")", "(", "(1", "(1))", "()", "1)", "((((1))))", "a", "1a", "1 + a", "/", ":", "2//3",
         "65535*65535", "65535*65535*2", "-65535*65535", "32768*65535+32767", "-32768*65535-32768-65535", "32768*32768*2-1", "(-32768*65536)", "(-32768*65535-32768)/-1", "(-32768*65535-32768)%-1", "(-32768*65535-32768)/1",
         "(-32768*65535-32768)*-1", "1/0+65536", "65536+1/0", "(1/0", "@64+1/0", "1+@64", "1 + (2 * @99)", "9"*30, "1 +", "  1/0", "3 %  0"]
    for k in (10, 11, 12, 13, 22, 23, 24, 25, 26):
        L += ["(" * k + "1" + ")" * k, "-" * k + "1", "+" * k + "1", "1+" + "(" * k + "2" + ")" * k, "(" * k, "-" * k, "(" * k + "@64" + ")" * k]
    for x in L:
        yield [], x.encode() + b"\n"
        yield [], b"1+1\n" + x.encode() + b"\n@64\n2"
    yield [], "\n".join(L).encode()
    yield [], "\r\n".join(L).encode() + b"\r\n"
    yield [], b""
    yield [], b"1/0\n(\n@64\n65536\n"
    yield [], b"(\n1/0\n"
    yield [], b"65536\n(\n"
    yield [], ("(1)*" * 40 + "1\n" + "1+" * 2500 + "1\n").encode()


def sched():
    t = lambda *rows: ([], "".join(f"task {r}\n" for r in rows).encode())
    for r in ("a 0 1 0 1", "a 7 3 1 5", "a 8 1 0 1", "a -1 1 0 1", "a 0 0 0 1", "a 0 1000 0 1", "a 0 1001 0 1", "a 0 2 1000 1", "a 0 2 1001 1", "a 0 2 -1 1", "a 0 2 1 0", "a 0 2 1 1000", "a 0 2 1 1001",
              "abcdefghijklmno 0 2 0 1", "abcdefghijklmnop 0 2 0 1", "a-b 0 1 0 1", "A_9z 0 1 0 1", "Z 0 1 0 1", "a. 0 1 0 1", "a[ 0 1 0 1", "a{ 0 1 0 1", "a@ 0 1 0 1", "a` 0 1 0 1", "a 0 1 0", "a 0 1 0 1 2", "a 0 1 0 1 2 3 4 5", "a x 1 0 1", "a 0 x 0 1",
              "a 0 1 x 1", "a 0 1 0 x", "a 0 1x 0 1", "a 0 5 2 3", "a 0 6 3 1", "a 0 4 4 2", "a 0 4 5 2"):
        yield t(r)
        yield t("ok 1 2 0 1", r)
    for n in (31, 32, 33):
        yield t(*[f"t{i} {i%8} {1+i%5} {i%3} {1+i%7}" for i in range(n)])
        yield t(*[f"t{i} 3 3 1 {40-i}" for i in range(n)])
        yield t(*[f"t{i} 3 3 1 5" for i in range(n)])
    rng = random.Random(3)
    for k in range(40):
        yield t(*[f"t{i} {rng.randrange(8)} {rng.randint(1,12)} {rng.randrange(5)} {rng.randint(1,25)}" for i in range(rng.randint(2, 32))])
    yield t("a 1 3 0 1", "b 1 3 0 1", "c 2 2 1 1")
    yield t("hi 7 4 1 2", "lo 0 4 0 1")
    for s in ("", "\n", "# x\n\n  # y\ntask a 0 1 0 1\n", "  task\ta  0 1 0 1  \r\n", "task", "job a 0 1 0 1\n", "Task a 0 1 0 1\n", "\n\ntask a 9 1 0 1\n", "task a 2147483648 1 0 1\n", "task a 0 1 0 1 #\n"):
        yield [], s.encode()


def gc():
    g = lambda s: ([], s.encode())
    for sl in ("-1", "0", "1", "254", "255", "256", "257", "x", "1x"):
        for c in (f"new {sl} 2", f"set {sl} 5", f"get {sl}", f"link {sl} 0 0", f"link 0 0 {sl}", f"drop {sl}"):
            yield g("new 0 2\nnew 1 1\nnew 255 1\n" + c + "\nstat\ncollect\n")
    for n in (-1, 0, 1, 2, 3, 6, 7, 11, 12, 13):
        yield g(f"new 0 {n}\nstat\nlink 0 {n-1} 0\nstat\nlink 0 {n} 0\n")
        yield g(f"new 0 {n}\nlink 0 {n} 0\n")
    for v in ("0", "4294967295", "4294967296", "-1", "x"):
        yield g(f"new 3 0\nset 3 {v}\nget 3\n")
    for c in ("link 0 0 -1", "link 0 0 -2", "link 0 -1 0", "link 0 0", "link 0 0 0 0", "link x 0 0", "link 0 x 0", "link 0 0 x", "get", "get 0 1", "set 0", "set 0 1 2", "drop", "drop 0 1", "stat 1", "collect 1", "new 5", "new 5 1 1", "zap", "new 5 x", "", "  get\t0  "):
        yield g("new 0 1\n" + c + "\nstat\n")
    yield g("new 0 1\nnew 1 1\nlink 0 0 1\nlink 1 0 0\ndrop 0\ncollect\ndrop 1\ncollect\nstat\n")
    yield g("new 0 1\nlink 0 0 0\ndrop 0\ncollect\nstat\n")
    yield g("new 0 12\n" + "".join(f"new {i} 0\nlink 0 {i-1} {i}\ndrop {i}\n" for i in range(1, 13)) + "collect\nlink 0 3 -1\nlink 0 11 -1\ncollect\nstat\ndrop 0\ncollect\n")
    yield g("new 0 2\nnew 1 2\nnew 2 0\nlink 0 0 2\nlink 0 1 2\nlink 1 0 2\nlink 1 1 0\ndrop 2\ndrop 0\ncollect\nstat\nlink 1 1 -1\ncollect\nstat\n")
    for k in (511, 512, 513):
        yield g("new 0 3\n" * k + "stat\ncollect\nstat\nnew 9 7\nstat\n")
    yield g("".join(f"new {i} 1\n" for i in range(256)) + "".join(f"link {i} 0 {i+1}\n" for i in range(255)) + "".join(f"drop {i}\n" for i in range(1, 256)) + "collect\nstat\ndrop 0\ncollect\n")
    yield g("new 0 1\nset 0 9\nnew 0 0\nget 0\ncollect\nstat\nnew 1 2\nget 1\n")
    yield g("new 0 1\r\nset 0 9\r\nget 0\r\n")
    yield g("")


def dsp():
    s = lambda v: " ".join(map(str, v)).encode()
    edge = [32767, -32768] * 6 + [0, 1, -1, 16384, -16384, 12345]
    for n in range(0, 10):
        yield ["fir", *[str(1000 * (i + 1)) for i in range(n)]], s(edge)
        yield ["fir", *["32767"] * n], s(edge)
        yield ["fir", *["-32768"] * n], s(edge)
    for c in ("32767", "-32768", "32768", "-32769", "x", "1x", "", "+5", "0" * 22 + "7", "0" * 23 + "7", "99999999999"):
        yield ["fir", c], b"1000 -1000 3"
        yield ["iir", c, "0", "0", "0", "0"], b"1000 -1000 3"
        yield ["iir", "8192", "0", "0", "0", c], b"1000 -1000 3"
        yield ["fir", "16384"], (b"5 " + c.encode() + b" 6")
        yield ["fft", "2"], (b"5 " + c.encode())
    for c in ("16384 0 0 0 0", "8192 4096 2048 -8192 4096", "32767 32767 32767 -32768 -32768", "-32768 -32768 -32768 32767 32767", "1 1 1 1 1", "16384 -32768 16384 -31130 14746", "8192 8192 8192 32767 -16384"):
        yield ["iir", *c.split()], s(edge + [100] * 40)
        yield ["iir", *c.split()], b""
        yield ["iir", *c.split()][:-1], b"1"
        yield ["iir", *c.split(), "1"], b"1"
    for n in (1, 2, 4, 8, 16, 64, 256, 1024, 2048, 3, 6, 0, -2):
        for v in ([32767] * max(n, 1), [-32768] * max(n, 1), [32767, -32768] * max(n // 2, 1), [1] + [0] * max(n - 1, 0), [(i * 7919) % 65536 - 32768 for i in range(max(n, 1))]):
            yield ["fft", str(n)], s(v[:1100])
    yield ["fft", "8"], s(range(7))
    yield ["fft", "8"], s(range(9))
    yield ["fft", "x"], b""
    yield ["fft", "8x"], s(range(8))
    yield ["fft"], b""
    yield ["fft", "8", "8"], s(range(8))
    yield ["fir", "16384"], b"\t1\r\n 2\n\n3 "
    yield ["fir", "16384"], b""
    for n in (99999, 100000, 100001):
        yield ["fir", "32767", "1"], b"3\n" * n
        yield ["iir", "8192", "1", "1", "1", "1"], b"3\n" * n
    for a in ([], ["x"], ["fir"], ["FIR", "1"]):
        yield a, b"1"


def pack(ref):
    rng = random.Random(5)
    noise = bytes(rng.randrange(256) for _ in range(9000))
    raws = [b"", b"a", b"ab", noise[:300], noise, bytes(range(256)), bytes(range(256)) * 20, b"ab" * 500, b"\0" * 5000]
    raws += [b"x" * n for n in (2, 3, 4, 5, 17, 18, 19, 20, 21, 36, 37, 255, 256, 257)]
    raws += [noise[:m] + b"|" + noise[:m] for m in (2, 3, 4, 17, 18, 19, 40)]
    raws += [noise[:20] + bytes([7]) * 1 + noise[100:100 + d] + noise[:20] for d in (4073, 4074, 4075, 4076, 4077, 4094, 4095, 4096)]
    # Fibonacci-like frequencies push code lengths against the 15-bit cap.
    fib, a, b = [], 1, 1
    for i in range(21):
        fib += [i * 11] * a
        a, b = b, a + b
    rng.shuffle(fib)
    raws += [bytes(fib), b"the quick brown fox " * 9 + b"jumps"]
    for r in raws:
        yield ["c"], r
        z = lr.run(ref, "p09_pack", ["c"], r)[0]
        yield ["d"], z
        yield ["d"], z + b"\0"
        yield ["d"], z[:-1]
    z = lr.run(ref, "p09_pack", ["c"], b"abracadabra " * 12 + noise[:30])[0]
    for i in [*range(0, 14), 267, 268, 269, len(z) // 2 + 134, len(z) - 2, len(z) - 1]:
        yield ["d"], z[:i]
    for i in [*range(0, 14), 44, 109, 140, 266, 267, 268, 269, 275, 290, len(z) - 1]:
        for v in (0, 1, 15, 16, 255, z[i] ^ 1, z[i] ^ 128):
            yield ["d"], z[:i] + bytes([v]) + z[i+1:]
    for a in ([], ["x"], ["cd"], ["c", "d"], ["C"]):
        yield a, b"q"


GEN = dict(p00_calib=calib, p01_wire=wire, p02_vm=vm, p03_crypt=crypt, p04_obj=obj, p05_exc=exc, p06_sched=sched, p07_gc=gc, p08_dsp=dsp, p09_pack=pack)


def make(prog):
    gen = GEN[prog]
    with tempfile.TemporaryDirectory() as tmp:
        ref = lr.build(prog, Path(tmp) / "ref")
        # ucontext stacks confuse ASan, so p06 is checked with UBSan alone.
        san = "undefined" if prog == "p06_sched" else "address,undefined"
        chk = lr.build(prog, Path(tmp) / "san", flags=("-g", "-fsanitize=" + san))
        unique = {}
        for argv, data in (gen(ref) if prog == "p09_pack" else gen()):
            unique.setdefault((tuple(argv), data), None)
        rows, dropped = [], 0
        for key in unique:
            o, e, _ = lr.run(ref, prog, *key)
            err = lr.run(chk, prog, *key, timeout=20)[2]
            # These three run strlen past the input buffer if the final newline is missing.
            unterminated = prog in lr.UNTERMINATED and key[1] and not key[1].endswith(b"\n")
            if unterminated or b"runtime error" in err or b"ERROR: AddressSanitizer" in err or e == 124 or e < 0:
                dropped += 1
            else:
                rows.append((key, o, e))
    lines = [json.dumps(dict(format="decompbench-fuzz-v1", prog=prog, count=len(rows), source="tools/extra_cases.py"))]
    lines += [json.dumps(dict(i=i, a=list(k[0]), n=base64.b64encode(k[1]).decode(), o=base64.b64encode(o).decode(), e=e))
              for i, (k, o, e) in enumerate(rows)]
    (OUT / f"{prog}.jsonl.gz").write_bytes(gzip.compress(("\n".join(lines) + "\n").encode(), mtime=0))
    return f"{prog} kept {len(rows)} dropped {dropped}"


if __name__ == "__main__":
    OUT.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(4) as ex:
        for line in ex.map(make, GEN):
            print(line, flush=True)
