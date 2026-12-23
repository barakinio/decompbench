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
- Variant: `B0`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p04_obj / B0

## File
- binary: `p04_obj.exe`
- sha256: `65f8e83e02b33da6abb171cb00489f831d19c51a35c4c744b2b2abb2680aa825`
- size: 22016 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2940 (VA 0x140002940)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x32DD | 0x3400 | 5.449 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x11A8 | 0x1200 | 3.990 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x380 | 0x400 | 2.521 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x444 | 0x600 | 3.148 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x2C | 0x200 | 0.652 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (5): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (37): `malloc`, `_errno`, `__acrt_iob_func`, `fread`, `puts`, `__stdio_common_vfprintf`, `realloc`, `strtoll`, `strcmp`, `strlen`, `_seh_filter_exe`, `free`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`, `_set_app_type`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140007200)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

158 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005020 | .rdata | ascii | `8^` |
| 0x140005028 | .rdata | ascii | `N^` |
| 0x140005030 | .rdata | ascii | `l^` |
| 0x140005038 | .rdata | ascii | `~^` |
| 0x140005078 | .rdata | ascii | `&_` |
| 0x140005080 | .rdata | ascii | `0_` |
| 0x140005088 | .rdata | ascii | `:_` |
| 0x140005090 | .rdata | ascii | `L_` |
| 0x140005098 | .rdata | ascii | `T_` |
| 0x1400050A0 | .rdata | ascii | `\\_` |
| 0x1400050A8 | .rdata | ascii | `v_` |
| 0x1400050F8 | .rdata | ascii | `2\`` |
| 0x140005100 | .rdata | ascii | `>\`` |
| 0x140005108 | .rdata | ascii | `L\`` |
| 0x140005110 | .rdata | ascii | `T\`` |
| 0x140005118 | .rdata | ascii | `\\\`` |
| 0x140005120 | .rdata | ascii | `j\`` |
| 0x140005128 | .rdata | ascii | `x\`` |
| 0x140005170 | .rdata | ascii | `,a` |
| 0x140005178 | .rdata | ascii | `Ha` |
| 0x140005180 | .rdata | ascii | `\`a` |
| 0x140005188 | .rdata | ascii | `na` |
| 0x1400051B8 | .rdata | ascii | `@B` |
| 0x1400051C0 | .rdata | ascii | `\`B` |
| 0x1400051C8 | .rdata | ascii | `\`B` |
| 0x1400051D8 | .rdata | ascii | `#B` |
| 0x140005208 | .rdata | ascii | `p&` |
| 0x140005510 | .rdata | ascii | `HU` |
| 0x140005534 | .rdata | ascii | `%=` |
| 0x14000554C | .rdata | ascii | `00` |
| 0x140005550 | .rdata | ascii | `\`@` |
| 0x140005560 | .rdata | ascii | `pB` |
| 0x1400059D4 | .rdata | ascii | `*(` |
| 0x1400059D8 | .rdata | ascii | `pB` |
| 0x1400059DC | .rdata | ascii | `*(` |
| 0x140005BDC | .rdata | ascii | `0\\` |
| 0x140005BF0 | .rdata | ascii | `x\\` |
| 0x140005C00 | .rdata | ascii | `HP` |
| 0x140005C14 | .rdata | ascii | `xP` |
| 0x140005C50 | .rdata | ascii | `8^` |
| 0x140005C58 | .rdata | ascii | `N^` |
| 0x140005C60 | .rdata | ascii | `l^` |
| 0x140005C68 | .rdata | ascii | `~^` |
| 0x140005CA8 | .rdata | ascii | `&_` |
| 0x140005CB0 | .rdata | ascii | `0_` |
| 0x140005CB8 | .rdata | ascii | `:_` |
| 0x140005CC0 | .rdata | ascii | `L_` |
| 0x140005CC8 | .rdata | ascii | `T_` |
| 0x140005CD0 | .rdata | ascii | `\\_` |
| 0x140005CD8 | .rdata | ascii | `v_` |
| 0x140005D28 | .rdata | ascii | `2\`` |
| 0x140005D30 | .rdata | ascii | `>\`` |
| 0x140005D38 | .rdata | ascii | `L\`` |
| 0x140005D40 | .rdata | ascii | `T\`` |
| 0x140005D48 | .rdata | ascii | `\\\`` |
| 0x140005D50 | .rdata | ascii | `j\`` |
| 0x140005D58 | .rdata | ascii | `x\`` |
| 0x140005DA0 | .rdata | ascii | `,a` |
| 0x140005DA8 | .rdata | ascii | `Ha` |
| 0x140005DB0 | .rdata | ascii | `\`a` |
| 0x140005DB8 | .rdata | ascii | `na` |
| 0x140005DDA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005DF4 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005E0A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005E20 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140005E3A | .rdata | ascii | `InitializeSListHead` |
| 0x140005E50 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005E6E | .rdata | ascii | `GetStartupInfoW` |
| 0x140005E80 | .rdata | ascii | `GetModuleHandleW` |
| 0x140005E92 | .rdata | ascii | `KERNEL32.dll` |
| 0x140005EA2 | .rdata | ascii | `__C_specific_handler` |
| 0x140005EBA | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005EDA | .rdata | ascii | `__current_exception` |
| 0x140005EF0 | .rdata | ascii | `__current_exception_context` |
| 0x140005F0C | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140005F20 | .rdata | ascii | `free` |
| 0x140005F28 | .rdata | ascii | `malloc` |
| 0x140005F32 | .rdata | ascii | `_errno` |
| 0x140005F3C | .rdata | ascii | `__acrt_iob_func` |
| 0x140005F4E | .rdata | ascii | `fread` |
| 0x140005F56 | .rdata | ascii | `puts` |
| 0x140005F5E | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140005F78 | .rdata | ascii | `realloc` |
| 0x140005F82 | .rdata | ascii | `strtoll` |
| 0x140005F8C | .rdata | ascii | `strcmp` |
| 0x140005F96 | .rdata | ascii | `strlen` |
| 0x140005FA0 | .rdata | ascii | `_seh_filter_exe` |
| 0x140005FB2 | .rdata | ascii | `_set_app_type` |
| 0x140005FBE | .rdata | utf16 | `e[` |
| 0x140005FC2 | .rdata | ascii | `__setusermatherr` |
| 0x140005FD6 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140005FF0 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140006012 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140006034 | .rdata | ascii | `_initterm` |
| 0x140006040 | .rdata | ascii | `_initterm_e` |
| 0x14000604E | .rdata | ascii | `exit` |
| 0x140006056 | .rdata | ascii | `_exit` |
| 0x14000605E | .rdata | ascii | `_set_fmode` |
| 0x14000606C | .rdata | ascii | `__p___argc` |
| 0x14000607A | .rdata | ascii | `__p___argv` |
| 0x140006088 | .rdata | ascii | `_cexit` |
| 0x140006092 | .rdata | ascii | `_c_exit` |
| 0x14000609C | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x1400060CA | .rdata | ascii | `_configthreadlocale` |
| 0x1400060E0 | .rdata | ascii | `_set_new_mode` |
| 0x1400060EC | .rdata | utf16 | `eM` |
| 0x1400060F0 | .rdata | ascii | `__p__commode` |
| 0x140006100 | .rdata | ascii | `_seh_filter_dll` |
| 0x140006112 | .rdata | ascii | `_initialize_onexit_table` |
| 0x14000612E | .rdata | ascii | `_register_onexit_function` |
| 0x14000614A | .rdata | ascii | `_execute_onexit_table` |
| 0x140006162 | .rdata | ascii | `_crt_atexit` |
| 0x140006170 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x140006186 | .rdata | ascii | `terminate` |
| 0x140006190 | .rdata | ascii | `ucrtbased.dll` |
| 0x14000619C | .rdata | utf16 | `l<` |
| 0x1400061A0 | .rdata | ascii | `memcpy` |
| 0x140007000 | .data | ascii | `scale` |
| 0x140007008 | .data | ascii | `offset` |
| 0x140007010 | .data | ascii | `accum` |
| 0x140007018 | .data | ascii | `mix` |
| 0x140007020 | .data | ascii | `ERR mem` |
| 0x140007028 | .data | ascii | `new` |
| 0x14000702C | .data | ascii | `mix` |
| 0x140007030 | .data | ascii | `ERR cmd` |
| 0x140007038 | .data | ascii | `scale` |
| 0x140007040 | .data | ascii | `offset` |
| 0x140007048 | .data | ascii | `ERR cmd` |
| 0x140007050 | .data | ascii | `accum` |
| 0x140007058 | .data | ascii | `ERR cmd` |
| 0x140007060 | .data | ascii | `ERR cmd` |
| 0x140007068 | .data | ascii | `ERR handle` |
| 0x140007078 | .data | ascii | `ERR handle` |
| 0x140007088 | .data | ascii | `ERR cmd` |
| 0x140007090 | .data | ascii | `ERR mem` |
| 0x140007098 | .data | ascii | `ERR mem` |
| 0x1400070A0 | .data | ascii | `new %d %s` |
| 0x1400070AC | .data | ascii | `step` |
| 0x1400070B8 | .data | ascii | `ERR cmd` |
| 0x1400070C0 | .data | ascii | `ERR handle` |
| 0x1400070D0 | .data | ascii | `%lld step %lld` |
| 0x1400070E0 | .data | ascii | `reset` |
| 0x1400070E8 | .data | ascii | `ERR cmd` |
| 0x1400070F0 | .data | ascii | `ERR handle` |
| 0x140007100 | .data | ascii | `%lld reset` |
| 0x14000710C | .data | ascii | `info` |
| 0x140007118 | .data | ascii | `ERR cmd` |
| 0x140007120 | .data | ascii | `ERR handle` |
| 0x140007130 | .data | ascii | `%lld %s refs=%u` |
| 0x140007148 | .data | ascii | `release` |
| 0x140007150 | .data | ascii | `ERR cmd` |
| 0x140007158 | .data | ascii | `ERR handle` |
| 0x140007168 | .data | ascii | `release %lld freed=%d live=%u` |
| 0x140007188 | .data | ascii | `stats` |
| 0x140007190 | .data | ascii | `ERR cmd` |
| 0x140007198 | .data | ascii | `stats live=%u slots=%d` |
| 0x1400071B0 | .data | ascii | `ERR cmd` |
| 0x140007241 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  d85d0000 00000000 f25d0000 00000000
140005010  085e0000 00000000 1e5e0000 00000000
140005020  385e0000 00000000 4e5e0000 00000000
140005030  6c5e0000 00000000 7e5e0000 00000000
140005040  00000000 00000000 a05e0000 00000000
140005050  b85e0000 00000000 d85e0000 00000000
140005060  ee5e0000 00000000 9e610000 00000000
140005070  00000000 00000000 265f0000 00000000
140005080  305f0000 00000000 3a5f0000 00000000
140005090  4c5f0000 00000000 545f0000 00000000
1400050A0  5c5f0000 00000000 765f0000 00000000
1400050B0  805f0000 00000000 8a5f0000 00000000
1400050C0  945f0000 00000000 9e5f0000 00000000
1400050D0  1e5f0000 00000000 c05f0000 00000000
1400050E0  d45f0000 00000000 ee5f0000 00000000
1400050F0  10600000 00000000 32600000 00000000
140005100  3e600000 00000000 4c600000 00000000
140005110  54600000 00000000 5c600000 00000000
140005120  6a600000 00000000 78600000 00000000
140005130  86600000 00000000 90600000 00000000
140005140  9a600000 00000000 c8600000 00000000
140005150  de600000 00000000 ee600000 00000000
140005160  fe600000 00000000 10610000 00000000
140005170  2c610000 00000000 48610000 00000000
140005180  60610000 00000000 6e610000 00000000
140005190  84610000 00000000 b05f0000 00000000
1400051A0  00000000 00000000 90350040 01000000
1400051B0  90350040 01000000 40420040 01000000
1400051C0  60420040 01000000 60420040 01000000
1400051D0  00000000 00000000 23420040 01000000
1400051E0  00000000 00000000 80260040 01000000
1400051F0  00000000 00000000 00000000 00000000
140005200  b0250040 01000000 70260040 01000000
140005210  00000000 00000000 00000000 00000000
140005220  00000000 00000000 00000000 00000000
140005230  00000000 00000000 00000000 00000000
140005240  40010000 00000000 00000000 00000000
140005250  00000000 00000000 00000000 00000000
140005260  00000000 00000000 00000000 00000000
140005270  00000000 00000000 00000000 00000000
140005280  00000000 00000000 00000000 00000000
140005290  00000000 00000000 00720040 01000000
1400052A0  00000000 00000000 00000000 00000000
1400052B0  a8510040 01000000 b8510040 01000000
1400052C0  00000000 00000000 00000000 00000000
1400052D0  00010000 00000000 00000000 00000000
1400052E0  00000000 00000000 00000000 00000000
1400052F0  00000000 00000000 00000000 00000000
140005300  00000000 00000000 00000000 00000000
140005310  00000000 00000000 00000000 00000000
140005320  00000000 00000000 00000000 00000000
140005330  00000000 00000000 00000000 00000000
140005340  00550040 01000000 00000000 00000000
140005350  00000000 00000000 b0510040 01000000
140005360  c0510040 01000000 c8510040 01000000
140005370  d0510040 01000000 d8510040 01000000
140005380  00000000 00000000 00000000 00000000
140005390  00000000 00000000 00000000 00000000
1400053A0  00000000 00000000 00000000 00000000
1400053B0  00000000 00000000 00000000 00000000
1400053C0  00000000 00000000 00000000 00000000
1400053D0  00000000 00000000 00000000 00000000
1400053E0  00000000 00000000 00000000 00000000
1400053F0  00000000 00000000 00000000 00000000
140005400  00000000 00000000 00000000 00000000
140005410  00000000 00000000 00000000 00000000
140005420  00000000 00000000 00000000 00000000
140005430  00000000 00000000 00000000 00000000
140005440  00000000 00000000 00000000 00000000
140005450  00000000 00000000 00000000 00000000
140005460  00000000 00000000 00000000 00000000
140005470  00000000 00000000 00000000 00000000
140005480  00000000 00000000 00000000 00000000
140005490  00000000 00000000 00000000 00000000
1400054A0  00000000 00000000 00000000 00000000
1400054B0  00000000 00000000 00000000 00000000
1400054C0  00000000 00000000 00000000 00000000
1400054D0  00000000 00000000 00000000 00000000
1400054E0  00000000 00000000 00000000 00000000
1400054F0  00000000 00000000 00000000 00000000
140005500  18000000 03800380 18550000 30000000
140005510  48550000 20000000 c02a0000 072b0000
140005520  b72e0000 ae350000 b5370000 e0390000
140005530  0f3d0000 253d0000 973d0000 023e0000
140005540  823e0000 aa3e0000 00100000 30300000
140005550  60400000 46000000 d0410000 53000000
140005560  70420000 6d000000 00000000 00000000
140005570  00000000 00000000 00000000 00000000
140005580  00000000 00000000 00000000 00000000
140005590  00000000 00000000 00000000 00000000
1400055A0  00000000 00000000 00000000 00000000
1400055B0  00000000 00000000 00000000 00000000
1400055C0  00000000 00000000 00000000 00000000
1400055D0  00000000 00000000 00000000 00000000
1400055E0  00000000 00000000 00000000 00000000
1400055F0  00000000 00000000 00000000 00000000
140005600  00000000 00000000 00000000 00000000
140005610  00000000 00000000 00000000 00000000
140005620  00000000 00000000 00000000 00000000
140005630  00000000 00000000 00000000 00000000
140005640  00000000 00000000 00000000 00000000
140005650  00000000 00000000 00000000 00000000
140005660  00000000 00000000 00000000 00000000
140005670  00000000 00000000 00000000 00000000
140005680  00000000 00000000 00000000 00000000
140005690  00000000 00000000 00000000 00000000
1400056A0  00000000 00000000 00000000 00000000
1400056B0  00000000 00000000 00000000 00000000
1400056C0  00000000 00000000 00000000 00000000
1400056D0  00000000 00000000 00000000 00000000
1400056E0  00000000 00000000 00000000 00000000
1400056F0  00000000 00000000 00000000 00000000
140005700  00000000 00000000 00000000 00000000
140005710  00000000 00000000 00000000 00000000
140005720  00000000 00000000 00000000 00000000
140005730  00000000 00000000 00000000 00000000
140005740  00000000 00000000 00000000 00000000
140005750  00000000 00000000 00000000 00000000
140005760  00000000 00000000 00000000 00000000
140005770  00000000 00000000 00000000 00000000
140005780  00000000 00000000 00000000 00000000
140005790  00000000 00000000 00000000 00000000
1400057A0  00000000 00000000 00000000 00000000
1400057B0  00000000 00000000 00000000 00000000
1400057C0  00000000 00000000 00000000 00000000
1400057D0  00000000 00000000 00000000 00000000
1400057E0  00000000 00000000 00000000 00000000
1400057F0  00000000 00000000 00000000 00000000
140005800  00000000 00000000 00000000 00000000
140005810  00000000 00000000 00000000 00000000
140005820  00000000 00000000 00000000 00000000
140005830  00000000 00000000 00000000 00000000
140005840  00000000 00000000 00000000 00000000
140005850  00000000 00000000 00000000 00000000
140005860  00000000 00000000 00000000 00000000
140005870  00000000 00000000 00000000 00000000
140005880  00000000 00000000 00000000 00000000
140005890  00000000 00000000 00000000 00000000
1400058A0  00000000 00000000 00000000 00000000
1400058B0  00000000 00000000 00000000 00000000
1400058C0  01090100 09220000 01090100 09620000
1400058D0  01090100 09620000 01040100 04620000
1400058E0  010e0100 0e620000 010e0100 0e420000
1400058F0  010e0100 0e420000 01090100 09420000
140005900  010e0100 0e220000 010e0100 0e420000
140005910  010e0100 0e220000 010e0100 0e220000
140005920  01090100 09220000 010e0100 0e820000
140005930  01090100 09620000 010e0100 0e620000
140005940  010e0100 0e620000 01180100 18620000
140005950  01180100 18620000 010e0100 0e620000
140005960  01090100 09a20000 01090100 09220000
140005970  01070200 07016900 01040100 04420000
140005980  01040100 04420000 01040100 04420000
140005990  01040100 04420000 01040100 04620000
1400059A0  01040100 04820000 01040100 04420000
1400059B0  01040100 04420000 01040100 04420000
1400059C0  09040100 04c20000 d6400000 01000000
1400059D0  e5260000 2a280000 70420000 2a280000
1400059E0  01060200 06320250 01040100 04420000
1400059F0  01090100 09420000 01090100 09620000
140005A00  01090100 09820000 01090100 09620000
140005A10  09090100 09a20000 d6400000 01000000
140005A20  1f2e0000 822e0000 a0420000 822e0000
140005A30  01060200 06320250 01040100 04820000
140005A40  01080100 08420000 01080100 08420000
140005A50  010c0100 0c420000 010a0300 0ac20670
140005A60  05600000 01170100 17620000 01040100
140005A70  04420000 01040100 04420000 01040100
140005A80  04420000 01040100 04420000 01040100
140005A90  04420000 01040100 04420000 01090100
140005AA0  09420000 010e0100 0e620000 01040100
140005AB0  04620000 01060200 06720270 01040100
140005AC0  04420000 01040100 04420000 01040100
140005AD0  04620000 01040100 04220000 01090300
140005AE0  09011400 02700000 01040100 04620000
140005AF0  01040100 04420000 01040100 04420000
140005B00  01090100 09620000 010a0400 0a340600
140005B10  0a320670 010a0400 0a340600 0a320670
140005B20  01090100 09220000 01090100 09420000
140005B30  01090100 09220000 01040100 04620000
140005B40  01090100 09420000 01090100 09620000
140005B50  01090100 09620000 01090100 09420000
140005B60  01090100 09420000 01090100 09420000
140005B70  01090100 09420000 01130100 13420000
140005B80  01130100 13420000 01130100 13420000
140005B90  01130100 13420000 01130100 13420000
140005BA0  19150200 06b20230 f03e0000 50000000
140005BB0  01040100 04220000 01000000 00000000
140005BC0  01000000 01130100 13a20000 01180100
140005BD0  18420000 00000000 01000000 305c0000
140005BE0  00000000 00000000 925e0000 00500000
140005BF0  785c0000 00000000 00000000 0c5f0000
140005C00  48500000 a85c0000 00000000 00000000
140005C10  90610000 78500000 00000000 00000000
140005C20  00000000 00000000 00000000 00000000
140005C30  d85d0000 00000000 f25d0000 00000000
140005C40  085e0000 00000000 1e5e0000 00000000
140005C50  385e0000 00000000 4e5e0000 00000000
140005C60  6c5e0000 00000000 7e5e0000 00000000
140005C70  00000000 00000000 a05e0000 00000000
140005C80  b85e0000 00000000 d85e0000 00000000
140005C90  ee5e0000 00000000 9e610000 00000000
140005CA0  00000000 00000000 265f0000 00000000
140005CB0  305f0000 00000000 3a5f0000 00000000
140005CC0  4c5f0000 00000000 545f0000 00000000
140005CD0  5c5f0000 00000000 765f0000 00000000
140005CE0  805f0000 00000000 8a5f0000 00000000
140005CF0  945f0000 00000000 9e5f0000 00000000
140005D00  1e5f0000 00000000 c05f0000 00000000
140005D10  d45f0000 00000000 ee5f0000 00000000
140005D20  10600000 00000000 32600000 00000000
140005D30  3e600000 00000000 4c600000 00000000
140005D40  54600000 00000000 5c600000 00000000
140005D50  6a600000 00000000 78600000 00000000
140005D60  86600000 00000000 90600000 00000000
140005D70  9a600000 00000000 c8600000 00000000
140005D80  de600000 00000000 ee600000 00000000
140005D90  fe600000 00000000 10610000 00000000
140005DA0  2c610000 00000000 48610000 00000000
140005DB0  60610000 00000000 6e610000 00000000
140005DC0  84610000 00000000 b05f0000 00000000
140005DD0  00000000 00000000 80045175 65727950
140005DE0  6572666f 726d616e 6365436f 756e7465
140005DF0  72004102 47657443 75727265 6e745072
140005E00  6f636573 73496400 45024765 74437572
140005E10  72656e74 54687265 61644964 00001903
140005E20  47657453 79737465 6d54696d 65417346
140005E30  696c6554 696d6500 9903496e 69746961
140005E40  6c697a65 534c6973 74486561 6400b705
140005E50  53657455 6e68616e 646c6564 45786365
140005E60  7074696f 6e46696c 74657200 00034765
140005E70  74537461 72747570 496e666f 5700a402
140005E80  4765744d 6f64756c 6548616e 646c6557
140005E90  00004b45 524e454c 33322e64 6c6c0000
140005EA0  08005f5f 435f7370 65636966 69635f68
140005EB0  616e646c 65720000 25005f5f 7374645f
140005EC0  74797065 5f696e66 6f5f6465 7374726f
140005ED0  795f6c69 73740000 1b005f5f 63757272
140005EE0  656e745f 65786365 7074696f 6e001c00
140005EF0  5f5f6375 7272656e 745f6578 63657074
140005F00  696f6e5f 636f6e74 65787400 56435255
140005F10  4e54494d 45313430 442e646c 6c008404
140005F20  66726565 0000d804 6d616c6c 6f630000
140005F30  df005f65 72726e6f 00003500 5f5f6163
140005F40  72745f69 6f625f66 756e6300 82046672
140005F50  65616400 fc047075 74730000 5c005f5f
140005F60  73746469 6f5f636f 6d6d6f6e 5f766670
140005F70  72696e74 66000505 7265616c 6c6f6300
140005F80  41057374 72746f6c 6c002905 73747263
140005F90  6d700000 31057374 726c656e 0000c302
140005FA0  5f736568 5f66696c 7465725f 65786500
140005FB0  c6025f73 65745f61 70705f74 79706500
140005FC0  5b005f5f 73657475 7365726d 61746865
140005FD0  72720000 b6005f63 6f6e6669 67757265
140005FE0  5f6e6172 726f775f 61726776 00007101
140005FF0  5f696e69 7469616c 697a655f 6e617272
140006000  6f775f65 6e766972 6f6e6d65 6e740000
140006010  3d015f67 65745f69 6e697469 616c5f6e
140006020  6172726f 775f656e 7669726f 6e6d656e
140006030  74007401 5f696e69 74746572 6d007501
140006040  5f696e69 74746572 6d5f6500 50046578
140006050  69740000 ea005f65 78697400 cb025f73
140006060  65745f66 6d6f6465 00004900 5f5f705f
140006070  5f5f6172 67630000 4a005f5f 705f5f5f
140006080  61726776 0000a400 5f636578 69740000
140006090  9f005f63 5f657869 7400b602 5f726567
1400060A0  69737465 725f7468 72656164 5f6c6f63
1400060B0  616c5f65 78655f61 74657869 745f6361
1400060C0  6c6c6261 636b0000 b5005f63 6f6e6669
1400060D0  67746872 6561646c 6f63616c 6500ce02
1400060E0  5f736574 5f6e6577 5f6d6f64 65004d00
1400060F0  5f5f705f 5f636f6d 6d6f6465 0000c202
140006100  5f736568 5f66696c 7465725f 646c6c00
140006110  72015f69 6e697469 616c697a 655f6f6e
140006120  65786974 5f746162 6c650000 b5025f72
140006130  65676973 7465725f 6f6e6578 69745f66
140006140  756e6374 696f6e00 e5005f65 78656375
140006150  74655f6f 6e657869 745f7461 626c6500
140006160  c2005f63 72745f61 74657869 7400c100
140006170  5f637274 5f61745f 71756963 6b5f6578
140006180  69740000 4b057465 726d696e 61746500
140006190  75637274 62617365 642e646c 6c003c00
1400061A0  6d656d63 70790000
~~~

.data
~~~
140007000  7363616c 65000000 6f666673 65740000
140007010  61636375 6d000000 6d697800 00000000
140007020  45525220 6d656d00 6e657700 6d697800
140007030  45525220 636d6400 7363616c 65000000
140007040  6f666673 65740000 45525220 636d6400
140007050  61636375 6d000000 45525220 636d6400
140007060  45525220 636d6400 45525220 68616e64
140007070  6c650000 00000000 45525220 68616e64
140007080  6c650000 00000000 45525220 636d6400
140007090  45525220 6d656d00 45525220 6d656d00
1400070A0  6e657720 25642025 730a0000 73746570
1400070B0  00000000 00000000 45525220 636d6400
1400070C0  45525220 68616e64 6c650000 00000000
1400070D0  256c6c64 20737465 7020256c 6c640a00
1400070E0  72657365 74000000 45525220 636d6400
1400070F0  45525220 68616e64 6c650000 00000000
140007100  256c6c64 20726573 65740a00 696e666f
140007110  00000000 00000000 45525220 636d6400
140007120  45525220 68616e64 6c650000 00000000
140007130  256c6c64 20257320 72656673 3d25750a
140007140  00000000 00000000 72656c65 61736500
140007150  45525220 636d6400 45525220 68616e64
140007160  6c650000 00000000 72656c65 61736520
140007170  256c6c64 20667265 65643d25 64206c69
140007180  76653d25 750a0000 73746174 73000000
140007190  45525220 636d6400 73746174 73206c69
1400071A0  76653d25 7520736c 6f74733d 25640a00
1400071B0  45525220 636d6400 ffffffff 01000000
1400071C0  01000000 02000000 00000800 00000000
1400071D0  00000002 00000000 ffffffff ffffffff
1400071E0  00000000 00000000 00000000 00000000
1400071F0  00000000 00000000 00000000 00000000
140007200  32a2df2d 992b0000 00000000 00000000
140007210  00000000 00000000 00000000 00000000
140007220  00000000 00000000 00000000 00000000
140007230  00000000 00000000 00000000 00000000
140007240  cd5d20d2 66d4ffff 00000000 00000000
140007250  01000000 00000000 00000000 00000000
140007260  00000000 00000000 00000000 00000000
140007270  00000000 00000000 00000000 00000000
140007280  00000000 00000000 00000000 00000000
140007290  00000000 00000000 00000000 00000000
1400072A0  00000000 00000000 00000000 00000000
1400072B0  00000000 00000000 00000000 00000000
1400072C0  00000000 00000000 00000000 00000000
1400072D0  00000000 00000000 00000000 00000000
1400072E0  00000000 00000000 00000000 00000000
1400072F0  00000000 00000000 00000000 00000000
140007300  00000000 00000000 00000000 00000000
140007310  00000000 00000000 00000000 00000000
140007320  00000000 00000000 00000000 00000000
140007330  00000000 00000000 00000000 00000000
140007340  00000000 00000000 00000000 00000000
140007350  00000000 00000000 00000000 00000000
140007360  00000000 00000000 00000000 00000000
140007370  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400052B8 -> 1400051B8 "@B"  00000000 00000000
140005360 -> 1400051C0 "`B"  c8510040 01000000
140005368 -> 1400051C8 "`B"  d0510040 01000000
140005378 -> 1400051D8 "#B"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001FDB  mov dword ptr [rsp+20h],5
140001FE3  jmp 00000001400024CC
140001FE8  movsxd rax,dword ptr [rsp+4Ch]
140001FED  mov rcx,qword ptr [rsp+58h]
140001FF2  mov qword ptr [rsp+rax*8+0000000000000130h],rcx
140001FFA  mov eax,dword ptr [rsp+0000000000000330h]
140002001  inc eax
140002003  mov dword ptr [rsp+0000000000000330h],eax
14000200A  mov rax,qword ptr [rsp+58h]
14000200F  mov rax,qword ptr [rax]
140002012  mov r8,qword ptr [rax]
140002015  mov edx,dword ptr [rsp+4Ch]
140002019  lea rcx,[00000001400070A0h]
140002020  call 0000000140002550

1400020D4  cmp qword ptr [rsp+rax*8+0000000000000130h],0
1400020DD  jne 00000001400020F9
1400020DF  lea rcx,[00000001400070C0h]
1400020E6  call qword ptr [0000000140005098h]
1400020EC  mov dword ptr [rsp+20h],2
1400020F4  jmp 00000001400024CC
1400020F9  mov rdx,qword ptr [rsp+0000000000000120h]
140002101  mov rax,qword ptr [rsp+0000000000000080h]
140002109  mov rcx,qword ptr [rsp+rax*8+0000000000000130h]
140002111  call 0000000140001420
140002116  mov r8,rax
140002119  mov rdx,qword ptr [rsp+0000000000000080h]
140002121  lea rcx,[00000001400070D0h]
140002128  call 0000000140002550

1400021B0  jge 00000001400021C5
1400021B2  mov rax,qword ptr [rsp+0000000000000088h]
1400021BA  cmp qword ptr [rsp+rax*8+0000000000000130h],0
1400021C3  jne 00000001400021DF
1400021C5  lea rcx,[00000001400070F0h]
1400021CC  call qword ptr [0000000140005098h]
1400021D2  mov dword ptr [rsp+20h],2
1400021DA  jmp 00000001400024CC
1400021DF  mov rax,qword ptr [rsp+0000000000000088h]
1400021E7  mov rcx,qword ptr [rsp+rax*8+0000000000000130h]
1400021EF  call 0000000140001450
1400021F4  mov rdx,qword ptr [rsp+0000000000000088h]
1400021FC  lea rcx,[0000000140007100h]
140002203  call 0000000140002550

140002294  lea rcx,[0000000140007120h]
14000229B  call qword ptr [0000000140005098h]
1400022A1  mov dword ptr [rsp+20h],2
1400022A9  jmp 00000001400024CC
1400022AE  mov rax,qword ptr [rsp+60h]
1400022B3  mov rax,qword ptr [rsp+rax*8+0000000000000130h]
1400022BB  mov rcx,qword ptr [rsp+60h]
1400022C0  mov rcx,qword ptr [rsp+rcx*8+0000000000000130h]
1400022C8  mov rcx,qword ptr [rcx]
1400022CB  mov r9d,dword ptr [rax+8]
1400022CF  mov r8,qword ptr [rcx]
1400022D2  mov rdx,qword ptr [rsp+60h]
1400022D7  lea rcx,[0000000140007130h]
1400022DE  call 0000000140002550

1400023BB  jne 00000001400023C7
1400023BD  mov dword ptr [rsp+74h],1
1400023C5  jmp 00000001400023CF
1400023C7  mov dword ptr [rsp+74h],0
1400023CF  mov eax,dword ptr [rsp+74h]
1400023D3  mov dword ptr [rsp+00000000000000B0h],eax
1400023DA  lea rdx,[rsp+0000000000000130h]
1400023E2  mov rcx,qword ptr [rsp+00000000000000D8h]
1400023EA  call 0000000140001380
1400023EF  mov r9d,dword ptr [rsp+0000000000000330h]
1400023F7  mov r8d,dword ptr [rsp+00000000000000B0h]
1400023FF  mov rdx,qword ptr [rsp+68h]
140002404  lea rcx,[0000000140007168h]
14000240B  call 0000000140002550

14000246E  mov dword ptr [rsp+48h],eax
140002472  cmp dword ptr [rsp+48h],40h
140002477  jge 0000000140002495
140002479  movsxd rax,dword ptr [rsp+48h]
14000247E  cmp qword ptr [rsp+rax*8+0000000000000130h],0
140002487  je 0000000140002493
140002489  mov eax,dword ptr [rsp+50h]
14000248D  inc eax
14000248F  mov dword ptr [rsp+50h],eax
140002493  jmp 0000000140002468
140002495  mov r8d,dword ptr [rsp+50h]
14000249A  mov edx,dword ptr [rsp+0000000000000330h]
1400024A1  lea rcx,[0000000140007198h]
1400024A8  call 0000000140002550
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
 * variant: B0
 * binary_sha256: 65f8e83e02b33da6abb171cb00489f831d19c51a35c4c744b2b2abb2680aa825
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=71) ----

void FUN_140001000(longlong param_1)

{
  undefined4 local_18;
  
  for (local_18 = 0; local_18 < 0x40; local_18 = local_18 + 1) {
    *(undefined8 *)(param_1 + (longlong)local_18 * 8) = 0;
  }
  *(undefined4 *)(param_1 + 0x200) = 0;
  return;
}

// ---- 0x140001050 FUN_140001050 (size=158) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001050(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = param_1;
    _DAT_140007260 = s_scale_140007000;
    _DAT_140007268 = FUN_140001480;
    _DAT_140007270 = FUN_1400014c0;
    _DAT_140007278 = FUN_1400014d0;
    puVar1 = FUN_140001730(&DAT_140007260,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x140001100 FUN_140001100 (size=158) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001100(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = param_1;
    _DAT_140007280 = s_offset_140007008;
    _DAT_140007288 = FUN_140001520;
    _DAT_140007290 = FUN_1400014c0;
    _DAT_140007298 = FUN_1400014d0;
    puVar1 = FUN_140001730(&DAT_140007280,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x1400011B0 FUN_1400011b0 (size=152) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_1400011b0(void)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = 0;
    _DAT_1400072a0 = s_accum_140007010;
    _DAT_1400072a8 = FUN_140001560;
    _DAT_1400072b0 = FUN_1400015a0;
    _DAT_1400072b8 = FUN_1400014d0;
    puVar1 = FUN_140001730(&DAT_1400072a0,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x140001250 FUN_140001250 (size=225) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001250(longlong *param_1,longlong *param_2)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(0x10);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = param_1;
    _Memory[1] = param_2;
    _DAT_1400072c0 = &DAT_140007018;
    _DAT_1400072c8 = FUN_1400015d0;
    _DAT_1400072d0 = FUN_140001650;
    _DAT_1400072d8 = FUN_1400016b0;
    FUN_140001340((longlong)param_1);
    FUN_140001340((longlong)param_2);
    puVar1 = FUN_140001730(&DAT_1400072c0,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      FUN_140001380(param_1,0);
      FUN_140001380(param_2,0);
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x140001340 FUN_140001340 (size=47) ----

void FUN_140001340(longlong param_1)

{
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  if (*(int *)(param_1 + 8) == 0) {
    *(undefined4 *)(param_1 + 8) = 1;
  }
  return;
}

// ---- 0x140001380 FUN_140001380 (size=139) ----

void FUN_140001380(longlong *param_1,longlong param_2)

{
  if (((param_1 != (longlong *)0x0) && ((int)param_1[1] != 0)) &&
     (*(int *)(param_1 + 1) = (int)param_1[1] + -1, (int)param_1[1] == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*param_1 + 0x18))(param_1,param_2);
  }
  return;
}

// ---- 0x140001420 FUN_140001420 (size=40) ----

void FUN_140001420(longlong *param_1,undefined8 param_2)

{
  (**(code **)(*param_1 + 8))(param_1,param_2);
  return;
}

// ---- 0x140001450 FUN_140001450 (size=31) ----

void FUN_140001450(longlong *param_1)

{
  (**(code **)(*param_1 + 0x10))(param_1);
  return;
}

// ---- 0x140001480 FUN_140001480 (size=48) ----

longlong FUN_140001480(longlong param_1,longlong param_2)

{
  return param_2 * **(longlong **)(param_1 + 0x10);
}

// ---- 0x1400014C0 FUN_1400014c0 (size=6) ----

void FUN_1400014c0(void)

{
  return;
}

// ---- 0x1400014D0 FUN_1400014d0 (size=59) ----

void FUN_1400014d0(void *param_1)

{
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
  free(param_1);
  return;
}

// ---- 0x140001520 FUN_140001520 (size=50) ----

longlong FUN_140001520(longlong param_1,longlong param_2)

{
  return param_2 + **(longlong **)(param_1 + 0x10);
}

// ---- 0x140001560 FUN_140001560 (size=58) ----

longlong FUN_140001560(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  *plVar1 = *plVar1 + param_2;
  return *plVar1;
}

// ---- 0x1400015A0 FUN_1400015a0 (size=38) ----

void FUN_1400015a0(longlong param_1)

{
  **(undefined8 **)(param_1 + 0x10) = 0;
  return;
}

// ---- 0x1400015D0 FUN_1400015d0 (size=115) ----

longlong FUN_1400015d0(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong lVar2;
  longlong lVar3;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  lVar2 = (**(code **)(*(longlong *)*puVar1 + 8))(*puVar1,param_2);
  lVar3 = (**(code **)(*(longlong *)puVar1[1] + 8))(puVar1[1],param_2);
  return lVar2 + lVar3;
}

// ---- 0x140001650 FUN_140001650 (size=75) ----

void FUN_140001650(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))(*puVar1);
  (**(code **)(*(longlong *)puVar1[1] + 0x10))(puVar1[1]);
  return;
}

// ---- 0x1400016B0 FUN_1400016b0 (size=110) ----

void FUN_1400016b0(void *param_1,longlong param_2)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)((longlong)param_1 + 0x10);
  FUN_140001380((longlong *)*puVar1,param_2);
  FUN_140001380((longlong *)puVar1[1],param_2);
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
  free(param_1);
  return;
}

// ---- 0x140001730 FUN_140001730 (size=91) ----

undefined8 * FUN_140001730(undefined8 param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *puVar1 = param_1;
    *(undefined4 *)(puVar1 + 1) = 1;
    puVar1[2] = param_2;
  }
  return puVar1;
}

// ---- 0x140001790 FUN_140001790 (size=148) ----

undefined8 FUN_140001790(char *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 uVar2;
  char *local_18;
  undefined8 local_10;
  
  local_18 = (char *)0x0;
  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar2 = 0;
  }
  else {
    piVar1 = _errno();
    *piVar1 = 0;
    local_10 = strtoll(param_1,&local_18,10);
    piVar1 = _errno();
    if ((*piVar1 == 0x22) || ((local_18 == param_1 || (*local_18 != '\0')))) {
      uVar2 = 0;
    }
    else {
      *param_2 = local_10;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140001830 FUN_140001830 (size=274) ----

void * FUN_140001830(size_t *param_1)

{
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t local_38;
  size_t local_30;
  void *local_28;
  
  local_38 = 0x1000;
  local_30 = 0;
  local_28 = malloc(0x1000);
  if (local_28 == (void *)0x0) {
    local_28 = (void *)0x0;
  }
  else {
    do {
      pvVar1 = local_28;
      if (local_30 == local_38) {
        local_38 = local_38 << 1;
        pvVar1 = realloc(local_28,local_38);
        if (pvVar1 == (void *)0x0) {
          free(local_28);
          return (void *)0x0;
        }
      }
      local_28 = pvVar1;
      _File = (FILE *)__acrt_iob_func(0);
      sVar2 = fread((void *)((longlong)local_28 + local_30),1,local_38 - local_30,_File);
      local_30 = local_30 + sVar2;
    } while (sVar2 != 0);
    *param_1 = local_30;
  }
  return local_28;
}

// ---- 0x140001950 FUN_140001950 (size=65) ----

int FUN_140001950(longlong param_1)

{
  int local_18;
  
  local_18 = 0;
  while( true ) {
    if (0x3f < local_18) {
      return -1;
    }
    if (*(longlong *)(param_1 + (longlong)local_18 * 8) == 0) break;
    local_18 = local_18 + 1;
  }
  return local_18;
}

// ---- 0x1400019A0 FUN_1400019a0 (size=2886) ----

undefined4 FUN_1400019a0(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar1;
  uint uVar2;
  size_t sVar3;
  undefined8 uVar4;
  undefined4 local_328;
  char *local_320;
  ulonglong local_318;
  ulonglong local_310;
  int local_300;
  uint local_2f8;
  longlong *local_2f0;
  longlong local_2e8;
  longlong local_2e0;
  int local_2d8;
  uint local_2d4;
  longlong local_2d0;
  longlong local_2c8;
  longlong local_2c0;
  void *local_2b8;
  size_t local_2b0;
  longlong local_2a8;
  longlong local_2a0;
  uint local_298;
  size_t local_290;
  longlong local_288;
  undefined8 local_280;
  longlong *local_278;
  longlong *local_270;
  char *apcStack_268 [8];
  undefined8 local_228;
  undefined8 local_220;
  longlong local_218 [64];
  uint local_18;
  
  local_2b0 = 0;
  local_310 = 0;
  local_2b8 = FUN_140001830(&local_2b0);
  local_2d8 = 0;
  local_328 = 0;
  if (local_2b8 == (void *)0x0) {
    puts(s_ERR_mem_140007020);
    local_328 = 3;
  }
  else {
    FUN_140001000((longlong)local_218);
    while (local_310 < local_2b0) {
      local_318 = 0;
      local_220 = 0;
      local_2d8 = local_2d8 + 1;
      local_320 = (char *)((longlong)local_2b8 + local_310);
      for (; (local_310 < local_2b0 && (*(char *)((longlong)local_2b8 + local_310) != '\n'));
          local_310 = local_310 + 1) {
      }
      if (local_310 < local_2b0) {
        *(undefined1 *)((longlong)local_2b8 + local_310) = 0;
        local_310 = local_310 + 1;
      }
      sVar3 = strlen(local_320);
      if (sVar3 == 0) {
        local_288 = 0;
      }
      else {
        sVar3 = strlen(local_320);
        local_288 = sVar3 - 1;
      }
      local_290 = strlen(local_320);
      if ((local_290 != 0) && (local_320[local_290 - 1] == '\r')) {
        local_320[local_290 - 1] = '\0';
      }
      for (local_2d0 = 0; local_320[local_2d0] != '\0'; local_2d0 = local_2d0 + 1) {
        if (local_320[local_2d0] == '\r') {
          local_320[local_2d0] = '\0';
        }
      }
      while ((*local_320 != '\0' && (local_318 < 8))) {
        for (; (*local_320 == ' ' || (*local_320 == '\t')); local_320 = local_320 + 1) {
        }
        if (*local_320 == '\0') break;
        apcStack_268[local_318] = local_320;
        local_318 = local_318 + 1;
        for (; ((*local_320 != '\0' && (*local_320 != ' ')) && (*local_320 != '\t'));
            local_320 = local_320 + 1) {
        }
        if (*local_320 != '\0') {
          *local_320 = '\0';
          local_320 = local_320 + 1;
        }
      }
      if (local_318 != 0) {
        iVar1 = strcmp(apcStack_268[0],&DAT_140007028);
        if (iVar1 == 0) {
          if (local_318 < 2) {
            puts(s_ERR_cmd_140007030);
            local_328 = 2;
            break;
          }
          iVar1 = strcmp(apcStack_268[1],s_scale_140007038);
          if ((iVar1 == 0) || (iVar1 = strcmp(apcStack_268[1],s_offset_140007040), iVar1 == 0)) {
            if ((local_318 != 3) ||
               (uVar4 = FUN_140001790(apcStack_268[2],&local_280), (int)uVar4 == 0)) {
              puts(s_ERR_cmd_140007048);
              local_328 = 2;
              break;
            }
            if (*apcStack_268[1] == 's') {
              local_278 = FUN_140001050(local_280);
            }
            else {
              local_278 = FUN_140001100(local_280);
            }
            local_2f0 = local_278;
          }
          else {
            iVar1 = strcmp(apcStack_268[1],s_accum_140007050);
            if (iVar1 == 0) {
              if (local_318 != 2) {
                puts(s_ERR_cmd_140007058);
                local_328 = 2;
                break;
              }
              local_2f0 = FUN_1400011b0();
            }
            else {
              iVar1 = strcmp(apcStack_268[1],&DAT_14000702c);
              if (iVar1 != 0) {
                puts(s_ERR_cmd_140007088);
                local_328 = 2;
                break;
              }
              if (((local_318 != 4) ||
                  (uVar4 = FUN_140001790(apcStack_268[2],&local_2a0), (int)uVar4 == 0)) ||
                 (uVar4 = FUN_140001790(apcStack_268[3],&local_2a8), (int)uVar4 == 0)) {
                puts(s_ERR_cmd_140007060);
                local_328 = 2;
                break;
              }
              if ((((local_2a0 < 0) || (0x3f < local_2a0)) || (local_2a8 < 0)) || (0x3f < local_2a8)
                 ) {
                puts(s_ERR_handle_140007068);
                local_328 = 2;
                break;
              }
              if ((local_218[local_2a0] == 0) || (local_218[local_2a8] == 0)) {
                puts(s_ERR_handle_140007078);
                local_328 = 2;
                break;
              }
              local_2f0 = FUN_140001250((longlong *)local_218[local_2a0],
                                        (longlong *)local_218[local_2a8]);
            }
          }
          if (local_2f0 == (longlong *)0x0) {
            puts(s_ERR_mem_140007090);
            local_328 = 5;
            break;
          }
          uVar2 = FUN_140001950((longlong)local_218);
          if ((int)uVar2 < 0) {
            FUN_140001380(local_2f0,(longlong)local_218);
            puts(s_ERR_mem_140007098);
            local_328 = 5;
            break;
          }
          local_218[(int)uVar2] = (longlong)local_2f0;
          local_18 = local_18 + 1;
          param_3 = *(ulonglong *)*local_2f0;
          FUN_140002550(s_new__d__s_1400070a0,(ulonglong)uVar2,param_3,param_4);
        }
        else {
          iVar1 = strcmp(apcStack_268[0],&DAT_1400070ac);
          if (iVar1 == 0) {
            if (((local_318 != 3) ||
                (uVar4 = FUN_140001790(apcStack_268[1],&local_2c8), (int)uVar4 == 0)) ||
               (uVar4 = FUN_140001790(apcStack_268[2],&local_228), (int)uVar4 == 0)) {
              puts(s_ERR_cmd_1400070b8);
              local_328 = 2;
              break;
            }
            if (((local_2c8 < 0) || (0x3f < local_2c8)) || (local_218[local_2c8] == 0)) {
              puts(s_ERR_handle_1400070c0);
              local_328 = 2;
              break;
            }
            param_3 = FUN_140001420((longlong *)local_218[local_2c8],local_228);
            FUN_140002550(s__lld_step__lld_1400070d0,local_2c8,param_3,param_4);
          }
          else {
            iVar1 = strcmp(apcStack_268[0],s_reset_1400070e0);
            if (iVar1 == 0) {
              if ((local_318 != 2) ||
                 (uVar4 = FUN_140001790(apcStack_268[1],&local_2c0), (int)uVar4 == 0)) {
                puts(s_ERR_cmd_1400070e8);
                local_328 = 2;
                break;
              }
              if (((local_2c0 < 0) || (0x3f < local_2c0)) || (local_218[local_2c0] == 0)) {
                puts(s_ERR_handle_1400070f0);
                local_328 = 2;
                break;
              }
              FUN_140001450((longlong *)local_218[local_2c0]);
              FUN_140002550(s__lld_reset_140007100,local_2c0,param_3,param_4);
            }
            else {
              iVar1 = strcmp(apcStack_268[0],&DAT_14000710c);
              if (iVar1 == 0) {
                if ((local_318 != 2) ||
                   (uVar4 = FUN_140001790(apcStack_268[1],&local_2e8), (int)uVar4 == 0)) {
                  puts(s_ERR_cmd_140007118);
                  local_328 = 2;
                  break;
                }
                if (((local_2e8 < 0) || (0x3f < local_2e8)) || (local_218[local_2e8] == 0)) {
                  puts(s_ERR_handle_140007120);
                  local_328 = 2;
                  break;
                }
                param_4 = (ulonglong)*(uint *)(local_218[local_2e8] + 8);
                param_3 = **(ulonglong **)local_218[local_2e8];
                FUN_140002550(s__lld__s_refs__u_140007130,local_2e8,param_3,param_4);
              }
              else {
                iVar1 = strcmp(apcStack_268[0],s_release_140007148);
                if (iVar1 == 0) {
                  if ((local_318 != 2) ||
                     (uVar4 = FUN_140001790(apcStack_268[1],&local_2e0), (int)uVar4 == 0)) {
                    puts(s_ERR_cmd_140007150);
                    local_328 = 2;
                    break;
                  }
                  if (((local_2e0 < 0) || (0x3f < local_2e0)) || (local_218[local_2e0] == 0)) {
                    puts(s_ERR_handle_140007158);
                    local_328 = 2;
                    break;
                  }
                  local_270 = (longlong *)local_218[local_2e0];
                  local_218[local_2e0] = 0;
                  local_2d4 = (uint)((int)local_270[1] == 1);
                  local_298 = local_2d4;
                  FUN_140001380(local_270,(longlong)local_218);
                  param_4 = (ulonglong)local_18;
                  param_3 = (ulonglong)local_298;
                  FUN_140002550(s_release__lld_freed__d_live__u_140007168,local_2e0,param_3,param_4)
                  ;
                }
                else {
                  iVar1 = strcmp(apcStack_268[0],s_stats_140007188);
                  if (iVar1 != 0) {
                    puts(s_ERR_cmd_1400071b0);
                    local_328 = 2;
                    break;
                  }
                  local_2f8 = 0;
                  if (local_318 != 1) {
                    puts(s_ERR_cmd_140007190);
                    local_328 = 2;
                    break;
                  }
                  for (local_300 = 0; local_300 < 0x40; local_300 = local_300 + 1) {
                    if (local_218[local_300] != 0) {
                      local_2f8 = local_2f8 + 1;
                    }
                  }
                  param_3 = (ulonglong)local_2f8;
                  FUN_140002550(s_stats_live__u_slots__d_140007198,(ulonglong)local_18,param_3,
                                param_4);
                }
              }
            }
          }
        }
      }
    }
    free(local_2b8);
  }
  return local_328;
}

// ---- 0x1400024F0 FUN_1400024f0 (size=8) ----

undefined * FUN_1400024f0(void)

{
  return &DAT_140007368;
}

// ---- 0x140002500 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1400024f0();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x140002550 FUN_140002550 (size=88) ----

int FUN_140002550(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  FILE *_File;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  _File = (FILE *)__acrt_iob_func(1);
  iVar1 = _vfprintf_l(_File,param_1,(_locale_t)0x0,(va_list)&local_res10);
  return iVar1;
}

// ---- 0x1400025B0 FUN_1400025b0 (size=188) ----

undefined8 FUN_1400025b0(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_1400028e0();
  FUN_140002920();
  FUN_140002900();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_1400034f0();
  atexit(FUN_140003540);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_1400031b0();
  bVar1 = FUN_140003280();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140003150);
  }
  FUN_140003200();
  FUN_140003210();
  uVar5 = FUN_1400031a0();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_1400031f0();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_140003360();
  iVar3 = FUN_140003350();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140002670 FUN_140002670 (size=16) ----

undefined8 FUN_140002670(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002680 FUN_140002680 (size=27) ----

void FUN_140002680(void)

{
  ulonglong uVar1;
  
  FUN_140003420();
  uVar1 = FUN_140003190();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400026A0 __scrt_common_main (size=19) ----

/* Library Function - Single Match
    int __cdecl __scrt_common_main(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_common_main(void)

{
  int iVar1;
  
  __security_init_cookie();
  iVar1 = __scrt_common_main_seh();
  return iVar1;
}

// ---- 0x1400026C0 __scrt_common_main_seh (size=366) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    int __cdecl __scrt_common_main_seh(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl __scrt_common_main_seh(void)

{
  bool bVar1;
  int iVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  longlong *plVar5;
  longlong *plVar6;
  
  uVar3 = __scrt_initialize_crt(1);
  if ((uVar3 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  bVar1 = false;
  uVar4 = __scrt_acquire_startup_lock();
  if (DAT_1400072e0 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_1400072e0 == 0) {
    DAT_1400072e0 = 1;
    iVar2 = _initterm_e(&DAT_1400051f8,&DAT_140005210);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_1400051e0);
    DAT_1400072e0 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_1400032b0();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_1400032c0();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)*plVar5;
    _register_thread_local_exe_atexit_callback(plVar6);
  }
  iVar2 = invoke_main();
  uVar3 = __scrt_is_managed_app();
  if ((uVar3 & 0xff) != 0) {
    if (!bVar1) {
      _cexit();
    }
    __scrt_uninitialize_crt(CONCAT71((int7)((ulonglong)plVar6 >> 8),1),'\0');
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  exit(iVar2);
}

// ---- 0x140002870 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140003160();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140002890 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x1400028A0 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  undefined8 uVar1;
  int iVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  uint *puVar5;
  ulonglong in_R9;
  
  uVar3 = _get_initial_narrow_environment();
  puVar4 = (undefined8 *)__p___argv();
  uVar1 = *puVar4;
  puVar5 = (uint *)__p___argc();
  iVar2 = FUN_1400019a0((ulonglong)*puVar5,uVar1,uVar3,in_R9);
  return iVar2;
}

// ---- 0x1400028E0 FUN_1400028e0 (size=20) ----

void FUN_1400028e0(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x140002900 FUN_140002900 (size=29) ----

void FUN_140002900(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140003170();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140002920 FUN_140002920 (size=22) ----

void FUN_140002920(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140003180();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140002940 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140002960 find_pe_section (size=198) ----

/* Library Function - Single Match
    struct _IMAGE_SECTION_HEADER * __ptr64 __cdecl find_pe_section(unsigned char * __ptr64
   const,unsigned __int64)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

_IMAGE_SECTION_HEADER * __cdecl find_pe_section(uchar *param_1,__uint64 param_2)

{
  int iVar1;
  _IMAGE_SECTION_HEADER *p_Var2;
  _IMAGE_SECTION_HEADER *local_38;
  
  iVar1 = *(int *)(param_1 + 0x3c);
  local_38 = (_IMAGE_SECTION_HEADER *)
             (param_1 +
             (ulonglong)*(ushort *)(param_1 + (longlong)iVar1 + 0x14) + (longlong)iVar1 + 0x18);
  p_Var2 = local_38 + (ulonglong)*(ushort *)(param_1 + (longlong)iVar1 + 6) * 0x28;
  while( true ) {
    if (local_38 == p_Var2) {
      return (_IMAGE_SECTION_HEADER *)0x0;
    }
    if ((*(uint *)(local_38 + 0xc) <= param_2) &&
       (param_2 < (uint)(*(int *)(local_38 + 0xc) + *(int *)(local_38 + 8)))) break;
    local_38 = local_38 + 0x28;
  }
  return local_38;
}

// ---- 0x140002A30 is_potentially_valid_image_base (size=138) ----

/* Library Function - Single Match
    bool __cdecl is_potentially_valid_image_base(void * __ptr64 const)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool __cdecl is_potentially_valid_image_base(void *param_1)

{
  bool bVar1;
  int *piVar2;
  
  if (param_1 == (void *)0x0) {
    bVar1 = false;
  }
  else {
                    /* WARNING: Load size is inaccurate */
    if (*param_1 == 0x5a4d) {
      piVar2 = (int *)((longlong)param_1 + (longlong)*(int *)((longlong)param_1 + 0x3c));
      if (*piVar2 == 0x4550) {
        if ((short)piVar2[6] == 0x20b) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
      }
      else {
        bVar1 = false;
      }
    }
    else {
      bVar1 = false;
    }
  }
  return bVar1;
}

// ---- 0x140002AC0 FUN_140002ac0 (size=10) ----

void ** FUN_140002ac0(void)

{
  return &ExceptionList;
}

// ---- 0x140002AD0 __scrt_acquire_startup_lock (size=98) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_acquire_startup_lock(void)

{
  void *pvVar1;
  bool bVar2;
  uint7 extraout_var;
  longlong lVar3;
  void **ppvVar4;
  void *pvVar5;
  
  bVar2 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar2) == 0) {
    lVar3 = (ulonglong)extraout_var << 8;
  }
  else {
    ppvVar4 = FUN_140002ac0();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_1400072e8 != (void *)0x0) {
        pvVar5 = DAT_1400072e8;
        pvVar1 = DAT_1400072e8;
      }
      DAT_1400072e8 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x140002B40 __scrt_dllmain_after_initialize_c (size=47) ----

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined4 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  uint uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar3 = __scrt_narrow_argv_policy::configure_argv();
    if (uVar3 != 0) {
      return uVar3 & 0xffffff00;
    }
    iVar2 = __scrt_narrow_environment_policy::initialize_environment();
  }
  else {
    iVar2 = FUN_1400039d0();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140002B70 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140002B90 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_1400041e0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_1400041e0();
    if (cVar1 == '\0') {
      FUN_1400041f0();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002BC0 FUN_140002bc0 (size=21) ----

undefined1 FUN_140002bc0(void)

{
  FUN_1400041f0();
  FUN_1400041f0();
  return 1;
}

// ---- 0x140002BE0 __scrt_dllmain_exception_filter (size=102) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Library: Visual Studio 2019 Debug */

void __scrt_dllmain_exception_filter
               (undefined8 param_1,int param_2,undefined8 param_3,undefined *param_4,
               undefined4 param_5,undefined8 param_6)

{
  bool bVar1;
  undefined7 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (((int)CONCAT71(extraout_var,bVar1) == 0) && (param_2 == 1)) {
    (*(code *)param_4)(param_1,0,param_3);
  }
  _seh_filter_dll(param_5,param_6);
  return;
}

// ---- 0x140002C50 __scrt_dllmain_uninitialize_c (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar2 = FUN_140004220();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400072f8);
  }
  return;
}

// ---- 0x140002C80 FUN_140002c80 (size=22) ----

void FUN_140002c80(void)

{
  FUN_140004210();
  FUN_140004210();
  return;
}

// ---- 0x140002CA0 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_1400072f0 = 1;
  }
  FUN_1400039d0();
  cVar1 = FUN_1400041d0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_1400041d0();
    if (cVar1 == '\0') {
      FUN_140004200();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002CF0 __scrt_initialize_onexit_tables (size=261) ----

/* Library Function - Single Match
    __scrt_initialize_onexit_tables
   
   Library: Visual Studio 2019 Debug */

undefined8 __scrt_initialize_onexit_tables(int param_1)

{
  bool bVar1;
  undefined7 extraout_var;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined1 *puVar6;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  if (DAT_1400072f1 != '\0') {
    return 1;
  }
  if ((param_1 != 0) && (param_1 != 1)) {
    __scrt_fastfail(5);
  }
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (((int)CONCAT71(extraout_var,bVar1) == 0) || (param_1 != 0)) {
    local_50 = 0xffffffffffffffff;
    local_48 = 0xffffffffffffffff;
    local_40 = 0xffffffffffffffff;
    puVar5 = &local_50;
    puVar6 = &DAT_1400072f8;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_140007310;
    puVar5 = &local_38;
    puVar6 = &DAT_140007310;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400072f8);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined1 *)_initialize_onexit_table(&DAT_140007310);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400072f1 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140002E00 __scrt_is_nonwritable_in_current_image (size=135) ----

/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  bool bVar1;
  longlong lVar2;
  _IMAGE_SECTION_HEADER *p_Var3;
  uint7 uVar4;
  
  bVar1 = is_potentially_valid_image_base(&IMAGE_DOS_HEADER_140000000);
  if (bVar1) {
    p_Var3 = find_pe_section((uchar *)&IMAGE_DOS_HEADER_140000000,param_1 - 0x140000000);
    if (p_Var3 == (_IMAGE_SECTION_HEADER *)0x0) {
      lVar2 = 0;
    }
    else {
      uVar4 = (uint7)(uint3)((*(uint *)(p_Var3 + 0x24) & 0x80000000) >> 8);
      if ((*(uint *)(p_Var3 + 0x24) & 0x80000000) == 0) {
        lVar2 = CONCAT71(uVar4,1);
      }
      else {
        lVar2 = (ulonglong)uVar4 << 8;
      }
    }
  }
  else {
    lVar2 = 0;
  }
  return lVar2;
}

// ---- 0x140002E90 __scrt_release_startup_lock (size=47) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

ulonglong __scrt_release_startup_lock(byte param_1)

{
  ulonglong uVar1;
  bool bVar2;
  undefined7 extraout_var;
  ulonglong uVar3;
  
  bVar2 = __scrt_is_ucrt_dll_in_use();
  uVar1 = DAT_1400072e8;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_1400072e8 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140002EC0 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400072f0 == '\0') || (param_2 == '\0')) {
    FUN_140004200();
    FUN_140004200();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140002F00 _onexit (size=123) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Debug */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t local_28;
  _onexit_t local_20;
  
  local_20 = _Func;
  if (_DAT_1400072f8 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400072f8,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140002F80 at_quick_exit (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (_DAT_140007310 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_140007310,param_1);
  }
  return;
}

// ---- 0x140002FD0 atexit (size=51) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Debug */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  undefined4 local_18;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  if (p_Var1 == (_onexit_t)0x0) {
    local_18 = -1;
  }
  else {
    local_18 = 0;
  }
  return local_18;
}

// ---- 0x140003010 __get_entropy (size=190) ----

/* Library Function - Single Match
    __get_entropy
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

ulonglong __get_entropy(void)

{
  DWORD DVar1;
  longlong lVar2;
  _FILETIME *p_Var3;
  _FILETIME local_28;
  _FILETIME local_20;
  LARGE_INTEGER local_18 [2];
  
  p_Var3 = &local_20;
  for (lVar2 = 8; lVar2 != 0; lVar2 = lVar2 + -1) {
    *(undefined1 *)&p_Var3->dwLowDateTime = 0;
    p_Var3 = (_FILETIME *)((longlong)&p_Var3->dwLowDateTime + 1);
  }
  GetSystemTimeAsFileTime(&local_20);
  local_28 = local_20;
  DVar1 = GetCurrentThreadId();
  local_28 = (_FILETIME)((ulonglong)local_28 ^ (ulonglong)DVar1);
  DVar1 = GetCurrentProcessId();
  local_28 = (_FILETIME)((ulonglong)local_28 ^ (ulonglong)DVar1);
  QueryPerformanceCounter(local_18);
  return ((ulonglong)local_28 ^
          (ulonglong)(uint)local_18[0]._0_4_ << 0x20 ^
          CONCAT44(local_18[0].s.HighPart,local_18[0].s.LowPart) ^ (ulonglong)&local_28) &
         0xffffffffffff;
}

// ---- 0x1400030D0 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_140007200 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_140007200 = local_18;
    _DAT_140007240 = ~local_18;
  }
  else {
    _DAT_140007240 = ~DAT_140007200;
  }
  return;
}

// ---- 0x140003150 FUN_140003150 (size=8) ----

undefined8 FUN_140003150(void)

{
  return 0;
}

// ---- 0x140003160 FUN_140003160 (size=6) ----

undefined8 FUN_140003160(void)

{
  return 1;
}

// ---- 0x140003170 FUN_140003170 (size=3) ----

undefined8 FUN_140003170(void)

{
  return 0;
}

// ---- 0x140003180 FUN_140003180 (size=6) ----

undefined8 FUN_140003180(void)

{
  return 0x4000;
}

// ---- 0x140003190 FUN_140003190 (size=3) ----

undefined8 FUN_140003190(void)

{
  return 0;
}

// ---- 0x1400031A0 FUN_1400031a0 (size=3) ----

undefined8 FUN_1400031a0(void)

{
  return 0;
}

// ---- 0x1400031B0 FUN_1400031b0 (size=23) ----

void FUN_1400031b0(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140007330);
  return;
}

// ---- 0x1400031D0 FUN_1400031d0 (size=22) ----

void FUN_1400031d0(void)

{
  __std_type_info_destroy_list(&DAT_140007330);
  return;
}

// ---- 0x1400031F0 FUN_1400031f0 (size=3) ----

undefined1 FUN_1400031f0(void)

{
  return 1;
}

// ---- 0x140003200 FUN_140003200 (size=3) ----

void FUN_140003200(void)

{
  return;
}

// ---- 0x140003210 FUN_140003210 (size=3) ----

void FUN_140003210(void)

{
  return;
}

// ---- 0x140003220 FUN_140003220 (size=8) ----

undefined * FUN_140003220(void)

{
  return &DAT_140007348;
}

// ---- 0x140003230 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400024f0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140003220();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140003280 FUN_140003280 (size=37) ----

bool FUN_140003280(void)

{
  return DAT_1400071bc == 0;
}

// ---- 0x1400032B0 FUN_1400032b0 (size=8) ----

undefined * FUN_1400032b0(void)

{
  return &DAT_140007378;
}

// ---- 0x1400032C0 FUN_1400032c0 (size=8) ----

undefined * FUN_1400032c0(void)

{
  return &DAT_140007370;
}

// ---- 0x1400032E0 __scrt_fastfail (size=13) ----

/* Library Function - Single Match
    __scrt_fastfail
   
   Library: Visual Studio 2019 Debug */

void __scrt_fastfail(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400032F0 __scrt_get_show_window_mode (size=81) ----

/* Library Function - Single Match
    __scrt_get_show_window_mode
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

WORD __scrt_get_show_window_mode(void)

{
  longlong lVar1;
  _STARTUPINFOW *p_Var2;
  _STARTUPINFOW local_78;
  
  p_Var2 = &local_78;
  for (lVar1 = 0x68; lVar1 != 0; lVar1 = lVar1 + -1) {
    *(undefined1 *)&p_Var2->cb = 0;
    p_Var2 = (_STARTUPINFOW *)((longlong)&p_Var2->cb + 1);
  }
  GetStartupInfoW(&local_78);
  if ((local_78.dwFlags & 1) == 0) {
    local_78.wShowWindow = 10;
  }
  return local_78.wShowWindow;
}

// ---- 0x140003350 FUN_140003350 (size=14) ----

void FUN_140003350(void)

{
  FUN_140003440();
  return;
}

// ---- 0x140003360 FUN_140003360 (size=3) ----

undefined8 FUN_140003360(void)

{
  return 0;
}

// ---- 0x140003370 __scrt_is_managed_app (size=166) ----

/* Library Function - Single Match
    __scrt_is_managed_app
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

ulonglong __scrt_is_managed_app(void)

{
  short sVar1;
  HMODULE pHVar2;
  ulonglong uVar3;
  int *piVar4;
  
  pHVar2 = GetModuleHandleW((LPCWSTR)0x0);
  if (pHVar2 == (HMODULE)0x0) {
    uVar3 = 0;
  }
  else {
    sVar1 = (short)pHVar2->unused;
    if (sVar1 == 0x5a4d) {
      piVar4 = (int *)((longlong)&pHVar2->unused + (longlong)pHVar2[0xf].unused);
      if (*piVar4 == 0x4550) {
        if ((short)piVar4[6] == 0x20b) {
          if ((uint)piVar4[0x21] < 0xf) {
            uVar3 = (ulonglong)piVar4 & 0xffffffffffffff00;
          }
          else if (piVar4[0x3e] == 0) {
            uVar3 = 0;
          }
          else {
            uVar3 = 1;
          }
        }
        else {
          uVar3 = (ulonglong)(byte)((ushort)(short)piVar4[6] >> 8) << 8;
        }
      }
      else {
        uVar3 = (ulonglong)piVar4 & 0xffffffffffffff00;
      }
    }
    else {
      uVar3 = (ulonglong)(byte)((ushort)sVar1 >> 8) << 8;
    }
  }
  return uVar3;
}

// ---- 0x140003420 FUN_140003420 (size=23) ----

void FUN_140003420(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x140003440 FUN_140003440 (size=3) ----

undefined8 FUN_140003440(void)

{
  return 0;
}

// ---- 0x140003450 __scrt_unhandled_exception_filter (size=154) ----

/* Library Function - Single Match
    __scrt_unhandled_exception_filter
   
   Library: Visual Studio 2019 Debug */

undefined8 __scrt_unhandled_exception_filter(undefined8 *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  piVar1 = (int *)*param_1;
  if (((*piVar1 == -0x1f928c9d) && (piVar1[6] == 4)) &&
     ((piVar1[8] == 0x19930520 ||
      (((piVar1[8] == 0x19930521 || (piVar1[8] == 0x19930522)) || (piVar1[8] == 0x1994000)))))) {
    puVar3 = (undefined8 *)__current_exception();
    *puVar3 = piVar1;
    uVar2 = param_1[1];
    puVar3 = (undefined8 *)__current_exception_context();
    *puVar3 = uVar2;
                    /* WARNING: Subroutine does not return */
    terminate();
  }
  return 0;
}

// ---- 0x1400034F0 FUN_1400034f0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003510) */
/* WARNING: Removing unreachable block (ram,0x000140003518) */
/* WARNING: Removing unreachable block (ram,0x00014000351e) */

void FUN_1400034f0(void)

{
  return;
}

// ---- 0x140003540 FUN_140003540 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003560) */
/* WARNING: Removing unreachable block (ram,0x000140003568) */
/* WARNING: Removing unreachable block (ram,0x00014000356e) */

void FUN_140003540(void)

{
  return;
}

// ---- 0x140003590 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400035A0 FUN_1400035a0 (size=30) ----

undefined8 FUN_1400035a0(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x1400035C0 FUN_1400035c0 (size=24) ----

void FUN_1400035c0(undefined8 *param_1)

{
  FUN_1400035a0(param_1);
  return;
}

// ---- 0x1400035E0 FUN_1400035e0 (size=29) ----

void FUN_1400035e0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003730(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x140003600 FUN_140003600 (size=35) ----

void FUN_140003600(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003730(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003630 FUN_140003630 (size=6) ----

void FUN_140003630(void)

{
  return;
}

// ---- 0x140003640 FUN_140003640 (size=39) ----

void FUN_140003640(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003730(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003670(param_1);
  }
  return;
}

// ---- 0x140003670 FUN_140003670 (size=49) ----

void FUN_140003670(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400035c0((undefined8 *)&DAT_1400051d0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x1400036B0 FUN_1400036b0 (size=39) ----

void FUN_1400036b0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003730(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_1400036e0(param_1);
  }
  return;
}

// ---- 0x1400036E0 FUN_1400036e0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400036e0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400035c0(&DAT_140007358);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003730 FUN_140003730 (size=107) ----

bool FUN_140003730(undefined *param_1)

{
  return param_1 == &DAT_140005480;
}

// ---- 0x1400037A0 FUN_1400037a0 (size=37) ----

undefined8 FUN_1400037a0(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140007358;
  LOCK();
  DAT_140007358 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x1400037D0 FUN_1400037d0 (size=63) ----

void FUN_1400037d0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003910((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003730(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003810 FUN_140003810 (size=69) ----

void FUN_140003810(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003910((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003730(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140003870 FUN_140003870 (size=73) ----

void FUN_140003870(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003910((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003730(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003670(param_1);
    }
  }
  return;
}

// ---- 0x1400038C0 FUN_1400038c0 (size=73) ----

void FUN_1400038c0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003910((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003730(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_1400036e0(param_1);
    }
  }
  return;
}

// ---- 0x140003910 FUN_140003910 (size=105) ----

bool FUN_140003910(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005480 + param_2));
}

// ---- 0x140003980 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400035c0(&PTR__guard_check_icall_1400051a8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x1400039D0 FUN_1400039d0 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x000140003c6a) */
/* WARNING: Removing unreachable block (ram,0x000140003c35) */
/* WARNING: Removing unreachable block (ram,0x000140003bc7) */
/* WARNING: Removing unreachable block (ram,0x000140003acc) */
/* WARNING: Removing unreachable block (ram,0x0001400039e9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400039d0(void)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  ulonglong uVar4;
  uint in_XCR0;
  undefined1 local_68 [4];
  uint local_64;
  uint local_60;
  undefined1 local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  int local_44;
  uint local_40;
  ulonglong local_30;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  ulonglong local_18;
  
  local_18 = DAT_140007200 ^ (ulonglong)local_68;
  piVar1 = (int *)cpuid_basic_info(0);
  local_44 = *piVar1;
  local_68[0] = (piVar1[1] == 0x756e6547 && piVar1[2] == 0x49656e69) && piVar1[3] == 0x6c65746e;
  local_4c = (uint)(byte)local_68[0];
  local_5c = (piVar1[1] == 0x68747541 && piVar1[2] == 0x69746e65) && piVar1[3] == 0x444d4163;
  local_48 = (uint)(byte)local_5c;
  puVar2 = (uint *)cpuid_Version_info(1);
  local_64 = *puVar2;
  local_24 = puVar2[1];
  local_1c = puVar2[2];
  local_58 = puVar2[3];
  if ((bool)local_68[0]) {
    _DAT_1400071c8 = 0x8000;
    _DAT_1400071d0 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140007360 = DAT_140007360 | 1;
    }
  }
  local_60 = 0;
  local_40 = 0;
  local_50 = 0;
  local_54 = 0;
  local_28 = local_64;
  local_20 = local_58;
  if (6 < local_44) {
    puVar2 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
    local_28 = *puVar2;
    local_60 = puVar2[1];
    local_40 = puVar2[2];
    local_20 = puVar2[3];
    if ((local_60 & 0x200) != 0) {
      DAT_140007360 = DAT_140007360 | 2;
    }
    local_24 = local_60;
    local_1c = local_40;
    if (0 < (int)local_28) {
      puVar2 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
      local_28 = *puVar2;
      local_24 = puVar2[1];
      local_50 = puVar2[2];
      local_20 = puVar2[3];
      local_1c = local_50;
    }
    if (0x23 < local_44) {
      puVar2 = (uint *)cpuid(0x24);
      local_28 = *puVar2;
      local_54 = puVar2[1];
      local_1c = puVar2[2];
      local_20 = puVar2[3];
      local_24 = local_54;
    }
  }
  _DAT_1400071c0 = 1;
  DAT_1400071c4 = 2;
  uVar4 = DAT_1400071d8 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_1400071c0 = 2;
    DAT_1400071c4 = 6;
    uVar4 = DAT_1400071d8 & 0xffffffffffffffee;
  }
  DAT_1400071d8 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_1400071c0 = 3;
      uVar3 = DAT_1400071c4 | 8;
      uVar4 = DAT_1400071d8;
      if ((local_60 & 0x20) != 0) {
        _DAT_1400071c0 = 5;
        uVar3 = DAT_1400071c4 | 0x28;
        uVar4 = DAT_1400071d8 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_1400071c0 = 6;
          uVar3 = DAT_1400071c4 | 0x68;
          uVar4 = DAT_1400071d8 & 0xffffffffffffffd9;
        }
      }
      DAT_1400071d8 = uVar4;
      DAT_1400071c4 = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_1400071d8 = DAT_1400071d8 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140007364 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_1400071d8 = DAT_1400071d8 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_1400071d8 = DAT_1400071d8 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_1400071d8 = DAT_1400071d8 & 0xffffffffffffff7f;
    }
  }
  FUN_140004040(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140003EC0 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140007250 != 0;
}

// ---- 0x140003EF0 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003F30 __GSHandlerCheckCommon (size=249) ----

/* Library Function - Single Match
    __GSHandlerCheckCommon
   
   Libraries: Visual Studio 2012 Debug, Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual
   Studio 2019 Debug */

void __GSHandlerCheckCommon(ulonglong param_1,longlong param_2,uint *param_3)

{
  longlong lVar1;
  ulonglong local_30;
  ulonglong local_20;
  
  local_20 = param_1;
  if ((*param_3 >> 2 & 1) != 0) {
    local_20 = param_1 + (longlong)(int)param_3[1] & (longlong)(int)-param_3[2];
  }
  lVar1 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8) + *(longlong *)(param_2 + 8);
  local_30 = param_1;
  if ((*(byte *)(lVar1 + 3) & 0xf) != 0) {
    local_30 = param_1 + (longlong)(int)((uint)(*(byte *)(lVar1 + 3) >> 4) * 0x10);
  }
  FUN_140004040(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140004040 FUN_140004040 (size=43) ----

void FUN_140004040(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_140007200) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x1400041D0 FUN_1400041d0 (size=3) ----

undefined1 FUN_1400041d0(void)

{
  return 1;
}

// ---- 0x1400041E0 FUN_1400041e0 (size=3) ----

undefined1 FUN_1400041e0(void)

{
  return 1;
}

// ---- 0x1400041F0 FUN_1400041f0 (size=3) ----

undefined1 FUN_1400041f0(void)

{
  return 1;
}

// ---- 0x140004200 FUN_140004200 (size=7) ----

undefined1 FUN_140004200(void)

{
  return 1;
}

// ---- 0x140004210 FUN_140004210 (size=7) ----

undefined1 FUN_140004210(void)

{
  return 1;
}

// ---- 0x140004220 FUN_140004220 (size=3) ----

undefined8 FUN_140004220(void)

{
  return 0;
}

// ---- 0x140004240 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140004240. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140004270 FUN_140004270 (size=47) ----

void FUN_140004270(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x1400042A0 FUN_1400042a0 (size=60) ----

undefined4 FUN_1400042a0(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x48) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x48);
  if (*(int *)(param_2 + 0x24) == -0x3ffffffb) {
    *(undefined4 *)(param_2 + 0x20) = 1;
  }
  else {
    *(undefined4 *)(param_2 + 0x20) = 0;
  }
  return *(undefined4 *)(param_2 + 0x20);
}

---

Output exactly one ```c code block with the complete C source file.
