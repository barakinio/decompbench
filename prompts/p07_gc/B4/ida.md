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
- Variant: `B4`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p07_gc / B4

## File
- binary: `p07_gc.exe`
- sha256: `0f2ecc9d9c46a9ad20f105ac9f2423d3a0be02d2c7718c13a0470facae748bf5`
- size: 13312 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1E30 (VA 0x140001E30)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x17EC | 0x1800 | 6.157 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x105E | 0x1200 | 3.936 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0xE938 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140014000 | 0x180 | 0x200 | 2.975 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140015000 | 0x30 | 0x200 | 0.642 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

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
- Security cookie (/GS): present (VA 0x140005000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140003238, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

145 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `0<` |
| 0x140003008 | .rdata | ascii | `J<` |
| 0x140003010 | .rdata | ascii | `\`<` |
| 0x140003018 | .rdata | ascii | `v<` |
| 0x140003058 | .rdata | ascii | `2=` |
| 0x140003060 | .rdata | ascii | `T@` |
| 0x140003070 | .rdata | ascii | `j=` |
| 0x140003090 | .rdata | ascii | `\`=` |
| 0x1400030C8 | .rdata | ascii | `">` |
| 0x1400030D8 | .rdata | ascii | `P>` |
| 0x1400030E0 | .rdata | ascii | `^>` |
| 0x1400030E8 | .rdata | ascii | `f>` |
| 0x140003100 | .rdata | ascii | `\|>` |
| 0x140003110 | .rdata | ascii | `D>` |
| 0x140003138 | .rdata | ascii | `V?` |
| 0x140003148 | .rdata | ascii | `,?` |
| 0x140003150 | .rdata | ascii | `H?` |
| 0x140003160 | .rdata | ascii | `n>` |
| 0x140003170 | .rdata | ascii | `t=` |
| 0x140003180 | .rdata | ascii | `\|=` |
| 0x140003188 | .rdata | ascii | `N=` |
| 0x140003198 | .rdata | ascii | `(@` |
| 0x1400031D8 | .rdata | ascii | `p'` |
| 0x14000324C | .rdata | ascii | `P!` |
| 0x140003254 | .rdata | ascii | `@"` |
| 0x14000325C | .rdata | ascii | `p'` |
| 0x140003288 | .rdata | ascii | `ERR mem` |
| 0x140003290 | .rdata | ascii | `new` |
| 0x140003298 | .rdata | ascii | `ERR cmd` |
| 0x1400032A0 | .rdata | ascii | `ERR oom` |
| 0x1400032A8 | .rdata | ascii | `new %lld id=%llu` |
| 0x1400032BC | .rdata | ascii | `set` |
| 0x1400032C0 | .rdata | ascii | `ERR slot` |
| 0x1400032CC | .rdata | ascii | `get` |
| 0x1400032D0 | .rdata | ascii | `get %lld %u` |
| 0x1400032E0 | .rdata | ascii | `link` |
| 0x1400032E8 | .rdata | ascii | `ERR child` |
| 0x1400032F8 | .rdata | ascii | `ERR target` |
| 0x140003304 | .rdata | ascii | `drop` |
| 0x140003310 | .rdata | ascii | `drop %lld` |
| 0x140003320 | .rdata | ascii | `collect` |
| 0x140003328 | .rdata | ascii | `collect marked=%u freed=%u live=%u bytes=%llu` |
| 0x140003358 | .rdata | ascii | `stat` |
| 0x140003360 | .rdata | ascii | `stat live=%u bytes=%llu barriers=%llu` |
| 0x140003410 | .rdata | ascii | `82` |
| 0x1400035A4 | .rdata | ascii | `u$` |
| 0x1400035B0 | .rdata | ascii | `6%` |
| 0x1400035C8 | .rdata | ascii | `t&` |
| 0x1400038B0 | .rdata | ascii | `t&` |
| 0x1400038B8 | .rdata | ascii | `!!` |
| 0x1400039E0 | .rdata | ascii | `<=` |
| 0x1400039E4 | .rdata | ascii | `@0` |
| 0x1400039F4 | .rdata | ascii | `b?` |
| 0x1400039F8 | .rdata | ascii | `\`1` |
| 0x140003A20 | .rdata | ascii | `p0` |
| 0x140003A24 | .rdata | ascii | `P;` |
| 0x140003A38 | .rdata | ascii | `@;` |
| 0x140003A4C | .rdata | ascii | `0;` |
| 0x140003A60 | .rdata | ascii | ` <` |
| 0x140003A6C | .rdata | ascii | `2@` |
| 0x140003A88 | .rdata | ascii | `0<` |
| 0x140003A90 | .rdata | ascii | `J<` |
| 0x140003A98 | .rdata | ascii | `\`<` |
| 0x140003AA0 | .rdata | ascii | `v<` |
| 0x140003AE0 | .rdata | ascii | `2=` |
| 0x140003AE8 | .rdata | ascii | `T@` |
| 0x140003AF8 | .rdata | ascii | `j=` |
| 0x140003B18 | .rdata | ascii | `\`=` |
| 0x140003B50 | .rdata | ascii | `">` |
| 0x140003B60 | .rdata | ascii | `P>` |
| 0x140003B68 | .rdata | ascii | `^>` |
| 0x140003B70 | .rdata | ascii | `f>` |
| 0x140003B88 | .rdata | ascii | `\|>` |
| 0x140003B98 | .rdata | ascii | `D>` |
| 0x140003BC0 | .rdata | ascii | `V?` |
| 0x140003BD0 | .rdata | ascii | `,?` |
| 0x140003BD8 | .rdata | ascii | `H?` |
| 0x140003BE8 | .rdata | ascii | `n>` |
| 0x140003BF8 | .rdata | ascii | `t=` |
| 0x140003C08 | .rdata | ascii | `\|=` |
| 0x140003C10 | .rdata | ascii | `N=` |
| 0x140003C20 | .rdata | ascii | `(@` |
| 0x140003C32 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003C4C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003C62 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C78 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003C92 | .rdata | ascii | `InitializeSListHead` |
| 0x140003CA8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003CC6 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003CD8 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003CE8 | .rdata | ascii | `__C_specific_handler` |
| 0x140003D00 | .rdata | ascii | `__current_exception` |
| 0x140003D16 | .rdata | ascii | `__current_exception_context` |
| 0x140003D30 | .rdata | utf16 | `t>` |
| 0x140003D34 | .rdata | ascii | `memset` |
| 0x140003D3C | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003D50 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003D62 | .rdata | ascii | `realloc` |
| 0x140003D68 | .rdata | utf16 | `cc` |
| 0x140003D6C | .rdata | ascii | `strtoll` |
| 0x140003D76 | .rdata | ascii | `puts` |
| 0x140003D7E | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003D98 | .rdata | ascii | `free` |
| 0x140003DA0 | .rdata | ascii | `fread` |
| 0x140003DA8 | .rdata | ascii | `malloc` |
| 0x140003DB2 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003DC0 | .rdata | utf16 | `eB` |
| 0x140003DC4 | .rdata | ascii | `_set_app_type` |
| 0x140003DD4 | .rdata | ascii | `__setusermatherr` |
| 0x140003DE8 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003E02 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003E24 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003E42 | .rdata | utf16 | `t6` |
| 0x140003E46 | .rdata | ascii | `_initterm` |
| 0x140003E4E | .rdata | utf16 | `m7` |
| 0x140003E52 | .rdata | ascii | `_initterm_e` |
| 0x140003E5C | .rdata | utf16 | `eU` |
| 0x140003E60 | .rdata | ascii | `exit` |
| 0x140003E68 | .rdata | ascii | `_exit` |
| 0x140003E6C | .rdata | utf16 | `tT` |
| 0x140003E70 | .rdata | ascii | `_set_fmode` |
| 0x140003E7E | .rdata | ascii | `__p___argc` |
| 0x140003E8C | .rdata | ascii | `__p___argv` |
| 0x140003E9A | .rdata | ascii | `_cexit` |
| 0x140003EA4 | .rdata | ascii | `_c_exit` |
| 0x140003EAA | .rdata | utf16 | `t=` |
| 0x140003EAE | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003EDC | .rdata | ascii | `_configthreadlocale` |
| 0x140003EF2 | .rdata | ascii | `_set_new_mode` |
| 0x140003F02 | .rdata | ascii | `__p__commode` |
| 0x140003F12 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003F2E | .rdata | ascii | `_register_onexit_function` |
| 0x140003F4A | .rdata | ascii | `_crt_atexit` |
| 0x140003F54 | .rdata | utf16 | `tg` |
| 0x140003F58 | .rdata | ascii | `terminate` |
| 0x140003F62 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003F82 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003FA2 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003FC4 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003FE6 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004006 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x14000402A | .rdata | ascii | `strlen` |
| 0x140004032 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004056 | .rdata | ascii | `memcpy` |
| 0x140005041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  303c0000 00000000 4a3c0000 00000000
140003010  603c0000 00000000 763c0000 00000000
140003020  903c0000 00000000 a63c0000 00000000
140003030  c43c0000 00000000 00000000 00000000
140003040  e63c0000 00000000 fe3c0000 00000000
140003050  143d0000 00000000 323d0000 00000000
140003060  54400000 00000000 00000000 00000000
140003070  6a3d0000 00000000 00000000 00000000
140003080  a63d0000 00000000 963d0000 00000000
140003090  603d0000 00000000 f03e0000 00000000
1400030A0  00000000 00000000 da3e0000 00000000
1400030B0  00000000 00000000 d23d0000 00000000
1400030C0  00000000 00000000 223e0000 00000000
1400030D0  e63d0000 00000000 503e0000 00000000
1400030E0  5e3e0000 00000000 663e0000 00000000
1400030F0  c23d0000 00000000 b03d0000 00000000
140003100  7c3e0000 00000000 8a3e0000 00000000
140003110  443e0000 00000000 a23e0000 00000000
140003120  ac3e0000 00000000 003e0000 00000000
140003130  983e0000 00000000 563f0000 00000000
140003140  103f0000 00000000 2c3f0000 00000000
140003150  483f0000 00000000 00000000 00000000
140003160  6e3e0000 00000000 9e3d0000 00000000
140003170  743d0000 00000000 003f0000 00000000
140003180  7c3d0000 00000000 4e3d0000 00000000
140003190  00000000 00000000 28400000 00000000
1400031A0  00000000 00000000 80210040 01000000
1400031B0  80210040 01000000 90270040 01000000
1400031C0  b0270040 01000000 b0270040 01000000
1400031D0  00000000 00000000 70270040 01000000
1400031E0  00000000 00000000 901c0040 01000000
1400031F0  00000000 00000000 00000000 00000000
140003200  c01b0040 01000000 801c0040 01000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 c01b0000 801c0000
140003240  901c0000 301e0000 501e0000 50210000
140003250  80210000 40220000 e0220000 70270000
140003260  ffffffff ffffffff ffffffff ffffffff
140003270  20000000 00000000 40000000 00000000
140003280  80000000 00000000 45525220 6d656d00
140003290  6e657700 00000000 45525220 636d6400
1400032A0  45525220 6f6f6d00 6e657720 256c6c64
1400032B0  2069643d 256c6c75 0a000000 73657400
1400032C0  45525220 736c6f74 00000000 67657400
1400032D0  67657420 256c6c64 2025750a 00000000
1400032E0  6c696e6b 00000000 45525220 6368696c
1400032F0  64000000 00000000 45525220 74617267
140003300  65740000 64726f70 00000000 00000000
140003310  64726f70 20256c6c 640a0000 00000000
140003320  636f6c6c 65637400 636f6c6c 65637420
140003330  6d61726b 65643d25 75206672 6565643d
140003340  2575206c 6976653d 25752062 79746573
140003350  3d256c6c 750a0000 73746174 00000000
140003360  73746174 206c6976 653d2575 20627974
140003370  65733d25 6c6c7520 62617272 69657273
140003380  3d256c6c 750a0000 00000000 00000000
140003390  40010000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  00000000 00000000 00500040 01000000
1400033F0  00000000 00000000 00000000 00000000
140003400  a8310040 01000000 b8310040 01000000
140003410  38320040 01000000 0a000000 00000000
140003420  00750100 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  00000000 00000000 00000000 00000000
140003490  80350040 01000000 00000000 00000000
1400034A0  00000000 00000000 b0310040 01000000
1400034B0  c0310040 01000000 c8310040 01000000
1400034C0  d0310040 01000000 d8310040 01000000
1400034D0  00000000 00000000 00000000 00000000
1400034E0  00000000 00000000 00000000 00000000
1400034F0  00000000 00000000 00000000 00000000
140003500  00000000 00000000 00000000 00000000
140003510  00000000 00000000 00000000 00000000
140003520  00000000 00000000 00000000 00000000
140003530  00000000 00000000 00000000 00000000
140003540  00000000 00000000 00000000 00000000
140003550  00000000 00000000 00000000 00000000
140003560  00000000 00000000 00000000 00000000
140003570  00000000 00000000 00000000 00000000
140003580  18000000 03800380 98350000 20000000
140003590  b8350000 20000000 651e0000 7b1e0000
1400035A0  0b200000 75240000 84240000 e6240000
1400035B0  36250000 8b250000 00100000 900b0000
1400035C0  c01b0000 100a0000 74260000 8c000000
1400035D0  b6270000 36000000 00000000 00000000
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
140003890  011b0400 1b521770 16601530 192e0700
1400038A0  1d011202 08e006c0 04700330 02500000
1400038B0  74260000 88100000 21210600 21f41a02
1400038C0  17d41902 08641802 70100000 18110000
1400038D0  9c380000 21000000 70100000 18110000
1400038E0  9c380000 21000600 00f41a02 00d41902
1400038F0  00641802 70100000 18110000 9c380000
140003900  01000000 01060200 06320230 01040100
140003910  04420000 090f0600 0f640900 0f340800
140003920  0f520b70 d0250000 02000000 d51c0000
140003930  da1d0000 b6270000 da1d0000 0e1e0000
140003940  201e0000 b6270000 da1d0000 01060200
140003950  06320250 09040100 04220000 d0250000
140003960  01000000 631f0000 ed1f0000 d4270000
140003970  ed1f0000 01020100 02500000 010d0400
140003980  0d340a00 0d520650 010a0400 0a340600
140003990  0a320670 01140800 14640700 14540600
1400039A0  14340500 14121070 01000000 00000000
1400039B0  01000000 00000000 01040100 04120000
1400039C0  883a0000 00000000 00000000 d83c0000
1400039D0  00300000 c83a0000 00000000 00000000
1400039E0  3c3d0000 40300000 e83b0000 00000000
1400039F0  00000000 623f0000 60310000 083b0000
140003A00  00000000 00000000 823f0000 80300000
140003A10  f83a0000 00000000 00000000 a23f0000
140003A20  70300000 503b0000 00000000 00000000
140003A30  c43f0000 c8300000 403b0000 00000000
140003A40  00000000 e63f0000 b8300000 303b0000
140003A50  00000000 00000000 06400000 a8300000
140003A60  203c0000 00000000 00000000 32400000
140003A70  98310000 00000000 00000000 00000000
140003A80  00000000 00000000 303c0000 00000000
140003A90  4a3c0000 00000000 603c0000 00000000
140003AA0  763c0000 00000000 903c0000 00000000
140003AB0  a63c0000 00000000 c43c0000 00000000
140003AC0  00000000 00000000 e63c0000 00000000
140003AD0  fe3c0000 00000000 143d0000 00000000
140003AE0  323d0000 00000000 54400000 00000000
140003AF0  00000000 00000000 6a3d0000 00000000
140003B00  00000000 00000000 a63d0000 00000000
140003B10  963d0000 00000000 603d0000 00000000
140003B20  f03e0000 00000000 00000000 00000000
140003B30  da3e0000 00000000 00000000 00000000
140003B40  d23d0000 00000000 00000000 00000000
140003B50  223e0000 00000000 e63d0000 00000000
140003B60  503e0000 00000000 5e3e0000 00000000
140003B70  663e0000 00000000 c23d0000 00000000
140003B80  b03d0000 00000000 7c3e0000 00000000
140003B90  8a3e0000 00000000 443e0000 00000000
140003BA0  a23e0000 00000000 ac3e0000 00000000
140003BB0  003e0000 00000000 983e0000 00000000
140003BC0  563f0000 00000000 103f0000 00000000
140003BD0  2c3f0000 00000000 483f0000 00000000
140003BE0  00000000 00000000 6e3e0000 00000000
140003BF0  9e3d0000 00000000 743d0000 00000000
140003C00  003f0000 00000000 7c3d0000 00000000
140003C10  4e3d0000 00000000 00000000 00000000
140003C20  28400000 00000000 00000000 00000000
140003C30  80045175 65727950 6572666f 726d616e
140003C40  6365436f 756e7465 72004102 47657443
140003C50  75727265 6e745072 6f636573 73496400
140003C60  45024765 74437572 72656e74 54687265
140003C70  61644964 00001903 47657453 79737465
140003C80  6d54696d 65417346 696c6554 696d6500
140003C90  9903496e 69746961 6c697a65 534c6973
140003CA0  74486561 6400b705 53657455 6e68616e
140003CB0  646c6564 45786365 7074696f 6e46696c
140003CC0  74657200 a4024765 744d6f64 756c6548
140003CD0  616e646c 65570000 4b45524e 454c3332
140003CE0  2e646c6c 00000800 5f5f435f 73706563
140003CF0  69666963 5f68616e 646c6572 00001b00
140003D00  5f5f6375 7272656e 745f6578 63657074
140003D10  696f6e00 1c005f5f 63757272 656e745f
140003D20  65786365 7074696f 6e5f636f 6e746578
140003D30  74003e00 6d656d73 65740000 56435255
140003D40  4e54494d 45313430 2e646c6c 00000000
140003D50  5f5f6163 72745f69 6f625f66 756e6300
140003D60  1a007265 616c6c6f 63006300 73747274
140003D70  6f6c6c00 93007075 74730000 03005f5f
140003D80  73746469 6f5f636f 6d6d6f6e 5f766670
140003D90  72696e74 66001800 66726565 00008300
140003DA0  66726561 64001900 6d616c6c 6f630000
140003DB0  40005f73 65685f66 696c7465 725f6578
140003DC0  65004200 5f736574 5f617070 5f747970
140003DD0  65000900 5f5f7365 74757365 726d6174
140003DE0  68657272 00001800 5f636f6e 66696775
140003DF0  72655f6e 6172726f 775f6172 67760000
140003E00  33005f69 6e697469 616c697a 655f6e61
140003E10  72726f77 5f656e76 69726f6e 6d656e74
140003E20  00002800 5f676574 5f696e69 7469616c
140003E30  5f6e6172 726f775f 656e7669 726f6e6d
140003E40  656e7400 36005f69 6e697474 65726d00
140003E50  37005f69 6e697474 65726d5f 65005500
140003E60  65786974 00002300 5f657869 74005400
140003E70  5f736574 5f666d6f 64650000 04005f5f
140003E80  705f5f5f 61726763 00000500 5f5f705f
140003E90  5f5f6172 67760000 16005f63 65786974
140003EA0  00001500 5f635f65 78697400 3d005f72
140003EB0  65676973 7465725f 74687265 61645f6c
140003EC0  6f63616c 5f657865 5f617465 7869745f
140003ED0  63616c6c 6261636b 00000800 5f636f6e
140003EE0  66696774 68726561 646c6f63 616c6500
140003EF0  16005f73 65745f6e 65775f6d 6f646500
140003F00  01005f5f 705f5f63 6f6d6d6f 64650000
140003F10  34005f69 6e697469 616c697a 655f6f6e
140003F20  65786974 5f746162 6c650000 3c005f72
140003F30  65676973 7465725f 6f6e6578 69745f66
140003F40  756e6374 696f6e00 1e005f63 72745f61
140003F50  74657869 74006700 7465726d 696e6174
140003F60  65006170 692d6d73 2d77696e 2d637274
140003F70  2d737464 696f2d6c 312d312d 302e646c
140003F80  6c006170 692d6d73 2d77696e 2d637274
140003F90  2d686561 702d6c31 2d312d30 2e646c6c
140003FA0  00006170 692d6d73 2d77696e 2d637274
140003FB0  2d636f6e 76657274 2d6c312d 312d302e
140003FC0  646c6c00 6170692d 6d732d77 696e2d63
140003FD0  72742d72 756e7469 6d652d6c 312d312d
140003FE0  302e646c 6c006170 692d6d73 2d77696e
140003FF0  2d637274 2d6d6174 682d6c31 2d312d30
140004000  2e646c6c 00006170 692d6d73 2d77696e
140004010  2d637274 2d6c6f63 616c652d 6c312d31
140004020  2d302e64 6c6c0000 8b007374 726c656e
140004030  00006170 692d6d73 2d77696e 2d637274
140004040  2d737472 696e672d 6c312d31 2d302e64
140004050  6c6c 00003c00 6d656d63 70790000
~~~

.data
~~~
140005000  32a2df2d 992b0000 00000000 00000000
140005010  00000000 00000000 00000000 00000000
140005020  00000000 00000000 00000000 00000000
140005030  00000000 00000000 00000000 00000000
140005040  cd5d20d2 66d4ffff ffffffff 01000000
140005050  01000000 02000000 00000800 00000000
140005060  00000002 00000000 ffffffff ffffffff
140005070  01000000 00000000 00000000 00000000
140005080  00000000 00000000 00000000 00000000
140005090  00000000 00000000 00000000 00000000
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
1400034C8 -> 1400031D8 "p'"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001405  setg al
140001408  inc eax
14000140A  mov r8,qword ptr [0000000140013910h]
140001411  lea rcx,[0000000140003270h]
140001418  inc dword ptr [0000000140013918h]
14000141E  lea rbx,[0000000140005100h]
140001425  movzx eax,al
140001428  inc r8
14000142B  mov byte ptr [rdx+0Fh],al
14000142E  mov qword ptr [rdx],r8
140001431  mov qword ptr [0000000140013910h],r8
140001438  mov rax,qword ptr [rcx+rax*8]
14000143C  lea rcx,[00000001400032A8h]
140001443  add qword ptr [0000000140013908h],rax
14000144A  movsxd rax,edi
14000144D  mov qword ptr [rbx+rax*8],rdx
140001451  mov rdx,rdi
140001454  call 0000000140001010

1400015E0  cmp rcx,rbx
1400015E3  je 0000000140001B43
1400015E9  cmp byte ptr [rcx],r14b
1400015EC  jne 0000000140001B43
1400015F2  cmp eax,0FFh
1400015F7  ja 0000000140001B28
1400015FD  movsxd rcx,eax
140001600  lea rdx,[0000000140005100h]
140001607  mov r8,qword ptr [rdx+rcx*8]
14000160B  test r8,r8
14000160E  je 0000000140001B28
140001614  mov r8d,dword ptr [r8+8]
140001618  lea rcx,[00000001400032D0h]
14000161F  mov rdx,rax
140001622  call 0000000140001010

140001850  cmp rcx,rbx
140001853  je 0000000140001B43
140001859  cmp byte ptr [rcx],r14b
14000185C  jne 0000000140001B43
140001862  cmp eax,0FFh
140001867  ja 0000000140001B28
14000186D  movsxd rcx,eax
140001870  lea rbx,[0000000140005100h]
140001877  cmp qword ptr [rbx+rcx*8],r14
14000187B  je 0000000140001B28
140001881  mov qword ptr [rbx+rcx*8],r14
140001885  mov rdx,rax
140001888  lea rcx,[0000000140003310h]
14000188F  call 0000000140001010

140001A60  mov byte ptr [rcx+rbx+0Ch],0
140001A65  movzx eax,byte ptr [rcx+rbx+0Fh]
140001A6A  inc r11d
140001A6D  mov dword ptr [0000000140013918h],esi
140001A73  sub r14,qword ptr [r15+rax*8]
140001A77  mov qword ptr [0000000140013908h],r14
140001A7E  add rdx,4
140001A82  cmp rdx,200h
140001A89  jne 0000000140001982
140001A8F  xor r15d,r15d
140001A92  mov qword ptr [rsp+20h],r14
140001A97  mov r9d,esi
140001A9A  lea rcx,[0000000140003328h]
140001AA1  mov r8d,r11d
140001AA4  mov edx,r10d
140001AA7  call 0000000140001010

140001AAE  xor ecx,ecx
140001AB0  lea r8,[0000000140003358h]
140001AB7  nop word ptr [rax+rax+0000000000000000h]
140001AC0  movzx eax,byte ptr [rdx+rcx]
140001AC4  inc rcx
140001AC7  cmp al,byte ptr [r8+rcx-1]
140001ACC  jne 0000000140001B43
140001ACE  cmp rcx,5
140001AD2  jne 0000000140001AC0
140001AD4  cmp rdi,1
140001AD8  jne 0000000140001B43
140001ADA  mov r9,qword ptr [0000000140013900h]
140001AE1  lea rcx,[0000000140003360h]
140001AE8  mov r8,r14
140001AEB  mov edx,esi
140001AED  call 0000000140001010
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
 * variant: B4
 * binary_sha256: 0f2ecc9d9c46a9ad20f105ac9f2423d3a0be02d2c7718c13a0470facae748bf5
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
  char *v65; // rcx
  char *v66; // rcx
  int v67; // edx
  char *v68; // r9
  char *v69; // rcx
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
  char *i; // [rsp+30h] [rbp-D0h]
  char *v83; // [rsp+38h] [rbp-C8h]
  __int64 v84; // [rsp+40h] [rbp-C0h]
  char *String; // [rsp+48h] [rbp-B8h]
  char *v86; // [rsp+50h] [rbp-B0h]
  char *v87; // [rsp+58h] [rbp-A8h]
  char *v88[512]; // [rsp+80h] [rbp-80h]
  char *EndPtr; // [rsp+1080h] [rbp+F80h] BYREF

  v3 = 4096;
  v83 = (char *)malloc(0x1000u);
  v4 = v83;
  if ( v83 != nullptr )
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
        v83 = v7;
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
    memset(byte_140005900, 0, sizeof(byte_140005900));
    memset(qword_140005100, 0, sizeof(qword_140005100));
    v12 = 0;
    qword_140013908 = 0;
    dword_140013918 = 0;
    qword_140013900 = 0;
    qword_140013910 = 0;
    if ( v6 != 0 )
    {
      v13 = v83;
      v14 = v83;
      for ( i = v83; ; v14 = i )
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
          v83 = v13;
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
            *(&v84 + v15++) = (__int64)v16;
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
        v13 = v83;
      }
      v21 = 0;
      do
      {
        v22 = *(_BYTE *)(v84 + v21++);
        if ( v22 != aNew[v21 - 1] )
        {
          v32 = 0;
          do
          {
            v33 = *(_BYTE *)(v84 + v32++);
            if ( v33 != aSet[v32 - 1] )
            {
              v39 = 0;
              do
              {
                v40 = *(_BYTE *)(v84 + v39++);
                if ( v40 != aGet[v39 - 1] )
                {
                  v44 = 0;
                  do
                  {
                    v45 = *(_BYTE *)(v84 + v44++);
                    if ( v45 != aLink[v44 - 1] )
                    {
                      v55 = 0;
                      do
                      {
                        v56 = *(_BYTE *)(v84 + v55++);
                        if ( v56 != aDrop[v55 - 1] )
                        {
                          v59 = 0;
                          do
                          {
                            v60 = *(_BYTE *)(v84 + v59++);
                            if ( v60 != aCollect[v59 - 1] )
                            {
                              v79 = 0;
                              while ( 1 )
                              {
                                v80 = *(_BYTE *)(v84 + v79++);
                                if ( v80 != aStat[v79 - 1] )
                                  goto LABEL_175;
                                if ( v79 == 5 )
                                {
                                  if ( v15 != 1 )
                                    goto LABEL_175;
                                  sub_140001010("stat live=%u bytes=%llu barriers=%llu\n", v12, v5, qword_140013900);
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
                            v65 = (char *)qword_140005100[j];
                            if ( v65 != nullptr && v65[13] == 0 )
                            {
                              v88[v61] = v65;
                              v61 = (unsigned int)(v61 + 1);
                              ++v62;
                              v65[13] = 1;
                            }
                            v66 = (char *)qword_140005100[j + 1];
                            if ( v66 != nullptr && v66[13] == 0 )
                            {
                              v88[v61] = v66;
                              v61 = (unsigned int)(v61 + 1);
                              ++v62;
                              v66[13] = 1;
                            }
                          }
                          while ( (_DWORD)v61 != 0 )
                          {
                            v61 = (unsigned int)(v61 - 1);
                            v67 = 0;
                            v68 = v88[v61];
                            if ( v68[14] != 0 )
                            {
                              do
                              {
                                v69 = *(char **)&v68[8 * v67 + 16];
                                if ( v69 != nullptr && v69[13] == 0 )
                                {
                                  v88[v61] = v69;
                                  v61 = (unsigned int)(v61 + 1);
                                  ++v62;
                                  v69[13] = 1;
                                }
                                ++v67;
                              }
                              while ( v67 < (unsigned __int8)v68[14] );
                            }
                          }
                          for ( k = 0; k != 512; k += 4 )
                          {
                            v71 = 112 * k;
                            if ( byte_140005900[112 * k + 12] != 0 )
                            {
                              if ( byte_140005900[v71 + 13] != 0 )
                              {
                                byte_140005900[v71 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140005900[v71 + 12] = 0;
                                v72 = byte_140005900[v71 + 15];
                                ++v63;
                                dword_140013918 = v12;
                                v5 -= qword_140003270[v72];
                                qword_140013908 = v5;
                              }
                            }
                            v73 = 112 * (k + 1);
                            if ( byte_140005900[v73 + 12] != 0 )
                            {
                              if ( byte_140005900[v73 + 13] != 0 )
                              {
                                byte_140005900[v73 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140005900[v73 + 12] = 0;
                                v74 = byte_140005900[v73 + 15];
                                ++v63;
                                dword_140013918 = v12;
                                v5 -= qword_140003270[v74];
                                qword_140013908 = v5;
                              }
                            }
                            v75 = 112 * (k + 2);
                            if ( byte_140005900[v75 + 12] != 0 )
                            {
                              if ( byte_140005900[v75 + 13] != 0 )
                              {
                                byte_140005900[v75 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140005900[v75 + 12] = 0;
                                v76 = byte_140005900[v75 + 15];
                                ++v63;
                                dword_140013918 = v12;
                                v5 -= qword_140003270[v76];
                                qword_140013908 = v5;
                              }
                            }
                            v77 = 112 * (k + 3);
                            if ( byte_140005900[v77 + 12] != 0 )
                            {
                              if ( byte_140005900[v77 + 13] != 0 )
                              {
                                byte_140005900[v77 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140005900[v77 + 12] = 0;
                                v78 = byte_140005900[v77 + 15];
                                ++v63;
                                dword_140013918 = v12;
                                v5 -= qword_140003270[v78];
                                qword_140013908 = v5;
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
                      if ( (unsigned int)v58 <= 0xFF && qword_140005100[(int)v58] != 0 )
                      {
                        qword_140005100[(int)v58] = 0;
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
                  v48 = v86;
                  EndPtr = nullptr;
                  if ( v86 == nullptr )
                    goto LABEL_175;
                  if ( *v86 == 0 )
                    goto LABEL_175;
                  v49 = strtoll(v86, &EndPtr, 10);
                  if ( EndPtr == v48 )
                    goto LABEL_175;
                  if ( *EndPtr != 0 )
                    goto LABEL_175;
                  v50 = v87;
                  EndPtr = nullptr;
                  if ( v87 == nullptr )
                    goto LABEL_175;
                  if ( *v87 == 0 )
                    goto LABEL_175;
                  v51 = strtoll(v87, &EndPtr, 10);
                  if ( EndPtr == v50 || *EndPtr != 0 )
                    goto LABEL_175;
                  if ( v47 > 0xFF )
                    goto LABEL_172;
                  v52 = qword_140005100[v47];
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
                      v53 = qword_140013900 + 1;
                      v54 = 0;
LABEL_113:
                      *(_QWORD *)(8LL * v49 + v52 + 16) = v54;
                      qword_140013900 = v53;
                      goto LABEL_168;
                    }
                    if ( v51 <= 0xFF )
                    {
                      v54 = qword_140005100[v51];
                      if ( v54 != 0 )
                      {
                        v53 = qword_140013900 + 1;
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
                v43 = qword_140005100[(int)v42];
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
                v36 = v86;
                EndPtr = nullptr;
                if ( v86 != nullptr && *v86 != 0 )
                {
                  v37 = strtoll(v86, &EndPtr, 10);
                  if ( EndPtr != v36 && *EndPtr == 0 && v37 <= 0xFFFFFFFF )
                  {
                    if ( v35 <= 0xFF )
                    {
                      v38 = qword_140005100[v35];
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
            v25 = v86;
            EndPtr = nullptr;
            if ( v86 != nullptr && *v86 != 0 )
            {
              v26 = strtoll(v86, &EndPtr, 10);
              v27 = v26;
              if ( EndPtr != v25 && *EndPtr == 0 && (unsigned int)v24 <= 0xFF && v26 <= 0xC )
              {
                v28 = 0;
                while ( byte_140005900[112 * v28 + 12] != 0 )
                {
                  if ( byte_140005900[112 * v28 + 124] == 0 )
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
                  if ( byte_140005900[112 * v28 + 236] == 0 )
                  {
                    v28 += 2;
                    goto LABEL_57;
                  }
                  if ( byte_140005900[112 * v28 + 348] == 0 )
                  {
                    v28 += 3;
                    goto LABEL_57;
                  }
                  v28 += 4;
                  if ( (int)v28 >= 512 )
                    goto LABEL_57;
                }
                v29 = 0;
                v30 = (char *)&byte_140005900[112 * v28];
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
                ++dword_140013918;
                v31 = qword_140013910 + 1;
                v30[15] = v29;
                *(_QWORD *)v30 = v31;
                qword_140013910 = v31;
                qword_140013908 += qword_140003270[v29];
                qword_140005100[(int)v24] = v30;
                sub_140001010("new %lld id=%llu\n", v24, v31);
LABEL_168:
                v12 = dword_140013918;
                v5 = qword_140013908;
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

// ---- 0x140001E57 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002180 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400021C8 nullsub_2 (size=1) ----
void nullsub_2()
{
  ;
}

// ---- 0x140002790 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400027B0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
