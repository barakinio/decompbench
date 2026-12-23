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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001010 sub_140001010 (size=85) ----
int sub_140001010(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001070 sub_140001070 (size=173) ----
char *__fastcall sub_140001070(_QWORD *a1)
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

// ---- 0x140001120 main (size=3572) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  char *v12; // rsi
  unsigned __int64 v14; // r8
  int v15; // r14d
  int v16; // r15d
  __int64 v17; // rdi
  unsigned int v18; // r11d
  unsigned __int64 v19; // r12
  int v20; // eax
  unsigned __int64 v21; // rcx
  char v22; // dl
  unsigned __int64 v23; // rax
  __int64 v24; // rax
  char v25; // dl
  char *j; // rbx
  size_t v27; // rax
  char *v28; // rcx
  unsigned __int8 v29; // al
  char *v30; // rdx
  char *v31; // rax
  char *v32; // rsi
  int v33; // ecx
  __int64 v34; // rdi
  __int64 v35; // rdi
  size_t v36; // rax
  char *v37; // rcx
  unsigned __int8 v38; // al
  char *v39; // rdx
  char v40; // al
  const char *k; // rsi
  size_t v42; // rax
  char *v43; // rcx
  unsigned __int8 v44; // al
  char *v45; // rdx
  char v46; // al
  const char *v47; // rdi
  int v48; // ebx
  __int64 v49; // r15
  size_t v50; // rbx
  int v51; // r9d
  int v52; // r13d
  unsigned __int64 v53; // r14
  unsigned int v54; // esi
  __int64 v55; // r8
  __int64 v56; // rbx
  int v57; // ebx
  unsigned __int8 v58; // al
  __int64 v59; // rcx
  unsigned __int64 v60; // rax
  int v61; // edx
  _BOOL8 v62; // r8
  __int64 v63; // r11
  int v64; // ecx
  __int64 v65; // rax
  __int64 v66; // rdx
  __int64 v67; // rax
  FILE *v68; // rax
  __int64 v69; // rcx
  char v70; // al
  char *v71; // r14
  unsigned __int64 v72; // r15
  __int64 v73; // rbx
  __int64 v74; // r12
  unsigned __int64 v75; // rdi
  __int64 v76; // rcx
  unsigned __int64 v77; // r8
  char *v78; // rax
  unsigned __int64 v79; // r9
  __int64 v80; // rax
  unsigned __int64 v81; // r8
  char *v82; // r10
  char *v83; // r8
  int v84; // eax
  __int64 v85; // rdx
  __int64 v86; // rcx
  __int64 v87; // rcx
  int v88; // ecx
  __int64 v89; // rax
  __int64 v90; // r8
  __int64 v91; // rax
  __int64 v92; // rax
  __int64 v93; // r9
  char *v94; // [rsp+20h] [rbp-E0h]
  int v95; // [rsp+28h] [rbp-D8h]
  int i; // [rsp+2Ch] [rbp-D4h]
  _BYTE *Buffer; // [rsp+30h] [rbp-D0h]
  char *EndPtr; // [rsp+38h] [rbp-C8h] BYREF
  unsigned __int64 v99; // [rsp+40h] [rbp-C0h]
  _QWORD v100[16]; // [rsp+50h] [rbp-B0h] BYREF
  char Str[3248]; // [rsp+D0h] [rbp-30h] BYREF
  unsigned __int64 v102; // [rsp+DA0h] [rbp+CA0h] BYREF
  int v103; // [rsp+DA8h] [rbp+CA8h]

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc != 2 )
  {
LABEL_221:
    puts("ERR usage");
    return 2;
  }
  v9 = argv[1];
  v10 = 0;
  do
  {
    v11 = v9[v10++];
    if ( v11 != aAsm[v10 - 1] )
    {
      v69 = 0;
      do
      {
        v70 = v9[v69++];
        if ( v70 != aRun[v69 - 1] )
          goto LABEL_221;
      }
      while ( v69 != 4 );
      v102 = 0;
      v71 = sub_140001070(&v102);
      if ( v71 != nullptr )
      {
        v72 = v102;
        v73 = 0;
        v74 = 0;
        v75 = 0;
        memset(v100, 0, sizeof(v100));
        if ( v102 != 0 )
        {
          while ( 2 )
          {
            v76 = (unsigned __int8)v71[v75];
            v77 = ++v75;
            switch ( v76 )
            {
              case 0LL:
                free(v71);
                return 0;
              case 1LL:
                if ( ++v75 > v72 )
                  break;
                if ( (unsigned int)v73 >= 0x100 )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * v73 + 256] = (unsigned __int8)v71[v77];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 2LL:
                if ( v75 + 2 > v72 )
                  break;
                if ( (unsigned int)v73 >= 0x100 )
                  goto LABEL_218;
                v78 = &v71[v75];
                v75 += 2LL;
                *(_QWORD *)&Str[8 * v73 + 256] = (unsigned __int8)*v78
                                               | ((unsigned __int64)(unsigned __int8)v78[1] << 8);
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 3LL:
                if ( (unsigned int)(v73 - 1) > 0xFE )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * v73 + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 4LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                goto LABEL_213;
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
                if ( (unsigned int)v73 < 2 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                v79 = *(_QWORD *)&Str[8 * v73 + 256];
                v80 = (unsigned int)(v73 - 1);
                v81 = *(_QWORD *)&Str[8 * v80 + 256];
                v82 = &Str[8 * v80 + 256];
                switch ( (int)v76 )
                {
                  case 5:
                    *(_QWORD *)v82 = v79 + v81;
                    goto LABEL_213;
                  case 6:
                    *(_QWORD *)v82 = v81 - v79;
                    goto LABEL_213;
                  case 7:
                    *(_QWORD *)v82 = v79 * v81;
                    goto LABEL_213;
                  case 8:
                    if ( v79 == 0 )
                      goto LABEL_215;
                    *(_QWORD *)v82 = v81 / v79;
                    goto LABEL_213;
                  case 9:
                    if ( v79 == 0 )
                    {
LABEL_215:
                      free(v71);
                      puts("ERR div");
                      return 6;
                    }
                    *(_QWORD *)v82 = v81 % v79;
                    break;
                  case 11:
                    *(_QWORD *)v82 = v79 & v81;
                    goto LABEL_213;
                  case 12:
                    *(_QWORD *)v82 = v79 | v81;
                    goto LABEL_213;
                  case 13:
                    *(_QWORD *)v82 = v79 ^ v81;
                    goto LABEL_213;
                  case 14:
                    if ( v79 < 0x40 )
                      *(_QWORD *)v82 = v81 << v79;
                    else
                      *(_QWORD *)v82 = 0;
                    goto LABEL_213;
                  case 15:
                    if ( v79 < 0x40 )
                      *(_QWORD *)v82 = v81 >> v79;
                    else
                      *(_QWORD *)v82 = 0;
                    goto LABEL_213;
                  case 17:
                    *(_QWORD *)v82 = v81 < v79;
                    goto LABEL_213;
                  default:
                    *(_QWORD *)v82 = v81 == v79;
                    goto LABEL_213;
                }
                goto LABEL_213;
              case 10LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256] = -*(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                goto LABEL_213;
              case 16LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256] = ~*(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                goto LABEL_213;
              case 19LL:
                if ( v75 + 2 > v72 )
                  break;
                v75 = *(unsigned __int16 *)&v71[v75];
                if ( v75 > v72 )
                  break;
                goto LABEL_213;
              case 20LL:
              case 21LL:
                if ( v75 + 2 > v72 )
                  break;
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                v83 = &v71[v75];
                v75 += 2LL;
                v84 = 0;
                v85 = *(_QWORD *)&Str[8 * v73 + 256];
                if ( (_BYTE)v76 == 20 )
                  LOBYTE(v84) = v85 == 0;
                else
                  LOBYTE(v84) = v85 != 0;
                if ( v84 == 0 )
                  goto LABEL_213;
                v75 = *(unsigned __int16 *)v83;
                if ( v75 <= v72 )
                  goto LABEL_213;
                break;
              case 22LL:
                if ( v75 + 1 > v72 )
                  break;
                v86 = (unsigned __int8)v71[v75];
                if ( (unsigned __int8)v86 >= 0x10u )
                  goto LABEL_216;
                if ( (unsigned int)v73 >= 0x100 )
                  goto LABEL_218;
                ++v75;
                *(_QWORD *)&Str[8 * v73 + 256] = v100[v86];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 23LL:
                if ( v75 + 1 > v72 )
                  break;
                v87 = (unsigned __int8)v71[v75];
                if ( (unsigned __int8)v87 >= 0x10u )
                {
LABEL_216:
                  free(v71);
                  puts("ERR local");
                  return 2;
                }
                if ( (_DWORD)v73 == 0 )
                {
LABEL_218:
                  free(v71);
                  puts("ERR stack");
                  return 5;
                }
                v73 = (unsigned int)(v73 - 1);
                ++v75;
                v100[v87] = *(_QWORD *)&Str[8 * (unsigned int)v73 + 256];
LABEL_213:
                if ( v75 >= v72 )
                  break;
                continue;
              case 24LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                sub_140001010("%llu\n", *(_QWORD *)&Str[8 * (unsigned int)v73 + 256]);
                goto LABEL_213;
              case 25LL:
                if ( v75 + 2 > v72 || *(unsigned __int16 *)&v71[v75] > v72 )
                  goto LABEL_182;
                if ( (unsigned int)v74 >= 0x40 )
                {
LABEL_217:
                  free(v71);
                  puts("ERR call");
                  return 5;
                }
                v88 = v75 + 2;
                v75 = *(unsigned __int16 *)&v71[v75];
                *(_DWORD *)&Str[4 * v74 + 2944] = v88;
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_213;
              case 26LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_217;
                v74 = (unsigned int)(v74 - 1);
                v75 = *(unsigned int *)&Str[4 * (unsigned int)v74 + 2944];
                goto LABEL_213;
              case 27LL:
                if ( (unsigned int)v73 < 2 )
                  goto LABEL_218;
                v89 = (unsigned int)(v73 - 1);
                v90 = *(_QWORD *)&Str[8 * v89 + 256];
                *(_QWORD *)&Str[8 * v89 + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256];
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256] = v90;
                goto LABEL_213;
              case 28LL:
                v91 = (unsigned int)(v73 - 2);
                if ( (unsigned int)v91 > 0xFD )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * v73 + 256] = *(_QWORD *)&Str[8 * v91 + 256];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 29LL:
                if ( (unsigned int)v73 < 3 )
                  goto LABEL_218;
                v92 = (unsigned int)(v73 - 3);
                v93 = *(_QWORD *)&Str[8 * v92 + 256];
                *(_QWORD *)&Str[8 * v92 + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256];
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256] = v93;
                goto LABEL_213;
              default:
                free(v71);
                puts("ERR op");
                return 2;
            }
            break;
          }
        }
LABEL_182:
        free(v71);
        puts("ERR ip");
        return 4;
      }
LABEL_8:
      puts("ERR mem");
      return 3;
    }
  }
  while ( v10 != 4 );
  v102 = 0;
  v94 = sub_140001070(&v102);
  v12 = v94;
  if ( v94 == nullptr )
    goto LABEL_8;
  Buffer = malloc(0x10000u);
  if ( Buffer == nullptr )
  {
    free(v94);
    goto LABEL_8;
  }
  v14 = v102;
  v15 = 0;
  v99 = v102;
  v16 = 0;
  v103 = 0;
  v95 = 0;
  v17 = 0x100002600LL;
  while ( 1 )
  {
    v18 = 0;
    v19 = 0;
    v20 = 0;
    LODWORD(v102) = 0;
    if ( v14 != 0 )
      break;
LABEL_132:
    v95 = ++v16;
    if ( v16 >= 2 )
    {
      v50 = v18;
      goto LABEL_134;
    }
  }
  while ( 2 )
  {
    v21 = 0;
    for ( i = v20 + 1; v19 < v14; Str[v21++] = v22 )
    {
      v22 = v12[v19];
      if ( v22 == 10 )
        break;
      if ( v21 + 1 >= 0x100 )
        goto LABEL_74;
      ++v19;
    }
    Str[v21] = 0;
    v23 = v19 + 1;
    if ( v19 >= v14 )
      v23 = v19;
    v19 = v23;
    v24 = 0;
    if ( v21 != 0 )
    {
      while ( 1 )
      {
        v25 = Str[v24];
        if ( v25 == 59 || v25 == 35 )
          break;
        if ( ++v24 >= v21 )
          goto LABEL_23;
      }
      Str[v24] = 0;
    }
LABEL_23:
    for ( j = Str; (unsigned __int8)*j <= 0x20u && _bittest64(&v17, (unsigned __int8)*j); ++j )
      ;
    v27 = strlen(j);
    v28 = &j[v27];
    if ( &j[v27] > j )
    {
      do
      {
        v29 = *(v28 - 1);
        v30 = v28 - 1;
        if ( v29 > 0x20u )
          break;
        if ( !_bittest64(&v17, v29) )
          break;
        --v28;
      }
      while ( v30 > j );
    }
    *v28 = 0;
    if ( *j == 0 )
      goto LABEL_130;
    v31 = strchr(j, 58);
    v32 = v31;
    if ( v31 != nullptr )
    {
      *v31 = 0;
      v33 = (unsigned __int8)*j;
      if ( (_BYTE)v33 == 0 || isalpha(v33) == 0 && *j != 95 )
        goto LABEL_73;
      v34 = 1;
      if ( j[1] != 0 )
      {
        while ( isalnum((unsigned __int8)j[v34]) != 0 || j[v34] == 95 )
        {
          if ( j[++v34] == 0 )
            goto LABEL_40;
        }
        goto LABEL_73;
      }
LABEL_40:
      if ( strlen(j) >= 0x18 )
        goto LABEL_73;
      if ( v16 == 0 )
      {
        if ( v15 >= 96 )
          goto LABEL_73;
        v35 = 28LL * v15;
        strcpy(&Str[v35 + 256], j);
        v103 = ++v15;
        *(_DWORD *)&Str[v35 + 280] = v102;
      }
      j = v32 + 1;
      v17 = 0x100002600LL;
      while ( (unsigned __int8)*j <= 0x20u && _bittest64(&v17, (unsigned __int8)*j) )
        ++j;
      v36 = strlen(j);
      v37 = &j[v36];
      if ( &j[v36] > j )
      {
        do
        {
          v38 = *(v37 - 1);
          v39 = v37 - 1;
          if ( v38 > 0x20u )
            break;
          if ( !_bittest64(&v17, v38) )
            break;
          --v37;
        }
        while ( v39 > j );
      }
      *v37 = 0;
      if ( *j == 0 )
      {
        v12 = v94;
LABEL_130:
        v18 = v102;
        goto LABEL_131;
      }
    }
    v40 = *j;
    for ( k = j; v40 != 0; v40 = *++j )
    {
      if ( v40 == 32 )
        break;
      if ( v40 == 9 )
        break;
    }
    if ( *j != 0 )
    {
      *j++ = 0;
      while ( (unsigned __int8)*j <= 0x20u && _bittest64(&v17, (unsigned __int8)*j) )
        ++j;
      v42 = strlen(j);
      v43 = &j[v42];
      if ( &j[v42] > j )
      {
        do
        {
          v44 = *(v43 - 1);
          v45 = v43 - 1;
          if ( v44 > 0x20u )
            break;
          if ( !_bittest64(&v17, v44) )
            break;
          --v43;
        }
        while ( v45 > j );
      }
      *v43 = 0;
      v46 = *j;
    }
    else
    {
      v46 = 0;
    }
    v47 = nullptr;
    if ( v46 != 0 )
      v47 = j;
    v48 = 0;
    while ( 1 )
    {
      v49 = 2LL * v48;
      if ( strcmp(k, (&off_140003320)[2 * v48]) == 0 )
        break;
      if ( ++v48 >= 30 )
        goto LABEL_73;
    }
    if ( v48 < 0 )
      goto LABEL_73;
    v52 = dword_14000332C[4 * v48];
    LOWORD(v53) = 0;
    LOWORD(v54) = 0;
    if ( v52 == 0 )
    {
      if ( v47 != nullptr )
        goto LABEL_73;
      v55 = 1;
      goto LABEL_113;
    }
    if ( (unsigned int)(v52 - 1) > 1 )
    {
      if ( v47 == nullptr || *v47 == 0 || isalpha(*(unsigned __int8 *)v47) == 0 && *v47 != 95 )
        goto LABEL_73;
      v56 = 1;
      if ( v47[1] != 0 )
      {
        while ( isalnum((unsigned __int8)v47[v56]) != 0 || v47[v56] == 95 )
        {
          if ( v47[++v56] == 0 )
            goto LABEL_91;
        }
LABEL_73:
        v12 = v94;
LABEL_74:
        v50 = 0;
        v51 = 0;
        goto LABEL_75;
      }
LABEL_91:
      if ( v95 == 1 )
      {
        v57 = 0;
        if ( v103 <= 0 )
          goto LABEL_73;
        while ( strcmp(&Str[28 * v57 + 256], v47) != 0 )
        {
          if ( ++v57 >= v103 )
            goto LABEL_73;
        }
        v54 = *(_DWORD *)&Str[28 * v57 + 280];
        if ( v54 > 0xFFFF )
          goto LABEL_73;
      }
      v55 = 3;
      goto LABEL_113;
    }
    if ( v47 != nullptr )
    {
      v58 = *v47;
      EndPtr = nullptr;
      if ( v58 > 0x2Du || (v59 = 0x280000000001LL, !_bittest64(&v59, v58)) )
      {
        v53 = strtoull(v47, &EndPtr, 0);
        if ( EndPtr != v47 && *EndPtr == 0 )
        {
          v60 = 0xFFFF;
          v61 = dword_140003328[4 * v48];
          if ( (unsigned int)(v61 - 1) > 1 && v52 == 1 )
            v60 = 15;
          if ( v53 > v60 )
            goto LABEL_73;
          if ( v61 == 1 )
          {
            v62 = v53 > 0xFF;
          }
          else
          {
            if ( v61 == 2 )
            {
              v55 = 3;
              goto LABEL_113;
            }
            v62 = v52 != 1;
          }
          v55 = v62 + 2;
LABEL_113:
          if ( v95 == 1 )
          {
            v63 = (unsigned int)v102;
            if ( (unsigned __int64)(unsigned int)v102 + v55 > 0x10000 )
            {
              v12 = v94;
              v50 = 0;
              v51 = 1;
              goto LABEL_75;
            }
            Buffer[(unsigned int)v102] = dword_140003328[2 * v49];
            v64 = dword_140003328[2 * v49];
            v65 = (unsigned int)(v63 + 1);
            v66 = v65;
            if ( v64 == 1 )
            {
              if ( v55 != 2 )
              {
                Buffer[v63] = 2;
                Buffer[(unsigned int)(v63 + 2)] = BYTE1(v53);
              }
              Buffer[v65] = v53;
            }
            else if ( v64 == 2 )
            {
              Buffer[v65] = v53;
              Buffer[(unsigned int)(v63 + 2)] = BYTE1(v53);
            }
            else if ( v52 == 1 )
            {
              Buffer[v65] = v53;
            }
            else
            {
              v67 = (unsigned int)(v63 + 2);
              if ( v52 == 2 )
              {
                Buffer[v66] = v53;
                Buffer[v67] = BYTE1(v53);
              }
              else
              {
                Buffer[v66] = v54;
                Buffer[v67] = BYTE1(v54);
              }
            }
          }
          else
          {
            LODWORD(v63) = v102;
          }
          v12 = v94;
          v18 = v55 + v63;
          LODWORD(v102) = v18;
          if ( v18 > 0xFFFF )
            goto LABEL_74;
          v15 = v103;
          v16 = v95;
          v17 = 0x100002600LL;
LABEL_131:
          v14 = v99;
          v20 = i;
          if ( v19 >= v99 )
            goto LABEL_132;
          continue;
        }
      }
    }
    break;
  }
  v12 = v94;
  v50 = 0;
  v51 = 0;
LABEL_75:
  if ( i != 0 )
  {
    if ( v51 != 0 )
LABEL_77:
      puts("ERR big");
    else
      sub_140001010("ERR asm %d\n", i);
    free(v12);
    free(Buffer);
    return 2;
  }
  if ( v51 != 0 )
    goto LABEL_77;
LABEL_134:
  v68 = _acrt_iob_func(1u);
  fwrite(Buffer, 1u, v50, v68);
  free(v12);
  free(Buffer);
  return 0;
}

// ---- 0x1400024A0 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400024E8 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400029B0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400029D0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
