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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140003108;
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

// ---- 0x140001070 FUN_140001070 (size=480) ----

void FUN_140001070(int param_1,longlong param_2)

{
  byte *pbVar1;
  byte bVar2;
  char *_Str;
  size_t sVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  undefined1 auStack_58 [40];
  byte abStack_30 [24];
  ulonglong local_18;
  
  local_18 = DAT_140003000 ^ (ulonglong)auStack_58;
  if (param_1 != 2) {
    puts("ERR usage");
    FUN_140001260(local_18 ^ (ulonglong)auStack_58);
    return;
  }
  _Str = *(char **)(param_2 + 8);
  sVar3 = strlen(_Str);
  if (((sVar3 == 0) || ((sVar3 & 1) != 0)) || (0x28 < sVar3)) {
LAB_140001227:
    puts("ERR hex");
  }
  else {
    uVar8 = sVar3 >> 1;
    uVar6 = 0;
    if (uVar8 != 0) {
      do {
        bVar2 = _Str[uVar6 * 2];
        if (bVar2 - 0x30 < 10) {
          iVar4 = bVar2 - 0x30;
        }
        else if (bVar2 - 0x61 < 6) {
          iVar4 = bVar2 - 0x57;
        }
        else if (bVar2 - 0x41 < 6) {
          iVar4 = bVar2 - 0x37;
        }
        else {
          iVar4 = -1;
        }
        bVar2 = _Str[uVar6 * 2 + 1];
        if (bVar2 - 0x30 < 10) {
          iVar5 = bVar2 - 0x30;
        }
        else if (bVar2 - 0x61 < 6) {
          iVar5 = bVar2 - 0x57;
        }
        else if (bVar2 - 0x41 < 6) {
          iVar5 = bVar2 - 0x37;
        }
        else {
          iVar5 = -1;
        }
        if ((iVar4 < 0) || (iVar5 < 0)) goto LAB_140001227;
        abStack_30[uVar6] = (char)iVar4 << 4 | (byte)iVar5;
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar8);
      uVar9 = 0;
      iVar4 = 0;
      uVar6 = 0;
      do {
        if ((9 < uVar6) || ((bVar2 = abStack_30[uVar6], iVar4 == 0x3f && (1 < (bVar2 & 0x7f)))))
        break;
        uVar9 = uVar9 | (ulonglong)(bVar2 & 0x7f) << ((byte)iVar4 & 0x3f);
        if (-1 < (char)bVar2) {
          if (((uVar6 == 0) || (bVar2 != 0)) && (uVar6 != 0xffffffffffffffff)) {
            uVar6 = 0;
            uVar7 = 0x9e3779b97f4a7c15;
            do {
              pbVar1 = abStack_30 + uVar6;
              uVar6 = uVar6 + 1;
              uVar7 = (uVar7 ^ *pbVar1) * 0x100000001b3;
            } while (uVar6 < uVar8);
            FUN_140001010("%llu %016llx\n",uVar9,uVar7,uVar8);
            goto LAB_140001239;
          }
          break;
        }
        iVar4 = iVar4 + 7;
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar8);
    }
    puts("ERR varint");
  }
LAB_140001239:
  FUN_140001260(local_18 ^ (ulonglong)auStack_58);
  return;
}

// ---- 0x140001260 FUN_140001260 (size=30) ----

void FUN_140001260(longlong param_1)

{
  if ((param_1 == DAT_140003000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001510();
  return;
}

// ---- 0x140001280 FUN_140001280 (size=182) ----

void FUN_140001280(void)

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
  uVar5 = FUN_14000181c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140001810();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000195c();
    atexit(FUN_1400019a0);
    uVar7 = FUN_140001814();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140001824();
      bVar2 = FUN_140001868();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140001810);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140001810();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140001834();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140001810();
      uVar5 = thunk_FUN_140001810();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140001884(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001340 FUN_140001340 (size=16) ----

undefined8 FUN_140001340(void)

{
  FUN_14000184c();
  return 0;
}

// ---- 0x140001350 FUN_140001350 (size=25) ----

void FUN_140001350(void)

{
  ulonglong uVar1;
  
  FUN_1400018e8();
  uVar1 = FUN_140001810();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x14000136C __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

int __scrt_common_main_seh(void)

{
  longlong lVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint *puVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140001884(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_140003080 != 1) {
      if (DAT_140003080 == 0) {
        DAT_140003080 = 1;
        iVar4 = _initterm_e(&DAT_1400021c0,&DAT_1400021d8);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400021a8,&DAT_1400021b8);
        DAT_140003080 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140001874();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_14000187c();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_140001070(*puVar8,lVar1);
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_1400014d8;
    }
  }
  FUN_140001884(7);
LAB_1400014d8:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x1400014F0 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140001510 FUN_140001510 (size=8) ----

void FUN_140001510(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001518 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001546:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140003088 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140003088;
        pvVar1 = DAT_140003088;
      }
      DAT_140003088 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001546;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001554 __scrt_initialize_crt (size=58) ----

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
    DAT_140003090 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140001834();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140001834();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140001834();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001590 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_140003091 == '\0') {
    if (1 < param_1) {
      FUN_140001884(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_140003098 = 0xffffffffffffffff;
      uRam00000001400030a0 = 0xffffffffffffffff;
      _DAT_1400030a8 = 0xffffffffffffffff;
      _DAT_1400030b0 = 0xffffffffffffffff;
      uRam00000001400030b8 = 0xffffffffffffffff;
      _DAT_1400030c0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_140003098);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400030b0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_140003091 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x14000161C __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400016a9) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f8; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001692;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001692:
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

// ---- 0x1400016B4 __scrt_release_startup_lock (size=36) ----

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
    DAT_140003088 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x1400016D8 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140003090 == '\0') || (param_2 == '\0')) {
    FUN_140001834();
    FUN_140001834();
  }
  return 1;
}

// ---- 0x140001704 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_140003098 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140003098);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140001740 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140001758 __security_init_cookie (size=175) ----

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
  
  if (DAT_140003000 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140003000 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140003000 == 0x2b992ddfa232) {
      DAT_140003000 = 0x2b992ddfa233;
    }
  }
  _DAT_140003040 = ~DAT_140003000;
  return;
}

// ---- 0x140001810 FUN_140001810 (size=3) ----

undefined8 FUN_140001810(void)

{
  return 0;
}

// ---- 0x140001814 FUN_140001814 (size=6) ----

undefined8 FUN_140001814(void)

{
  return 1;
}

// ---- 0x14000181C FUN_14000181c (size=6) ----

undefined8 FUN_14000181c(void)

{
  return 0x4000;
}

// ---- 0x140001824 FUN_140001824 (size=14) ----

void FUN_140001824(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000182b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400030d0);
  return;
}

// ---- 0x140001834 FUN_140001834 (size=3) ----

undefined1 FUN_140001834(void)

{
  return 1;
}

// ---- 0x140001840 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001844 FUN_140001844 (size=8) ----

undefined * FUN_140001844(void)

{
  return &DAT_1400030e0;
}

// ---- 0x14000184C FUN_14000184c (size=27) ----

void FUN_14000184c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140001844();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140001868 FUN_140001868 (size=12) ----

bool FUN_140001868(void)

{
  return DAT_14000304c == 0;
}

// ---- 0x140001874 FUN_140001874 (size=8) ----

undefined * FUN_140001874(void)

{
  return &DAT_140003100;
}

// ---- 0x14000187C FUN_14000187c (size=8) ----

undefined * FUN_14000187c(void)

{
  return &DAT_1400030f8;
}

// ---- 0x140001884 FUN_140001884 (size=5) ----

void FUN_140001884(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140001894 __scrt_is_managed_app (size=82) ----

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

// ---- 0x1400018E8 FUN_1400018e8 (size=14) ----

void FUN_1400018e8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400018ef. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140001900);
  return;
}

// ---- 0x140001900 FUN_140001900 (size=90) ----

undefined8 FUN_140001900(undefined8 *param_1)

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

// ---- 0x14000195C FUN_14000195c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000195c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140002778; puVar1 < &DAT_140002778; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400019A0 FUN_1400019a0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400019a0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140002788; puVar1 < &DAT_140002788; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400019DC __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140001ac7) */
/* WARNING: Removing unreachable block (ram,0x000140001ab7) */
/* WARNING: Removing unreachable block (ram,0x000140001a92) */
/* WARNING: Removing unreachable block (ram,0x000140001a16) */
/* WARNING: Removing unreachable block (ram,0x0001400019f4) */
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
    _DAT_140003058 = 0x8000;
    _DAT_140003060 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400030ec = DAT_1400030ec | 1;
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
      DAT_1400030ec = DAT_1400030ec | 2;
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
  _DAT_140003050 = 1;
  DAT_140003054 = 2;
  uVar7 = DAT_140003068 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140003050 = 2;
    DAT_140003054 = 6;
    uVar7 = DAT_140003068 & 0xffffffffffffffee;
  }
  DAT_140003068 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140003050 = 3;
      uVar5 = DAT_140003054 | 8;
      uVar7 = DAT_140003068;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140003050 = 5;
        uVar5 = DAT_140003054 | 0x28;
        uVar7 = DAT_140003068 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140003054 = DAT_140003054 | 0x68;
          _DAT_140003050 = 6;
          uVar5 = DAT_140003054;
          uVar7 = DAT_140003068 & 0xffffffffffffffd9;
        }
      }
      DAT_140003068 = uVar7;
      DAT_140003054 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140003068 = DAT_140003068 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_1400030f0 = uVar8 & 0x400ff;
        DAT_140003068 = DAT_140003068 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400030f0) {
          DAT_140003068 = DAT_140003068 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140003068 = DAT_140003068 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140001C78 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140003070 != 0;
}

// ---- 0x140001D2C FUN_140001d2c (size=29) ----

undefined8 FUN_140001d2c(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_140001d4c(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140001D4C FUN_140001d4c (size=99) ----

void FUN_140001d4c(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_140001260(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140001DE0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140001de0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140001E06 FUN_140001e06 (size=29) ----

void FUN_140001e06(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140001E24 FUN_140001e24 (size=23) ----

bool FUN_140001e24(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
