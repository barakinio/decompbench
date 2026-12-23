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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140012950;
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

// ---- 0x140001070 FUN_140001070 (size=2836) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

undefined8 FUN_140001070(void)

{
  char *pcVar1;
  char cVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  void *pvVar6;
  FILE *_File;
  size_t sVar7;
  undefined8 uVar8;
  uint uVar9;
  longlong lVar10;
  longlong lVar11;
  longlong *plVar12;
  size_t sVar13;
  char *pcVar14;
  FILE *pFVar15;
  void *_Memory;
  ulonglong uVar16;
  undefined8 uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  size_t sVar20;
  ulonglong uVar21;
  size_t sVar22;
  void *local_res10;
  char *local_res18;
  longlong local_1078;
  char *local_1070;
  char *local_1068;
  char *local_1060;
  longlong alStack_1038 [512];
  
  sVar13 = 0x1000;
  local_res10 = malloc(0x1000);
  if (local_res10 != (void *)0x0) {
    sVar22 = 0;
    _Memory = local_res10;
    sVar20 = sVar22;
    do {
      pvVar6 = _Memory;
      if (sVar20 == sVar13) {
        sVar13 = sVar13 * 2;
        pvVar6 = realloc(_Memory,sVar13);
        local_res10 = pvVar6;
        if (pvVar6 == (void *)0x0) {
          free(_Memory);
          goto LAB_1400011bc;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)((longlong)pvVar6 + sVar20),1,sVar13 - sVar20,_File);
      sVar20 = sVar20 + sVar7;
      _Memory = pvVar6;
    } while (sVar7 != 0);
    if (pvVar6 != (void *)0x0) {
      uVar8 = 0;
      uVar21 = 0;
      memset(&DAT_140004920,0,0xe000);
      memset(&DAT_140004120,0,0x800);
      pFVar15 = (FILE *)0x0;
      DAT_140012928 = 0;
      DAT_140012938 = 0;
      DAT_140012920 = (FILE *)0x0;
      DAT_140012930 = 0;
      if (sVar20 == 0) {
LAB_140001b51:
        free(pvVar6);
        return uVar8;
      }
LAB_140001190:
      uVar16 = 0;
      pcVar14 = (char *)((longlong)local_res10 + uVar21);
      do {
        if (sVar20 <= uVar21) goto LAB_1400011ee;
        pcVar1 = (char *)((longlong)local_res10 + uVar21);
        uVar21 = uVar21 + 1;
      } while (*pcVar1 != '\n');
      *pcVar1 = '\0';
LAB_1400011ee:
      sVar13 = strlen(pcVar14);
      if ((sVar13 != 0) && (pcVar14[sVar13 - 1] == '\r')) {
        pcVar14[sVar13 - 1] = '\0';
      }
      pvVar6 = local_res10;
      if (*pcVar14 == '\0') goto LAB_140001aef;
      do {
        if (7 < uVar16) break;
        for (; (cVar2 = *pcVar14, cVar2 == ' ' || (cVar2 == '\t')); pcVar14 = pcVar14 + 1) {
        }
        if (cVar2 == '\0') break;
        (&local_1078)[uVar16] = (longlong)pcVar14;
        uVar16 = uVar16 + 1;
        do {
          if ((cVar2 == ' ') || (cVar2 == '\t')) break;
          cVar2 = pcVar14[1];
          pcVar14 = pcVar14 + 1;
        } while (cVar2 != '\0');
        if (*pcVar14 == '\0') break;
        *pcVar14 = '\0';
        pcVar14 = pcVar14 + 1;
      } while (*pcVar14 != '\0');
      pcVar14 = local_1070;
      if (uVar16 == 0) goto LAB_140001aef;
      lVar11 = 0;
      do {
        lVar10 = lVar11 + 1;
        if (*(char *)(local_1078 + lVar11) != (&DAT_140003270)[lVar11]) {
          lVar11 = 0;
          goto LAB_140001460;
        }
        lVar11 = lVar10;
      } while (lVar10 != 4);
      if (uVar16 != 3) goto LAB_140001b37;
      uVar16 = 0;
      local_res18 = (char *)0x0;
      if (((((local_1070 == (char *)0x0) || (*local_1070 == '\0')) ||
           (uVar8 = strtoll(local_1070,&local_res18,10), pcVar1 = local_1068, local_res18 == pcVar14
           )) || ((*local_res18 != '\0' || (local_res18 = (char *)0x0, local_1068 == (char *)0x0))))
         || ((((*local_1068 == '\0' ||
               ((uVar4 = strtoll(local_1068,&local_res18,10), local_res18 == pcVar1 ||
                (*local_res18 != '\0')))) || (0xff < (uint)uVar8)) || (0xc < uVar4))))
      goto LAB_140001b37;
      do {
        uVar9 = (uint)uVar16;
        if ((&DAT_14000492c)[uVar16 * 0x70] == '\0') goto LAB_1400013b9;
        if ((&DAT_14000499c)[uVar16 * 0x70] == '\0') {
          uVar9 = uVar9 + 1;
          break;
        }
        if ((&DAT_140004a0c)[uVar16 * 0x70] == '\0') {
          uVar9 = uVar9 + 2;
          break;
        }
        if ((&DAT_140004a7c)[uVar16 * 0x70] == '\0') {
          uVar9 = uVar9 + 3;
          break;
        }
        uVar9 = uVar9 + 4;
        uVar16 = (ulonglong)uVar9;
      } while ((int)uVar9 < 0x200);
      if (uVar9 != 0x200) {
LAB_1400013b9:
        lVar11 = (longlong)(int)uVar9 * 0x70;
        bVar3 = 0;
        plVar12 = (longlong *)(&DAT_140004920 + lVar11);
        *plVar12 = 0;
        *(undefined8 *)(lVar11 + 0x140004928) = 0;
        *(undefined8 *)(&DAT_140004930 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004938) = 0;
        *(undefined8 *)(&DAT_140004940 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004948) = 0;
        *(undefined8 *)(&DAT_140004950 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004958) = 0;
        *(undefined8 *)(&DAT_140004960 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004968) = 0;
        *(undefined8 *)(&DAT_140004970 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004978) = 0;
        *(undefined8 *)(&DAT_140004980 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004988) = 0;
        (&DAT_14000492c)[lVar11] = 1;
        (&DAT_14000492e)[lVar11] = (char)uVar4;
        if (2 < (int)uVar4) {
          bVar3 = (6 < (int)uVar4) + 1;
        }
        DAT_140012938 = DAT_140012938 + 1;
        lVar10 = DAT_140012930 + 1;
        (&DAT_14000492f)[lVar11] = bVar3;
        *plVar12 = lVar10;
        DAT_140012928 = DAT_140012928 + (&DAT_140003250)[bVar3];
        DAT_140012930 = lVar10;
        (&DAT_140004120)[(int)(uint)uVar8] = plVar12;
        FUN_140001010("new %lld id=%llu\n",uVar8,lVar10,_File);
        goto LAB_140001ae2;
      }
      puts("ERR oom");
      uVar8 = 5;
      goto LAB_140001b51;
    }
  }
LAB_1400011bc:
  puts("ERR mem");
  return 3;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001460:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_14000329c)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001570;
    }
  }
  if ((((uVar16 == 3) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
      ((*local_1070 != '\0' &&
       (((uVar4 = strtoll(local_1070,&local_res18,10), pcVar1 = local_1068, local_res18 != pcVar14
         && (*local_res18 == '\0')) && (local_res18 = (char *)0x0, local_1068 != (char *)0x0))))))
     && (((*local_1068 != '\0' &&
          (uVar16 = strtoll(local_1068,&local_res18,10), local_res18 != pcVar1)) &&
         ((*local_res18 == '\0' && (uVar16 < 0x100000000)))))) {
    if ((uVar4 < 0x100) && ((&DAT_140004120)[(int)uVar4] != 0)) {
      *(int *)((&DAT_140004120)[(int)uVar4] + 8) = (int)uVar16;
      goto LAB_140001ae2;
    }
    goto LAB_140001b1c;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001570:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032ac)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001630;
    }
  }
  if ((((uVar16 == 2) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
      (*local_1070 != '\0')) &&
     ((uVar8 = strtoll(local_1070,&local_res18,10), local_res18 != pcVar14 && (*local_res18 == '\0')
      ))) {
    if (((uint)uVar8 < 0x100) && ((&DAT_140004120)[(int)(uint)uVar8] != 0)) {
      FUN_140001010("get %lld %u\n",uVar8,
                    (ulonglong)*(uint *)((&DAT_140004120)[(int)(uint)uVar8] + 8),_File);
      goto LAB_140001ae2;
    }
    goto LAB_140001b1c;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001630:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032c0)[lVar11]) {
      lVar11 = 0;
      goto LAB_1400017e0;
    }
  }
  if (((((uVar16 == 4) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
       ((*local_1070 != '\0' &&
        ((((uVar4 = strtoll(local_1070,&local_res18,10), pcVar1 = local_1068, local_res18 != pcVar14
           && (*local_res18 == '\0')) && (local_res18 = (char *)0x0, local_1068 != (char *)0x0)) &&
         ((*local_1068 != '\0' &&
          (iVar5 = strtoll(local_1068,&local_res18,10), pcVar14 = local_1060, local_res18 != pcVar1)
          ))))))) &&
      ((*local_res18 == '\0' &&
       ((local_res18 = (char *)0x0, local_1060 != (char *)0x0 && (*local_1060 != '\0')))))) &&
     ((uVar9 = strtoll(local_1060,&local_res18,10), local_res18 != pcVar14 && (*local_res18 == '\0')
      ))) {
    if ((uVar4 < 0x100) && (lVar11 = (&DAT_140004120)[(int)uVar4], lVar11 != 0)) {
      if ((-1 < iVar5) && (iVar5 < (int)(uint)*(byte *)(lVar11 + 0xe))) {
        if (uVar9 == 0xffffffff) {
          lVar10 = 0;
        }
        else if ((0xff < uVar9) || (lVar10 = (&DAT_140004120)[(int)uVar9], lVar10 == 0)) {
          pcVar14 = "ERR target";
          goto LAB_140001b3e;
        }
        DAT_140012920 = (FILE *)((longlong)&DAT_140012920->_ptr + 1);
        *(longlong *)((longlong)iVar5 * 8 + 0x10 + lVar11) = lVar10;
        _File = (FILE *)0x8;
        goto LAB_140001ae2;
      }
      pcVar14 = "ERR child";
      goto LAB_140001b3e;
    }
LAB_140001b1c:
    pcVar14 = "ERR slot";
    goto LAB_140001b3e;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_1400017e0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032e4)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001892;
    }
  }
  if (((uVar16 == 2) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
     (*local_1070 != '\0')) {
    uVar17 = 10;
    uVar8 = strtoll(local_1070,&local_res18);
    if ((local_res18 != pcVar14) && (*local_res18 == '\0')) {
      uVar4 = (uint)uVar8;
      if ((uVar4 < 0x100) && ((&DAT_140004120)[(int)uVar4] != 0)) {
        (&DAT_140004120)[(int)uVar4] = 0;
        FUN_140001010("drop %lld\n",uVar8,uVar17,_File);
        goto LAB_140001ae2;
      }
      goto LAB_140001b1c;
    }
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 8) {
LAB_140001892:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != "collect"[lVar11]) {
      lVar11 = 0;
      goto LAB_140001ab0;
    }
  }
  if (uVar16 == 1) {
    uVar16 = 0;
    uVar18 = 0;
    uVar19 = 0;
    lVar11 = 0;
    do {
      lVar10 = (&DAT_140004120)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar10 = (&DAT_140004128)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar11 = lVar11 + 2;
    } while (lVar11 != 0x100);
    iVar5 = (int)uVar16;
    while (iVar5 != 0) {
      uVar16 = (ulonglong)((int)uVar16 - 1);
      iVar5 = 0;
      lVar11 = alStack_1038[uVar16];
      if (*(char *)(lVar11 + 0xe) != '\0') {
        do {
          lVar10 = *(longlong *)(lVar11 + 0x10 + (longlong)iVar5 * 8);
          if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
            alStack_1038[uVar16] = lVar10;
            uVar16 = (ulonglong)((int)uVar16 + 1);
            uVar18 = (ulonglong)((int)uVar18 + 1);
            *(undefined1 *)(lVar10 + 0xd) = 1;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < (int)(uint)*(byte *)(lVar11 + 0xe));
      }
      iVar5 = (int)uVar16;
    }
    lVar11 = 0;
    do {
      lVar10 = lVar11 * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 1) * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 2) * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 3) * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar11 = lVar11 + 4;
    } while (lVar11 != 0x200);
    FUN_140001010("collect marked=%u freed=%u live=%u bytes=%llu\n",uVar18,uVar19,pFVar15);
    _File = pFVar15;
    goto LAB_140001ae2;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001ab0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_140003338)[lVar11]) goto LAB_140001b37;
  }
  if (uVar16 == 1) {
    _File = DAT_140012920;
    FUN_140001010("stat live=%u bytes=%llu barriers=%llu\n",pFVar15,sVar22,DAT_140012920);
LAB_140001ae2:
    pFVar15 = (FILE *)(ulonglong)DAT_140012938;
    sVar22 = DAT_140012928;
LAB_140001aef:
    uVar8 = 0;
    if (sVar20 <= uVar21) goto LAB_140001b51;
    goto LAB_140001190;
  }
LAB_140001b37:
  pcVar14 = "ERR cmd";
LAB_140001b3e:
  puts(pcVar14);
  uVar8 = 2;
  goto LAB_140001b51;
}

// ---- 0x140001B84 FUN_140001b84 (size=182) ----

void FUN_140001b84(void)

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
  uVar5 = FUN_1400020f4();
  _set_fmode((int)uVar5);
  uVar5 = FUN_1400020e8();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002224();
    atexit(FUN_140002260);
    uVar7 = FUN_1400020ec();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400020fc();
      bVar2 = FUN_140002138();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_1400020e8);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_1400020e8();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_14000210c();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400020e8();
      uVar5 = thunk_FUN_1400020e8();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002154(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001C3C FUN_140001c3c (size=16) ----

undefined8 FUN_140001c3c(void)

{
  FUN_14000211c();
  return 0;
}

// ---- 0x140001C4C FUN_140001c4c (size=25) ----

void FUN_140001c4c(void)

{
  ulonglong uVar1;
  
  FUN_1400021b8();
  uVar1 = FUN_1400020e8();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001C68 FUN_140001c68 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001c68(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  ulonglong uVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140001e34(1);
  if ((char)uVar4 == '\0') {
    FUN_140002154(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_1400040a0 != 1) {
      if (DAT_1400040a0 == 0) {
        DAT_1400040a0 = 1;
        iVar3 = _initterm_e(&DAT_1400031f8,&DAT_140003210);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e0,&DAT_1400031f0);
        DAT_1400040a0 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_140002144();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001efc((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_14000214c();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001efc((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar8 = (ulonglong)*puVar7;
      uVar6 = FUN_140001070();
      iVar3 = (int)uVar6;
      bVar2 = FUN_140002164();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar8 >> 8),1),'\0');
        return uVar6 & 0xffffffff;
      }
      goto LAB_140001dd4;
    }
  }
  FUN_140002154(7);
LAB_140001dd4:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001DE4 entry (size=18) ----

void entry(void)

{
  FUN_140002038();
  FUN_140001c68();
  return;
}

// ---- 0x140001DF8 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001e26:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400040a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400040a8;
        pvVar1 = DAT_1400040a8;
      }
      DAT_1400040a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001e26;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001E34 FUN_140001e34 (size=58) ----

longlong FUN_140001e34(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400040b0 = 1;
  }
  FUN_14000229c();
  cVar1 = FUN_14000210c();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_14000210c();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_14000210c();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001E70 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400040b1 == '\0') {
    if (1 < param_1) {
      FUN_140002154(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400040b8 = 0xffffffffffffffff;
      uRam00000001400040c0 = 0xffffffffffffffff;
      _DAT_1400040c8 = 0xffffffffffffffff;
      _DAT_1400040d0 = 0xffffffffffffffff;
      uRam00000001400040d8 = 0xffffffffffffffff;
      _DAT_1400040e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400040b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400040d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400040b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140001EFC FUN_140001efc (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001f89) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140001efc(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001f72;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001f72:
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

// ---- 0x140001F94 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400040a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140001FB8 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400040b0 == '\0') || (param_2 == '\0')) {
    FUN_14000210c();
    FUN_14000210c();
  }
  return 1;
}

// ---- 0x140001FE4 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400040b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400040b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002020 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002038 FUN_140002038 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002038(void)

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

// ---- 0x1400020E8 FUN_1400020e8 (size=3) ----

undefined8 FUN_1400020e8(void)

{
  return 0;
}

// ---- 0x1400020EC FUN_1400020ec (size=6) ----

undefined8 FUN_1400020ec(void)

{
  return 1;
}

// ---- 0x1400020F4 FUN_1400020f4 (size=6) ----

undefined8 FUN_1400020f4(void)

{
  return 0x4000;
}

// ---- 0x1400020FC FUN_1400020fc (size=14) ----

void FUN_1400020fc(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002103. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040f0);
  return;
}

// ---- 0x14000210C FUN_14000210c (size=3) ----

undefined1 FUN_14000210c(void)

{
  return 1;
}

// ---- 0x140002110 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002114 FUN_140002114 (size=8) ----

undefined * FUN_140002114(void)

{
  return &DAT_140004100;
}

// ---- 0x14000211C FUN_14000211c (size=27) ----

void FUN_14000211c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002114();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002138 FUN_140002138 (size=12) ----

bool FUN_140002138(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x140002144 FUN_140002144 (size=8) ----

undefined * FUN_140002144(void)

{
  return &DAT_140012948;
}

// ---- 0x14000214C FUN_14000214c (size=8) ----

undefined * FUN_14000214c(void)

{
  return &DAT_140012940;
}

// ---- 0x140002154 FUN_140002154 (size=5) ----

void FUN_140002154(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002164 FUN_140002164 (size=82) ----

bool FUN_140002164(void)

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

// ---- 0x1400021B8 FUN_1400021b8 (size=14) ----

void FUN_1400021b8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400021bf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400021c8);
  return;
}

// ---- 0x1400021C8 FUN_1400021c8 (size=90) ----

undefined8 FUN_1400021c8(undefined8 *param_1)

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

// ---- 0x140002224 FUN_140002224 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002224(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037d0; puVar1 < &DAT_1400037d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002260 FUN_140002260 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002260(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037e0; puVar1 < &DAT_1400037e0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000229C FUN_14000229c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002387) */
/* WARNING: Removing unreachable block (ram,0x000140002377) */
/* WARNING: Removing unreachable block (ram,0x000140002352) */
/* WARNING: Removing unreachable block (ram,0x0001400022d6) */
/* WARNING: Removing unreachable block (ram,0x0001400022b4) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000229c(void)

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
      DAT_14000410c = DAT_14000410c | 1;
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
      DAT_14000410c = DAT_14000410c | 2;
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
        _DAT_140004110 = uVar8 & 0x400ff;
        DAT_140004020 = DAT_140004020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140004110) {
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

// ---- 0x140002538 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x140002610 __chkstk (size=78) ----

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

// ---- 0x140002680 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002680. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400026A6 FUN_1400026a6 (size=29) ----

void FUN_1400026a6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400026C4 FUN_1400026c4 (size=23) ----

bool FUN_1400026c4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
