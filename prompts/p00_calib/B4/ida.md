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
- Variant: `B4`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p00_calib / B4

## File
- binary: `p00_calib.exe`
- sha256: `2dcd17ed7df27b3fcb2f964f9206c8e07d7feb9da6d154535ad78ef412661b2a`
- size: 10752 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x14F0 (VA 0x1400014F0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0xE3C | 0x1000 | 5.678 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140002000 | 0xE5C | 0x1000 | 3.782 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140003000 | 0x110 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140004000 | 0x150 | 0x200 | 2.655 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140005000 | 0x30 | 0x200 | 0.676 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (5): `puts`, `__p__commode`, `_set_fmode`, `__stdio_common_vfprintf`, `__acrt_iob_func`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_get_initial_narrow_environment`, `_initterm`, `_seh_filter_exe`, `_initialize_narrow_environment`, `_configure_narrow_argv`, `_exit`, `_set_app_type`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `exit`, `_initterm_e`, `_register_thread_local_exe_atexit_callback`, `terminate`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-heap-l1-1-0.dll** (1): `_set_new_mode`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140003000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140002200, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

102 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140002040 | .rdata | ascii | `>+` |
| 0x140002048 | .rdata | ascii | `V+` |
| 0x140002050 | .rdata | ascii | `l+` |
| 0x140002058 | .rdata | ascii | `R.` |
| 0x140002098 | .rdata | ascii | `B,` |
| 0x1400020A0 | .rdata | ascii | `d,` |
| 0x1400020B0 | .rdata | ascii | ` ,` |
| 0x1400020F0 | .rdata | ascii | `~,` |
| 0x1400020F8 | .rdata | ascii | `p,` |
| 0x140002108 | .rdata | ascii | `v-` |
| 0x140002110 | .rdata | ascii | `0-` |
| 0x140002118 | .rdata | ascii | `L-` |
| 0x140002120 | .rdata | ascii | `h-` |
| 0x140002138 | .rdata | ascii | ` -` |
| 0x140002160 | .rdata | ascii | `&.` |
| 0x140002240 | .rdata | ascii | `ERR usage` |
| 0x140002250 | .rdata | ascii | `ERR hex` |
| 0x140002258 | .rdata | ascii | `ERR varint` |
| 0x140002268 | .rdata | ascii | `%llu %016llx` |
| 0x1400022F0 | .rdata | ascii | `p!` |
| 0x140002398 | .rdata | ascii | `x!` |
| 0x1400027A0 | .rdata | ascii | `A4` |
| 0x140002870 | .rdata | ascii | `0+` |
| 0x140002878 | .rdata | ascii | `X)` |
| 0x140002888 | .rdata | ascii | `@ ` |
| 0x14000288C | .rdata | ascii | `H*` |
| 0x14000289C | .rdata | ascii | `0!` |
| 0x1400028D8 | .rdata | ascii | `x ` |
| 0x1400028EC | .rdata | ascii | `h ` |
| 0x1400028F0 | .rdata | ascii | `x*` |
| 0x1400028FC | .rdata | ascii | `0.` |
| 0x140002900 | .rdata | ascii | `\`!` |
| 0x140002958 | .rdata | ascii | `>+` |
| 0x140002960 | .rdata | ascii | `V+` |
| 0x140002968 | .rdata | ascii | `l+` |
| 0x140002970 | .rdata | ascii | `R.` |
| 0x1400029B0 | .rdata | ascii | `B,` |
| 0x1400029B8 | .rdata | ascii | `d,` |
| 0x1400029C8 | .rdata | ascii | ` ,` |
| 0x140002A08 | .rdata | ascii | `~,` |
| 0x140002A10 | .rdata | ascii | `p,` |
| 0x140002A20 | .rdata | ascii | `v-` |
| 0x140002A28 | .rdata | ascii | `0-` |
| 0x140002A30 | .rdata | ascii | `L-` |
| 0x140002A38 | .rdata | ascii | `h-` |
| 0x140002A50 | .rdata | ascii | ` -` |
| 0x140002A78 | .rdata | ascii | `&.` |
| 0x140002A8A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140002AA4 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140002ABA | .rdata | ascii | `GetCurrentThreadId` |
| 0x140002AD0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140002AEA | .rdata | ascii | `InitializeSListHead` |
| 0x140002B00 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140002B1E | .rdata | ascii | `GetModuleHandleW` |
| 0x140002B30 | .rdata | ascii | `KERNEL32.dll` |
| 0x140002B40 | .rdata | ascii | `__C_specific_handler` |
| 0x140002B58 | .rdata | ascii | `__current_exception` |
| 0x140002B6E | .rdata | ascii | `__current_exception_context` |
| 0x140002B8A | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140002B9E | .rdata | ascii | `__acrt_iob_func` |
| 0x140002BB0 | .rdata | ascii | `puts` |
| 0x140002BB8 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140002BCE | .rdata | utf16 | `f@` |
| 0x140002BD2 | .rdata | ascii | `_seh_filter_exe` |
| 0x140002BE0 | .rdata | utf16 | `eB` |
| 0x140002BE4 | .rdata | ascii | `_set_app_type` |
| 0x140002BF4 | .rdata | ascii | `__setusermatherr` |
| 0x140002C08 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140002C22 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140002C44 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140002C62 | .rdata | utf16 | `t6` |
| 0x140002C66 | .rdata | ascii | `_initterm` |
| 0x140002C6E | .rdata | utf16 | `m7` |
| 0x140002C72 | .rdata | ascii | `_initterm_e` |
| 0x140002C7C | .rdata | utf16 | `eU` |
| 0x140002C80 | .rdata | ascii | `exit` |
| 0x140002C88 | .rdata | ascii | `_exit` |
| 0x140002C8C | .rdata | utf16 | `tT` |
| 0x140002C90 | .rdata | ascii | `_set_fmode` |
| 0x140002C9E | .rdata | ascii | `__p___argc` |
| 0x140002CAC | .rdata | ascii | `__p___argv` |
| 0x140002CBA | .rdata | ascii | `_cexit` |
| 0x140002CC4 | .rdata | ascii | `_c_exit` |
| 0x140002CCA | .rdata | utf16 | `t=` |
| 0x140002CCE | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140002CFC | .rdata | ascii | `_configthreadlocale` |
| 0x140002D12 | .rdata | ascii | `_set_new_mode` |
| 0x140002D22 | .rdata | ascii | `__p__commode` |
| 0x140002D32 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140002D4E | .rdata | ascii | `_register_onexit_function` |
| 0x140002D6A | .rdata | ascii | `_crt_atexit` |
| 0x140002D74 | .rdata | utf16 | `tg` |
| 0x140002D78 | .rdata | ascii | `terminate` |
| 0x140002D82 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140002DA2 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140002DC4 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140002DE4 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140002E06 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140002E28 | .rdata | ascii | `strlen` |
| 0x140002E30 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140002E54 | .rdata | ascii | `memcpy` |
| 0x140003041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140002000  882a0000 00000000 a22a0000 00000000
140002010  b82a0000 00000000 ce2a0000 00000000
140002020  e82a0000 00000000 fe2a0000 00000000
140002030  1c2b0000 00000000 00000000 00000000
140002040  3e2b0000 00000000 562b0000 00000000
140002050  6c2b0000 00000000 522e0000 00000000
140002060  00000000 00000000 102d0000 00000000
140002070  00000000 00000000 fa2c0000 00000000
140002080  00000000 00000000 f22b0000 00000000
140002090  00000000 00000000 422c0000 00000000
1400020A0  642c0000 00000000 d02b0000 00000000
1400020B0  202c0000 00000000 062c0000 00000000
1400020C0  862c0000 00000000 e22b0000 00000000
1400020D0  9c2c0000 00000000 aa2c0000 00000000
1400020E0  b82c0000 00000000 c22c0000 00000000
1400020F0  7e2c0000 00000000 702c0000 00000000
140002100  cc2c0000 00000000 762d0000 00000000
140002110  302d0000 00000000 4c2d0000 00000000
140002120  682d0000 00000000 00000000 00000000
140002130  ae2b0000 00000000 202d0000 00000000
140002140  8e2c0000 00000000 b62b0000 00000000
140002150  9c2b0000 00000000 00000000 00000000
140002160  262e0000 00000000 00000000 00000000
140002170  40180040 01000000 40180040 01000000
140002180  e01d0040 01000000 001e0040 01000000
140002190  001e0040 01000000 00000000 00000000
1400021A0  c01d0040 01000000 00000000 00000000
1400021B0  50130040 01000000 00000000 00000000
1400021C0  00000000 00000000 80120040 01000000
1400021D0  40130040 01000000 00000000 00000000
1400021E0  00000000 00000000 00000000 00000000
1400021F0  00000000 00000000 00000000 00000000
140002200  80120000 40130000 50130000 f0140000
140002210  10150000 10180000 40180000 00190000
140002220  a0190000 c01d0000 00000000 00000000
140002230  ffffffff ffffffff ffffffff ffffffff
140002240  45525220 75736167 65000000 00000000
140002250  45525220 68657800 45525220 76617269
140002260  6e740000 00000000 256c6c75 20253031
140002270  366c6c78 0a000000 00000000 00000000
140002280  40010000 00000000 00000000 00000000
140002290  00000000 00000000 00000000 00000000
1400022A0  00000000 00000000 00000000 00000000
1400022B0  00000000 00000000 00000000 00000000
1400022C0  00000000 00000000 00000000 00000000
1400022D0  00000000 00000000 00300040 01000000
1400022E0  00000000 00000000 00000000 00000000
1400022F0  70210040 01000000 80210040 01000000
140002300  00220040 01000000 0a000000 00000000
140002310  00750100 00000000 00000000 00000000
140002320  00000000 00000000 00000000 00000000
140002330  00000000 00000000 00000000 00000000
140002340  00000000 00000000 00000000 00000000
140002350  00000000 00000000 00000000 00000000
140002360  00000000 00000000 00000000 00000000
140002370  00000000 00000000 00000000 00000000
140002380  80240040 01000000 00000000 00000000
140002390  00000000 00000000 78210040 01000000
1400023A0  88210040 01000000 90210040 01000000
1400023B0  98210040 01000000 a0210040 01000000
1400023C0  00000000 00000000 00000000 00000000
1400023D0  00000000 00000000 00000000 00000000
1400023E0  00000000 00000000 00000000 00000000
1400023F0  00000000 00000000 00000000 00000000
140002400  00000000 00000000 00000000 00000000
140002410  00000000 00000000 00000000 00000000
140002420  00000000 00000000 00000000 00000000
140002430  00000000 00000000 00000000 00000000
140002440  00000000 00000000 00000000 00000000
140002450  00000000 00000000 00000000 00000000
140002460  00000000 00000000 00000000 00000000
140002470  00000000 00000000 00000000 00000000
140002480  18000000 03800380 98240000 20000000
140002490  b8240000 20000000 25150000 3b150000
1400024A0  cb160000 351b0000 441b0000 a61b0000
1400024B0  f61b0000 4b1c0000 00100000 50020000
1400024C0  80120000 100a0000 2c1d0000 83000000
1400024D0  061e0000 36000000 00000000 00000000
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
1400026E0  00000000 00000000 00000000 00000000
1400026F0  00000000 00000000 00000000 00000000
140002700  00000000 00000000 00000000 00000000
140002710  00000000 00000000 00000000 00000000
140002720  00000000 00000000 00000000 00000000
140002730  00000000 00000000 00000000 00000000
140002740  00000000 00000000 00000000 00000000
140002750  00000000 00000000 00000000 00000000
140002760  00000000 00000000 00000000 00000000
140002770  00000000 00000000 00000000 00000000
140002780  00000000 00000000 00000000 00000000
140002790  011b0400 1b521770 16601530 19410300
1400027A0  41340a00 04a20000 2c1d0000 40000000
1400027B0  01000000 01060200 06320230 01040100
1400027C0  04420000 090f0600 0f640900 0f340800
1400027D0  0f520b70 901c0000 02000000 95130000
1400027E0  9a140000 061e0000 9a140000 ce140000
1400027F0  e0140000 061e0000 9a140000 01060200
140002800  06320250 09040100 04220000 901c0000
140002810  01000000 23160000 ad160000 241e0000
140002820  ad160000 01020100 02500000 010d0400
140002830  0d340a00 0d520650 010a0400 0a340600
140002840  0a320670 01140800 14640700 14540600
140002850  14340500 14121070 01000000 00000000
140002860  01000000 18290000 00000000 00000000
140002870  302b0000 00200000 58290000 00000000
140002880  00000000 8a2b0000 40200000 482a0000
140002890  00000000 00000000 822d0000 30210000
1400028A0  b0290000 00000000 00000000 a22d0000
1400028B0  98200000 a0290000 00000000 00000000
1400028C0  c42d0000 88200000 90290000 00000000
1400028D0  00000000 e42d0000 78200000 80290000
1400028E0  00000000 00000000 062e0000 68200000
1400028F0  782a0000 00000000 00000000 302e0000
140002900  60210000 00000000 00000000 00000000
140002910  00000000 00000000 882a0000 00000000
140002920  a22a0000 00000000 b82a0000 00000000
140002930  ce2a0000 00000000 e82a0000 00000000
140002940  fe2a0000 00000000 1c2b0000 00000000
140002950  00000000 00000000 3e2b0000 00000000
140002960  562b0000 00000000 6c2b0000 00000000
140002970  522e0000 00000000 00000000 00000000
140002980  102d0000 00000000 00000000 00000000
140002990  fa2c0000 00000000 00000000 00000000
1400029A0  f22b0000 00000000 00000000 00000000
1400029B0  422c0000 00000000 642c0000 00000000
1400029C0  d02b0000 00000000 202c0000 00000000
1400029D0  062c0000 00000000 862c0000 00000000
1400029E0  e22b0000 00000000 9c2c0000 00000000
1400029F0  aa2c0000 00000000 b82c0000 00000000
140002A00  c22c0000 00000000 7e2c0000 00000000
140002A10  702c0000 00000000 cc2c0000 00000000
140002A20  762d0000 00000000 302d0000 00000000
140002A30  4c2d0000 00000000 682d0000 00000000
140002A40  00000000 00000000 ae2b0000 00000000
140002A50  202d0000 00000000 8e2c0000 00000000
140002A60  b62b0000 00000000 9c2b0000 00000000
140002A70  00000000 00000000 262e0000 00000000
140002A80  00000000 00000000 80045175 65727950
140002A90  6572666f 726d616e 6365436f 756e7465
140002AA0  72004102 47657443 75727265 6e745072
140002AB0  6f636573 73496400 45024765 74437572
140002AC0  72656e74 54687265 61644964 00001903
140002AD0  47657453 79737465 6d54696d 65417346
140002AE0  696c6554 696d6500 9903496e 69746961
140002AF0  6c697a65 534c6973 74486561 6400b705
140002B00  53657455 6e68616e 646c6564 45786365
140002B10  7074696f 6e46696c 74657200 a4024765
140002B20  744d6f64 756c6548 616e646c 65570000
140002B30  4b45524e 454c3332 2e646c6c 00000800
140002B40  5f5f435f 73706563 69666963 5f68616e
140002B50  646c6572 00001b00 5f5f6375 7272656e
140002B60  745f6578 63657074 696f6e00 1c005f5f
140002B70  63757272 656e745f 65786365 7074696f
140002B80  6e5f636f 6e746578 74005643 52554e54
140002B90  494d4531 34302e64 6c6c0000 00005f5f
140002BA0  61637274 5f696f62 5f66756e 63009300
140002BB0  70757473 00000300 5f5f7374 64696f5f
140002BC0  636f6d6d 6f6e5f76 66707269 6e746600
140002BD0  40005f73 65685f66 696c7465 725f6578
140002BE0  65004200 5f736574 5f617070 5f747970
140002BF0  65000900 5f5f7365 74757365 726d6174
140002C00  68657272 00001800 5f636f6e 66696775
140002C10  72655f6e 6172726f 775f6172 67760000
140002C20  33005f69 6e697469 616c697a 655f6e61
140002C30  72726f77 5f656e76 69726f6e 6d656e74
140002C40  00002800 5f676574 5f696e69 7469616c
140002C50  5f6e6172 726f775f 656e7669 726f6e6d
140002C60  656e7400 36005f69 6e697474 65726d00
140002C70  37005f69 6e697474 65726d5f 65005500
140002C80  65786974 00002300 5f657869 74005400
140002C90  5f736574 5f666d6f 64650000 04005f5f
140002CA0  705f5f5f 61726763 00000500 5f5f705f
140002CB0  5f5f6172 67760000 16005f63 65786974
140002CC0  00001500 5f635f65 78697400 3d005f72
140002CD0  65676973 7465725f 74687265 61645f6c
140002CE0  6f63616c 5f657865 5f617465 7869745f
140002CF0  63616c6c 6261636b 00000800 5f636f6e
140002D00  66696774 68726561 646c6f63 616c6500
140002D10  16005f73 65745f6e 65775f6d 6f646500
140002D20  01005f5f 705f5f63 6f6d6d6f 64650000
140002D30  34005f69 6e697469 616c697a 655f6f6e
140002D40  65786974 5f746162 6c650000 3c005f72
140002D50  65676973 7465725f 6f6e6578 69745f66
140002D60  756e6374 696f6e00 1e005f63 72745f61
140002D70  74657869 74006700 7465726d 696e6174
140002D80  65006170 692d6d73 2d77696e 2d637274
140002D90  2d737464 696f2d6c 312d312d 302e646c
140002DA0  6c006170 692d6d73 2d77696e 2d637274
140002DB0  2d72756e 74696d65 2d6c312d 312d302e
140002DC0  646c6c00 6170692d 6d732d77 696e2d63
140002DD0  72742d6d 6174682d 6c312d31 2d302e64
140002DE0  6c6c0000 6170692d 6d732d77 696e2d63
140002DF0  72742d6c 6f63616c 652d6c31 2d312d30
140002E00  2e646c6c 00006170 692d6d73 2d77696e
140002E10  2d637274 2d686561 702d6c31 2d312d30
140002E20  2e646c6c 00008b00 7374726c 656e0000
140002E30  6170692d 6d732d77 696e2d63 72742d73
140002E40  7472696e 672d6c31 2d312d30 2e646c6c
140002E50  00003c00 6d656d63 70790000
~~~

.data
~~~
140003000  32a2df2d 992b0000 00000000 00000000
140003010  00000000 00000000 00000000 00000000
140003020  00000000 00000000 00000000 00000000
140003030  00000000 00000000 00000000 00000000
140003040  cd5d20d2 66d4ffff ffffffff 01000000
140003050  01000000 02000000 00000800 00000000
140003060  00000002 00000000 ffffffff ffffffff
140003070  01000000 00000000 00000000 00000000
140003080  00000000 00000000 00000000 00000000
140003090  00000000 00000000 00000000 00000000
1400030A0  00000000 00000000 00000000 00000000
1400030B0  00000000 00000000 00000000 00000000
1400030C0  00000000 00000000 00000000 00000000
1400030D0  00000000 00000000 00000000 00000000
1400030E0  00000000 00000000 00000000 00000000
1400030F0  00000000 00000000 00000000 00000000
140003100  00000000 00000000 00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400011DE  xor ecx,ecx
1400011E0  mov rdx,100000001B3h
1400011EA  mov r8,9E3779B97F4A7C15h
1400011F4  nop dword ptr [rax]
1400011F8  nop dword ptr [rax+rax+0000000000000000h]
140001200  movzx eax,byte ptr [rsp+rcx+28h]
140001205  inc rcx
140001208  xor r8,rax
14000120B  imul r8,rdx
14000120F  cmp rcx,r9
140001212  jb 0000000140001200
140001214  mov rdx,r10
140001217  lea rcx,[0000000140002268h]
14000121E  call 0000000140001010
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
 * variant: B4
 * binary_sha256: 2dcd17ed7df27b3fcb2f964f9206c8e07d7feb9da6d154535ad78ef412661b2a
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

// ---- 0x140001070 main (size=480) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rbx
  size_t v5; // rax
  size_t v6; // r9
  size_t v7; // r8
  int v8; // ecx
  int v9; // ecx
  int v10; // edx
  int v11; // edx
  __int64 v12; // r10
  int v13; // ecx
  unsigned __int64 v14; // rdx
  char v15; // r8
  size_t v16; // rcx
  __int64 v17; // r8
  __int64 v18; // rax
  _BYTE v19[24]; // [rsp+28h] [rbp-30h]

  if ( argc != 2 )
  {
    puts("ERR usage");
    return 2;
  }
  v4 = argv[1];
  v5 = strlen(v4);
  if ( v5 != 0 && (v5 & 1) == 0 && v5 <= 0x28 )
  {
    v6 = v5 >> 1;
    v7 = 0;
    if ( v5 >> 1 == 0 )
    {
LABEL_30:
      puts("ERR varint");
      return 3;
    }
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
      v19[v7++] = v11 | (16 * v9);
      if ( v7 >= v6 )
      {
        v12 = 0;
        v13 = 0;
        v14 = 0;
        while ( v14 < 0xA )
        {
          v15 = v19[v14];
          if ( v13 == 63 && (v15 & 0x7Fu) > 1 )
            break;
          v12 |= (unsigned __int64)(v15 & 0x7F) << v13;
          if ( v15 >= 0 )
          {
            if ( v14 == 0 || v15 != 0 )
            {
              v16 = 0;
              v17 = 0x9E3779B97F4A7C15uLL;
              do
              {
                v18 = (unsigned __int8)v19[v16++];
                v17 = 0x100000001B3LL * (v18 ^ v17);
              }
              while ( v16 < v6 );
              sub_140001010("%llu %016llx\n", v12, v17);
              return 0;
            }
            goto LABEL_30;
          }
          v13 += 7;
          if ( ++v14 >= v6 )
            goto LABEL_30;
        }
        goto LABEL_30;
      }
    }
  }
  puts("ERR hex");
  return 2;
}

// ---- 0x140001517 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140001840 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140001888 nullsub_2 (size=1) ----
void nullsub_2()
{
  ;
}

// ---- 0x140001DE0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140001E00 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
