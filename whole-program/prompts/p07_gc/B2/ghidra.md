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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=316) ----

undefined8 FUN_140001000(uint param_1,uint param_2,longlong *param_3)

{
  byte bVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  uint uVar5;
  ulonglong uVar6;
  
  if ((0xff < param_1) || (0xc < param_2)) {
    return 0;
  }
  uVar6 = 0;
  do {
    uVar5 = (uint)uVar6;
    if ((&DAT_1400050ac)[uVar6 * 0x70] == '\0') goto LAB_1400010a0;
    if ((&DAT_14000511c)[uVar6 * 0x70] == '\0') {
      uVar5 = uVar5 + 1;
      break;
    }
    if ((&DAT_14000518c)[uVar6 * 0x70] == '\0') {
      uVar5 = uVar5 + 2;
      break;
    }
    if ((&DAT_1400051fc)[uVar6 * 0x70] == '\0') {
      uVar5 = uVar5 + 3;
      break;
    }
    uVar5 = uVar5 + 4;
    uVar6 = (ulonglong)uVar5;
  } while ((int)uVar5 < 0x200);
  if (uVar5 == 0x200) {
    return 0xffffffff;
  }
LAB_1400010a0:
  lVar2 = (longlong)(int)uVar5 * 0x70;
  bVar1 = 0;
  plVar4 = (longlong *)(&DAT_1400050a0 + lVar2);
  *plVar4 = 0;
  *(undefined8 *)(lVar2 + 0x1400050a8) = 0;
  *(undefined8 *)(&DAT_1400050b0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050b8) = 0;
  *(undefined8 *)(&DAT_1400050c0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050c8) = 0;
  *(undefined8 *)(&DAT_1400050d0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050d8) = 0;
  *(undefined8 *)(&DAT_1400050e0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050e8) = 0;
  *(undefined8 *)(&DAT_1400050f0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050f8) = 0;
  *(undefined8 *)(&DAT_140005100 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x140005108) = 0;
  (&DAT_1400050ac)[lVar2] = 1;
  (&DAT_1400050ae)[lVar2] = (char)param_2;
  if (2 < (int)param_2) {
    bVar1 = (6 < (int)param_2) + 1;
  }
  DAT_1400138a0 = DAT_1400138a0 + 1;
  lVar3 = DAT_1400138b8 + 1;
  (&DAT_1400050af)[lVar2] = bVar1;
  DAT_1400138b8 = lVar3;
  *plVar4 = lVar3;
  DAT_1400138a8 = DAT_1400138a8 + (&DAT_140003240)[bVar1];
  (&DAT_1400130a0)[(int)param_1] = plVar4;
  if (param_3 != (longlong *)0x0) {
    *param_3 = lVar3;
  }
  return 1;
}

// ---- 0x140001140 FUN_140001140 (size=599) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001140(int *param_1,int *param_2)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  int iVar7;
  int iVar8;
  longlong local_1008 [511];
  undefined8 uStack_10;
  
  uStack_10 = 0x140001155;
  uVar5 = 0;
  iVar7 = 0;
  iVar8 = 0;
  lVar6 = 0;
  do {
    lVar2 = (&DAT_1400130a0)[lVar6];
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
      local_1008[uVar5] = lVar2;
      uVar5 = (ulonglong)((int)uVar5 + 1);
      iVar7 = iVar7 + 1;
      *(undefined1 *)(lVar2 + 0xd) = 1;
    }
    lVar2 = (&DAT_1400130a8)[lVar6];
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
      local_1008[uVar5] = lVar2;
      uVar5 = (ulonglong)((int)uVar5 + 1);
      iVar7 = iVar7 + 1;
      *(undefined1 *)(lVar2 + 0xd) = 1;
    }
    lVar6 = lVar6 + 2;
  } while (lVar6 != 0x100);
  iVar4 = (int)uVar5;
  iVar3 = DAT_1400138a0;
  lVar6 = DAT_1400138a8;
  while (DAT_1400138a0 = iVar3, DAT_1400138a8 = lVar6, iVar4 != 0) {
    uVar5 = (ulonglong)((int)uVar5 - 1);
    iVar3 = 0;
    lVar6 = local_1008[uVar5];
    if (*(char *)(lVar6 + 0xe) != '\0') {
      do {
        lVar2 = *(longlong *)(lVar6 + 0x10 + (longlong)iVar3 * 8);
        if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
          local_1008[uVar5] = lVar2;
          uVar5 = (ulonglong)((int)uVar5 + 1);
          iVar7 = iVar7 + 1;
          *(undefined1 *)(lVar2 + 0xd) = 1;
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 < (int)(uint)*(byte *)(lVar6 + 0xe));
    }
    iVar3 = DAT_1400138a0;
    lVar6 = DAT_1400138a8;
    iVar4 = (int)uVar5;
  }
  lVar2 = 0;
  do {
    lVar1 = lVar2 * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003240)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar1 = (lVar2 + 1) * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003240)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar1 = (lVar2 + 2) * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003240)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar1 = (lVar2 + 3) * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003240)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar2 = lVar2 + 4;
  } while (lVar2 != 0x200);
  *param_1 = iVar7;
  *param_2 = iVar8;
  return;
}

// ---- 0x1400013A0 FUN_1400013a0 (size=42) ----

undefined8 FUN_1400013a0(uint param_1)

{
  if ((param_1 < 0x100) && ((&DAT_1400130a0)[(int)param_1] != 0)) {
    (&DAT_1400130a0)[(int)param_1] = 0;
    return 1;
  }
  return 0;
}

// ---- 0x1400013D0 FUN_1400013d0 (size=41) ----

undefined8 FUN_1400013d0(uint param_1,undefined4 *param_2)

{
  if ((param_1 < 0x100) && ((&DAT_1400130a0)[(int)param_1] != 0)) {
    *param_2 = *(undefined4 *)((&DAT_1400130a0)[(int)param_1] + 8);
    return 1;
  }
  return 0;
}

// ---- 0x140001400 FUN_140001400 (size=78) ----

void FUN_140001400(void)

{
  memset(&DAT_1400050a0,0,0xe000);
  memset(&DAT_1400130a0,0,0x800);
  DAT_1400138a0 = 0;
  DAT_1400138a8 = 0;
  DAT_1400138b0 = 0;
  DAT_1400138b8 = 0;
  return;
}

// ---- 0x140001450 FUN_140001450 (size=127) ----

undefined8 FUN_140001450(uint param_1,int param_2,uint param_3)

{
  longlong lVar1;
  
  if ((0xff < param_1) || (lVar1 = (&DAT_1400130a0)[(int)param_1], lVar1 == 0)) {
    return 0;
  }
  if ((-1 < param_2) && (param_2 < (int)(uint)*(byte *)(lVar1 + 0xe))) {
    if (param_3 == 0xffffffff) {
      DAT_1400138b0 = DAT_1400138b0 + 1;
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) = 0;
      return 1;
    }
    if ((param_3 < 0x100) && ((&DAT_1400130a0)[(int)param_3] != 0)) {
      DAT_1400138b0 = DAT_1400138b0 + 1;
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) = (&DAT_1400130a0)[(int)param_3];
      return 1;
    }
    return 0xfffffffe;
  }
  return 0xffffffff;
}

// ---- 0x1400014D0 FUN_1400014d0 (size=39) ----

undefined8 FUN_1400014d0(uint param_1,undefined4 param_2)

{
  if ((param_1 < 0x100) && ((&DAT_1400130a0)[(int)param_1] != 0)) {
    *(undefined4 *)((&DAT_1400130a0)[(int)param_1] + 8) = param_2;
    return 1;
  }
  return 0;
}

// ---- 0x140001500 FUN_140001500 (size=29) ----

void FUN_140001500(undefined4 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  *param_1 = DAT_1400138a0;
  *param_2 = DAT_1400138a8;
  *param_3 = DAT_1400138b0;
  return;
}

// ---- 0x140001520 FUN_140001520 (size=8) ----

undefined * FUN_140001520(void)

{
  return &DAT_140013938;
}

// ---- 0x140001530 FUN_140001530 (size=1804) ----

size_t FUN_140001530(void)

{
  char *pcVar1;
  FILE *pFVar2;
  FILE *pFVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  void *pvVar8;
  void *pvVar9;
  FILE *_File;
  size_t sVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  size_t sVar18;
  char *pcVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  size_t sVar22;
  size_t sVar23;
  undefined8 local_res8;
  FILE *local_res10;
  ulonglong local_res18;
  void *local_res20;
  undefined8 local_98;
  undefined8 local_90;
  longlong local_88;
  FILE *local_80;
  FILE *local_78;
  FILE *local_70;
  
  sVar18 = 0x1000;
  pvVar8 = malloc(0x1000);
  if (pvVar8 == (void *)0x0) {
LAB_14000160c:
    puts("ERR mem");
    return 3;
  }
  sVar22 = 0;
  sVar23 = sVar22;
  do {
    pvVar9 = pvVar8;
    if (sVar23 == sVar18) {
      sVar18 = sVar18 * 2;
      pvVar9 = realloc(pvVar8,sVar18);
      if (pvVar9 == (void *)0x0) {
        free(pvVar8);
        goto LAB_14000160c;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar10 = fread((void *)((longlong)pvVar9 + sVar23),1,sVar18 - sVar23,_File);
    sVar23 = sVar23 + sVar10;
    pvVar8 = pvVar9;
  } while (sVar10 != 0);
  if (pvVar9 == (void *)0x0) goto LAB_14000160c;
  FUN_140001400();
  uVar21 = sVar22;
  if (sVar23 == 0) {
LAB_140001c11:
    free(pvVar8);
    return sVar22;
  }
LAB_1400015e2:
  local_res20 = pvVar8;
  uVar13 = 0;
  pcVar19 = (char *)((longlong)local_res20 + uVar21);
  do {
    if (sVar23 <= uVar21) goto LAB_140001634;
    pcVar1 = (char *)((longlong)pvVar9 + uVar21);
    uVar21 = uVar21 + 1;
  } while (*pcVar1 != '\n');
  *pcVar1 = '\0';
LAB_140001634:
  sVar18 = strlen(pcVar19);
  if ((sVar18 != 0) && (pcVar19[sVar18 - 1] == '\r')) {
    pcVar19[sVar18 - 1] = '\0';
  }
  uVar20 = uVar13;
  if (*pcVar19 == '\0') goto LAB_140001bbd;
  do {
    if (7 < uVar20) break;
    for (; (cVar4 = *pcVar19, cVar4 == ' ' || (cVar4 == '\t')); pcVar19 = pcVar19 + 1) {
    }
    if (cVar4 == '\0') break;
    (&local_88)[uVar20] = (longlong)pcVar19;
    uVar20 = uVar20 + 1;
    do {
      if ((cVar4 == ' ') || (cVar4 == '\t')) break;
      cVar4 = pcVar19[1];
      pcVar19 = pcVar19 + 1;
    } while (cVar4 != '\0');
    if (*pcVar19 == '\0') break;
    *pcVar19 = '\0';
    pcVar19 = pcVar19 + 1;
  } while (*pcVar19 != '\0');
  pFVar2 = local_80;
  uVar17 = uVar13;
  if (uVar20 == 0) goto LAB_140001bbd;
  do {
    uVar15 = uVar17 + 1;
    uVar16 = uVar13;
    if (*(char *)(local_88 + uVar17) != (&DAT_140003260)[uVar17]) goto LAB_1400017b0;
    uVar17 = uVar15;
  } while (uVar15 != 4);
  local_res10 = (FILE *)0x0;
  if ((((uVar20 == 3) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
      ((*(char *)&local_80->_ptr != '\0' &&
       ((((uVar11 = strtoll(local_80,&local_res8,10), pFVar3 = local_78, local_res8 != pFVar2 &&
          (*(char *)&local_res8->_ptr == '\0')) &&
         (local_res8 = (FILE *)0x0, local_78 != (FILE *)0x0)) &&
        ((*(char *)&local_78->_ptr != '\0' &&
         (uVar5 = strtoll(local_78,&local_res8,10), local_res8 != pFVar3)))))))) &&
     (*(char *)&local_res8->_ptr == '\0')) {
    uVar12 = FUN_140001000((uint)uVar11,uVar5,(longlong *)&local_res10);
    if ((int)uVar12 == 0) goto LAB_140001bf2;
    if (-1 < (int)uVar12) {
      FUN_140001c40("new %lld id=%llu\n",uVar11,local_res10,_File);
      goto LAB_140001bbd;
    }
    puts("ERR oom");
    sVar22 = 5;
    pvVar8 = local_res20;
    goto LAB_140001c11;
  }
  goto LAB_140001bf2;
  while (uVar16 = uVar15, uVar15 != 4) {
LAB_1400017b0:
    uVar15 = uVar16 + 1;
    uVar17 = uVar13;
    if (*(char *)(local_88 + uVar16) != (&DAT_14000328c)[uVar16]) goto LAB_140001890;
  }
  if ((((((uVar20 == 3) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
        ((*(char *)&local_80->_ptr != '\0' &&
         (((uVar5 = strtoll(local_80,&local_res8,10), pFVar3 = local_78, local_res8 != pFVar2 &&
           (*(char *)&local_res8->_ptr == '\0')) &&
          (local_res8 = (FILE *)0x0, local_78 != (FILE *)0x0)))))) &&
       ((*(char *)&local_78->_ptr != '\0' &&
        (uVar13 = strtoll(local_78,&local_res8,10), local_res8 != pFVar3)))) &&
      (*(char *)&local_res8->_ptr == '\0')) && (uVar13 < 0x100000000)) {
    uVar11 = FUN_1400014d0(uVar5,(int)uVar13);
    if ((int)uVar11 != 0) goto LAB_140001bbd;
    goto LAB_14000187a;
  }
  goto LAB_140001bf2;
  while (uVar17 = uVar15, uVar15 != 4) {
LAB_140001890:
    uVar15 = uVar17 + 1;
    uVar16 = uVar13;
    if (*(char *)(local_88 + uVar17) != (&DAT_14000329c)[uVar17]) goto LAB_140001930;
  }
  local_res8 = (FILE *)((ulonglong)local_res8 & 0xffffffff00000000);
  if ((((uVar20 == 2) && (local_res10 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
      (*(char *)&local_80->_ptr != '\0')) &&
     ((uVar11 = strtoll(local_80,&local_res10,10), local_res10 != pFVar2 &&
      (*(char *)&local_res10->_ptr == '\0')))) {
    uVar12 = FUN_1400013d0((uint)uVar11,(undefined4 *)&local_res8);
    if ((int)uVar12 != 0) {
      FUN_140001c40("get %lld %u\n",uVar11,(ulonglong)local_res8 & 0xffffffff,_File);
      goto LAB_140001bbd;
    }
    goto LAB_14000187a;
  }
  goto LAB_140001bf2;
  while (uVar16 = uVar15, uVar15 != 5) {
LAB_140001930:
    uVar15 = uVar16 + 1;
    uVar17 = uVar13;
    if (*(char *)(local_88 + uVar16) != (&DAT_1400032b0)[uVar16]) goto LAB_140001a60;
  }
  if (((((uVar20 == 4) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
       ((*(char *)&local_80->_ptr != '\0' &&
        ((((uVar5 = strtoll(local_80,&local_res8,10), pFVar3 = local_78, local_res8 != pFVar2 &&
           (*(char *)&local_res8->_ptr == '\0')) &&
          (local_res8 = (FILE *)0x0, local_78 != (FILE *)0x0)) &&
         ((*(char *)&local_78->_ptr != '\0' &&
          (iVar6 = strtoll(local_78,&local_res8,10), pFVar2 = local_70, local_res8 != pFVar3))))))))
      && ((*(char *)&local_res8->_ptr == '\0' &&
          ((local_res8 = (FILE *)0x0, local_70 != (FILE *)0x0 && (*(char *)&local_70->_ptr != '\0'))
          )))) &&
     ((uVar7 = strtoll(local_70,&local_res8,10), local_res8 != pFVar2 &&
      (*(char *)&local_res8->_ptr == '\0')))) {
    uVar11 = FUN_140001450(uVar5,iVar6,uVar7);
    iVar6 = (int)uVar11;
    if (iVar6 != 0) {
      if (iVar6 == -1) {
        pcVar19 = "ERR child";
      }
      else {
        if (iVar6 != -2) goto LAB_140001bbd;
        pcVar19 = "ERR target";
      }
      goto LAB_140001bf9;
    }
LAB_14000187a:
    pcVar19 = "ERR slot";
    goto LAB_140001bf9;
  }
  goto LAB_140001bf2;
  while (uVar17 = uVar15, uVar15 != 5) {
LAB_140001a60:
    uVar15 = uVar17 + 1;
    uVar16 = uVar13;
    if (*(char *)(local_88 + uVar17) != (&DAT_1400032d4)[uVar17]) goto LAB_140001af1;
  }
  if (((uVar20 == 2) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
     (*(char *)&local_80->_ptr != '\0')) {
    uVar12 = 10;
    uVar11 = strtoll(local_80,&local_res8);
    if ((local_res8 != pFVar2) && (*(char *)&local_res8->_ptr == '\0')) {
      uVar14 = FUN_1400013a0((uint)uVar11);
      if ((int)uVar14 != 0) {
        FUN_140001c40("drop %lld\n",uVar11,uVar12,_File);
        goto LAB_140001bbd;
      }
      goto LAB_14000187a;
    }
  }
  goto LAB_140001bf2;
  while (uVar16 = uVar17, uVar17 != 8) {
LAB_140001af1:
    uVar17 = uVar16 + 1;
    if (*(char *)(local_88 + uVar16) != "collect"[uVar16]) goto LAB_140001b70;
  }
  local_res18 = local_res18 & 0xffffffff00000000;
  local_res10 = (FILE *)((ulonglong)local_res10 & 0xffffffff00000000);
  local_res8 = (FILE *)((ulonglong)local_res8._4_4_ << 0x20);
  local_98 = 0;
  local_90 = 0;
  if (uVar20 == 1) {
    FUN_140001140((int *)&local_res18,(int *)&local_res10);
    FUN_140001500((undefined4 *)&local_res8,&local_98,&local_90);
    _File = (FILE *)((ulonglong)local_res8 & 0xffffffff);
    FUN_140001c40("collect marked=%u freed=%u live=%u bytes=%llu\n",local_res18 & 0xffffffff,
                  (ulonglong)local_res10 & 0xffffffff,_File);
    goto LAB_140001bbd;
  }
  goto LAB_140001bf2;
  while (uVar13 = uVar17, uVar17 != 5) {
LAB_140001b70:
    uVar17 = uVar13 + 1;
    if (*(char *)(local_88 + uVar13) != (&DAT_140003328)[uVar13]) goto LAB_140001bf2;
  }
  local_res8 = (FILE *)((ulonglong)local_res8._4_4_ << 0x20);
  local_res18 = 0;
  local_res10 = (FILE *)0x0;
  if (uVar20 == 1) {
    FUN_140001500((undefined4 *)&local_res8,&local_res18,&local_res10);
    _File = local_res10;
    FUN_140001c40("stat live=%u bytes=%llu barriers=%llu\n",(ulonglong)local_res8 & 0xffffffff,
                  local_res18,local_res10);
LAB_140001bbd:
    pvVar8 = local_res20;
    if (sVar23 <= uVar21) goto LAB_140001c11;
    goto LAB_1400015e2;
  }
LAB_140001bf2:
  pcVar19 = "ERR cmd";
LAB_140001bf9:
  puts(pcVar19);
  sVar22 = 2;
  pvVar8 = local_res20;
  goto LAB_140001c11;
}

// ---- 0x140001C40 FUN_140001c40 (size=85) ----

void FUN_140001c40(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001520();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001CB0 __chkstk (size=78) ----

/* WARNING: This is an inlined function */
/* Library Function - Single Match
    __chkstk
   
   Libraries: Visual Studio 2005, Visual Studio 2008, Visual Studio 2010, Visual Studio 2012 */

void __chkstk(void)

{
  undefined1 *in_RAX;
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 local_res8 [32];
  
  puVar1 = local_res8 + -(longlong)in_RAX;
  if (local_res8 < in_RAX) {
    puVar1 = (undefined1 *)0x0;
  }
  if (puVar1 < StackLimit) {
    puVar2 = (undefined1 *)StackLimit;
    do {
      puVar2 = puVar2 + -0x1000;
      *puVar2 = 0;
    } while ((undefined1 *)((ulonglong)puVar1 & 0xfffffffffffff000) != puVar2);
  }
  return;
}

// ---- 0x140001D00 FUN_140001d00 (size=182) ----

void FUN_140001d00(void)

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
  uVar5 = FUN_140002270();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002264();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400023a0();
    atexit(FUN_1400023dc);
    uVar7 = FUN_140002268();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002278();
      bVar2 = FUN_1400022b4();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002264);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002264();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002288();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002264();
      uVar5 = thunk_FUN_140002264();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400022d0(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001DB8 FUN_140001db8 (size=16) ----

undefined8 FUN_140001db8(void)

{
  FUN_140002298();
  return 0;
}

// ---- 0x140001DC8 FUN_140001dc8 (size=25) ----

void FUN_140001dc8(void)

{
  ulonglong uVar1;
  
  FUN_140002334();
  uVar1 = FUN_140002264();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001DE4 FUN_140001de4 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001de4(void)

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
  uVar4 = FUN_140001fb0(1);
  if ((char)uVar4 == '\0') {
    FUN_1400022d0(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_1400138c0 != 1) {
      if (DAT_1400138c0 == 0) {
        DAT_1400138c0 = 1;
        iVar3 = _initterm_e(&DAT_1400031f8,&DAT_140003210);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e0,&DAT_1400031f0);
        DAT_1400138c0 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_1400022c0();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002078((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_1400022c8();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002078((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      sVar8 = FUN_140001530();
      iVar3 = (int)sVar8;
      bVar2 = FUN_1400022e0();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return sVar8 & 0xffffffff;
      }
      goto LAB_140001f50;
    }
  }
  FUN_1400022d0(7);
LAB_140001f50:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001F60 entry (size=18) ----

void entry(void)

{
  FUN_1400021b4();
  FUN_140001de4();
  return;
}

// ---- 0x140001F74 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001fa2:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400138c8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400138c8;
        pvVar1 = DAT_1400138c8;
      }
      DAT_1400138c8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001fa2;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001FB0 FUN_140001fb0 (size=58) ----

longlong FUN_140001fb0(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400138d0 = 1;
  }
  FUN_140002418();
  cVar1 = FUN_140002288();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002288();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002288();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001FEC __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400138d1 == '\0') {
    if (1 < param_1) {
      FUN_1400022d0(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400138d8 = 0xffffffffffffffff;
      uRam00000001400138e0 = 0xffffffffffffffff;
      _DAT_1400138e8 = 0xffffffffffffffff;
      _DAT_1400138f0 = 0xffffffffffffffff;
      uRam00000001400138f8 = 0xffffffffffffffff;
      _DAT_140013900 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400138d8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400138f0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400138d1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002078 FUN_140002078 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002105) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002078(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f8; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400020ee;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400020ee:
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

// ---- 0x140002110 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400138c8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002134 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400138d0 == '\0') || (param_2 == '\0')) {
    FUN_140002288();
    FUN_140002288();
  }
  return 1;
}

// ---- 0x140002160 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400138d8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400138d8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x14000219C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400021B4 FUN_1400021b4 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400021b4(void)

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

// ---- 0x140002264 FUN_140002264 (size=3) ----

undefined8 FUN_140002264(void)

{
  return 0;
}

// ---- 0x140002268 FUN_140002268 (size=6) ----

undefined8 FUN_140002268(void)

{
  return 1;
}

// ---- 0x140002270 FUN_140002270 (size=6) ----

undefined8 FUN_140002270(void)

{
  return 0x4000;
}

// ---- 0x140002278 FUN_140002278 (size=14) ----

void FUN_140002278(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000227f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_140013910);
  return;
}

// ---- 0x140002288 FUN_140002288 (size=3) ----

undefined1 FUN_140002288(void)

{
  return 1;
}

// ---- 0x14000228C _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002290 FUN_140002290 (size=8) ----

undefined * FUN_140002290(void)

{
  return &DAT_140013920;
}

// ---- 0x140002298 FUN_140002298 (size=27) ----

void FUN_140002298(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001520();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002290();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400022B4 FUN_1400022b4 (size=12) ----

bool FUN_1400022b4(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x1400022C0 FUN_1400022c0 (size=8) ----

undefined * FUN_1400022c0(void)

{
  return &DAT_140013948;
}

// ---- 0x1400022C8 FUN_1400022c8 (size=8) ----

undefined * FUN_1400022c8(void)

{
  return &DAT_140013940;
}

// ---- 0x1400022D0 FUN_1400022d0 (size=5) ----

void FUN_1400022d0(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400022E0 FUN_1400022e0 (size=82) ----

bool FUN_1400022e0(void)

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

// ---- 0x140002334 FUN_140002334 (size=14) ----

void FUN_140002334(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000233b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002344);
  return;
}

// ---- 0x140002344 FUN_140002344 (size=90) ----

undefined8 FUN_140002344(undefined8 *param_1)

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

// ---- 0x1400023A0 FUN_1400023a0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400023a0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037d8; puVar1 < &DAT_1400037d8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400023DC FUN_1400023dc (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400023dc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037e8; puVar1 < &DAT_1400037e8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002418 FUN_140002418 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002503) */
/* WARNING: Removing unreachable block (ram,0x0001400024f3) */
/* WARNING: Removing unreachable block (ram,0x0001400024ce) */
/* WARNING: Removing unreachable block (ram,0x000140002452) */
/* WARNING: Removing unreachable block (ram,0x000140002430) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002418(void)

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
      DAT_14001392c = DAT_14001392c | 1;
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
      DAT_14001392c = DAT_14001392c | 2;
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
        _DAT_140013930 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140013930) {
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

// ---- 0x1400026B4 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140002780 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002780. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400027A6 FUN_1400027a6 (size=29) ----

void FUN_1400027a6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400027C4 FUN_1400027c4 (size=23) ----

bool FUN_1400027c4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
