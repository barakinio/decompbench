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
- Variant: `B3`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p07_gc / B3

## File
- binary: `p07_gc.exe`
- sha256: `e704686cf9dc4956424a52e3f8eefbf911e08deff4f3d6b7072d1c1af7404cda`
- size: 12800 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1DE4 (VA 0x140001DE4)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x16DC | 0x1800 | 5.975 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xFAE | 0x1000 | 4.213 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0xE958 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140013000 | 0x168 | 0x200 | 2.777 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140014000 | 0x2C | 0x200 | 0.657 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memset`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `fread`, `puts`, `__p__commode`, `__stdio_common_vfprintf`, `__acrt_iob_func`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `malloc`, `free`, `realloc`, `_set_new_mode`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoll`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_get_initial_narrow_environment`, `_configure_narrow_argv`, `_initterm_e`, `exit`, `_exit`, `_set_app_type`, `_seh_filter_exe`, `__p___argc`, `__p___argv`, `_initterm`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_initialize_narrow_environment`, `_cexit`, `terminate`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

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

124 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003040 | .rdata | ascii | `6<` |
| 0x140003048 | .rdata | ascii | `N<` |
| 0x140003050 | .rdata | ascii | `d<` |
| 0x140003098 | .rdata | ascii | `@>` |
| 0x1400030A8 | .rdata | ascii | `*>` |
| 0x1400030B8 | .rdata | ascii | `"=` |
| 0x1400030C8 | .rdata | ascii | `r=` |
| 0x1400030D0 | .rdata | ascii | `6=` |
| 0x140003128 | .rdata | ascii | `P=` |
| 0x140003140 | .rdata | ascii | `\`>` |
| 0x140003148 | .rdata | ascii | `\|>` |
| 0x140003178 | .rdata | ascii | `P>` |
| 0x140003198 | .rdata | ascii | `x?` |
| 0x1400031D8 | .rdata | ascii | `d&` |
| 0x140003268 | .rdata | ascii | `ERR mem` |
| 0x140003270 | .rdata | ascii | `new` |
| 0x140003278 | .rdata | ascii | `ERR cmd` |
| 0x140003280 | .rdata | ascii | `ERR oom` |
| 0x140003288 | .rdata | ascii | `new %lld id=%llu` |
| 0x14000329C | .rdata | ascii | `set` |
| 0x1400032A0 | .rdata | ascii | `ERR slot` |
| 0x1400032AC | .rdata | ascii | `get` |
| 0x1400032B0 | .rdata | ascii | `get %lld %u` |
| 0x1400032C0 | .rdata | ascii | `link` |
| 0x1400032C8 | .rdata | ascii | `ERR child` |
| 0x1400032D8 | .rdata | ascii | `ERR target` |
| 0x1400032E4 | .rdata | ascii | `drop` |
| 0x1400032F0 | .rdata | ascii | `drop %lld` |
| 0x140003300 | .rdata | ascii | `collect` |
| 0x140003308 | .rdata | ascii | `collect marked=%u freed=%u live=%u bytes=%llu` |
| 0x140003338 | .rdata | ascii | `stat` |
| 0x140003340 | .rdata | ascii | `stat live=%u bytes=%llu barriers=%llu` |
| 0x1400033C8 | .rdata | ascii | `@@` |
| 0x140003510 | .rdata | ascii | `85` |
| 0x14000352C | .rdata | ascii | `f$` |
| 0x140003808 | .rdata | ascii | `!!` |
| 0x14000386F | .rdata | ascii | `pP%` |
| 0x1400038A8 | .rdata | ascii | `P%` |
| 0x14000391C | .rdata | ascii | `(<` |
| 0x140003934 | .rdata | ascii | `@0` |
| 0x140003938 | .rdata | ascii | `8;` |
| 0x140003948 | .rdata | ascii | `\`1` |
| 0x14000394C | .rdata | ascii | `X:` |
| 0x140003960 | .rdata | ascii | `H:` |
| 0x140003970 | .rdata | ascii | `p0` |
| 0x140003994 | .rdata | ascii | `6?` |
| 0x1400039A8 | .rdata | ascii | `V?` |
| 0x1400039B0 | .rdata | ascii | `p;` |
| 0x140003A18 | .rdata | ascii | `6<` |
| 0x140003A20 | .rdata | ascii | `N<` |
| 0x140003A28 | .rdata | ascii | `d<` |
| 0x140003A70 | .rdata | ascii | `@>` |
| 0x140003A80 | .rdata | ascii | `*>` |
| 0x140003A90 | .rdata | ascii | `"=` |
| 0x140003AA0 | .rdata | ascii | `r=` |
| 0x140003AA8 | .rdata | ascii | `6=` |
| 0x140003B00 | .rdata | ascii | `P=` |
| 0x140003B18 | .rdata | ascii | `\`>` |
| 0x140003B20 | .rdata | ascii | `\|>` |
| 0x140003B50 | .rdata | ascii | `P>` |
| 0x140003B70 | .rdata | ascii | `x?` |
| 0x140003B82 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003B9C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003BB2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003BC8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003BE2 | .rdata | ascii | `InitializeSListHead` |
| 0x140003BF8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C16 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C28 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C38 | .rdata | ascii | `__C_specific_handler` |
| 0x140003C50 | .rdata | ascii | `__current_exception` |
| 0x140003C66 | .rdata | ascii | `__current_exception_context` |
| 0x140003C80 | .rdata | utf16 | `t>` |
| 0x140003C84 | .rdata | ascii | `memset` |
| 0x140003C8C | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003CA0 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003CB2 | .rdata | ascii | `realloc` |
| 0x140003CB8 | .rdata | utf16 | `cc` |
| 0x140003CBC | .rdata | ascii | `strtoll` |
| 0x140003CC6 | .rdata | ascii | `puts` |
| 0x140003CCE | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003CE8 | .rdata | ascii | `free` |
| 0x140003CF0 | .rdata | ascii | `fread` |
| 0x140003CF8 | .rdata | ascii | `malloc` |
| 0x140003D02 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D10 | .rdata | utf16 | `eB` |
| 0x140003D14 | .rdata | ascii | `_set_app_type` |
| 0x140003D24 | .rdata | ascii | `__setusermatherr` |
| 0x140003D38 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D52 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003D74 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003D92 | .rdata | utf16 | `t6` |
| 0x140003D96 | .rdata | ascii | `_initterm` |
| 0x140003D9E | .rdata | utf16 | `m7` |
| 0x140003DA2 | .rdata | ascii | `_initterm_e` |
| 0x140003DAC | .rdata | utf16 | `eU` |
| 0x140003DB0 | .rdata | ascii | `exit` |
| 0x140003DB8 | .rdata | ascii | `_exit` |
| 0x140003DBC | .rdata | utf16 | `tT` |
| 0x140003DC0 | .rdata | ascii | `_set_fmode` |
| 0x140003DCE | .rdata | ascii | `__p___argc` |
| 0x140003DDC | .rdata | ascii | `__p___argv` |
| 0x140003DEA | .rdata | ascii | `_cexit` |
| 0x140003DF4 | .rdata | ascii | `_c_exit` |
| 0x140003DFA | .rdata | utf16 | `t=` |
| 0x140003DFE | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E2C | .rdata | ascii | `_configthreadlocale` |
| 0x140003E42 | .rdata | ascii | `_set_new_mode` |
| 0x140003E52 | .rdata | ascii | `__p__commode` |
| 0x140003E62 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003E7E | .rdata | ascii | `_register_onexit_function` |
| 0x140003E9A | .rdata | ascii | `_crt_atexit` |
| 0x140003EA4 | .rdata | utf16 | `tg` |
| 0x140003EA8 | .rdata | ascii | `terminate` |
| 0x140003EB2 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003ED2 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003EF2 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F14 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003F36 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003F56 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003F7A | .rdata | ascii | `strlen` |
| 0x140003F82 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140003FA6 | .rdata | ascii | `memcpy` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  803b0000 00000000 9a3b0000 00000000
140003010  b03b0000 00000000 c63b0000 00000000
140003020  e03b0000 00000000 f63b0000 00000000
140003030  143c0000 00000000 00000000 00000000
140003040  363c0000 00000000 4e3c0000 00000000
140003050  643c0000 00000000 823c0000 00000000
140003060  a43f0000 00000000 00000000 00000000
140003070  ba3c0000 00000000 00000000 00000000
140003080  f63c0000 00000000 e63c0000 00000000
140003090  b03c0000 00000000 403e0000 00000000
1400030A0  00000000 00000000 2a3e0000 00000000
1400030B0  00000000 00000000 223d0000 00000000
1400030C0  00000000 00000000 723d0000 00000000
1400030D0  363d0000 00000000 a03d0000 00000000
1400030E0  ae3d0000 00000000 b63d0000 00000000
1400030F0  123d0000 00000000 003d0000 00000000
140003100  cc3d0000 00000000 da3d0000 00000000
140003110  943d0000 00000000 f23d0000 00000000
140003120  fc3d0000 00000000 503d0000 00000000
140003130  e83d0000 00000000 a63e0000 00000000
140003140  603e0000 00000000 7c3e0000 00000000
140003150  983e0000 00000000 00000000 00000000
140003160  be3d0000 00000000 ee3c0000 00000000
140003170  c43c0000 00000000 503e0000 00000000
140003180  cc3c0000 00000000 9e3c0000 00000000
140003190  00000000 00000000 783f0000 00000000
1400031A0  00000000 00000000 10210040 01000000
1400031B0  10210040 01000000 80260040 01000000
1400031C0  a0260040 01000000 a0260040 01000000
1400031D0  00000000 00000000 64260040 01000000
1400031E0  00000000 00000000 4c1c0040 01000000
1400031F0  00000000 00000000 00000000 00000000
140003200  841b0040 01000000 3c1c0040 01000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  ffffffff ffffffff ffffffff ffffffff
140003250  20000000 00000000 40000000 00000000
140003260  80000000 00000000 45525220 6d656d00
140003270  6e657700 00000000 45525220 636d6400
140003280  45525220 6f6f6d00 6e657720 256c6c64
140003290  2069643d 256c6c75 0a000000 73657400
1400032A0  45525220 736c6f74 00000000 67657400
1400032B0  67657420 256c6c64 2025750a 00000000
1400032C0  6c696e6b 00000000 45525220 6368696c
1400032D0  64000000 00000000 45525220 74617267
1400032E0  65740000 64726f70 00000000 00000000
1400032F0  64726f70 20256c6c 640a0000 00000000
140003300  636f6c6c 65637400 636f6c6c 65637420
140003310  6d61726b 65643d25 75206672 6565643d
140003320  2575206c 6976653d 25752062 79746573
140003330  3d256c6c 750a0000 73746174 00000000
140003340  73746174 206c6976 653d2575 20627974
140003350  65733d25 6c6c7520 62617272 69657273
140003360  3d256c6c 750a0000 00000000 00000000
140003370  40010000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 40400040 01000000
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
140003510  38350000 10000000 051e0000 1b1e0000
140003520  ab1f0000 f5230000 04240000 66240000
140003530  b6240000 0b250000 00100000 50150000
140003540  a6260000 36000000 00000000 00000000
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
1400037E0  00000000 00000000 011b0400 1b521770
1400037F0  16601530 011d0700 1d011002 08e006c0
140003800  04700330 02500000 21210600 21f40e02
140003810  17d40f02 08641902 70100000 0b110000
140003820  f4370000 21000000 70100000 0b110000
140003830  f4370000 21000600 00f40e02 00d40f02
140003840  00641902 70100000 0b110000 f4370000
140003850  01060200 06320230 01040100 04420000
140003860  090f0600 0f640900 0f340800 0f520b70
140003870  50250000 02000000 911c0000 961d0000
140003880  a6260000 961d0000 ca1d0000 dc1d0000
140003890  a6260000 961d0000 01060200 06320250
1400038A0  09040100 04220000 50250000 01000000
1400038B0  031f0000 8d1f0000 c4260000 8d1f0000
1400038C0  01020100 02500000 010d0400 0d340a00
1400038D0  0d520650 010a0400 0a340600 0a320670
1400038E0  01140800 14640700 14540600 14340500
1400038F0  14121070 00000000 01000000 00000000
140003900  01000000 00000000 01040100 04120000
140003910  d8390000 00000000 00000000 283c0000
140003920  00300000 183a0000 00000000 00000000
140003930  8c3c0000 40300000 383b0000 00000000
140003940  00000000 b23e0000 60310000 583a0000
140003950  00000000 00000000 d23e0000 80300000
140003960  483a0000 00000000 00000000 f23e0000
140003970  70300000 a03a0000 00000000 00000000
140003980  143f0000 c8300000 903a0000 00000000
140003990  00000000 363f0000 b8300000 803a0000
1400039A0  00000000 00000000 563f0000 a8300000
1400039B0  703b0000 00000000 00000000 823f0000
1400039C0  98310000 00000000 00000000 00000000
1400039D0  00000000 00000000 803b0000 00000000
1400039E0  9a3b0000 00000000 b03b0000 00000000
1400039F0  c63b0000 00000000 e03b0000 00000000
140003A00  f63b0000 00000000 143c0000 00000000
140003A10  00000000 00000000 363c0000 00000000
140003A20  4e3c0000 00000000 643c0000 00000000
140003A30  823c0000 00000000 a43f0000 00000000
140003A40  00000000 00000000 ba3c0000 00000000
140003A50  00000000 00000000 f63c0000 00000000
140003A60  e63c0000 00000000 b03c0000 00000000
140003A70  403e0000 00000000 00000000 00000000
140003A80  2a3e0000 00000000 00000000 00000000
140003A90  223d0000 00000000 00000000 00000000
140003AA0  723d0000 00000000 363d0000 00000000
140003AB0  a03d0000 00000000 ae3d0000 00000000
140003AC0  b63d0000 00000000 123d0000 00000000
140003AD0  003d0000 00000000 cc3d0000 00000000
140003AE0  da3d0000 00000000 943d0000 00000000
140003AF0  f23d0000 00000000 fc3d0000 00000000
140003B00  503d0000 00000000 e83d0000 00000000
140003B10  a63e0000 00000000 603e0000 00000000
140003B20  7c3e0000 00000000 983e0000 00000000
140003B30  00000000 00000000 be3d0000 00000000
140003B40  ee3c0000 00000000 c43c0000 00000000
140003B50  503e0000 00000000 cc3c0000 00000000
140003B60  9e3c0000 00000000 00000000 00000000
140003B70  783f0000 00000000 00000000 00000000
140003B80  80045175 65727950 6572666f 726d616e
140003B90  6365436f 756e7465 72004102 47657443
140003BA0  75727265 6e745072 6f636573 73496400
140003BB0  45024765 74437572 72656e74 54687265
140003BC0  61644964 00001903 47657453 79737465
140003BD0  6d54696d 65417346 696c6554 696d6500
140003BE0  9903496e 69746961 6c697a65 534c6973
140003BF0  74486561 6400b705 53657455 6e68616e
140003C00  646c6564 45786365 7074696f 6e46696c
140003C10  74657200 a4024765 744d6f64 756c6548
140003C20  616e646c 65570000 4b45524e 454c3332
140003C30  2e646c6c 00000800 5f5f435f 73706563
140003C40  69666963 5f68616e 646c6572 00001b00
140003C50  5f5f6375 7272656e 745f6578 63657074
140003C60  696f6e00 1c005f5f 63757272 656e745f
140003C70  65786365 7074696f 6e5f636f 6e746578
140003C80  74003e00 6d656d73 65740000 56435255
140003C90  4e54494d 45313430 2e646c6c 00000000
140003CA0  5f5f6163 72745f69 6f625f66 756e6300
140003CB0  1a007265 616c6c6f 63006300 73747274
140003CC0  6f6c6c00 93007075 74730000 03005f5f
140003CD0  73746469 6f5f636f 6d6d6f6e 5f766670
140003CE0  72696e74 66001800 66726565 00008300
140003CF0  66726561 64001900 6d616c6c 6f630000
140003D00  40005f73 65685f66 696c7465 725f6578
140003D10  65004200 5f736574 5f617070 5f747970
140003D20  65000900 5f5f7365 74757365 726d6174
140003D30  68657272 00001800 5f636f6e 66696775
140003D40  72655f6e 6172726f 775f6172 67760000
140003D50  33005f69 6e697469 616c697a 655f6e61
140003D60  72726f77 5f656e76 69726f6e 6d656e74
140003D70  00002800 5f676574 5f696e69 7469616c
140003D80  5f6e6172 726f775f 656e7669 726f6e6d
140003D90  656e7400 36005f69 6e697474 65726d00
140003DA0  37005f69 6e697474 65726d5f 65005500
140003DB0  65786974 00002300 5f657869 74005400
140003DC0  5f736574 5f666d6f 64650000 04005f5f
140003DD0  705f5f5f 61726763 00000500 5f5f705f
140003DE0  5f5f6172 67760000 16005f63 65786974
140003DF0  00001500 5f635f65 78697400 3d005f72
140003E00  65676973 7465725f 74687265 61645f6c
140003E10  6f63616c 5f657865 5f617465 7869745f
140003E20  63616c6c 6261636b 00000800 5f636f6e
140003E30  66696774 68726561 646c6f63 616c6500
140003E40  16005f73 65745f6e 65775f6d 6f646500
140003E50  01005f5f 705f5f63 6f6d6d6f 64650000
140003E60  34005f69 6e697469 616c697a 655f6f6e
140003E70  65786974 5f746162 6c650000 3c005f72
140003E80  65676973 7465725f 6f6e6578 69745f66
140003E90  756e6374 696f6e00 1e005f63 72745f61
140003EA0  74657869 74006700 7465726d 696e6174
140003EB0  65006170 692d6d73 2d77696e 2d637274
140003EC0  2d737464 696f2d6c 312d312d 302e646c
140003ED0  6c006170 692d6d73 2d77696e 2d637274
140003EE0  2d686561 702d6c31 2d312d30 2e646c6c
140003EF0  00006170 692d6d73 2d77696e 2d637274
140003F00  2d636f6e 76657274 2d6c312d 312d302e
140003F10  646c6c00 6170692d 6d732d77 696e2d63
140003F20  72742d72 756e7469 6d652d6c 312d312d
140003F30  302e646c 6c006170 692d6d73 2d77696e
140003F40  2d637274 2d6d6174 682d6c31 2d312d30
140003F50  2e646c6c 00006170 692d6d73 2d77696e
140003F60  2d637274 2d6c6f63 616c652d 6c312d31
140003F70  2d302e64 6c6c0000 8b007374 726c656e
140003F80  00006170 692d6d73 2d77696e 2d637274
140003F90  2d737472 696e672d 6c312d31 2d302e64
140003FA0  6c6c 00003c00 6d656d63 70790000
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
1400041B0  00000000 00000000 00000000 00000000
1400041C0  00000000 00000000 00000000 00000000
1400041D0  00000000 00000000 00000000 00000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400034A8 -> 1400031D8 "d&"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400013F5  setg al
1400013F8  inc eax
1400013FA  mov r8,qword ptr [0000000140012930h]
140001401  lea rcx,[0000000140003250h]
140001408  inc dword ptr [0000000140012938h]
14000140E  lea rbx,[0000000140004120h]
140001415  movzx eax,al
140001418  inc r8
14000141B  mov byte ptr [rdx+0Fh],al
14000141E  mov qword ptr [rdx],r8
140001421  mov qword ptr [0000000140012930h],r8
140001428  mov rax,qword ptr [rcx+rax*8]
14000142C  lea rcx,[0000000140003288h]
140001433  add qword ptr [0000000140012928h],rax
14000143A  movsxd rax,edi
14000143D  mov qword ptr [rbx+rax*8],rdx
140001441  mov rdx,rdi
140001444  call 0000000140001010

1400015D0  cmp rcx,rbx
1400015D3  je 0000000140001B37
1400015D9  cmp byte ptr [rcx],r14b
1400015DC  jne 0000000140001B37
1400015E2  cmp eax,0FFh
1400015E7  ja 0000000140001B1C
1400015ED  movsxd rcx,eax
1400015F0  lea rdx,[0000000140004120h]
1400015F7  mov r8,qword ptr [rdx+rcx*8]
1400015FB  test r8,r8
1400015FE  je 0000000140001B1C
140001604  mov r8d,dword ptr [r8+8]
140001608  lea rcx,[00000001400032B0h]
14000160F  mov rdx,rax
140001612  call 0000000140001010

140001840  cmp rcx,rbx
140001843  je 0000000140001B37
140001849  cmp byte ptr [rcx],r14b
14000184C  jne 0000000140001B37
140001852  cmp eax,0FFh
140001857  ja 0000000140001B1C
14000185D  movsxd rcx,eax
140001860  lea rbx,[0000000140004120h]
140001867  cmp qword ptr [rbx+rcx*8],r14
14000186B  je 0000000140001B1C
140001871  mov qword ptr [rbx+rcx*8],r14
140001875  mov rdx,rax
140001878  lea rcx,[00000001400032F0h]
14000187F  call 0000000140001010

140001A50  mov byte ptr [rcx+rbx+0Ch],0
140001A55  movzx eax,byte ptr [rcx+rbx+0Fh]
140001A5A  inc r11d
140001A5D  mov dword ptr [0000000140012938h],esi
140001A63  sub r14,qword ptr [r15+rax*8]
140001A67  mov qword ptr [0000000140012928h],r14
140001A6E  add rdx,4
140001A72  cmp rdx,200h
140001A79  jne 0000000140001972
140001A7F  xor r15d,r15d
140001A82  mov qword ptr [rsp+20h],r14
140001A87  mov r9d,esi
140001A8A  lea rcx,[0000000140003308h]
140001A91  mov r8d,r11d
140001A94  mov edx,r10d
140001A97  call 0000000140001010

140001A9E  xor ecx,ecx
140001AA0  lea r8,[0000000140003338h]
140001AA7  nop word ptr [rax+rax+0000000000000000h]
140001AB0  movzx eax,byte ptr [rdx+rcx]
140001AB4  inc rcx
140001AB7  cmp al,byte ptr [r8+rcx-1]
140001ABC  jne 0000000140001B37
140001ABE  cmp rcx,5
140001AC2  jne 0000000140001AB0
140001AC4  cmp rdi,1
140001AC8  jne 0000000140001B37
140001ACA  mov r9,qword ptr [0000000140012920h]
140001AD1  lea rcx,[0000000140003340h]
140001AD8  mov r8,r14
140001ADB  mov edx,esi
140001ADD  call 0000000140001010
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
 * variant: B3
 * binary_sha256: e704686cf9dc4956424a52e3f8eefbf911e08deff4f3d6b7072d1c1af7404cda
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

// ---- 0x140001070 main (size=2836) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // rdi
  __int64 v5; // r14
  unsigned __int64 v6; // r12
  char *v7; // rax
  FILE *v8; // rax
  size_t v9; // rax
  int v10; // r15d
  unsigned __int64 v11; // r13
  int v12; // esi
  char *v13; // rcx
  char *v14; // rdx
  unsigned __int64 v15; // rdi
  const char *v16; // rbx
  char *v17; // rax
  size_t v19; // rax
  char v20; // al
  __int64 v21; // rcx
  char v22; // al
  char *v23; // rbx
  __int64 v24; // rdi
  char *v25; // rbx
  unsigned int v26; // eax
  int v27; // r8d
  unsigned int v28; // ecx
  unsigned __int8 v29; // al
  char *v30; // rdx
  __int64 v31; // r8
  __int64 v32; // rcx
  char v33; // al
  char *v34; // rbx
  unsigned int v35; // edi
  char *v36; // rbx
  unsigned __int64 v37; // rdx
  __int64 v38; // rcx
  __int64 v39; // rcx
  char v40; // al
  char *v41; // rbx
  __int64 v42; // rax
  __int64 v43; // r8
  __int64 v44; // rcx
  char v45; // al
  char *v46; // rbx
  unsigned int v47; // esi
  char *v48; // rbx
  int v49; // edi
  char *v50; // rbx
  unsigned int v51; // r8d
  __int64 v52; // rdx
  __int64 v53; // r8
  __int64 v54; // rcx
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  __int64 v58; // rax
  __int64 v59; // rcx
  char v60; // al
  __int64 v61; // r8
  int v62; // r10d
  int v63; // r11d
  __int64 j; // rdx
  __int64 v65; // rcx
  __int64 v66; // rcx
  int v67; // edx
  __int64 v68; // r9
  __int64 v69; // rcx
  __int64 k; // rdx
  __int64 v71; // rax
  __int64 v72; // rax
  __int64 v73; // rcx
  __int64 v74; // rax
  __int64 v75; // rcx
  __int64 v76; // rax
  __int64 v77; // rcx
  __int64 v78; // rax
  __int64 v79; // rcx
  char v80; // al
  const char *v81; // rcx
  __int64 v82; // [rsp+30h] [rbp-D0h]
  char *String; // [rsp+38h] [rbp-C8h]
  char *v84; // [rsp+40h] [rbp-C0h]
  char *v85; // [rsp+48h] [rbp-B8h]
  _QWORD v86[512]; // [rsp+70h] [rbp-90h]
  char *i; // [rsp+10B0h] [rbp+FB0h]
  char *v88; // [rsp+10B8h] [rbp+FB8h]
  char *EndPtr; // [rsp+10C0h] [rbp+FC0h] BYREF

  v3 = 4096;
  v88 = (char *)malloc(0x1000u);
  v4 = v88;
  if ( v88 != nullptr )
  {
    v5 = 0;
    v6 = 0;
    do
    {
      if ( v6 == v3 )
      {
        v3 *= 2LL;
        v7 = (char *)realloc(v4, v3);
        if ( v7 == nullptr )
        {
          free(v4);
          goto LABEL_15;
        }
        v4 = v7;
        v88 = v7;
      }
      v8 = _acrt_iob_func(0);
      v9 = fread(&v4[v6], 1u, v3 - v6, v8);
      v6 += v9;
    }
    while ( v9 != 0 );
    if ( v4 == nullptr )
      goto LABEL_15;
    v10 = 0;
    v11 = 0;
    memset(byte_140004920, 0, sizeof(byte_140004920));
    memset(qword_140004120, 0, sizeof(qword_140004120));
    v12 = 0;
    qword_140012928 = 0;
    dword_140012938 = 0;
    qword_140012920 = 0;
    qword_140012930 = 0;
    if ( v6 != 0 )
    {
      v13 = v88;
      v14 = v88;
      for ( i = v88; ; v14 = i )
      {
        v15 = 0;
        v16 = &v14[v11];
        if ( v11 < v6 )
        {
          while ( 1 )
          {
            v17 = &v13[v11++];
            if ( *v17 == 10 )
              break;
            if ( v11 >= v6 )
              goto LABEL_17;
          }
          *v17 = 0;
          i = v14;
          v88 = v13;
        }
LABEL_17:
        v19 = strlen(v16);
        if ( v19 != 0 && v16[v19 - 1] == 13 )
          v16[v19 - 1] = 0;
        if ( *v16 != 0 )
        {
          do
          {
            if ( v15 >= 8 )
              break;
            while ( 1 )
            {
              v20 = *v16;
              if ( *v16 != 32 && v20 != 9 )
                break;
              ++v16;
            }
            if ( v20 == 0 )
              break;
            *(&v82 + v15++) = (__int64)v16;
            do
            {
              if ( v20 == 32 )
                break;
              if ( v20 == 9 )
                break;
              v20 = *++v16;
            }
            while ( v20 != 0 );
            if ( *v16 == 0 )
              break;
            *v16++ = 0;
          }
          while ( *v16 != 0 );
          if ( v15 != 0 )
            break;
        }
LABEL_169:
        if ( v11 >= v6 )
          goto LABEL_177;
        v13 = v88;
      }
      v21 = 0;
      do
      {
        v22 = *(_BYTE *)(v82 + v21++);
        if ( v22 != aNew[v21 - 1] )
        {
          v32 = 0;
          do
          {
            v33 = *(_BYTE *)(v82 + v32++);
            if ( v33 != aSet[v32 - 1] )
            {
              v39 = 0;
              do
              {
                v40 = *(_BYTE *)(v82 + v39++);
                if ( v40 != aGet[v39 - 1] )
                {
                  v44 = 0;
                  do
                  {
                    v45 = *(_BYTE *)(v82 + v44++);
                    if ( v45 != aLink[v44 - 1] )
                    {
                      v55 = 0;
                      do
                      {
                        v56 = *(_BYTE *)(v82 + v55++);
                        if ( v56 != aDrop[v55 - 1] )
                        {
                          v59 = 0;
                          do
                          {
                            v60 = *(_BYTE *)(v82 + v59++);
                            if ( v60 != aCollect[v59 - 1] )
                            {
                              v79 = 0;
                              while ( 1 )
                              {
                                v80 = *(_BYTE *)(v82 + v79++);
                                if ( v80 != aStat[v79 - 1] )
                                  goto LABEL_175;
                                if ( v79 == 5 )
                                {
                                  if ( v15 != 1 )
                                    goto LABEL_175;
                                  sub_140001010("stat live=%u bytes=%llu barriers=%llu\n", v12, v5, qword_140012920);
                                  goto LABEL_168;
                                }
                              }
                            }
                          }
                          while ( v59 != 8 );
                          if ( v15 != 1 )
                            goto LABEL_175;
                          v61 = 0;
                          v62 = 0;
                          v63 = 0;
                          for ( j = 0; j != 256; j += 2 )
                          {
                            v65 = qword_140004120[j];
                            if ( v65 != 0 && *(_BYTE *)(v65 + 13) == 0 )
                            {
                              v86[v61] = v65;
                              v61 = (unsigned int)(v61 + 1);
                              ++v62;
                              *(_BYTE *)(v65 + 13) = 1;
                            }
                            v66 = qword_140004120[j + 1];
                            if ( v66 != 0 && *(_BYTE *)(v66 + 13) == 0 )
                            {
                              v86[v61] = v66;
                              v61 = (unsigned int)(v61 + 1);
                              ++v62;
                              *(_BYTE *)(v66 + 13) = 1;
                            }
                          }
                          while ( (_DWORD)v61 != 0 )
                          {
                            v61 = (unsigned int)(v61 - 1);
                            v67 = 0;
                            v68 = v86[v61];
                            if ( *(_BYTE *)(v68 + 14) != 0 )
                            {
                              do
                              {
                                v69 = *(_QWORD *)(v68 + 8LL * v67 + 16);
                                if ( v69 != 0 && *(_BYTE *)(v69 + 13) == 0 )
                                {
                                  v86[v61] = v69;
                                  v61 = (unsigned int)(v61 + 1);
                                  ++v62;
                                  *(_BYTE *)(v69 + 13) = 1;
                                }
                                ++v67;
                              }
                              while ( v67 < *(unsigned __int8 *)(v68 + 14) );
                            }
                          }
                          for ( k = 0; k != 512; k += 4 )
                          {
                            v71 = 112 * k;
                            if ( byte_140004920[112 * k + 12] != 0 )
                            {
                              if ( byte_140004920[v71 + 13] != 0 )
                              {
                                byte_140004920[v71 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v71 + 12] = 0;
                                v72 = byte_140004920[v71 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v72];
                                qword_140012928 = v5;
                              }
                            }
                            v73 = 112 * (k + 1);
                            if ( byte_140004920[v73 + 12] != 0 )
                            {
                              if ( byte_140004920[v73 + 13] != 0 )
                              {
                                byte_140004920[v73 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v73 + 12] = 0;
                                v74 = byte_140004920[v73 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v74];
                                qword_140012928 = v5;
                              }
                            }
                            v75 = 112 * (k + 2);
                            if ( byte_140004920[v75 + 12] != 0 )
                            {
                              if ( byte_140004920[v75 + 13] != 0 )
                              {
                                byte_140004920[v75 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v75 + 12] = 0;
                                v76 = byte_140004920[v75 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v76];
                                qword_140012928 = v5;
                              }
                            }
                            v77 = 112 * (k + 3);
                            if ( byte_140004920[v77 + 12] != 0 )
                            {
                              if ( byte_140004920[v77 + 13] != 0 )
                              {
                                byte_140004920[v77 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v77 + 12] = 0;
                                v78 = byte_140004920[v77 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v78];
                                qword_140012928 = v5;
                              }
                            }
                          }
                          v10 = 0;
                          sub_140001010("collect marked=%u freed=%u live=%u bytes=%llu\n", v62, v63, v12, v5);
                          goto LABEL_168;
                        }
                      }
                      while ( v55 != 5 );
                      if ( v15 != 2 )
                        goto LABEL_175;
                      v57 = String;
                      EndPtr = nullptr;
                      if ( String == nullptr )
                        goto LABEL_175;
                      if ( *String == 0 )
                        goto LABEL_175;
                      v58 = strtoll(String, &EndPtr, 10);
                      if ( EndPtr == v57 || *EndPtr != 0 )
                        goto LABEL_175;
                      if ( (unsigned int)v58 <= 0xFF && qword_140004120[(int)v58] != 0 )
                      {
                        qword_140004120[(int)v58] = 0;
                        sub_140001010("drop %lld\n", v58);
                        goto LABEL_168;
                      }
                      goto LABEL_172;
                    }
                  }
                  while ( v44 != 5 );
                  if ( v15 != 4 )
                    goto LABEL_175;
                  v46 = String;
                  EndPtr = nullptr;
                  if ( String == nullptr )
                    goto LABEL_175;
                  if ( *String == 0 )
                    goto LABEL_175;
                  v47 = strtoll(String, &EndPtr, 10);
                  if ( EndPtr == v46 )
                    goto LABEL_175;
                  if ( *EndPtr != 0 )
                    goto LABEL_175;
                  v48 = v84;
                  EndPtr = nullptr;
                  if ( v84 == nullptr )
                    goto LABEL_175;
                  if ( *v84 == 0 )
                    goto LABEL_175;
                  v49 = strtoll(v84, &EndPtr, 10);
                  if ( EndPtr == v48 )
                    goto LABEL_175;
                  if ( *EndPtr != 0 )
                    goto LABEL_175;
                  v50 = v85;
                  EndPtr = nullptr;
                  if ( v85 == nullptr )
                    goto LABEL_175;
                  if ( *v85 == 0 )
                    goto LABEL_175;
                  v51 = strtoll(v85, &EndPtr, 10);
                  if ( EndPtr == v50 || *EndPtr != 0 )
                    goto LABEL_175;
                  if ( v47 > 0xFF )
                    goto LABEL_172;
                  v52 = qword_140004120[v47];
                  if ( v52 == 0 )
                    goto LABEL_172;
                  if ( v49 < 0 || v49 >= *(unsigned __int8 *)(v52 + 14) )
                  {
                    v81 = "ERR child";
                  }
                  else
                  {
                    if ( v51 == -1 )
                    {
                      v53 = qword_140012920 + 1;
                      v54 = 0;
LABEL_113:
                      *(_QWORD *)(8LL * v49 + v52 + 16) = v54;
                      qword_140012920 = v53;
                      goto LABEL_168;
                    }
                    if ( v51 <= 0xFF )
                    {
                      v54 = qword_140004120[v51];
                      if ( v54 != 0 )
                      {
                        v53 = qword_140012920 + 1;
                        goto LABEL_113;
                      }
                    }
                    v81 = "ERR target";
                  }
                  goto LABEL_176;
                }
              }
              while ( v39 != 4 );
              if ( v15 != 2 )
                goto LABEL_175;
              v41 = String;
              EndPtr = nullptr;
              if ( String == nullptr )
                goto LABEL_175;
              if ( *String == 0 )
                goto LABEL_175;
              v42 = strtoll(String, &EndPtr, 10);
              if ( EndPtr == v41 || *EndPtr != 0 )
                goto LABEL_175;
              if ( (unsigned int)v42 <= 0xFF )
              {
                v43 = qword_140004120[(int)v42];
                if ( v43 != 0 )
                {
                  sub_140001010("get %lld %u\n", v42, *(_DWORD *)(v43 + 8));
                  goto LABEL_168;
                }
              }
LABEL_172:
              v81 = "ERR slot";
              goto LABEL_176;
            }
          }
          while ( v32 != 4 );
          if ( v15 == 3 )
          {
            v34 = String;
            EndPtr = nullptr;
            if ( String != nullptr && *String != 0 )
            {
              v35 = strtoll(String, &EndPtr, 10);
              if ( EndPtr != v34 && *EndPtr == 0 )
              {
                v36 = v84;
                EndPtr = nullptr;
                if ( v84 != nullptr && *v84 != 0 )
                {
                  v37 = strtoll(v84, &EndPtr, 10);
                  if ( EndPtr != v36 && *EndPtr == 0 && v37 <= 0xFFFFFFFF )
                  {
                    if ( v35 <= 0xFF )
                    {
                      v38 = qword_140004120[v35];
                      if ( v38 != 0 )
                      {
                        *(_DWORD *)(v38 + 8) = v37;
                        goto LABEL_168;
                      }
                    }
                    goto LABEL_172;
                  }
                }
              }
            }
          }
          goto LABEL_175;
        }
      }
      while ( v21 != 4 );
      if ( v15 == 3 )
      {
        v23 = String;
        EndPtr = nullptr;
        if ( String != nullptr && *String != 0 )
        {
          v24 = strtoll(String, &EndPtr, 10);
          if ( EndPtr != v23 && *EndPtr == 0 )
          {
            v25 = v84;
            EndPtr = nullptr;
            if ( v84 != nullptr && *v84 != 0 )
            {
              v26 = strtoll(v84, &EndPtr, 10);
              v27 = v26;
              if ( EndPtr != v25 && *EndPtr == 0 && (unsigned int)v24 <= 0xFF && v26 <= 0xC )
              {
                v28 = 0;
                while ( byte_140004920[112 * v28 + 12] != 0 )
                {
                  if ( byte_140004920[112 * v28 + 124] == 0 )
                  {
                    ++v28;
LABEL_57:
                    if ( v28 == 512 )
                    {
                      puts("ERR oom");
                      v10 = 5;
                      goto LABEL_177;
                    }
                    break;
                  }
                  if ( byte_140004920[112 * v28 + 236] == 0 )
                  {
                    v28 += 2;
                    goto LABEL_57;
                  }
                  if ( byte_140004920[112 * v28 + 348] == 0 )
                  {
                    v28 += 3;
                    goto LABEL_57;
                  }
                  v28 += 4;
                  if ( (int)v28 >= 512 )
                    goto LABEL_57;
                }
                v29 = 0;
                v30 = (char *)&byte_140004920[112 * v28];
                *(_OWORD *)v30 = 0;
                *((_OWORD *)v30 + 1) = 0;
                *((_OWORD *)v30 + 2) = 0;
                *((_OWORD *)v30 + 3) = 0;
                *((_OWORD *)v30 + 4) = 0;
                *((_OWORD *)v30 + 5) = 0;
                *((_OWORD *)v30 + 6) = 0;
                v30[12] = 1;
                v30[14] = v27;
                if ( v27 > 2 )
                  v29 = (v27 > 6) + 1;
                ++dword_140012938;
                v31 = qword_140012930 + 1;
                v30[15] = v29;
                *(_QWORD *)v30 = v31;
                qword_140012930 = v31;
                qword_140012928 += qword_140003250[v29];
                qword_140004120[(int)v24] = v30;
                sub_140001010("new %lld id=%llu\n", v24, v31);
LABEL_168:
                v12 = dword_140012938;
                v5 = qword_140012928;
                goto LABEL_169;
              }
            }
          }
        }
      }
LABEL_175:
      v81 = "ERR cmd";
LABEL_176:
      puts(v81);
      v10 = 2;
LABEL_177:
      v4 = i;
    }
    free(v4);
    return v10;
  }
  else
  {
LABEL_15:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140002110 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002158 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002680 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400026A0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
