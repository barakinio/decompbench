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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=1577) ----
__int64 __fastcall sub_140001000(
        __int64 a1,
        unsigned __int64 a2,
        __int64 a3,
        unsigned __int64 a4,
        _DWORD *a5,
        _DWORD *a6)
{
  int v6; // r12d
  __int64 v7; // rax
  int v8; // ebp
  unsigned __int64 v9; // r8
  __int64 v10; // r14
  unsigned int v11; // r11d
  unsigned __int64 v12; // r13
  int v13; // edx
  unsigned __int64 v14; // rcx
  char v15; // dl
  unsigned __int64 v16; // rax
  __int64 v17; // rax
  char v18; // dl
  char *j; // rbx
  size_t v20; // rax
  char *v21; // rcx
  unsigned __int8 v22; // al
  char *v23; // rdx
  char *v24; // rax
  char *v25; // rsi
  int v26; // ecx
  __int64 v27; // rdi
  __int64 v28; // rdi
  size_t v29; // rax
  char *v30; // rcx
  unsigned __int8 v31; // al
  char *v32; // rdx
  char v33; // al
  const char *k; // rsi
  size_t v35; // rax
  char *v36; // rcx
  unsigned __int8 v37; // al
  char *v38; // rdx
  char v39; // al
  const char *v40; // rdi
  int v41; // ebx
  __int64 v42; // r14
  int v44; // r15d
  unsigned __int64 v45; // rbp
  unsigned int v46; // esi
  __int64 v47; // r8
  __int64 v48; // rbx
  int v49; // ebx
  unsigned __int8 v50; // al
  __int64 v51; // rcx
  unsigned __int64 v52; // rax
  int v53; // edx
  _BOOL8 v54; // r8
  unsigned int v55; // r11d
  int v56; // ecx
  __int64 v57; // rax
  __int64 v58; // rdx
  __int64 v59; // rax
  unsigned int v60; // [rsp+20h] [rbp-BE8h]
  int v61; // [rsp+24h] [rbp-BE4h]
  int i; // [rsp+28h] [rbp-BE0h]
  char *EndPtr; // [rsp+30h] [rbp-BD8h] BYREF
  char Str[3016]; // [rsp+40h] [rbp-BC8h] BYREF

  v6 = 0;
  v7 = a1;
  v8 = 0;
  v9 = a2;
  v61 = 0;
  v10 = 0x100002600LL;
  *a5 = 0;
  *a6 = 0;
  while ( 1 )
  {
    v11 = 0;
    v12 = 0;
    v13 = 0;
    v60 = 0;
    if ( v9 != 0 )
      break;
LABEL_119:
    v61 = ++v8;
    if ( v8 >= 2 )
      return v11;
  }
  while ( 1 )
  {
    v14 = 0;
    for ( i = v13 + 1; v12 < v9; v7 = a1 )
    {
      v15 = *(_BYTE *)(v7 + v12);
      if ( v15 == 10 )
        break;
      if ( v14 + 1 >= 0x100 )
        goto LABEL_122;
      ++v12;
      Str[v14++] = v15;
    }
    Str[v14] = 0;
    v16 = v12 + 1;
    if ( v12 >= v9 )
      v16 = v12;
    v12 = v16;
    v17 = 0;
    if ( v14 != 0 )
    {
      while ( 1 )
      {
        v18 = Str[v17];
        if ( v18 == 59 || v18 == 35 )
          break;
        if ( ++v17 >= v14 )
          goto LABEL_15;
      }
      Str[v17] = 0;
    }
LABEL_15:
    for ( j = Str; (unsigned __int8)*j <= 0x20u && _bittest64(&v10, (unsigned __int8)*j); ++j )
      ;
    v20 = strlen(j);
    v21 = &j[v20];
    if ( &j[v20] > j )
    {
      do
      {
        v22 = *(v21 - 1);
        v23 = v21 - 1;
        if ( v22 > 0x20u )
          break;
        if ( !_bittest64(&v10, v22) )
          break;
        --v21;
      }
      while ( v23 > j );
    }
    *v21 = 0;
    if ( *j == 0 )
    {
LABEL_117:
      v11 = v60;
      goto LABEL_118;
    }
    v24 = strchr(j, 58);
    v25 = v24;
    if ( v24 != nullptr )
      break;
LABEL_45:
    v33 = *j;
    for ( k = j; v33 != 0; v33 = *++j )
    {
      if ( v33 == 32 )
        break;
      if ( v33 == 9 )
        break;
    }
    if ( *j != 0 )
    {
      *j++ = 0;
      while ( (unsigned __int8)*j <= 0x20u && _bittest64(&v10, (unsigned __int8)*j) )
        ++j;
      v35 = strlen(j);
      v36 = &j[v35];
      if ( &j[v35] > j )
      {
        do
        {
          v37 = *(v36 - 1);
          v38 = v36 - 1;
          if ( v37 > 0x20u )
            break;
          if ( !_bittest64(&v10, v37) )
            break;
          --v36;
        }
        while ( v38 > j );
      }
      *v36 = 0;
      v39 = *j;
    }
    else
    {
      v39 = 0;
    }
    v40 = nullptr;
    if ( v39 != 0 )
      v40 = j;
    v41 = 0;
    while ( 1 )
    {
      v42 = 2LL * v41;
      if ( strcmp(k, (&off_140003270)[2 * v41]) == 0 )
        break;
      if ( ++v41 >= 30 )
      {
        *a5 = i;
        return 0;
      }
    }
    if ( v41 < 0 )
      goto LABEL_122;
    v44 = *((_DWORD *)&off_140003270 + 4 * v41 + 3);
    LOWORD(v45) = 0;
    LOWORD(v46) = 0;
    if ( v44 == 0 )
    {
      if ( v40 != nullptr )
        goto LABEL_122;
      v47 = 1;
      goto LABEL_101;
    }
    if ( (unsigned int)(v44 - 1) > 1 )
    {
      if ( v40 == nullptr || *v40 == 0 || isalpha(*(unsigned __int8 *)v40) == 0 && *v40 != 95 )
        goto LABEL_122;
      v48 = 1;
      if ( v40[1] != 0 )
      {
        while ( isalnum((unsigned __int8)v40[v48]) != 0 || v40[v48] == 95 )
        {
          if ( v40[++v48] == 0 )
            goto LABEL_79;
        }
        goto LABEL_122;
      }
LABEL_79:
      if ( v61 == 1 )
      {
        v49 = 0;
        if ( v6 <= 0 )
          goto LABEL_122;
        while ( strcmp(&Str[28 * v49 + 256], v40) != 0 )
        {
          if ( ++v49 >= v6 )
          {
            *a5 = i;
            return 0;
          }
        }
        v46 = *(_DWORD *)&Str[28 * v49 + 280];
        if ( v46 > 0xFFFF )
          goto LABEL_122;
      }
      v47 = 3;
      goto LABEL_101;
    }
    if ( v40 == nullptr )
      goto LABEL_122;
    v50 = *v40;
    EndPtr = nullptr;
    if ( v50 <= 0x2Du )
    {
      v51 = 0x280000000001LL;
      if ( _bittest64(&v51, v50) )
        goto LABEL_122;
    }
    v45 = strtoull(v40, &EndPtr, 0);
    if ( EndPtr == v40 || *EndPtr != 0 )
      goto LABEL_122;
    v52 = 0xFFFF;
    v53 = (int)(&off_140003270)[2 * v41 + 1];
    if ( (unsigned int)(v53 - 1) > 1 && v44 == 1 )
      v52 = 15;
    if ( v45 > v52 )
      goto LABEL_122;
    if ( v53 == 1 )
    {
      v54 = v45 > 0xFF;
LABEL_100:
      v47 = v54 + 2;
      goto LABEL_101;
    }
    if ( v53 != 2 )
    {
      v54 = v44 != 1;
      goto LABEL_100;
    }
    v47 = 3;
LABEL_101:
    if ( v61 == 1 )
    {
      v55 = v60;
      if ( v47 + (unsigned __int64)v60 > a4 )
      {
        *a6 = 1;
        goto LABEL_122;
      }
      *(_BYTE *)(v60 + a3) = (&off_140003270)[v42 + 1];
      v56 = (int)(&off_140003270)[v42 + 1];
      v57 = v60 + 1;
      v58 = v57;
      if ( v56 == 1 )
      {
        if ( v47 != 2 )
        {
          *(_BYTE *)(v60 + a3) = 2;
          *(_BYTE *)(v60 + 2 + a3) = BYTE1(v45);
        }
        *(_BYTE *)(a3 + v57) = v45;
      }
      else if ( v56 == 2 )
      {
        *(_BYTE *)(v57 + a3) = v45;
        *(_BYTE *)(v60 + 2 + a3) = BYTE1(v45);
      }
      else if ( v44 == 1 )
      {
        *(_BYTE *)(a3 + v57) = v45;
      }
      else
      {
        v59 = v60 + 2;
        if ( v44 == 2 )
        {
          *(_BYTE *)(a3 + v58) = v45;
          *(_BYTE *)(v59 + a3) = BYTE1(v45);
        }
        else
        {
          *(_BYTE *)(a3 + v58) = v46;
          *(_BYTE *)(v59 + a3) = BYTE1(v46);
        }
      }
    }
    else
    {
      v55 = v60;
    }
    v11 = v47 + v55;
    v60 = v11;
    if ( v11 > 0xFFFF )
      goto LABEL_122;
    v8 = v61;
    v10 = 0x100002600LL;
LABEL_118:
    v9 = a2;
    v7 = a1;
    v13 = i;
    if ( v12 >= a2 )
      goto LABEL_119;
  }
  *v24 = 0;
  v26 = (unsigned __int8)*j;
  if ( (_BYTE)v26 == 0 || isalpha(v26) == 0 && *j != 95 )
    goto LABEL_122;
  v27 = 1;
  if ( j[1] == 0 )
  {
LABEL_32:
    if ( strlen(j) >= 0x18 )
      goto LABEL_122;
    if ( v8 == 0 )
    {
      if ( v6 >= 96 )
        goto LABEL_122;
      v28 = 28LL * v6;
      strcpy(&Str[v28 + 256], j);
      ++v6;
      *(_DWORD *)&Str[v28 + 280] = v60;
    }
    for ( j = v25 + 1; (unsigned __int8)*j <= 0x20u && _bittest64(&v10, (unsigned __int8)*j); ++j )
      ;
    v29 = strlen(j);
    v30 = &j[v29];
    if ( &j[v29] > j )
    {
      do
      {
        v31 = *(v30 - 1);
        v32 = v30 - 1;
        if ( v31 > 0x20u )
          break;
        if ( !_bittest64(&v10, v31) )
          break;
        --v30;
      }
      while ( v32 > j );
    }
    *v30 = 0;
    if ( *j == 0 )
      goto LABEL_117;
    goto LABEL_45;
  }
  while ( isalnum((unsigned __int8)j[v27]) != 0 || j[v27] == 95 )
  {
    if ( j[++v27] == 0 )
      goto LABEL_32;
  }
LABEL_122:
  *a5 = i;
  return 0;
}

// ---- 0x140001630 sub_140001630 (size=1384) ----
__int64 __fastcall sub_140001630(
        __int64 a1,
        unsigned __int64 a2,
        void (__fastcall *a3)(__int64, _QWORD, unsigned __int64),
        __int64 a4)
{
  __int64 v4; // rbx
  __int64 v5; // r15
  unsigned __int64 v6; // rdi
  __int64 v11; // rcx
  unsigned __int64 v12; // r8
  unsigned __int16 *v13; // rax
  unsigned __int64 v14; // r9
  __int64 v15; // rax
  unsigned __int64 v16; // r8
  unsigned __int64 *v17; // r10
  unsigned __int64 v18; // rax
  unsigned __int64 v19; // r8
  unsigned __int64 v20; // rax
  unsigned __int64 v21; // r8
  unsigned __int16 *v23; // r8
  int v24; // eax
  __int64 v25; // rdx
  __int64 v26; // rcx
  __int64 v27; // rcx
  int v28; // ecx
  __int64 v29; // rax
  __int64 v30; // r8
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // r9
  _QWORD v34[312]; // [rsp+20h] [rbp-E0h] BYREF

  v4 = 0;
  v5 = 0;
  v6 = 0;
  memset(v34, 0, 128);
  if ( a2 != 0 )
  {
    while ( 1 )
    {
      v11 = *(unsigned __int8 *)(v6 + a1);
      v12 = ++v6;
      switch ( v11 )
      {
        case 0LL:
          return 0;
        case 1LL:
          if ( ++v6 > a2 )
            return 1;
          if ( (unsigned int)v4 >= 0x100 )
            return 2;
          v34[v4 + 16] = *(unsigned __int8 *)(v12 + a1);
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 2LL:
          if ( v6 + 2 > a2 )
            return 1;
          if ( (unsigned int)v4 >= 0x100 )
            return 2;
          v13 = (unsigned __int16 *)(v6 + a1);
          v6 += 2LL;
          v34[v4 + 16] = *v13;
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 3LL:
          if ( (unsigned int)(v4 - 1) > 0xFE )
            return 2;
          v34[v4 + 16] = v34[(unsigned int)(v4 - 1) + 16];
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 4LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          goto LABEL_72;
        case 5LL:
        case 6LL:
        case 7LL:
        case 8LL:
        case 9LL:
        case 11LL:
        case 12LL:
        case 13LL:
        case 14LL:
        case 15LL:
        case 17LL:
        case 18LL:
          if ( (unsigned int)v4 < 2 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          v14 = v34[v4 + 16];
          v15 = (unsigned int)(v4 - 1);
          v16 = v34[v15 + 16];
          v17 = &v34[v15 + 16];
          switch ( (int)v11 )
          {
            case 5:
              *v17 = v14 + v16;
              goto LABEL_72;
            case 6:
              *v17 = v16 - v14;
              goto LABEL_72;
            case 7:
              *v17 = v14 * v16;
              goto LABEL_72;
            case 8:
              if ( v14 == 0 )
                return 3;
              *v17 = v16 / v14;
              goto LABEL_72;
            case 9:
              if ( v14 == 0 )
                return 3;
              *v17 = v16 % v14;
              break;
            case 11:
              *v17 = v14 & v16;
              goto LABEL_72;
            case 12:
              *v17 = v14 | v16;
              goto LABEL_72;
            case 13:
              *v17 = v14 ^ v16;
              goto LABEL_72;
            case 14:
              v18 = v16 << v14;
              v19 = 0;
              if ( v14 < 0x40 )
                v19 = v18;
              *v17 = v19;
              goto LABEL_72;
            case 15:
              v20 = v16 >> v14;
              v21 = 0;
              if ( v14 < 0x40 )
                v21 = v20;
              *v17 = v21;
              goto LABEL_72;
            case 17:
              *v17 = v16 < v14;
              goto LABEL_72;
            default:
              *v17 = v16 == v14;
              goto LABEL_72;
          }
          goto LABEL_72;
        case 10LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v34[(unsigned int)(v4 - 1) + 16] = -v34[(unsigned int)(v4 - 1) + 16];
          goto LABEL_72;
        case 16LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v34[(unsigned int)(v4 - 1) + 16] = ~v34[(unsigned int)(v4 - 1) + 16];
          goto LABEL_72;
        case 19LL:
          if ( v6 + 2 > a2 )
            return 1;
          v6 = *(unsigned __int16 *)(v6 + a1);
          if ( v6 > a2 )
            return 1;
          goto LABEL_72;
        case 20LL:
        case 21LL:
          if ( v6 + 2 > a2 )
            return 1;
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          v23 = (unsigned __int16 *)(v6 + a1);
          v6 += 2LL;
          v24 = 0;
          v25 = v34[v4 + 16];
          if ( (_BYTE)v11 == 20 )
            LOBYTE(v24) = v25 == 0;
          else
            LOBYTE(v24) = v25 != 0;
          if ( v24 == 0 )
            goto LABEL_72;
          v6 = *v23;
          if ( v6 <= a2 )
            goto LABEL_72;
          return 1;
        case 22LL:
          if ( v6 + 1 > a2 )
            return 1;
          v26 = *(unsigned __int8 *)(v6 + a1);
          if ( (unsigned __int8)v26 >= 0x10u )
            return 5;
          if ( (unsigned int)v4 >= 0x100 )
            return 2;
          ++v6;
          v34[v4 + 16] = v34[v26];
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 23LL:
          if ( v6 + 1 > a2 )
            return 1;
          v27 = *(unsigned __int8 *)(v6 + a1);
          if ( (unsigned __int8)v27 >= 0x10u )
            return 5;
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          ++v6;
          v34[v27] = v34[(unsigned int)v4 + 16];
LABEL_72:
          if ( v6 >= a2 )
            return 1;
          break;
        case 24LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          if ( a3 != nullptr )
            a3(a4, v34[v4 + 16], v6);
          goto LABEL_72;
        case 25LL:
          if ( v6 + 2 > a2 || *(unsigned __int16 *)(v6 + a1) > a2 )
            return 1;
          if ( (unsigned int)v5 >= 0x40 )
            return 4;
          v28 = v6 + 2;
          v6 = *(unsigned __int16 *)(v6 + a1);
          *((_DWORD *)&v34[272] + v5) = v28;
          v5 = (unsigned int)(v5 + 1);
          goto LABEL_72;
        case 26LL:
          if ( (_DWORD)v5 == 0 )
            return 4;
          v5 = (unsigned int)(v5 - 1);
          v6 = *((unsigned int *)&v34[272] + (unsigned int)v5);
          goto LABEL_72;
        case 27LL:
          if ( (unsigned int)v4 < 2 )
            return 2;
          v29 = (unsigned int)(v4 - 1);
          v30 = v34[v29 + 16];
          v34[v29 + 16] = v34[(unsigned int)(v4 - 2) + 16];
          v34[(unsigned int)(v4 - 2) + 16] = v30;
          goto LABEL_72;
        case 28LL:
          v31 = (unsigned int)(v4 - 2);
          if ( (unsigned int)v31 > 0xFD )
            return 2;
          v34[v4 + 16] = v34[v31 + 16];
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 29LL:
          if ( (unsigned int)v4 < 3 )
            return 2;
          v32 = (unsigned int)(v4 - 3);
          v33 = v34[v32 + 16];
          v34[v32 + 16] = v34[(unsigned int)(v4 - 2) + 16];
          v34[(unsigned int)(v4 - 2) + 16] = v34[(unsigned int)(v4 - 1) + 16];
          v34[(unsigned int)(v4 - 1) + 16] = v33;
          goto LABEL_72;
        default:
          return 6;
      }
    }
  }
  return 1;
}

// ---- 0x140001BB0 main (size=721) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  __int64 v12; // rax
  void *v13; // rbx
  void *v14; // rdi
  size_t v16; // rsi
  FILE *v17; // rax
  __int64 v18; // rcx
  char v19; // al
  __int64 v20; // rax
  void *v21; // rsi
  int v22; // edi
  int v23; // edi
  int v24; // edi
  int v25; // edi
  int v26; // edi
  int v27; // [rsp+50h] [rbp+8h] BYREF
  unsigned __int64 v28; // [rsp+60h] [rbp+18h] BYREF
  unsigned __int64 v29; // [rsp+68h] [rbp+20h] BYREF

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc == 2 )
  {
    v9 = argv[1];
    v10 = 0;
    do
    {
      v11 = v9[v10++];
      if ( v11 != aAsm[v10 - 1] )
      {
        v18 = 0;
        while ( 1 )
        {
          v19 = v9[v18++];
          if ( v19 != aRun[v18 - 1] )
            goto LABEL_35;
          if ( v18 == 4 )
          {
            v28 = 0;
            v20 = sub_140001F00(&v28, v9, "run");
            v21 = (void *)v20;
            if ( v20 == 0 )
              goto LABEL_8;
            v22 = sub_140001630(v20, v28, (void (__fastcall *)(__int64, _QWORD, unsigned __int64))sub_140001EF0, 0);
            free(v21);
            if ( v22 != 0 )
            {
              v23 = v22 - 1;
              if ( v23 != 0 )
              {
                v24 = v23 - 1;
                if ( v24 != 0 )
                {
                  v25 = v24 - 1;
                  if ( v25 != 0 )
                  {
                    v26 = v25 - 1;
                    if ( v26 != 0 )
                    {
                      if ( v26 == 1 )
                        puts("ERR local");
                      else
                        puts("ERR op");
                      return 2;
                    }
                    else
                    {
                      puts("ERR call");
                      return 5;
                    }
                  }
                  else
                  {
                    puts("ERR div");
                    return 6;
                  }
                }
                else
                {
                  puts("ERR stack");
                  return 5;
                }
              }
              else
              {
                puts("ERR ip");
                return 4;
              }
            }
            return 0;
          }
        }
      }
    }
    while ( v10 != 4 );
    v29 = 0;
    v12 = sub_140001F00(&v29, v9, "asm");
    LODWORD(v28) = 0;
    v13 = (void *)v12;
    v27 = 0;
    if ( v12 == 0 )
    {
LABEL_8:
      puts("ERR mem");
      return 3;
    }
    v14 = malloc(0x10000u);
    if ( v14 == nullptr )
    {
      free(v13);
      goto LABEL_8;
    }
    v16 = sub_140001000((__int64)v13, v29, (__int64)v14, 0x10000u, &v28, &v27);
    if ( v16 == 0 )
    {
      if ( (_DWORD)v28 != 0 )
      {
        if ( v27 != 0 )
          goto LABEL_15;
        sub_140001E90("ERR asm %d\n");
      }
      else
      {
        if ( v27 == 0 )
          goto LABEL_12;
LABEL_15:
        puts("ERR big");
      }
      free(v13);
      free(v14);
      return 2;
    }
LABEL_12:
    v17 = _acrt_iob_func(1u);
    fwrite(v14, 1u, v16, v17);
    free(v13);
    free(v14);
    return 0;
  }
  else
  {
LABEL_35:
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140001E90 sub_140001E90 (size=85) ----
int sub_140001E90(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001EF0 sub_140001EF0 (size=12) ----
int __fastcall sub_140001EF0(__int64 a1, __int64 a2)
{
  return sub_140001E90("%llu\n", a2);
}

// ---- 0x140001F00 sub_140001F00 (size=173) ----
char *__fastcall sub_140001F00(_QWORD *a1)
{
  size_t v2; // rbx
  char *result; // rax
  char *v4; // rdi
  __int64 v5; // rsi
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax

  v2 = 4096;
  result = (char *)malloc(0x1000u);
  v4 = result;
  if ( result != nullptr )
  {
    v5 = 0;
    while ( 1 )
    {
      if ( v5 == v2 )
      {
        v2 *= 2LL;
        v6 = (char *)realloc(v4, v2);
        if ( v6 == nullptr )
        {
          free(v4);
          return nullptr;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v2 - v5, v7);
      v5 += v8;
      if ( v8 == 0 )
      {
        *a1 = v5;
        return v4;
      }
    }
  }
  return result;
}

// ---- 0x14000253C _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002584 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002A40 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002A60 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
