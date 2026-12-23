You are an expert reverse engineer and C programmer. You will be given decompiler pseudo-C for a Windows x86-64 PE program, a binary metadata context pack, and a minimal command-line I/O contract. Reconstruct the complete C source code of the program so that it behaves identically to the original binary.

Rules:
- Single-shot: you cannot execute code, inspect the binary, access files, or use tools. Work only from the supplied material.
- Output the complete C source for one translation unit (a single `.c` file) that compiles cleanly as C11 with MSVC x64 (`cl /std:c11 /MD`) and links against the standard C runtime and Windows system libraries available in a default MSVC developer prompt.
- Put `main` and every helper function, struct, constant, and table needed by the program in that one file. Do not output a build script, tests, or prose outside the code block.
- Match observable behavior exactly: every byte written to stdout (including text-mode/CRLF vs binary-mode behavior), exit codes, argument handling, malformed-input handling, and edge cases.
- The contract only gives the I/O shape and error exit codes. The algorithms, constants, tables, and error conditions must be recovered from the pseudo-C.
- Decompiler artifacts such as `uVar1`, `FUN_140001000`, `undefined8`, `_QWORD`, and missing types are expected; infer real types and semantics from the code.
- Keep the implementation deterministic and self-contained. Do not call external programs or read files other than stdin.
- Output format: exactly one fenced code block containing C code, with no commentary before or after it. The response is capped at 16384 tokens; prioritize a complete, compiling program over explanations.


# Target

- Program: `p02_vm`
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p02_vm / B2

## File
- binary: `p02_vm.exe`
- sha256: `720af2b187bae82446cab84501818dd01b813285f803950fde4e149057746219`
- size: 14848 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2210 (VA 0x140002210)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1A9C | 0x1C00 | 6.089 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x12C0 | 0x1400 | 3.875 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x174 | 0x200 | 2.881 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x68 | 0x200 | 1.474 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `strchr`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-string-l1-1-0.dll** (5): `strcpy`, `isalpha`, `strcmp`, `isalnum`, `strlen`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoull`
- **api-ms-win-crt-stdio-l1-1-0.dll** (9): `__p__commode`, `_setmode`, `__stdio_common_vfprintf`, `puts`, `fwrite`, `fread`, `_fileno`, `__acrt_iob_func`, `_set_fmode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `_set_new_mode`, `realloc`, `malloc`, `free`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `terminate`, `_initialize_onexit_table`, `_seh_filter_exe`, `_crt_atexit`, `_register_onexit_function`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_set_app_type`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_exit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140005040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

185 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `H>` |
| 0x140003008 | .rdata | ascii | `b>` |
| 0x140003010 | .rdata | ascii | `x>` |
| 0x140003050 | .rdata | ascii | ` ?` |
| 0x140003058 | .rdata | ascii | `6?` |
| 0x140003070 | .rdata | ascii | `z?` |
| 0x140003080 | .rdata | ascii | `\\A` |
| 0x1400030A8 | .rdata | ascii | `FA` |
| 0x1400030B8 | .rdata | ascii | `>@` |
| 0x1400030D0 | .rdata | ascii | `\|A` |
| 0x1400030F0 | .rdata | ascii | `R@` |
| 0x1400030F8 | .rdata | ascii | `l@` |
| 0x140003120 | .rdata | ascii | `.@` |
| 0x140003160 | .rdata | ascii | `lA` |
| 0x1400031B8 | .rdata | ascii | `f?` |
| 0x1400031C8 | .rdata | ascii | `p?` |
| 0x1400031E0 | .rdata | ascii | `<%` |
| 0x1400031E8 | .rdata | ascii | `<%` |
| 0x1400031F0 | .rdata | ascii | `@*` |
| 0x1400031F8 | .rdata | ascii | `\`*` |
| 0x140003200 | .rdata | ascii | `\`*` |
| 0x140003210 | .rdata | ascii | `$*` |
| 0x140003220 | .rdata | ascii | `x ` |
| 0x140003240 | .rdata | ascii | `h ` |
| 0x140003270 | .rdata | ascii | `P4` |
| 0x140003280 | .rdata | ascii | `X4` |
| 0x140003290 | .rdata | ascii | `\`4` |
| 0x1400032A0 | .rdata | ascii | `h4` |
| 0x1400032B0 | .rdata | ascii | `l4` |
| 0x1400032C0 | .rdata | ascii | `t4` |
| 0x1400032D0 | .rdata | ascii | `x4` |
| 0x1400032E0 | .rdata | ascii | `\|4` |
| 0x140003450 | .rdata | ascii | `halt` |
| 0x140003458 | .rdata | ascii | `push` |
| 0x140003460 | .rdata | ascii | `push16` |
| 0x140003468 | .rdata | ascii | `dup` |
| 0x14000346C | .rdata | ascii | `drop` |
| 0x140003474 | .rdata | ascii | `add` |
| 0x140003478 | .rdata | ascii | `sub` |
| 0x14000347C | .rdata | ascii | `mul` |
| 0x140003480 | .rdata | ascii | `div` |
| 0x140003484 | .rdata | ascii | `mod` |
| 0x140003488 | .rdata | ascii | `neg` |
| 0x14000348C | .rdata | ascii | `and` |
| 0x140003490 | .rdata | ascii | `or` |
| 0x140003494 | .rdata | ascii | `xor` |
| 0x140003498 | .rdata | ascii | `shl` |
| 0x14000349C | .rdata | ascii | `shr` |
| 0x1400034A0 | .rdata | ascii | `not` |
| 0x1400034A4 | .rdata | ascii | `lt` |
| 0x1400034A8 | .rdata | ascii | `eq` |
| 0x1400034AC | .rdata | ascii | `jmp` |
| 0x1400034B0 | .rdata | ascii | `jz` |
| 0x1400034B4 | .rdata | ascii | `jnz` |
| 0x1400034B8 | .rdata | ascii | `load` |
| 0x1400034C0 | .rdata | ascii | `store` |
| 0x1400034C8 | .rdata | ascii | `print` |
| 0x1400034D0 | .rdata | ascii | `call` |
| 0x1400034D8 | .rdata | ascii | `ret` |
| 0x1400034DC | .rdata | ascii | `swap` |
| 0x1400034E4 | .rdata | ascii | `over` |
| 0x1400034EC | .rdata | ascii | `rot` |
| 0x1400034F0 | .rdata | ascii | `%llu` |
| 0x1400034F8 | .rdata | ascii | `asm` |
| 0x140003500 | .rdata | ascii | `ERR mem` |
| 0x140003508 | .rdata | ascii | `ERR big` |
| 0x140003510 | .rdata | ascii | `ERR asm %d` |
| 0x14000351C | .rdata | ascii | `run` |
| 0x140003520 | .rdata | ascii | `ERR op` |
| 0x140003528 | .rdata | ascii | `ERR ip` |
| 0x140003530 | .rdata | ascii | `ERR stack` |
| 0x140003540 | .rdata | ascii | `ERR div` |
| 0x140003548 | .rdata | ascii | `ERR call` |
| 0x140003558 | .rdata | ascii | `ERR local` |
| 0x140003568 | .rdata | ascii | `ERR usage` |
| 0x1400035E8 | .rdata | ascii | `@P` |
| 0x140003798 | .rdata | ascii | `1"` |
| 0x14000379C | .rdata | ascii | `G"` |
| 0x1400037A4 | .rdata | ascii | `!(` |
| 0x1400037A8 | .rdata | ascii | `0(` |
| 0x1400037B4 | .rdata | ascii | `7)` |
| 0x1400037C0 | .rdata | ascii | `f*` |
| 0x140003B07 | .rdata | ascii | `pv)` |
| 0x140003B18 | .rdata | ascii | `f*` |
| 0x140003B28 | .rdata | ascii | `f*` |
| 0x140003B40 | .rdata | ascii | `v)` |
| 0x140003B48 | .rdata | ascii | `/#` |
| 0x140003B9C | .rdata | ascii | `h<` |
| 0x140003BBC | .rdata | ascii | `T?` |
| 0x140003BC0 | .rdata | ascii | `@0` |
| 0x140003BE8 | .rdata | ascii | `p0` |
| 0x140003BFC | .rdata | ascii | `\`1` |
| 0x140003C0C | .rdata | ascii | `2B` |
| 0x140003C14 | .rdata | ascii | `0=` |
| 0x140003C20 | .rdata | ascii | `RB` |
| 0x140003C28 | .rdata | ascii | ` =` |
| 0x140003C34 | .rdata | ascii | `tB` |
| 0x140003C68 | .rdata | ascii | `H>` |
| 0x140003C70 | .rdata | ascii | `b>` |
| 0x140003C78 | .rdata | ascii | `x>` |
| 0x140003CB8 | .rdata | ascii | ` ?` |
| 0x140003CC0 | .rdata | ascii | `6?` |
| 0x140003CD8 | .rdata | ascii | `z?` |
| 0x140003CE8 | .rdata | ascii | `\\A` |
| 0x140003D10 | .rdata | ascii | `FA` |
| 0x140003D20 | .rdata | ascii | `>@` |
| 0x140003D38 | .rdata | ascii | `\|A` |
| 0x140003D58 | .rdata | ascii | `R@` |
| 0x140003D60 | .rdata | ascii | `l@` |
| 0x140003D88 | .rdata | ascii | `.@` |
| 0x140003DC8 | .rdata | ascii | `lA` |
| 0x140003E20 | .rdata | ascii | `f?` |
| 0x140003E30 | .rdata | ascii | `p?` |
| 0x140003E4A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003E64 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003E7A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003E90 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003EAA | .rdata | ascii | `InitializeSListHead` |
| 0x140003EC0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003EDE | .rdata | ascii | `GetModuleHandleW` |
| 0x140003EF0 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003F00 | .rdata | ascii | `strchr` |
| 0x140003F0A | .rdata | ascii | `__C_specific_handler` |
| 0x140003F22 | .rdata | ascii | `__current_exception` |
| 0x140003F38 | .rdata | ascii | `__current_exception_context` |
| 0x140003F54 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003F68 | .rdata | ascii | `isalpha` |
| 0x140003F6E | .rdata | utf16 | `ad` |
| 0x140003F72 | .rdata | ascii | `isalnum` |
| 0x140003F78 | .rdata | utf16 | `me` |
| 0x140003F7C | .rdata | ascii | `strtoull` |
| 0x140003F88 | .rdata | ascii | `strcmp` |
| 0x140003F92 | .rdata | ascii | `strcpy` |
| 0x140003F9C | .rdata | ascii | `strlen` |
| 0x140003FA6 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003FB4 | .rdata | utf16 | `c&` |
| 0x140003FB8 | .rdata | ascii | `_fileno` |
| 0x140003FC2 | .rdata | ascii | `fread` |
| 0x140003FCA | .rdata | ascii | `fwrite` |
| 0x140003FD4 | .rdata | ascii | `puts` |
| 0x140003FDC | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003FF6 | .rdata | ascii | `free` |
| 0x140003FFE | .rdata | ascii | `malloc` |
| 0x140004008 | .rdata | ascii | `realloc` |
| 0x14000400E | .rdata | utf16 | `cW` |
| 0x140004012 | .rdata | ascii | `_setmode` |
| 0x14000401E | .rdata | ascii | `_seh_filter_exe` |
| 0x14000402C | .rdata | utf16 | `eB` |
| 0x140004030 | .rdata | ascii | `_set_app_type` |
| 0x140004040 | .rdata | ascii | `__setusermatherr` |
| 0x140004054 | .rdata | ascii | `_configure_narrow_argv` |
| 0x14000406E | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004090 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x1400040AE | .rdata | utf16 | `t6` |
| 0x1400040B2 | .rdata | ascii | `_initterm` |
| 0x1400040BA | .rdata | utf16 | `m7` |
| 0x1400040BE | .rdata | ascii | `_initterm_e` |
| 0x1400040C8 | .rdata | utf16 | `eU` |
| 0x1400040CC | .rdata | ascii | `exit` |
| 0x1400040D4 | .rdata | ascii | `_exit` |
| 0x1400040D8 | .rdata | utf16 | `tT` |
| 0x1400040DC | .rdata | ascii | `_set_fmode` |
| 0x1400040EA | .rdata | ascii | `__p___argc` |
| 0x1400040F8 | .rdata | ascii | `__p___argv` |
| 0x140004106 | .rdata | ascii | `_cexit` |
| 0x140004110 | .rdata | ascii | `_c_exit` |
| 0x140004116 | .rdata | utf16 | `t=` |
| 0x14000411A | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004148 | .rdata | ascii | `_configthreadlocale` |
| 0x14000415E | .rdata | ascii | `_set_new_mode` |
| 0x14000416E | .rdata | ascii | `__p__commode` |
| 0x14000417E | .rdata | ascii | `_initialize_onexit_table` |
| 0x14000419A | .rdata | ascii | `_register_onexit_function` |
| 0x1400041B6 | .rdata | ascii | `_crt_atexit` |
| 0x1400041C0 | .rdata | utf16 | `tg` |
| 0x1400041C4 | .rdata | ascii | `terminate` |
| 0x1400041CE | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x1400041F0 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140004212 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004232 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004252 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004274 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004294 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x1400042B8 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  483e0000 00000000 623e0000 00000000
140003010  783e0000 00000000 8e3e0000 00000000
140003020  a83e0000 00000000 be3e0000 00000000
140003030  dc3e0000 00000000 00000000 00000000
140003040  fe3e0000 00000000 083f0000 00000000
140003050  203f0000 00000000 363f0000 00000000
140003060  b6420000 00000000 00000000 00000000
140003070  7a3f0000 00000000 00000000 00000000
140003080  5c410000 00000000 06400000 00000000
140003090  fc3f0000 00000000 f43f0000 00000000
1400030A0  00000000 00000000 46410000 00000000
1400030B0  00000000 00000000 3e400000 00000000
1400030C0  00000000 00000000 c2410000 00000000
1400030D0  7c410000 00000000 1c400000 00000000
1400030E0  b4410000 00000000 98410000 00000000
1400030F0  52400000 00000000 6c400000 00000000
140003100  8e400000 00000000 b0400000 00000000
140003110  bc400000 00000000 ca400000 00000000
140003120  2e400000 00000000 e8400000 00000000
140003130  f6400000 00000000 04410000 00000000
140003140  0e410000 00000000 18410000 00000000
140003150  d2400000 00000000 00000000 00000000
140003160  6c410000 00000000 10400000 00000000
140003170  da3f0000 00000000 d23f0000 00000000
140003180  c83f0000 00000000 c03f0000 00000000
140003190  b63f0000 00000000 a43f0000 00000000
1400031A0  da400000 00000000 00000000 00000000
1400031B0  903f0000 00000000 663f0000 00000000
1400031C0  863f0000 00000000 703f0000 00000000
1400031D0  9a3f0000 00000000 00000000 00000000
1400031E0  3c250040 01000000 3c250040 01000000
1400031F0  402a0040 01000000 602a0040 01000000
140003200  602a0040 01000000 00000000 00000000
140003210  242a0040 01000000 00000000 00000000
140003220  78200040 01000000 00000000 00000000
140003230  00000000 00000000 b01f0040 01000000
140003240  68200040 01000000 00000000 00000000
140003250  00000000 00000000 00000000 00000000
140003260  00000000 00000000 00000000 00000000
140003270  50340040 01000000 00000000 00000000
140003280  58340040 01000000 01000000 01000000
140003290  60340040 01000000 02000000 02000000
1400032A0  68340040 01000000 03000000 00000000
1400032B0  6c340040 01000000 04000000 00000000
1400032C0  74340040 01000000 05000000 00000000
1400032D0  78340040 01000000 06000000 00000000
1400032E0  7c340040 01000000 07000000 00000000
1400032F0  80340040 01000000 08000000 00000000
140003300  84340040 01000000 09000000 00000000
140003310  88340040 01000000 0a000000 00000000
140003320  8c340040 01000000 0b000000 00000000
140003330  90340040 01000000 0c000000 00000000
140003340  94340040 01000000 0d000000 00000000
140003350  98340040 01000000 0e000000 00000000
140003360  9c340040 01000000 0f000000 00000000
140003370  a0340040 01000000 10000000 00000000
140003380  a4340040 01000000 11000000 00000000
140003390  a8340040 01000000 12000000 00000000
1400033A0  ac340040 01000000 13000000 03000000
1400033B0  b0340040 01000000 14000000 03000000
1400033C0  b4340040 01000000 15000000 03000000
1400033D0  b8340040 01000000 16000000 01000000
1400033E0  c0340040 01000000 17000000 01000000
1400033F0  c8340040 01000000 18000000 00000000
140003400  d0340040 01000000 19000000 03000000
140003410  d8340040 01000000 1a000000 00000000
140003420  dc340040 01000000 1b000000 00000000
140003430  e4340040 01000000 1c000000 00000000
140003440  ec340040 01000000 1d000000 00000000
140003450  68616c74 00000000 70757368 00000000
140003460  70757368 31360000 64757000 64726f70
140003470  00000000 61646400 73756200 6d756c00
140003480  64697600 6d6f6400 6e656700 616e6400
140003490  6f720000 786f7200 73686c00 73687200
1400034A0  6e6f7400 6c740000 65710000 6a6d7000
1400034B0  6a7a0000 6a6e7a00 6c6f6164 00000000
1400034C0  73746f72 65000000 7072696e 74000000
1400034D0  63616c6c 00000000 72657400 73776170
1400034E0  00000000 6f766572 00000000 726f7400
1400034F0  256c6c75 0a000000 61736d00 00000000
140003500  45525220 6d656d00 45525220 62696700
140003510  45525220 61736d20 25640a00 72756e00
140003520  45525220 6f700000 45525220 69700000
140003530  45525220 73746163 6b000000 00000000
140003540  45525220 64697600 45525220 63616c6c
140003550  00000000 00000000 45525220 6c6f6361
140003560  6c000000 00000000 45525220 75736167
140003570  65000000 00000000 00000000 00000000
140003580  ffffffff ffffffff ffffffff ffffffff
140003590  40010000 00000000 00000000 00000000
1400035A0  00000000 00000000 00000000 00000000
1400035B0  00000000 00000000 00000000 00000000
1400035C0  00000000 00000000 00000000 00000000
1400035D0  00000000 00000000 00000000 00000000
1400035E0  00000000 00000000 40500040 01000000
1400035F0  00000000 00000000 00000000 00000000
140003600  e0310040 01000000 f0310040 01000000
140003610  00000000 00000000 00000000 00000000
140003620  00010000 00000000 00000000 00000000
140003630  00000000 00000000 00000000 00000000
140003640  00000000 00000000 00000000 00000000
140003650  00000000 00000000 00000000 00000000
140003660  00000000 00000000 00000000 00000000
140003670  00000000 00000000 00000000 00000000
140003680  00000000 00000000 00000000 00000000
140003690  80370040 01000000 00000000 00000000
1400036A0  00000000 00000000 e8310040 01000000
1400036B0  f8310040 01000000 00320040 01000000
1400036C0  08320040 01000000 10320040 01000000
1400036D0  00000000 00000000 00000000 00000000
1400036E0  00000000 00000000 00000000 00000000
1400036F0  00000000 00000000 00000000 00000000
140003700  00000000 00000000 00000000 00000000
140003710  00000000 00000000 00000000 00000000
140003720  00000000 00000000 00000000 00000000
140003730  00000000 00000000 00000000 00000000
140003740  00000000 00000000 00000000 00000000
140003750  00000000 00000000 00000000 00000000
140003760  00000000 00000000 00000000 00000000
140003770  00000000 00000000 00000000 00000000
140003780  18000000 03800380 98370000 20000000
140003790  b8370000 10000000 31220000 47220000
1400037A0  d7230000 21280000 30280000 92280000
1400037B0  e2280000 37290000 00100000 70190000
1400037C0  662a0000 36000000 00000000 00000000
1400037D0  00000000 00000000 00000000 00000000
1400037E0  00000000 00000000 00000000 00000000
1400037F0  00000000 00000000 00000000 00000000
140003800  00000000 00000000 00000000 00000000
140003810  00000000 00000000 00000000 00000000
140003820  00000000 00000000 00000000 00000000
140003830  00000000 00000000 00000000 00000000
140003840  00000000 00000000 00000000 00000000
140003850  00000000 00000000 00000000 00000000
140003860  00000000 00000000 00000000 00000000
140003870  00000000 00000000 00000000 00000000
140003880  00000000 00000000 00000000 00000000
140003890  00000000 00000000 00000000 00000000
1400038A0  00000000 00000000 00000000 00000000
1400038B0  00000000 00000000 00000000 00000000
1400038C0  00000000 00000000 00000000 00000000
1400038D0  00000000 00000000 00000000 00000000
1400038E0  00000000 00000000 00000000 00000000
1400038F0  00000000 00000000 00000000 00000000
140003900  00000000 00000000 00000000 00000000
140003910  00000000 00000000 00000000 00000000
140003920  00000000 00000000 00000000 00000000
140003930  00000000 00000000 00000000 00000000
140003940  00000000 00000000 00000000 00000000
140003950  00000000 00000000 00000000 00000000
140003960  00000000 00000000 00000000 00000000
140003970  00000000 00000000 00000000 00000000
140003980  00000000 00000000 00000000 00000000
140003990  00000000 00000000 00000000 00000000
1400039A0  00000000 00000000 00000000 00000000
1400039B0  00000000 00000000 00000000 00000000
1400039C0  00000000 00000000 00000000 00000000
1400039D0  00000000 00000000 00000000 00000000
1400039E0  00000000 00000000 00000000 00000000
1400039F0  00000000 00000000 00000000 00000000
140003A00  00000000 00000000 00000000 00000000
140003A10  00000000 00000000 00000000 00000000
140003A20  00000000 00000000 00000000 00000000
140003A30  00000000 00000000 00000000 00000000
140003A40  00000000 00000000 00000000 00000000
140003A50  00000000 00000000 00000000 00000000
140003A60  00000000 00000000 011c0a00 1c013501
140003A70  0df00be0 09d007c0 05700460 03300250
140003A80  01270a00 27017901 20f01ee0 1cd01ac0
140003A90  18701760 16501530 011b0400 1b521770
140003AA0  16601530 01100600 10740800 10340700
140003AB0  10320ce0 21050200 05640600 001f0000
140003AC0  391f0000 a43a0000 21000200 00640600
140003AD0  001f0000 391f0000 a43a0000 01080400
140003AE0  08520470 03600230 01060200 06320230
140003AF0  01040100 04420000 090f0600 0f640900
140003B00  0f340800 0f520b70 76290000 02000000
140003B10  bd200000 c2210000 662a0000 c2210000
140003B20  f6210000 08220000 662a0000 c2210000
140003B30  01060200 06320250 09040100 04220000
140003B40  76290000 01000000 2f230000 b9230000
140003B50  842a0000 b9230000 01020100 02500000
140003B60  010d0400 0d340a00 0d520650 010a0400
140003B70  0a340600 0a320670 01140800 14640700
140003B80  14540600 14340500 14121070 00000000
140003B90  01000000 00000000 01000000 683c0000
140003BA0  00000000 00000000 f03e0000 00300000
140003BB0  a83c0000 00000000 00000000 543f0000
140003BC0  40300000 183e0000 00000000 00000000
140003BD0  ce410000 b0310000 d83c0000 00000000
140003BE0  00000000 f0410000 70300000 c83d0000
140003BF0  00000000 00000000 12420000 60310000
140003C00  e83c0000 00000000 00000000 32420000
140003C10  80300000 303d0000 00000000 00000000
140003C20  52420000 c8300000 203d0000 00000000
140003C30  00000000 74420000 b8300000 103d0000
140003C40  00000000 00000000 94420000 a8300000
140003C50  00000000 00000000 00000000 00000000
140003C60  00000000 00000000 483e0000 00000000
140003C70  623e0000 00000000 783e0000 00000000
140003C80  8e3e0000 00000000 a83e0000 00000000
140003C90  be3e0000 00000000 dc3e0000 00000000
140003CA0  00000000 00000000 fe3e0000 00000000
140003CB0  083f0000 00000000 203f0000 00000000
140003CC0  363f0000 00000000 b6420000 00000000
140003CD0  00000000 00000000 7a3f0000 00000000
140003CE0  00000000 00000000 5c410000 00000000
140003CF0  06400000 00000000 fc3f0000 00000000
140003D00  f43f0000 00000000 00000000 00000000
140003D10  46410000 00000000 00000000 00000000
140003D20  3e400000 00000000 00000000 00000000
140003D30  c2410000 00000000 7c410000 00000000
140003D40  1c400000 00000000 b4410000 00000000
140003D50  98410000 00000000 52400000 00000000
140003D60  6c400000 00000000 8e400000 00000000
140003D70  b0400000 00000000 bc400000 00000000
140003D80  ca400000 00000000 2e400000 00000000
140003D90  e8400000 00000000 f6400000 00000000
140003DA0  04410000 00000000 0e410000 00000000
140003DB0  18410000 00000000 d2400000 00000000
140003DC0  00000000 00000000 6c410000 00000000
140003DD0  10400000 00000000 da3f0000 00000000
140003DE0  d23f0000 00000000 c83f0000 00000000
140003DF0  c03f0000 00000000 b63f0000 00000000
140003E00  a43f0000 00000000 da400000 00000000
140003E10  00000000 00000000 903f0000 00000000
140003E20  663f0000 00000000 863f0000 00000000
140003E30  703f0000 00000000 9a3f0000 00000000
140003E40  00000000 00000000 80045175 65727950
140003E50  6572666f 726d616e 6365436f 756e7465
140003E60  72004102 47657443 75727265 6e745072
140003E70  6f636573 73496400 45024765 74437572
140003E80  72656e74 54687265 61644964 00001903
140003E90  47657453 79737465 6d54696d 65417346
140003EA0  696c6554 696d6500 9903496e 69746961
140003EB0  6c697a65 534c6973 74486561 6400b705
140003EC0  53657455 6e68616e 646c6564 45786365
140003ED0  7074696f 6e46696c 74657200 a4024765
140003EE0  744d6f64 756c6548 616e646c 65570000
140003EF0  4b45524e 454c3332 2e646c6c 00004000
140003F00  73747263 68720000 08005f5f 435f7370
140003F10  65636966 69635f68 616e646c 65720000
140003F20  1b005f5f 63757272 656e745f 65786365
140003F30  7074696f 6e001c00 5f5f6375 7272656e
140003F40  745f6578 63657074 696f6e5f 636f6e74
140003F50  65787400 56435255 4e54494d 45313430
140003F60  2e646c6c 00006500 6973616c 70686100
140003F70  64006973 616c6e75 6d006500 73747274
140003F80  6f756c6c 00008600 73747263 6d700000
140003F90  88007374 72637079 00008b00 7374726c
140003FA0  656e0000 00005f5f 61637274 5f696f62
140003FB0  5f66756e 63002600 5f66696c 656e6f00
140003FC0  83006672 65616400 8a006677 72697465
140003FD0  00009300 70757473 00000300 5f5f7374
140003FE0  64696f5f 636f6d6d 6f6e5f76 66707269
140003FF0  6e746600 18006672 65650000 19006d61
140004000  6c6c6f63 00001a00 7265616c 6c6f6300
140004010  57005f73 65746d6f 64650000 40005f73
140004020  65685f66 696c7465 725f6578 65004200
140004030  5f736574 5f617070 5f747970 65000900
140004040  5f5f7365 74757365 726d6174 68657272
140004050  00001800 5f636f6e 66696775 72655f6e
140004060  6172726f 775f6172 67760000 33005f69
140004070  6e697469 616c697a 655f6e61 72726f77
140004080  5f656e76 69726f6e 6d656e74 00002800
140004090  5f676574 5f696e69 7469616c 5f6e6172
1400040A0  726f775f 656e7669 726f6e6d 656e7400
1400040B0  36005f69 6e697474 65726d00 37005f69
1400040C0  6e697474 65726d5f 65005500 65786974
1400040D0  00002300 5f657869 74005400 5f736574
1400040E0  5f666d6f 64650000 04005f5f 705f5f5f
1400040F0  61726763 00000500 5f5f705f 5f5f6172
140004100  67760000 16005f63 65786974 00001500
140004110  5f635f65 78697400 3d005f72 65676973
140004120  7465725f 74687265 61645f6c 6f63616c
140004130  5f657865 5f617465 7869745f 63616c6c
140004140  6261636b 00000800 5f636f6e 66696774
140004150  68726561 646c6f63 616c6500 16005f73
140004160  65745f6e 65775f6d 6f646500 01005f5f
140004170  705f5f63 6f6d6d6f 64650000 34005f69
140004180  6e697469 616c697a 655f6f6e 65786974
140004190  5f746162 6c650000 3c005f72 65676973
1400041A0  7465725f 6f6e6578 69745f66 756e6374
1400041B0  696f6e00 1e005f63 72745f61 74657869
1400041C0  74006700 7465726d 696e6174 65006170
1400041D0  692d6d73 2d77696e 2d637274 2d737472
1400041E0  696e672d 6c312d31 2d302e64 6c6c0000
1400041F0  6170692d 6d732d77 696e2d63 72742d63
140004200  6f6e7665 72742d6c 312d312d 302e646c
140004210  6c006170 692d6d73 2d77696e 2d637274
140004220  2d737464 696f2d6c 312d312d 302e646c
140004230  6c006170 692d6d73 2d77696e 2d637274
140004240  2d686561 702d6c31 2d312d30 2e646c6c
140004250  00006170 692d6d73 2d77696e 2d637274
140004260  2d72756e 74696d65 2d6c312d 312d302e
140004270  646c6c00 6170692d 6d732d77 696e2d63
140004280  72742d6d 6174682d 6c312d31 2d302e64
140004290  6c6c0000 6170692d 6d732d77 696e2d63
1400042A0  72742d6c 6f63616c 652d6c31 2d312d30
1400042B0  2e646c6c 00003c00 6d656d63 70790000
~~~

.data
~~~
140005000  ffffffff 01000000 01000000 02000000
140005010  00000800 00000000 00000002 00000000
140005020  ffffffff ffffffff 00000000 00000000
140005030  00000000 00000000 00000000 00000000
140005040  32a2df2d 992b0000 00000000 00000000
140005050  00000000 00000000 00000000 00000000
140005060  00000000 00000000 00000000 00000000
140005070  00000000 00000000 00000000 00000000
140005080  cd5d20d2 66d4ffff 00000000 00000000
140005090  01000000 00000000 00000000 00000000
1400050A0  00000000 00000000 00000000 00000000
1400050B0  00000000 00000000 00000000 00000000
1400050C0  00000000 00000000 00000000 00000000
1400050D0  00000000 00000000 00000000 00000000
1400050E0  00000000 00000000 00000000 00000000
1400050F0  00000000 00000000 00000000 00000000
140005100  00000000 00000000 00000000 00000000
140005110  00000000 00000000 00000000 00000000
140005120  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140003270 -> 140003450 "halt"  00000000 00000000
140003280 -> 140003458 "push"  01000000 01000000
140003290 -> 140003460 "push16"  02000000 02000000
1400032A0 -> 140003468 "dup"  03000000 00000000
1400032B0 -> 14000346C "drop"  04000000 00000000
1400032C0 -> 140003474 "add"  05000000 00000000
1400032D0 -> 140003478 "sub"  06000000 00000000
1400032E0 -> 14000347C "mul"  07000000 00000000
1400032F0 -> 140003480 "div"  08000000 00000000
140003300 -> 140003484 "mod"  09000000 00000000
140003310 -> 140003488 "neg"  0a000000 00000000
140003320 -> 14000348C "and"  0b000000 00000000
140003330 -> 140003490 "or"  0c000000 00000000
140003340 -> 140003494 "xor"  0d000000 00000000
140003350 -> 140003498 "shl"  0e000000 00000000
140003360 -> 14000349C "shr"  0f000000 00000000
140003370 -> 1400034A0 "not"  10000000 00000000
140003380 -> 1400034A4 "lt"  11000000 00000000
140003390 -> 1400034A8 "eq"  12000000 00000000
1400033A0 -> 1400034AC "jmp"  13000000 03000000
1400033B0 -> 1400034B0 "jz"  14000000 03000000
1400033C0 -> 1400034B4 "jnz"  15000000 03000000
1400033D0 -> 1400034B8 "load"  16000000 01000000
1400033E0 -> 1400034C0 "store"  17000000 01000000
1400033F0 -> 1400034C8 "print"  18000000 00000000
140003400 -> 1400034D0 "call"  19000000 03000000
140003410 -> 1400034D8 "ret"  1a000000 00000000
140003420 -> 1400034DC "swap"  1b000000 00000000
140003430 -> 1400034E4 "over"  1c000000 00000000
140003440 -> 1400034EC "rot"  1d000000 00000000
140003600 -> 1400031E0 "<%"  f0310040 01000000
140003608 -> 1400031F0 "@*"  00000000 00000000
1400036A8 -> 1400031E8 "<%"  f8310040 01000000
1400036B0 -> 1400031F8 "`*"  00320040 01000000
1400036B8 -> 140003200 "`*"  08320040 01000000
1400036C8 -> 140003210 "$*"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001CF4  call qword ptr [0000000140003098h]
140001CFA  xor eax,eax
140001CFC  add rsp,30h
140001D00  pop rdi
140001D01  pop rsi
140001D02  pop rbx
140001D03  ret
140001D04  cmp dword ptr [rsp+50h],0
140001D09  je 0000000140001D1A
140001D0B  lea rcx,[0000000140003508h]
140001D12  call qword ptr [0000000140003178h]
140001D18  jmp 0000000140001D26
140001D1A  lea rcx,[0000000140003510h]
140001D21  call 0000000140001E90
~~~

---

## CLI contract

# p02_vm — CLI contract

    p02_vm asm
    p02_vm run

`asm` reads text from stdin and writes raw bytecode to stdout. Each line can
contain a label ending in `:`, a lowercase mnemonic and an optional operand.
Operands are integers or labels. Comments start with `;` or `#`.
`run` reads bytecode and prints unsigned decimal integers, one per line.

Exit 0 on success. Errors go to stdout.

- 2 for `ERR usage`, `ERR asm <line>`, `ERR big`, `ERR op` or `ERR local`
- 3 for `ERR mem`
- 4 for `ERR ip`
- 5 for `ERR stack` or `ERR call`
- 6 for `ERR div`

Example: `asm` with the following input prints `ERR asm 2` and exits 2.

    push 1
    frobnicate
    halt

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p02_vm
 * variant: B2
 * binary_sha256: 720af2b187bae82446cab84501818dd01b813285f803950fde4e149057746219
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=1577) ----

uint FUN_140001000(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4,
                  int *param_5,undefined4 *param_6)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar7;
  size_t sVar8;
  byte *pbVar9;
  ulonglong uVar10;
  int iVar12;
  byte *_Str;
  undefined1 uVar13;
  undefined2 uVar15;
  longlong lVar16;
  byte *pbVar17;
  longlong lVar18;
  int iVar19;
  ulonglong uVar20;
  bool bVar21;
  uint local_be8;
  int local_be4;
  byte *local_bd8 [2];
  byte local_bc8 [256];
  char local_ac8 [24];
  uint auStack_ab0 [668];
  ulonglong uVar11;
  undefined1 uVar14;
  
  iVar19 = 0;
  local_be4 = 0;
  *param_5 = 0;
  *param_6 = 0;
  do {
    uVar7 = 0;
    iVar12 = 0;
    local_be8 = 0;
    uVar6 = 0;
    if (param_2 != 0) {
      do {
        iVar12 = iVar12 + 1;
        uVar10 = 0;
        for (uVar20 = uVar7; (uVar20 < param_2 && (*(byte *)(param_1 + uVar20) != 10));
            uVar20 = uVar20 + 1) {
          if (0xff < uVar10 + 1) goto LAB_140001617;
          local_bc8[uVar10] = *(byte *)(param_1 + uVar20);
          uVar10 = uVar10 + 1;
        }
        local_bc8[uVar10] = 0;
        uVar7 = uVar20 + 1;
        if (param_2 <= uVar20) {
          uVar7 = uVar20;
        }
        uVar20 = 0;
        if (uVar10 != 0) {
          do {
            if ((local_bc8[uVar20] == 0x3b) || (local_bc8[uVar20] == 0x23)) {
              local_bc8[uVar20] = 0;
              break;
            }
            uVar20 = uVar20 + 1;
          } while (uVar20 < uVar10);
        }
        _Str = local_bc8;
        while ((*_Str < 0x21 && ((0x100002600U >> ((longlong)(char)*_Str & 0x3fU) & 1) != 0))) {
          _Str = _Str + 1;
        }
        sVar8 = strlen((char *)_Str);
        pbVar9 = _Str + sVar8;
        while (pbVar17 = pbVar9, _Str < pbVar17) {
          if ((0x20 < pbVar17[-1]) ||
             (pbVar9 = pbVar17 + -1,
             (0x100002600U >> ((longlong)(char)pbVar17[-1] & 0x3fU) & 1) == 0)) break;
        }
        *pbVar17 = 0;
        if (*_Str != 0) {
          pbVar9 = (byte *)strchr((char *)_Str,0x3a);
          if (pbVar9 != (byte *)0x0) {
            *pbVar9 = 0;
            if ((*_Str == 0) || ((iVar3 = isalpha((uint)*_Str), iVar3 == 0 && (*_Str != 0x5f))))
            goto LAB_140001617;
            lVar16 = 1;
            bVar2 = _Str[1];
            while (bVar2 != 0) {
              iVar3 = isalnum((uint)_Str[lVar16]);
              if ((iVar3 == 0) && (_Str[lVar16] != 0x5f)) goto LAB_140001617;
              lVar16 = lVar16 + 1;
              bVar2 = _Str[lVar16];
            }
            sVar8 = strlen((char *)_Str);
            if (0x17 < sVar8) goto LAB_140001617;
            if (local_be4 == 0) {
              if (0x5f < iVar19) goto LAB_140001617;
              lVar16 = (longlong)iVar19;
              strcpy(local_ac8 + lVar16 * 0x1c,(char *)_Str);
              iVar19 = iVar19 + 1;
              auStack_ab0[lVar16 * 7] = local_be8;
            }
            do {
              _Str = pbVar9 + 1;
              if (0x20 < *_Str) break;
              pbVar9 = _Str;
            } while ((0x100002600U >> ((longlong)(char)*_Str & 0x3fU) & 1) != 0);
            sVar8 = strlen((char *)_Str);
            pbVar9 = _Str + sVar8;
            while (pbVar17 = pbVar9, _Str < pbVar17) {
              if ((0x20 < pbVar17[-1]) ||
                 (pbVar9 = pbVar17 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar17[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar17 = 0;
            if (*_Str == 0) goto LAB_1400015c6;
          }
          bVar2 = *_Str;
          pbVar9 = _Str;
          while (((bVar2 != 0 && (bVar2 != 0x20)) && (bVar2 != 9))) {
            pbVar17 = pbVar9 + 1;
            pbVar9 = pbVar9 + 1;
            bVar2 = *pbVar17;
          }
          if (*pbVar9 == 0) {
            bVar2 = 0;
          }
          else {
            *pbVar9 = 0;
            do {
              pbVar9 = pbVar9 + 1;
              if (0x20 < *pbVar9) break;
            } while ((0x100002600U >> ((longlong)(char)*pbVar9 & 0x3fU) & 1) != 0);
            sVar8 = strlen((char *)pbVar9);
            pbVar17 = pbVar9 + sVar8;
            while (pbVar1 = pbVar17, pbVar9 < pbVar1) {
              if ((0x20 < pbVar1[-1]) ||
                 (pbVar17 = pbVar1 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar1[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar1 = 0;
            bVar2 = *pbVar9;
          }
          pbVar17 = (byte *)0x0;
          if (bVar2 != 0) {
            pbVar17 = pbVar9;
          }
          iVar3 = 0;
          while( true ) {
            lVar16 = (longlong)iVar3;
            iVar4 = strcmp((char *)_Str,(&PTR_DAT_140003270)[lVar16 * 2]);
            if (iVar4 == 0) break;
            iVar3 = iVar3 + 1;
            if (0x1d < iVar3) {
              *param_5 = iVar12;
              return 0;
            }
          }
          if (iVar3 < 0) goto LAB_140001617;
          iVar3 = (&DAT_14000327c)[lVar16 * 4];
          uVar10 = 0;
          uVar6 = 0;
          uVar15 = 0;
          if (iVar3 == 0) {
            if (pbVar17 != (byte *)0x0) goto LAB_140001617;
            lVar18 = 1;
          }
          else if (iVar3 - 1U < 2) {
            if (pbVar17 == (byte *)0x0) goto LAB_140001617;
            local_bd8[0] = (byte *)0x0;
            if (((*pbVar17 < 0x2e) &&
                ((0x280000000001U >> ((longlong)(char)*pbVar17 & 0x3fU) & 1) != 0)) ||
               ((uVar10 = strtoull(pbVar17,local_bd8,0), local_bd8[0] == pbVar17 ||
                (*local_bd8[0] != 0)))) goto LAB_140001617;
            uVar20 = 0xffff;
            iVar4 = (&DAT_140003278)[lVar16 * 4];
            if ((1 < iVar4 - 1U) && (uVar20 = 0xffff, iVar3 == 1)) {
              uVar20 = 0xf;
            }
            if (uVar20 < uVar10) goto LAB_140001617;
            if (iVar4 == 1) {
              bVar21 = 0xff < uVar10;
            }
            else {
              if (iVar4 == 2) {
                lVar18 = 3;
                goto LAB_1400014e3;
              }
              bVar21 = iVar3 != 1;
            }
            lVar18 = (ulonglong)bVar21 + 2;
          }
          else {
            if (((pbVar17 == (byte *)0x0) || (*pbVar17 == 0)) ||
               ((iVar4 = isalpha((uint)*pbVar17), iVar4 == 0 && (*pbVar17 != 0x5f))))
            goto LAB_140001617;
            lVar18 = 1;
            bVar2 = pbVar17[1];
            while (bVar2 != 0) {
              iVar4 = isalnum((uint)pbVar17[lVar18]);
              if ((iVar4 == 0) && (pbVar17[lVar18] != 0x5f)) goto LAB_140001617;
              lVar18 = lVar18 + 1;
              bVar2 = pbVar17[lVar18];
            }
            if (local_be4 == 1) {
              iVar4 = 0;
              if (iVar19 < 1) goto LAB_140001617;
              while( true ) {
                iVar5 = strcmp(local_ac8 + (longlong)iVar4 * 0x1c,(char *)pbVar17);
                if (iVar5 == 0) break;
                iVar4 = iVar4 + 1;
                if (iVar19 <= iVar4) {
                  *param_5 = iVar12;
                  return 0;
                }
              }
              uVar6 = auStack_ab0[(longlong)iVar4 * 7];
              if (0xffff < uVar6) goto LAB_140001617;
            }
            uVar15 = (undefined2)uVar6;
            lVar18 = 3;
          }
LAB_1400014e3:
          if (local_be4 == 1) {
            uVar20 = (ulonglong)local_be8;
            if (param_4 < lVar18 + uVar20) {
              *param_6 = 1;
              goto LAB_140001617;
            }
            *(undefined1 *)(uVar20 + param_3) = *(undefined1 *)(&DAT_140003278 + lVar16 * 4);
            uVar6 = local_be8 + 1;
            uVar11 = (ulonglong)uVar6;
            uVar13 = (undefined1)uVar10;
            uVar14 = (undefined1)(uVar10 >> 8);
            if ((&DAT_140003278)[lVar16 * 4] == 1) {
              if (lVar18 != 2) {
                *(undefined1 *)(uVar20 + param_3) = 2;
                *(undefined1 *)((ulonglong)(local_be8 + 2) + param_3) = uVar14;
              }
              *(undefined1 *)(param_3 + uVar11) = uVar13;
            }
            else if ((&DAT_140003278)[lVar16 * 4] == 2) {
              *(undefined1 *)(uVar11 + param_3) = uVar13;
              *(undefined1 *)((ulonglong)(local_be8 + 2) + param_3) = uVar14;
            }
            else if (iVar3 == 1) {
              *(undefined1 *)(param_3 + uVar11) = uVar13;
            }
            else if (iVar3 == 2) {
              *(undefined1 *)(param_3 + (ulonglong)uVar6) = uVar13;
              *(undefined1 *)((ulonglong)(local_be8 + 2) + param_3) = uVar14;
            }
            else {
              *(char *)(param_3 + (ulonglong)uVar6) = (char)uVar15;
              *(char *)((ulonglong)(local_be8 + 2) + param_3) = (char)((ushort)uVar15 >> 8);
            }
          }
          local_be8 = local_be8 + (int)lVar18;
          if (0xffff < local_be8) {
LAB_140001617:
            *param_5 = iVar12;
            return 0;
          }
        }
LAB_1400015c6:
        uVar6 = local_be8;
      } while (uVar7 < param_2);
    }
    local_be4 = local_be4 + 1;
    if (1 < local_be4) {
      return uVar6;
    }
  } while( true );
}

// ---- 0x140001630 FUN_140001630 (size=1209) ----

undefined8 FUN_140001630(longlong param_1,ulonglong param_2,undefined *param_3,undefined8 param_4)

{
  ulonglong *puVar1;
  ushort *puVar2;
  byte bVar3;
  ulonglong uVar4;
  ushort uVar5;
  uint uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  ulonglong uVar12;
  bool bVar13;
  ulonglong local_9c8 [272];
  uint auStack_148 [66];
  
  uVar7 = 0;
  uVar12 = 0;
  uVar8 = 0;
  local_9c8[0] = 0;
  local_9c8[1] = 0;
  local_9c8[2] = 0;
  local_9c8[3] = 0;
  local_9c8[4] = 0;
  local_9c8[5] = 0;
  local_9c8[6] = 0;
  local_9c8[7] = 0;
  local_9c8[8] = 0;
  local_9c8[9] = 0;
  local_9c8[10] = 0;
  local_9c8[0xb] = 0;
  local_9c8[0xc] = 0;
  local_9c8[0xd] = 0;
  local_9c8[0xe] = 0;
  local_9c8[0xf] = 0;
  if (param_2 != 0) {
    do {
      bVar3 = *(byte *)(uVar8 + param_1);
      if (0x1d < bVar3) {
        return 6;
      }
      uVar9 = uVar8 + 1;
      uVar6 = (uint)uVar7;
      uVar11 = (uint)uVar12;
      switch(bVar3) {
      case 0:
        return 0;
      case 1:
        if (param_2 < uVar8 + 2) {
          return 1;
        }
        if (0xff < uVar6) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = (ulonglong)*(byte *)(uVar9 + param_1);
        uVar7 = (ulonglong)(uVar6 + 1);
        uVar9 = uVar8 + 2;
        break;
      case 2:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        if (0xff < uVar6) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = (ulonglong)*(ushort *)(uVar9 + param_1);
        uVar7 = (ulonglong)(uVar6 + 1);
        uVar9 = uVar8 + 3;
        break;
      case 3:
        if (0xfe < uVar6 - 1) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        uVar7 = (ulonglong)(uVar6 + 1);
        break;
      case 4:
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        break;
      default:
        if (uVar6 < 2) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        uVar8 = local_9c8[uVar7 + 0x10];
        uVar4 = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        puVar1 = local_9c8 + (ulonglong)(uVar6 - 2) + 0x10;
        switch(bVar3) {
        case 5:
          *puVar1 = uVar4 + uVar8;
          break;
        case 6:
          *puVar1 = uVar4 - uVar8;
          break;
        case 7:
          *puVar1 = uVar4 * uVar8;
          break;
        case 8:
          if (uVar8 == 0) {
            return 3;
          }
          *puVar1 = uVar4 / uVar8;
          break;
        case 9:
          if (uVar8 == 0) {
            return 3;
          }
          *puVar1 = uVar4 % uVar8;
          break;
        default:
          *puVar1 = (ulonglong)(uVar4 == uVar8);
          break;
        case 0xb:
          *puVar1 = uVar4 & uVar8;
          break;
        case 0xc:
          *puVar1 = uVar4 | uVar8;
          break;
        case 0xd:
          *puVar1 = uVar4 ^ uVar8;
          break;
        case 0xe:
          uVar10 = 0;
          if (uVar8 < 0x40) {
            uVar10 = uVar4 << ((byte)uVar8 & 0x3f);
          }
          *puVar1 = uVar10;
          break;
        case 0xf:
          uVar10 = 0;
          if (uVar8 < 0x40) {
            uVar10 = uVar4 >> ((byte)uVar8 & 0x3f);
          }
          *puVar1 = uVar10;
          break;
        case 0x11:
          *puVar1 = (ulonglong)(uVar4 < uVar8);
        }
        break;
      case 10:
        if (uVar6 == 0) {
          return 2;
        }
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = -local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        break;
      case 0x10:
        if (uVar6 == 0) {
          return 2;
        }
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = ~local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        break;
      case 0x13:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        uVar5 = CONCAT11(*(undefined1 *)(uVar8 + 2 + param_1),*(undefined1 *)(uVar9 + param_1));
joined_r0x00014000192a:
        uVar9 = (ulonglong)uVar5;
        if (param_2 < uVar5) {
          return 1;
        }
        break;
      case 0x14:
      case 0x15:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        puVar2 = (ushort *)(uVar9 + param_1);
        if (bVar3 == 0x14) {
          bVar13 = local_9c8[uVar7 + 0x10] == 0;
        }
        else {
          bVar13 = local_9c8[uVar7 + 0x10] != 0;
        }
        uVar9 = uVar8 + 3;
        if (bVar13) {
          uVar5 = *puVar2;
          goto joined_r0x00014000192a;
        }
        break;
      case 0x16:
        if (param_2 < uVar8 + 2) {
          return 1;
        }
        if (0xf < *(byte *)(uVar9 + param_1)) {
          return 5;
        }
        if (0xff < uVar6) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = local_9c8[*(byte *)(uVar9 + param_1)];
        uVar7 = (ulonglong)(uVar6 + 1);
        uVar9 = uVar8 + 2;
        break;
      case 0x17:
        if (param_2 < uVar8 + 2) {
          return 1;
        }
        if (0xf < *(byte *)(uVar9 + param_1)) {
          return 5;
        }
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        local_9c8[*(byte *)(uVar9 + param_1)] = local_9c8[uVar7 + 0x10];
        uVar9 = uVar8 + 2;
        break;
      case 0x18:
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        if (param_3 != (undefined *)0x0) {
          (*(code *)param_3)(param_4,local_9c8[uVar7 + 0x10]);
        }
        break;
      case 0x19:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        uVar9 = (ulonglong)
                CONCAT11(*(undefined1 *)(uVar8 + 2 + param_1),*(undefined1 *)(uVar9 + param_1));
        if (param_2 < uVar9) {
          return 1;
        }
        if (0x3f < uVar11) {
          return 4;
        }
        auStack_148[uVar12] = (int)uVar8 + 3;
        uVar12 = (ulonglong)(uVar11 + 1);
        break;
      case 0x1a:
        if (uVar11 == 0) {
          return 4;
        }
        uVar12 = (ulonglong)(uVar11 - 1);
        uVar9 = (ulonglong)auStack_148[uVar12];
        break;
      case 0x1b:
        if (uVar6 < 2) {
          return 2;
        }
        uVar8 = local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 2) + 0x10] = uVar8;
        break;
      case 0x1c:
        if (0xfd < uVar6 - 2) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        uVar7 = (ulonglong)(uVar6 + 1);
        break;
      case 0x1d:
        if (uVar6 < 3) {
          return 2;
        }
        uVar8 = local_9c8[(ulonglong)(uVar6 - 3) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 3) + 0x10] = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 2) + 0x10] = local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = uVar8;
      }
      uVar8 = uVar9;
    } while (uVar9 < param_2);
  }
  return 1;
}

// ---- 0x140001BA0 FUN_140001ba0 (size=8) ----

undefined * FUN_140001ba0(void)

{
  return &DAT_140005118;
}

// ---- 0x140001BB0 FUN_140001bb0 (size=721) ----

undefined8 FUN_140001bb0(int param_1,longlong param_2)

{
  int iVar1;
  uint uVar2;
  FILE *pFVar3;
  void *pvVar4;
  void *_Memory;
  undefined4 extraout_var;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  void *pvVar8;
  undefined8 uVar9;
  int local_res8 [4];
  undefined8 local_res18;
  size_t local_res20;
  
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  if (param_1 != 2) {
LAB_140001e67:
    puts("ERR usage");
    return 2;
  }
  lVar6 = 0;
  lVar7 = lVar6;
  do {
    lVar5 = lVar7 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar7) != (&DAT_1400034f8)[lVar7])
    goto LAB_140001d50;
    lVar7 = lVar5;
  } while (lVar5 != 4);
  local_res20 = 0;
  pvVar4 = FUN_140001f00(&local_res20);
  local_res18 = (ulonglong)local_res18._4_4_ << 0x20;
  local_res8[0] = 0;
  if (pvVar4 == (void *)0x0) goto LAB_140001c72;
  _Memory = malloc(0x10000);
  if (_Memory == (void *)0x0) {
    free(pvVar4);
    goto LAB_140001c72;
  }
  uVar9 = 0x10000;
  pvVar8 = _Memory;
  uVar2 = FUN_140001000((longlong)pvVar4,local_res20,(longlong)_Memory,0x10000,(int *)&local_res18,
                        local_res8);
  if (CONCAT44(extraout_var,uVar2) != 0) {
LAB_140001cc9:
    pFVar3 = (FILE *)__acrt_iob_func(1);
    fwrite(_Memory,1,CONCAT44(extraout_var,uVar2),pFVar3);
    free(pvVar4);
    free(_Memory);
    return 0;
  }
  if ((int)local_res18 == 0) {
    if (local_res8[0] == 0) goto LAB_140001cc9;
  }
  else if (local_res8[0] == 0) {
    FUN_140001e90("ERR asm %d\n",local_res18 & 0xffffffff,pvVar8,uVar9);
    goto LAB_140001d26;
  }
  puts("ERR big");
LAB_140001d26:
  free(pvVar4);
  free(_Memory);
  return 2;
  while (lVar6 = lVar7, lVar7 != 4) {
LAB_140001d50:
    lVar7 = lVar6 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar6) != (&DAT_14000351c)[lVar6])
    goto LAB_140001e67;
  }
  local_res18 = 0;
  pvVar4 = FUN_140001f00(&local_res18);
  if (pvVar4 != (void *)0x0) {
    uVar9 = FUN_140001630((longlong)pvVar4,local_res18,&LAB_140001ef0,0);
    free(pvVar4);
    iVar1 = (int)uVar9;
    if (iVar1 == 0) {
      return 0;
    }
    if (iVar1 == 1) {
      puts("ERR ip");
      return 4;
    }
    if (iVar1 == 2) {
      puts("ERR stack");
      return 5;
    }
    if (iVar1 != 3) {
      if (iVar1 == 4) {
        puts("ERR call");
        return 5;
      }
      if (iVar1 != 5) {
        puts("ERR op");
        return 2;
      }
      puts("ERR local");
      return 2;
    }
    puts("ERR div");
    return 6;
  }
LAB_140001c72:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001E90 FUN_140001e90 (size=85) ----

void FUN_140001e90(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  uVar1 = __acrt_iob_func(1);
  puVar2 = (undefined8 *)FUN_140001ba0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001F00 FUN_140001f00 (size=173) ----

void * FUN_140001f00(size_t *param_1)

{
  void *_Memory;
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t _NewSize;
  size_t sVar3;
  
  _NewSize = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory == (void *)0x0) {
    return (void *)0x0;
  }
  sVar3 = 0;
  do {
    pvVar1 = _Memory;
    if (sVar3 == _NewSize) {
      _NewSize = _NewSize * 2;
      pvVar1 = realloc(_Memory,_NewSize);
      if (pvVar1 == (void *)0x0) {
        free(_Memory);
        return (void *)0x0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar2 = fread((void *)((longlong)pvVar1 + sVar3),1,_NewSize - sVar3,_File);
    sVar3 = sVar3 + sVar2;
    _Memory = pvVar1;
  } while (sVar2 != 0);
  *param_1 = sVar3;
  return pvVar1;
}

// ---- 0x140001FB0 FUN_140001fb0 (size=182) ----

void FUN_140001fb0(void)

{
  code *pcVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  undefined8 uVar5;
  undefined4 *puVar6;
  ulonglong uVar7;
  undefined7 extraout_var;
  
  _set_app_type(1);
  uVar5 = FUN_140002520();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002514();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002650();
    atexit(FUN_14000268c);
    uVar7 = FUN_140002518();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002528();
      bVar2 = FUN_140002564();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002514);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002514();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002538();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002514();
      uVar5 = thunk_FUN_140002514();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002580(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002068 FUN_140002068 (size=16) ----

undefined8 FUN_140002068(void)

{
  FUN_140002548();
  return 0;
}

// ---- 0x140002078 FUN_140002078 (size=25) ----

void FUN_140002078(void)

{
  ulonglong uVar1;
  
  FUN_1400025e4();
  uVar1 = FUN_140002514();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002094 __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_common_main_seh(void)

{
  longlong lVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint *puVar8;
  ulonglong uVar9;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar10;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002580(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar4 = _initterm_e(&DAT_140003230,&DAT_140003248);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_140003218,&DAT_140003228);
        DAT_1400050a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002570();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002578();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001bb0(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002200;
    }
  }
  FUN_140002580(7);
LAB_140002200:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002210 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002224 __scrt_acquire_startup_lock (size=57) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_acquire_startup_lock(void)

{
  void *pvVar1;
  bool bVar2;
  undefined7 extraout_var;
  ulonglong uVar4;
  void *pvVar3;
  
  bVar2 = __scrt_is_ucrt_dll_in_use();
  pvVar3 = (void *)CONCAT71(extraout_var,bVar2);
  if ((int)pvVar3 == 0) {
LAB_140002252:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400050a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400050a8;
        pvVar1 = DAT_1400050a8;
      }
      DAT_1400050a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140002252;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002260 __scrt_initialize_crt (size=58) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400050b0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140002538();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002538();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002538();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x14000229C __scrt_initialize_onexit_tables (size=139) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __scrt_initialize_onexit_tables
   
   Library: Visual Studio 2019 Release */

undefined8 __scrt_initialize_onexit_tables(uint param_1)

{
  code *pcVar1;
  bool bVar2;
  ulonglong in_RAX;
  undefined7 extraout_var;
  undefined8 uVar3;
  
  if (DAT_1400050b1 == '\0') {
    if (1 < param_1) {
      FUN_140002580(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400050b8 = 0xffffffffffffffff;
      uRam00000001400050c0 = 0xffffffffffffffff;
      _DAT_1400050c8 = 0xffffffffffffffff;
      _DAT_1400050d0 = 0xffffffffffffffff;
      uRam00000001400050d8 = 0xffffffffffffffff;
      _DAT_1400050e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400050b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400050d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400050b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002328 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400023b5) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */
/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_14000239e;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000239e:
  if (pIVar3 == (IMAGE_SECTION_HEADER *)0x0) {
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  else {
    uVar2 = (uint7)(uVar1 >> 8);
    if ((int)pIVar3->Characteristics < 0) {
      uVar1 = (ulonglong)uVar2 << 8;
    }
    else {
      uVar1 = CONCAT71(uVar2,1);
    }
  }
  return uVar1;
}

// ---- 0x1400023C0 __scrt_release_startup_lock (size=36) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_1400050a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x1400023E4 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_140002538();
    FUN_140002538();
  }
  return 1;
}

// ---- 0x140002410 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400050b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400050b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x14000244C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002464 __security_init_cookie (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __cdecl __security_init_cookie(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140005040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140005040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140005040 == 0x2b992ddfa232) {
      DAT_140005040 = 0x2b992ddfa233;
    }
  }
  _DAT_140005080 = ~DAT_140005040;
  return;
}

// ---- 0x140002514 FUN_140002514 (size=3) ----

undefined8 FUN_140002514(void)

{
  return 0;
}

// ---- 0x140002518 FUN_140002518 (size=6) ----

undefined8 FUN_140002518(void)

{
  return 1;
}

// ---- 0x140002520 FUN_140002520 (size=6) ----

undefined8 FUN_140002520(void)

{
  return 0x4000;
}

// ---- 0x140002528 FUN_140002528 (size=14) ----

void FUN_140002528(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000252f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x140002538 FUN_140002538 (size=3) ----

undefined1 FUN_140002538(void)

{
  return 1;
}

// ---- 0x14000253C _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002540 FUN_140002540 (size=8) ----

undefined * FUN_140002540(void)

{
  return &DAT_140005100;
}

// ---- 0x140002548 FUN_140002548 (size=27) ----

void FUN_140002548(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001ba0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002540();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002564 FUN_140002564 (size=12) ----

bool FUN_140002564(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x140002570 FUN_140002570 (size=8) ----

undefined * FUN_140002570(void)

{
  return &DAT_140005128;
}

// ---- 0x140002578 FUN_140002578 (size=8) ----

undefined * FUN_140002578(void)

{
  return &DAT_140005120;
}

// ---- 0x140002580 FUN_140002580 (size=5) ----

void FUN_140002580(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002590 __scrt_is_managed_app (size=82) ----

/* Library Function - Single Match
    __scrt_is_managed_app
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

bool __scrt_is_managed_app(void)

{
  HMODULE pHVar1;
  longlong lVar2;
  bool bVar3;
  
  pHVar1 = GetModuleHandleW((LPCWSTR)0x0);
  if ((((pHVar1 == (HMODULE)0x0) || ((short)pHVar1->unused != 0x5a4d)) ||
      (lVar2 = (longlong)pHVar1[0xf].unused, *(int *)((longlong)&pHVar1->unused + lVar2) != 0x4550))
     || ((*(short *)((longlong)&pHVar1[6].unused + lVar2) != 0x20b ||
         (*(uint *)((longlong)&pHVar1[0x21].unused + lVar2) < 0xf)))) {
    bVar3 = false;
  }
  else {
    bVar3 = *(int *)((longlong)&pHVar1[0x3e].unused + lVar2) != 0;
  }
  return bVar3;
}

// ---- 0x1400025E4 FUN_1400025e4 (size=14) ----

void FUN_1400025e4(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400025eb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400025f4);
  return;
}

// ---- 0x1400025F4 FUN_1400025f4 (size=90) ----

undefined8 FUN_1400025f4(undefined8 *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  piVar1 = (int *)*param_1;
  if ((*piVar1 == -0x1f928c9d) && (piVar1[6] == 4)) {
    if ((piVar1[8] + 0xe66cfae0U < 3) || (piVar1[8] == 0x1994000)) {
      puVar3 = (undefined8 *)__current_exception();
      *puVar3 = piVar1;
      uVar2 = param_1[1];
      puVar3 = (undefined8 *)__current_exception_context();
      *puVar3 = uVar2;
                    /* WARNING: Subroutine does not return */
      terminate();
    }
  }
  return 0;
}

// ---- 0x140002650 FUN_140002650 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002650(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003a50; puVar1 < &DAT_140003a50; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000268C FUN_14000268c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000268c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003a60; puVar1 < &DAT_140003a60; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400026C8 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400027b3) */
/* WARNING: Removing unreachable block (ram,0x0001400027a3) */
/* WARNING: Removing unreachable block (ram,0x00014000277e) */
/* WARNING: Removing unreachable block (ram,0x000140002702) */
/* WARNING: Removing unreachable block (ram,0x0001400026e0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __isa_available_init
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined8 __isa_available_init(void)

{
  int *piVar1;
  uint *puVar2;
  int *piVar3;
  longlong lVar4;
  uint uVar5;
  byte bVar6;
  ulonglong uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint in_XCR0;
  
  piVar1 = (int *)cpuid_basic_info(0);
  puVar2 = (uint *)cpuid_Version_info(1);
  uVar5 = puVar2[3];
  if ((piVar1[2] == 0x49656e69 && piVar1[3] == 0x6c65746e) && piVar1[1] == 0x756e6547) {
    uVar8 = *puVar2 & 0xfff3ff0;
    _DAT_140005010 = 0x8000;
    _DAT_140005018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_14000510c = DAT_14000510c | 1;
    }
  }
  uVar10 = 0;
  uVar8 = 0;
  if (*piVar1 < 7) {
    uVar11 = 0;
    uVar9 = 0;
  }
  else {
    piVar3 = (int *)cpuid_Extended_Feature_Enumeration_info(7);
    uVar11 = piVar3[1];
    uVar9 = piVar3[2];
    if ((uVar11 >> 9 & 1) != 0) {
      DAT_14000510c = DAT_14000510c | 2;
    }
    if (0 < *piVar3) {
      lVar4 = cpuid_Extended_Feature_Enumeration_info(7);
      uVar10 = *(uint *)(lVar4 + 8);
    }
    if (0x23 < *piVar1) {
      lVar4 = cpuid(0x24);
      uVar8 = *(uint *)(lVar4 + 4);
    }
  }
  _DAT_140005008 = 1;
  DAT_14000500c = 2;
  uVar7 = DAT_140005020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005008 = 2;
    DAT_14000500c = 6;
    uVar7 = DAT_140005020 & 0xffffffffffffffee;
  }
  DAT_140005020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005008 = 3;
      uVar5 = DAT_14000500c | 8;
      uVar7 = DAT_140005020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005008 = 5;
        uVar5 = DAT_14000500c | 0x28;
        uVar7 = DAT_140005020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000500c = DAT_14000500c | 0x68;
          _DAT_140005008 = 6;
          uVar5 = DAT_14000500c;
          uVar7 = DAT_140005020 & 0xffffffffffffffd9;
        }
      }
      DAT_140005020 = uVar7;
      DAT_14000500c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005020 = DAT_140005020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140005110 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140005110) {
          DAT_140005020 = DAT_140005020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005020 = DAT_140005020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140002964 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140002A40 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002a40. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002A66 FUN_140002a66 (size=29) ----

void FUN_140002a66(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002A84 FUN_140002a84 (size=23) ----

bool FUN_140002a84(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
