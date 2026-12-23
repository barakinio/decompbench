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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=53) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2)
{
  unsigned __int64 v2; // r9
  __int64 result; // rax
  __int64 v4; // r8

  v2 = 0;
  for ( result = 0x9E3779B97F4A7C15uLL; v2 < a2; result = 0x100000001B3LL * (v4 ^ result) )
    v4 = *(unsigned __int8 *)(a1 + v2++);
  return result;
}

// ---- 0x140001040 sub_140001040 (size=133) ----
unsigned __int64 __fastcall sub_140001040(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  __int64 v3; // r10
  int v4; // r9d
  unsigned __int64 i; // rax
  char v7; // r8

  v3 = 0;
  v4 = 0;
  for ( i = 0; i < a2; ++i )
  {
    if ( i >= 0xA )
      break;
    v7 = *(_BYTE *)(a1 + i);
    if ( v4 == 63 && (v7 & 0x7Fu) > 1 )
      break;
    v3 |= (unsigned __int64)(v7 & 0x7F) << v4;
    if ( v7 >= 0 )
    {
      if ( i == 0 || v7 != 0 )
      {
        *a3 = v3;
        return i + 1;
      }
      return 0;
    }
    v4 += 7;
  }
  return 0;
}

// ---- 0x1400010E0 main (size=388) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rdi
  size_t v5; // rax
  unsigned __int64 v6; // rbx
  unsigned __int64 v7; // r8
  int v8; // ecx
  int v9; // ecx
  int v10; // edx
  int v11; // edx
  _BYTE v12[32]; // [rsp+20h] [rbp-28h] BYREF
  __int64 v13; // [rsp+60h] [rbp+18h] BYREF

  v13 = 0;
  if ( argc != 2 )
  {
    puts("ERR usage");
    return 2;
  }
  v4 = argv[1];
  v5 = strlen(v4);
  if ( v5 == 0 || (v5 & 1) != 0 || v5 > 0x28 )
    goto LABEL_27;
  v6 = v5 >> 1;
  v7 = 0;
  if ( v5 >> 1 != 0 )
  {
    while ( 1 )
    {
      v8 = (unsigned __int8)v4[2 * v7];
      if ( (unsigned int)(v8 - 48) > 9 )
      {
        if ( (unsigned int)(v8 - 97) > 5 )
          v9 = (unsigned int)(v8 - 65) > 5 ? -1 : v8 - 55;
        else
          v9 = v8 - 87;
      }
      else
      {
        v9 = v8 - 48;
      }
      v10 = (unsigned __int8)v4[2 * v7 + 1];
      if ( (unsigned int)(v10 - 48) > 9 )
      {
        if ( (unsigned int)(v10 - 97) > 5 )
          v11 = (unsigned int)(v10 - 65) > 5 ? -1 : v10 - 55;
        else
          v11 = v10 - 87;
      }
      else
      {
        v11 = v10 - 48;
      }
      if ( v9 < 0 || v11 < 0 )
        break;
      v12[v7++] = v11 | (16 * v9);
      if ( v7 >= v6 )
        goto LABEL_24;
    }
LABEL_27:
    puts("ERR hex");
    return 2;
  }
LABEL_24:
  if ( sub_140001040((__int64)v12, v6, &v13) != 0 )
  {
    sub_140001000((__int64)v12, v6);
    sub_140001270("%llu %016llx\n");
    return 0;
  }
  else
  {
    puts("ERR varint");
    return 3;
  }
}

// ---- 0x140001270 sub_140001270 (size=85) ----
int sub_140001270(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001854 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x14000189C nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140001D50 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140001D70 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
