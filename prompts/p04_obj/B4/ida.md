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
- Variant: `B4`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p04_obj / B4

## File
- binary: `p04_obj.exe`
- sha256: `e84fd9295ee256952efd91a6d47f41ff1809e900e1c5e9a859c710d0b6989099`
- size: 14848 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2370 (VA 0x140002370)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1CAC | 0x1E00 | 5.937 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x107E | 0x1200 | 3.937 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x190 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x1B0 | 0x200 | 3.322 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x30 | 0x200 | 0.661 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `_set_new_mode`, `malloc`, `free`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `fread`, `__acrt_iob_func`, `__stdio_common_vfprintf`, `_set_fmode`, `puts`, `__p__commode`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoll`
- **api-ms-win-crt-runtime-l1-1-0.dll** (19): `_configure_narrow_argv`, `_set_app_type`, `_seh_filter_exe`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_errno`, `_initialize_narrow_environment`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`, `_get_initial_narrow_environment`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140005000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140003238, count 18)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

151 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `P<` |
| 0x140003008 | .rdata | ascii | `j<` |
| 0x140003050 | .rdata | ascii | `4=` |
| 0x140003058 | .rdata | ascii | `t@` |
| 0x140003088 | .rdata | ascii | `l=` |
| 0x140003090 | .rdata | ascii | `d=` |
| 0x1400030D8 | .rdata | ascii | `d>` |
| 0x1400030E0 | .rdata | ascii | `p>` |
| 0x1400030E8 | .rdata | ascii | `~>` |
| 0x1400030F8 | .rdata | ascii | `v?` |
| 0x140003130 | .rdata | ascii | ` >` |
| 0x140003138 | .rdata | ascii | `0?` |
| 0x140003140 | .rdata | ascii | `L?` |
| 0x140003148 | .rdata | ascii | `h?` |
| 0x140003150 | .rdata | ascii | `B>` |
| 0x140003168 | .rdata | ascii | `v=` |
| 0x140003188 | .rdata | ascii | ` ?` |
| 0x140003198 | .rdata | ascii | `H@` |
| 0x1400031B8 | .rdata | ascii | `P,` |
| 0x1400031C0 | .rdata | ascii | `p,` |
| 0x1400031C8 | .rdata | ascii | `p,` |
| 0x1400031D8 | .rdata | ascii | `0,` |
| 0x140003268 | .rdata | ascii | `p#` |
| 0x140003274 | .rdata | ascii | `p'` |
| 0x14000327C | .rdata | ascii | `0,` |
| 0x140003290 | .rdata | ascii | `scale` |
| 0x140003298 | .rdata | ascii | `offset` |
| 0x1400032A0 | .rdata | ascii | `accum` |
| 0x1400032A8 | .rdata | ascii | `mix` |
| 0x1400032B0 | .rdata | ascii | `ERR mem` |
| 0x1400032B8 | .rdata | ascii | `new` |
| 0x1400032C0 | .rdata | ascii | `ERR cmd` |
| 0x1400032C8 | .rdata | ascii | `ERR handle` |
| 0x1400032D8 | .rdata | ascii | `new %d %s` |
| 0x1400032E4 | .rdata | ascii | `step` |
| 0x1400032F0 | .rdata | ascii | `%lld step %lld` |
| 0x140003300 | .rdata | ascii | `reset` |
| 0x140003308 | .rdata | ascii | `%lld reset` |
| 0x140003314 | .rdata | ascii | `info` |
| 0x140003320 | .rdata | ascii | `%lld %s refs=%u` |
| 0x140003338 | .rdata | ascii | `release` |
| 0x140003340 | .rdata | ascii | `release %lld freed=%d live=%u` |
| 0x140003360 | .rdata | ascii | `stats` |
| 0x140003368 | .rdata | ascii | `stats live=%u slots=%d` |
| 0x140003400 | .rdata | ascii | `82` |
| 0x1400035A0 | .rdata | ascii | `K%` |
| 0x1400035B0 | .rdata | ascii | `f*` |
| 0x1400035D0 | .rdata | ascii | `v,` |
| 0x1400038D0 | .rdata | ascii | `!u` |
| 0x1400038D4 | .rdata | ascii | `udZ` |
| 0x140003909 | .rdata | ascii | `dZ` |
| 0x14000395C | .rdata | ascii | `v,` |
| 0x140003964 | .rdata | ascii | `N#` |
| 0x140003968 | .rdata | ascii | `\`#` |
| 0x14000396C | .rdata | ascii | `v,` |
| 0x140003990 | .rdata | ascii | `-%` |
| 0x140003998 | .rdata | ascii | `-%` |
| 0x1400039FC | .rdata | ascii | `R=` |
| 0x140003A00 | .rdata | ascii | `@0` |
| 0x140003A04 | .rdata | ascii | ` ;` |
| 0x140003A14 | .rdata | ascii | `x0` |
| 0x140003A28 | .rdata | ascii | `\`1` |
| 0x140003A3C | .rdata | ascii | `h0` |
| 0x140003A40 | .rdata | ascii | `h;` |
| 0x140003A54 | .rdata | ascii | `X;` |
| 0x140003A68 | .rdata | ascii | `H;` |
| 0x140003A74 | .rdata | ascii | `&@` |
| 0x140003A7C | .rdata | ascii | `@<` |
| 0x140003A88 | .rdata | ascii | `R@` |
| 0x140003AA8 | .rdata | ascii | `P<` |
| 0x140003AB0 | .rdata | ascii | `j<` |
| 0x140003AF8 | .rdata | ascii | `4=` |
| 0x140003B00 | .rdata | ascii | `t@` |
| 0x140003B30 | .rdata | ascii | `l=` |
| 0x140003B38 | .rdata | ascii | `d=` |
| 0x140003B80 | .rdata | ascii | `d>` |
| 0x140003B88 | .rdata | ascii | `p>` |
| 0x140003B90 | .rdata | ascii | `~>` |
| 0x140003BA0 | .rdata | ascii | `v?` |
| 0x140003BD8 | .rdata | ascii | ` >` |
| 0x140003BE0 | .rdata | ascii | `0?` |
| 0x140003BE8 | .rdata | ascii | `L?` |
| 0x140003BF0 | .rdata | ascii | `h?` |
| 0x140003BF8 | .rdata | ascii | `B>` |
| 0x140003C10 | .rdata | ascii | `v=` |
| 0x140003C30 | .rdata | ascii | ` ?` |
| 0x140003C40 | .rdata | ascii | `H@` |
| 0x140003C52 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003C6C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003C82 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C98 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003CB2 | .rdata | ascii | `InitializeSListHead` |
| 0x140003CC8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003CE6 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003CF8 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003D08 | .rdata | ascii | `__C_specific_handler` |
| 0x140003D20 | .rdata | ascii | `__current_exception` |
| 0x140003D36 | .rdata | ascii | `__current_exception_context` |
| 0x140003D52 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003D66 | .rdata | ascii | `free` |
| 0x140003D6E | .rdata | ascii | `malloc` |
| 0x140003D78 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003D8A | .rdata | ascii | `realloc` |
| 0x140003D90 | .rdata | utf16 | `cc` |
| 0x140003D94 | .rdata | ascii | `strtoll` |
| 0x140003D9E | .rdata | ascii | `puts` |
| 0x140003DA6 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003DBC | .rdata | utf16 | `f!` |
| 0x140003DC0 | .rdata | ascii | `_errno` |
| 0x140003DCA | .rdata | ascii | `fread` |
| 0x140003DCE | .rdata | utf16 | `d@` |
| 0x140003DD2 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003DE0 | .rdata | utf16 | `eB` |
| 0x140003DE4 | .rdata | ascii | `_set_app_type` |
| 0x140003DF4 | .rdata | ascii | `__setusermatherr` |
| 0x140003E08 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003E22 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003E44 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003E62 | .rdata | utf16 | `t6` |
| 0x140003E66 | .rdata | ascii | `_initterm` |
| 0x140003E6E | .rdata | utf16 | `m7` |
| 0x140003E72 | .rdata | ascii | `_initterm_e` |
| 0x140003E7C | .rdata | utf16 | `eU` |
| 0x140003E80 | .rdata | ascii | `exit` |
| 0x140003E88 | .rdata | ascii | `_exit` |
| 0x140003E8C | .rdata | utf16 | `tT` |
| 0x140003E90 | .rdata | ascii | `_set_fmode` |
| 0x140003E9E | .rdata | ascii | `__p___argc` |
| 0x140003EAC | .rdata | ascii | `__p___argv` |
| 0x140003EBA | .rdata | ascii | `_cexit` |
| 0x140003EC4 | .rdata | ascii | `_c_exit` |
| 0x140003ECA | .rdata | utf16 | `t=` |
| 0x140003ECE | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003EFC | .rdata | ascii | `_configthreadlocale` |
| 0x140003F12 | .rdata | ascii | `_set_new_mode` |
| 0x140003F22 | .rdata | ascii | `__p__commode` |
| 0x140003F32 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003F4E | .rdata | ascii | `_register_onexit_function` |
| 0x140003F6A | .rdata | ascii | `_crt_atexit` |
| 0x140003F74 | .rdata | utf16 | `tg` |
| 0x140003F78 | .rdata | ascii | `terminate` |
| 0x140003F82 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003FA2 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003FC2 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003FE4 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004006 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004026 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x14000404A | .rdata | ascii | `strlen` |
| 0x140004052 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004076 | .rdata | ascii | `memcpy` |
| 0x140005041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  503c0000 00000000 6a3c0000 00000000
140003010  803c0000 00000000 963c0000 00000000
140003020  b03c0000 00000000 c63c0000 00000000
140003030  e43c0000 00000000 00000000 00000000
140003040  063d0000 00000000 1e3d0000 00000000
140003050  343d0000 00000000 74400000 00000000
140003060  00000000 00000000 923d0000 00000000
140003070  00000000 00000000 883d0000 00000000
140003080  103f0000 00000000 6c3d0000 00000000
140003090  643d0000 00000000 00000000 00000000
1400030A0  fa3e0000 00000000 00000000 00000000
1400030B0  f23d0000 00000000 00000000 00000000
1400030C0  063e0000 00000000 e23d0000 00000000
1400030D0  d03d0000 00000000 643e0000 00000000
1400030E0  703e0000 00000000 7e3e0000 00000000
1400030F0  863e0000 00000000 763f0000 00000000
140003100  9c3e0000 00000000 aa3e0000 00000000
140003110  b83e0000 00000000 c23e0000 00000000
140003120  cc3e0000 00000000 be3d0000 00000000
140003130  203e0000 00000000 303f0000 00000000
140003140  4c3f0000 00000000 683f0000 00000000
140003150  423e0000 00000000 00000000 00000000
140003160  c83d0000 00000000 763d0000 00000000
140003170  a43d0000 00000000 8e3e0000 00000000
140003180  9c3d0000 00000000 203f0000 00000000
140003190  00000000 00000000 48400000 00000000
1400031A0  00000000 00000000 10100040 01000000
1400031B0  10100040 01000000 502c0040 01000000
1400031C0  702c0040 01000000 702c0040 01000000
1400031D0  00000000 00000000 302c0040 01000000
1400031E0  00000000 00000000 d0210040 01000000
1400031F0  00000000 00000000 00000000 00000000
140003200  00210040 01000000 c0210040 01000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00100000 10100000
140003240  20100000 50100000 60100000 70100000
140003250  80100000 d0100000 10110000 00210000
140003260  c0210000 d0210000 70230000 90230000
140003270  90260000 70270000 10280000 302c0000
140003280  ffffffff ffffffff ffffffff ffffffff
140003290  7363616c 65000000 6f666673 65740000
1400032A0  61636375 6d000000 6d697800 00000000
1400032B0  45525220 6d656d00 6e657700 00000000
1400032C0  45525220 636d6400 45525220 68616e64
1400032D0  6c650000 00000000 6e657720 25642025
1400032E0  730a0000 73746570 00000000 00000000
1400032F0  256c6c64 20737465 7020256c 6c640a00
140003300  72657365 74000000 256c6c64 20726573
140003310  65740a00 696e666f 00000000 00000000
140003320  256c6c64 20257320 72656673 3d25750a
140003330  00000000 00000000 72656c65 61736500
140003340  72656c65 61736520 256c6c64 20667265
140003350  65643d25 64206c69 76653d25 750a0000
140003360  73746174 73000000 73746174 73206c69
140003370  76653d25 7520736c 6f74733d 25640a00
140003380  40010000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00500040 01000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  a8310040 01000000 b8310040 01000000
140003400  38320040 01000000 12000000 00000000
140003410  00750100 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  80350040 01000000 00000000 00000000
140003490  00000000 00000000 b0310040 01000000
1400034A0  c0310040 01000000 c8310040 01000000
1400034B0  d0310040 01000000 d8310040 01000000
1400034C0  00000000 00000000 00000000 00000000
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
140003590  b8350000 20000000 a5230000 bb230000
1400035A0  4b250000 a5290000 b4290000 162a0000
1400035B0  662a0000 bb2a0000 00100000 d0100000
1400035C0  00210000 000a0000 9c2b0000 83000000
1400035D0  762c0000 36000000 00000000 00000000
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
140003890  01060200 06320230 010f0600 0f640700
1400038A0  0f340600 0f320b70 011b0400 1b521770
1400038B0  16601530 19280700 17015400 08d006c0
1400038C0  04700330 02500000 9c2b0000 90020000
1400038D0  21750600 75645a00 17f45c00 08e45b00
1400038E0  40120000 df120000 b4380000 21000000
1400038F0  40120000 df120000 b4380000 21000600
140003900  00f45c00 00e45b00 00645a00 40120000
140003910  df120000 b4380000 21000400 00f45c00
140003920  00e45b00 40120000 df120000 b4380000
140003930  01000000 01040100 04420000 090f0600
140003940  0f640900 0f340800 0f520b70 002b0000
140003950  02000000 15220000 1a230000 762c0000
140003960  1a230000 4e230000 60230000 762c0000
140003970  1a230000 01060200 06320250 09040100
140003980  04220000 002b0000 01000000 a3240000
140003990  2d250000 942c0000 2d250000 01020100
1400039A0  02500000 010d0400 0d340a00 0d520650
1400039B0  010a0400 0a340600 0a320670 01140800
1400039C0  14640700 14540600 14340500 14121070
1400039D0  01000000 00000000 01000000 a83a0000
1400039E0  00000000 00000000 f83c0000 00300000
1400039F0  e83a0000 00000000 00000000 523d0000
140003A00  40300000 203b0000 00000000 00000000
140003A10  823f0000 78300000 083c0000 00000000
140003A20  00000000 a23f0000 60310000 103b0000
140003A30  00000000 00000000 c23f0000 68300000
140003A40  683b0000 00000000 00000000 e43f0000
140003A50  c0300000 583b0000 00000000 00000000
140003A60  06400000 b0300000 483b0000 00000000
140003A70  00000000 26400000 a0300000 403c0000
140003A80  00000000 00000000 52400000 98310000
140003A90  00000000 00000000 00000000 00000000
140003AA0  00000000 00000000 503c0000 00000000
140003AB0  6a3c0000 00000000 803c0000 00000000
140003AC0  963c0000 00000000 b03c0000 00000000
140003AD0  c63c0000 00000000 e43c0000 00000000
140003AE0  00000000 00000000 063d0000 00000000
140003AF0  1e3d0000 00000000 343d0000 00000000
140003B00  74400000 00000000 00000000 00000000
140003B10  923d0000 00000000 00000000 00000000
140003B20  883d0000 00000000 103f0000 00000000
140003B30  6c3d0000 00000000 643d0000 00000000
140003B40  00000000 00000000 fa3e0000 00000000
140003B50  00000000 00000000 f23d0000 00000000
140003B60  00000000 00000000 063e0000 00000000
140003B70  e23d0000 00000000 d03d0000 00000000
140003B80  643e0000 00000000 703e0000 00000000
140003B90  7e3e0000 00000000 863e0000 00000000
140003BA0  763f0000 00000000 9c3e0000 00000000
140003BB0  aa3e0000 00000000 b83e0000 00000000
140003BC0  c23e0000 00000000 cc3e0000 00000000
140003BD0  be3d0000 00000000 203e0000 00000000
140003BE0  303f0000 00000000 4c3f0000 00000000
140003BF0  683f0000 00000000 423e0000 00000000
140003C00  00000000 00000000 c83d0000 00000000
140003C10  763d0000 00000000 a43d0000 00000000
140003C20  8e3e0000 00000000 9c3d0000 00000000
140003C30  203f0000 00000000 00000000 00000000
140003C40  48400000 00000000 00000000 00000000
140003C50  80045175 65727950 6572666f 726d616e
140003C60  6365436f 756e7465 72004102 47657443
140003C70  75727265 6e745072 6f636573 73496400
140003C80  45024765 74437572 72656e74 54687265
140003C90  61644964 00001903 47657453 79737465
140003CA0  6d54696d 65417346 696c6554 696d6500
140003CB0  9903496e 69746961 6c697a65 534c6973
140003CC0  74486561 6400b705 53657455 6e68616e
140003CD0  646c6564 45786365 7074696f 6e46696c
140003CE0  74657200 a4024765 744d6f64 756c6548
140003CF0  616e646c 65570000 4b45524e 454c3332
140003D00  2e646c6c 00000800 5f5f435f 73706563
140003D10  69666963 5f68616e 646c6572 00001b00
140003D20  5f5f6375 7272656e 745f6578 63657074
140003D30  696f6e00 1c005f5f 63757272 656e745f
140003D40  65786365 7074696f 6e5f636f 6e746578
140003D50  74005643 52554e54 494d4531 34302e64
140003D60  6c6c0000 18006672 65650000 19006d61
140003D70  6c6c6f63 00000000 5f5f6163 72745f69
140003D80  6f625f66 756e6300 1a007265 616c6c6f
140003D90  63006300 73747274 6f6c6c00 93007075
140003DA0  74730000 03005f5f 73746469 6f5f636f
140003DB0  6d6d6f6e 5f766670 72696e74 66002100
140003DC0  5f657272 6e6f0000 83006672 65616400
140003DD0  40005f73 65685f66 696c7465 725f6578
140003DE0  65004200 5f736574 5f617070 5f747970
140003DF0  65000900 5f5f7365 74757365 726d6174
140003E00  68657272 00001800 5f636f6e 66696775
140003E10  72655f6e 6172726f 775f6172 67760000
140003E20  33005f69 6e697469 616c697a 655f6e61
140003E30  72726f77 5f656e76 69726f6e 6d656e74
140003E40  00002800 5f676574 5f696e69 7469616c
140003E50  5f6e6172 726f775f 656e7669 726f6e6d
140003E60  656e7400 36005f69 6e697474 65726d00
140003E70  37005f69 6e697474 65726d5f 65005500
140003E80  65786974 00002300 5f657869 74005400
140003E90  5f736574 5f666d6f 64650000 04005f5f
140003EA0  705f5f5f 61726763 00000500 5f5f705f
140003EB0  5f5f6172 67760000 16005f63 65786974
140003EC0  00001500 5f635f65 78697400 3d005f72
140003ED0  65676973 7465725f 74687265 61645f6c
140003EE0  6f63616c 5f657865 5f617465 7869745f
140003EF0  63616c6c 6261636b 00000800 5f636f6e
140003F00  66696774 68726561 646c6f63 616c6500
140003F10  16005f73 65745f6e 65775f6d 6f646500
140003F20  01005f5f 705f5f63 6f6d6d6f 64650000
140003F30  34005f69 6e697469 616c697a 655f6f6e
140003F40  65786974 5f746162 6c650000 3c005f72
140003F50  65676973 7465725f 6f6e6578 69745f66
140003F60  756e6374 696f6e00 1e005f63 72745f61
140003F70  74657869 74006700 7465726d 696e6174
140003F80  65006170 692d6d73 2d77696e 2d637274
140003F90  2d686561 702d6c31 2d312d30 2e646c6c
140003FA0  00006170 692d6d73 2d77696e 2d637274
140003FB0  2d737464 696f2d6c 312d312d 302e646c
140003FC0  6c006170 692d6d73 2d77696e 2d637274
140003FD0  2d636f6e 76657274 2d6c312d 312d302e
140003FE0  646c6c00 6170692d 6d732d77 696e2d63
140003FF0  72742d72 756e7469 6d652d6c 312d312d
140004000  302e646c 6c006170 692d6d73 2d77696e
140004010  2d637274 2d6d6174 682d6c31 2d312d30
140004020  2e646c6c 00006170 692d6d73 2d77696e
140004030  2d637274 2d6c6f63 616c652d 6c312d31
140004040  2d302e64 6c6c0000 8b007374 726c656e
140004050  00006170 692d6d73 2d77696e 2d637274
140004060  2d737472 696e672d 6c312d31 2d302e64
140004070  6c6c 00003c00 6d656d63 70790000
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
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400033F8 -> 1400031B8 "P,"  38320040 01000000
1400034A0 -> 1400031C0 "p,"  c8310040 01000000
1400034A8 -> 1400031C8 "p,"  d0310040 01000000
1400034B8 -> 1400031D8 "0,"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001959  mov rax,qword ptr [rbx]
14000195C  lea rdx,[rbp-80h]
140001960  mov rcx,rbx
140001963  mov rax,qword ptr [rax+18h]
140001967  call qword ptr [00000001400031B8h]
14000196D  lea rcx,[00000001400032B0h]
140001974  call qword ptr [0000000140003180h]
14000197A  mov r15d,5
140001980  jmp 00000001400020A0
140001985  test edx,edx
140001987  js 0000000140001938
140001989  mov qword ptr [rcx],rbx
14000198C  lea rcx,[00000001400032D8h]
140001993  inc dword ptr [rbp+0000000000000180h]
140001999  mov r8,qword ptr [rbx]
14000199C  mov r8,qword ptr [r8]
14000199F  call 00000001400011E0

140001A9D  cmp byte ptr [rcx],r15b
140001AA0  jne 000000014000208D
140001AA6  cmp rdi,3Fh
140001AAA  ja 0000000140002084
140001AB0  mov rcx,qword ptr [rbp+rdi*8-80h]
140001AB5  test rcx,rcx
140001AB8  je 0000000140002084
140001ABE  mov rax,qword ptr [rcx]
140001AC1  mov rdx,rsi
140001AC4  mov rax,qword ptr [rax+8]
140001AC8  call qword ptr [00000001400031B8h]
140001ACE  mov rdx,rdi
140001AD1  lea rcx,[00000001400032F0h]
140001AD8  mov r8,rax
140001ADB  call 00000001400011E0

140001B68  je 000000014000208D
140001B6E  cmp byte ptr [rcx],r15b
140001B71  jne 000000014000208D
140001B77  cmp rdi,3Fh
140001B7B  ja 0000000140002084
140001B81  mov rcx,qword ptr [rbp+rdi*8-80h]
140001B86  test rcx,rcx
140001B89  je 0000000140002084
140001B8F  mov rax,qword ptr [rcx]
140001B92  mov rax,qword ptr [rax+10h]
140001B96  call qword ptr [00000001400031B8h]
140001B9C  mov rdx,rdi
140001B9F  lea rcx,[0000000140003308h]
140001BA6  call 00000001400011E0

140001C27  je 000000014000208D
140001C2D  mov rcx,qword ptr [rsp+70h]
140001C32  cmp rcx,rbx
140001C35  je 000000014000208D
140001C3B  cmp byte ptr [rcx],r15b
140001C3E  jne 000000014000208D
140001C44  cmp rdi,3Fh
140001C48  ja 0000000140002084
140001C4E  mov r9,qword ptr [rbp+rdi*8-80h]
140001C53  test r9,r9
140001C56  je 0000000140002084
140001C5C  mov r8,qword ptr [r9]
140001C5F  lea rcx,[0000000140003320h]
140001C66  mov r9d,dword ptr [r9+8]
140001C6A  mov rdx,rdi
140001C6D  mov r8,qword ptr [r8]
140001C70  call 00000001400011E0

140001D44  mov dword ptr [rcx+8],eax
140001D47  jne 0000000140001D6C
140001D49  mov eax,dword ptr [rbp+0000000000000180h]
140001D4F  test eax,eax
140001D51  je 0000000140001D5B
140001D53  dec eax
140001D55  mov dword ptr [rbp+0000000000000180h],eax
140001D5B  mov rax,qword ptr [rcx]
140001D5E  lea rdx,[rbp-80h]
140001D62  mov rax,qword ptr [rax+18h]
140001D66  call qword ptr [00000001400031B8h]
140001D6C  mov r9d,dword ptr [rbp+0000000000000180h]
140001D73  lea rcx,[0000000140003340h]
140001D7A  mov r8d,ebx
140001D7D  mov rdx,rdi
140001D80  call 00000001400011E0

14000203E  je 0000000140002043
140002040  inc r8d
140002043  cmp qword ptr [rbp+0000000000000168h],r15
14000204A  je 000000014000204F
14000204C  inc r8d
14000204F  cmp qword ptr [rbp+0000000000000170h],r15
140002056  je 000000014000205B
140002058  inc r8d
14000205B  cmp qword ptr [rbp+0000000000000178h],r15
140002062  je 0000000140002067
140002064  inc r8d
140002067  mov edx,dword ptr [rbp+0000000000000180h]
14000206D  lea rcx,[0000000140003368h]
140002074  call 00000001400011E0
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
 * variant: B4
 * binary_sha256: e84fd9295ee256952efd91a6d47f41ff1809e900e1c5e9a859c710d0b6989099
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=12) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2)
{
  return **(_QWORD **)(a1 + 16) * a2;
}

// ---- 0x140001010 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140001020 sub_140001020 (size=42) ----
void __fastcall sub_140001020(void **a1)
{
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001050 sub_140001050 (size=11) ----
__int64 __fastcall sub_140001050(__int64 a1, __int64 a2)
{
  return a2 + **(_QWORD **)(a1 + 16);
}

// ---- 0x140001060 sub_140001060 (size=11) ----
__int64 __fastcall sub_140001060(__int64 a1, __int64 a2)
{
  __int64 v2; // rax

  v2 = *(_QWORD *)(a1 + 16);
  *(_QWORD *)v2 += a2;
  return *(_QWORD *)v2;
}

// ---- 0x140001070 sub_140001070 (size=12) ----
_QWORD *__fastcall sub_140001070(__int64 a1)
{
  _QWORD *result; // rax

  result = *(_QWORD **)(a1 + 16);
  *result = 0;
  return result;
}

// ---- 0x140001080 sub_140001080 (size=80) ----
__int64 __fastcall sub_140001080(__int64 a1, __int64 a2)
{
  _QWORD *v2; // rbx
  __int64 v4; // rdi

  v2 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 8LL))(*v2);
  return v4 + (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v2[1] + 8LL))(v2[1], a2);
}

// ---- 0x1400010D0 sub_1400010D0 (size=49) ----
__int64 __fastcall sub_1400010D0(__int64 a1)
{
  _QWORD *v1; // rbx

  v1 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v1 + 16LL))(*v1);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v1[1] + 16LL))(v1[1]);
}

// ---- 0x140001110 sub_140001110 (size=190) ----
void __fastcall sub_140001110(void **a1, __int64 a2)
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

// ---- 0x1400011E0 sub_1400011E0 (size=85) ----
int sub_1400011E0(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001240 main (size=3723) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r13
  unsigned __int64 v5; // r12
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  _OWORD *v9; // rax
  unsigned __int64 v10; // r14
  int v11; // r15d
  char *v12; // rdi
  __int64 i; // rcx
  unsigned __int64 v14; // rsi
  const char *v15; // rbx
  char *v16; // rax
  size_t v18; // rax
  __int64 v19; // rax
  char v20; // al
  __int64 v21; // rcx
  char v22; // al
  char *v23; // rdi
  __int64 v24; // rcx
  char v25; // al
  __int64 v26; // rcx
  char v27; // al
  char *v28; // rbx
  __int64 v29; // rsi
  const char **v30; // rax
  const char **v31; // rdi
  const char ***v32; // rbx
  const char **v33; // rax
  __int64 v34; // rcx
  char v35; // al
  const char **v36; // rax
  __int64 v37; // rcx
  char v38; // al
  char *v39; // rbx
  unsigned __int64 v40; // rdi
  char *v41; // rbx
  unsigned __int64 v42; // rsi
  char *v43; // rdi
  char *v44; // rsi
  const char **v45; // rax
  const char **v46; // r14
  bool v47; // zf
  int v48; // eax
  int v49; // eax
  int v50; // eax
  int v51; // eax
  int v52; // edx
  int v53; // eax
  int v54; // eax
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  unsigned __int64 v58; // rdi
  char *v59; // rbx
  __int64 v60; // rsi
  __int64 v61; // rcx
  __int64 v62; // rax
  __int64 v63; // rcx
  char v64; // al
  char *v65; // rbx
  unsigned __int64 v66; // rdi
  __int64 v67; // rcx
  __int64 v68; // rcx
  char v69; // al
  char *v70; // rbx
  unsigned __int64 v71; // rdi
  __int64 v72; // r9
  __int64 v73; // rcx
  char v74; // al
  char *v75; // rbx
  unsigned __int64 v76; // rdi
  _DWORD *v77; // rcx
  int v78; // eax
  _BOOL8 v79; // rbx
  int v80; // eax
  __int64 v81; // rcx
  char v82; // al
  int v83; // r8d
  const char *v84; // rcx
  char *Block; // [rsp+20h] [rbp-E0h]
  __int64 v86; // [rsp+28h] [rbp-D8h]
  __int64 v87; // [rsp+30h] [rbp-D0h]
  char *v88; // [rsp+38h] [rbp-C8h]
  char *String; // [rsp+40h] [rbp-C0h]
  char *v90; // [rsp+48h] [rbp-B8h]
  char *EndPtr[2]; // [rsp+70h] [rbp-90h] BYREF
  _QWORD v92[64]; // [rsp+80h] [rbp-80h] BYREF
  int v93; // [rsp+280h] [rbp+180h]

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
          goto LABEL_15;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = v92;
    v10 = 0;
    v86 = 0;
    v11 = 0;
    v12 = v4;
    Block = v4;
    for ( i = 4; i != 0; --i )
    {
      *v9 = 0;
      v9[1] = 0;
      v9[2] = 0;
      v9[3] = 0;
      v9[4] = 0;
      v9[5] = 0;
      v9[6] = 0;
      v9[7] = 0;
      v9 += 8;
    }
    v93 = 0;
    if ( v5 != 0 )
    {
      while ( 1 )
      {
        v14 = 0;
        v15 = &v12[v10];
        if ( v10 < v5 )
        {
          while ( 1 )
          {
            v16 = &v4[v10];
            v86 = ++v10;
            if ( *v16 == 10 )
              break;
            if ( v10 >= v5 )
              goto LABEL_17;
          }
          *v16 = 0;
          v86 = v10;
          Block = v12;
        }
LABEL_17:
        v18 = strlen(v15);
        if ( v18 != 0 && v15[v18 - 1] == 13 )
          v15[v18 - 1] = 0;
        v19 = 0;
        if ( *v15 != 0 )
        {
          do
          {
            if ( v15[v19] == 13 )
              v15[v19] = 0;
            ++v19;
          }
          while ( v15[v19] != 0 );
        }
        if ( *v15 != 0 )
        {
          do
          {
            if ( v14 >= 8 )
              break;
            while ( 1 )
            {
              v20 = *v15;
              if ( *v15 != 32 && v20 != 9 )
                break;
              ++v15;
            }
            if ( v20 == 0 )
              break;
            *(&v87 + v14++) = (__int64)v15;
            do
            {
              if ( v20 == 32 )
                break;
              if ( v20 == 9 )
                break;
              v20 = *++v15;
            }
            while ( v20 != 0 );
            if ( *v15 == 0 )
              break;
            *v15++ = 0;
          }
          while ( *v15 != 0 );
          if ( v14 != 0 )
            break;
        }
LABEL_308:
        if ( v10 >= v5 )
          goto LABEL_313;
      }
      v21 = 0;
      do
      {
        v22 = *(_BYTE *)(v87 + v21++);
        if ( v22 != aNew[v21 - 1] )
        {
          v55 = 0;
          do
          {
            v56 = *(_BYTE *)(v87 + v55++);
            if ( v56 != aStep[v55 - 1] )
            {
              v63 = 0;
              do
              {
                v64 = *(_BYTE *)(v87 + v63++);
                if ( v64 != aReset[v63 - 1] )
                {
                  v68 = 0;
                  do
                  {
                    v69 = *(_BYTE *)(v87 + v68++);
                    if ( v69 != aInfo[v68 - 1] )
                    {
                      v73 = 0;
                      do
                      {
                        v74 = *(_BYTE *)(v87 + v73++);
                        if ( v74 != aRelease[v73 - 1] )
                        {
                          v81 = 0;
                          while ( 1 )
                          {
                            v82 = *(_BYTE *)(v87 + v81++);
                            if ( v82 != aStats[v81 - 1] )
                              goto LABEL_311;
                            if ( v81 == 6 )
                            {
                              if ( v14 != 1 )
                                goto LABEL_311;
                              v83 = v92[0] != 0;
                              if ( v92[1] != 0 )
                                ++v83;
                              if ( v92[2] != 0 )
                                ++v83;
                              if ( v92[3] != 0 )
                                ++v83;
                              if ( v92[4] != 0 )
                                ++v83;
                              if ( v92[5] != 0 )
                                ++v83;
                              if ( v92[6] != 0 )
                                ++v83;
                              if ( v92[7] != 0 )
                                ++v83;
                              if ( v92[8] != 0 )
                                ++v83;
                              if ( v92[9] != 0 )
                                ++v83;
                              if ( v92[10] != 0 )
                                ++v83;
                              if ( v92[11] != 0 )
                                ++v83;
                              if ( v92[12] != 0 )
                                ++v83;
                              if ( v92[13] != 0 )
                                ++v83;
                              if ( v92[14] != 0 )
                                ++v83;
                              if ( v92[15] != 0 )
                                ++v83;
                              if ( v92[16] != 0 )
                                ++v83;
                              if ( v92[17] != 0 )
                                ++v83;
                              if ( v92[18] != 0 )
                                ++v83;
                              if ( v92[19] != 0 )
                                ++v83;
                              if ( v92[20] != 0 )
                                ++v83;
                              if ( v92[21] != 0 )
                                ++v83;
                              if ( v92[22] != 0 )
                                ++v83;
                              if ( v92[23] != 0 )
                                ++v83;
                              if ( v92[24] != 0 )
                                ++v83;
                              if ( v92[25] != 0 )
                                ++v83;
                              if ( v92[26] != 0 )
                                ++v83;
                              if ( v92[27] != 0 )
                                ++v83;
                              if ( v92[28] != 0 )
                                ++v83;
                              if ( v92[29] != 0 )
                                ++v83;
                              if ( v92[30] != 0 )
                                ++v83;
                              if ( v92[31] != 0 )
                                ++v83;
                              if ( v92[32] != 0 )
                                ++v83;
                              if ( v92[33] != 0 )
                                ++v83;
                              if ( v92[34] != 0 )
                                ++v83;
                              if ( v92[35] != 0 )
                                ++v83;
                              if ( v92[36] != 0 )
                                ++v83;
                              if ( v92[37] != 0 )
                                ++v83;
                              if ( v92[38] != 0 )
                                ++v83;
                              if ( v92[39] != 0 )
                                ++v83;
                              if ( v92[40] != 0 )
                                ++v83;
                              if ( v92[41] != 0 )
                                ++v83;
                              if ( v92[42] != 0 )
                                ++v83;
                              if ( v92[43] != 0 )
                                ++v83;
                              if ( v92[44] != 0 )
                                ++v83;
                              if ( v92[45] != 0 )
                                ++v83;
                              if ( v92[46] != 0 )
                                ++v83;
                              if ( v92[47] != 0 )
                                ++v83;
                              if ( v92[48] != 0 )
                                ++v83;
                              if ( v92[49] != 0 )
                                ++v83;
                              if ( v92[50] != 0 )
                                ++v83;
                              if ( v92[51] != 0 )
                                ++v83;
                              if ( v92[52] != 0 )
                                ++v83;
                              if ( v92[53] != 0 )
                                ++v83;
                              if ( v92[54] != 0 )
                                ++v83;
                              if ( v92[55] != 0 )
                                ++v83;
                              if ( v92[56] != 0 )
                                ++v83;
                              if ( v92[57] != 0 )
                                ++v83;
                              if ( v92[58] != 0 )
                                ++v83;
                              if ( v92[59] != 0 )
                                ++v83;
                              if ( v92[60] != 0 )
                                ++v83;
                              if ( v92[61] != 0 )
                                ++v83;
                              if ( v92[62] != 0 )
                                ++v83;
                              if ( v92[63] != 0 )
                                ++v83;
                              sub_1400011E0("stats live=%u slots=%d\n", v93, v83);
                              goto LABEL_308;
                            }
                          }
                        }
                      }
                      while ( v73 != 8 );
                      if ( v14 != 2 )
                        goto LABEL_311;
                      v75 = v88;
                      EndPtr[0] = nullptr;
                      if ( v88 == nullptr )
                        goto LABEL_311;
                      if ( *v88 == 0 )
                        goto LABEL_311;
                      *errno() = 0;
                      v76 = strtoll(v75, EndPtr, 10);
                      if ( *errno() == 34 || EndPtr[0] == v75 || *EndPtr[0] != 0 )
                        goto LABEL_311;
                      if ( v76 > 0x3F )
                        goto LABEL_310;
                      v77 = (_DWORD *)v92[v76];
                      if ( v77 == nullptr )
                        goto LABEL_310;
                      v92[v76] = 0;
                      v78 = v77[2];
                      v79 = v78 == 1;
                      if ( v78 != 0 )
                      {
                        v80 = v78 - 1;
                        v77[2] = v80;
                        if ( v80 == 0 )
                        {
                          if ( v93 != 0 )
                            --v93;
                          (*(void (__fastcall **)(_DWORD *, _QWORD *))(*(_QWORD *)v77 + 24LL))(v77, v92);
                        }
                      }
                      sub_1400011E0("release %lld freed=%d live=%u\n", v76, v79, v93);
                      v12 = Block;
                      goto LABEL_308;
                    }
                  }
                  while ( v68 != 5 );
                  if ( v14 != 2 )
                    goto LABEL_311;
                  v70 = v88;
                  EndPtr[0] = nullptr;
                  if ( v88 == nullptr )
                    goto LABEL_311;
                  if ( *v88 == 0 )
                    goto LABEL_311;
                  *errno() = 0;
                  v71 = strtoll(v70, EndPtr, 10);
                  if ( *errno() == 34 || EndPtr[0] == v70 || *EndPtr[0] != 0 )
                    goto LABEL_311;
                  if ( v71 <= 0x3F )
                  {
                    v72 = v92[v71];
                    if ( v72 != 0 )
                    {
                      sub_1400011E0("%lld %s refs=%u\n", v71, **(const char ***)v72, *(_DWORD *)(v72 + 8));
                      v12 = Block;
                      goto LABEL_308;
                    }
                  }
                  goto LABEL_310;
                }
              }
              while ( v63 != 6 );
              if ( v14 != 2 )
                goto LABEL_311;
              v65 = v88;
              EndPtr[0] = nullptr;
              if ( v88 == nullptr )
                goto LABEL_311;
              if ( *v88 == 0 )
                goto LABEL_311;
              *errno() = 0;
              v66 = strtoll(v65, EndPtr, 10);
              if ( *errno() == 34 || EndPtr[0] == v65 || *EndPtr[0] != 0 )
                goto LABEL_311;
              if ( v66 <= 0x3F )
              {
                v67 = v92[v66];
                if ( v67 != 0 )
                {
                  (*(void (__fastcall **)(__int64))(*(_QWORD *)v67 + 16LL))(v67);
                  sub_1400011E0("%lld reset\n", v66);
                  v12 = Block;
                  goto LABEL_308;
                }
              }
LABEL_310:
              v84 = "ERR handle";
              goto LABEL_312;
            }
          }
          while ( v55 != 5 );
          if ( v14 == 3 )
          {
            v57 = v88;
            EndPtr[0] = nullptr;
            if ( v88 != nullptr && *v88 != 0 )
            {
              *errno() = 0;
              v58 = strtoll(v57, EndPtr, 10);
              if ( *errno() != 34 && EndPtr[0] != v57 && *EndPtr[0] == 0 )
              {
                v59 = String;
                EndPtr[0] = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *errno() = 0;
                  v60 = strtoll(v59, EndPtr, 10);
                  if ( *errno() != 34 && EndPtr[0] != v59 && *EndPtr[0] == 0 )
                  {
                    if ( v58 <= 0x3F )
                    {
                      v61 = v92[v58];
                      if ( v61 != 0 )
                      {
                        v62 = (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v61 + 8LL))(v61, v60);
                        sub_1400011E0("%lld step %lld\n", v58, v62);
                        v12 = Block;
                        goto LABEL_308;
                      }
                    }
                    goto LABEL_310;
                  }
                }
              }
            }
          }
          goto LABEL_311;
        }
      }
      while ( v21 != 4 );
      if ( v14 >= 2 )
      {
        v23 = v88;
        v24 = 0;
        do
        {
          v25 = v88[v24++];
          if ( v25 != aScale[v24 - 1] )
          {
            v26 = 0;
            while ( 1 )
            {
              v27 = v88[v26++];
              if ( v27 != aOffset[v26 - 1] )
                break;
              if ( v26 == 7 )
                goto LABEL_48;
            }
            v34 = 0;
            do
            {
              v35 = v88[v34++];
              if ( v35 != aAccum[v34 - 1] )
              {
                v37 = 0;
                while ( 1 )
                {
                  v38 = v88[v37++];
                  if ( v38 != aMix[v37 - 1] )
                    goto LABEL_311;
                  if ( v37 == 4 )
                  {
                    if ( v14 != 4 )
                      goto LABEL_311;
                    v39 = String;
                    EndPtr[0] = nullptr;
                    if ( String == nullptr )
                      goto LABEL_311;
                    if ( *String == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v40 = strtoll(v39, EndPtr, 10);
                    if ( *errno() == 34 )
                      goto LABEL_311;
                    if ( EndPtr[0] == v39 )
                      goto LABEL_311;
                    if ( *EndPtr[0] != 0 )
                      goto LABEL_311;
                    v41 = v90;
                    EndPtr[0] = nullptr;
                    if ( v90 == nullptr )
                      goto LABEL_311;
                    if ( *v90 == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v42 = strtoll(v41, EndPtr, 10);
                    if ( *errno() == 34 || EndPtr[0] == v41 || *EndPtr[0] != 0 )
                      goto LABEL_311;
                    if ( v40 > 0x3F )
                      goto LABEL_310;
                    if ( v42 > 0x3F )
                      goto LABEL_310;
                    v43 = (char *)v92[v40];
                    if ( v43 == nullptr )
                      goto LABEL_310;
                    v44 = (char *)v92[v42];
                    if ( v44 == nullptr )
                      goto LABEL_310;
                    v45 = (const char **)malloc(0x10u);
                    v46 = v45;
                    if ( v45 != nullptr )
                    {
                      *v45 = v43;
                      v45[1] = v44;
                      qword_140005118 = (__int64)"mix";
                      qword_140005120 = (__int64)sub_140001080;
                      qword_140005128 = (__int64)sub_1400010D0;
                      qword_140005130 = (__int64)sub_140001110;
                      v47 = (*((_DWORD *)v43 + 2))++ == -1;
                      if ( v47 )
                        *((_DWORD *)v43 + 2) = 1;
                      v47 = (*((_DWORD *)v44 + 2))++ == -1;
                      if ( v47 )
                        *((_DWORD *)v44 + 2) = 1;
                      v32 = (const char ***)malloc(0x18u);
                      if ( v32 != nullptr )
                      {
                        *((_DWORD *)v32 + 2) = 1;
                        *v32 = (const char **)&qword_140005118;
                        v32[2] = v46;
                      }
                      else
                      {
                        v48 = *((_DWORD *)v43 + 2);
                        if ( v48 != 0 )
                        {
                          v49 = v48 - 1;
                          *((_DWORD *)v43 + 2) = v49;
                          if ( v49 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v43 + 24LL))(v43, 0);
                        }
                        v50 = *((_DWORD *)v44 + 2);
                        if ( v50 != 0 )
                        {
                          v51 = v50 - 1;
                          *((_DWORD *)v44 + 2) = v51;
                          if ( v51 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v44 + 24LL))(v44, 0);
                        }
                        free(v46);
                      }
                    }
                    else
                    {
                      v32 = nullptr;
                    }
                    v10 = v86;
                    goto LABEL_107;
                  }
                }
              }
            }
            while ( v34 != 6 );
            if ( v14 != 2 )
              goto LABEL_311;
            v36 = (const char **)malloc(8u);
            v31 = v36;
            if ( v36 == nullptr )
            {
              v32 = nullptr;
              goto LABEL_107;
            }
            *v36 = nullptr;
            qword_140005138 = (__int64)"accum";
            qword_140005140 = (__int64)sub_140001060;
            qword_140005148 = (__int64)sub_140001070;
            qword_140005150 = (__int64)sub_140001020;
            v32 = (const char ***)malloc(0x18u);
            if ( v32 != nullptr )
            {
              *((_DWORD *)v32 + 2) = 1;
              *v32 = (const char **)&qword_140005138;
              v32[2] = v31;
              goto LABEL_107;
            }
            goto LABEL_71;
          }
        }
        while ( v24 != 6 );
LABEL_48:
        if ( v14 != 3 )
          goto LABEL_311;
        v28 = String;
        EndPtr[0] = nullptr;
        if ( String == nullptr )
          goto LABEL_311;
        if ( *String == 0 )
          goto LABEL_311;
        *errno() = 0;
        v29 = strtoll(v28, EndPtr, 10);
        if ( *errno() == 34 || EndPtr[0] == v28 || *EndPtr[0] != 0 )
          goto LABEL_311;
        if ( *v23 == 115 )
        {
          v30 = (const char **)malloc(8u);
          v31 = v30;
          if ( v30 == nullptr )
          {
            v32 = nullptr;
            goto LABEL_107;
          }
          *v30 = (const char *)v29;
          qword_1400050F8 = (__int64)"scale";
          qword_140005100 = (__int64)sub_140001000;
          qword_140005108 = (__int64)guard_check_icall_nop;
          qword_140005110 = (__int64)sub_140001020;
          v32 = (const char ***)malloc(0x18u);
          if ( v32 != nullptr )
          {
            *((_DWORD *)v32 + 2) = 1;
            *v32 = (const char **)&qword_1400050F8;
            v32[2] = v31;
            goto LABEL_107;
          }
        }
        else
        {
          v33 = (const char **)malloc(8u);
          v31 = v33;
          if ( v33 == nullptr )
          {
            v32 = nullptr;
            goto LABEL_107;
          }
          *v33 = (const char *)v29;
          qword_140005158 = (__int64)"offset";
          qword_140005160 = (__int64)sub_140001050;
          qword_140005168 = (__int64)guard_check_icall_nop;
          qword_140005170 = (__int64)sub_140001020;
          v32 = (const char ***)malloc(0x18u);
          if ( v32 != nullptr )
          {
            *((_DWORD *)v32 + 2) = 1;
            *v32 = (const char **)&qword_140005158;
            v32[2] = v31;
            goto LABEL_107;
          }
        }
LABEL_71:
        free(v31);
LABEL_107:
        if ( v32 != nullptr )
        {
          v52 = 0;
          while ( v92[v52] != 0 )
          {
            if ( ++v52 >= 64 )
              goto LABEL_111;
          }
          if ( v52 >= 0 )
          {
            v92[v52] = v32;
            ++v93;
            sub_1400011E0("new %d %s\n", v52, **v32);
            v12 = Block;
            goto LABEL_308;
          }
LABEL_111:
          v53 = *((_DWORD *)v32 + 2);
          if ( v53 != 0 )
          {
            v54 = v53 - 1;
            *((_DWORD *)v32 + 2) = v54;
            if ( v54 == 0 )
            {
              if ( v93 != 0 )
                --v93;
              ((void (__fastcall *)(const char ***, _QWORD *))(*v32)[3])(v32, v92);
            }
          }
        }
        puts("ERR mem");
        v11 = 5;
        goto LABEL_313;
      }
LABEL_311:
      v84 = "ERR cmd";
LABEL_312:
      puts(v84);
      v11 = 2;
    }
LABEL_313:
    free(Block);
    return v11;
  }
  else
  {
LABEL_15:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140002397 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400026FC nullsub_2 (size=1) ----
void nullsub_2()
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
