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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=12) ----
_QWORD *__fastcall sub_140001000(__int64 a1)
{
  _QWORD *result; // rax

  result = *(_QWORD **)(a1 + 16);
  *result = 0;
  return result;
}

// ---- 0x140001010 sub_140001010 (size=11) ----
__int64 __fastcall sub_140001010(__int64 a1, __int64 a2)
{
  __int64 v2; // rax

  v2 = *(_QWORD *)(a1 + 16);
  *(_QWORD *)v2 += a2;
  return *(_QWORD *)v2;
}

// ---- 0x140001020 sub_140001020 (size=42) ----
void __fastcall sub_140001020(void **a1)
{
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001050 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140001060 sub_140001060 (size=176) ----
void __fastcall sub_140001060(void **a1, __int64 a2)
{
  _QWORD *v2; // rsi
  _DWORD *v5; // rcx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _DWORD *v9; // rcx
  int v10; // eax
  int v11; // eax
  int v12; // eax

  v2 = a1[2];
  v5 = (_DWORD *)*v2;
  if ( *v2 != 0 )
  {
    v6 = v5[2];
    if ( v6 != 0 )
    {
      v7 = v6 - 1;
      v5[2] = v7;
      if ( v7 == 0 )
      {
        if ( a2 != 0 )
        {
          v8 = *(_DWORD *)(a2 + 512);
          if ( v8 != 0 )
            *(_DWORD *)(a2 + 512) = v8 - 1;
        }
        (*(void (__fastcall **)(_DWORD *))(*(_QWORD *)v5 + 24LL))(v5);
      }
    }
  }
  v9 = (_DWORD *)v2[1];
  if ( v9 != nullptr )
  {
    v10 = v9[2];
    if ( v10 != 0 )
    {
      v11 = v10 - 1;
      v9[2] = v11;
      if ( v11 == 0 )
      {
        if ( a2 != 0 )
        {
          v12 = *(_DWORD *)(a2 + 512);
          if ( v12 != 0 )
            *(_DWORD *)(a2 + 512) = v12 - 1;
        }
        (*(void (__fastcall **)(_DWORD *, __int64))(*(_QWORD *)v9 + 24LL))(v9, a2);
      }
    }
  }
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001110 sub_140001110 (size=35) ----
__int64 __fastcall sub_140001110(__int64 a1)
{
  _QWORD *v1; // rbx

  v1 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v1 + 16LL))(*v1);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v1[1] + 16LL))(v1[1]);
}

// ---- 0x140001140 sub_140001140 (size=67) ----
__int64 __fastcall sub_140001140(__int64 a1, __int64 a2)
{
  _QWORD *v2; // rbx
  __int64 v4; // rdi

  v2 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 8LL))(*v2);
  return v4 + (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v2[1] + 8LL))(v2[1], a2);
}

// ---- 0x140001190 sub_140001190 (size=176) ----
_QWORD *sub_140001190()
{
  _QWORD *result; // rax
  void *v1; // rdi

  result = malloc(8u);
  v1 = result;
  if ( result != nullptr )
  {
    *result = 0;
    qword_1400040E0 = (__int64)"accum";
    qword_1400040E8 = (__int64)sub_140001010;
    qword_1400040F0 = (__int64)sub_140001000;
    qword_1400040F8 = (__int64)sub_140001020;
    result = malloc(0x18u);
    if ( result != nullptr )
    {
      *((_DWORD *)result + 2) = 1;
      *result = &qword_1400040E0;
      result[2] = v1;
    }
    else
    {
      free(v1);
      return nullptr;
    }
  }
  return result;
}

// ---- 0x140001240 sub_140001240 (size=280) ----
_QWORD *__fastcall sub_140001240(_DWORD *a1, _DWORD *a2)
{
  _QWORD *result; // rax
  void *v5; // r14
  bool v6; // zf
  _DWORD *v7; // rsi
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax

  result = malloc(0x10u);
  v5 = result;
  if ( result != nullptr )
  {
    *result = a1;
    result[1] = a2;
    qword_140004100 = (__int64)"mix";
    qword_140004108 = (__int64)sub_140001140;
    qword_140004110 = (__int64)sub_140001110;
    qword_140004118 = (__int64)sub_140001060;
    v6 = a1[2]++ == -1;
    if ( v6 )
      a1[2] = 1;
    v6 = a2[2]++ == -1;
    if ( v6 )
      a2[2] = 1;
    v7 = malloc(0x18u);
    if ( v7 != nullptr )
    {
      v7[2] = 1;
      *(_QWORD *)v7 = &qword_140004100;
      *((_QWORD *)v7 + 2) = v5;
    }
    else
    {
      v8 = a1[2];
      if ( v8 != 0 )
      {
        v9 = v8 - 1;
        a1[2] = v9;
        if ( v9 == 0 )
          (*(void (__fastcall **)(_DWORD *, _QWORD))(*(_QWORD *)a1 + 24LL))(a1, 0);
      }
      v10 = a2[2];
      if ( v10 != 0 )
      {
        v11 = v10 - 1;
        a2[2] = v11;
        if ( v11 == 0 )
          (*(void (__fastcall **)(_DWORD *, _QWORD))(*(_QWORD *)a2 + 24LL))(a2, 0);
      }
      free(v5);
    }
    return v7;
  }
  return result;
}

// ---- 0x140001360 sub_140001360 (size=179) ----
_QWORD *__fastcall sub_140001360(__int64 a1)
{
  _QWORD *result; // rax
  void *v3; // rdi

  result = malloc(8u);
  v3 = result;
  if ( result != nullptr )
  {
    *result = a1;
    qword_1400040C0 = (__int64)"offset";
    qword_1400040C8 = (__int64)sub_140001590;
    qword_1400040D0 = (__int64)guard_check_icall_nop;
    qword_1400040D8 = (__int64)sub_140001020;
    result = malloc(0x18u);
    if ( result != nullptr )
    {
      *((_DWORD *)result + 2) = 1;
      *result = &qword_1400040C0;
      result[2] = v3;
    }
    else
    {
      free(v3);
      return nullptr;
    }
  }
  return result;
}

// ---- 0x140001420 sub_140001420 (size=179) ----
_QWORD *__fastcall sub_140001420(__int64 a1)
{
  _QWORD *result; // rax
  void *v3; // rdi

  result = malloc(8u);
  v3 = result;
  if ( result != nullptr )
  {
    *result = a1;
    qword_1400040A0 = (__int64)"scale";
    qword_1400040A8 = (__int64)sub_1400015A0;
    qword_1400040B0 = (__int64)guard_check_icall_nop;
    qword_1400040B8 = (__int64)sub_140001020;
    result = malloc(0x18u);
    if ( result != nullptr )
    {
      *((_DWORD *)result + 2) = 1;
      *result = &qword_1400040A0;
      result[2] = v3;
    }
    else
    {
      free(v3);
      return nullptr;
    }
  }
  return result;
}

// ---- 0x1400014E0 sub_1400014E0 (size=67) ----
_OWORD *__fastcall sub_1400014E0(__int64 a1)
{
  _OWORD *result; // rax
  __int64 i; // rdx

  result = (_OWORD *)a1;
  for ( i = 4; i != 0; --i )
  {
    *result = 0;
    result[1] = 0;
    result[2] = 0;
    result[3] = 0;
    result[4] = 0;
    result[5] = 0;
    result[6] = 0;
    result[7] = 0;
    result += 8;
  }
  *(_DWORD *)(a1 + 512) = 0;
  return result;
}

// ---- 0x140001530 sub_140001530 (size=51) ----
void __fastcall sub_140001530(_DWORD *a1, __int64 a2)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax

  if ( a1 != nullptr )
  {
    v2 = a1[2];
    if ( v2 != 0 )
    {
      v3 = v2 - 1;
      a1[2] = v3;
      if ( v3 == 0 )
      {
        if ( a2 != 0 )
        {
          v4 = *(_DWORD *)(a2 + 512);
          if ( v4 != 0 )
            *(_DWORD *)(a2 + 512) = v4 - 1;
        }
        (*(void (__fastcall **)(_DWORD *))(*(_QWORD *)a1 + 24LL))(a1);
      }
    }
  }
}

// ---- 0x140001570 sub_140001570 (size=7) ----
__int64 __fastcall sub_140001570(__int64 a1)
{
  return (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)a1 + 16LL))(a1);
}

// ---- 0x140001580 sub_140001580 (size=7) ----
__int64 __fastcall sub_140001580(__int64 a1)
{
  return (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)a1 + 8LL))(a1);
}

// ---- 0x140001590 sub_140001590 (size=11) ----
__int64 __fastcall sub_140001590(__int64 a1, __int64 a2)
{
  return a2 + **(_QWORD **)(a1 + 16);
}

// ---- 0x1400015A0 sub_1400015A0 (size=12) ----
__int64 __fastcall sub_1400015A0(__int64 a1, __int64 a2)
{
  return **(_QWORD **)(a1 + 16) * a2;
}

// ---- 0x1400015C0 main (size=2977) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r12
  unsigned __int64 v5; // r15
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // r13
  int v10; // r14d
  char *v11; // rcx
  const char *v12; // rbx
  unsigned __int64 v13; // rsi
  char *v14; // rax
  size_t v16; // rax
  __int64 v17; // rax
  char v18; // al
  __int64 v19; // rcx
  char v20; // al
  __int64 v21; // rcx
  char *v22; // rdi
  char v23; // al
  __int64 v24; // rcx
  char v25; // al
  char *v26; // rbx
  __int64 v27; // rsi
  _QWORD *v28; // rax
  __int64 v29; // rcx
  char v30; // al
  __int64 v31; // rcx
  char v32; // al
  char *v33; // rbx
  unsigned __int64 v34; // rsi
  char *v35; // rbx
  unsigned __int64 v36; // rdi
  _DWORD *v37; // rcx
  _DWORD *v38; // rdx
  int v39; // edx
  __int64 v40; // rcx
  char v41; // al
  char *v42; // rbx
  unsigned __int64 v43; // rdi
  char *v44; // rbx
  __int64 v45; // rcx
  __int64 v46; // rcx
  char v47; // al
  char *v48; // rbx
  unsigned __int64 v49; // rdi
  __int64 v50; // rcx
  __int64 v51; // rcx
  char v52; // al
  char *v53; // rbx
  unsigned __int64 v54; // rdi
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  unsigned __int64 v58; // rdi
  _DWORD *v59; // rcx
  __int64 v60; // rcx
  char v61; // al
  const char *v62; // rcx
  __int64 v63; // [rsp+20h] [rbp-E0h]
  char *v64; // [rsp+28h] [rbp-D8h]
  char *String; // [rsp+30h] [rbp-D0h]
  char *v66; // [rsp+38h] [rbp-C8h]
  __int64 v67; // [rsp+60h] [rbp-A0h] BYREF
  int v68; // [rsp+260h] [rbp+160h]
  char *i; // [rsp+2B0h] [rbp+1B0h]
  char *EndPtr; // [rsp+2B8h] [rbp+1B8h] BYREF

  v3 = 4096;
  v4 = (char *)malloc(0x1000u);
  if ( v4 != nullptr )
  {
    v5 = 0;
    do
    {
      if ( v5 == v3 )
      {
        v3 *= 2LL;
        v6 = (char *)realloc(v4, v3);
        if ( v6 == nullptr )
        {
          free(v4);
          goto LABEL_14;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = 0;
    v10 = 0;
    sub_1400014E0((__int64)&v67);
    if ( v5 != 0 )
    {
      v11 = v4;
      for ( i = v4; ; v11 = i )
      {
        v12 = &v11[v9];
        v13 = 0;
        if ( v9 < v5 )
        {
          while ( 1 )
          {
            v14 = &v4[v9++];
            if ( *v14 == 10 )
              break;
            if ( v9 >= v5 )
              goto LABEL_16;
          }
          *v14 = 0;
          i = v11;
        }
LABEL_16:
        v16 = strlen(v12);
        if ( v16 != 0 && v12[v16 - 1] == 13 )
          v12[v16 - 1] = 0;
        v17 = 0;
        if ( *v12 != 0 )
        {
          do
          {
            if ( v12[v17] == 13 )
              v12[v17] = 0;
            ++v17;
          }
          while ( v12[v17] != 0 );
          if ( *v12 != 0 )
          {
            do
            {
              if ( v13 >= 8 )
                break;
              while ( 1 )
              {
                v18 = *v12;
                if ( *v12 != 32 && v18 != 9 )
                  break;
                ++v12;
              }
              if ( v18 == 0 )
                break;
              *(&v63 + v13++) = (__int64)v12;
              do
              {
                if ( v18 == 32 )
                  break;
                if ( v18 == 9 )
                  break;
                v18 = *++v12;
              }
              while ( v18 != 0 );
              if ( *v12 == 0 )
                break;
              *v12++ = 0;
            }
            while ( *v12 != 0 );
            if ( v13 != 0 )
              break;
          }
        }
LABEL_146:
        if ( v9 >= v5 )
          goto LABEL_151;
      }
      v19 = 0;
      do
      {
        v20 = *(_BYTE *)(v63 + v19++);
        if ( v20 != aNew[v19 - 1] )
        {
          v40 = 0;
          do
          {
            v41 = *(_BYTE *)(v63 + v40++);
            if ( v41 != aStep[v40 - 1] )
            {
              v46 = 0;
              do
              {
                v47 = *(_BYTE *)(v63 + v46++);
                if ( v47 != aReset[v46 - 1] )
                {
                  v51 = 0;
                  do
                  {
                    v52 = *(_BYTE *)(v63 + v51++);
                    if ( v52 != aInfo[v51 - 1] )
                    {
                      v55 = 0;
                      do
                      {
                        v56 = *(_BYTE *)(v63 + v55++);
                        if ( v56 != aRelease[v55 - 1] )
                        {
                          v60 = 0;
                          while ( 1 )
                          {
                            v61 = *(_BYTE *)(v63 + v60++);
                            if ( v61 != aStats[v60 - 1] )
                              goto LABEL_149;
                            if ( v60 == 6 )
                            {
                              if ( v13 != 1 )
                                goto LABEL_149;
                              sub_140002170("stats live=%u slots=%d\n");
                              goto LABEL_146;
                            }
                          }
                        }
                      }
                      while ( v55 != 8 );
                      if ( v13 != 2 )
                        goto LABEL_149;
                      v57 = v64;
                      EndPtr = nullptr;
                      if ( v64 == nullptr )
                        goto LABEL_149;
                      if ( *v64 == 0 )
                        goto LABEL_149;
                      *errno() = 0;
                      v58 = strtoll(v57, &EndPtr, 10);
                      if ( *errno() == 34 || EndPtr == v57 || *EndPtr != 0 )
                        goto LABEL_149;
                      if ( v58 <= 0x3F )
                      {
                        v59 = (_DWORD *)*(&v67 + v58);
                        if ( v59 != nullptr )
                        {
                          *(&v67 + v58) = 0;
                          sub_140001530(v59, (__int64)&v67);
                          sub_140002170("release %lld freed=%d live=%u\n");
                          goto LABEL_146;
                        }
                      }
                      goto LABEL_148;
                    }
                  }
                  while ( v51 != 5 );
                  if ( v13 != 2 )
                    goto LABEL_149;
                  v53 = v64;
                  EndPtr = nullptr;
                  if ( v64 == nullptr )
                    goto LABEL_149;
                  if ( *v64 == 0 )
                    goto LABEL_149;
                  *errno() = 0;
                  v54 = strtoll(v53, &EndPtr, 10);
                  if ( *errno() == 34 || EndPtr == v53 || *EndPtr != 0 )
                    goto LABEL_149;
                  if ( v54 <= 0x3F && *(&v67 + v54) != 0 )
                  {
                    sub_140002170("%lld %s refs=%u\n");
                    goto LABEL_146;
                  }
                  goto LABEL_148;
                }
              }
              while ( v46 != 6 );
              if ( v13 != 2 )
                goto LABEL_149;
              v48 = v64;
              EndPtr = nullptr;
              if ( v64 == nullptr )
                goto LABEL_149;
              if ( *v64 == 0 )
                goto LABEL_149;
              *errno() = 0;
              v49 = strtoll(v48, &EndPtr, 10);
              if ( *errno() == 34 || EndPtr == v48 || *EndPtr != 0 )
                goto LABEL_149;
              if ( v49 <= 0x3F )
              {
                v50 = *(&v67 + v49);
                if ( v50 != 0 )
                {
                  sub_140001570(v50);
                  sub_140002170("%lld reset\n");
                  goto LABEL_146;
                }
              }
LABEL_148:
              v62 = "ERR handle";
              goto LABEL_150;
            }
          }
          while ( v40 != 5 );
          if ( v13 == 3 )
          {
            v42 = v64;
            EndPtr = nullptr;
            if ( v64 != nullptr && *v64 != 0 )
            {
              *errno() = 0;
              v43 = strtoll(v42, &EndPtr, 10);
              if ( *errno() != 34 && EndPtr != v42 && *EndPtr == 0 )
              {
                v44 = String;
                EndPtr = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *errno() = 0;
                  strtoll(v44, &EndPtr, 10);
                  if ( *errno() != 34 && EndPtr != v44 && *EndPtr == 0 )
                  {
                    if ( v43 <= 0x3F )
                    {
                      v45 = *(&v67 + v43);
                      if ( v45 != 0 )
                      {
                        sub_140001580(v45);
                        sub_140002170("%lld step %lld\n");
                        goto LABEL_146;
                      }
                    }
                    goto LABEL_148;
                  }
                }
              }
            }
          }
          goto LABEL_149;
        }
      }
      while ( v19 != 4 );
      if ( v13 >= 2 )
      {
        v21 = 0;
        v22 = v64;
        do
        {
          v23 = v64[v21++];
          if ( v23 != aScale[v21 - 1] )
          {
            v24 = 0;
            while ( 1 )
            {
              v25 = v64[v24++];
              if ( v25 != aOffset[v24 - 1] )
                break;
              if ( v24 == 7 )
                goto LABEL_47;
            }
            v29 = 0;
            do
            {
              v30 = v64[v29++];
              if ( v30 != aAccum[v29 - 1] )
              {
                v31 = 0;
                while ( 1 )
                {
                  v32 = v64[v31++];
                  if ( v32 != aMix[v31 - 1] )
                    goto LABEL_149;
                  if ( v31 == 4 )
                  {
                    if ( v13 != 4 )
                      goto LABEL_149;
                    v33 = String;
                    EndPtr = nullptr;
                    if ( String == nullptr )
                      goto LABEL_149;
                    if ( *String == 0 )
                      goto LABEL_149;
                    *errno() = 0;
                    v34 = strtoll(v33, &EndPtr, 10);
                    if ( *errno() == 34 )
                      goto LABEL_149;
                    if ( EndPtr == v33 )
                      goto LABEL_149;
                    if ( *EndPtr != 0 )
                      goto LABEL_149;
                    v35 = v66;
                    EndPtr = nullptr;
                    if ( v66 == nullptr )
                      goto LABEL_149;
                    if ( *v66 == 0 )
                      goto LABEL_149;
                    *errno() = 0;
                    v36 = strtoll(v35, &EndPtr, 10);
                    if ( *errno() == 34 || EndPtr == v35 || *EndPtr != 0 )
                      goto LABEL_149;
                    if ( v34 <= 0x3F && v36 <= 0x3F )
                    {
                      v37 = (_DWORD *)*(&v67 + v34);
                      if ( v37 != nullptr )
                      {
                        v38 = (_DWORD *)*(&v67 + v36);
                        if ( v38 != nullptr )
                        {
                          v28 = sub_140001240(v37, v38);
                          goto LABEL_80;
                        }
                      }
                    }
                    goto LABEL_148;
                  }
                }
              }
            }
            while ( v29 != 6 );
            if ( v13 != 2 )
              goto LABEL_149;
            v28 = sub_140001190();
            goto LABEL_80;
          }
        }
        while ( v21 != 6 );
LABEL_47:
        if ( v13 != 3 )
          goto LABEL_149;
        v26 = String;
        EndPtr = nullptr;
        if ( String == nullptr )
          goto LABEL_149;
        if ( *String == 0 )
          goto LABEL_149;
        *errno() = 0;
        v27 = strtoll(v26, &EndPtr, 10);
        if ( *errno() == 34 || EndPtr == v26 || *EndPtr != 0 )
          goto LABEL_149;
        if ( *v22 == 115 )
          v28 = sub_140001420(v27);
        else
          v28 = sub_140001360(v27);
LABEL_80:
        if ( v28 == nullptr )
        {
LABEL_85:
          puts("ERR mem");
          v10 = 5;
          goto LABEL_151;
        }
        v39 = 0;
        while ( *(&v67 + v39) != 0 )
        {
          if ( ++v39 >= 64 )
            goto LABEL_84;
        }
        if ( v39 < 0 )
        {
LABEL_84:
          sub_140001530(v28, (__int64)&v67);
          goto LABEL_85;
        }
        *(&v67 + v39) = (__int64)v28;
        ++v68;
        sub_140002170("new %d %s\n");
        goto LABEL_146;
      }
LABEL_149:
      v62 = "ERR cmd";
LABEL_150:
      puts(v62);
      v10 = 2;
LABEL_151:
      v4 = i;
    }
    free(v4);
    return v10;
  }
  else
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140002170 sub_140002170 (size=85) ----
int sub_140002170(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140002798 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002C50 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002C70 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
