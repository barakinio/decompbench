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
- Variant: `B3`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p02_vm / B3

## File
- binary: `p02_vm.exe`
- sha256: `43d87ff8b61a74f1be31d9c6443fa359db6c596226fb1632e844ca6bb97f5e7d`
- size: 14848 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2174 (VA 0x140002174)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1A0C | 0x1C00 | 5.953 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x12A0 | 0x1400 | 3.837 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x15C | 0x200 | 2.706 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x68 | 0x200 | 1.491 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `strchr`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-string-l1-1-0.dll** (5): `isalnum`, `strcmp`, `strcpy`, `strlen`, `isalpha`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoull`
- **api-ms-win-crt-stdio-l1-1-0.dll** (9): `_set_fmode`, `fread`, `fwrite`, `_fileno`, `_setmode`, `__acrt_iob_func`, `__stdio_common_vfprintf`, `puts`, `__p__commode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `free`, `malloc`, `_set_new_mode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_crt_atexit`, `_seh_filter_exe`, `_set_app_type`, `_configure_narrow_argv`, `terminate`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_register_onexit_function`, `__p___argc`, `_initialize_narrow_environment`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `__p___argv`, `_initialize_onexit_table`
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

168 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `(>` |
| 0x140003008 | .rdata | ascii | `B>` |
| 0x140003010 | .rdata | ascii | `X>` |
| 0x140003018 | .rdata | ascii | `n>` |
| 0x140003070 | .rdata | ascii | `Z?` |
| 0x140003080 | .rdata | ascii | `x?` |
| 0x1400030C8 | .rdata | ascii | `vA` |
| 0x1400030F0 | .rdata | ascii | `P@` |
| 0x1400030F8 | .rdata | ascii | `r@` |
| 0x140003100 | .rdata | ascii | `~@` |
| 0x140003118 | .rdata | ascii | `ZA` |
| 0x140003128 | .rdata | ascii | `.@` |
| 0x140003150 | .rdata | ascii | `>A` |
| 0x140003188 | .rdata | ascii | `f?` |
| 0x1400031A0 | .rdata | ascii | `.A` |
| 0x1400031B0 | .rdata | ascii | `P?` |
| 0x1400031B8 | .rdata | ascii | `xB` |
| 0x1400031D0 | .rdata | ascii | `F?` |
| 0x140003280 | .rdata | ascii | `halt` |
| 0x140003288 | .rdata | ascii | `push` |
| 0x140003290 | .rdata | ascii | `push16` |
| 0x140003298 | .rdata | ascii | `dup` |
| 0x14000329C | .rdata | ascii | `drop` |
| 0x1400032A4 | .rdata | ascii | `add` |
| 0x1400032A8 | .rdata | ascii | `sub` |
| 0x1400032AC | .rdata | ascii | `mul` |
| 0x1400032B0 | .rdata | ascii | `div` |
| 0x1400032B4 | .rdata | ascii | `mod` |
| 0x1400032B8 | .rdata | ascii | `neg` |
| 0x1400032BC | .rdata | ascii | `and` |
| 0x1400032C0 | .rdata | ascii | `or` |
| 0x1400032C4 | .rdata | ascii | `xor` |
| 0x1400032C8 | .rdata | ascii | `shl` |
| 0x1400032CC | .rdata | ascii | `shr` |
| 0x1400032D0 | .rdata | ascii | `not` |
| 0x1400032D4 | .rdata | ascii | `lt` |
| 0x1400032D8 | .rdata | ascii | `eq` |
| 0x1400032DC | .rdata | ascii | `jmp` |
| 0x1400032E0 | .rdata | ascii | `jz` |
| 0x1400032E4 | .rdata | ascii | `jnz` |
| 0x1400032E8 | .rdata | ascii | `load` |
| 0x1400032F0 | .rdata | ascii | `store` |
| 0x1400032F8 | .rdata | ascii | `print` |
| 0x140003300 | .rdata | ascii | `call` |
| 0x140003308 | .rdata | ascii | `ret` |
| 0x14000330C | .rdata | ascii | `swap` |
| 0x140003314 | .rdata | ascii | `over` |
| 0x14000331C | .rdata | ascii | `rot` |
| 0x140003500 | .rdata | ascii | `%llu` |
| 0x140003508 | .rdata | ascii | `asm` |
| 0x140003510 | .rdata | ascii | `ERR mem` |
| 0x140003518 | .rdata | ascii | `ERR big` |
| 0x140003520 | .rdata | ascii | `ERR asm %d` |
| 0x14000352C | .rdata | ascii | `run` |
| 0x140003530 | .rdata | ascii | `ERR op` |
| 0x140003538 | .rdata | ascii | `ERR ip` |
| 0x140003540 | .rdata | ascii | `ERR stack` |
| 0x140003550 | .rdata | ascii | `ERR div` |
| 0x140003558 | .rdata | ascii | `ERR call` |
| 0x140003568 | .rdata | ascii | `ERR local` |
| 0x140003578 | .rdata | ascii | `ERR usage` |
| 0x1400035E8 | .rdata | ascii | `@P` |
| 0x1400037A0 | .rdata | ascii | `;#` |
| 0x1400037B0 | .rdata | ascii | `F(` |
| 0x140003A94 | .rdata | ascii | `t:` |
| 0x140003AA8 | .rdata | ascii | `t:` |
| 0x140003AF0 | .rdata | ascii | `! ` |
| 0x140003AF4 | .rdata | ascii | `&!` |
| 0x140003AFC | .rdata | ascii | `&!` |
| 0x140003B00 | .rdata | ascii | `Z!` |
| 0x140003B04 | .rdata | ascii | `l!` |
| 0x140003B0C | .rdata | ascii | `&!` |
| 0x140003B7C | .rdata | ascii | `H<` |
| 0x140003B9C | .rdata | ascii | `4?` |
| 0x140003BA0 | .rdata | ascii | `@0` |
| 0x140003BC8 | .rdata | ascii | `p0` |
| 0x140003BDC | .rdata | ascii | `\`1` |
| 0x140003C14 | .rdata | ascii | `6B` |
| 0x140003C28 | .rdata | ascii | `VB` |
| 0x140003C48 | .rdata | ascii | `(>` |
| 0x140003C50 | .rdata | ascii | `B>` |
| 0x140003C58 | .rdata | ascii | `X>` |
| 0x140003C60 | .rdata | ascii | `n>` |
| 0x140003CB8 | .rdata | ascii | `Z?` |
| 0x140003CC8 | .rdata | ascii | `x?` |
| 0x140003D10 | .rdata | ascii | `vA` |
| 0x140003D38 | .rdata | ascii | `P@` |
| 0x140003D40 | .rdata | ascii | `r@` |
| 0x140003D48 | .rdata | ascii | `~@` |
| 0x140003D60 | .rdata | ascii | `ZA` |
| 0x140003D70 | .rdata | ascii | `.@` |
| 0x140003D98 | .rdata | ascii | `>A` |
| 0x140003DD0 | .rdata | ascii | `f?` |
| 0x140003DE8 | .rdata | ascii | `.A` |
| 0x140003DF8 | .rdata | ascii | `P?` |
| 0x140003E00 | .rdata | ascii | `xB` |
| 0x140003E18 | .rdata | ascii | `F?` |
| 0x140003E2A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003E44 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003E5A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003E70 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003E8A | .rdata | ascii | `InitializeSListHead` |
| 0x140003EA0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003EBE | .rdata | ascii | `GetModuleHandleW` |
| 0x140003ED0 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003EE0 | .rdata | ascii | `strchr` |
| 0x140003EEA | .rdata | ascii | `__C_specific_handler` |
| 0x140003F02 | .rdata | ascii | `__current_exception` |
| 0x140003F18 | .rdata | ascii | `__current_exception_context` |
| 0x140003F34 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003F48 | .rdata | ascii | `isalpha` |
| 0x140003F4E | .rdata | utf16 | `ad` |
| 0x140003F52 | .rdata | ascii | `isalnum` |
| 0x140003F58 | .rdata | utf16 | `me` |
| 0x140003F5C | .rdata | ascii | `strtoull` |
| 0x140003F68 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003F7A | .rdata | ascii | `realloc` |
| 0x140003F84 | .rdata | ascii | `puts` |
| 0x140003F8C | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003FA2 | .rdata | utf16 | `fW` |
| 0x140003FA6 | .rdata | ascii | `_setmode` |
| 0x140003FB2 | .rdata | ascii | `_fileno` |
| 0x140003FBC | .rdata | ascii | `fwrite` |
| 0x140003FC6 | .rdata | ascii | `free` |
| 0x140003FCE | .rdata | ascii | `fread` |
| 0x140003FD6 | .rdata | ascii | `malloc` |
| 0x140003FE0 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003FEE | .rdata | utf16 | `eB` |
| 0x140003FF2 | .rdata | ascii | `_set_app_type` |
| 0x140004002 | .rdata | ascii | `__setusermatherr` |
| 0x140004016 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004030 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004052 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004070 | .rdata | utf16 | `t6` |
| 0x140004074 | .rdata | ascii | `_initterm` |
| 0x14000407C | .rdata | utf16 | `m7` |
| 0x140004080 | .rdata | ascii | `_initterm_e` |
| 0x14000408A | .rdata | utf16 | `eU` |
| 0x14000408E | .rdata | ascii | `exit` |
| 0x140004096 | .rdata | ascii | `_exit` |
| 0x14000409A | .rdata | utf16 | `tT` |
| 0x14000409E | .rdata | ascii | `_set_fmode` |
| 0x1400040AC | .rdata | ascii | `__p___argc` |
| 0x1400040BA | .rdata | ascii | `__p___argv` |
| 0x1400040C8 | .rdata | ascii | `_cexit` |
| 0x1400040D2 | .rdata | ascii | `_c_exit` |
| 0x1400040D8 | .rdata | utf16 | `t=` |
| 0x1400040DC | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x14000410A | .rdata | ascii | `_configthreadlocale` |
| 0x140004120 | .rdata | ascii | `_set_new_mode` |
| 0x140004130 | .rdata | ascii | `__p__commode` |
| 0x140004140 | .rdata | ascii | `_initialize_onexit_table` |
| 0x14000415C | .rdata | ascii | `_register_onexit_function` |
| 0x140004178 | .rdata | ascii | `_crt_atexit` |
| 0x140004182 | .rdata | utf16 | `tg` |
| 0x140004186 | .rdata | ascii | `terminate` |
| 0x140004190 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x1400041B2 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x1400041D4 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x1400041F4 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004214 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004236 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004256 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x14000427A | .rdata | ascii | `strcmp` |
| 0x140004284 | .rdata | ascii | `strcpy` |
| 0x14000428E | .rdata | ascii | `strlen` |
| 0x140004298 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  283e0000 00000000 423e0000 00000000
140003010  583e0000 00000000 6e3e0000 00000000
140003020  883e0000 00000000 9e3e0000 00000000
140003030  bc3e0000 00000000 00000000 00000000
140003040  de3e0000 00000000 e83e0000 00000000
140003050  003f0000 00000000 163f0000 00000000
140003060  96420000 00000000 00000000 00000000
140003070  5a3f0000 00000000 00000000 00000000
140003080  783f0000 00000000 c43f0000 00000000
140003090  d43f0000 00000000 1e410000 00000000
1400030A0  00000000 00000000 08410000 00000000
1400030B0  00000000 00000000 00400000 00000000
1400030C0  00000000 00000000 76410000 00000000
1400030D0  de3f0000 00000000 f03f0000 00000000
1400030E0  14400000 00000000 84410000 00000000
1400030F0  50400000 00000000 72400000 00000000
140003100  7e400000 00000000 8c400000 00000000
140003110  94400000 00000000 5a410000 00000000
140003120  aa400000 00000000 2e400000 00000000
140003130  c6400000 00000000 d0400000 00000000
140003140  da400000 00000000 b8400000 00000000
140003150  3e410000 00000000 00000000 00000000
140003160  9c400000 00000000 cc3f0000 00000000
140003170  ba3f0000 00000000 b03f0000 00000000
140003180  a43f0000 00000000 663f0000 00000000
140003190  8a3f0000 00000000 823f0000 00000000
1400031A0  2e410000 00000000 00000000 00000000
1400031B0  503f0000 00000000 78420000 00000000
1400031C0  82420000 00000000 8c420000 00000000
1400031D0  463f0000 00000000 00000000 00000000
1400031E0  a0240040 01000000 a0240040 01000000
1400031F0  b0290040 01000000 d0290040 01000000
140003200  d0290040 01000000 00000000 00000000
140003210  8e290040 01000000 00000000 00000000
140003220  dc1f0040 01000000 00000000 00000000
140003230  00000000 00000000 141f0040 01000000
140003240  cc1f0040 01000000 00000000 00000000
140003250  00000000 00000000 00000000 00000000
140003260  00000000 00000000 00000000 00000000
140003270  ffffffff ffffffff ffffffff ffffffff
140003280  68616c74 00000000 70757368 00000000
140003290  70757368 31360000 64757000 64726f70
1400032A0  00000000 61646400 73756200 6d756c00
1400032B0  64697600 6d6f6400 6e656700 616e6400
1400032C0  6f720000 786f7200 73686c00 73687200
1400032D0  6e6f7400 6c740000 65710000 6a6d7000
1400032E0  6a7a0000 6a6e7a00 6c6f6164 00000000
1400032F0  73746f72 65000000 7072696e 74000000
140003300  63616c6c 00000000 72657400 73776170
140003310  00000000 6f766572 00000000 726f7400
140003320  80320040 01000000 00000000 00000000
140003330  88320040 01000000 01000000 01000000
140003340  90320040 01000000 02000000 02000000
140003350  98320040 01000000 03000000 00000000
140003360  9c320040 01000000 04000000 00000000
140003370  a4320040 01000000 05000000 00000000
140003380  a8320040 01000000 06000000 00000000
140003390  ac320040 01000000 07000000 00000000
1400033A0  b0320040 01000000 08000000 00000000
1400033B0  b4320040 01000000 09000000 00000000
1400033C0  b8320040 01000000 0a000000 00000000
1400033D0  bc320040 01000000 0b000000 00000000
1400033E0  c0320040 01000000 0c000000 00000000
1400033F0  c4320040 01000000 0d000000 00000000
140003400  c8320040 01000000 0e000000 00000000
140003410  cc320040 01000000 0f000000 00000000
140003420  d0320040 01000000 10000000 00000000
140003430  d4320040 01000000 11000000 00000000
140003440  d8320040 01000000 12000000 00000000
140003450  dc320040 01000000 13000000 03000000
140003460  e0320040 01000000 14000000 03000000
140003470  e4320040 01000000 15000000 03000000
140003480  e8320040 01000000 16000000 01000000
140003490  f0320040 01000000 17000000 01000000
1400034A0  f8320040 01000000 18000000 00000000
1400034B0  00330040 01000000 19000000 03000000
1400034C0  08330040 01000000 1a000000 00000000
1400034D0  0c330040 01000000 1b000000 00000000
1400034E0  14330040 01000000 1c000000 00000000
1400034F0  1c330040 01000000 1d000000 00000000
140003500  256c6c75 0a000000 61736d00 00000000
140003510  45525220 6d656d00 45525220 62696700
140003520  45525220 61736d20 25640a00 72756e00
140003530  45525220 6f700000 45525220 69700000
140003540  45525220 73746163 6b000000 00000000
140003550  45525220 64697600 45525220 63616c6c
140003560  00000000 00000000 45525220 6c6f6361
140003570  6c000000 00000000 45525220 75736167
140003580  65000000 00000000 00000000 00000000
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
140003790  b8370000 10000000 95210000 ab210000
1400037A0  3b230000 85270000 94270000 f6270000
1400037B0  46280000 9b280000 00100000 e0180000
1400037C0  d6290000 36000000 00000000 00000000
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
140003A60  00000000 00000000 011b0400 1b521770
140003A70  16601530 01100600 10740800 10340700
140003A80  10320ce0 21050200 05640600 70100000
140003A90  a9100000 743a0000 21000200 00640600
140003AA0  70100000 a9100000 743a0000 011f0b00
140003AB0  1f34b301 1f01aa01 10f00ee0 0cd00ac0
140003AC0  08700760 06500000 01060200 06320230
140003AD0  01040100 04420000 090f0600 0f640900
140003AE0  0f340800 0f520b70 e0280000 02000000
140003AF0  21200000 26210000 d6290000 26210000
140003B00  5a210000 6c210000 d6290000 26210000
140003B10  01060200 06320250 09040100 04220000
140003B20  e0280000 01000000 93220000 1d230000
140003B30  f4290000 1d230000 01020100 02500000
140003B40  010d0400 0d340a00 0d520650 010a0400
140003B50  0a340600 0a320670 01140800 14640700
140003B60  14540600 14340500 14121070 00000000
140003B70  01000000 00000000 01000000 483c0000
140003B80  00000000 00000000 d03e0000 00300000
140003B90  883c0000 00000000 00000000 343f0000
140003BA0  40300000 f83d0000 00000000 00000000
140003BB0  90410000 b0310000 b83c0000 00000000
140003BC0  00000000 b2410000 70300000 a83d0000
140003BD0  00000000 00000000 d4410000 60310000
140003BE0  c83c0000 00000000 00000000 f4410000
140003BF0  80300000 103d0000 00000000 00000000
140003C00  14420000 c8300000 003d0000 00000000
140003C10  00000000 36420000 b8300000 f03c0000
140003C20  00000000 00000000 56420000 a8300000
140003C30  00000000 00000000 00000000 00000000
140003C40  00000000 00000000 283e0000 00000000
140003C50  423e0000 00000000 583e0000 00000000
140003C60  6e3e0000 00000000 883e0000 00000000
140003C70  9e3e0000 00000000 bc3e0000 00000000
140003C80  00000000 00000000 de3e0000 00000000
140003C90  e83e0000 00000000 003f0000 00000000
140003CA0  163f0000 00000000 96420000 00000000
140003CB0  00000000 00000000 5a3f0000 00000000
140003CC0  00000000 00000000 783f0000 00000000
140003CD0  c43f0000 00000000 d43f0000 00000000
140003CE0  1e410000 00000000 00000000 00000000
140003CF0  08410000 00000000 00000000 00000000
140003D00  00400000 00000000 00000000 00000000
140003D10  76410000 00000000 de3f0000 00000000
140003D20  f03f0000 00000000 14400000 00000000
140003D30  84410000 00000000 50400000 00000000
140003D40  72400000 00000000 7e400000 00000000
140003D50  8c400000 00000000 94400000 00000000
140003D60  5a410000 00000000 aa400000 00000000
140003D70  2e400000 00000000 c6400000 00000000
140003D80  d0400000 00000000 da400000 00000000
140003D90  b8400000 00000000 3e410000 00000000
140003DA0  00000000 00000000 9c400000 00000000
140003DB0  cc3f0000 00000000 ba3f0000 00000000
140003DC0  b03f0000 00000000 a43f0000 00000000
140003DD0  663f0000 00000000 8a3f0000 00000000
140003DE0  823f0000 00000000 2e410000 00000000
140003DF0  00000000 00000000 503f0000 00000000
140003E00  78420000 00000000 82420000 00000000
140003E10  8c420000 00000000 463f0000 00000000
140003E20  00000000 00000000 80045175 65727950
140003E30  6572666f 726d616e 6365436f 756e7465
140003E40  72004102 47657443 75727265 6e745072
140003E50  6f636573 73496400 45024765 74437572
140003E60  72656e74 54687265 61644964 00001903
140003E70  47657453 79737465 6d54696d 65417346
140003E80  696c6554 696d6500 9903496e 69746961
140003E90  6c697a65 534c6973 74486561 6400b705
140003EA0  53657455 6e68616e 646c6564 45786365
140003EB0  7074696f 6e46696c 74657200 a4024765
140003EC0  744d6f64 756c6548 616e646c 65570000
140003ED0  4b45524e 454c3332 2e646c6c 00004000
140003EE0  73747263 68720000 08005f5f 435f7370
140003EF0  65636966 69635f68 616e646c 65720000
140003F00  1b005f5f 63757272 656e745f 65786365
140003F10  7074696f 6e001c00 5f5f6375 7272656e
140003F20  745f6578 63657074 696f6e5f 636f6e74
140003F30  65787400 56435255 4e54494d 45313430
140003F40  2e646c6c 00006500 6973616c 70686100
140003F50  64006973 616c6e75 6d006500 73747274
140003F60  6f756c6c 00000000 5f5f6163 72745f69
140003F70  6f625f66 756e6300 1a007265 616c6c6f
140003F80  63009300 70757473 00000300 5f5f7374
140003F90  64696f5f 636f6d6d 6f6e5f76 66707269
140003FA0  6e746600 57005f73 65746d6f 64650000
140003FB0  26005f66 696c656e 6f008a00 66777269
140003FC0  74650000 18006672 65650000 83006672
140003FD0  65616400 19006d61 6c6c6f63 00004000
140003FE0  5f736568 5f66696c 7465725f 65786500
140003FF0  42005f73 65745f61 70705f74 79706500
140004000  09005f5f 73657475 7365726d 61746865
140004010  72720000 18005f63 6f6e6669 67757265
140004020  5f6e6172 726f775f 61726776 00003300
140004030  5f696e69 7469616c 697a655f 6e617272
140004040  6f775f65 6e766972 6f6e6d65 6e740000
140004050  28005f67 65745f69 6e697469 616c5f6e
140004060  6172726f 775f656e 7669726f 6e6d656e
140004070  74003600 5f696e69 74746572 6d003700
140004080  5f696e69 74746572 6d5f6500 55006578
140004090  69740000 23005f65 78697400 54005f73
1400040A0  65745f66 6d6f6465 00000400 5f5f705f
1400040B0  5f5f6172 67630000 05005f5f 705f5f5f
1400040C0  61726776 00001600 5f636578 69740000
1400040D0  15005f63 5f657869 74003d00 5f726567
1400040E0  69737465 725f7468 72656164 5f6c6f63
1400040F0  616c5f65 78655f61 74657869 745f6361
140004100  6c6c6261 636b0000 08005f63 6f6e6669
140004110  67746872 6561646c 6f63616c 65001600
140004120  5f736574 5f6e6577 5f6d6f64 65000100
140004130  5f5f705f 5f636f6d 6d6f6465 00003400
140004140  5f696e69 7469616c 697a655f 6f6e6578
140004150  69745f74 61626c65 00003c00 5f726567
140004160  69737465 725f6f6e 65786974 5f66756e
140004170  6374696f 6e001e00 5f637274 5f617465
140004180  78697400 67007465 726d696e 61746500
140004190  6170692d 6d732d77 696e2d63 72742d73
1400041A0  7472696e 672d6c31 2d312d30 2e646c6c
1400041B0  00006170 692d6d73 2d77696e 2d637274
1400041C0  2d636f6e 76657274 2d6c312d 312d302e
1400041D0  646c6c00 6170692d 6d732d77 696e2d63
1400041E0  72742d73 7464696f 2d6c312d 312d302e
1400041F0  646c6c00 6170692d 6d732d77 696e2d63
140004200  72742d68 6561702d 6c312d31 2d302e64
140004210  6c6c0000 6170692d 6d732d77 696e2d63
140004220  72742d72 756e7469 6d652d6c 312d312d
140004230  302e646c 6c006170 692d6d73 2d77696e
140004240  2d637274 2d6d6174 682d6c31 2d312d30
140004250  2e646c6c 00006170 692d6d73 2d77696e
140004260  2d637274 2d6c6f63 616c652d 6c312d31
140004270  2d302e64 6c6c0000 86007374 72636d70
140004280  00008800 73747263 70790000 8b007374
140004290  726c656e 00003c00 6d656d63 70790000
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
140003320 -> 140003280 "halt"  00000000 00000000
140003330 -> 140003288 "push"  01000000 01000000
140003340 -> 140003290 "push16"  02000000 02000000
140003350 -> 140003298 "dup"  03000000 00000000
140003360 -> 14000329C "drop"  04000000 00000000
140003370 -> 1400032A4 "add"  05000000 00000000
140003380 -> 1400032A8 "sub"  06000000 00000000
140003390 -> 1400032AC "mul"  07000000 00000000
1400033A0 -> 1400032B0 "div"  08000000 00000000
1400033B0 -> 1400032B4 "mod"  09000000 00000000
1400033C0 -> 1400032B8 "neg"  0a000000 00000000
1400033D0 -> 1400032BC "and"  0b000000 00000000
1400033E0 -> 1400032C0 "or"  0c000000 00000000
1400033F0 -> 1400032C4 "xor"  0d000000 00000000
140003400 -> 1400032C8 "shl"  0e000000 00000000
140003410 -> 1400032CC "shr"  0f000000 00000000
140003420 -> 1400032D0 "not"  10000000 00000000
140003430 -> 1400032D4 "lt"  11000000 00000000
140003440 -> 1400032D8 "eq"  12000000 00000000
140003450 -> 1400032DC "jmp"  13000000 03000000
140003460 -> 1400032E0 "jz"  14000000 03000000
140003470 -> 1400032E4 "jnz"  15000000 03000000
140003480 -> 1400032E8 "load"  16000000 01000000
140003490 -> 1400032F0 "store"  17000000 01000000
1400034A0 -> 1400032F8 "print"  18000000 00000000
1400034B0 -> 140003300 "call"  19000000 03000000
1400034C0 -> 140003308 "ret"  1a000000 00000000
1400034D0 -> 14000330C "swap"  1b000000 00000000
1400034E0 -> 140003314 "over"  1c000000 00000000
1400034F0 -> 14000331C "rot"  1d000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001852  xor ebx,ebx
140001854  mov r9d,1
14000185A  jmp 000000014000150B
14000185F  mov rsi,qword ptr [rsp+20h]
140001864  xor ebx,ebx
140001866  mov r9d,ebx
140001869  jmp 000000014000150B
14000186E  test r9d,r9d
140001871  je 0000000140001882
140001873  lea rcx,[0000000140003518h]
14000187A  call qword ptr [0000000140003198h]
140001880  jmp 000000014000188E
140001882  lea rcx,[0000000140003520h]
140001889  call 0000000140001010

140001C35  cmp cl,10h
140001C38  jae 0000000140001DAF
140001C3E  test ebx,ebx
140001C40  je 0000000140001DED
140001C46  dec ebx
140001C48  mov rdi,rax
140001C4B  mov rax,qword ptr [rbp+rbx*8+00000000000000D0h]
140001C53  mov qword ptr [rsp+rcx*8+50h],rax
140001C58  jmp 0000000140001D7F
140001C5D  test ebx,ebx
140001C5F  je 0000000140001DED
140001C65  dec ebx
140001C67  lea rcx,[0000000140003500h]
140001C6E  mov rdx,qword ptr [rbp+rbx*8+00000000000000D0h]
140001C76  call 0000000140001010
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
 * variant: B3
 * binary_sha256: 43d87ff8b61a74f1be31d9c6443fa359db6c596226fb1632e844ca6bb97f5e7d
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140005128;
}

// ---- 0x140001010 FUN_140001010 (size=85) ----

void FUN_140001010(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001000();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001070 FUN_140001070 (size=173) ----

void * FUN_140001070(size_t *param_1)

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

// ---- 0x140001120 FUN_140001120 (size=3397) ----

undefined8 FUN_140001120(int param_1,longlong param_2)

{
  ulonglong *puVar1;
  ushort *puVar2;
  byte bVar3;
  ushort uVar4;
  byte *pbVar5;
  byte bVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  FILE *pFVar12;
  void *pvVar13;
  void *_Str;
  byte *pbVar14;
  ulonglong uVar15;
  size_t sVar16;
  byte *pbVar17;
  ulonglong uVar18;
  ulonglong uVar20;
  longlong lVar21;
  undefined2 uVar22;
  longlong lVar23;
  byte *pbVar24;
  byte *pbVar25;
  undefined8 uVar26;
  byte *pbVar27;
  undefined1 uVar28;
  bool bVar30;
  byte *local_res18;
  int local_res20;
  int local_d60;
  byte *local_d50;
  byte *local_d48;
  ulonglong local_d38 [16];
  byte local_cb8 [256];
  ulonglong local_bb8 [3];
  uint auStack_ba0 [666];
  uint auStack_138 [64];
  ulonglong uVar19;
  undefined1 uVar29;
  
  pFVar12 = (FILE *)__acrt_iob_func(0);
  iVar7 = _fileno(pFVar12);
  _setmode(iVar7,0x8000);
  pFVar12 = (FILE *)__acrt_iob_func(1);
  iVar7 = _fileno(pFVar12);
  _setmode(iVar7,0x8000);
  if (param_1 != 2) {
LAB_140001e38:
    puts("ERR usage");
    return 2;
  }
  uVar18 = 0;
  uVar15 = uVar18;
  do {
    uVar20 = uVar15 + 1;
    uVar19 = uVar18;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar15) != (&DAT_140003508)[uVar15])
    goto LAB_1400018b1;
    uVar15 = uVar20;
  } while (uVar20 != 4);
  local_res18 = (byte *)0x0;
  pvVar13 = FUN_140001070((size_t *)&local_res18);
  if (pvVar13 != (void *)0x0) {
    _Str = malloc(0x10000);
    if (_Str != (void *)0x0) {
      iVar7 = 0;
      local_d48 = local_res18;
      local_res20 = 0;
      local_d60 = 0;
      pbVar25 = local_res18;
      do {
        uVar11 = 0;
        pbVar14 = (byte *)0x0;
        uVar8 = 0;
        local_res18 = (byte *)((ulonglong)local_res18 & 0xffffffff00000000);
        if (pbVar25 != (byte *)0x0) {
          do {
            uVar8 = uVar8 + 1;
            uVar18 = 0;
            for (pbVar27 = pbVar14;
                (pbVar27 < pbVar25 && (*(byte *)((longlong)pvVar13 + (longlong)pbVar27) != 10));
                pbVar27 = pbVar27 + 1) {
              if (0xff < uVar18 + 1) goto LAB_140001506;
              local_cb8[uVar18] = *(byte *)((longlong)pvVar13 + (longlong)pbVar27);
              uVar18 = uVar18 + 1;
            }
            local_cb8[uVar18] = 0;
            pbVar14 = pbVar27 + 1;
            if (pbVar25 <= pbVar27) {
              pbVar14 = pbVar27;
            }
            uVar15 = 0;
            if (uVar18 != 0) {
              do {
                pbVar25 = local_cb8;
                if ((pbVar25[uVar15] == 0x3b) || (pbVar25[uVar15] == 0x23)) {
                  pbVar25[uVar15] = 0;
                  break;
                }
                uVar15 = uVar15 + 1;
              } while (uVar15 < uVar18);
            }
            pbVar27 = local_cb8;
            while ((*pbVar27 < 0x21 &&
                   ((0x100002600U >> ((longlong)(char)*pbVar27 & 0x3fU) & 1) != 0))) {
              pbVar27 = pbVar27 + 1;
            }
            sVar16 = strlen((char *)pbVar27);
            pbVar17 = pbVar27 + sVar16;
            while (pbVar24 = pbVar17, pbVar27 < pbVar24) {
              if ((0x20 < pbVar24[-1]) ||
                 (pbVar17 = pbVar24 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar24 = 0;
            if (*pbVar27 != 0) {
              pbVar17 = (byte *)strchr((char *)pbVar27,0x3a);
              if (pbVar17 == (byte *)0x0) {
LAB_140001457:
                bVar6 = *pbVar27;
                pbVar17 = pbVar27;
                while (((bVar6 != 0 && (bVar6 != 0x20)) && (bVar6 != 9))) {
                  pbVar24 = pbVar17 + 1;
                  pbVar17 = pbVar17 + 1;
                  bVar6 = *pbVar24;
                }
                if (*pbVar17 == 0) {
                  bVar6 = 0;
                }
                else {
                  *pbVar17 = 0;
                  do {
                    pbVar17 = pbVar17 + 1;
                    if (0x20 < *pbVar17) break;
                  } while ((0x100002600U >> ((longlong)(char)*pbVar17 & 0x3fU) & 1) != 0);
                  sVar16 = strlen((char *)pbVar17);
                  pbVar24 = pbVar17 + sVar16;
                  while (pbVar5 = pbVar24, pbVar17 < pbVar5) {
                    if ((0x20 < pbVar5[-1]) ||
                       (pbVar24 = pbVar5 + -1,
                       (0x100002600U >> ((longlong)(char)pbVar5[-1] & 0x3fU) & 1) == 0)) break;
                  }
                  *pbVar5 = 0;
                  bVar6 = *pbVar17;
                }
                pbVar24 = (byte *)0x0;
                if (bVar6 != 0) {
                  pbVar24 = pbVar17;
                }
                iVar7 = 0;
                while( true ) {
                  lVar23 = (longlong)iVar7;
                  iVar9 = strcmp((char *)pbVar27,(&PTR_DAT_140003320)[lVar23 * 2]);
                  if (iVar9 == 0) break;
                  iVar7 = iVar7 + 1;
                  if (0x1d < iVar7) goto LAB_140001506;
                }
                if (iVar7 < 0) goto LAB_140001506;
                iVar7 = (&DAT_14000332c)[lVar23 * 4];
                uVar18 = 0;
                uVar11 = 0;
                uVar22 = 0;
                if (iVar7 == 0) {
                  if (pbVar24 == (byte *)0x0) {
                    pbVar25 = (byte *)0x1;
LAB_1400016e8:
                    if (local_d60 == 1) {
                      uVar15 = (ulonglong)local_res18 & 0xffffffff;
                      if ((byte *)0x10000 < pbVar25 + uVar15) {
                        uVar26 = 1;
                        goto LAB_14000150b;
                      }
                      *(undefined1 *)(uVar15 + (longlong)_Str) =
                           *(undefined1 *)(&DAT_140003328 + lVar23 * 4);
                      uVar11 = (uint)local_res18 + 1;
                      uVar19 = (ulonglong)uVar11;
                      uVar28 = (undefined1)uVar18;
                      uVar29 = (undefined1)(uVar18 >> 8);
                      if ((&DAT_140003328)[lVar23 * 4] == 1) {
                        if (pbVar25 != (byte *)0x2) {
                          *(undefined1 *)(uVar15 + (longlong)_Str) = 2;
                          *(undefined1 *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                               uVar29;
                        }
                        *(undefined1 *)(uVar19 + (longlong)_Str) = uVar28;
                      }
                      else if ((&DAT_140003328)[lVar23 * 4] == 2) {
                        *(undefined1 *)(uVar19 + (longlong)_Str) = uVar28;
                        *(undefined1 *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                             uVar29;
                      }
                      else if (iVar7 == 1) {
                        *(undefined1 *)((longlong)_Str + uVar19) = uVar28;
                      }
                      else if (iVar7 == 2) {
                        *(undefined1 *)((longlong)_Str + (ulonglong)uVar11) = uVar28;
                        *(undefined1 *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                             uVar29;
                      }
                      else {
                        *(char *)((longlong)_Str + (ulonglong)uVar11) = (char)uVar22;
                        *(char *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                             (char)((ushort)uVar22 >> 8);
                      }
                    }
                    uVar11 = (uint)local_res18 + (int)pbVar25;
                    local_res18 = (byte *)CONCAT44(local_res18._4_4_,uVar11);
                    iVar7 = local_res20;
                    if (uVar11 < 0x10000) goto LAB_1400017ea;
                  }
                  goto LAB_140001506;
                }
                if (1 < iVar7 - 1U) {
                  if (((pbVar24 != (byte *)0x0) && (*pbVar24 != 0)) &&
                     ((iVar9 = isalpha((uint)*pbVar24), iVar9 != 0 || (*pbVar24 == 0x5f)))) {
                    lVar21 = 1;
                    bVar6 = pbVar24[1];
                    while (bVar6 != 0) {
                      iVar9 = isalnum((uint)pbVar24[lVar21]);
                      if ((iVar9 == 0) && (pbVar24[lVar21] != 0x5f)) goto LAB_140001506;
                      lVar21 = lVar21 + 1;
                      bVar6 = pbVar24[lVar21];
                    }
                    if (local_d60 != 1) {
LAB_14000161f:
                      uVar22 = (undefined2)uVar11;
                      pbVar25 = (byte *)0x3;
                      goto LAB_1400016e8;
                    }
                    iVar9 = 0;
                    if (0 < local_res20) {
                      while( true ) {
                        iVar10 = strcmp((char *)((longlong)local_bb8 + (longlong)iVar9 * 0x1c),
                                        (char *)pbVar24);
                        if (iVar10 == 0) break;
                        iVar9 = iVar9 + 1;
                        if (local_res20 <= iVar9) goto LAB_140001506;
                      }
                      uVar11 = auStack_ba0[(longlong)iVar9 * 7];
                      if (uVar11 < 0x10000) goto LAB_14000161f;
                    }
                  }
                  goto LAB_140001506;
                }
                if (pbVar24 != (byte *)0x0) {
                  local_d50 = (byte *)0x0;
                  if ((0x2d < *pbVar24) ||
                     ((0x280000000001U >> ((longlong)(char)*pbVar24 & 0x3fU) & 1) == 0)) {
                    pbVar25 = (byte *)0x0;
                    uVar18 = strtoull(pbVar24,&local_d50);
                    if ((local_d50 != pbVar24) && (*local_d50 == 0)) {
                      uVar15 = 0xffff;
                      iVar9 = (&DAT_140003328)[lVar23 * 4];
                      if ((1 < iVar9 - 1U) && (uVar15 = 0xffff, iVar7 == 1)) {
                        uVar15 = 0xf;
                      }
                      if (uVar18 <= uVar15) {
                        if (iVar9 == 1) {
                          bVar30 = 0xff < uVar18;
                        }
                        else {
                          if (iVar9 == 2) {
                            pbVar25 = (byte *)0x3;
                            goto LAB_1400016e8;
                          }
                          bVar30 = iVar7 != 1;
                        }
                        pbVar25 = (byte *)((ulonglong)bVar30 + 2);
                        goto LAB_1400016e8;
                      }
                      goto LAB_140001506;
                    }
                  }
                }
                uVar26 = 0;
              }
              else {
                *pbVar17 = 0;
                if ((*pbVar27 != 0) &&
                   ((iVar9 = isalpha((uint)*pbVar27), iVar9 != 0 || (*pbVar27 == 0x5f)))) {
                  lVar23 = 1;
                  bVar6 = pbVar27[1];
                  while (bVar6 != 0) {
                    iVar9 = isalnum((uint)pbVar27[lVar23]);
                    if ((iVar9 == 0) && (pbVar27[lVar23] != 0x5f)) goto LAB_140001506;
                    lVar23 = lVar23 + 1;
                    bVar6 = pbVar27[lVar23];
                  }
                  sVar16 = strlen((char *)pbVar27);
                  if (sVar16 < 0x18) {
                    if (local_d60 == 0) {
                      if (0x5f < iVar7) goto LAB_140001506;
                      strcpy((char *)((longlong)local_bb8 + (longlong)iVar7 * 0x1c),(char *)pbVar27)
                      ;
                      local_res20 = iVar7 + 1;
                      auStack_ba0[(longlong)iVar7 * 7] = (uint)local_res18;
                      iVar7 = local_res20;
                    }
                    do {
                      pbVar27 = pbVar17 + 1;
                      if (0x20 < *pbVar27) break;
                      pbVar17 = pbVar27;
                    } while ((0x100002600U >> ((longlong)(char)*pbVar27 & 0x3fU) & 1) != 0);
                    sVar16 = strlen((char *)pbVar27);
                    pbVar17 = pbVar27 + sVar16;
                    while (pbVar24 = pbVar17, pbVar27 < pbVar24) {
                      if ((0x20 < pbVar24[-1]) ||
                         (pbVar17 = pbVar24 + -1,
                         (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
                    }
                    *pbVar24 = 0;
                    if (*pbVar27 == 0) goto LAB_1400017e3;
                    goto LAB_140001457;
                  }
                }
LAB_140001506:
                uVar26 = 0;
              }
LAB_14000150b:
              sVar16 = 0;
              if (uVar8 == 0) {
                if ((int)uVar26 == 0) goto LAB_140001811;
                puts("ERR big");
              }
              else if ((int)uVar26 == 0) {
                FUN_140001010("ERR asm %d\n",(ulonglong)uVar8,pbVar25,uVar26);
              }
              else {
                puts("ERR big");
              }
              free(pvVar13);
              free(_Str);
              return 2;
            }
LAB_1400017e3:
            uVar11 = (uint)local_res18;
LAB_1400017ea:
            pbVar25 = local_d48;
          } while (pbVar14 < local_d48);
        }
        local_d60 = local_d60 + 1;
        if (1 < local_d60) {
          sVar16 = (size_t)uVar11;
LAB_140001811:
          pFVar12 = (FILE *)__acrt_iob_func(1);
          fwrite(_Str,1,sVar16,pFVar12);
          free(pvVar13);
          free(_Str);
          return 0;
        }
      } while( true );
    }
    free(pvVar13);
  }
  goto LAB_1400011f7;
  while (uVar19 = uVar15, uVar15 != 4) {
LAB_1400018b1:
    uVar15 = uVar19 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar19) != (&DAT_14000352c)[uVar19])
    goto LAB_140001e38;
  }
  local_res18 = (byte *)0x0;
  pvVar13 = FUN_140001070((size_t *)&local_res18);
  pbVar25 = local_res18;
  if (pvVar13 != (void *)0x0) {
    uVar15 = 0;
    uVar19 = 0;
    pbVar14 = (byte *)0x0;
    local_d38[0] = 0;
    local_d38[1] = 0;
    local_d38[2] = 0;
    local_d38[3] = 0;
    local_d38[4] = 0;
    local_d38[5] = 0;
    local_d38[6] = 0;
    local_d38[7] = 0;
    local_d38[8] = 0;
    local_d38[9] = 0;
    local_d38[10] = 0;
    local_d38[0xb] = 0;
    local_d38[0xc] = 0;
    local_d38[0xd] = 0;
    local_d38[0xe] = 0;
    local_d38[0xf] = 0;
    if (local_res18 != (byte *)0x0) {
      do {
        bVar6 = pbVar14[(longlong)pvVar13];
        if (0x1d < bVar6) {
          free(pvVar13);
          puts("ERR op");
          return 2;
        }
        pbVar27 = pbVar14 + 1;
        uVar11 = (uint)uVar15;
        uVar8 = (uint)uVar19;
        switch(bVar6) {
        case 0:
          free(pvVar13);
          return 0;
        case 1:
          if (pbVar25 < pbVar14 + 2) goto LAB_140001b73;
          if (0xff < uVar11) {
LAB_140001ded:
            free(pvVar13);
            puts("ERR stack");
            return 5;
          }
          local_bb8[uVar15] = (ulonglong)pbVar27[(longlong)pvVar13];
          uVar15 = (ulonglong)(uVar11 + 1);
          pbVar27 = pbVar14 + 2;
          break;
        case 2:
          if (pbVar25 < pbVar14 + 3) goto LAB_140001b73;
          if (0xff < uVar11) goto LAB_140001ded;
          local_bb8[uVar15] = (ulonglong)*(ushort *)(pbVar27 + (longlong)pvVar13);
          uVar15 = (ulonglong)(uVar11 + 1);
          pbVar27 = pbVar14 + 3;
          break;
        case 3:
          if (0xfe < uVar11 - 1) goto LAB_140001ded;
          local_bb8[uVar15] = local_bb8[uVar11 - 1];
          uVar15 = (ulonglong)(uVar11 + 1);
          break;
        case 4:
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          break;
        default:
          if (uVar11 < 2) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          uVar18 = local_bb8[uVar15];
          uVar20 = local_bb8[uVar11 - 2];
          puVar1 = local_bb8 + (uVar11 - 2);
          switch(bVar6) {
          case 5:
            *puVar1 = uVar20 + uVar18;
            break;
          case 6:
            *puVar1 = uVar20 - uVar18;
            break;
          case 7:
            *puVar1 = uVar20 * uVar18;
            break;
          case 8:
            if (uVar18 == 0) {
LAB_140001d8d:
              free(pvVar13);
              puts("ERR div");
              return 6;
            }
            *puVar1 = uVar20 / uVar18;
            break;
          case 9:
            if (uVar18 == 0) goto LAB_140001d8d;
            *puVar1 = uVar20 % uVar18;
            break;
          default:
            *puVar1 = (ulonglong)(uVar20 == uVar18);
            break;
          case 0xb:
            *puVar1 = uVar20 & uVar18;
            break;
          case 0xc:
            *puVar1 = uVar20 | uVar18;
            break;
          case 0xd:
            *puVar1 = uVar20 ^ uVar18;
            break;
          case 0xe:
            if (uVar18 < 0x40) {
              *puVar1 = uVar20 << ((byte)uVar18 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0xf:
            if (uVar18 < 0x40) {
              *puVar1 = uVar20 >> ((byte)uVar18 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0x11:
            *puVar1 = (ulonglong)(uVar20 < uVar18);
          }
          break;
        case 10:
          if (uVar11 == 0) goto LAB_140001ded;
          local_bb8[uVar11 - 1] = -local_bb8[uVar11 - 1];
          break;
        case 0x10:
          if (uVar11 == 0) goto LAB_140001ded;
          local_bb8[uVar11 - 1] = ~local_bb8[uVar11 - 1];
          break;
        case 0x13:
          if (pbVar25 < pbVar14 + 3) goto LAB_140001b73;
          uVar4 = CONCAT11((pbVar14 + 2)[(longlong)pvVar13],pbVar27[(longlong)pvVar13]);
joined_r0x000140001be2:
          pbVar27 = (byte *)(ulonglong)uVar4;
          if (pbVar25 < (byte *)(ulonglong)uVar4) goto LAB_140001b73;
          break;
        case 0x14:
        case 0x15:
          if (pbVar25 < pbVar14 + 3) goto LAB_140001b73;
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          puVar2 = (ushort *)(pbVar27 + (longlong)pvVar13);
          if (bVar6 == 0x14) {
            bVar30 = local_bb8[uVar15] == 0;
          }
          else {
            bVar30 = local_bb8[uVar15] != 0;
          }
          pbVar27 = pbVar14 + 3;
          if (bVar30) {
            uVar4 = *puVar2;
            goto joined_r0x000140001be2;
          }
          break;
        case 0x16:
          if (pbVar25 < pbVar14 + 2) goto LAB_140001b73;
          if (0xf < pbVar27[(longlong)pvVar13]) {
LAB_140001daf:
            free(pvVar13);
            puts("ERR local");
            return 2;
          }
          if (0xff < uVar11) goto LAB_140001ded;
          local_bb8[uVar15] = local_d38[pbVar27[(longlong)pvVar13]];
          uVar15 = (ulonglong)(uVar11 + 1);
          pbVar27 = pbVar14 + 2;
          break;
        case 0x17:
          if (pbVar25 < pbVar14 + 2) goto LAB_140001b73;
          if (0xf < pbVar27[(longlong)pvVar13]) goto LAB_140001daf;
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          local_d38[pbVar27[(longlong)pvVar13]] = local_bb8[uVar15];
          pbVar27 = pbVar14 + 2;
          break;
        case 0x18:
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          FUN_140001010("%llu\n",local_bb8[uVar15],pbVar27,uVar18);
          break;
        case 0x19:
          if ((pbVar25 < pbVar14 + 3) ||
             (bVar6 = (pbVar14 + 2)[(longlong)pvVar13], bVar3 = pbVar27[(longlong)pvVar13],
             pbVar25 < (byte *)(ulonglong)CONCAT11(bVar6,bVar3))) goto LAB_140001b73;
          if (0x3f < uVar8) {
LAB_140001dce:
            free(pvVar13);
            puts("ERR call");
            return 5;
          }
          auStack_138[uVar19] = (int)pbVar14 + 3;
          uVar19 = (ulonglong)(uVar8 + 1);
          pbVar27 = (byte *)(ulonglong)CONCAT11(bVar6,bVar3);
          break;
        case 0x1a:
          if (uVar8 == 0) goto LAB_140001dce;
          uVar19 = (ulonglong)(uVar8 - 1);
          pbVar27 = (byte *)(ulonglong)auStack_138[uVar19];
          break;
        case 0x1b:
          if (uVar11 < 2) goto LAB_140001ded;
          uVar20 = local_bb8[uVar11 - 1];
          local_bb8[uVar11 - 1] = local_bb8[uVar11 - 2];
          local_bb8[uVar11 - 2] = uVar20;
          break;
        case 0x1c:
          if (0xfd < uVar11 - 2) goto LAB_140001ded;
          local_bb8[uVar15] = local_bb8[uVar11 - 2];
          uVar15 = (ulonglong)(uVar11 + 1);
          break;
        case 0x1d:
          if (uVar11 < 3) goto LAB_140001ded;
          uVar18 = local_bb8[uVar11 - 3];
          local_bb8[uVar11 - 3] = local_bb8[uVar11 - 2];
          local_bb8[uVar11 - 2] = local_bb8[uVar11 - 1];
          local_bb8[uVar11 - 1] = uVar18;
        }
        pbVar14 = pbVar27;
      } while (pbVar27 < pbVar25);
    }
LAB_140001b73:
    free(pvVar13);
    puts("ERR ip");
    return 4;
  }
LAB_1400011f7:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001F14 FUN_140001f14 (size=182) ----

void FUN_140001f14(void)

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
  uVar5 = FUN_140002484();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002478();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400025b4();
    atexit(FUN_1400025f0);
    uVar7 = FUN_14000247c();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_14000248c();
      bVar2 = FUN_1400024c8();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002478);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002478();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_14000249c();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002478();
      uVar5 = thunk_FUN_140002478();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400024e4(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001FCC FUN_140001fcc (size=16) ----

undefined8 FUN_140001fcc(void)

{
  FUN_1400024ac();
  return 0;
}

// ---- 0x140001FDC FUN_140001fdc (size=25) ----

void FUN_140001fdc(void)

{
  ulonglong uVar1;
  
  FUN_140002548();
  uVar1 = FUN_140002478();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001FF8 __scrt_common_main_seh (size=346) ----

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
    FUN_1400024e4(7);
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
      plVar6 = (longlong *)FUN_1400024d4();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_1400024dc();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001120(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002164;
    }
  }
  FUN_1400024e4(7);
LAB_140002164:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002174 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002188 __scrt_acquire_startup_lock (size=57) ----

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
LAB_1400021b6:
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
      if (bVar2) goto LAB_1400021b6;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x1400021C4 __scrt_initialize_crt (size=58) ----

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
  cVar1 = FUN_14000249c();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_14000249c();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_14000249c();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002200 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_1400024e4(5);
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

// ---- 0x14000228C __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002319) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002302;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002302:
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

// ---- 0x140002324 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140002348 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_14000249c();
    FUN_14000249c();
  }
  return 1;
}

// ---- 0x140002374 _onexit (size=58) ----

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

// ---- 0x1400023B0 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400023C8 __security_init_cookie (size=175) ----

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

// ---- 0x140002478 FUN_140002478 (size=3) ----

undefined8 FUN_140002478(void)

{
  return 0;
}

// ---- 0x14000247C FUN_14000247c (size=6) ----

undefined8 FUN_14000247c(void)

{
  return 1;
}

// ---- 0x140002484 FUN_140002484 (size=6) ----

undefined8 FUN_140002484(void)

{
  return 0x4000;
}

// ---- 0x14000248C FUN_14000248c (size=14) ----

void FUN_14000248c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002493. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x14000249C FUN_14000249c (size=3) ----

undefined1 FUN_14000249c(void)

{
  return 1;
}

// ---- 0x1400024A0 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400024A4 FUN_1400024a4 (size=8) ----

undefined * FUN_1400024a4(void)

{
  return &DAT_140005100;
}

// ---- 0x1400024AC FUN_1400024ac (size=27) ----

void FUN_1400024ac(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400024a4();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400024C8 FUN_1400024c8 (size=12) ----

bool FUN_1400024c8(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x1400024D4 FUN_1400024d4 (size=8) ----

undefined * FUN_1400024d4(void)

{
  return &DAT_140005120;
}

// ---- 0x1400024DC FUN_1400024dc (size=8) ----

undefined * FUN_1400024dc(void)

{
  return &DAT_140005118;
}

// ---- 0x1400024E4 FUN_1400024e4 (size=5) ----

void FUN_1400024e4(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400024F4 __scrt_is_managed_app (size=82) ----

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

// ---- 0x140002548 FUN_140002548 (size=14) ----

void FUN_140002548(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000254f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002558);
  return;
}

// ---- 0x140002558 FUN_140002558 (size=90) ----

undefined8 FUN_140002558(undefined8 *param_1)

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

// ---- 0x1400025B4 FUN_1400025b4 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400025b4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003a50; puVar1 < &DAT_140003a50; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400025F0 FUN_1400025f0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400025f0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003a60; puVar1 < &DAT_140003a60; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000262C __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002717) */
/* WARNING: Removing unreachable block (ram,0x000140002707) */
/* WARNING: Removing unreachable block (ram,0x0001400026e2) */
/* WARNING: Removing unreachable block (ram,0x000140002666) */
/* WARNING: Removing unreachable block (ram,0x000140002644) */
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

// ---- 0x1400028C8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x1400029B0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400029b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400029D6 FUN_1400029d6 (size=29) ----

void FUN_1400029d6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400029F4 FUN_1400029f4 (size=23) ----

bool FUN_1400029f4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
