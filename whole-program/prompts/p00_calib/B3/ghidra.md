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
- Variant: `B3`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p00_calib / B3

## File
- binary: `p00_calib.exe`
- sha256: `41ec269bedc8caba8939cb8f875098e62b18c4782ef7b9857fa7b8b6ad842ee4`
- size: 9728 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x148C (VA 0x14000148C)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0xD0C | 0xE00 | 5.864 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140002000 | 0xDCC | 0xE00 | 4.136 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140003000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140004000 | 0x15C | 0x200 | 2.706 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140005000 | 0x2C | 0x200 | 0.656 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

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
- Security cookie (/GS): present (VA 0x140003040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

98 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140002010 | .rdata | ascii | `(*` |
| 0x140002018 | .rdata | ascii | `>*` |
| 0x140002020 | .rdata | ascii | `X*` |
| 0x140002028 | .rdata | ascii | `n*` |
| 0x140002078 | .rdata | ascii | `j,` |
| 0x140002088 | .rdata | ascii | `b+` |
| 0x1400020A8 | .rdata | ascii | `@+` |
| 0x1400020B8 | .rdata | ascii | `v+` |
| 0x1400020C8 | .rdata | ascii | `R+` |
| 0x1400020E0 | .rdata | ascii | `(,` |
| 0x1400020E8 | .rdata | ascii | `2,` |
| 0x140002100 | .rdata | ascii | `<,` |
| 0x140002148 | .rdata | ascii | `&+` |
| 0x140002210 | .rdata | ascii | `ERR usage` |
| 0x140002220 | .rdata | ascii | `ERR hex` |
| 0x140002228 | .rdata | ascii | `ERR varint` |
| 0x140002238 | .rdata | ascii | `%llu %016llx` |
| 0x1400022A8 | .rdata | ascii | `@0` |
| 0x1400022C0 | .rdata | ascii | `p!` |
| 0x140002368 | .rdata | ascii | `x!` |
| 0x140002410 | .rdata | ascii | `8$` |
| 0x1400027F8 | .rdata | ascii | `@ ` |
| 0x14000280C | .rdata | ascii | `0!` |
| 0x140002810 | .rdata | ascii | ` )` |
| 0x140002830 | .rdata | ascii | `4-` |
| 0x140002844 | .rdata | ascii | `T-` |
| 0x140002848 | .rdata | ascii | `x ` |
| 0x140002858 | .rdata | ascii | `v-` |
| 0x14000285C | .rdata | ascii | `h ` |
| 0x140002870 | .rdata | ascii | `\`!` |
| 0x140002898 | .rdata | ascii | `(*` |
| 0x1400028A0 | .rdata | ascii | `>*` |
| 0x1400028A8 | .rdata | ascii | `X*` |
| 0x1400028B0 | .rdata | ascii | `n*` |
| 0x140002900 | .rdata | ascii | `j,` |
| 0x140002910 | .rdata | ascii | `b+` |
| 0x140002930 | .rdata | ascii | `@+` |
| 0x140002940 | .rdata | ascii | `v+` |
| 0x140002950 | .rdata | ascii | `R+` |
| 0x140002968 | .rdata | ascii | `(,` |
| 0x140002970 | .rdata | ascii | `2,` |
| 0x140002988 | .rdata | ascii | `<,` |
| 0x1400029D0 | .rdata | ascii | `&+` |
| 0x1400029FA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140002A14 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140002A2A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140002A40 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140002A5A | .rdata | ascii | `InitializeSListHead` |
| 0x140002A70 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140002A8E | .rdata | ascii | `GetModuleHandleW` |
| 0x140002AA0 | .rdata | ascii | `KERNEL32.dll` |
| 0x140002AB0 | .rdata | ascii | `__C_specific_handler` |
| 0x140002AC8 | .rdata | ascii | `__current_exception` |
| 0x140002ADE | .rdata | ascii | `__current_exception_context` |
| 0x140002AFA | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140002B0E | .rdata | ascii | `__acrt_iob_func` |
| 0x140002B20 | .rdata | ascii | `puts` |
| 0x140002B28 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140002B3E | .rdata | utf16 | `f@` |
| 0x140002B42 | .rdata | ascii | `_seh_filter_exe` |
| 0x140002B50 | .rdata | utf16 | `eB` |
| 0x140002B54 | .rdata | ascii | `_set_app_type` |
| 0x140002B64 | .rdata | ascii | `__setusermatherr` |
| 0x140002B78 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140002B92 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140002BB4 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140002BD2 | .rdata | utf16 | `t6` |
| 0x140002BD6 | .rdata | ascii | `_initterm` |
| 0x140002BDE | .rdata | utf16 | `m7` |
| 0x140002BE2 | .rdata | ascii | `_initterm_e` |
| 0x140002BEC | .rdata | utf16 | `eU` |
| 0x140002BF0 | .rdata | ascii | `exit` |
| 0x140002BF8 | .rdata | ascii | `_exit` |
| 0x140002BFC | .rdata | utf16 | `tT` |
| 0x140002C00 | .rdata | ascii | `_set_fmode` |
| 0x140002C0E | .rdata | ascii | `__p___argc` |
| 0x140002C1C | .rdata | ascii | `__p___argv` |
| 0x140002C2A | .rdata | ascii | `_cexit` |
| 0x140002C34 | .rdata | ascii | `_c_exit` |
| 0x140002C3A | .rdata | utf16 | `t=` |
| 0x140002C3E | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140002C6C | .rdata | ascii | `_configthreadlocale` |
| 0x140002C82 | .rdata | ascii | `_set_new_mode` |
| 0x140002C92 | .rdata | ascii | `__p__commode` |
| 0x140002CA2 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140002CBE | .rdata | ascii | `_register_onexit_function` |
| 0x140002CDA | .rdata | ascii | `_crt_atexit` |
| 0x140002CE4 | .rdata | utf16 | `tg` |
| 0x140002CE8 | .rdata | ascii | `terminate` |
| 0x140002CF2 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140002D12 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140002D34 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140002D54 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140002D76 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140002D98 | .rdata | ascii | `strlen` |
| 0x140002DA0 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140002DC4 | .rdata | ascii | `memcpy` |
| 0x140003081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140002000  f8290000 00000000 122a0000 00000000
140002010  282a0000 00000000 3e2a0000 00000000
140002020  582a0000 00000000 6e2a0000 00000000
140002030  8c2a0000 00000000 00000000 00000000
140002040  ae2a0000 00000000 c62a0000 00000000
140002050  dc2a0000 00000000 c22d0000 00000000
140002060  00000000 00000000 802c0000 00000000
140002070  00000000 00000000 6a2c0000 00000000
140002080  00000000 00000000 622b0000 00000000
140002090  00000000 00000000 b22b0000 00000000
1400020A0  d42b0000 00000000 402b0000 00000000
1400020B0  902b0000 00000000 762b0000 00000000
1400020C0  f62b0000 00000000 522b0000 00000000
1400020D0  0c2c0000 00000000 1a2c0000 00000000
1400020E0  282c0000 00000000 322c0000 00000000
1400020F0  ee2b0000 00000000 e02b0000 00000000
140002100  3c2c0000 00000000 e62c0000 00000000
140002110  a02c0000 00000000 bc2c0000 00000000
140002120  d82c0000 00000000 00000000 00000000
140002130  1e2b0000 00000000 902c0000 00000000
140002140  fe2b0000 00000000 262b0000 00000000
140002150  0c2b0000 00000000 00000000 00000000
140002160  962d0000 00000000 00000000 00000000
140002170  b8170040 01000000 b8170040 01000000
140002180  b01c0040 01000000 d01c0040 01000000
140002190  d01c0040 01000000 00000000 00000000
1400021A0  921c0040 01000000 00000000 00000000
1400021B0  f4120040 01000000 00000000 00000000
1400021C0  00000000 00000000 2c120040 01000000
1400021D0  e4120040 01000000 00000000 00000000
1400021E0  00000000 00000000 00000000 00000000
1400021F0  00000000 00000000 00000000 00000000
140002200  ffffffff ffffffff ffffffff ffffffff
140002210  45525220 75736167 65000000 00000000
140002220  45525220 68657800 45525220 76617269
140002230  6e740000 00000000 256c6c75 20253031
140002240  366c6c78 0a000000 00000000 00000000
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
140002410  38240000 10000000 ad140000 c3140000
140002420  53160000 9d1a0000 ac1a0000 0e1b0000
140002430  5e1b0000 b31b0000 00100000 f00b0000
140002440  d61c0000 36000000 00000000 00000000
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
1400026E0  00000000 00000000 011b0400 1b521770
1400026F0  16601530 01040100 04820000 21050200
140002700  05340800 70100000 90100000 f4260000
140002710  21000200 00340800 70100000 90100000
140002720  f4260000 01060200 06320230 01040100
140002730  04420000 090f0600 0f640900 0f340800
140002740  0f520b70 f01b0000 02000000 39130000
140002750  3e140000 d61c0000 3e140000 72140000
140002760  84140000 d61c0000 3e140000 01060200
140002770  06320250 09040100 04220000 f01b0000
140002780  01000000 ab150000 35160000 f41c0000
140002790  35160000 01020100 02500000 010d0400
1400027A0  0d340a00 0d520650 010a0400 0a340600
1400027B0  0a320670 01140800 14640700 14540600
1400027C0  14340500 14121070 01000000 00000000
1400027D0  01000000 88280000 00000000 00000000
1400027E0  a02a0000 00200000 c8280000 00000000
1400027F0  00000000 fa2a0000 40200000 b8290000
140002800  00000000 00000000 f22c0000 30210000
140002810  20290000 00000000 00000000 122d0000
140002820  98200000 10290000 00000000 00000000
140002830  342d0000 88200000 00290000 00000000
140002840  00000000 542d0000 78200000 f0280000
140002850  00000000 00000000 762d0000 68200000
140002860  e8290000 00000000 00000000 a02d0000
140002870  60210000 00000000 00000000 00000000
140002880  00000000 00000000 f8290000 00000000
140002890  122a0000 00000000 282a0000 00000000
1400028A0  3e2a0000 00000000 582a0000 00000000
1400028B0  6e2a0000 00000000 8c2a0000 00000000
1400028C0  00000000 00000000 ae2a0000 00000000
1400028D0  c62a0000 00000000 dc2a0000 00000000
1400028E0  c22d0000 00000000 00000000 00000000
1400028F0  802c0000 00000000 00000000 00000000
140002900  6a2c0000 00000000 00000000 00000000
140002910  622b0000 00000000 00000000 00000000
140002920  b22b0000 00000000 d42b0000 00000000
140002930  402b0000 00000000 902b0000 00000000
140002940  762b0000 00000000 f62b0000 00000000
140002950  522b0000 00000000 0c2c0000 00000000
140002960  1a2c0000 00000000 282c0000 00000000
140002970  322c0000 00000000 ee2b0000 00000000
140002980  e02b0000 00000000 3c2c0000 00000000
140002990  e62c0000 00000000 a02c0000 00000000
1400029A0  bc2c0000 00000000 d82c0000 00000000
1400029B0  00000000 00000000 1e2b0000 00000000
1400029C0  902c0000 00000000 fe2b0000 00000000
1400029D0  262b0000 00000000 0c2b0000 00000000
1400029E0  00000000 00000000 962d0000 00000000
1400029F0  00000000 00000000 80045175 65727950
140002A00  6572666f 726d616e 6365436f 756e7465
140002A10  72004102 47657443 75727265 6e745072
140002A20  6f636573 73496400 45024765 74437572
140002A30  72656e74 54687265 61644964 00001903
140002A40  47657453 79737465 6d54696d 65417346
140002A50  696c6554 696d6500 9903496e 69746961
140002A60  6c697a65 534c6973 74486561 6400b705
140002A70  53657455 6e68616e 646c6564 45786365
140002A80  7074696f 6e46696c 74657200 a4024765
140002A90  744d6f64 756c6548 616e646c 65570000
140002AA0  4b45524e 454c3332 2e646c6c 00000800
140002AB0  5f5f435f 73706563 69666963 5f68616e
140002AC0  646c6572 00001b00 5f5f6375 7272656e
140002AD0  745f6578 63657074 696f6e00 1c005f5f
140002AE0  63757272 656e745f 65786365 7074696f
140002AF0  6e5f636f 6e746578 74005643 52554e54
140002B00  494d4531 34302e64 6c6c0000 00005f5f
140002B10  61637274 5f696f62 5f66756e 63009300
140002B20  70757473 00000300 5f5f7374 64696f5f
140002B30  636f6d6d 6f6e5f76 66707269 6e746600
140002B40  40005f73 65685f66 696c7465 725f6578
140002B50  65004200 5f736574 5f617070 5f747970
140002B60  65000900 5f5f7365 74757365 726d6174
140002B70  68657272 00001800 5f636f6e 66696775
140002B80  72655f6e 6172726f 775f6172 67760000
140002B90  33005f69 6e697469 616c697a 655f6e61
140002BA0  72726f77 5f656e76 69726f6e 6d656e74
140002BB0  00002800 5f676574 5f696e69 7469616c
140002BC0  5f6e6172 726f775f 656e7669 726f6e6d
140002BD0  656e7400 36005f69 6e697474 65726d00
140002BE0  37005f69 6e697474 65726d5f 65005500
140002BF0  65786974 00002300 5f657869 74005400
140002C00  5f736574 5f666d6f 64650000 04005f5f
140002C10  705f5f5f 61726763 00000500 5f5f705f
140002C20  5f5f6172 67760000 16005f63 65786974
140002C30  00001500 5f635f65 78697400 3d005f72
140002C40  65676973 7465725f 74687265 61645f6c
140002C50  6f63616c 5f657865 5f617465 7869745f
140002C60  63616c6c 6261636b 00000800 5f636f6e
140002C70  66696774 68726561 646c6f63 616c6500
140002C80  16005f73 65745f6e 65775f6d 6f646500
140002C90  01005f5f 705f5f63 6f6d6d6f 64650000
140002CA0  34005f69 6e697469 616c697a 655f6f6e
140002CB0  65786974 5f746162 6c650000 3c005f72
140002CC0  65676973 7465725f 6f6e6578 69745f66
140002CD0  756e6374 696f6e00 1e005f63 72745f61
140002CE0  74657869 74006700 7465726d 696e6174
140002CF0  65006170 692d6d73 2d77696e 2d637274
140002D00  2d737464 696f2d6c 312d312d 302e646c
140002D10  6c006170 692d6d73 2d77696e 2d637274
140002D20  2d72756e 74696d65 2d6c312d 312d302e
140002D30  646c6c00 6170692d 6d732d77 696e2d63
140002D40  72742d6d 6174682d 6c312d31 2d302e64
140002D50  6c6c0000 6170692d 6d732d77 696e2d63
140002D60  72742d6c 6f63616c 652d6c31 2d312d30
140002D70  2e646c6c 00006170 692d6d73 2d77696e
140002D80  2d637274 2d686561 702d6c31 2d312d30
140002D90  2e646c6c 00008b00 7374726c 656e0000
140002DA0  6170692d 6d732d77 696e2d63 72742d73
140002DB0  7472696e 672d6c31 2d312d30 2e646c6c
140002DC0  00003c00 6d656d63 70790000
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

1400011C4  je 0000000140001197
1400011C6  xor ecx,ecx
1400011C8  mov rdx,100000001B3h
1400011D2  mov r8,9E3779B97F4A7C15h
1400011DC  nop dword ptr [rax]
1400011E0  movzx eax,byte ptr [rsp+rcx+20h]
1400011E5  inc rcx
1400011E8  xor r8,rax
1400011EB  imul r8,rdx
1400011EF  cmp rcx,r9
1400011F2  jb 00000001400011E0
1400011F4  mov rdx,r10
1400011F7  lea rcx,[0000000140002238h]
1400011FE  call 0000000140001010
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
 * variant: B3
 * binary_sha256: 41ec269bedc8caba8939cb8f875098e62b18c4782ef7b9857fa7b8b6ad842ee4
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140003128;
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

// ---- 0x140001070 FUN_140001070 (size=443) ----

undefined8 FUN_140001070(int param_1,longlong param_2)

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
  byte abStack_28 [32];
  
  if (param_1 != 2) {
    puts("ERR usage");
    return 2;
  }
  _Str = *(char **)(param_2 + 8);
  sVar3 = strlen(_Str);
  if (((sVar3 == 0) || ((sVar3 & 1) != 0)) || (0x28 < sVar3)) {
LAB_14000120f:
    puts("ERR hex");
    return 2;
  }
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
      if ((iVar4 < 0) || (iVar5 < 0)) goto LAB_14000120f;
      abStack_28[uVar6] = (char)iVar4 << 4 | (byte)iVar5;
      uVar6 = uVar6 + 1;
    } while (uVar6 < uVar8);
    uVar9 = 0;
    iVar4 = 0;
    uVar6 = 0;
    do {
      if ((9 < uVar6) || ((bVar2 = abStack_28[uVar6], iVar4 == 0x3f && (1 < (bVar2 & 0x7f)))))
      break;
      uVar9 = uVar9 | (ulonglong)(bVar2 & 0x7f) << ((byte)iVar4 & 0x3f);
      if (-1 < (char)bVar2) {
        if (((uVar6 == 0) || (bVar2 != 0)) && (uVar6 != 0xffffffffffffffff)) {
          uVar6 = 0;
          uVar7 = 0x9e3779b97f4a7c15;
          do {
            pbVar1 = abStack_28 + uVar6;
            uVar6 = uVar6 + 1;
            uVar7 = (uVar7 ^ *pbVar1) * 0x100000001b3;
          } while (uVar6 < uVar8);
          FUN_140001010("%llu %016llx\n",uVar9,uVar7,uVar8);
          return 0;
        }
        break;
      }
      iVar4 = iVar4 + 7;
      uVar6 = uVar6 + 1;
    } while (uVar6 < uVar8);
  }
  puts("ERR varint");
  return 3;
}

// ---- 0x14000122C FUN_14000122c (size=182) ----

void FUN_14000122c(void)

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
  uVar5 = FUN_14000179c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140001790();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400018cc();
    atexit(FUN_140001908);
    uVar7 = FUN_140001794();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400017a4();
      bVar2 = FUN_1400017e0();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140001790);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140001790();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_1400017b4();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140001790();
      uVar5 = thunk_FUN_140001790();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400017fc(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x1400012E4 FUN_1400012e4 (size=16) ----

undefined8 FUN_1400012e4(void)

{
  FUN_1400017c4();
  return 0;
}

// ---- 0x1400012F4 FUN_1400012f4 (size=25) ----

void FUN_1400012f4(void)

{
  ulonglong uVar1;
  
  FUN_140001860();
  uVar1 = FUN_140001790();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001310 __scrt_common_main_seh (size=346) ----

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
  undefined1 uVar10;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_1400017fc(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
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
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_1400017ec();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_1400017f4();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001070(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_14000147c;
    }
  }
  FUN_1400017fc(7);
LAB_14000147c:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x14000148C entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x1400014A0 __scrt_acquire_startup_lock (size=57) ----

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
LAB_1400014ce:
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
      if (bVar2) goto LAB_1400014ce;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x1400014DC __scrt_initialize_crt (size=58) ----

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
  cVar1 = FUN_1400017b4();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_1400017b4();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_1400017b4();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001518 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_1400017fc(5);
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

// ---- 0x1400015A4 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001631) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_14000161a;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000161a:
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

// ---- 0x14000163C __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140001660 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400030b0 == '\0') || (param_2 == '\0')) {
    FUN_1400017b4();
    FUN_1400017b4();
  }
  return 1;
}

// ---- 0x14000168C _onexit (size=58) ----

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

// ---- 0x1400016C8 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400016E0 __security_init_cookie (size=175) ----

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

// ---- 0x140001790 FUN_140001790 (size=3) ----

undefined8 FUN_140001790(void)

{
  return 0;
}

// ---- 0x140001794 FUN_140001794 (size=6) ----

undefined8 FUN_140001794(void)

{
  return 1;
}

// ---- 0x14000179C FUN_14000179c (size=6) ----

undefined8 FUN_14000179c(void)

{
  return 0x4000;
}

// ---- 0x1400017A4 FUN_1400017a4 (size=14) ----

void FUN_1400017a4(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400017ab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400030f0);
  return;
}

// ---- 0x1400017B4 FUN_1400017b4 (size=3) ----

undefined1 FUN_1400017b4(void)

{
  return 1;
}

// ---- 0x1400017B8 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400017BC FUN_1400017bc (size=8) ----

undefined * FUN_1400017bc(void)

{
  return &DAT_140003100;
}

// ---- 0x1400017C4 FUN_1400017c4 (size=27) ----

void FUN_1400017c4(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400017bc();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400017E0 FUN_1400017e0 (size=12) ----

bool FUN_1400017e0(void)

{
  return DAT_140003004 == 0;
}

// ---- 0x1400017EC FUN_1400017ec (size=8) ----

undefined * FUN_1400017ec(void)

{
  return &DAT_140003120;
}

// ---- 0x1400017F4 FUN_1400017f4 (size=8) ----

undefined * FUN_1400017f4(void)

{
  return &DAT_140003118;
}

// ---- 0x1400017FC FUN_1400017fc (size=5) ----

void FUN_1400017fc(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x14000180C __scrt_is_managed_app (size=82) ----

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

// ---- 0x140001860 FUN_140001860 (size=14) ----

void FUN_140001860(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001867. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140001870);
  return;
}

// ---- 0x140001870 FUN_140001870 (size=90) ----

undefined8 FUN_140001870(undefined8 *param_1)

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

// ---- 0x1400018CC FUN_1400018cc (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400018cc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400026d0; puVar1 < &DAT_1400026d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001908 FUN_140001908 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001908(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400026e0; puVar1 < &DAT_1400026e0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001944 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140001a2f) */
/* WARNING: Removing unreachable block (ram,0x000140001a1f) */
/* WARNING: Removing unreachable block (ram,0x0001400019fa) */
/* WARNING: Removing unreachable block (ram,0x00014000197e) */
/* WARNING: Removing unreachable block (ram,0x00014000195c) */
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

// ---- 0x140001BE0 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140003090 != 0;
}

// ---- 0x140001CB0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140001cb0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140001CD6 FUN_140001cd6 (size=29) ----

void FUN_140001cd6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140001CF4 FUN_140001cf4 (size=23) ----

bool FUN_140001cf4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
