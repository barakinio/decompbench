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

- Program: `p00_calib`
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p00_calib / B2

## File
- binary: `p00_calib.exe`
- sha256: `f45190e9f746a38297dabd0efc812f8b9e3e83091d329ec31a6cc040ef0904f0`
- size: 9728 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1528 (VA 0x140001528)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0xDAC | 0xE00 | 6.032 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140002000 | 0xDE4 | 0xE00 | 4.124 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140003000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140004000 | 0x168 | 0x200 | 2.768 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140005000 | 0x2C | 0x200 | 0.656 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (5): `_set_fmode`, `puts`, `__stdio_common_vfprintf`, `__p__commode`, `__acrt_iob_func`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_configure_narrow_argv`, `_set_app_type`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_initterm_e`, `_register_thread_local_exe_atexit_callback`, `_seh_filter_exe`, `_c_exit`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-heap-l1-1-0.dll** (1): `_set_new_mode`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140003040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

104 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140002008 | .rdata | ascii | `**` |
| 0x140002010 | .rdata | ascii | `@*` |
| 0x140002018 | .rdata | ascii | `V*` |
| 0x140002020 | .rdata | ascii | `p*` |
| 0x1400020B8 | .rdata | ascii | `t+` |
| 0x1400020D8 | .rdata | ascii | `.,` |
| 0x1400020E0 | .rdata | ascii | `<,` |
| 0x1400020E8 | .rdata | ascii | `J,` |
| 0x1400020F8 | .rdata | ascii | `^,` |
| 0x140002100 | .rdata | ascii | `b+` |
| 0x140002108 | .rdata | ascii | `T,` |
| 0x140002130 | .rdata | ascii | ` ,` |
| 0x140002138 | .rdata | ascii | `6+` |
| 0x140002140 | .rdata | ascii | `>+` |
| 0x140002150 | .rdata | ascii | `$+` |
| 0x140002160 | .rdata | ascii | `X+` |
| 0x140002200 | .rdata | ascii | `ERR usage` |
| 0x140002210 | .rdata | ascii | `ERR hex` |
| 0x140002218 | .rdata | ascii | `ERR varint` |
| 0x140002228 | .rdata | ascii | `%llu %016llx` |
| 0x1400022A8 | .rdata | ascii | `@0` |
| 0x1400022C0 | .rdata | ascii | `p!` |
| 0x140002368 | .rdata | ascii | `x!` |
| 0x140002410 | .rdata | ascii | `8$` |
| 0x140002810 | .rdata | ascii | `@ ` |
| 0x140002824 | .rdata | ascii | `0!` |
| 0x140002834 | .rdata | ascii | `4-` |
| 0x140002838 | .rdata | ascii | `\`!` |
| 0x14000283C | .rdata | ascii | `8)` |
| 0x140002848 | .rdata | ascii | `V-` |
| 0x140002850 | .rdata | ascii | `()` |
| 0x14000285C | .rdata | ascii | `x-` |
| 0x140002874 | .rdata | ascii | `x ` |
| 0x140002888 | .rdata | ascii | `h ` |
| 0x1400028A8 | .rdata | ascii | `**` |
| 0x1400028B0 | .rdata | ascii | `@*` |
| 0x1400028B8 | .rdata | ascii | `V*` |
| 0x1400028C0 | .rdata | ascii | `p*` |
| 0x140002958 | .rdata | ascii | `t+` |
| 0x140002978 | .rdata | ascii | `.,` |
| 0x140002980 | .rdata | ascii | `<,` |
| 0x140002988 | .rdata | ascii | `J,` |
| 0x140002998 | .rdata | ascii | `^,` |
| 0x1400029A0 | .rdata | ascii | `b+` |
| 0x1400029A8 | .rdata | ascii | `T,` |
| 0x1400029D0 | .rdata | ascii | ` ,` |
| 0x1400029D8 | .rdata | ascii | `6+` |
| 0x1400029E0 | .rdata | ascii | `>+` |
| 0x1400029F0 | .rdata | ascii | `$+` |
| 0x140002A00 | .rdata | ascii | `X+` |
| 0x140002A12 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140002A2C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140002A42 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140002A58 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140002A72 | .rdata | ascii | `InitializeSListHead` |
| 0x140002A88 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140002AA6 | .rdata | ascii | `GetModuleHandleW` |
| 0x140002AB8 | .rdata | ascii | `KERNEL32.dll` |
| 0x140002AC8 | .rdata | ascii | `__C_specific_handler` |
| 0x140002AE0 | .rdata | ascii | `__current_exception` |
| 0x140002AF6 | .rdata | ascii | `__current_exception_context` |
| 0x140002B12 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140002B26 | .rdata | ascii | `__acrt_iob_func` |
| 0x140002B38 | .rdata | ascii | `puts` |
| 0x140002B40 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140002B5A | .rdata | ascii | `strlen` |
| 0x140002B64 | .rdata | ascii | `_seh_filter_exe` |
| 0x140002B72 | .rdata | utf16 | `eB` |
| 0x140002B76 | .rdata | ascii | `_set_app_type` |
| 0x140002B86 | .rdata | ascii | `__setusermatherr` |
| 0x140002B9A | .rdata | ascii | `_configure_narrow_argv` |
| 0x140002BB4 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140002BD6 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140002BF4 | .rdata | utf16 | `t6` |
| 0x140002BF8 | .rdata | ascii | `_initterm` |
| 0x140002C00 | .rdata | utf16 | `m7` |
| 0x140002C04 | .rdata | ascii | `_initterm_e` |
| 0x140002C0E | .rdata | utf16 | `eU` |
| 0x140002C12 | .rdata | ascii | `exit` |
| 0x140002C1A | .rdata | ascii | `_exit` |
| 0x140002C1E | .rdata | utf16 | `tT` |
| 0x140002C22 | .rdata | ascii | `_set_fmode` |
| 0x140002C30 | .rdata | ascii | `__p___argc` |
| 0x140002C3E | .rdata | ascii | `__p___argv` |
| 0x140002C4C | .rdata | ascii | `_cexit` |
| 0x140002C56 | .rdata | ascii | `_c_exit` |
| 0x140002C5C | .rdata | utf16 | `t=` |
| 0x140002C60 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140002C8E | .rdata | ascii | `_configthreadlocale` |
| 0x140002CA4 | .rdata | ascii | `_set_new_mode` |
| 0x140002CB4 | .rdata | ascii | `__p__commode` |
| 0x140002CC4 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140002CE0 | .rdata | ascii | `_register_onexit_function` |
| 0x140002CFC | .rdata | ascii | `_crt_atexit` |
| 0x140002D06 | .rdata | utf16 | `tg` |
| 0x140002D0A | .rdata | ascii | `terminate` |
| 0x140002D14 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140002D34 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140002D56 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140002D78 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140002D98 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140002DBA | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140002DDC | .rdata | ascii | `memcpy` |
| 0x140003081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140002000  102a0000 00000000 2a2a0000 00000000
140002010  402a0000 00000000 562a0000 00000000
140002020  702a0000 00000000 862a0000 00000000
140002030  a42a0000 00000000 00000000 00000000
140002040  c62a0000 00000000 de2a0000 00000000
140002050  f42a0000 00000000 da2d0000 00000000
140002060  00000000 00000000 a22c0000 00000000
140002070  00000000 00000000 8c2c0000 00000000
140002080  00000000 00000000 842b0000 00000000
140002090  00000000 00000000 b22b0000 00000000
1400020A0  d42b0000 00000000 f62b0000 00000000
1400020B0  982b0000 00000000 742b0000 00000000
1400020C0  102c0000 00000000 182c0000 00000000
1400020D0  082d0000 00000000 2e2c0000 00000000
1400020E0  3c2c0000 00000000 4a2c0000 00000000
1400020F0  022c0000 00000000 5e2c0000 00000000
140002100  622b0000 00000000 542c0000 00000000
140002110  c22c0000 00000000 de2c0000 00000000
140002120  fa2c0000 00000000 00000000 00000000
140002130  202c0000 00000000 362b0000 00000000
140002140  3e2b0000 00000000 b22c0000 00000000
140002150  242b0000 00000000 00000000 00000000
140002160  582b0000 00000000 00000000 00000000
140002170  54180040 01000000 54180040 01000000
140002180  501d0040 01000000 701d0040 01000000
140002190  701d0040 01000000 00000000 00000000
1400021A0  321d0040 01000000 00000000 00000000
1400021B0  90130040 01000000 00000000 00000000
1400021C0  00000000 00000000 c8120040 01000000
1400021D0  80130040 01000000 00000000 00000000
1400021E0  00000000 00000000 00000000 00000000
1400021F0  00000000 00000000 00000000 00000000
140002200  45525220 75736167 65000000 00000000
140002210  45525220 68657800 45525220 76617269
140002220  6e740000 00000000 256c6c75 20253031
140002230  366c6c78 0a000000 00000000 00000000
140002240  ffffffff ffffffff ffffffff ffffffff
140002250  40010000 00000000 00000000 00000000
140002260  00000000 00000000 00000000 00000000
140002270  00000000 00000000 00000000 00000000
140002280  00000000 00000000 00000000 00000000
140002290  00000000 00000000 00000000 00000000
1400022A0  00000000 00000000 40300040 01000000
1400022B0  00000000 00000000 00000000 00000000
1400022C0  70210040 01000000 80210040 01000000
1400022D0  00000000 00000000 00000000 00000000
1400022E0  00010000 00000000 00000000 00000000
1400022F0  00000000 00000000 00000000 00000000
140002300  00000000 00000000 00000000 00000000
140002310  00000000 00000000 00000000 00000000
140002320  00000000 00000000 00000000 00000000
140002330  00000000 00000000 00000000 00000000
140002340  00000000 00000000 00000000 00000000
140002350  00240040 01000000 00000000 00000000
140002360  00000000 00000000 78210040 01000000
140002370  88210040 01000000 90210040 01000000
140002380  98210040 01000000 a0210040 01000000
140002390  00000000 00000000 00000000 00000000
1400023A0  00000000 00000000 00000000 00000000
1400023B0  00000000 00000000 00000000 00000000
1400023C0  00000000 00000000 00000000 00000000
1400023D0  00000000 00000000 00000000 00000000
1400023E0  00000000 00000000 00000000 00000000
1400023F0  00000000 00000000 00000000 00000000
140002400  18000000 03800380 18240000 20000000
140002410  38240000 10000000 49150000 5f150000
140002420  ef160000 391b0000 481b0000 aa1b0000
140002430  fa1b0000 4f1c0000 00100000 900c0000
140002440  761d0000 36000000 00000000 00000000
140002450  00000000 00000000 00000000 00000000
140002460  00000000 00000000 00000000 00000000
140002470  00000000 00000000 00000000 00000000
140002480  00000000 00000000 00000000 00000000
140002490  00000000 00000000 00000000 00000000
1400024A0  00000000 00000000 00000000 00000000
1400024B0  00000000 00000000 00000000 00000000
1400024C0  00000000 00000000 00000000 00000000
1400024D0  00000000 00000000 00000000 00000000
1400024E0  00000000 00000000 00000000 00000000
1400024F0  00000000 00000000 00000000 00000000
140002500  00000000 00000000 00000000 00000000
140002510  00000000 00000000 00000000 00000000
140002520  00000000 00000000 00000000 00000000
140002530  00000000 00000000 00000000 00000000
140002540  00000000 00000000 00000000 00000000
140002550  00000000 00000000 00000000 00000000
140002560  00000000 00000000 00000000 00000000
140002570  00000000 00000000 00000000 00000000
140002580  00000000 00000000 00000000 00000000
140002590  00000000 00000000 00000000 00000000
1400025A0  00000000 00000000 00000000 00000000
1400025B0  00000000 00000000 00000000 00000000
1400025C0  00000000 00000000 00000000 00000000
1400025D0  00000000 00000000 00000000 00000000
1400025E0  00000000 00000000 00000000 00000000
1400025F0  00000000 00000000 00000000 00000000
140002600  00000000 00000000 00000000 00000000
140002610  00000000 00000000 00000000 00000000
140002620  00000000 00000000 00000000 00000000
140002630  00000000 00000000 00000000 00000000
140002640  00000000 00000000 00000000 00000000
140002650  00000000 00000000 00000000 00000000
140002660  00000000 00000000 00000000 00000000
140002670  00000000 00000000 00000000 00000000
140002680  00000000 00000000 00000000 00000000
140002690  00000000 00000000 00000000 00000000
1400026A0  00000000 00000000 00000000 00000000
1400026B0  00000000 00000000 00000000 00000000
1400026C0  00000000 00000000 00000000 00000000
1400026D0  00000000 00000000 00000000 00000000
1400026E0  00000000 00000000 010a0400 0a740200
1400026F0  05340100 011b0400 1b521770 16601530
140002700  01040100 04820000 210a0400 0a740800
140002710  05340a00 e0100000 09110000 00270000
140002720  21000400 00740800 00340a00 e0100000
140002730  09110000 00270000 01060200 06320230
140002740  01040100 04420000 090f0600 0f640900
140002750  0f340800 0f520b70 901c0000 02000000
140002760  d5130000 da140000 761d0000 da140000
140002770  0e150000 20150000 761d0000 da140000
140002780  01060200 06320250 09040100 04220000
140002790  901c0000 01000000 47160000 d1160000
1400027A0  941d0000 d1160000 01020100 02500000
1400027B0  010d0400 0d340a00 0d520650 010a0400
1400027C0  0a340600 0a320670 01140800 14640700
1400027D0  14540600 14340500 14121070 00000000
1400027E0  01000000 00000000 01000000 a0280000
1400027F0  00000000 00000000 b82a0000 00200000
140002800  e0280000 00000000 00000000 122b0000
140002810  40200000 d0290000 00000000 00000000
140002820  142d0000 30210000 002a0000 00000000
140002830  00000000 342d0000 60210000 38290000
140002840  00000000 00000000 562d0000 98200000
140002850  28290000 00000000 00000000 782d0000
140002860  88200000 18290000 00000000 00000000
140002870  982d0000 78200000 08290000 00000000
140002880  00000000 ba2d0000 68200000 00000000
140002890  00000000 00000000 00000000 00000000
1400028A0  102a0000 00000000 2a2a0000 00000000
1400028B0  402a0000 00000000 562a0000 00000000
1400028C0  702a0000 00000000 862a0000 00000000
1400028D0  a42a0000 00000000 00000000 00000000
1400028E0  c62a0000 00000000 de2a0000 00000000
1400028F0  f42a0000 00000000 da2d0000 00000000
140002900  00000000 00000000 a22c0000 00000000
140002910  00000000 00000000 8c2c0000 00000000
140002920  00000000 00000000 842b0000 00000000
140002930  00000000 00000000 b22b0000 00000000
140002940  d42b0000 00000000 f62b0000 00000000
140002950  982b0000 00000000 742b0000 00000000
140002960  102c0000 00000000 182c0000 00000000
140002970  082d0000 00000000 2e2c0000 00000000
140002980  3c2c0000 00000000 4a2c0000 00000000
140002990  022c0000 00000000 5e2c0000 00000000
1400029A0  622b0000 00000000 542c0000 00000000
1400029B0  c22c0000 00000000 de2c0000 00000000
1400029C0  fa2c0000 00000000 00000000 00000000
1400029D0  202c0000 00000000 362b0000 00000000
1400029E0  3e2b0000 00000000 b22c0000 00000000
1400029F0  242b0000 00000000 00000000 00000000
140002A00  582b0000 00000000 00000000 00000000
140002A10  80045175 65727950 6572666f 726d616e
140002A20  6365436f 756e7465 72004102 47657443
140002A30  75727265 6e745072 6f636573 73496400
140002A40  45024765 74437572 72656e74 54687265
140002A50  61644964 00001903 47657453 79737465
140002A60  6d54696d 65417346 696c6554 696d6500
140002A70  9903496e 69746961 6c697a65 534c6973
140002A80  74486561 6400b705 53657455 6e68616e
140002A90  646c6564 45786365 7074696f 6e46696c
140002AA0  74657200 a4024765 744d6f64 756c6548
140002AB0  616e646c 65570000 4b45524e 454c3332
140002AC0  2e646c6c 00000800 5f5f435f 73706563
140002AD0  69666963 5f68616e 646c6572 00001b00
140002AE0  5f5f6375 7272656e 745f6578 63657074
140002AF0  696f6e00 1c005f5f 63757272 656e745f
140002B00  65786365 7074696f 6e5f636f 6e746578
140002B10  74005643 52554e54 494d4531 34302e64
140002B20  6c6c0000 00005f5f 61637274 5f696f62
140002B30  5f66756e 63009300 70757473 00000300
140002B40  5f5f7374 64696f5f 636f6d6d 6f6e5f76
140002B50  66707269 6e746600 8b007374 726c656e
140002B60  00004000 5f736568 5f66696c 7465725f
140002B70  65786500 42005f73 65745f61 70705f74
140002B80  79706500 09005f5f 73657475 7365726d
140002B90  61746865 72720000 18005f63 6f6e6669
140002BA0  67757265 5f6e6172 726f775f 61726776
140002BB0  00003300 5f696e69 7469616c 697a655f
140002BC0  6e617272 6f775f65 6e766972 6f6e6d65
140002BD0  6e740000 28005f67 65745f69 6e697469
140002BE0  616c5f6e 6172726f 775f656e 7669726f
140002BF0  6e6d656e 74003600 5f696e69 74746572
140002C00  6d003700 5f696e69 74746572 6d5f6500
140002C10  55006578 69740000 23005f65 78697400
140002C20  54005f73 65745f66 6d6f6465 00000400
140002C30  5f5f705f 5f5f6172 67630000 05005f5f
140002C40  705f5f5f 61726776 00001600 5f636578
140002C50  69740000 15005f63 5f657869 74003d00
140002C60  5f726567 69737465 725f7468 72656164
140002C70  5f6c6f63 616c5f65 78655f61 74657869
140002C80  745f6361 6c6c6261 636b0000 08005f63
140002C90  6f6e6669 67746872 6561646c 6f63616c
140002CA0  65001600 5f736574 5f6e6577 5f6d6f64
140002CB0  65000100 5f5f705f 5f636f6d 6d6f6465
140002CC0  00003400 5f696e69 7469616c 697a655f
140002CD0  6f6e6578 69745f74 61626c65 00003c00
140002CE0  5f726567 69737465 725f6f6e 65786974
140002CF0  5f66756e 6374696f 6e001e00 5f637274
140002D00  5f617465 78697400 67007465 726d696e
140002D10  61746500 6170692d 6d732d77 696e2d63
140002D20  72742d73 7464696f 2d6c312d 312d302e
140002D30  646c6c00 6170692d 6d732d77 696e2d63
140002D40  72742d73 7472696e 672d6c31 2d312d30
140002D50  2e646c6c 00006170 692d6d73 2d77696e
140002D60  2d637274 2d72756e 74696d65 2d6c312d
140002D70  312d302e 646c6c00 6170692d 6d732d77
140002D80  696e2d63 72742d6d 6174682d 6c312d31
140002D90  2d302e64 6c6c0000 6170692d 6d732d77
140002DA0  696e2d63 72742d6c 6f63616c 652d6c31
140002DB0  2d312d30 2e646c6c 00006170 692d6d73
140002DC0  2d77696e 2d637274 2d686561 702d6c31
140002DD0  2d312d30 2e646c6c 00003c00 6d656d63
140002DE0  70790000
~~~

.data
~~~
140003000  ffffffff 01000000 01000000 02000000
140003010  00000800 00000000 00000002 00000000
140003020  ffffffff ffffffff 00000000 00000000
140003030  00000000 00000000 00000000 00000000
140003040  32a2df2d 992b0000 00000000 00000000
140003050  00000000 00000000 00000000 00000000
140003060  00000000 00000000 00000000 00000000
140003070  00000000 00000000 00000000 00000000
140003080  cd5d20d2 66d4ffff 00000000 00000000
140003090  01000000 00000000 00000000 00000000
1400030A0  00000000 00000000 00000000 00000000
1400030B0  00000000 00000000 00000000 00000000
1400030C0  00000000 00000000 00000000 00000000
1400030D0  00000000 00000000 00000000 00000000
1400030E0  00000000 00000000 00000000 00000000
1400030F0  00000000 00000000 00000000 00000000
140003100  00000000 00000000 00000000 00000000
140003110  00000000 00000000 00000000 00000000
140003120  00000000 00000000 00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400011EE  jne 0000000140001211
1400011F0  lea rcx,[0000000140002218h]
1400011F7  call qword ptr [0000000140002138h]
1400011FD  mov rbx,qword ptr [rsp+50h]
140001202  mov eax,3
140001207  mov rdi,qword ptr [rsp+40h]
14000120C  add rsp,48h
140001210  ret
140001211  mov rdx,rbx
140001214  lea rcx,[rsp+20h]
140001219  call 0000000140001000
14000121E  mov rdx,qword ptr [rsp+60h]
140001223  lea rcx,[0000000140002228h]
14000122A  mov r8,rax
14000122D  call 0000000140001270
~~~

---

## CLI contract

# p00_calib — CLI contract

    p00_calib <hex>

Supply one hexadecimal byte string as an argument. On success, stdout contains
an unsigned decimal integer, one space and exactly 16 lowercase hexadecimal
digits on a single line.

Exit 0 on success, 2 for `ERR usage` or `ERR hex`, and 3 for `ERR varint`.
Errors are written to stdout.

Example: `p00_calib ac02` prints `300 9f21ad2968f8013b` and exits 0.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p00_calib
 * variant: B2
 * binary_sha256: f45190e9f746a38297dabd0efc812f8b9e3e83091d329ec31a6cc040ef0904f0
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=53) ----

ulonglong FUN_140001000(longlong param_1,ulonglong param_2)

{
  byte *pbVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  uVar2 = 0x9e3779b97f4a7c15;
  if (param_2 != 0) {
    do {
      pbVar1 = (byte *)(param_1 + uVar3);
      uVar3 = uVar3 + 1;
      uVar2 = (uVar2 ^ *pbVar1) * 0x100000001b3;
    } while (uVar3 < param_2);
  }
  return uVar2;
}

// ---- 0x140001040 FUN_140001040 (size=133) ----

longlong FUN_140001040(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  
  uVar4 = 0;
  iVar3 = 0;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      if (9 < uVar2) {
        return 0;
      }
      bVar1 = *(byte *)(param_1 + uVar2);
      if ((iVar3 == 0x3f) && (1 < (bVar1 & 0x7f))) {
        return 0;
      }
      uVar4 = uVar4 | (ulonglong)(bVar1 & 0x7f) << ((byte)iVar3 & 0x3f);
      if (-1 < (char)bVar1) {
        if ((uVar2 != 0) && (bVar1 == 0)) {
          return 0;
        }
        *param_3 = uVar4;
        return uVar2 + 1;
      }
      iVar3 = iVar3 + 7;
      uVar2 = uVar2 + 1;
    } while (uVar2 < param_2);
  }
  return 0;
}

// ---- 0x1400010D0 FUN_1400010d0 (size=8) ----

undefined * FUN_1400010d0(void)

{
  return &DAT_140003118;
}

// ---- 0x1400010E0 FUN_1400010e0 (size=388) ----

undefined8 FUN_1400010e0(int param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  byte bVar1;
  char *_Str;
  size_t sVar2;
  longlong lVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong local_res18 [2];
  byte local_28 [32];
  
  local_res18[0] = 0;
  if (param_1 != 2) {
    puts("ERR usage");
    return 2;
  }
  _Str = *(char **)(param_2 + 8);
  sVar2 = strlen(_Str);
  if (((sVar2 != 0) && ((sVar2 & 1) == 0)) && (sVar2 < 0x29)) {
    uVar6 = sVar2 >> 1;
    uVar7 = 0;
    if (uVar6 != 0) {
      do {
        bVar1 = _Str[uVar7 * 2];
        if (bVar1 - 0x30 < 10) {
          iVar4 = bVar1 - 0x30;
        }
        else if (bVar1 - 0x61 < 6) {
          iVar4 = bVar1 - 0x57;
        }
        else if (bVar1 - 0x41 < 6) {
          iVar4 = bVar1 - 0x37;
        }
        else {
          iVar4 = -1;
        }
        bVar1 = _Str[uVar7 * 2 + 1];
        if (bVar1 - 0x30 < 10) {
          iVar5 = bVar1 - 0x30;
        }
        else if (bVar1 - 0x61 < 6) {
          iVar5 = bVar1 - 0x57;
        }
        else if (bVar1 - 0x41 < 6) {
          iVar5 = bVar1 - 0x37;
        }
        else {
          iVar5 = -1;
        }
        if ((iVar4 < 0) || (iVar5 < 0)) goto LAB_140001243;
        local_28[uVar7] = (char)iVar4 << 4 | (byte)iVar5;
        uVar7 = uVar7 + 1;
      } while (uVar7 < uVar6);
    }
    lVar3 = FUN_140001040((longlong)local_28,uVar6,local_res18);
    if (lVar3 == 0) {
      puts("ERR varint");
      return 3;
    }
    uVar6 = FUN_140001000((longlong)local_28,uVar6);
    FUN_140001270("%llu %016llx\n",local_res18[0],uVar6,param_4);
    return 0;
  }
LAB_140001243:
  puts("ERR hex");
  return 2;
}

// ---- 0x140001270 FUN_140001270 (size=85) ----

void FUN_140001270(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_1400010d0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x1400012C8 FUN_1400012c8 (size=182) ----

void FUN_1400012c8(void)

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
  uVar5 = FUN_140001838();
  _set_fmode((int)uVar5);
  uVar5 = FUN_14000182c();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140001968();
    atexit(FUN_1400019a4);
    uVar7 = FUN_140001830();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140001840();
      bVar2 = FUN_14000187c();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_14000182c);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_14000182c();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140001850();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_14000182c();
      uVar5 = thunk_FUN_14000182c();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140001898(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001380 FUN_140001380 (size=16) ----

undefined8 FUN_140001380(void)

{
  FUN_140001860();
  return 0;
}

// ---- 0x140001390 FUN_140001390 (size=25) ----

void FUN_140001390(void)

{
  ulonglong uVar1;
  
  FUN_1400018fc();
  uVar1 = FUN_14000182c();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400013AC __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_common_main_seh(void)

{
  longlong lVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint *puVar8;
  ulonglong uVar9;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140001898(7);
  }
  else {
    bVar2 = false;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400030a0 != 1) {
      if (DAT_1400030a0 == 0) {
        DAT_1400030a0 = 1;
        iVar4 = _initterm_e(&DAT_1400021c0,&DAT_1400021d8);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400021a8,&DAT_1400021b8);
        DAT_1400030a0 = 2;
      }
      else {
        bVar2 = true;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140001888();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2);
      }
      plVar6 = (longlong *)FUN_140001890();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      uVar5 = _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_1400010e0(*puVar8,lVar1,uVar5,in_R9);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140001518;
    }
  }
  FUN_140001898(7);
LAB_140001518:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140001528 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x14000153C __scrt_acquire_startup_lock (size=57) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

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
LAB_14000156a:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400030a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400030a8;
        pvVar1 = DAT_1400030a8;
      }
      DAT_1400030a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_14000156a;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001578 __scrt_initialize_crt (size=58) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400030b0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140001850();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140001850();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140001850();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400015B4 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400030b1 == '\0') {
    if (1 < param_1) {
      FUN_140001898(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400030b8 = 0xffffffffffffffff;
      uRam00000001400030c0 = 0xffffffffffffffff;
      _DAT_1400030c8 = 0xffffffffffffffff;
      _DAT_1400030d0 = 0xffffffffffffffff;
      uRam00000001400030d8 = 0xffffffffffffffff;
      _DAT_1400030e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400030b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400030d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400030b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140001640 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400016cd) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */
/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400016b6;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400016b6:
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

// ---- 0x1400016D8 __scrt_release_startup_lock (size=36) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_1400030a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x1400016FC __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400030b0 == '\0') || (param_2 == '\0')) {
    FUN_140001850();
    FUN_140001850();
  }
  return 1;
}

// ---- 0x140001728 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400030b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400030b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140001764 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x14000177C __security_init_cookie (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __cdecl __security_init_cookie(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140003040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140003040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140003040 == 0x2b992ddfa232) {
      DAT_140003040 = 0x2b992ddfa233;
    }
  }
  _DAT_140003080 = ~DAT_140003040;
  return;
}

// ---- 0x14000182C FUN_14000182c (size=3) ----

undefined8 FUN_14000182c(void)

{
  return 0;
}

// ---- 0x140001830 FUN_140001830 (size=6) ----

undefined8 FUN_140001830(void)

{
  return 1;
}

// ---- 0x140001838 FUN_140001838 (size=6) ----

undefined8 FUN_140001838(void)

{
  return 0x4000;
}

// ---- 0x140001840 FUN_140001840 (size=14) ----

void FUN_140001840(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001847. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400030f0);
  return;
}

// ---- 0x140001850 FUN_140001850 (size=3) ----

undefined1 FUN_140001850(void)

{
  return 1;
}

// ---- 0x140001854 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001858 FUN_140001858 (size=8) ----

undefined * FUN_140001858(void)

{
  return &DAT_140003100;
}

// ---- 0x140001860 FUN_140001860 (size=27) ----

void FUN_140001860(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400010d0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140001858();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x14000187C FUN_14000187c (size=12) ----

bool FUN_14000187c(void)

{
  return DAT_140003004 == 0;
}

// ---- 0x140001888 FUN_140001888 (size=8) ----

undefined * FUN_140001888(void)

{
  return &DAT_140003128;
}

// ---- 0x140001890 FUN_140001890 (size=8) ----

undefined * FUN_140001890(void)

{
  return &DAT_140003120;
}

// ---- 0x140001898 FUN_140001898 (size=5) ----

void FUN_140001898(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400018A8 __scrt_is_managed_app (size=82) ----

/* Library Function - Single Match
    __scrt_is_managed_app
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

bool __scrt_is_managed_app(void)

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

// ---- 0x1400018FC FUN_1400018fc (size=14) ----

void FUN_1400018fc(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001903. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_14000190c);
  return;
}

// ---- 0x14000190C FUN_14000190c (size=90) ----

undefined8 FUN_14000190c(undefined8 *param_1)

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

// ---- 0x140001968 FUN_140001968 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001968(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400026d0; puVar1 < &DAT_1400026d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400019A4 FUN_1400019a4 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400019a4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400026e0; puVar1 < &DAT_1400026e0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400019E0 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140001acb) */
/* WARNING: Removing unreachable block (ram,0x000140001abb) */
/* WARNING: Removing unreachable block (ram,0x000140001a96) */
/* WARNING: Removing unreachable block (ram,0x000140001a1a) */
/* WARNING: Removing unreachable block (ram,0x0001400019f8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __isa_available_init
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined8 __isa_available_init(void)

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
    _DAT_140003010 = 0x8000;
    _DAT_140003018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_14000310c = DAT_14000310c | 1;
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
      DAT_14000310c = DAT_14000310c | 2;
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
  _DAT_140003008 = 1;
  DAT_14000300c = 2;
  uVar7 = DAT_140003020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140003008 = 2;
    DAT_14000300c = 6;
    uVar7 = DAT_140003020 & 0xffffffffffffffee;
  }
  DAT_140003020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140003008 = 3;
      uVar5 = DAT_14000300c | 8;
      uVar7 = DAT_140003020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140003008 = 5;
        uVar5 = DAT_14000300c | 0x28;
        uVar7 = DAT_140003020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000300c = DAT_14000300c | 0x68;
          _DAT_140003008 = 6;
          uVar5 = DAT_14000300c;
          uVar7 = DAT_140003020 & 0xffffffffffffffd9;
        }
      }
      DAT_140003020 = uVar7;
      DAT_14000300c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140003020 = DAT_140003020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140003110 = uVar8 & 0x400ff;
        DAT_140003020 = DAT_140003020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140003110) {
          DAT_140003020 = DAT_140003020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140003020 = DAT_140003020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140001C7C __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140003090 != 0;
}

// ---- 0x140001D50 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140001d50. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140001D76 FUN_140001d76 (size=29) ----

void FUN_140001d76(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140001D94 FUN_140001d94 (size=23) ----

bool FUN_140001d94(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
