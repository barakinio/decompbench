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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=12) ----

longlong FUN_140001000(longlong param_1,longlong param_2)

{
  return param_2 * **(longlong **)(param_1 + 0x10);
}

// ---- 0x140001010 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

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

// ---- 0x140001050 FUN_140001050 (size=11) ----

longlong FUN_140001050(longlong param_1,longlong param_2)

{
  return **(longlong **)(param_1 + 0x10) + param_2;
}

// ---- 0x140001060 FUN_140001060 (size=11) ----

longlong FUN_140001060(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  *plVar1 = *plVar1 + param_2;
  return *plVar1;
}

// ---- 0x140001070 FUN_140001070 (size=12) ----

void FUN_140001070(longlong param_1)

{
  **(undefined8 **)(param_1 + 0x10) = 0;
  return;
}

// ---- 0x140001080 FUN_140001080 (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

longlong FUN_140001080(longlong param_1,undefined8 param_2)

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

// ---- 0x1400010D0 FUN_1400010d0 (size=49) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400010d0(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))();
                    /* WARNING: Could not recover jumptable at 0x000140002c50. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)puVar1[1] + 0x10))();
  return;
}

// ---- 0x140001110 FUN_140001110 (size=190) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001110(void *param_1,longlong param_2)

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
                    /* WARNING: Could not recover jumptable at 0x0001400011c7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x1400011D0 FUN_1400011d0 (size=8) ----

undefined * FUN_1400011d0(void)

{
  return &DAT_140005188;
}

// ---- 0x1400011E0 FUN_1400011e0 (size=85) ----

void FUN_1400011e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_1400011d0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001240 FUN_140001240 (size=3723) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001240(void)

{
  char *pcVar1;
  longlong *plVar2;
  char cVar3;
  int iVar4;
  void *pvVar5;
  void *pvVar6;
  FILE *_File;
  size_t sVar7;
  longlong *plVar8;
  int *piVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  longlong *_Memory;
  longlong lVar13;
  longlong lVar14;
  size_t sVar15;
  char *pcVar16;
  ulonglong uVar17;
  size_t sVar18;
  ulonglong uVar19;
  undefined1 auStack_2c8 [32];
  void *local_2a8;
  ulonglong local_2a0;
  longlong local_298;
  char *local_290;
  char *local_288;
  char *local_280;
  char *local_258 [2];
  longlong local_248 [64];
  uint local_48;
  ulonglong local_38;
  
  local_38 = DAT_140005000 ^ (ulonglong)auStack_2c8;
  sVar15 = 0x1000;
  pvVar5 = malloc(0x1000);
  if (pvVar5 != (void *)0x0) {
    sVar18 = 0;
    do {
      pvVar6 = pvVar5;
      if (sVar18 == sVar15) {
        sVar15 = sVar15 * 2;
        pvVar6 = realloc(pvVar5,sVar15);
        if (pvVar6 == (void *)0x0) {
          free(pvVar5);
          goto LAB_140001381;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)(sVar18 + (longlong)pvVar6),1,sVar15 - sVar18,_File);
      sVar18 = sVar18 + sVar7;
      pvVar5 = pvVar6;
    } while (sVar7 != 0);
    if (pvVar6 != (void *)0x0) {
      plVar8 = local_248;
      uVar19 = 0;
      local_2a0 = 0;
      lVar13 = 4;
      do {
        *plVar8 = 0;
        plVar8[1] = 0;
        plVar8[2] = 0;
        plVar8[3] = 0;
        plVar8[4] = 0;
        plVar8[5] = 0;
        plVar8[6] = 0;
        plVar8[7] = 0;
        plVar8[8] = 0;
        plVar8[9] = 0;
        plVar8[10] = 0;
        plVar8[0xb] = 0;
        plVar8[0xc] = 0;
        plVar8[0xd] = 0;
        plVar8[0xe] = 0;
        plVar8[0xf] = 0;
        plVar8 = plVar8 + 0x10;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      local_48 = 0;
      local_2a8 = pvVar6;
      if (sVar18 != 0) {
LAB_140001354:
        uVar17 = 0;
        pcVar16 = (char *)((longlong)pvVar5 + uVar19);
        do {
          if (sVar18 <= uVar19) goto LAB_1400013be;
          pcVar1 = (char *)(uVar19 + (longlong)pvVar6);
          uVar19 = uVar19 + 1;
          local_2a0 = uVar19;
        } while (*pcVar1 != '\n');
        *pcVar1 = '\0';
        local_2a8 = pvVar5;
LAB_1400013be:
        sVar15 = strlen(pcVar16);
        if ((sVar15 != 0) && (pcVar16[sVar15 - 1] == '\r')) {
          pcVar16[sVar15 - 1] = '\0';
        }
        lVar13 = 0;
        cVar3 = *pcVar16;
        while (cVar3 != '\0') {
          if (pcVar16[lVar13] == '\r') {
            pcVar16[lVar13] = '\0';
          }
          lVar13 = lVar13 + 1;
          cVar3 = pcVar16[lVar13];
        }
        if (*pcVar16 != '\0') {
          do {
            if (7 < uVar17) break;
            for (; (cVar3 = *pcVar16, cVar3 == ' ' || (cVar3 == '\t')); pcVar16 = pcVar16 + 1) {
            }
            if (cVar3 == '\0') break;
            (&local_298)[uVar17] = (longlong)pcVar16;
            uVar17 = uVar17 + 1;
            do {
              if ((cVar3 == ' ') || (cVar3 == '\t')) break;
              cVar3 = pcVar16[1];
              pcVar16 = pcVar16 + 1;
            } while (cVar3 != '\0');
            if (*pcVar16 == '\0') break;
            *pcVar16 = '\0';
            pcVar16 = pcVar16 + 1;
          } while (*pcVar16 != '\0');
          pcVar1 = local_288;
          pcVar16 = local_290;
          if (uVar17 == 0) goto LAB_140002079;
          lVar13 = 0;
          do {
            lVar14 = lVar13 + 1;
            if (*(char *)(local_298 + lVar13) != (&DAT_1400032b8)[lVar13]) {
              lVar13 = 0;
              goto LAB_1400019c0;
            }
            lVar13 = lVar14;
          } while (lVar14 != 4);
          if (1 < uVar17) {
            lVar13 = 0;
            do {
              lVar14 = lVar13 + 1;
              if (local_290[lVar13] != "scale"[lVar13]) {
                lVar13 = 0;
                goto LAB_1400014b0;
              }
              lVar13 = lVar14;
            } while (lVar14 != 6);
            goto LAB_1400014c7;
          }
          goto LAB_14000208d;
        }
        goto LAB_140002079;
      }
LAB_1400020a8:
      free(local_2a8);
      goto LAB_140001393;
    }
  }
LAB_140001381:
  puts("ERR mem");
LAB_140001393:
  FUN_1400020e0(local_38 ^ (ulonglong)auStack_2c8);
  return;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_1400019c0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != (&DAT_1400032e4)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001af3;
    }
  }
  if (((uVar17 == 3) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258,10);
    piVar9 = _errno();
    pcVar1 = local_288;
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) &&
       ((*local_258[0] == '\0' &&
        ((local_258[0] = (char *)0x0, local_288 != (char *)0x0 && (*local_288 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar10 = strtoll(pcVar1,local_258,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_258[0] != pcVar1 && (*local_258[0] == '\0')))) {
        if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0))
        {
          uVar10 = (**(code **)(*plVar8 + 8))(plVar8,uVar10);
          FUN_1400011e0("%lld step %lld\n",uVar17,uVar10,_File);
          pvVar5 = local_2a8;
          goto LAB_140002079;
        }
        goto LAB_140002084;
      }
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001af3:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != "reset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001bc0;
    }
  }
  if (((uVar17 == 2) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    uVar10 = 10;
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) && (*local_258[0] == '\0')) {
      if ((uVar17 < 0x40) && ((longlong *)local_248[uVar17] != (longlong *)0x0)) {
        (**(code **)(*(longlong *)local_248[uVar17] + 0x10))();
        FUN_1400011e0("%lld reset\n",uVar17,uVar10,_File);
        pvVar5 = local_2a8;
        goto LAB_140002079;
      }
LAB_140002084:
      pcVar16 = "ERR handle";
      goto LAB_140002094;
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_140001bc0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != (&DAT_140003314)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001c90;
    }
  }
  if (((uVar17 == 2) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) && (*local_258[0] == '\0')) {
      if ((uVar17 < 0x40) &&
         (puVar11 = (undefined8 *)local_248[uVar17], puVar11 != (undefined8 *)0x0)) {
        _File = (FILE *)(ulonglong)*(uint *)(puVar11 + 1);
        FUN_1400011e0("%lld %s refs=%u\n",uVar17,*(undefined8 *)*puVar11,_File);
        pvVar5 = local_2a8;
        goto LAB_140002079;
      }
      goto LAB_140002084;
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 8) {
LAB_140001c90:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != "release"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001da0;
    }
  }
  if (((uVar17 == 2) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) && (*local_258[0] == '\0')) {
      if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0)) {
        local_248[uVar17] = 0;
        iVar4 = (int)plVar8[1];
        if ((iVar4 != 0) && (*(int *)(plVar8 + 1) = iVar4 + -1, iVar4 + -1 == 0)) {
          if (local_48 != 0) {
            local_48 = local_48 - 1;
          }
          (**(code **)(*plVar8 + 0x18))(plVar8,local_248);
        }
        _File = (FILE *)(ulonglong)local_48;
        FUN_1400011e0("release %lld freed=%d live=%u\n",uVar17,(ulonglong)(iVar4 == 1),_File);
        pvVar5 = local_2a8;
        goto LAB_140002079;
      }
      goto LAB_140002084;
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001da0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != "stats"[lVar13]) goto LAB_14000208d;
  }
  if (uVar17 == 1) {
    uVar17 = (ulonglong)(local_248[0] != 0);
    if (local_248[1] != 0) {
      uVar17 = (ulonglong)((local_248[0] != 0) + 1);
    }
    if (local_248[2] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[3] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[4] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[5] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[6] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[7] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[8] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[9] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[10] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xb] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xc] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xd] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xe] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xf] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x10] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x11] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x12] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x13] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x14] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x15] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x16] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x17] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x18] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x19] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x20] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x21] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x22] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x23] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x24] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x25] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x26] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x27] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x28] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x29] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x30] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x31] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x32] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x33] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x34] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x35] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x36] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x37] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x38] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x39] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    FUN_1400011e0("stats live=%u slots=%d\n",(ulonglong)local_48,uVar17,_File);
    goto LAB_140002079;
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 7) {
LAB_1400014b0:
    lVar14 = lVar13 + 1;
    if (local_290[lVar13] != "offset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001660;
    }
  }
LAB_1400014c7:
  if (((uVar17 == 3) && (local_258[0] = (char *)0x0, local_288 != (char *)0x0)) &&
     (*local_288 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar10 = strtoll(pcVar1,local_258,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar1)) && (*local_258[0] == '\0')) {
      if (*pcVar16 == 's') {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_1400050f8 = "scale";
          _DAT_140005100 = FUN_140001000;
          _DAT_140005108 = _guard_check_icall;
          _DAT_140005110 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_1400050f8;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      else {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_140005158 = "offset";
          _DAT_140005160 = FUN_140001050;
          _DAT_140005168 = _guard_check_icall;
          _DAT_140005170 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140005158;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      goto LAB_140001914;
    }
  }
LAB_14000208d:
  pcVar16 = "ERR cmd";
LAB_140002094:
  puts(pcVar16);
  goto LAB_1400020a8;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001660:
    lVar14 = lVar13 + 1;
    if (local_290[lVar13] != "accum"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001713;
    }
  }
  if (uVar17 == 2) {
    puVar11 = (undefined8 *)malloc(8);
    if (puVar11 == (undefined8 *)0x0) {
      plVar12 = (longlong *)0x0;
    }
    else {
      *puVar11 = 0;
      _DAT_140005138 = "accum";
      _DAT_140005140 = FUN_140001060;
      _DAT_140005148 = FUN_140001070;
      _DAT_140005150 = FUN_140001020;
      plVar12 = (longlong *)malloc(0x18);
      if (plVar12 == (longlong *)0x0) {
        free(puVar11);
      }
      else {
        *(undefined4 *)(plVar12 + 1) = 1;
        *plVar12 = (longlong)&DAT_140005138;
        plVar12[2] = (longlong)puVar11;
      }
    }
LAB_140001914:
    if (plVar12 != (longlong *)0x0) {
      uVar17 = 0;
      while( true ) {
        iVar4 = (int)uVar17;
        if (local_248[iVar4] == 0) break;
        uVar17 = (ulonglong)(iVar4 + 1U);
        if (0x3f < (int)(iVar4 + 1U)) goto LAB_140001938;
      }
      if (-1 < iVar4) {
        local_248[iVar4] = (longlong)plVar12;
        local_48 = local_48 + 1;
        FUN_1400011e0("new %d %s\n",uVar17,*(undefined8 *)*plVar12,_File);
        pvVar5 = local_2a8;
LAB_140002079:
        if (sVar18 <= uVar19) goto LAB_1400020a8;
        goto LAB_140001354;
      }
LAB_140001938:
      if (((int)plVar12[1] != 0) &&
         (iVar4 = (int)plVar12[1] + -1, *(int *)(plVar12 + 1) = iVar4, iVar4 == 0)) {
        if (local_48 != 0) {
          local_48 = local_48 - 1;
        }
        (**(code **)(*plVar12 + 0x18))(plVar12,local_248);
      }
    }
    puts("ERR mem");
    goto LAB_1400020a8;
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 4) {
LAB_140001713:
    lVar14 = lVar13 + 1;
    if (local_290[lVar13] != (&DAT_1400032a8)[lVar13]) goto LAB_14000208d;
  }
  if (((uVar17 == 4) && (local_258[0] = (char *)0x0, local_288 != (char *)0x0)) &&
     (*local_288 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar19 = strtoll(pcVar1,local_258,10);
    piVar9 = _errno();
    pcVar16 = local_280;
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar1)) &&
       ((*local_258[0] == '\0' &&
        ((local_258[0] = (char *)0x0, local_280 != (char *)0x0 && (*local_280 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar17 = strtoll(pcVar16,local_258,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_258[0] != pcVar16 && (*local_258[0] == '\0')))) {
        if ((0x3f < uVar19) ||
           (((0x3f < uVar17 || (plVar8 = (longlong *)local_248[uVar19], plVar8 == (longlong *)0x0))
            || (plVar2 = (longlong *)local_248[uVar17], plVar2 == (longlong *)0x0))))
        goto LAB_140002084;
        _Memory = (longlong *)malloc(0x10);
        if (_Memory == (longlong *)0x0) {
          plVar12 = (longlong *)0x0;
          uVar19 = local_2a0;
        }
        else {
          *_Memory = (longlong)plVar8;
          _Memory[1] = (longlong)plVar2;
          _DAT_140005118 = &DAT_1400032a8;
          _DAT_140005120 = FUN_140001080;
          _DAT_140005128 = FUN_1400010d0;
          _DAT_140005130 = FUN_140001110;
          plVar12 = plVar8 + 1;
          *(int *)plVar12 = (int)*plVar12 + 1;
          if ((int)*plVar12 == 0) {
            *(undefined4 *)(plVar8 + 1) = 1;
          }
          plVar12 = plVar2 + 1;
          *(int *)plVar12 = (int)*plVar12 + 1;
          if ((int)*plVar12 == 0) {
            *(undefined4 *)(plVar2 + 1) = 1;
          }
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            if (((int)plVar8[1] != 0) &&
               (iVar4 = (int)plVar8[1] + -1, *(int *)(plVar8 + 1) = iVar4, iVar4 == 0)) {
              (**(code **)(*plVar8 + 0x18))(plVar8);
            }
            if (((int)plVar2[1] != 0) &&
               (iVar4 = (int)plVar2[1] + -1, *(int *)(plVar2 + 1) = iVar4, iVar4 == 0)) {
              (**(code **)(*plVar2 + 0x18))(plVar2);
            }
            free(_Memory);
            uVar19 = local_2a0;
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140005118;
            plVar12[2] = (longlong)_Memory;
            uVar19 = local_2a0;
          }
        }
        goto LAB_140001914;
      }
    }
  }
  goto LAB_14000208d;
}

// ---- 0x1400020E0 FUN_1400020e0 (size=30) ----

void FUN_1400020e0(longlong param_1)

{
  if ((param_1 == DAT_140005000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140002390();
  return;
}

// ---- 0x140002100 FUN_140002100 (size=182) ----

void FUN_140002100(void)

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
  uVar5 = FUN_14000269c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002690();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400027cc();
    atexit(FUN_140002810);
    uVar7 = FUN_140002694();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400026a4();
      bVar2 = FUN_1400026dc();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002690);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002690();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_1400026b4();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002690();
      uVar5 = thunk_FUN_140002690();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400026f8(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x1400021C0 FUN_1400021c0 (size=16) ----

undefined8 FUN_1400021c0(void)

{
  FUN_1400026c0();
  return 0;
}

// ---- 0x1400021D0 FUN_1400021d0 (size=25) ----

void FUN_1400021d0(void)

{
  ulonglong uVar1;
  
  FUN_14000275c();
  uVar1 = FUN_140002690();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400021EC FUN_1400021ec (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_1400021ec(void)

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
  uVar4 = FUN_1400023d4(1);
  if ((char)uVar4 == '\0') {
    FUN_1400026f8(7);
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
      plVar5 = (longlong *)FUN_1400026e8();
      if ((*plVar5 != 0) && (uVar6 = FUN_14000249c((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar8);
      }
      plVar5 = (longlong *)FUN_1400026f0();
      if ((*plVar5 != 0) && (uVar6 = FUN_14000249c((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      iVar3 = FUN_140001240();
      bVar2 = FUN_140002708();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return iVar3;
      }
      goto LAB_140002358;
    }
  }
  FUN_1400026f8(7);
LAB_140002358:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140002370 entry (size=18) ----

void entry(void)

{
  FUN_1400025d8();
  FUN_1400021ec();
  return;
}

// ---- 0x140002390 FUN_140002390 (size=8) ----

void FUN_140002390(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140002398 __scrt_acquire_startup_lock (size=57) ----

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
LAB_1400023c6:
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
      if (bVar2) goto LAB_1400023c6;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x1400023D4 FUN_1400023d4 (size=58) ----

longlong FUN_1400023d4(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140005090 = 1;
  }
  FUN_14000284c();
  cVar1 = FUN_1400026b4();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_1400026b4();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_1400026b4();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002410 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_1400026f8(5);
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

// ---- 0x14000249C FUN_14000249c (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002529) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_14000249c(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002512;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002512:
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

// ---- 0x140002534 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140002558 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140005090 == '\0') || (param_2 == '\0')) {
    FUN_1400026b4();
    FUN_1400026b4();
  }
  return 1;
}

// ---- 0x140002584 _onexit (size=58) ----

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

// ---- 0x1400025C0 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400025D8 FUN_1400025d8 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400025d8(void)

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

// ---- 0x140002690 FUN_140002690 (size=3) ----

undefined8 FUN_140002690(void)

{
  return 0;
}

// ---- 0x140002694 FUN_140002694 (size=6) ----

undefined8 FUN_140002694(void)

{
  return 1;
}

// ---- 0x14000269C FUN_14000269c (size=6) ----

undefined8 FUN_14000269c(void)

{
  return 0x4000;
}

// ---- 0x1400026A4 FUN_1400026a4 (size=14) ----

void FUN_1400026a4(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400026ab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050d0);
  return;
}

// ---- 0x1400026B4 FUN_1400026b4 (size=3) ----

undefined1 FUN_1400026b4(void)

{
  return 1;
}

// ---- 0x1400026B8 FUN_1400026b8 (size=8) ----

undefined * FUN_1400026b8(void)

{
  return &DAT_1400050e0;
}

// ---- 0x1400026C0 FUN_1400026c0 (size=27) ----

void FUN_1400026c0(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400011d0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400026b8();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400026DC FUN_1400026dc (size=12) ----

bool FUN_1400026dc(void)

{
  return DAT_14000504c == 0;
}

// ---- 0x1400026E8 FUN_1400026e8 (size=8) ----

undefined * FUN_1400026e8(void)

{
  return &DAT_140005180;
}

// ---- 0x1400026F0 FUN_1400026f0 (size=8) ----

undefined * FUN_1400026f0(void)

{
  return &DAT_140005178;
}

// ---- 0x1400026F8 FUN_1400026f8 (size=5) ----

void FUN_1400026f8(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002708 FUN_140002708 (size=82) ----

bool FUN_140002708(void)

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

// ---- 0x14000275C FUN_14000275c (size=14) ----

void FUN_14000275c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002763. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002770);
  return;
}

// ---- 0x140002770 FUN_140002770 (size=90) ----

undefined8 FUN_140002770(undefined8 *param_1)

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

// ---- 0x1400027CC FUN_1400027cc (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400027cc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003878; puVar1 < &DAT_140003878; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002810 FUN_140002810 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002810(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003888; puVar1 < &DAT_140003888; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000284C FUN_14000284c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002937) */
/* WARNING: Removing unreachable block (ram,0x000140002927) */
/* WARNING: Removing unreachable block (ram,0x000140002902) */
/* WARNING: Removing unreachable block (ram,0x000140002886) */
/* WARNING: Removing unreachable block (ram,0x000140002864) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000284c(void)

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

// ---- 0x140002AE8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005070 != 0;
}

// ---- 0x140002B9C FUN_140002b9c (size=29) ----

undefined8 FUN_140002b9c(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_140002bbc(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140002BBC FUN_140002bbc (size=99) ----

void FUN_140002bbc(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_1400020e0(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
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
