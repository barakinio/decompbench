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

- Program: `p07_gc`
- Variant: `B2`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p07_gc / B2

## File
- binary: `p07_gc.exe`
- sha256: `82d84fc15e897c1fc1dd0346683a11489f8fe5d80f671a7e36dea65b68e5314d`
- size: 13312 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1F60 (VA 0x140001F60)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x17DC | 0x1800 | 6.235 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x1026 | 0x1200 | 3.927 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0xE950 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140014000 | 0x1BC | 0x200 | 3.390 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140015000 | 0x2C | 0x200 | 0.657 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `memset`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `fread`, `puts`, `__stdio_common_vfprintf`, `__acrt_iob_func`, `_set_fmode`, `__p__commode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `_set_new_mode`, `free`, `malloc`, `realloc`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoll`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_configure_narrow_argv`, `_set_app_type`, `_seh_filter_exe`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `terminate`, `__p___argc`, `_get_initial_narrow_environment`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_initialize_narrow_environment`, `__p___argv`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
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

143 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003010 | .rdata | ascii | `(<` |
| 0x140003018 | .rdata | ascii | `><` |
| 0x140003020 | .rdata | ascii | `X<` |
| 0x140003028 | .rdata | ascii | `n<` |
| 0x140003070 | .rdata | ascii | `n=` |
| 0x140003088 | .rdata | ascii | `R=` |
| 0x140003090 | .rdata | ascii | `Z=` |
| 0x140003098 | .rdata | ascii | `d=` |
| 0x1400030E8 | .rdata | ascii | `">` |
| 0x1400030F0 | .rdata | ascii | `0>` |
| 0x1400030F8 | .rdata | ascii | `8>` |
| 0x140003100 | .rdata | ascii | `(?` |
| 0x140003108 | .rdata | ascii | `N>` |
| 0x140003118 | .rdata | ascii | `j>` |
| 0x140003120 | .rdata | ascii | `t>` |
| 0x140003128 | .rdata | ascii | `~>` |
| 0x140003138 | .rdata | ascii | `\\>` |
| 0x140003160 | .rdata | ascii | `(=` |
| 0x140003168 | .rdata | ascii | `0=` |
| 0x140003170 | .rdata | ascii | `8=` |
| 0x140003180 | .rdata | ascii | `@>` |
| 0x140003198 | .rdata | ascii | `x=` |
| 0x1400031D8 | .rdata | ascii | `h'` |
| 0x140003258 | .rdata | ascii | `ERR mem` |
| 0x140003260 | .rdata | ascii | `new` |
| 0x140003268 | .rdata | ascii | `ERR cmd` |
| 0x140003270 | .rdata | ascii | `ERR oom` |
| 0x140003278 | .rdata | ascii | `new %lld id=%llu` |
| 0x14000328C | .rdata | ascii | `set` |
| 0x140003290 | .rdata | ascii | `ERR slot` |
| 0x14000329C | .rdata | ascii | `get` |
| 0x1400032A0 | .rdata | ascii | `get %lld %u` |
| 0x1400032B0 | .rdata | ascii | `link` |
| 0x1400032B8 | .rdata | ascii | `ERR child` |
| 0x1400032C8 | .rdata | ascii | `ERR target` |
| 0x1400032D4 | .rdata | ascii | `drop` |
| 0x1400032E0 | .rdata | ascii | `drop %lld` |
| 0x1400032F0 | .rdata | ascii | `collect` |
| 0x1400032F8 | .rdata | ascii | `collect marked=%u freed=%u live=%u bytes=%llu` |
| 0x140003328 | .rdata | ascii | `stat` |
| 0x140003330 | .rdata | ascii | `stat live=%u bytes=%llu barriers=%llu` |
| 0x1400033C8 | .rdata | ascii | `@P` |
| 0x140003510 | .rdata | ascii | `85` |
| 0x140003520 | .rdata | ascii | `'!` |
| 0x140003524 | .rdata | ascii | `q%` |
| 0x140003530 | .rdata | ascii | `2&` |
| 0x14000386C | .rdata | ascii | `!/` |
| 0x140003870 | .rdata | ascii | `/t` |
| 0x140003884 | .rdata | ascii | `X8` |
| 0x140003894 | .rdata | ascii | `X8` |
| 0x1400038B0 | .rdata | ascii | `X8` |
| 0x1400038C8 | .rdata | ascii | `X8` |
| 0x140003984 | .rdata | ascii | `P:` |
| 0x1400039A8 | .rdata | ascii | `@0` |
| 0x1400039B8 | .rdata | ascii | `4?` |
| 0x1400039BC | .rdata | ascii | `\`1` |
| 0x1400039CC | .rdata | ascii | `T?` |
| 0x1400039E0 | .rdata | ascii | `t?` |
| 0x1400039E4 | .rdata | ascii | `p0` |
| 0x140003A60 | .rdata | ascii | `(<` |
| 0x140003A68 | .rdata | ascii | `><` |
| 0x140003A70 | .rdata | ascii | `X<` |
| 0x140003A78 | .rdata | ascii | `n<` |
| 0x140003AC0 | .rdata | ascii | `n=` |
| 0x140003AD8 | .rdata | ascii | `R=` |
| 0x140003AE0 | .rdata | ascii | `Z=` |
| 0x140003AE8 | .rdata | ascii | `d=` |
| 0x140003B38 | .rdata | ascii | `">` |
| 0x140003B40 | .rdata | ascii | `0>` |
| 0x140003B48 | .rdata | ascii | `8>` |
| 0x140003B50 | .rdata | ascii | `(?` |
| 0x140003B58 | .rdata | ascii | `N>` |
| 0x140003B68 | .rdata | ascii | `j>` |
| 0x140003B70 | .rdata | ascii | `t>` |
| 0x140003B78 | .rdata | ascii | `~>` |
| 0x140003B88 | .rdata | ascii | `\\>` |
| 0x140003BB0 | .rdata | ascii | `(=` |
| 0x140003BB8 | .rdata | ascii | `0=` |
| 0x140003BC0 | .rdata | ascii | `8=` |
| 0x140003BD0 | .rdata | ascii | `@>` |
| 0x140003BE8 | .rdata | ascii | `x=` |
| 0x140003BFA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003C14 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003C2A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C40 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003C5A | .rdata | ascii | `InitializeSListHead` |
| 0x140003C70 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C8E | .rdata | ascii | `GetModuleHandleW` |
| 0x140003CA0 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003CB0 | .rdata | ascii | `memset` |
| 0x140003CBA | .rdata | ascii | `__C_specific_handler` |
| 0x140003CD2 | .rdata | ascii | `__current_exception` |
| 0x140003CE8 | .rdata | ascii | `__current_exception_context` |
| 0x140003D04 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003D18 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003D2A | .rdata | ascii | `fread` |
| 0x140003D32 | .rdata | ascii | `puts` |
| 0x140003D3A | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003D54 | .rdata | ascii | `free` |
| 0x140003D5C | .rdata | ascii | `malloc` |
| 0x140003D66 | .rdata | ascii | `realloc` |
| 0x140003D6C | .rdata | utf16 | `cc` |
| 0x140003D70 | .rdata | ascii | `strtoll` |
| 0x140003D7A | .rdata | ascii | `strlen` |
| 0x140003D84 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D92 | .rdata | utf16 | `eB` |
| 0x140003D96 | .rdata | ascii | `_set_app_type` |
| 0x140003DA6 | .rdata | ascii | `__setusermatherr` |
| 0x140003DBA | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003DD4 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003DF6 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003E14 | .rdata | utf16 | `t6` |
| 0x140003E18 | .rdata | ascii | `_initterm` |
| 0x140003E20 | .rdata | utf16 | `m7` |
| 0x140003E24 | .rdata | ascii | `_initterm_e` |
| 0x140003E2E | .rdata | utf16 | `eU` |
| 0x140003E32 | .rdata | ascii | `exit` |
| 0x140003E3A | .rdata | ascii | `_exit` |
| 0x140003E3E | .rdata | utf16 | `tT` |
| 0x140003E42 | .rdata | ascii | `_set_fmode` |
| 0x140003E50 | .rdata | ascii | `__p___argc` |
| 0x140003E5E | .rdata | ascii | `__p___argv` |
| 0x140003E6C | .rdata | ascii | `_cexit` |
| 0x140003E76 | .rdata | ascii | `_c_exit` |
| 0x140003E7C | .rdata | utf16 | `t=` |
| 0x140003E80 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003EAE | .rdata | ascii | `_configthreadlocale` |
| 0x140003EC4 | .rdata | ascii | `_set_new_mode` |
| 0x140003ED4 | .rdata | ascii | `__p__commode` |
| 0x140003EE4 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003F00 | .rdata | ascii | `_register_onexit_function` |
| 0x140003F1C | .rdata | ascii | `_crt_atexit` |
| 0x140003F26 | .rdata | utf16 | `tg` |
| 0x140003F2A | .rdata | ascii | `terminate` |
| 0x140003F34 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003F54 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003F74 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F96 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140003FB8 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003FDA | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003FFA | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x14000401E | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  f83b0000 00000000 123c0000 00000000
140003010  283c0000 00000000 3e3c0000 00000000
140003020  583c0000 00000000 6e3c0000 00000000
140003030  8c3c0000 00000000 00000000 00000000
140003040  ae3c0000 00000000 b83c0000 00000000
140003050  d03c0000 00000000 e63c0000 00000000
140003060  1c400000 00000000 00000000 00000000
140003070  6e3d0000 00000000 00000000 00000000
140003080  c23e0000 00000000 523d0000 00000000
140003090  5a3d0000 00000000 643d0000 00000000
1400030A0  00000000 00000000 ac3e0000 00000000
1400030B0  00000000 00000000 a43d0000 00000000
1400030C0  00000000 00000000 b83d0000 00000000
1400030D0  943d0000 00000000 823d0000 00000000
1400030E0  163e0000 00000000 223e0000 00000000
1400030F0  303e0000 00000000 383e0000 00000000
140003100  283f0000 00000000 4e3e0000 00000000
140003110  f43d0000 00000000 6a3e0000 00000000
140003120  743e0000 00000000 7e3e0000 00000000
140003130  d23d0000 00000000 5c3e0000 00000000
140003140  e23e0000 00000000 fe3e0000 00000000
140003150  1a3f0000 00000000 00000000 00000000
140003160  283d0000 00000000 303d0000 00000000
140003170  383d0000 00000000 163d0000 00000000
140003180  403e0000 00000000 d23e0000 00000000
140003190  00000000 00000000 783d0000 00000000
1400031A0  00000000 00000000 8c220040 01000000
1400031B0  8c220040 01000000 80270040 01000000
1400031C0  a0270040 01000000 a0270040 01000000
1400031D0  00000000 00000000 68270040 01000000
1400031E0  00000000 00000000 c81d0040 01000000
1400031F0  00000000 00000000 00000000 00000000
140003200  001d0040 01000000 b81d0040 01000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  20000000 00000000 40000000 00000000
140003250  80000000 00000000 45525220 6d656d00
140003260  6e657700 00000000 45525220 636d6400
140003270  45525220 6f6f6d00 6e657720 256c6c64
140003280  2069643d 256c6c75 0a000000 73657400
140003290  45525220 736c6f74 00000000 67657400
1400032A0  67657420 256c6c64 2025750a 00000000
1400032B0  6c696e6b 00000000 45525220 6368696c
1400032C0  64000000 00000000 45525220 74617267
1400032D0  65740000 64726f70 00000000 00000000
1400032E0  64726f70 20256c6c 640a0000 00000000
1400032F0  636f6c6c 65637400 636f6c6c 65637420
140003300  6d61726b 65643d25 75206672 6565643d
140003310  2575206c 6976653d 25752062 79746573
140003320  3d256c6c 750a0000 73746174 00000000
140003330  73746174 206c6976 653d2575 20627974
140003340  65733d25 6c6c7520 62617272 69657273
140003350  3d256c6c 750a0000 00000000 00000000
140003360  ffffffff ffffffff ffffffff ffffffff
140003370  40010000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 40500040 01000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  a8310040 01000000 b8310040 01000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00010000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00350040 01000000 00000000 00000000
140003480  00000000 00000000 b0310040 01000000
140003490  c0310040 01000000 c8310040 01000000
1400034A0  d0310040 01000000 d8310040 01000000
1400034B0  00000000 00000000 00000000 00000000
1400034C0  00000000 00000000 00000000 00000000
1400034D0  00000000 00000000 00000000 00000000
1400034E0  00000000 00000000 00000000 00000000
1400034F0  00000000 00000000 00000000 00000000
140003500  18000000 03800380 18350000 20000000
140003510  38350000 18000000 811f0000 971f0000
140003520  27210000 71250000 80250000 e2250000
140003530  32260000 87260000 00100000 a00c0000
140003540  001d0000 c0090000 a6270000 36000000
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
1400037E0  00000000 00000000 00000000 00000000
1400037F0  01040100 04420000 01040100 04020000
140003800  21040200 04340000 00100000 20100000
140003810  f8370000 21000200 00340000 00100000
140003820  20100000 f8370000 21000000 00100000
140003830  20100000 f8370000 01180700 18640302
140003840  18340202 18010002 0b700000 011b0400
140003850  1b521770 16601530 01140700 14011400
140003860  08f006c0 04600330 02500000 212f0600
140003870  2f741300 13e41100 08d41200 30150000
140003880  af150000 58380000 21000000 30150000
140003890  af150000 58380000 21000600 00e41100
1400038A0  00d41200 00741300 30150000 af150000
1400038B0  58380000 21000400 00e41100 00d41200
1400038C0  30150000 af150000 58380000 00000000
1400038D0  01040100 04120000 01060200 06320230
1400038E0  090f0600 0f640900 0f340800 0f520b70
1400038F0  c6260000 02000000 0d1e0000 121f0000
140003900  a6270000 121f0000 461f0000 581f0000
140003910  a6270000 121f0000 01060200 06320250
140003920  09040100 04220000 c6260000 01000000
140003930  7f200000 09210000 c4270000 09210000
140003940  01020100 02500000 010d0400 0d340a00
140003950  0d520650 010a0400 0a340600 0a320670
140003960  01140800 14640700 14540600 14340500
140003970  14121070 00000000 01000000 00000000
140003980  01000000 503a0000 00000000 00000000
140003990  a03c0000 00300000 903a0000 00000000
1400039A0  00000000 043d0000 40300000 b03b0000
1400039B0  00000000 00000000 343f0000 60310000
1400039C0  d03a0000 00000000 00000000 543f0000
1400039D0  80300000 c03a0000 00000000 00000000
1400039E0  743f0000 70300000 e83b0000 00000000
1400039F0  00000000 963f0000 98310000 183b0000
140003A00  00000000 00000000 b83f0000 c8300000
140003A10  083b0000 00000000 00000000 da3f0000
140003A20  b8300000 f83a0000 00000000 00000000
140003A30  fa3f0000 a8300000 00000000 00000000
140003A40  00000000 00000000 00000000 00000000
140003A50  f83b0000 00000000 123c0000 00000000
140003A60  283c0000 00000000 3e3c0000 00000000
140003A70  583c0000 00000000 6e3c0000 00000000
140003A80  8c3c0000 00000000 00000000 00000000
140003A90  ae3c0000 00000000 b83c0000 00000000
140003AA0  d03c0000 00000000 e63c0000 00000000
140003AB0  1c400000 00000000 00000000 00000000
140003AC0  6e3d0000 00000000 00000000 00000000
140003AD0  c23e0000 00000000 523d0000 00000000
140003AE0  5a3d0000 00000000 643d0000 00000000
140003AF0  00000000 00000000 ac3e0000 00000000
140003B00  00000000 00000000 a43d0000 00000000
140003B10  00000000 00000000 b83d0000 00000000
140003B20  943d0000 00000000 823d0000 00000000
140003B30  163e0000 00000000 223e0000 00000000
140003B40  303e0000 00000000 383e0000 00000000
140003B50  283f0000 00000000 4e3e0000 00000000
140003B60  f43d0000 00000000 6a3e0000 00000000
140003B70  743e0000 00000000 7e3e0000 00000000
140003B80  d23d0000 00000000 5c3e0000 00000000
140003B90  e23e0000 00000000 fe3e0000 00000000
140003BA0  1a3f0000 00000000 00000000 00000000
140003BB0  283d0000 00000000 303d0000 00000000
140003BC0  383d0000 00000000 163d0000 00000000
140003BD0  403e0000 00000000 d23e0000 00000000
140003BE0  00000000 00000000 783d0000 00000000
140003BF0  00000000 00000000 80045175 65727950
140003C00  6572666f 726d616e 6365436f 756e7465
140003C10  72004102 47657443 75727265 6e745072
140003C20  6f636573 73496400 45024765 74437572
140003C30  72656e74 54687265 61644964 00001903
140003C40  47657453 79737465 6d54696d 65417346
140003C50  696c6554 696d6500 9903496e 69746961
140003C60  6c697a65 534c6973 74486561 6400b705
140003C70  53657455 6e68616e 646c6564 45786365
140003C80  7074696f 6e46696c 74657200 a4024765
140003C90  744d6f64 756c6548 616e646c 65570000
140003CA0  4b45524e 454c3332 2e646c6c 00003e00
140003CB0  6d656d73 65740000 08005f5f 435f7370
140003CC0  65636966 69635f68 616e646c 65720000
140003CD0  1b005f5f 63757272 656e745f 65786365
140003CE0  7074696f 6e001c00 5f5f6375 7272656e
140003CF0  745f6578 63657074 696f6e5f 636f6e74
140003D00  65787400 56435255 4e54494d 45313430
140003D10  2e646c6c 00000000 5f5f6163 72745f69
140003D20  6f625f66 756e6300 83006672 65616400
140003D30  93007075 74730000 03005f5f 73746469
140003D40  6f5f636f 6d6d6f6e 5f766670 72696e74
140003D50  66001800 66726565 00001900 6d616c6c
140003D60  6f630000 1a007265 616c6c6f 63006300
140003D70  73747274 6f6c6c00 8b007374 726c656e
140003D80  00004000 5f736568 5f66696c 7465725f
140003D90  65786500 42005f73 65745f61 70705f74
140003DA0  79706500 09005f5f 73657475 7365726d
140003DB0  61746865 72720000 18005f63 6f6e6669
140003DC0  67757265 5f6e6172 726f775f 61726776
140003DD0  00003300 5f696e69 7469616c 697a655f
140003DE0  6e617272 6f775f65 6e766972 6f6e6d65
140003DF0  6e740000 28005f67 65745f69 6e697469
140003E00  616c5f6e 6172726f 775f656e 7669726f
140003E10  6e6d656e 74003600 5f696e69 74746572
140003E20  6d003700 5f696e69 74746572 6d5f6500
140003E30  55006578 69740000 23005f65 78697400
140003E40  54005f73 65745f66 6d6f6465 00000400
140003E50  5f5f705f 5f5f6172 67630000 05005f5f
140003E60  705f5f5f 61726776 00001600 5f636578
140003E70  69740000 15005f63 5f657869 74003d00
140003E80  5f726567 69737465 725f7468 72656164
140003E90  5f6c6f63 616c5f65 78655f61 74657869
140003EA0  745f6361 6c6c6261 636b0000 08005f63
140003EB0  6f6e6669 67746872 6561646c 6f63616c
140003EC0  65001600 5f736574 5f6e6577 5f6d6f64
140003ED0  65000100 5f5f705f 5f636f6d 6d6f6465
140003EE0  00003400 5f696e69 7469616c 697a655f
140003EF0  6f6e6578 69745f74 61626c65 00003c00
140003F00  5f726567 69737465 725f6f6e 65786974
140003F10  5f66756e 6374696f 6e001e00 5f637274
140003F20  5f617465 78697400 67007465 726d696e
140003F30  61746500 6170692d 6d732d77 696e2d63
140003F40  72742d73 7464696f 2d6c312d 312d302e
140003F50  646c6c00 6170692d 6d732d77 696e2d63
140003F60  72742d68 6561702d 6c312d31 2d302e64
140003F70  6c6c0000 6170692d 6d732d77 696e2d63
140003F80  72742d63 6f6e7665 72742d6c 312d312d
140003F90  302e646c 6c006170 692d6d73 2d77696e
140003FA0  2d637274 2d737472 696e672d 6c312d31
140003FB0  2d302e64 6c6c0000 6170692d 6d732d77
140003FC0  696e2d63 72742d72 756e7469 6d652d6c
140003FD0  312d312d 302e646c 6c006170 692d6d73
140003FE0  2d77696e 2d637274 2d6d6174 682d6c31
140003FF0  2d312d30 2e646c6c 00006170 692d6d73
140004000  2d77696e 2d637274 2d6c6f63 616c652d
140004010  6c312d31 2d302e64 6c6c0000 3c006d65
140004020  6d63 70790000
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
140005130  00000000 00000000 00000000 00000000
140005140  00000000 00000000 00000000 00000000
140005150  00000000 00000000 00000000 00000000
140005160  00000000 00000000 00000000 00000000
140005170  00000000 00000000 00000000 00000000
140005180  00000000 00000000 00000000 00000000
140005190  00000000 00000000 00000000 00000000
1400051A0  00000000 00000000 00000000 00000000
1400051B0  00000000 00000000 00000000 00000000
1400051C0  00000000 00000000 00000000 00000000
1400051D0  00000000 00000000 00000000 00000000
1400051E0  00000000 00000000 00000000 00000000
1400051F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400034A8 -> 1400031D8 "h'"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000175D  cmp rcx,rbx
140001760  je 0000000140001BF2
140001766  cmp byte ptr [rcx],r14b
140001769  jne 0000000140001BF2
14000176F  mov edx,eax
140001771  lea r8,[rbp+6Fh]
140001775  mov ecx,edi
140001777  call 0000000140001000
14000177C  test eax,eax
14000177E  je 0000000140001BF2
140001784  js 0000000140001BCB
14000178A  mov r8,qword ptr [rbp+6Fh]
14000178E  lea rcx,[0000000140003278h]
140001795  mov rdx,rdi
140001798  call 0000000140001C40

1400018E2  mov rcx,qword ptr [rbp+6Fh]
1400018E6  mov rdi,rax
1400018E9  cmp rcx,rbx
1400018EC  je 0000000140001BF2
1400018F2  cmp byte ptr [rcx],r14b
1400018F5  jne 0000000140001BF2
1400018FB  mov ecx,edi
1400018FD  lea rdx,[rbp+67h]
140001901  call 00000001400013D0
140001906  test eax,eax
140001908  je 000000014000187A
14000190E  mov r8d,dword ptr [rbp+67h]
140001912  lea rcx,[00000001400032A0h]
140001919  mov rdx,rdi
14000191C  call 0000000140001C40

140001AA5  call qword ptr [0000000140003070h]
140001AAB  mov rcx,qword ptr [rbp+67h]
140001AAF  mov rdi,rax
140001AB2  cmp rcx,rbx
140001AB5  je 0000000140001BF2
140001ABB  cmp byte ptr [rcx],r14b
140001ABE  jne 0000000140001BF2
140001AC4  mov ecx,edi
140001AC6  call 00000001400013A0
140001ACB  test eax,eax
140001ACD  je 000000014000187A
140001AD3  mov rdx,rdi
140001AD6  lea rcx,[00000001400032E0h]
140001ADD  call 0000000140001C40

140001B0E  mov qword ptr [rbp-39h],rsi
140001B12  mov qword ptr [rbp-31h],rsi
140001B16  cmp rdi,1
140001B1A  jne 0000000140001BF2
140001B20  lea rdx,[rbp+6Fh]
140001B24  lea rcx,[rbp+77h]
140001B28  call 0000000140001140
140001B2D  lea r8,[rbp-31h]
140001B31  lea rdx,[rbp-39h]
140001B35  lea rcx,[rbp+67h]
140001B39  call 0000000140001500
140001B3E  mov rax,qword ptr [rbp-39h]
140001B42  lea rcx,[00000001400032F8h]
140001B49  mov r9d,dword ptr [rbp+67h]
140001B4D  mov r8d,dword ptr [rbp+6Fh]
140001B51  mov edx,dword ptr [rbp+77h]
140001B54  mov qword ptr [rsp+20h],rax
140001B59  call 0000000140001C40

140001B7E  cmp rcx,5
140001B82  jne 0000000140001B70
140001B84  mov dword ptr [rbp+67h],esi
140001B87  mov qword ptr [rbp+77h],rsi
140001B8B  mov qword ptr [rbp+6Fh],rsi
140001B8F  cmp rdi,1
140001B93  jne 0000000140001BF2
140001B95  lea r8,[rbp+6Fh]
140001B99  lea rdx,[rbp+77h]
140001B9D  lea rcx,[rbp+67h]
140001BA1  call 0000000140001500
140001BA6  mov r9,qword ptr [rbp+6Fh]
140001BAA  lea rcx,[0000000140003330h]
140001BB1  mov r8,qword ptr [rbp+77h]
140001BB5  mov edx,dword ptr [rbp+67h]
140001BB8  call 0000000140001C40
~~~

---

## CLI contract

# p07_gc — CLI contract

    p07_gc

Read one text command per line from stdin. Arguments are decimal integers.
Write results and errors to stdout.

| command | output |
|---|---|
| `new <slot> <nchild>` | `new <slot> id=<id>` |
| `set <slot> <value>` | (none) |
| `get <slot>` | `get <slot> <value>` |
| `link <slot> <idx> <target>` | (none); `target` is a slot or `-1` to clear |
| `drop <slot>` | `drop <slot>` |
| `collect` | `collect marked=<m> freed=<f> live=<n> bytes=<b>` |
| `stat` | `stat live=<n> bytes=<b> barriers=<k>` |

Exit 0 on success, 2 for `ERR cmd`, `ERR slot`, `ERR child` or `ERR target`,
3 for `ERR mem` and 5 for `ERR oom`.

Example: the line `new 0 2` in an empty script prints `new 0 id=1`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p07_gc
 * variant: B2
 * binary_sha256: 82d84fc15e897c1fc1dd0346683a11489f8fe5d80f671a7e36dea65b68e5314d
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=316) ----
__int64 __fastcall sub_140001000(unsigned int a1, int a2, __int64 *a3)
{
  __int64 v3; // r11
  unsigned int v5; // r9d
  unsigned __int8 v7; // al
  char *v8; // rdx
  __int64 v9; // rcx

  v3 = (int)a1;
  if ( a1 > 0xFF || (unsigned int)a2 > 0xC )
    return 0;
  v5 = 0;
  while ( *((_BYTE *)&unk_1400050AC + 112 * v5) != 0 )
  {
    if ( byte_14000511C[112 * v5] == 0 )
    {
      ++v5;
LABEL_13:
      if ( v5 == 512 )
        return 0xFFFFFFFFLL;
      break;
    }
    if ( byte_14000511C[112 * v5 + 112] == 0 )
    {
      v5 += 2;
      goto LABEL_13;
    }
    if ( byte_14000511C[112 * v5 + 224] == 0 )
    {
      v5 += 3;
      goto LABEL_13;
    }
    v5 += 4;
    if ( (int)v5 >= 512 )
      goto LABEL_13;
  }
  v7 = 0;
  v8 = (char *)&unk_1400050A0 + 112 * (int)v5;
  *(_OWORD *)v8 = 0;
  *((_OWORD *)v8 + 1) = 0;
  *((_OWORD *)v8 + 2) = 0;
  *((_OWORD *)v8 + 3) = 0;
  *((_OWORD *)v8 + 4) = 0;
  *((_OWORD *)v8 + 5) = 0;
  *((_OWORD *)v8 + 6) = 0;
  v8[12] = 1;
  v8[14] = a2;
  if ( a2 > 2 )
    v7 = (a2 > 6) + 1;
  ++dword_1400138A0;
  v9 = qword_1400138B8 + 1;
  v8[15] = v7;
  qword_1400138B8 = v9;
  *(_QWORD *)v8 = v9;
  qword_1400138A8 += qword_140003240[v7];
  qword_1400130A0[v3] = (__int64)v8;
  if ( a3 != nullptr )
    *a3 = v9;
  return 1;
}

// ---- 0x140001140 sub_140001140 (size=599) ----
__int64 __fastcall sub_140001140(_DWORD *a1, _DWORD *a2)
{
  __int64 v2; // r8
  int v3; // r10d
  int v4; // r11d
  __int64 i; // r9
  __int64 v8; // rdx
  __int64 v9; // rcx
  int v10; // edx
  __int64 v11; // r9
  __int64 v12; // rax
  int v13; // edx
  __int64 v14; // rcx
  __int64 v15; // r8
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // r9
  __int64 v19; // rax
  __int64 v20; // r9
  __int64 v21; // rax
  __int64 result; // rax
  __int64 v23; // r9
  _QWORD v24[512]; // [rsp+0h] [rbp-1008h]

  v2 = 0;
  v3 = 0;
  v4 = 0;
  for ( i = 0; i != 256; i += 2 )
  {
    v8 = qword_1400130A0[i];
    if ( v8 != 0 && *(_BYTE *)(v8 + 13) == 0 )
    {
      v24[v2] = v8;
      v2 = (unsigned int)(v2 + 1);
      ++v3;
      *(_BYTE *)(v8 + 13) = 1;
    }
    v9 = qword_1400130A8[i];
    if ( v9 != 0 && *(_BYTE *)(v9 + 13) == 0 )
    {
      v24[v2] = v9;
      v2 = (unsigned int)(v2 + 1);
      ++v3;
      *(_BYTE *)(v9 + 13) = 1;
    }
  }
  while ( (_DWORD)v2 != 0 )
  {
    v2 = (unsigned int)(v2 - 1);
    v10 = 0;
    v11 = v24[v2];
    if ( *(_BYTE *)(v11 + 14) != 0 )
    {
      do
      {
        v12 = *(_QWORD *)(v11 + 8LL * v10 + 16);
        if ( v12 != 0 && *(_BYTE *)(v12 + 13) == 0 )
        {
          v24[v2] = v12;
          v2 = (unsigned int)(v2 + 1);
          ++v3;
          *(_BYTE *)(v12 + 13) = 1;
        }
        ++v10;
      }
      while ( v10 < *(unsigned __int8 *)(v11 + 14) );
    }
  }
  v13 = dword_1400138A0;
  v14 = 0;
  v15 = qword_1400138A8;
  do
  {
    v16 = 112 * v14;
    if ( *((_BYTE *)&unk_1400050AC + 112 * v14) != 0 )
    {
      if ( byte_1400050AD[112 * v14] != 0 )
      {
        byte_1400050AD[112 * v14] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v16) = 0;
        v17 = byte_1400050AF[v16];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003240[v17];
        qword_1400138A8 = v15;
      }
    }
    v18 = 112 * (v14 + 1);
    if ( *((_BYTE *)&unk_1400050AC + v18) != 0 )
    {
      if ( byte_1400050AD[v18] != 0 )
      {
        byte_1400050AD[v18] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v18) = 0;
        v19 = byte_1400050AF[v18];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003240[v19];
        qword_1400138A8 = v15;
      }
    }
    v20 = 112 * (v14 + 2);
    if ( *((_BYTE *)&unk_1400050AC + v20) != 0 )
    {
      if ( byte_1400050AD[v20] != 0 )
      {
        byte_1400050AD[v20] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v20) = 0;
        v21 = byte_1400050AF[v20];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003240[v21];
        qword_1400138A8 = v15;
      }
    }
    result = v14 + 3;
    v23 = 112 * (v14 + 3);
    if ( *((_BYTE *)&unk_1400050AC + v23) != 0 )
    {
      if ( byte_1400050AD[v23] != 0 )
      {
        byte_1400050AD[v23] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v23) = 0;
        result = byte_1400050AF[v23];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003240[result];
        qword_1400138A8 = v15;
      }
    }
    v14 += 4;
  }
  while ( v14 != 512 );
  *a1 = v3;
  *a2 = v4;
  return result;
}

// ---- 0x1400013A0 sub_1400013A0 (size=42) ----
__int64 __fastcall sub_1400013A0(unsigned int a1)
{
  if ( a1 > 0xFF || qword_1400130A0[a1] == 0 )
    return 0;
  qword_1400130A0[a1] = 0;
  return 1;
}

// ---- 0x1400013D0 sub_1400013D0 (size=41) ----
__int64 __fastcall sub_1400013D0(unsigned int a1, _DWORD *a2)
{
  __int64 v2; // rax

  if ( a1 > 0xFF )
    return 0;
  v2 = qword_1400130A0[a1];
  if ( v2 == 0 )
    return 0;
  *a2 = *(_DWORD *)(v2 + 8);
  return 1;
}

// ---- 0x140001400 sub_140001400 (size=78) ----
__int64 sub_140001400()
{
  memset(&unk_1400050A0, 0, 0xE000u);
  memset(qword_1400130A0, 0, 0x800u);
  dword_1400138A0 = 0;
  qword_1400138A8 = 0;
  qword_1400138B0 = 0;
  qword_1400138B8 = 0;
  return 0;
}

// ---- 0x140001450 sub_140001450 (size=127) ----
__int64 __fastcall sub_140001450(unsigned int a1, int a2, unsigned int a3)
{
  __int64 v3; // rcx
  __int64 v5; // r8

  if ( a1 > 0xFF )
    return 0;
  v3 = qword_1400130A0[a1];
  if ( v3 == 0 )
    return 0;
  if ( a2 < 0 || a2 >= *(unsigned __int8 *)(v3 + 14) )
    return 0xFFFFFFFFLL;
  if ( a3 == -1 )
  {
    ++qword_1400138B0;
    *(_QWORD *)(v3 + 8LL * a2 + 16) = 0;
    return 1;
  }
  else if ( a3 <= 0xFF && (v5 = qword_1400130A0[a3]) != 0 )
  {
    ++qword_1400138B0;
    *(_QWORD *)(v3 + 8LL * a2 + 16) = v5;
    return 1;
  }
  else
  {
    return 4294967294LL;
  }
}

// ---- 0x1400014D0 sub_1400014D0 (size=39) ----
__int64 __fastcall sub_1400014D0(unsigned int a1, int a2)
{
  __int64 v2; // rcx

  if ( a1 > 0xFF )
    return 0;
  v2 = qword_1400130A0[a1];
  if ( v2 == 0 )
    return 0;
  *(_DWORD *)(v2 + 8) = a2;
  return 1;
}

// ---- 0x140001500 sub_140001500 (size=29) ----
__int64 __fastcall sub_140001500(_DWORD *a1, _QWORD *a2, _QWORD *a3)
{
  __int64 result; // rax

  *a1 = dword_1400138A0;
  *a2 = qword_1400138A8;
  result = qword_1400138B0;
  *a3 = qword_1400138B0;
  return result;
}

// ---- 0x140001530 main (size=1804) ----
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
  unsigned __int64 v13; // rdi
  char *v14; // rax
  size_t v16; // rax
  char v17; // al
  __int64 v18; // rcx
  char v19; // al
  char *v20; // rbx
  unsigned int v21; // edi
  char *v22; // rbx
  int v23; // eax
  int v24; // eax
  __int64 v25; // rcx
  char v26; // al
  char *v27; // rbx
  unsigned int v28; // edi
  char *v29; // rbx
  unsigned __int64 v30; // rax
  const char *v31; // rcx
  __int64 v32; // rcx
  char v33; // al
  char *v34; // rbx
  unsigned int v35; // eax
  __int64 v36; // rcx
  char v37; // al
  char *v38; // rbx
  unsigned int v39; // esi
  char *v40; // rbx
  int v41; // edi
  char *v42; // rbx
  unsigned int v43; // eax
  int v44; // eax
  __int64 v45; // rcx
  char v46; // al
  char *v47; // rbx
  unsigned int v48; // eax
  __int64 v49; // rcx
  char v50; // al
  __int64 v51; // rcx
  char v52; // al
  __int64 v53; // [rsp+30h] [rbp-39h] BYREF
  __int64 v54; // [rsp+38h] [rbp-31h] BYREF
  __int64 v55; // [rsp+40h] [rbp-29h]
  char *String; // [rsp+48h] [rbp-21h]
  char *v57; // [rsp+50h] [rbp-19h]
  char *v58; // [rsp+58h] [rbp-11h]
  char *EndPtr; // [rsp+D0h] [rbp+67h] BYREF
  char *v60; // [rsp+D8h] [rbp+6Fh] BYREF
  __int64 v61; // [rsp+E0h] [rbp+77h] BYREF
  char *i; // [rsp+E8h] [rbp+7Fh]

  v3 = 4096;
  v4 = (char *)malloc(0x1000u);
  if ( v4 == nullptr )
    goto LABEL_14;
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
LABEL_14:
        puts("ERR mem");
        return 3;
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
  sub_140001400();
  if ( v5 == 0 )
    goto LABEL_120;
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
    if ( *v12 != 0 )
    {
      do
      {
        if ( v13 >= 8 )
          break;
        while ( 1 )
        {
          v17 = *v12;
          if ( *v12 != 32 && v17 != 9 )
            break;
          ++v12;
        }
        if ( v17 == 0 )
          break;
        *(&v55 + v13++) = (__int64)v12;
        do
        {
          if ( v17 == 32 )
            break;
          if ( v17 == 9 )
            break;
          v17 = *++v12;
        }
        while ( v17 != 0 );
        if ( *v12 == 0 )
          break;
        *v12++ = 0;
      }
      while ( *v12 != 0 );
      if ( v13 != 0 )
        break;
    }
LABEL_112:
    if ( v9 >= v5 )
      goto LABEL_119;
  }
  v18 = 0;
  while ( 2 )
  {
    v19 = *(_BYTE *)(v55 + v18++);
    if ( v19 != aNew[v18 - 1] )
    {
      v25 = 0;
      do
      {
        v26 = *(_BYTE *)(v55 + v25++);
        if ( v26 != aSet[v25 - 1] )
        {
          v32 = 0;
          do
          {
            v33 = *(_BYTE *)(v55 + v32++);
            if ( v33 != aGet[v32 - 1] )
            {
              v36 = 0;
              do
              {
                v37 = *(_BYTE *)(v55 + v36++);
                if ( v37 != aLink[v36 - 1] )
                {
                  v45 = 0;
                  do
                  {
                    v46 = *(_BYTE *)(v55 + v45++);
                    if ( v46 != aDrop[v45 - 1] )
                    {
                      v49 = 0;
                      do
                      {
                        v50 = *(_BYTE *)(v55 + v49++);
                        if ( v50 != aCollect[v49 - 1] )
                        {
                          v51 = 0;
                          while ( 1 )
                          {
                            v52 = *(_BYTE *)(v55 + v51++);
                            if ( v52 != aStat[v51 - 1] )
                              goto LABEL_117;
                            if ( v51 == 5 )
                            {
                              LODWORD(EndPtr) = 0;
                              v61 = 0;
                              v60 = nullptr;
                              if ( v13 != 1 )
                                goto LABEL_117;
                              sub_140001500(&EndPtr, &v61, &v60);
                              sub_140001C40("stat live=%u bytes=%llu barriers=%llu\n");
                              goto LABEL_112;
                            }
                          }
                        }
                      }
                      while ( v49 != 8 );
                      LODWORD(v61) = 0;
                      LODWORD(v60) = 0;
                      LODWORD(EndPtr) = 0;
                      v53 = 0;
                      v54 = 0;
                      if ( v13 != 1 )
                        goto LABEL_117;
                      sub_140001140(&v61, &v60);
                      sub_140001500(&EndPtr, &v53, &v54);
                      sub_140001C40("collect marked=%u freed=%u live=%u bytes=%llu\n");
                      goto LABEL_112;
                    }
                  }
                  while ( v45 != 5 );
                  if ( v13 != 2 )
                    goto LABEL_117;
                  v47 = String;
                  EndPtr = nullptr;
                  if ( String == nullptr )
                    goto LABEL_117;
                  if ( *String == 0 )
                    goto LABEL_117;
                  v48 = strtoll(String, &EndPtr, 10);
                  if ( EndPtr == v47 || *EndPtr != 0 )
                    goto LABEL_117;
                  if ( (unsigned int)sub_1400013A0(v48) == 0 )
                    goto LABEL_61;
                  sub_140001C40("drop %lld\n");
                  goto LABEL_112;
                }
              }
              while ( v36 != 5 );
              if ( v13 != 4 )
                goto LABEL_117;
              v38 = String;
              EndPtr = nullptr;
              if ( String == nullptr )
                goto LABEL_117;
              if ( *String == 0 )
                goto LABEL_117;
              v39 = strtoll(String, &EndPtr, 10);
              if ( EndPtr == v38 )
                goto LABEL_117;
              if ( *EndPtr != 0 )
                goto LABEL_117;
              v40 = v57;
              EndPtr = nullptr;
              if ( v57 == nullptr )
                goto LABEL_117;
              if ( *v57 == 0 )
                goto LABEL_117;
              v41 = strtoll(v57, &EndPtr, 10);
              if ( EndPtr == v40 )
                goto LABEL_117;
              if ( *EndPtr != 0 )
                goto LABEL_117;
              v42 = v58;
              EndPtr = nullptr;
              if ( v58 == nullptr )
                goto LABEL_117;
              if ( *v58 == 0 )
                goto LABEL_117;
              v43 = strtoll(v58, &EndPtr, 10);
              if ( EndPtr == v42 || *EndPtr != 0 )
                goto LABEL_117;
              v44 = sub_140001450(v39, v41, v43);
              switch ( v44 )
              {
                case 0:
                  goto LABEL_61;
                case -2:
                  v31 = "ERR target";
                  break;
                case -1:
                  v31 = "ERR child";
                  break;
                default:
                  goto LABEL_112;
              }
              goto LABEL_118;
            }
          }
          while ( v32 != 4 );
          LODWORD(EndPtr) = 0;
          if ( v13 != 2 )
            goto LABEL_117;
          v34 = String;
          v60 = nullptr;
          if ( String == nullptr )
            goto LABEL_117;
          if ( *String == 0 )
            goto LABEL_117;
          v35 = strtoll(String, &v60, 10);
          if ( v60 == v34 || *v60 != 0 )
            goto LABEL_117;
          if ( (unsigned int)sub_1400013D0(v35, &EndPtr) == 0 )
            goto LABEL_61;
          sub_140001C40("get %lld %u\n");
          goto LABEL_112;
        }
      }
      while ( v25 != 4 );
      if ( v13 != 3 )
        goto LABEL_117;
      v27 = String;
      EndPtr = nullptr;
      if ( String == nullptr )
        goto LABEL_117;
      if ( *String == 0 )
        goto LABEL_117;
      v28 = strtoll(String, &EndPtr, 10);
      if ( EndPtr == v27 )
        goto LABEL_117;
      if ( *EndPtr != 0 )
        goto LABEL_117;
      v29 = v57;
      EndPtr = nullptr;
      if ( v57 == nullptr )
        goto LABEL_117;
      if ( *v57 == 0 )
        goto LABEL_117;
      v30 = strtoll(v57, &EndPtr, 10);
      if ( EndPtr == v29 || *EndPtr != 0 || v30 > 0xFFFFFFFF )
        goto LABEL_117;
      if ( (unsigned int)sub_1400014D0(v28, v30) != 0 )
        goto LABEL_112;
LABEL_61:
      v31 = "ERR slot";
      goto LABEL_118;
    }
    if ( v18 != 4 )
      continue;
    break;
  }
  v60 = nullptr;
  if ( v13 != 3
    || (v20 = String, EndPtr = nullptr, String == nullptr)
    || *String == 0
    || (v21 = strtoll(String, &EndPtr, 10), EndPtr == v20)
    || *EndPtr != 0
    || (v22 = v57, EndPtr = nullptr, v57 == nullptr)
    || *v57 == 0
    || (v23 = strtoll(v57, &EndPtr, 10), EndPtr == v22)
    || *EndPtr != 0
    || (v24 = sub_140001000(v21, v23, (__int64 *)&v60)) == 0 )
  {
LABEL_117:
    v31 = "ERR cmd";
LABEL_118:
    puts(v31);
    v10 = 2;
    goto LABEL_119;
  }
  if ( v24 >= 0 )
  {
    sub_140001C40("new %lld id=%llu\n");
    goto LABEL_112;
  }
  puts("ERR oom");
  v10 = 5;
LABEL_119:
  v4 = i;
LABEL_120:
  free(v4);
  return v10;
}

// ---- 0x140001C40 sub_140001C40 (size=85) ----
int sub_140001C40(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x14000228C _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400022D4 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002780 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400027A0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
