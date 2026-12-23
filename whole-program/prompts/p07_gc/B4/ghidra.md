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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140013930;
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

void FUN_140001070(void)

{
  char *pcVar1;
  void *pvVar2;
  char cVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  void *_Memory;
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
  void *_Memory_00;
  ulonglong uVar16;
  undefined8 uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  size_t sVar20;
  ulonglong uVar21;
  size_t sVar22;
  undefined1 auStack_10b8 [32];
  size_t local_1098;
  void *local_1088;
  void *local_1080;
  longlong local_1078;
  char *local_1070;
  char *local_1068;
  char *local_1060;
  longlong alStack_1038 [512];
  char *local_38;
  ulonglong local_30;
  
  local_30 = DAT_140005000 ^ (ulonglong)auStack_10b8;
  sVar13 = 0x1000;
  local_1080 = malloc(0x1000);
  if (local_1080 != (void *)0x0) {
    sVar22 = 0;
    _Memory_00 = local_1080;
    sVar20 = sVar22;
    do {
      _Memory = _Memory_00;
      pvVar2 = local_1080;
      if (sVar20 == sVar13) {
        sVar13 = sVar13 * 2;
        _Memory = realloc(_Memory_00,sVar13);
        pvVar2 = _Memory;
        if (_Memory == (void *)0x0) {
          free(_Memory_00);
          goto LAB_1400011bc;
        }
      }
      local_1080 = pvVar2;
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)((longlong)_Memory + sVar20),1,sVar13 - sVar20,_File);
      sVar20 = sVar20 + sVar7;
      _Memory_00 = _Memory;
    } while (sVar7 != 0);
    if (_Memory != (void *)0x0) {
      uVar21 = 0;
      memset(&DAT_140005900,0,0xe000);
      memset(&DAT_140005100,0,0x800);
      pFVar15 = (FILE *)0x0;
      DAT_140013908 = 0;
      DAT_140013918 = 0;
      DAT_140013900 = (FILE *)0x0;
      DAT_140013910 = 0;
      if (sVar20 != 0) {
        local_1088 = local_1080;
LAB_140001191:
        uVar16 = 0;
        pcVar14 = (char *)((longlong)local_1088 + uVar21);
        do {
          if (sVar20 <= uVar21) goto LAB_1400011f9;
          pcVar1 = (char *)((longlong)local_1080 + uVar21);
          uVar21 = uVar21 + 1;
        } while (*pcVar1 != '\n');
        *pcVar1 = '\0';
LAB_1400011f9:
        sVar13 = strlen(pcVar14);
        if ((sVar13 != 0) && (pcVar14[sVar13 - 1] == '\r')) {
          pcVar14[sVar13 - 1] = '\0';
        }
        if (*pcVar14 == '\0') goto LAB_140001aff;
        do {
          if (7 < uVar16) break;
          for (; (cVar3 = *pcVar14, cVar3 == ' ' || (cVar3 == '\t')); pcVar14 = pcVar14 + 1) {
          }
          if (cVar3 == '\0') break;
          (&local_1078)[uVar16] = (longlong)pcVar14;
          uVar16 = uVar16 + 1;
          do {
            if ((cVar3 == ' ') || (cVar3 == '\t')) break;
            cVar3 = pcVar14[1];
            pcVar14 = pcVar14 + 1;
          } while (cVar3 != '\0');
          if (*pcVar14 == '\0') break;
          *pcVar14 = '\0';
          pcVar14 = pcVar14 + 1;
        } while (*pcVar14 != '\0');
        pcVar14 = local_1070;
        if (uVar16 == 0) goto LAB_140001aff;
        lVar11 = 0;
        do {
          lVar10 = lVar11 + 1;
          if (*(char *)(local_1078 + lVar11) != (&DAT_140003290)[lVar11]) {
            lVar11 = 0;
            goto LAB_140001470;
          }
          lVar11 = lVar10;
        } while (lVar10 != 4);
        if (uVar16 != 3) goto LAB_140001b43;
        uVar16 = 0;
        local_38 = (char *)0x0;
        if (((((local_1070 == (char *)0x0) || (*local_1070 == '\0')) ||
             (uVar8 = strtoll(local_1070,&local_38,10), pcVar1 = local_1068, local_38 == pcVar14))
            || ((*local_38 != '\0' || (local_38 = (char *)0x0, local_1068 == (char *)0x0)))) ||
           ((((*local_1068 == '\0' ||
              ((uVar5 = strtoll(local_1068,&local_38,10), local_38 == pcVar1 || (*local_38 != '\0'))
              )) || (0xff < (uint)uVar8)) || (0xc < uVar5)))) goto LAB_140001b43;
        do {
          uVar9 = (uint)uVar16;
          if ((&DAT_14000590c)[uVar16 * 0x70] == '\0') goto LAB_1400013c9;
          if ((&DAT_14000597c)[uVar16 * 0x70] == '\0') {
            uVar9 = uVar9 + 1;
            break;
          }
          if ((&DAT_1400059ec)[uVar16 * 0x70] == '\0') {
            uVar9 = uVar9 + 2;
            break;
          }
          if ((&DAT_140005a5c)[uVar16 * 0x70] == '\0') {
            uVar9 = uVar9 + 3;
            break;
          }
          uVar9 = uVar9 + 4;
          uVar16 = (ulonglong)uVar9;
        } while ((int)uVar9 < 0x200);
        if (uVar9 != 0x200) {
LAB_1400013c9:
          lVar11 = (longlong)(int)uVar9 * 0x70;
          bVar4 = 0;
          plVar12 = (longlong *)(&DAT_140005900 + lVar11);
          *plVar12 = 0;
          *(undefined8 *)(lVar11 + 0x140005908) = 0;
          *(undefined8 *)(&DAT_140005910 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005918) = 0;
          *(undefined8 *)(&DAT_140005920 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005928) = 0;
          *(undefined8 *)(&DAT_140005930 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005938) = 0;
          *(undefined8 *)(&DAT_140005940 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005948) = 0;
          *(undefined8 *)(&DAT_140005950 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005958) = 0;
          *(undefined8 *)(&DAT_140005960 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005968) = 0;
          (&DAT_14000590c)[lVar11] = 1;
          (&DAT_14000590e)[lVar11] = (char)uVar5;
          if (2 < (int)uVar5) {
            bVar4 = (6 < (int)uVar5) + 1;
          }
          DAT_140013918 = DAT_140013918 + 1;
          lVar10 = DAT_140013910 + 1;
          (&DAT_14000590f)[lVar11] = bVar4;
          *plVar12 = lVar10;
          DAT_140013908 = DAT_140013908 + (&DAT_140003270)[bVar4];
          DAT_140013910 = lVar10;
          (&DAT_140005100)[(int)(uint)uVar8] = plVar12;
          FUN_140001010("new %lld id=%llu\n",uVar8,lVar10,_File);
          goto LAB_140001af2;
        }
        puts("ERR oom");
        _Memory = local_1088;
      }
LAB_140001b5b:
      free(_Memory);
      goto LAB_1400011ce;
    }
  }
LAB_1400011bc:
  puts("ERR mem");
LAB_1400011ce:
  FUN_140001ba0(local_30 ^ (ulonglong)auStack_10b8);
  return;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001470:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032bc)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001580;
    }
  }
  if ((((uVar16 == 3) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
      ((*local_1070 != '\0' &&
       (((uVar5 = strtoll(local_1070,&local_38,10), pcVar1 = local_1068, local_38 != pcVar14 &&
         (*local_38 == '\0')) && (local_38 = (char *)0x0, local_1068 != (char *)0x0)))))) &&
     (((*local_1068 != '\0' && (uVar16 = strtoll(local_1068,&local_38,10), local_38 != pcVar1)) &&
      ((*local_38 == '\0' && (uVar16 < 0x100000000)))))) {
    if ((uVar5 < 0x100) && ((&DAT_140005100)[(int)uVar5] != 0)) {
      *(int *)((&DAT_140005100)[(int)uVar5] + 8) = (int)uVar16;
      goto LAB_140001af2;
    }
    goto LAB_140001b28;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001580:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032cc)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001640;
    }
  }
  if ((((uVar16 == 2) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
      (*local_1070 != '\0')) &&
     ((uVar8 = strtoll(local_1070,&local_38,10), local_38 != pcVar14 && (*local_38 == '\0')))) {
    if (((uint)uVar8 < 0x100) && ((&DAT_140005100)[(int)(uint)uVar8] != 0)) {
      FUN_140001010("get %lld %u\n",uVar8,
                    (ulonglong)*(uint *)((&DAT_140005100)[(int)(uint)uVar8] + 8),_File);
      goto LAB_140001af2;
    }
    goto LAB_140001b28;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001640:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032e0)[lVar11]) {
      lVar11 = 0;
      goto LAB_1400017f0;
    }
  }
  if (((((uVar16 == 4) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
       ((*local_1070 != '\0' &&
        ((((uVar5 = strtoll(local_1070,&local_38,10), pcVar1 = local_1068, local_38 != pcVar14 &&
           (*local_38 == '\0')) && (local_38 = (char *)0x0, local_1068 != (char *)0x0)) &&
         ((*local_1068 != '\0' &&
          (iVar6 = strtoll(local_1068,&local_38,10), pcVar14 = local_1060, local_38 != pcVar1)))))))
       ) && ((*local_38 == '\0' &&
             ((local_38 = (char *)0x0, local_1060 != (char *)0x0 && (*local_1060 != '\0')))))) &&
     ((uVar9 = strtoll(local_1060,&local_38,10), local_38 != pcVar14 && (*local_38 == '\0')))) {
    if ((uVar5 < 0x100) && (lVar11 = (&DAT_140005100)[(int)uVar5], lVar11 != 0)) {
      if ((-1 < iVar6) && (iVar6 < (int)(uint)*(byte *)(lVar11 + 0xe))) {
        if (uVar9 == 0xffffffff) {
          lVar10 = 0;
        }
        else if ((0xff < uVar9) || (lVar10 = (&DAT_140005100)[(int)uVar9], lVar10 == 0)) {
          pcVar14 = "ERR target";
          goto LAB_140001b4a;
        }
        DAT_140013900 = (FILE *)((longlong)&DAT_140013900->_ptr + 1);
        *(longlong *)((longlong)iVar6 * 8 + 0x10 + lVar11) = lVar10;
        _File = (FILE *)0x8;
        goto LAB_140001af2;
      }
      pcVar14 = "ERR child";
      goto LAB_140001b4a;
    }
LAB_140001b28:
    pcVar14 = "ERR slot";
    goto LAB_140001b4a;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_1400017f0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_140003304)[lVar11]) {
      lVar11 = 0;
      goto LAB_1400018a2;
    }
  }
  if (((uVar16 == 2) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
     (*local_1070 != '\0')) {
    uVar17 = 10;
    uVar8 = strtoll(local_1070,&local_38);
    if ((local_38 != pcVar14) && (*local_38 == '\0')) {
      uVar5 = (uint)uVar8;
      if ((uVar5 < 0x100) && ((&DAT_140005100)[(int)uVar5] != 0)) {
        (&DAT_140005100)[(int)uVar5] = 0;
        FUN_140001010("drop %lld\n",uVar8,uVar17,_File);
        goto LAB_140001af2;
      }
      goto LAB_140001b28;
    }
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 8) {
LAB_1400018a2:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != "collect"[lVar11]) {
      lVar11 = 0;
      goto LAB_140001ac0;
    }
  }
  if (uVar16 == 1) {
    uVar16 = 0;
    uVar18 = 0;
    uVar19 = 0;
    lVar11 = 0;
    do {
      lVar10 = (&DAT_140005100)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar10 = (&DAT_140005108)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar11 = lVar11 + 2;
    } while (lVar11 != 0x100);
    iVar6 = (int)uVar16;
    while (iVar6 != 0) {
      uVar16 = (ulonglong)((int)uVar16 - 1);
      iVar6 = 0;
      lVar11 = alStack_1038[uVar16];
      if (*(char *)(lVar11 + 0xe) != '\0') {
        do {
          lVar10 = *(longlong *)(lVar11 + 0x10 + (longlong)iVar6 * 8);
          if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
            alStack_1038[uVar16] = lVar10;
            uVar16 = (ulonglong)((int)uVar16 + 1);
            uVar18 = (ulonglong)((int)uVar18 + 1);
            *(undefined1 *)(lVar10 + 0xd) = 1;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < (int)(uint)*(byte *)(lVar11 + 0xe));
      }
      iVar6 = (int)uVar16;
    }
    lVar11 = 0;
    do {
      lVar10 = lVar11 * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 1) * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 2) * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 3) * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar11 = lVar11 + 4;
    } while (lVar11 != 0x200);
    local_1098 = sVar22;
    FUN_140001010("collect marked=%u freed=%u live=%u bytes=%llu\n",uVar18,uVar19,pFVar15);
    _File = pFVar15;
    goto LAB_140001af2;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001ac0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_140003358)[lVar11]) goto LAB_140001b43;
  }
  if (uVar16 == 1) {
    _File = DAT_140013900;
    FUN_140001010("stat live=%u bytes=%llu barriers=%llu\n",pFVar15,sVar22,DAT_140013900);
LAB_140001af2:
    pFVar15 = (FILE *)(ulonglong)DAT_140013918;
    sVar22 = DAT_140013908;
LAB_140001aff:
    _Memory = local_1088;
    if (sVar20 <= uVar21) goto LAB_140001b5b;
    goto LAB_140001191;
  }
LAB_140001b43:
  pcVar14 = "ERR cmd";
LAB_140001b4a:
  puts(pcVar14);
  _Memory = local_1088;
  goto LAB_140001b5b;
}

// ---- 0x140001BA0 FUN_140001ba0 (size=30) ----

void FUN_140001ba0(longlong param_1)

{
  if ((param_1 == DAT_140005000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001e50();
  return;
}

// ---- 0x140001BC0 FUN_140001bc0 (size=182) ----

void FUN_140001bc0(void)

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
  uVar5 = FUN_14000215c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002150();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000229c();
    atexit(FUN_1400022e0);
    uVar7 = FUN_140002154();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002164();
      bVar2 = FUN_1400021a8();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002150);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002150();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002174();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002150();
      uVar5 = thunk_FUN_140002150();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400021c4(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001C80 FUN_140001c80 (size=16) ----

undefined8 FUN_140001c80(void)

{
  FUN_14000218c();
  return 0;
}

// ---- 0x140001C90 FUN_140001c90 (size=25) ----

void FUN_140001c90(void)

{
  ulonglong uVar1;
  
  FUN_140002228();
  uVar1 = FUN_140002150();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001CAC FUN_140001cac (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_140001cac(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar8;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140001e94(1);
  if ((char)uVar4 == '\0') {
    FUN_1400021c4(7);
  }
  else {
    bVar1 = false;
    uVar8 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_140005080 != 1) {
      if (DAT_140005080 == 0) {
        DAT_140005080 = 1;
        iVar3 = _initterm_e(&DAT_1400031f8,&DAT_140003210);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e0,&DAT_1400031f0);
        DAT_140005080 = 2;
      }
      else {
        bVar1 = true;
        uVar8 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_1400021b4();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001f5c((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar8);
      }
      plVar5 = (longlong *)FUN_1400021bc();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001f5c((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      iVar3 = FUN_140001070();
      bVar2 = FUN_1400021d4();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return iVar3;
      }
      goto LAB_140001e18;
    }
  }
  FUN_1400021c4(7);
LAB_140001e18:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001E30 entry (size=18) ----

void entry(void)

{
  FUN_140002098();
  FUN_140001cac();
  return;
}

// ---- 0x140001E50 FUN_140001e50 (size=8) ----

void FUN_140001e50(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001E58 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001e86:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140005088 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140005088;
        pvVar1 = DAT_140005088;
      }
      DAT_140005088 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001e86;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001E94 FUN_140001e94 (size=58) ----

longlong FUN_140001e94(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140005090 = 1;
  }
  FUN_14000231c();
  cVar1 = FUN_140002174();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002174();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002174();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001ED0 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_140005091 == '\0') {
    if (1 < param_1) {
      FUN_1400021c4(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_140005098 = 0xffffffffffffffff;
      uRam00000001400050a0 = 0xffffffffffffffff;
      _DAT_1400050a8 = 0xffffffffffffffff;
      _DAT_1400050b0 = 0xffffffffffffffff;
      uRam00000001400050b8 = 0xffffffffffffffff;
      _DAT_1400050c0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_140005098);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400050b0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_140005091 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140001F5C FUN_140001f5c (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001fe9) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140001f5c(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001fd2;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001fd2:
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

// ---- 0x140001FF4 __scrt_release_startup_lock (size=36) ----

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
    DAT_140005088 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002018 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140005090 == '\0') || (param_2 == '\0')) {
    FUN_140002174();
    FUN_140002174();
  }
  return 1;
}

// ---- 0x140002044 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_140005098 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140005098);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002080 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002098 FUN_140002098 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002098(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140005000 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140005000 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140005000 == 0x2b992ddfa232) {
      DAT_140005000 = 0x2b992ddfa233;
    }
  }
  _DAT_140005040 = ~DAT_140005000;
  return;
}

// ---- 0x140002150 FUN_140002150 (size=3) ----

undefined8 FUN_140002150(void)

{
  return 0;
}

// ---- 0x140002154 FUN_140002154 (size=6) ----

undefined8 FUN_140002154(void)

{
  return 1;
}

// ---- 0x14000215C FUN_14000215c (size=6) ----

undefined8 FUN_14000215c(void)

{
  return 0x4000;
}

// ---- 0x140002164 FUN_140002164 (size=14) ----

void FUN_140002164(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000216b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050d0);
  return;
}

// ---- 0x140002174 FUN_140002174 (size=3) ----

undefined1 FUN_140002174(void)

{
  return 1;
}

// ---- 0x140002180 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002184 FUN_140002184 (size=8) ----

undefined * FUN_140002184(void)

{
  return &DAT_1400050e0;
}

// ---- 0x14000218C FUN_14000218c (size=27) ----

void FUN_14000218c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002184();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400021A8 FUN_1400021a8 (size=12) ----

bool FUN_1400021a8(void)

{
  return DAT_14000504c == 0;
}

// ---- 0x1400021B4 FUN_1400021b4 (size=8) ----

undefined * FUN_1400021b4(void)

{
  return &DAT_140013928;
}

// ---- 0x1400021BC FUN_1400021bc (size=8) ----

undefined * FUN_1400021bc(void)

{
  return &DAT_140013920;
}

// ---- 0x1400021C4 FUN_1400021c4 (size=5) ----

void FUN_1400021c4(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400021D4 FUN_1400021d4 (size=82) ----

bool FUN_1400021d4(void)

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

// ---- 0x140002228 FUN_140002228 (size=14) ----

void FUN_140002228(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000222f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002240);
  return;
}

// ---- 0x140002240 FUN_140002240 (size=90) ----

undefined8 FUN_140002240(undefined8 *param_1)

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

// ---- 0x14000229C FUN_14000229c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000229c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003878; puVar1 < &DAT_140003878; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400022E0 FUN_1400022e0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400022e0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003888; puVar1 < &DAT_140003888; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000231C FUN_14000231c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002407) */
/* WARNING: Removing unreachable block (ram,0x0001400023f7) */
/* WARNING: Removing unreachable block (ram,0x0001400023d2) */
/* WARNING: Removing unreachable block (ram,0x000140002356) */
/* WARNING: Removing unreachable block (ram,0x000140002334) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000231c(void)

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
    _DAT_140005058 = 0x8000;
    _DAT_140005060 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400050ec = DAT_1400050ec | 1;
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
      DAT_1400050ec = DAT_1400050ec | 2;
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
  _DAT_140005050 = 1;
  DAT_140005054 = 2;
  uVar7 = DAT_140005068 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005050 = 2;
    DAT_140005054 = 6;
    uVar7 = DAT_140005068 & 0xffffffffffffffee;
  }
  DAT_140005068 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005050 = 3;
      uVar5 = DAT_140005054 | 8;
      uVar7 = DAT_140005068;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005050 = 5;
        uVar5 = DAT_140005054 | 0x28;
        uVar7 = DAT_140005068 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140005054 = DAT_140005054 | 0x68;
          _DAT_140005050 = 6;
          uVar5 = DAT_140005054;
          uVar7 = DAT_140005068 & 0xffffffffffffffd9;
        }
      }
      DAT_140005068 = uVar7;
      DAT_140005054 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005068 = DAT_140005068 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_1400050f0 = uVar8 & 0x400ff;
        DAT_140005068 = DAT_140005068 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400050f0) {
          DAT_140005068 = DAT_140005068 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005068 = DAT_140005068 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400025B8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005070 != 0;
}

// ---- 0x140002674 FUN_140002674 (size=29) ----

undefined8 FUN_140002674(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_140002694(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140002694 FUN_140002694 (size=99) ----

void FUN_140002694(ulonglong param_1,longlong param_2,uint *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  uVar2 = param_1;
  if ((*param_3 & 4) != 0) {
    uVar2 = (longlong)(int)param_3[1] + param_1 & (longlong)(int)-param_3[2];
  }
  uVar1 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8);
  if ((*(byte *)(uVar1 + 3 + *(longlong *)(param_2 + 8)) & 0xf) != 0) {
    param_1 = ((ulonglong)*(byte *)(uVar1 + 3 + *(longlong *)(param_2 + 8)) & 0xfffffff0) + param_1;
  }
  FUN_140001ba0(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140002710 __chkstk (size=78) ----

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

// ---- 0x140002790 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002790. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400027B6 FUN_1400027b6 (size=29) ----

void FUN_1400027b6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400027D4 FUN_1400027d4 (size=23) ----

bool FUN_1400027d4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
