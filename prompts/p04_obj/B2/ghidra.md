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

- Program: `p04_obj`
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p04_obj / B2

## File
- binary: `p04_obj.exe`
- sha256: `5cb5a3602ad86fd779475849d97f2ce29c26e0dae232b62c60c8a95d8822492a`
- size: 14336 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2428 (VA 0x140002428)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1CAC | 0x1E00 | 5.888 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xFEE | 0x1000 | 4.237 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x1B0 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x1D4 | 0x200 | 3.526 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x2C | 0x200 | 0.661 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `free`, `malloc`, `_set_new_mode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (19): `_set_app_type`, `_configure_narrow_argv`, `_errno`, `_get_initial_narrow_environment`, `_initterm`, `terminate`, `exit`, `_exit`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_seh_filter_exe`, `_initterm_e`, `_crt_atexit`, `_initialize_onexit_table`, `_register_onexit_function`, `_initialize_narrow_environment`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `__stdio_common_vfprintf`, `__acrt_iob_func`, `_set_fmode`, `__p__commode`, `puts`, `fread`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoll`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140004040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

141 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003020 | .rdata | ascii | ` <` |
| 0x140003028 | .rdata | ascii | `6<` |
| 0x140003030 | .rdata | ascii | `T<` |
| 0x140003040 | .rdata | ascii | `v<` |
| 0x140003068 | .rdata | ascii | `6=` |
| 0x140003078 | .rdata | ascii | `,=` |
| 0x1400030A0 | .rdata | ascii | `t>` |
| 0x1400030B0 | .rdata | ascii | `l=` |
| 0x1400030C0 | .rdata | ascii | `\\=` |
| 0x140003108 | .rdata | ascii | `$>` |
| 0x140003110 | .rdata | ascii | `2>` |
| 0x140003118 | .rdata | ascii | `<>` |
| 0x140003120 | .rdata | ascii | `F>` |
| 0x140003128 | .rdata | ascii | `J=` |
| 0x140003198 | .rdata | ascii | `@=` |
| 0x1400031B8 | .rdata | ascii | `P,` |
| 0x1400031C0 | .rdata | ascii | `p,` |
| 0x1400031C8 | .rdata | ascii | `p,` |
| 0x1400031D8 | .rdata | ascii | `2,` |
| 0x140003240 | .rdata | ascii | `scale` |
| 0x140003248 | .rdata | ascii | `offset` |
| 0x140003250 | .rdata | ascii | `accum` |
| 0x140003258 | .rdata | ascii | `mix` |
| 0x140003260 | .rdata | ascii | `ERR mem` |
| 0x140003268 | .rdata | ascii | `new` |
| 0x140003270 | .rdata | ascii | `ERR cmd` |
| 0x140003278 | .rdata | ascii | `ERR handle` |
| 0x140003288 | .rdata | ascii | `new %d %s` |
| 0x140003294 | .rdata | ascii | `step` |
| 0x1400032A0 | .rdata | ascii | `%lld step %lld` |
| 0x1400032B0 | .rdata | ascii | `reset` |
| 0x1400032B8 | .rdata | ascii | `%lld reset` |
| 0x1400032C4 | .rdata | ascii | `info` |
| 0x1400032D0 | .rdata | ascii | `%lld %s refs=%u` |
| 0x1400032E8 | .rdata | ascii | `release` |
| 0x1400032F0 | .rdata | ascii | `release %lld freed=%d live=%u` |
| 0x140003310 | .rdata | ascii | `stats` |
| 0x140003318 | .rdata | ascii | `stats live=%u slots=%d` |
| 0x140003398 | .rdata | ascii | `@@` |
| 0x140003510 | .rdata | ascii | `85` |
| 0x140003518 | .rdata | ascii | `I$` |
| 0x14000351C | .rdata | ascii | `_$` |
| 0x140003524 | .rdata | ascii | `5*` |
| 0x140003528 | .rdata | ascii | `D*` |
| 0x140003534 | .rdata | ascii | `K+` |
| 0x140003540 | .rdata | ascii | `v,` |
| 0x1400037FB | .rdata | ascii | `p!` |
| 0x14000386F | .rdata | ascii | `P!` |
| 0x140003884 | .rdata | ascii | `\\8` |
| 0x140003894 | .rdata | ascii | `\\8` |
| 0x1400038AC | .rdata | ascii | `\\8` |
| 0x1400038D8 | .rdata | ascii | `v,` |
| 0x1400038E4 | .rdata | ascii | ` $` |
| 0x1400038E8 | .rdata | ascii | `v,` |
| 0x140003908 | .rdata | ascii | `G%` |
| 0x140003958 | .rdata | ascii | `h<` |
| 0x140003960 | .rdata | ascii | `X:` |
| 0x140003970 | .rdata | ascii | `@0` |
| 0x140003984 | .rdata | ascii | `x0` |
| 0x14000399C | .rdata | ascii | `x;` |
| 0x1400039A8 | .rdata | ascii | `>?` |
| 0x1400039AC | .rdata | ascii | `\`1` |
| 0x1400039BC | .rdata | ascii | `^?` |
| 0x1400039C0 | .rdata | ascii | `h0` |
| 0x140003A38 | .rdata | ascii | ` <` |
| 0x140003A40 | .rdata | ascii | `6<` |
| 0x140003A48 | .rdata | ascii | `T<` |
| 0x140003A58 | .rdata | ascii | `v<` |
| 0x140003A80 | .rdata | ascii | `6=` |
| 0x140003A90 | .rdata | ascii | `,=` |
| 0x140003AB8 | .rdata | ascii | `t>` |
| 0x140003AC8 | .rdata | ascii | `l=` |
| 0x140003AD8 | .rdata | ascii | `\\=` |
| 0x140003B20 | .rdata | ascii | `$>` |
| 0x140003B28 | .rdata | ascii | `2>` |
| 0x140003B30 | .rdata | ascii | `<>` |
| 0x140003B38 | .rdata | ascii | `F>` |
| 0x140003B40 | .rdata | ascii | `J=` |
| 0x140003BB0 | .rdata | ascii | `@=` |
| 0x140003BC2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003BDC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003BF2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C08 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003C22 | .rdata | ascii | `InitializeSListHead` |
| 0x140003C38 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C56 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C68 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C78 | .rdata | ascii | `__C_specific_handler` |
| 0x140003C90 | .rdata | ascii | `__current_exception` |
| 0x140003CA6 | .rdata | ascii | `__current_exception_context` |
| 0x140003CC2 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003CD6 | .rdata | ascii | `free` |
| 0x140003CDE | .rdata | ascii | `malloc` |
| 0x140003CE8 | .rdata | ascii | `_errno` |
| 0x140003CF2 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003D04 | .rdata | ascii | `fread` |
| 0x140003D0C | .rdata | ascii | `puts` |
| 0x140003D14 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003D2E | .rdata | ascii | `realloc` |
| 0x140003D34 | .rdata | utf16 | `cc` |
| 0x140003D38 | .rdata | ascii | `strtoll` |
| 0x140003D42 | .rdata | ascii | `strlen` |
| 0x140003D4C | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D5A | .rdata | utf16 | `eB` |
| 0x140003D5E | .rdata | ascii | `_set_app_type` |
| 0x140003D6E | .rdata | ascii | `__setusermatherr` |
| 0x140003D82 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D9C | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003DBE | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003DDC | .rdata | utf16 | `t6` |
| 0x140003DE0 | .rdata | ascii | `_initterm` |
| 0x140003DE8 | .rdata | utf16 | `m7` |
| 0x140003DEC | .rdata | ascii | `_initterm_e` |
| 0x140003DF6 | .rdata | utf16 | `eU` |
| 0x140003DFA | .rdata | ascii | `exit` |
| 0x140003E02 | .rdata | ascii | `_exit` |
| 0x140003E06 | .rdata | utf16 | `tT` |
| 0x140003E0A | .rdata | ascii | `_set_fmode` |
| 0x140003E18 | .rdata | ascii | `__p___argc` |
| 0x140003E26 | .rdata | ascii | `__p___argv` |
| 0x140003E34 | .rdata | ascii | `_cexit` |
| 0x140003E3E | .rdata | ascii | `_c_exit` |
| 0x140003E44 | .rdata | utf16 | `t=` |
| 0x140003E48 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E76 | .rdata | ascii | `_configthreadlocale` |
| 0x140003E8C | .rdata | ascii | `_set_new_mode` |
| 0x140003E9C | .rdata | ascii | `__p__commode` |
| 0x140003EAC | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003EC8 | .rdata | ascii | `_register_onexit_function` |
| 0x140003EE4 | .rdata | ascii | `_crt_atexit` |
| 0x140003EEE | .rdata | utf16 | `tg` |
| 0x140003EF2 | .rdata | ascii | `terminate` |
| 0x140003EFC | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003F1C | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003F3E | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003F5E | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F80 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140003FA2 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003FC2 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003FE6 | .rdata | ascii | `memcpy` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  c03b0000 00000000 da3b0000 00000000
140003010  f03b0000 00000000 063c0000 00000000
140003020  203c0000 00000000 363c0000 00000000
140003030  543c0000 00000000 00000000 00000000
140003040  763c0000 00000000 8e3c0000 00000000
140003050  a43c0000 00000000 e43f0000 00000000
140003060  00000000 00000000 363d0000 00000000
140003070  00000000 00000000 2c3d0000 00000000
140003080  d43c0000 00000000 dc3c0000 00000000
140003090  8a3e0000 00000000 00000000 00000000
1400030A0  743e0000 00000000 00000000 00000000
1400030B0  6c3d0000 00000000 00000000 00000000
1400030C0  5c3d0000 00000000 803d0000 00000000
1400030D0  e63c0000 00000000 bc3d0000 00000000
1400030E0  de3d0000 00000000 f03e0000 00000000
1400030F0  f83d0000 00000000 003e0000 00000000
140003100  163e0000 00000000 243e0000 00000000
140003110  323e0000 00000000 3c3e0000 00000000
140003120  463e0000 00000000 4a3d0000 00000000
140003130  ea3d0000 00000000 e23e0000 00000000
140003140  aa3e0000 00000000 c63e0000 00000000
140003150  9a3d0000 00000000 00000000 00000000
140003160  123d0000 00000000 f03c0000 00000000
140003170  083e0000 00000000 9a3e0000 00000000
140003180  0a3d0000 00000000 023d0000 00000000
140003190  00000000 00000000 403d0000 00000000
1400031A0  00000000 00000000 50100040 01000000
1400031B0  50100040 01000000 502c0040 01000000
1400031C0  702c0040 01000000 702c0040 01000000
1400031D0  00000000 00000000 322c0040 01000000
1400031E0  00000000 00000000 90220040 01000000
1400031F0  00000000 00000000 00000000 00000000
140003200  c8210040 01000000 80220040 01000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  7363616c 65000000 6f666673 65740000
140003250  61636375 6d000000 6d697800 00000000
140003260  45525220 6d656d00 6e657700 00000000
140003270  45525220 636d6400 45525220 68616e64
140003280  6c650000 00000000 6e657720 25642025
140003290  730a0000 73746570 00000000 00000000
1400032A0  256c6c64 20737465 7020256c 6c640a00
1400032B0  72657365 74000000 256c6c64 20726573
1400032C0  65740a00 696e666f 00000000 00000000
1400032D0  256c6c64 20257320 72656673 3d25750a
1400032E0  00000000 00000000 72656c65 61736500
1400032F0  72656c65 61736520 256c6c64 20667265
140003300  65643d25 64206c69 76653d25 750a0000
140003310  73746174 73000000 73746174 73206c69
140003320  76653d25 7520736c 6f74733d 25640a00
140003330  ffffffff ffffffff ffffffff ffffffff
140003340  40010000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 40400040 01000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  a8310040 01000000 b8310040 01000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00010000 00000000 00000000 00000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00350040 01000000 00000000 00000000
140003450  00000000 00000000 b0310040 01000000
140003460  c0310040 01000000 c8310040 01000000
140003470  d0310040 01000000 d8310040 01000000
140003480  00000000 00000000 00000000 00000000
140003490  00000000 00000000 00000000 00000000
1400034A0  00000000 00000000 00000000 00000000
1400034B0  00000000 00000000 00000000 00000000
1400034C0  00000000 00000000 00000000 00000000
1400034D0  00000000 00000000 00000000 00000000
1400034E0  00000000 00000000 00000000 00000000
1400034F0  00000000 00000000 00000000 00000000
140003500  18000000 03800380 18350000 20000000
140003510  38350000 10000000 49240000 5f240000
140003520  ef250000 352a0000 442a0000 a62a0000
140003530  f62a0000 4b2b0000 00100000 901b0000
140003540  762c0000 36000000 00000000 00000000
140003550  00000000 00000000 00000000 00000000
140003560  00000000 00000000 00000000 00000000
140003570  00000000 00000000 00000000 00000000
140003580  00000000 00000000 00000000 00000000
140003590  00000000 00000000 00000000 00000000
1400035A0  00000000 00000000 00000000 00000000
1400035B0  00000000 00000000 00000000 00000000
1400035C0  00000000 00000000 00000000 00000000
1400035D0  00000000 00000000 00000000 00000000
1400035E0  00000000 00000000 00000000 00000000
1400035F0  00000000 00000000 00000000 00000000
140003600  00000000 00000000 00000000 00000000
140003610  00000000 00000000 00000000 00000000
140003620  00000000 00000000 00000000 00000000
140003630  00000000 00000000 00000000 00000000
140003640  00000000 00000000 00000000 00000000
140003650  00000000 00000000 00000000 00000000
140003660  00000000 00000000 00000000 00000000
140003670  00000000 00000000 00000000 00000000
140003680  00000000 00000000 00000000 00000000
140003690  00000000 00000000 00000000 00000000
1400036A0  00000000 00000000 00000000 00000000
1400036B0  00000000 00000000 00000000 00000000
1400036C0  00000000 00000000 00000000 00000000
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
140003780  00000000 00000000 00000000 00000000
140003790  00000000 00000000 00000000 00000000
1400037A0  00000000 00000000 00000000 00000000
1400037B0  00000000 00000000 00000000 00000000
1400037C0  00000000 00000000 00000000 00000000
1400037D0  00000000 00000000 00000000 00000000
1400037E0  00000000 00000000 010a0400 0a340600
1400037F0  0a320670 01060200 06320270 21050200
140003800  05340600 90110000 c2110000 f4370000
140003810  21000200 00340600 90110000 c2110000
140003820  f4370000 01820800 82640600 10740900
140003830  10340700 10320ce0 01060200 06320230
140003840  010f0600 0f640700 0f340600 0f320b70
140003850  011b0400 1b521770 16601530 01180800
140003860  18014f00 09f007c0 05700460 03300250
140003870  21150400 15e44e00 08d45800 c0150000
140003880  4b160000 5c380000 21000000 c0150000
140003890  4b160000 5c380000 21000400 00e44e00
1400038A0  00d45800 c0150000 4b160000 5c380000
1400038B0  01040100 04420000 090f0600 0f640900
1400038C0  0f340800 0f520b70 902b0000 02000000
1400038D0  d5220000 da230000 762c0000 da230000
1400038E0  0e240000 20240000 762c0000 da230000
1400038F0  01060200 06320250 09040100 04220000
140003900  902b0000 01000000 47250000 d1250000
140003910  942c0000 d1250000 01020100 02500000
140003920  010d0400 0d340a00 0d520650 01140800
140003930  14640700 14540600 14340500 14121070
140003940  01000000 00000000 01000000 183a0000
140003950  00000000 00000000 683c0000 00300000
140003960  583a0000 00000000 00000000 c23c0000
140003970  40300000 903a0000 00000000 00000000
140003980  fc3e0000 78300000 d83a0000 00000000
140003990  00000000 1c3f0000 c0300000 783b0000
1400039A0  00000000 00000000 3e3f0000 60310000
1400039B0  803a0000 00000000 00000000 5e3f0000
1400039C0  68300000 b03b0000 00000000 00000000
1400039D0  803f0000 98310000 c83a0000 00000000
1400039E0  00000000 a23f0000 b0300000 b83a0000
1400039F0  00000000 00000000 c23f0000 a0300000
140003A00  00000000 00000000 00000000 00000000
140003A10  00000000 00000000 c03b0000 00000000
140003A20  da3b0000 00000000 f03b0000 00000000
140003A30  063c0000 00000000 203c0000 00000000
140003A40  363c0000 00000000 543c0000 00000000
140003A50  00000000 00000000 763c0000 00000000
140003A60  8e3c0000 00000000 a43c0000 00000000
140003A70  e43f0000 00000000 00000000 00000000
140003A80  363d0000 00000000 00000000 00000000
140003A90  2c3d0000 00000000 d43c0000 00000000
140003AA0  dc3c0000 00000000 8a3e0000 00000000
140003AB0  00000000 00000000 743e0000 00000000
140003AC0  00000000 00000000 6c3d0000 00000000
140003AD0  00000000 00000000 5c3d0000 00000000
140003AE0  803d0000 00000000 e63c0000 00000000
140003AF0  bc3d0000 00000000 de3d0000 00000000
140003B00  f03e0000 00000000 f83d0000 00000000
140003B10  003e0000 00000000 163e0000 00000000
140003B20  243e0000 00000000 323e0000 00000000
140003B30  3c3e0000 00000000 463e0000 00000000
140003B40  4a3d0000 00000000 ea3d0000 00000000
140003B50  e23e0000 00000000 aa3e0000 00000000
140003B60  c63e0000 00000000 9a3d0000 00000000
140003B70  00000000 00000000 123d0000 00000000
140003B80  f03c0000 00000000 083e0000 00000000
140003B90  9a3e0000 00000000 0a3d0000 00000000
140003BA0  023d0000 00000000 00000000 00000000
140003BB0  403d0000 00000000 00000000 00000000
140003BC0  80045175 65727950 6572666f 726d616e
140003BD0  6365436f 756e7465 72004102 47657443
140003BE0  75727265 6e745072 6f636573 73496400
140003BF0  45024765 74437572 72656e74 54687265
140003C00  61644964 00001903 47657453 79737465
140003C10  6d54696d 65417346 696c6554 696d6500
140003C20  9903496e 69746961 6c697a65 534c6973
140003C30  74486561 6400b705 53657455 6e68616e
140003C40  646c6564 45786365 7074696f 6e46696c
140003C50  74657200 a4024765 744d6f64 756c6548
140003C60  616e646c 65570000 4b45524e 454c3332
140003C70  2e646c6c 00000800 5f5f435f 73706563
140003C80  69666963 5f68616e 646c6572 00001b00
140003C90  5f5f6375 7272656e 745f6578 63657074
140003CA0  696f6e00 1c005f5f 63757272 656e745f
140003CB0  65786365 7074696f 6e5f636f 6e746578
140003CC0  74005643 52554e54 494d4531 34302e64
140003CD0  6c6c0000 18006672 65650000 19006d61
140003CE0  6c6c6f63 00002100 5f657272 6e6f0000
140003CF0  00005f5f 61637274 5f696f62 5f66756e
140003D00  63008300 66726561 64009300 70757473
140003D10  00000300 5f5f7374 64696f5f 636f6d6d
140003D20  6f6e5f76 66707269 6e746600 1a007265
140003D30  616c6c6f 63006300 73747274 6f6c6c00
140003D40  8b007374 726c656e 00004000 5f736568
140003D50  5f66696c 7465725f 65786500 42005f73
140003D60  65745f61 70705f74 79706500 09005f5f
140003D70  73657475 7365726d 61746865 72720000
140003D80  18005f63 6f6e6669 67757265 5f6e6172
140003D90  726f775f 61726776 00003300 5f696e69
140003DA0  7469616c 697a655f 6e617272 6f775f65
140003DB0  6e766972 6f6e6d65 6e740000 28005f67
140003DC0  65745f69 6e697469 616c5f6e 6172726f
140003DD0  775f656e 7669726f 6e6d656e 74003600
140003DE0  5f696e69 74746572 6d003700 5f696e69
140003DF0  74746572 6d5f6500 55006578 69740000
140003E00  23005f65 78697400 54005f73 65745f66
140003E10  6d6f6465 00000400 5f5f705f 5f5f6172
140003E20  67630000 05005f5f 705f5f5f 61726776
140003E30  00001600 5f636578 69740000 15005f63
140003E40  5f657869 74003d00 5f726567 69737465
140003E50  725f7468 72656164 5f6c6f63 616c5f65
140003E60  78655f61 74657869 745f6361 6c6c6261
140003E70  636b0000 08005f63 6f6e6669 67746872
140003E80  6561646c 6f63616c 65001600 5f736574
140003E90  5f6e6577 5f6d6f64 65000100 5f5f705f
140003EA0  5f636f6d 6d6f6465 00003400 5f696e69
140003EB0  7469616c 697a655f 6f6e6578 69745f74
140003EC0  61626c65 00003c00 5f726567 69737465
140003ED0  725f6f6e 65786974 5f66756e 6374696f
140003EE0  6e001e00 5f637274 5f617465 78697400
140003EF0  67007465 726d696e 61746500 6170692d
140003F00  6d732d77 696e2d63 72742d68 6561702d
140003F10  6c312d31 2d302e64 6c6c0000 6170692d
140003F20  6d732d77 696e2d63 72742d72 756e7469
140003F30  6d652d6c 312d312d 302e646c 6c006170
140003F40  692d6d73 2d77696e 2d637274 2d737464
140003F50  696f2d6c 312d312d 302e646c 6c006170
140003F60  692d6d73 2d77696e 2d637274 2d636f6e
140003F70  76657274 2d6c312d 312d302e 646c6c00
140003F80  6170692d 6d732d77 696e2d63 72742d73
140003F90  7472696e 672d6c31 2d312d30 2e646c6c
140003FA0  00006170 692d6d73 2d77696e 2d637274
140003FB0  2d6d6174 682d6c31 2d312d30 2e646c6c
140003FC0  00006170 692d6d73 2d77696e 2d637274
140003FD0  2d6c6f63 616c652d 6c312d31 2d302e64
140003FE0  6c6c 00003c00 6d656d63 70790000
~~~

.data
~~~
140004000  ffffffff 01000000 01000000 02000000
140004010  00000800 00000000 00000002 00000000
140004020  ffffffff ffffffff 00000000 00000000
140004030  00000000 00000000 00000000 00000000
140004040  32a2df2d 992b0000 00000000 00000000
140004050  00000000 00000000 00000000 00000000
140004060  00000000 00000000 00000000 00000000
140004070  00000000 00000000 00000000 00000000
140004080  cd5d20d2 66d4ffff 00000000 00000000
140004090  01000000 00000000 00000000 00000000
1400040A0  00000000 00000000 00000000 00000000
1400040B0  00000000 00000000 00000000 00000000
1400040C0  00000000 00000000 00000000 00000000
1400040D0  00000000 00000000 00000000 00000000
1400040E0  00000000 00000000 00000000 00000000
1400040F0  00000000 00000000 00000000 00000000
140004100  00000000 00000000 00000000 00000000
140004110  00000000 00000000 00000000 00000000
140004120  00000000 00000000 00000000 00000000
140004130  00000000 00000000 00000000 00000000
140004140  00000000 00000000 00000000 00000000
140004150  00000000 00000000 00000000 00000000
140004160  00000000 00000000 00000000 00000000
140004170  00000000 00000000 00000000 00000000
140004180  00000000 00000000 00000000 00000000
140004190  00000000 00000000 00000000 00000000
1400041A0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400033B8 -> 1400031B8 "P,"  00000000 00000000
140003460 -> 1400031C0 "p,"  c8310040 01000000
140003468 -> 1400031C8 "p,"  d0310040 01000000
140003478 -> 1400031D8 "2,"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001A04  cmp edx,40h
140001A07  jl 00000001400019F0
140001A09  lea rdx,[rsp+60h]
140001A0E  mov rcx,r8
140001A11  call 0000000140001530
140001A16  lea rcx,[0000000140003260h]
140001A1D  call qword ptr [0000000140003180h]
140001A23  mov r14d,5
140001A29  jmp 000000014000212E
140001A2E  test edx,edx
140001A30  js 0000000140001A09
140001A32  mov qword ptr [rcx],r8
140001A35  lea rcx,[0000000140003288h]
140001A3C  inc dword ptr [rbp+0000000000000160h]
140001A42  mov r8,qword ptr [r8]
140001A45  mov r8,qword ptr [r8]
140001A48  call 0000000140002170

140001B40  cmp rcx,rbx
140001B43  je 000000014000211B
140001B49  cmp byte ptr [rcx],r14b
140001B4C  jne 000000014000211B
140001B52  cmp rdi,3Fh
140001B56  ja 0000000140002112
140001B5C  mov rcx,qword ptr [rsp+rdi*8+60h]
140001B61  test rcx,rcx
140001B64  je 0000000140002112
140001B6A  mov rdx,rsi
140001B6D  call 0000000140001580
140001B72  mov r8,rax
140001B75  lea rcx,[00000001400032A0h]
140001B7C  mov rdx,rdi
140001B7F  call 0000000140002170

140001C10  mov rcx,qword ptr [rbp+00000000000001B8h]
140001C17  cmp rcx,rbx
140001C1A  je 000000014000211B
140001C20  cmp byte ptr [rcx],r14b
140001C23  jne 000000014000211B
140001C29  cmp rdi,3Fh
140001C2D  ja 0000000140002112
140001C33  mov rcx,qword ptr [rsp+rdi*8+60h]
140001C38  test rcx,rcx
140001C3B  je 0000000140002112
140001C41  call 0000000140001570
140001C46  mov rdx,rdi
140001C49  lea rcx,[00000001400032B8h]
140001C50  call 0000000140002170

140001CDA  je 000000014000211B
140001CE0  mov rcx,qword ptr [rbp+00000000000001B8h]
140001CE7  cmp rcx,rbx
140001CEA  je 000000014000211B
140001CF0  cmp byte ptr [rcx],r14b
140001CF3  jne 000000014000211B
140001CF9  cmp rdi,3Fh
140001CFD  ja 0000000140002112
140001D03  mov r9,qword ptr [rsp+rdi*8+60h]
140001D08  test r9,r9
140001D0B  je 0000000140002112
140001D11  mov r8,qword ptr [r9]
140001D14  lea rcx,[00000001400032D0h]
140001D1B  mov r9d,dword ptr [r9+8]
140001D1F  mov rdx,rdi
140001D22  mov r8,qword ptr [r8]
140001D25  call 0000000140002170

140001DCD  ja 0000000140002112
140001DD3  mov rcx,qword ptr [rsp+rdi*8+60h]
140001DD8  test rcx,rcx
140001DDB  je 0000000140002112
140001DE1  xor esi,esi
140001DE3  lea rdx,[rsp+60h]
140001DE8  mov qword ptr [rsp+rdi*8+60h],rsi
140001DED  mov ebx,esi
140001DEF  cmp dword ptr [rcx+8],1
140001DF3  sete bl
140001DF6  call 0000000140001530
140001DFB  mov r9d,dword ptr [rbp+0000000000000160h]
140001E02  lea rcx,[00000001400032F0h]
140001E09  mov r8d,ebx
140001E0C  mov rdx,rdi
140001E0F  call 0000000140002170

1400020C6  je 00000001400020CB
1400020C8  inc r8d
1400020CB  cmp qword ptr [rbp+0000000000000148h],r14
1400020D2  je 00000001400020D7
1400020D4  inc r8d
1400020D7  cmp qword ptr [rbp+0000000000000150h],r14
1400020DE  je 00000001400020E3
1400020E0  inc r8d
1400020E3  cmp qword ptr [rbp+0000000000000158h],r14
1400020EA  je 00000001400020EF
1400020EC  inc r8d
1400020EF  mov edx,dword ptr [rbp+0000000000000160h]
1400020F5  lea rcx,[0000000140003318h]
1400020FC  call 0000000140002170
~~~

---

## CLI contract

# p04_obj — CLI contract

    p04_obj

Read a text script from stdin, one command per line. Arguments are decimal
integers. Write the corresponding lines to stdout.

| command | output |
|---|---|
| `new scale <k>` / `new offset <k>` / `new accum` / `new mix <i> <j>` | `new <slot> <kind>` |
| `step <slot> <v>` | `<slot> step <result>` |
| `reset <slot>` | `<slot> reset` |
| `info <slot>` | `<slot> <kind> refs=<n>` |
| `release <slot>` | `release <slot> freed=<0\|1> live=<n>` |
| `stats` | `stats live=<n> slots=<n>` |

Exit 0 on success, 2 for `ERR cmd` or `ERR handle`, 3 for an input buffer
error and 5 for a device allocation or capacity error. Both allocation
errors print `ERR mem` on stdout.

Example: the line `new scale 3` in an empty script prints `new 0 scale`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p04_obj
 * variant: B2
 * binary_sha256: 5cb5a3602ad86fd779475849d97f2ce29c26e0dae232b62c60c8a95d8822492a
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001020 FUN_140001020 (size=42) ----

void FUN_140001020(void *param_1)

{
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
                    /* WARNING: Could not recover jumptable at 0x000140001043. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001050 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001060 FUN_140001060 (size=176) ----

void FUN_140001060(void *param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  int iVar3;
  
  plVar1 = *(longlong **)((longlong)param_1 + 0x10);
  plVar2 = (longlong *)*plVar1;
  if (((plVar2 != (longlong *)0x0) && ((int)plVar2[1] != 0)) &&
     (iVar3 = (int)plVar2[1] + -1, *(int *)(plVar2 + 1) = iVar3, iVar3 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*plVar2 + 0x18))();
  }
  plVar1 = (longlong *)plVar1[1];
  if (((plVar1 != (longlong *)0x0) && ((int)plVar1[1] != 0)) &&
     (iVar3 = (int)plVar1[1] + -1, *(int *)(plVar1 + 1) = iVar3, iVar3 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*plVar1 + 0x18))(plVar1,param_2);
  }
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
                    /* WARNING: Could not recover jumptable at 0x000140001109. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001110 FUN_140001110 (size=35) ----

void FUN_140001110(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))();
                    /* WARNING: Could not recover jumptable at 0x00014000112f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)puVar1[1] + 0x10))();
  return;
}

// ---- 0x140001140 FUN_140001140 (size=67) ----

longlong FUN_140001140(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  lVar3 = (**(code **)(*(longlong *)*puVar1 + 8))();
  plVar2 = (longlong *)puVar1[1];
  lVar4 = (**(code **)(*plVar2 + 8))(plVar2,param_2);
  return lVar4 + lVar3;
}

// ---- 0x140001190 FUN_140001190 (size=176) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001190(void)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = 0;
  _DAT_1400040e0 = "accum";
  _DAT_1400040e8 = &LAB_140001010;
  _DAT_1400040f0 = &LAB_140001000;
  _DAT_1400040f8 = FUN_140001020;
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    free(_Memory);
    return (undefined8 *)0x0;
  }
  *(undefined4 *)(puVar1 + 1) = 1;
  *puVar1 = &DAT_1400040e0;
  puVar1[2] = _Memory;
  return puVar1;
}

// ---- 0x140001240 FUN_140001240 (size=280) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001240(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  int iVar2;
  undefined8 *_Memory;
  undefined8 *puVar3;
  
  _Memory = (undefined8 *)malloc(0x10);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = param_1;
  _Memory[1] = param_2;
  _DAT_140004100 = &DAT_140003258;
  _DAT_140004108 = FUN_140001140;
  _DAT_140004110 = FUN_140001110;
  _DAT_140004118 = FUN_140001060;
  plVar1 = param_1 + 1;
  *(int *)plVar1 = (int)*plVar1 + 1;
  if ((int)*plVar1 == 0) {
    *(undefined4 *)(param_1 + 1) = 1;
  }
  plVar1 = param_2 + 1;
  *(int *)plVar1 = (int)*plVar1 + 1;
  if ((int)*plVar1 == 0) {
    *(undefined4 *)(param_2 + 1) = 1;
  }
  puVar3 = (undefined8 *)malloc(0x18);
  if (puVar3 == (undefined8 *)0x0) {
    if (((int)param_1[1] != 0) &&
       (iVar2 = (int)param_1[1] + -1, *(int *)(param_1 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*param_1 + 0x18))(param_1,0);
    }
    if (((int)param_2[1] != 0) &&
       (iVar2 = (int)param_2[1] + -1, *(int *)(param_2 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*param_2 + 0x18))(param_2,0);
    }
    free(_Memory);
  }
  else {
    *(undefined4 *)(puVar3 + 1) = 1;
    *puVar3 = &DAT_140004100;
    puVar3[2] = _Memory;
  }
  return puVar3;
}

// ---- 0x140001360 FUN_140001360 (size=179) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001360(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = param_1;
  _DAT_1400040c0 = "offset";
  _DAT_1400040c8 = &LAB_140001590;
  _DAT_1400040d0 = _guard_check_icall;
  _DAT_1400040d8 = FUN_140001020;
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    free(_Memory);
    return (undefined8 *)0x0;
  }
  *(undefined4 *)(puVar1 + 1) = 1;
  *puVar1 = &DAT_1400040c0;
  puVar1[2] = _Memory;
  return puVar1;
}

// ---- 0x140001420 FUN_140001420 (size=179) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001420(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = param_1;
  _DAT_1400040a0 = "scale";
  _DAT_1400040a8 = &LAB_1400015a0;
  _DAT_1400040b0 = _guard_check_icall;
  _DAT_1400040b8 = FUN_140001020;
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    free(_Memory);
    return (undefined8 *)0x0;
  }
  *(undefined4 *)(puVar1 + 1) = 1;
  *puVar1 = &DAT_1400040a0;
  puVar1[2] = _Memory;
  return puVar1;
}

// ---- 0x1400014E0 FUN_1400014e0 (size=67) ----

void FUN_1400014e0(undefined8 *param_1)

{
  undefined8 *puVar1;
  longlong lVar2;
  
  lVar2 = 4;
  puVar1 = param_1;
  do {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1 = puVar1 + 0x10;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  *(undefined4 *)(param_1 + 0x40) = 0;
  return;
}

// ---- 0x140001530 FUN_140001530 (size=51) ----

void FUN_140001530(longlong *param_1,longlong param_2)

{
  int iVar1;
  
  if (((param_1 != (longlong *)0x0) && ((int)param_1[1] != 0)) &&
     (iVar1 = (int)param_1[1] + -1, *(int *)(param_1 + 1) = iVar1, iVar1 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
                    /* WARNING: Could not recover jumptable at 0x00014000155e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x18))();
    return;
  }
  return;
}

// ---- 0x140001570 FUN_140001570 (size=7) ----

void FUN_140001570(longlong *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x000140001573. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x10))();
  return;
}

// ---- 0x140001580 FUN_140001580 (size=7) ----

void FUN_140001580(longlong *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x000140001583. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 8))();
  return;
}

// ---- 0x1400015B0 FUN_1400015b0 (size=8) ----

undefined * FUN_1400015b0(void)

{
  return &DAT_140004198;
}

// ---- 0x1400015C0 FUN_1400015c0 (size=2977) ----

size_t FUN_1400015c0(void)

{
  char *pcVar1;
  undefined8 *puVar2;
  char cVar3;
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar4;
  ulonglong uVar5;
  int *piVar6;
  undefined8 uVar7;
  longlong *plVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  longlong lVar12;
  longlong lVar13;
  ulonglong uVar14;
  int iVar15;
  size_t sVar16;
  char *pcVar17;
  ulonglong uVar18;
  size_t sVar19;
  size_t sVar20;
  char *local_res10;
  longlong local_288;
  char *local_280;
  char *local_278;
  char *local_270;
  longlong local_248 [64];
  uint local_48;
  
  sVar16 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    sVar19 = 0;
    sVar20 = sVar19;
    do {
      _Memory_00 = _Memory;
      if (sVar20 == sVar16) {
        sVar16 = sVar16 * 2;
        _Memory_00 = realloc(_Memory,sVar16);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_1400016ac;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar4 = fread((void *)((longlong)_Memory_00 + sVar20),1,sVar16 - sVar20,_File);
      sVar20 = sVar20 + sVar4;
      _Memory = _Memory_00;
    } while (sVar4 != 0);
    if (_Memory_00 != (void *)0x0) {
      FUN_1400014e0(local_248);
      uVar18 = sVar19;
      if (sVar20 == 0) {
LAB_140002135:
        free(_Memory_00);
        return sVar19;
      }
LAB_140001680:
      uVar9 = 0;
      pcVar17 = (char *)((longlong)_Memory_00 + uVar18);
      do {
        if (sVar20 <= uVar18) goto LAB_1400016d8;
        pcVar1 = (char *)((longlong)_Memory_00 + uVar18);
        uVar18 = uVar18 + 1;
      } while (*pcVar1 != '\n');
      *pcVar1 = '\0';
LAB_1400016d8:
      sVar16 = strlen(pcVar17);
      if ((sVar16 != 0) && (pcVar17[sVar16 - 1] == '\r')) {
        pcVar17[sVar16 - 1] = '\0';
      }
      uVar5 = uVar9;
      if (*pcVar17 != '\0') {
        do {
          if (pcVar17[uVar5] == '\r') {
            pcVar17[uVar5] = '\0';
          }
          uVar5 = uVar5 + 1;
        } while (pcVar17[uVar5] != '\0');
        uVar5 = uVar9;
        if (*pcVar17 == '\0') goto LAB_140002101;
        do {
          if (7 < uVar5) break;
          for (; (cVar3 = *pcVar17, cVar3 == ' ' || (cVar3 == '\t')); pcVar17 = pcVar17 + 1) {
          }
          if (cVar3 == '\0') break;
          (&local_288)[uVar5] = (longlong)pcVar17;
          uVar5 = uVar5 + 1;
          do {
            if ((cVar3 == ' ') || (cVar3 == '\t')) break;
            cVar3 = pcVar17[1];
            pcVar17 = pcVar17 + 1;
          } while (cVar3 != '\0');
          if (*pcVar17 == '\0') break;
          *pcVar17 = '\0';
          pcVar17 = pcVar17 + 1;
        } while (*pcVar17 != '\0');
        pcVar1 = local_278;
        pcVar17 = local_280;
        uVar11 = uVar9;
        if (uVar5 == 0) goto LAB_140002101;
        do {
          uVar10 = uVar11 + 1;
          uVar14 = uVar9;
          if (*(char *)(local_288 + uVar11) != (&DAT_140003268)[uVar11]) goto LAB_140001a60;
          uVar11 = uVar10;
        } while (uVar10 != 4);
        if (1 < uVar5) {
          do {
            uVar11 = uVar9 + 1;
            if (local_280[uVar9] != "scale"[uVar9]) {
              lVar13 = 0;
              goto LAB_1400017d0;
            }
            uVar9 = uVar11;
          } while (uVar11 != 6);
          goto LAB_1400017e7;
        }
        goto LAB_14000211b;
      }
      goto LAB_140002101;
    }
  }
LAB_1400016ac:
  puts("ERR mem");
  return 3;
  while (uVar14 = uVar10, uVar10 != 5) {
LAB_140001a60:
    uVar10 = uVar14 + 1;
    uVar11 = uVar9;
    if (*(char *)(local_288 + uVar14) != (&DAT_140003294)[uVar14]) goto LAB_140001ba0;
  }
  if (((uVar5 == 3) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10,10);
    piVar6 = _errno();
    pcVar1 = local_278;
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) &&
       ((*local_res10 == '\0' &&
        ((local_res10 = (char *)0x0, local_278 != (char *)0x0 && (*local_278 != '\0')))))) {
      piVar6 = _errno();
      *piVar6 = 0;
      strtoll(pcVar1,&local_res10,10);
      piVar6 = _errno();
      if ((*piVar6 != 0x22) && ((local_res10 != pcVar1 && (*local_res10 == '\0')))) {
        if ((uVar9 < 0x40) && ((longlong *)local_248[uVar9] != (longlong *)0x0)) {
          uVar7 = FUN_140001580((longlong *)local_248[uVar9]);
          FUN_140002170("%lld step %lld\n",uVar9,uVar7,_File);
          goto LAB_140002101;
        }
        goto LAB_140002112;
      }
    }
  }
  goto LAB_14000211b;
  while (uVar11 = uVar10, uVar10 != 6) {
LAB_140001ba0:
    uVar10 = uVar11 + 1;
    uVar14 = uVar9;
    if (*(char *)(local_288 + uVar11) != "reset"[uVar11]) goto LAB_140001c70;
  }
  if (((uVar5 == 2) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    uVar7 = 10;
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) && (*local_res10 == '\0')) {
      if ((uVar9 < 0x40) && ((longlong *)local_248[uVar9] != (longlong *)0x0)) {
        FUN_140001570((longlong *)local_248[uVar9]);
        FUN_140002170("%lld reset\n",uVar9,uVar7,_File);
        goto LAB_140002101;
      }
LAB_140002112:
      pcVar17 = "ERR handle";
      goto LAB_140002122;
    }
  }
  goto LAB_14000211b;
  while (uVar14 = uVar10, uVar10 != 5) {
LAB_140001c70:
    uVar10 = uVar14 + 1;
    uVar11 = uVar9;
    if (*(char *)(local_288 + uVar14) != (&DAT_1400032c4)[uVar14]) goto LAB_140001d40;
  }
  if (((uVar5 == 2) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10,10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) && (*local_res10 == '\0')) {
      if ((uVar9 < 0x40) && (puVar2 = (undefined8 *)local_248[uVar9], puVar2 != (undefined8 *)0x0))
      {
        _File = (FILE *)(ulonglong)*(uint *)(puVar2 + 1);
        FUN_140002170("%lld %s refs=%u\n",uVar9,*(undefined8 *)*puVar2,_File);
        goto LAB_140002101;
      }
      goto LAB_140002112;
    }
  }
  goto LAB_14000211b;
  while (uVar11 = uVar14, uVar14 != 8) {
LAB_140001d40:
    uVar14 = uVar11 + 1;
    if (*(char *)(local_288 + uVar11) != "release"[uVar11]) goto LAB_140001e30;
  }
  if (((uVar5 == 2) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10,10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) && (*local_res10 == '\0')) {
      if ((uVar9 < 0x40) && (plVar8 = (longlong *)local_248[uVar9], plVar8 != (longlong *)0x0)) {
        local_248[uVar9] = 0;
        lVar13 = plVar8[1];
        FUN_140001530(plVar8,(longlong)local_248);
        _File = (FILE *)(ulonglong)local_48;
        FUN_140002170("release %lld freed=%d live=%u\n",uVar9,(ulonglong)((int)lVar13 == 1),_File);
        goto LAB_140002101;
      }
      goto LAB_140002112;
    }
  }
  goto LAB_14000211b;
  while (uVar9 = uVar11, uVar11 != 6) {
LAB_140001e30:
    uVar11 = uVar9 + 1;
    if (*(char *)(local_288 + uVar9) != "stats"[uVar9]) goto LAB_14000211b;
  }
  if (uVar5 == 1) {
    uVar9 = (ulonglong)(local_248[0] != 0);
    if (local_248[1] != 0) {
      uVar9 = (ulonglong)((local_248[0] != 0) + 1);
    }
    if (local_248[2] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[3] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[4] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[5] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[6] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[7] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[8] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[9] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[10] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xb] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xc] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xd] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xe] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xf] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x10] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x11] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x12] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x13] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x14] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x15] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x16] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x17] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x18] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x19] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1a] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1b] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1c] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1d] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1e] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1f] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x20] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x21] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x22] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x23] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x24] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x25] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x26] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x27] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x28] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x29] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2a] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2b] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2c] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2d] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2e] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2f] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x30] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x31] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x32] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x33] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x34] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x35] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x36] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x37] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x38] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x39] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3a] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3b] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3c] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3d] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3e] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3f] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    FUN_140002170("stats live=%u slots=%d\n",(ulonglong)local_48,uVar9,_File);
    goto LAB_140002101;
  }
  goto LAB_14000211b;
  while (lVar13 = lVar12, lVar12 != 7) {
LAB_1400017d0:
    lVar12 = lVar13 + 1;
    if (local_280[lVar13] != "offset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001880;
    }
  }
LAB_1400017e7:
  if (((uVar5 == 3) && (local_res10 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar7 = strtoll(pcVar1,&local_res10,10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar1)) && (*local_res10 == '\0')) {
      if (*pcVar17 == 's') {
        plVar8 = FUN_140001420(uVar7);
      }
      else {
        plVar8 = FUN_140001360(uVar7);
      }
      goto LAB_1400019d5;
    }
  }
LAB_14000211b:
  pcVar17 = "ERR cmd";
LAB_140002122:
  puts(pcVar17);
  sVar19 = 2;
  goto LAB_140002135;
  while (lVar13 = lVar12, lVar12 != 6) {
LAB_140001880:
    lVar12 = lVar13 + 1;
    if (local_280[lVar13] != "accum"[lVar13]) {
      lVar13 = 0;
      goto LAB_1400018b0;
    }
  }
  if (uVar5 == 2) {
    plVar8 = FUN_140001190();
LAB_1400019d5:
    if (plVar8 != (longlong *)0x0) {
      uVar9 = 0;
      while( true ) {
        iVar15 = (int)uVar9;
        if (local_248[iVar15] == 0) break;
        uVar9 = (ulonglong)(iVar15 + 1U);
        if (0x3f < (int)(iVar15 + 1U)) goto LAB_140001a09;
      }
      if (-1 < iVar15) {
        local_248[iVar15] = (longlong)plVar8;
        local_48 = local_48 + 1;
        FUN_140002170("new %d %s\n",uVar9,*(undefined8 *)*plVar8,_File);
LAB_140002101:
        if (sVar20 <= uVar18) goto LAB_140002135;
        goto LAB_140001680;
      }
LAB_140001a09:
      FUN_140001530(plVar8,(longlong)local_248);
    }
    puts("ERR mem");
    sVar19 = 5;
    goto LAB_140002135;
  }
  goto LAB_14000211b;
  while (lVar13 = lVar12, lVar12 != 4) {
LAB_1400018b0:
    lVar12 = lVar13 + 1;
    if (local_280[lVar13] != (&DAT_140003258)[lVar13]) goto LAB_14000211b;
  }
  if (((uVar5 == 4) && (local_res10 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar1,&local_res10,10);
    piVar6 = _errno();
    pcVar17 = local_270;
    if (((*piVar6 != 0x22) && (local_res10 != pcVar1)) &&
       ((*local_res10 == '\0' &&
        ((local_res10 = (char *)0x0, local_270 != (char *)0x0 && (*local_270 != '\0')))))) {
      piVar6 = _errno();
      *piVar6 = 0;
      uVar5 = strtoll(pcVar17,&local_res10,10);
      piVar6 = _errno();
      if ((*piVar6 != 0x22) && ((local_res10 != pcVar17 && (*local_res10 == '\0')))) {
        if ((0x3f < uVar9) ||
           (((0x3f < uVar5 || ((longlong *)local_248[uVar9] == (longlong *)0x0)) ||
            ((longlong *)local_248[uVar5] == (longlong *)0x0)))) goto LAB_140002112;
        plVar8 = FUN_140001240((longlong *)local_248[uVar9],(longlong *)local_248[uVar5]);
        goto LAB_1400019d5;
      }
    }
  }
  goto LAB_14000211b;
}

// ---- 0x140002170 FUN_140002170 (size=85) ----

void FUN_140002170(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_1400015b0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x1400021C8 FUN_1400021c8 (size=182) ----

void FUN_1400021c8(void)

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
  uVar5 = FUN_140002738();
  _set_fmode((int)uVar5);
  uVar5 = FUN_14000272c();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002864();
    atexit(FUN_1400028a0);
    uVar7 = FUN_140002730();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002740();
      bVar2 = FUN_140002778();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_14000272c);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_14000272c();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002750();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_14000272c();
      uVar5 = thunk_FUN_14000272c();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002794(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002280 FUN_140002280 (size=16) ----

undefined8 FUN_140002280(void)

{
  FUN_14000275c();
  return 0;
}

// ---- 0x140002290 FUN_140002290 (size=25) ----

void FUN_140002290(void)

{
  ulonglong uVar1;
  
  FUN_1400027f8();
  uVar1 = FUN_14000272c();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400022AC FUN_1400022ac (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_1400022ac(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  size_t sVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140002478(1);
  if ((char)uVar4 == '\0') {
    FUN_140002794(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_140004120 != 1) {
      if (DAT_140004120 == 0) {
        DAT_140004120 = 1;
        iVar3 = _initterm_e(&DAT_1400031f8,&DAT_140003210);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e0,&DAT_1400031f0);
        DAT_140004120 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_140002784();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002540((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_14000278c();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002540((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      sVar8 = FUN_1400015c0();
      iVar3 = (int)sVar8;
      bVar2 = FUN_1400027a4();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return sVar8 & 0xffffffff;
      }
      goto LAB_140002418;
    }
  }
  FUN_140002794(7);
LAB_140002418:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140002428 entry (size=18) ----

void entry(void)

{
  FUN_14000267c();
  FUN_1400022ac();
  return;
}

// ---- 0x14000243C __scrt_acquire_startup_lock (size=57) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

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
LAB_14000246a:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140004128 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140004128;
        pvVar1 = DAT_140004128;
      }
      DAT_140004128 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_14000246a;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002478 FUN_140002478 (size=58) ----

longlong FUN_140002478(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140004130 = 1;
  }
  FUN_1400028dc();
  cVar1 = FUN_140002750();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002750();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002750();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400024B4 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_140004131 == '\0') {
    if (1 < param_1) {
      FUN_140002794(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_140004138 = 0xffffffffffffffff;
      uRam0000000140004140 = 0xffffffffffffffff;
      _DAT_140004148 = 0xffffffffffffffff;
      _DAT_140004150 = 0xffffffffffffffff;
      uRam0000000140004158 = 0xffffffffffffffff;
      _DAT_140004160 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_140004138);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_140004150), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_140004131 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002540 FUN_140002540 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400025cd) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002540(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400025b6;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400025b6:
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

// ---- 0x1400025D8 __scrt_release_startup_lock (size=36) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_140004128 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x1400025FC __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140004130 == '\0') || (param_2 == '\0')) {
    FUN_140002750();
    FUN_140002750();
  }
  return 1;
}

// ---- 0x140002628 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_140004138 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140004138);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002664 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x14000267C FUN_14000267c (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14000267c(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140004040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140004040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140004040 == 0x2b992ddfa232) {
      DAT_140004040 = 0x2b992ddfa233;
    }
  }
  _DAT_140004080 = ~DAT_140004040;
  return;
}

// ---- 0x14000272C FUN_14000272c (size=3) ----

undefined8 FUN_14000272c(void)

{
  return 0;
}

// ---- 0x140002730 FUN_140002730 (size=6) ----

undefined8 FUN_140002730(void)

{
  return 1;
}

// ---- 0x140002738 FUN_140002738 (size=6) ----

undefined8 FUN_140002738(void)

{
  return 0x4000;
}

// ---- 0x140002740 FUN_140002740 (size=14) ----

void FUN_140002740(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002747. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_140004170);
  return;
}

// ---- 0x140002750 FUN_140002750 (size=3) ----

undefined1 FUN_140002750(void)

{
  return 1;
}

// ---- 0x140002754 FUN_140002754 (size=8) ----

undefined * FUN_140002754(void)

{
  return &DAT_140004180;
}

// ---- 0x14000275C FUN_14000275c (size=27) ----

void FUN_14000275c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400015b0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002754();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002778 FUN_140002778 (size=12) ----

bool FUN_140002778(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x140002784 FUN_140002784 (size=8) ----

undefined * FUN_140002784(void)

{
  return &DAT_1400041a8;
}

// ---- 0x14000278C FUN_14000278c (size=8) ----

undefined * FUN_14000278c(void)

{
  return &DAT_1400041a0;
}

// ---- 0x140002794 FUN_140002794 (size=5) ----

void FUN_140002794(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400027A4 FUN_1400027a4 (size=82) ----

bool FUN_1400027a4(void)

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

// ---- 0x1400027F8 FUN_1400027f8 (size=14) ----

void FUN_1400027f8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400027ff. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002808);
  return;
}

// ---- 0x140002808 FUN_140002808 (size=90) ----

undefined8 FUN_140002808(undefined8 *param_1)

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

// ---- 0x140002864 FUN_140002864 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002864(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037d0; puVar1 < &DAT_1400037d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400028A0 FUN_1400028a0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400028a0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037e0; puVar1 < &DAT_1400037e0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400028DC FUN_1400028dc (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400029c7) */
/* WARNING: Removing unreachable block (ram,0x0001400029b7) */
/* WARNING: Removing unreachable block (ram,0x000140002992) */
/* WARNING: Removing unreachable block (ram,0x000140002916) */
/* WARNING: Removing unreachable block (ram,0x0001400028f4) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1400028dc(void)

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
    _DAT_140004010 = 0x8000;
    _DAT_140004018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_14000418c = DAT_14000418c | 1;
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
      DAT_14000418c = DAT_14000418c | 2;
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
  _DAT_140004008 = 1;
  DAT_14000400c = 2;
  uVar7 = DAT_140004020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140004008 = 2;
    DAT_14000400c = 6;
    uVar7 = DAT_140004020 & 0xffffffffffffffee;
  }
  DAT_140004020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140004008 = 3;
      uVar5 = DAT_14000400c | 8;
      uVar7 = DAT_140004020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140004008 = 5;
        uVar5 = DAT_14000400c | 0x28;
        uVar7 = DAT_140004020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000400c = DAT_14000400c | 0x68;
          _DAT_140004008 = 6;
          uVar5 = DAT_14000400c;
          uVar7 = DAT_140004020 & 0xffffffffffffffd9;
        }
      }
      DAT_140004020 = uVar7;
      DAT_14000400c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140004020 = DAT_140004020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140004190 = uVar8 & 0x400ff;
        DAT_140004020 = DAT_140004020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140004190) {
          DAT_140004020 = DAT_140004020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140004020 = DAT_140004020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140002B78 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x140002C50 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002c50. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002C76 FUN_140002c76 (size=29) ----

void FUN_140002c76(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002C94 FUN_140002c94 (size=23) ----

bool FUN_140002c94(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
