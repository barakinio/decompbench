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

- Program: `p03_crypt`
- Variant: `B0`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p03_crypt / B0

## File
- binary: `p03_crypt.exe`
- sha256: `6a13f4f38b3443260c867443701062738bb339205c4c393fd3e06d84680d3465`
- size: 21504 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2700 (VA 0x140002700)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x30AD | 0x3200 | 5.508 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x120A | 0x1400 | 3.719 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x178 | 0x200 | 1.372 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x414 | 0x600 | 3.062 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x2C | 0x200 | 0.652 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (5): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (37): `__acrt_iob_func`, `_fileno`, `fread`, `fwrite`, `puts`, `free`, `malloc`, `realloc`, `strcmp`, `_setmode`, `_seh_filter_exe`, `strlen`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`, `_set_app_type`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140007080)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

118 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005000 | .rdata | ascii | `H^` |
| 0x140005008 | .rdata | ascii | `b^` |
| 0x140005010 | .rdata | ascii | `x^` |
| 0x140005050 | .rdata | ascii | `(_` |
| 0x140005058 | .rdata | ascii | `H_` |
| 0x140005060 | .rdata | ascii | `^_` |
| 0x1400050D8 | .rdata | ascii | `"\`` |
| 0x1400050E0 | .rdata | ascii | `6\`` |
| 0x1400050E8 | .rdata | ascii | `P\`` |
| 0x1400050F0 | .rdata | ascii | `r\`` |
| 0x140005148 | .rdata | ascii | `*a` |
| 0x140005150 | .rdata | ascii | `@a` |
| 0x140005158 | .rdata | ascii | `Pa` |
| 0x140005160 | .rdata | ascii | `\`a` |
| 0x140005168 | .rdata | ascii | `ra` |
| 0x1400051A8 | .rdata | ascii | `\`3` |
| 0x1400051B0 | .rdata | ascii | `\`3` |
| 0x1400051C0 | .rdata | ascii | `0@` |
| 0x1400051C8 | .rdata | ascii | `0@` |
| 0x1400051E8 | .rdata | ascii | `@$` |
| 0x140005200 | .rdata | ascii | `p#` |
| 0x140005208 | .rdata | ascii | `0$` |
| 0x140005240 | .rdata | ascii | `0123456789abcdef` |
| 0x1400055A0 | .rdata | ascii | `w,` |
| 0x1400055A4 | .rdata | ascii | `~3` |
| 0x1400055B8 | .rdata | ascii | `g;` |
| 0x1400055C0 | .rdata | ascii | `R<` |
| 0x1400055C4 | .rdata | ascii | `z<` |
| 0x1400055D0 | .rdata | ascii | `0>` |
| 0x1400055E0 | .rdata | ascii | `@@` |
| 0x140005A44 | .rdata | ascii | `@@` |
| 0x140005A90 | .rdata | ascii | `B,` |
| 0x140005A94 | .rdata | ascii | `p@` |
| 0x140005A98 | .rdata | ascii | `B,` |
| 0x140005C6C | .rdata | ascii | `\|_` |
| 0x140005C70 | .rdata | ascii | `HP` |
| 0x140005C84 | .rdata | ascii | `xP` |
| 0x140005CA0 | .rdata | ascii | `H^` |
| 0x140005CA8 | .rdata | ascii | `b^` |
| 0x140005CB0 | .rdata | ascii | `x^` |
| 0x140005CF0 | .rdata | ascii | `(_` |
| 0x140005CF8 | .rdata | ascii | `H_` |
| 0x140005D00 | .rdata | ascii | `^_` |
| 0x140005D78 | .rdata | ascii | `"\`` |
| 0x140005D80 | .rdata | ascii | `6\`` |
| 0x140005D88 | .rdata | ascii | `P\`` |
| 0x140005D90 | .rdata | ascii | `r\`` |
| 0x140005DE8 | .rdata | ascii | `*a` |
| 0x140005DF0 | .rdata | ascii | `@a` |
| 0x140005DF8 | .rdata | ascii | `Pa` |
| 0x140005E00 | .rdata | ascii | `\`a` |
| 0x140005E08 | .rdata | ascii | `ra` |
| 0x140005E4A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005E64 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005E7A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005E90 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140005EAA | .rdata | ascii | `InitializeSListHead` |
| 0x140005EC0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005EDE | .rdata | ascii | `GetStartupInfoW` |
| 0x140005EF0 | .rdata | ascii | `GetModuleHandleW` |
| 0x140005F02 | .rdata | ascii | `KERNEL32.dll` |
| 0x140005F12 | .rdata | ascii | `__C_specific_handler` |
| 0x140005F2A | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005F4A | .rdata | ascii | `__current_exception` |
| 0x140005F60 | .rdata | ascii | `__current_exception_context` |
| 0x140005F7C | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140005F90 | .rdata | ascii | `strlen` |
| 0x140005F9A | .rdata | ascii | `__acrt_iob_func` |
| 0x140005FAC | .rdata | ascii | `_fileno` |
| 0x140005FB6 | .rdata | ascii | `fread` |
| 0x140005FBE | .rdata | ascii | `fwrite` |
| 0x140005FC8 | .rdata | ascii | `puts` |
| 0x140005FD0 | .rdata | ascii | `free` |
| 0x140005FD8 | .rdata | ascii | `malloc` |
| 0x140005FE2 | .rdata | ascii | `realloc` |
| 0x140005FEC | .rdata | ascii | `strcmp` |
| 0x140005FF6 | .rdata | ascii | `_setmode` |
| 0x140006002 | .rdata | ascii | `_seh_filter_exe` |
| 0x140006014 | .rdata | ascii | `_set_app_type` |
| 0x140006020 | .rdata | utf16 | `e[` |
| 0x140006024 | .rdata | ascii | `__setusermatherr` |
| 0x140006038 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140006052 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140006074 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140006096 | .rdata | ascii | `_initterm` |
| 0x1400060A2 | .rdata | ascii | `_initterm_e` |
| 0x1400060B0 | .rdata | ascii | `exit` |
| 0x1400060B8 | .rdata | ascii | `_exit` |
| 0x1400060C0 | .rdata | ascii | `_set_fmode` |
| 0x1400060CE | .rdata | ascii | `__p___argc` |
| 0x1400060DC | .rdata | ascii | `__p___argv` |
| 0x1400060EA | .rdata | ascii | `_cexit` |
| 0x1400060F4 | .rdata | ascii | `_c_exit` |
| 0x1400060FE | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x14000612C | .rdata | ascii | `_configthreadlocale` |
| 0x140006142 | .rdata | ascii | `_set_new_mode` |
| 0x14000614E | .rdata | utf16 | `eM` |
| 0x140006152 | .rdata | ascii | `__p__commode` |
| 0x140006162 | .rdata | ascii | `_seh_filter_dll` |
| 0x140006174 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140006190 | .rdata | ascii | `_register_onexit_function` |
| 0x1400061AC | .rdata | ascii | `_execute_onexit_table` |
| 0x1400061C4 | .rdata | ascii | `_crt_atexit` |
| 0x1400061D2 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x1400061E8 | .rdata | ascii | `terminate` |
| 0x1400061F2 | .rdata | ascii | `ucrtbased.dll` |
| 0x1400061FE | .rdata | utf16 | `l<` |
| 0x140006202 | .rdata | ascii | `memcpy` |
| 0x140007000 | .data | ascii | `ERR key` |
| 0x140007008 | .data | ascii | `ERR mem` |
| 0x140007010 | .data | ascii | `ERR len` |
| 0x140007018 | .data | ascii | `ERR mem` |
| 0x140007020 | .data | ascii | `enc` |
| 0x140007024 | .data | ascii | `dec` |
| 0x140007028 | .data | ascii | `pow` |
| 0x140007030 | .data | ascii | `ERR hex` |
| 0x140007038 | .data | ascii | `ERR usage` |
| 0x1400070C1 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  485e0000 00000000 625e0000 00000000
140005010  785e0000 00000000 8e5e0000 00000000
140005020  a85e0000 00000000 be5e0000 00000000
140005030  dc5e0000 00000000 ee5e0000 00000000
140005040  00000000 00000000 105f0000 00000000
140005050  285f0000 00000000 485f0000 00000000
140005060  5e5f0000 00000000 00620000 00000000
140005070  00000000 00000000 985f0000 00000000
140005080  aa5f0000 00000000 b45f0000 00000000
140005090  bc5f0000 00000000 c65f0000 00000000
1400050A0  ce5f0000 00000000 d65f0000 00000000
1400050B0  e05f0000 00000000 ea5f0000 00000000
1400050C0  f45f0000 00000000 00600000 00000000
1400050D0  8e5f0000 00000000 22600000 00000000
1400050E0  36600000 00000000 50600000 00000000
1400050F0  72600000 00000000 94600000 00000000
140005100  a0600000 00000000 ae600000 00000000
140005110  b6600000 00000000 be600000 00000000
140005120  cc600000 00000000 da600000 00000000
140005130  e8600000 00000000 f2600000 00000000
140005140  fc600000 00000000 2a610000 00000000
140005150  40610000 00000000 50610000 00000000
140005160  60610000 00000000 72610000 00000000
140005170  8e610000 00000000 aa610000 00000000
140005180  c2610000 00000000 d0610000 00000000
140005190  e6610000 00000000 12600000 00000000
1400051A0  00000000 00000000 60330040 01000000
1400051B0  60330040 01000000 10400040 01000000
1400051C0  30400040 01000000 30400040 01000000
1400051D0  00000000 00000000 f33f0040 01000000
1400051E0  00000000 00000000 40240040 01000000
1400051F0  00000000 00000000 00000000 00000000
140005200  70230040 01000000 30240040 01000000
140005210  00000000 00000000 00000000 00000000
140005220  00000000 00000000 00000000 00000000
140005230  00000000 00000000 00000000 00000000
140005240  30313233 34353637 38396162 63646566
140005250  00000000 00000000 00000000 00000000
140005260  40010000 00000000 00000000 00000000
140005270  00000000 00000000 00000000 00000000
140005280  00000000 00000000 00000000 00000000
140005290  00000000 00000000 00000000 00000000
1400052A0  00000000 00000000 00000000 00000000
1400052B0  00000000 00000000 80700040 01000000
1400052C0  00000000 00000000 00000000 00000000
1400052D0  a8510040 01000000 b8510040 01000000
1400052E0  00000000 00000000 00000000 00000000
1400052F0  00010000 00000000 00000000 00000000
140005300  00000000 00000000 00000000 00000000
140005310  00000000 00000000 00000000 00000000
140005320  00000000 00000000 00000000 00000000
140005330  00000000 00000000 00000000 00000000
140005340  00000000 00000000 00000000 00000000
140005350  00000000 00000000 00000000 00000000
140005360  80550040 01000000 00000000 00000000
140005370  00000000 00000000 b0510040 01000000
140005380  c0510040 01000000 c8510040 01000000
140005390  d0510040 01000000 d8510040 01000000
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
140005500  00000000 00000000 00000000 00000000
140005510  00000000 00000000 00000000 00000000
140005520  00000000 00000000 00000000 00000000
140005530  00000000 00000000 00000000 00000000
140005540  00000000 00000000 00000000 00000000
140005550  00000000 00000000 00000000 00000000
140005560  00000000 00000000 00000000 00000000
140005570  00000000 00000000 00000000 00000000
140005580  18000000 03800380 98550000 30000000
140005590  c8550000 20000000 80280000 c7280000
1400055A0  772c0000 7e330000 85350000 b0370000
1400055B0  df3a0000 f53a0000 673b0000 d23b0000
1400055C0  523c0000 7a3c0000 00100000 002e0000
1400055D0  303e0000 46000000 a03f0000 53000000
1400055E0  40400000 6d000000 00000000 00000000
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
1400058C0  00000000 00000000 00000000 00000000
1400058D0  00000000 00000000 00000000 00000000
1400058E0  00000000 00000000 00000000 00000000
1400058F0  00000000 00000000 00000000 00000000
140005900  00000000 00000000 00000000 00000000
140005910  00000000 00000000 00000000 00000000
140005920  00000000 00000000 00000000 00000000
140005930  00000000 00000000 00000000 00000000
140005940  010e0100 0ee20000 01110200 11011100
140005950  01150300 15a21170 10600000 010e0100
140005960  0e820000 010e0100 0e220000 01090100
140005970  09220000 010e0100 0e620000 010c0100
140005980  0c620000 01090100 09220000 01090100
140005990  09220000 01150300 15a21170 10600000
1400059A0  01170100 17620000 01180400 18011900
1400059B0  11701060 010e0100 0e820000 01090100
1400059C0  09a20000 01090100 09220000 010e0100
1400059D0  0e220000 01100200 10011100 01100200
1400059E0  10011100 01040100 04420000 01040100
1400059F0  04420000 01040100 04420000 01040100
140005A00  04420000 01040100 04620000 01040100
140005A10  04820000 01040100 04420000 01040100
140005A20  04420000 01040100 04420000 09040100
140005A30  04c20000 a63e0000 01000000 a5240000
140005A40  ea250000 40400000 ea250000 01060200
140005A50  06320250 01040100 04420000 01090100
140005A60  09420000 01090100 09620000 01090100
140005A70  09820000 01090100 09620000 09090100
140005A80  09a20000 a63e0000 01000000 df2b0000
140005A90  422c0000 70400000 422c0000 01060200
140005AA0  06320250 01040100 04820000 01080100
140005AB0  08420000 01080100 08420000 010c0100
140005AC0  0c420000 010a0300 0ac20670 05600000
140005AD0  01170100 17620000 01040100 04420000
140005AE0  01040100 04420000 01040100 04420000
140005AF0  01040100 04420000 01040100 04420000
140005B00  01040100 04420000 01090100 09420000
140005B10  010e0100 0e620000 01040100 04620000
140005B20  01060200 06720270 01040100 04420000
140005B30  01040100 04420000 01040100 04620000
140005B40  01040100 04220000 01090300 09011400
140005B50  02700000 01040100 04620000 01040100
140005B60  04420000 01040100 04420000 01090100
140005B70  09620000 010a0400 0a340600 0a320670
140005B80  010a0400 0a340600 0a320670 01090100
140005B90  09220000 01090100 09420000 01090100
140005BA0  09220000 01040100 04620000 01090100
140005BB0  09420000 01090100 09620000 01090100
140005BC0  09620000 01090100 09420000 01090100
140005BD0  09420000 01090100 09420000 01090100
140005BE0  09420000 01130100 13420000 01130100
140005BF0  13420000 01130100 13420000 01130100
140005C00  13420000 01130100 13420000 19150200
140005C10  06b20230 c03c0000 50000000 01040100
140005C20  04220000 00000000 01000000 00000000
140005C30  01000000 01130100 13a20000 01180100
140005C40  18420000 00000000 01000000 a05c0000
140005C50  00000000 00000000 025f0000 00500000
140005C60  e85c0000 00000000 00000000 7c5f0000
140005C70  48500000 185d0000 00000000 00000000
140005C80  f2610000 78500000 00000000 00000000
140005C90  00000000 00000000 00000000 00000000
140005CA0  485e0000 00000000 625e0000 00000000
140005CB0  785e0000 00000000 8e5e0000 00000000
140005CC0  a85e0000 00000000 be5e0000 00000000
140005CD0  dc5e0000 00000000 ee5e0000 00000000
140005CE0  00000000 00000000 105f0000 00000000
140005CF0  285f0000 00000000 485f0000 00000000
140005D00  5e5f0000 00000000 00620000 00000000
140005D10  00000000 00000000 985f0000 00000000
140005D20  aa5f0000 00000000 b45f0000 00000000
140005D30  bc5f0000 00000000 c65f0000 00000000
140005D40  ce5f0000 00000000 d65f0000 00000000
140005D50  e05f0000 00000000 ea5f0000 00000000
140005D60  f45f0000 00000000 00600000 00000000
140005D70  8e5f0000 00000000 22600000 00000000
140005D80  36600000 00000000 50600000 00000000
140005D90  72600000 00000000 94600000 00000000
140005DA0  a0600000 00000000 ae600000 00000000
140005DB0  b6600000 00000000 be600000 00000000
140005DC0  cc600000 00000000 da600000 00000000
140005DD0  e8600000 00000000 f2600000 00000000
140005DE0  fc600000 00000000 2a610000 00000000
140005DF0  40610000 00000000 50610000 00000000
140005E00  60610000 00000000 72610000 00000000
140005E10  8e610000 00000000 aa610000 00000000
140005E20  c2610000 00000000 d0610000 00000000
140005E30  e6610000 00000000 12600000 00000000
140005E40  00000000 00000000 80045175 65727950
140005E50  6572666f 726d616e 6365436f 756e7465
140005E60  72004102 47657443 75727265 6e745072
140005E70  6f636573 73496400 45024765 74437572
140005E80  72656e74 54687265 61644964 00001903
140005E90  47657453 79737465 6d54696d 65417346
140005EA0  696c6554 696d6500 9903496e 69746961
140005EB0  6c697a65 534c6973 74486561 6400b705
140005EC0  53657455 6e68616e 646c6564 45786365
140005ED0  7074696f 6e46696c 74657200 00034765
140005EE0  74537461 72747570 496e666f 5700a402
140005EF0  4765744d 6f64756c 6548616e 646c6557
140005F00  00004b45 524e454c 33322e64 6c6c0000
140005F10  08005f5f 435f7370 65636966 69635f68
140005F20  616e646c 65720000 25005f5f 7374645f
140005F30  74797065 5f696e66 6f5f6465 7374726f
140005F40  795f6c69 73740000 1b005f5f 63757272
140005F50  656e745f 65786365 7074696f 6e001c00
140005F60  5f5f6375 7272656e 745f6578 63657074
140005F70  696f6e5f 636f6e74 65787400 56435255
140005F80  4e54494d 45313430 442e646c 6c003105
140005F90  7374726c 656e0000 35005f5f 61637274
140005FA0  5f696f62 5f66756e 63000501 5f66696c
140005FB0  656e6f00 82046672 65616400 8b046677
140005FC0  72697465 0000fc04 70757473 00008404
140005FD0  66726565 0000d804 6d616c6c 6f630000
140005FE0  05057265 616c6c6f 63002905 73747263
140005FF0  6d700000 d4025f73 65746d6f 64650000
140006000  c3025f73 65685f66 696c7465 725f6578
140006010  6500c602 5f736574 5f617070 5f747970
140006020  65005b00 5f5f7365 74757365 726d6174
140006030  68657272 0000b600 5f636f6e 66696775
140006040  72655f6e 6172726f 775f6172 67760000
140006050  71015f69 6e697469 616c697a 655f6e61
140006060  72726f77 5f656e76 69726f6e 6d656e74
140006070  00003d01 5f676574 5f696e69 7469616c
140006080  5f6e6172 726f775f 656e7669 726f6e6d
140006090  656e7400 74015f69 6e697474 65726d00
1400060A0  75015f69 6e697474 65726d5f 65005004
1400060B0  65786974 0000ea00 5f657869 7400cb02
1400060C0  5f736574 5f666d6f 64650000 49005f5f
1400060D0  705f5f5f 61726763 00004a00 5f5f705f
1400060E0  5f5f6172 67760000 a4005f63 65786974
1400060F0  00009f00 5f635f65 78697400 b6025f72
140006100  65676973 7465725f 74687265 61645f6c
140006110  6f63616c 5f657865 5f617465 7869745f
140006120  63616c6c 6261636b 0000b500 5f636f6e
140006130  66696774 68726561 646c6f63 616c6500
140006140  ce025f73 65745f6e 65775f6d 6f646500
140006150  4d005f5f 705f5f63 6f6d6d6f 64650000
140006160  c2025f73 65685f66 696c7465 725f646c
140006170  6c007201 5f696e69 7469616c 697a655f
140006180  6f6e6578 69745f74 61626c65 0000b502
140006190  5f726567 69737465 725f6f6e 65786974
1400061A0  5f66756e 6374696f 6e00e500 5f657865
1400061B0  63757465 5f6f6e65 7869745f 7461626c
1400061C0  6500c200 5f637274 5f617465 78697400
1400061D0  c1005f63 72745f61 745f7175 69636b5f
1400061E0  65786974 00004b05 7465726d 696e6174
1400061F0  65007563 72746261 7365642e 646c6c00
140006200  3c00 6d656d63 70790000
~~~

.data
~~~
140007000  45525220 6b657900 45525220 6d656d00
140007010  45525220 6c656e00 45525220 6d656d00
140007020  656e6300 64656300 706f7700 00000000
140007030  45525220 68657800 45525220 75736167
140007040  65000000 ffffffff 01000000 00000000
140007050  01000000 02000000 00000800 00000000
140007060  00000002 00000000 ffffffff ffffffff
140007070  00000000 00000000 00000000 00000000
140007080  32a2df2d 992b0000 00000000 00000000
140007090  00000000 00000000 00000000 00000000
1400070A0  00000000 00000000 00000000 00000000
1400070B0  00000000 00000000 00000000 00000000
1400070C0  cd5d20d2 66d4ffff 00000000 00000000
1400070D0  01000000 00000000 00000000 00000000
1400070E0  00000000 00000000 00000000 00000000
1400070F0  00000000 00000000 00000000 00000000
140007100  00000000 00000000 00000000 00000000
140007110  00000000 00000000 00000000 00000000
140007120  00000000 00000000 00000000 00000000
140007130  00000000 00000000 00000000 00000000
140007140  00000000 00000000 00000000 00000000
140007150  00000000 00000000 00000000 00000000
140007160  00000000 00000000 00000000 00000000
140007170  00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400052D0 -> 1400051A8 "`3"  b8510040 01000000
140005378 -> 1400051B0 "`3"  c0510040 01000000
140005380 -> 1400051C0 "0@"  c8510040 01000000
140005388 -> 1400051C8 "0@"  d0510040 01000000
~~~

---

## CLI contract

# p03_crypt — CLI contract

    p03_crypt enc <keyhex>
    p03_crypt dec <keyhex>
    p03_crypt pow <basehex> <exphex>

Arguments after the mode are hexadecimal integers. `enc` and `dec` read and
write binary streams. `pow` prints one lowercase hexadecimal integer on a line.

Exit 0 on success, 2 for `ERR usage`, `ERR key` or `ERR hex`, and 3 for
`ERR len` or `ERR mem`. Errors go to stdout.

Example: `p03_crypt pow 2 a` prints `400` and exits 0.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p03_crypt
 * variant: B0
 * binary_sha256: 6a13f4f38b3443260c867443701062738bb339205c4c393fd3e06d84680d3465
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=155) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2)
{
  int i; // [rsp+20h] [rbp-58h]
  _DWORD v4[3]; // [rsp+24h] [rbp-54h]
  _DWORD v5[18]; // [rsp+30h] [rbp-48h] BYREF

  *(_QWORD *)v4 = a2;
  sub_1400014F0(a1, v5);
  for ( i = 0; i < 16; ++i )
  {
    v4[2] = v4[0];
    *(_QWORD *)v4 = (unsigned int)sub_140001550(v4[0], (unsigned int)v5[i]) ^ *(_QWORD *)&v4[1];
  }
  return *(_QWORD *)v4;
}

// ---- 0x1400010B0 sub_1400010B0 (size=169) ----
unsigned __int64 __fastcall sub_1400010B0(__int64 a1, __int64 a2)
{
  int i; // [rsp+20h] [rbp-68h]
  unsigned int v4; // [rsp+24h] [rbp-64h]
  unsigned int v5; // [rsp+28h] [rbp-60h]
  unsigned int v6; // [rsp+30h] [rbp-58h]
  _DWORD v7[18]; // [rsp+40h] [rbp-48h] BYREF

  v4 = HIDWORD(a2);
  v5 = a2;
  sub_1400014F0(a1, v7);
  for ( i = 15; i >= 0; --i )
  {
    v6 = v4;
    v4 = sub_140001550(v4, (unsigned int)v7[i]) ^ v5;
    v5 = v6;
  }
  return v5 | ((unsigned __int64)v4 << 32);
}

// ---- 0x140001160 sub_140001160 (size=201) ----
__int128 *__fastcall sub_140001160(_OWORD *a1, __int64 a2, _OWORD *a3)
{
  int i; // [rsp+20h] [rbp-48h]
  __int128 v5; // [rsp+28h] [rbp-40h] BYREF
  _OWORD v6[3]; // [rsp+38h] [rbp-30h] BYREF

  sub_1400015E0(&v5);
  LODWORD(v5) = 1;
  v6[0] = *a1;
  for ( i = 126; i >= 0; --i )
  {
    sub_140001990(&v5, &v5, &v5);
    if ( ((*(_DWORD *)(a2 + 4LL * ((unsigned int)i >> 5)) >> (i & 0x1F)) & 1) != 0 )
      sub_140001990(&v5, &v5, v6);
  }
  *a3 = v5;
  return &v5;
}

// ---- 0x140001230 sub_140001230 (size=296) ----
_BOOL8 __fastcall sub_140001230(const char *a1, __int64 a2)
{
  unsigned int j; // [rsp+20h] [rbp-28h]
  int v4; // [rsp+24h] [rbp-24h]
  int v5; // [rsp+28h] [rbp-20h]
  int v6; // [rsp+2Ch] [rbp-1Ch]
  size_t i; // [rsp+30h] [rbp-18h]
  size_t v8; // [rsp+38h] [rbp-10h]

  v8 = strlen(a1);
  if ( v8 == 0 || v8 > 0x20 )
    return false;
  sub_1400015E0(a2);
  for ( i = 0; i < v8; ++i )
  {
    v5 = sub_140001BB0((unsigned __int8)a1[i]);
    if ( v5 < 0 )
      return false;
    v4 = v5;
    for ( j = 0; j < 4; ++j )
    {
      v6 = v4 | (16 * *(_DWORD *)(a2 + 4LL * j));
      v4 = *(_DWORD *)(a2 + 4LL * j) >> 28;
      *(_DWORD *)(a2 + 4LL * j) = v6;
    }
    if ( v4 != 0 )
      return false;
  }
  return *(_DWORD *)(a2 + 12) >= 0;
}

// ---- 0x140001360 sub_140001360 (size=175) ----
__int64 __fastcall sub_140001360(__int64 a1, __int64 a2)
{
  int i; // [rsp+0h] [rbp-18h]
  int v4; // [rsp+4h] [rbp-14h]
  int v5; // [rsp+8h] [rbp-10h]
  int v6; // [rsp+Ch] [rbp-Ch]

  v4 = 0;
  v6 = 0;
  for ( i = 31; i >= 0; --i )
  {
    v5 = (*(_DWORD *)(a1 + 4LL * ((unsigned int)i >> 3)) >> (4 * (i & 7))) & 0xF;
    if ( v5 != 0 || v6 != 0 || i == 0 )
    {
      *(_BYTE *)(a2 + v4++) = a0123456789abcd[v5];
      v6 = 1;
    }
  }
  *(_BYTE *)(a2 + v4) = 0;
  return v4;
}

// ---- 0x140001420 sub_140001420 (size=41) ----
__int64 __fastcall sub_140001420(int a1, char a2)
{
  return (unsigned int)__ROL4__(a1, a2);
}

// ---- 0x140001450 sub_140001450 (size=145) ----
unsigned __int64 __fastcall sub_140001450(_QWORD *a1)
{
  unsigned __int64 v2; // [rsp+0h] [rbp-18h]

  *a1 -= 0x61C8864680B583EBLL;
  v2 = 0xBF58476D1CE4E5B9uLL * ((*a1 >> 30) ^ *a1);
  return ((0x94D049BB133111EBuLL * ((v2 >> 27) ^ v2)) >> 31) ^ (0x94D049BB133111EBuLL * ((v2 >> 27) ^ v2));
}

// ---- 0x1400014F0 sub_1400014F0 (size=85) ----
__int64 __fastcall sub_1400014F0(__int64 a1, __int64 a2)
{
  __int64 result; // rax
  int i; // [rsp+20h] [rbp-18h]
  __int64 v4; // [rsp+28h] [rbp-10h] BYREF

  result = a1;
  v4 = a1;
  for ( i = 0; i < 16; ++i )
  {
    *(_DWORD *)(a2 + 4LL * i) = sub_140001450(&v4) >> 32;
    result = (unsigned int)(i + 1);
  }
  return result;
}

// ---- 0x140001550 sub_140001550 (size=125) ----
__int64 __fastcall sub_140001550(unsigned int a1, int a2)
{
  int v2; // eax
  int v4; // [rsp+20h] [rbp-18h]
  unsigned int v5; // [rsp+20h] [rbp-18h]

  v4 = a2 ^ a1;
  v2 = sub_140001420(a2 ^ a1, 7);
  v5 = -1028477387 * (((-2048144789 * (v2 ^ (unsigned int)v4)) >> 13) ^ (-2048144789 * (v2 ^ v4)));
  return HIWORD(v5) ^ v5;
}

// ---- 0x1400015E0 sub_1400015E0 (size=90) ----
__int64 __fastcall sub_1400015E0(_DWORD *a1)
{
  a1[3] = 0;
  a1[2] = 0;
  a1[1] = 0;
  *a1 = 0;
  return 0;
}

// ---- 0x140001640 sub_140001640 (size=108) ----
_BOOL8 __fastcall sub_140001640(_DWORD *a1)
{
  return (a1[3] | a1[2] | a1[1] | *a1) == 0;
}

// ---- 0x1400016C0 sub_1400016C0 (size=116) ----
_BOOL8 __fastcall sub_1400016C0(_DWORD *a1)
{
  return *a1 == -1 && a1[1] == -1 && a1[2] == -1 && a1[3] == 0x7FFFFFFF;
}

// ---- 0x140001740 sub_140001740 (size=380) ----
unsigned int *__fastcall sub_140001740(_OWORD *a1, __int64 a2, __int64 a3)
{
  unsigned int i; // [rsp+20h] [rbp-48h]
  unsigned int j; // [rsp+20h] [rbp-48h]
  unsigned int v6; // [rsp+24h] [rbp-44h]
  unsigned int v7; // [rsp+24h] [rbp-44h]
  unsigned int v8; // [rsp+28h] [rbp-40h]
  unsigned __int64 v9; // [rsp+30h] [rbp-38h]
  unsigned __int64 v10; // [rsp+30h] [rbp-38h]
  unsigned __int64 v11; // [rsp+30h] [rbp-38h]
  unsigned int v12[12]; // [rsp+38h] [rbp-30h] BYREF

  v6 = 0;
  for ( i = 0; i < 4; ++i )
  {
    v9 = v6 + *(unsigned int *)(a3 + 4LL * i) + (unsigned __int64)*(unsigned int *)(a2 + 4LL * i);
    v12[i] = v9;
    v6 = HIDWORD(v9);
  }
  while ( 1 )
  {
    v8 = v12[3] >> 31;
    if ( (v12[3] & 0x80000000) == 0 )
      break;
    v12[3] &= ~0x80000000;
    v10 = v8 + (unsigned __int64)v12[0];
    v12[0] += v8;
    v7 = HIDWORD(v10);
    for ( j = 1; j < 4 && v7 != 0; ++j )
    {
      v11 = v7 + (unsigned __int64)v12[j];
      v12[j] = v11;
      v7 = HIDWORD(v11);
    }
  }
  if ( sub_1400016C0(v12) )
    sub_1400015E0(v12);
  *a1 = *(_OWORD *)v12;
  return v12;
}

// ---- 0x1400018D0 sub_1400018D0 (size=171) ----
__int64 __fastcall sub_1400018D0(__int64 a1, int a2, unsigned int a3, _DWORD *a4)
{
  __int64 result; // rax
  unsigned int i; // [rsp+20h] [rbp-18h]

  sub_1400015E0(a4);
  for ( i = 0; ; ++i )
  {
    result = a3;
    if ( i >= a3 )
      break;
    a4[i >> 5] |= ((*(_DWORD *)(a1 + 4LL * ((i + a2) >> 5)) >> ((i + a2) & 0x1F)) & 1) << (i & 0x1F);
  }
  return result;
}

// ---- 0x140001990 sub_140001990 (size=533) ----
__int128 *__fastcall sub_140001990(_OWORD *a1, __int64 a2, __int64 a3)
{
  unsigned int i; // [rsp+20h] [rbp-B8h]
  unsigned int j; // [rsp+20h] [rbp-B8h]
  unsigned int k; // [rsp+24h] [rbp-B4h]
  unsigned int v7; // [rsp+28h] [rbp-B0h]
  unsigned int v8; // [rsp+2Ch] [rbp-ACh]
  unsigned __int64 v9; // [rsp+30h] [rbp-A8h]
  unsigned __int64 v10; // [rsp+38h] [rbp-A0h]
  unsigned __int64 v11; // [rsp+40h] [rbp-98h]
  _DWORD v12[4]; // [rsp+48h] [rbp-90h] BYREF
  __int128 v13; // [rsp+58h] [rbp-80h] BYREF
  _DWORD v14[8]; // [rsp+68h] [rbp-70h] BYREF
  _DWORD v15[4]; // [rsp+88h] [rbp-50h] BYREF
  _DWORD v16[4]; // [rsp+98h] [rbp-40h] BYREF
  _OWORD v17[3]; // [rsp+A8h] [rbp-30h] BYREF

  for ( i = 0; i < 8; ++i )
    v14[i] = 0;
  for ( j = 0; j < 4; ++j )
  {
    v8 = 0;
    for ( k = 0; k < 4; ++k )
    {
      v10 = v8
          + *(unsigned int *)(a3 + 4LL * k) * (unsigned __int64)*(unsigned int *)(a2 + 4LL * j)
          + (unsigned int)v14[k + j];
      v14[k + j] = v10;
      v8 = HIDWORD(v10);
    }
    v7 = j + 4;
    v9 = v8;
    while ( v9 != 0 && v7 < 8 )
    {
      v11 = v9 + (unsigned int)v14[v7];
      v14[v7] = v11;
      v9 = HIDWORD(v11);
      ++v7;
    }
  }
  sub_1400018D0((__int64)v14, 0, 0x7Fu, v16);
  sub_1400018D0((__int64)v14, 127, 0x7Fu, v15);
  sub_1400018D0((__int64)v14, 254, 2u, v12);
  sub_140001740(&v13, (__int64)v16, (__int64)v15);
  if ( !sub_140001640(v12) )
  {
    sub_140001740(v17, (__int64)&v13, (__int64)v12);
    sub_140001740(&v13, (__int64)v17, (__int64)v12);
  }
  *a1 = v13;
  return &v13;
}

// ---- 0x140001BB0 sub_140001BB0 (size=79) ----
__int64 __fastcall sub_140001BB0(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x140001C00 sub_140001C00 (size=79) ----
__int64 __fastcall sub_140001C00(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x140001C60 sub_140001C60 (size=182) ----
__int64 __fastcall sub_140001C60(const char *a1, unsigned __int64 *a2)
{
  int v3; // [rsp+20h] [rbp-28h]
  size_t i; // [rsp+28h] [rbp-20h]
  size_t v5; // [rsp+30h] [rbp-18h]
  unsigned __int64 v6; // [rsp+38h] [rbp-10h]

  v5 = strlen(a1);
  v6 = 0;
  if ( v5 == 0 || v5 > 0x10 )
    return 0;
  for ( i = 0; i < v5; ++i )
  {
    v3 = sub_140001C00((unsigned __int8)a1[i]);
    if ( v3 < 0 )
      return 0;
    v6 = v3 | (16 * v6);
  }
  *a2 = v6;
  return 1;
}

// ---- 0x140001D20 sub_140001D20 (size=274) ----
char *__fastcall sub_140001D20(_QWORD *a1)
{
  FILE *v2; // rax
  size_t Size; // [rsp+20h] [rbp-38h]
  __int64 v4; // [rsp+28h] [rbp-30h]
  char *Block; // [rsp+30h] [rbp-28h]
  char *v6; // [rsp+38h] [rbp-20h]
  size_t v7; // [rsp+40h] [rbp-18h]

  Size = 4096;
  v4 = 0;
  Block = (char *)malloc(0x1000u);
  if ( Block == nullptr )
    return nullptr;
  do
  {
    if ( v4 == Size )
    {
      Size *= 2LL;
      v6 = (char *)realloc(Block, Size);
      if ( v6 == nullptr )
      {
        free(Block);
        return nullptr;
      }
      Block = v6;
    }
    v2 = __acrt_iob_func(0);
    v7 = fread(&Block[v4], 1u, Size - v4, v2);
    v4 += v7;
  }
  while ( v7 != 0 );
  *a1 = v4;
  return Block;
}

// ---- 0x140001E40 sub_140001E40 (size=83) ----
unsigned __int64 __fastcall sub_140001E40(__int64 a1)
{
  int i; // [rsp+0h] [rbp-18h]
  unsigned __int64 v3; // [rsp+8h] [rbp-10h]

  v3 = 0;
  for ( i = 7; i >= 0; --i )
    v3 = *(unsigned __int8 *)(a1 + i) | (v3 << 8);
  return v3;
}

// ---- 0x140001EA0 sub_140001EA0 (size=81) ----
__int64 __fastcall sub_140001EA0(__int64 a1, unsigned __int64 a2)
{
  __int64 result; // rax
  int i; // [rsp+0h] [rbp-18h]

  for ( i = 0; i < 8; ++i )
  {
    *(_BYTE *)(a1 + i) = a2;
    a2 >>= 8;
    result = (unsigned int)(i + 1);
  }
  return result;
}

// ---- 0x140001F00 sub_140001F00 (size=655) ----
__int64 __fastcall sub_140001F00(int a1, const char *a2)
{
  FILE *v3; // rax
  unsigned __int64 i; // [rsp+20h] [rbp-68h]
  unsigned __int64 v5; // [rsp+28h] [rbp-60h]
  char v6; // [rsp+30h] [rbp-58h]
  unsigned __int64 ElementCount; // [rsp+38h] [rbp-50h]
  char *Block; // [rsp+40h] [rbp-48h]
  unsigned __int64 v9; // [rsp+48h] [rbp-40h] BYREF
  unsigned __int64 v10; // [rsp+50h] [rbp-38h]
  void *Buffer; // [rsp+58h] [rbp-30h]
  __int64 v12; // [rsp+60h] [rbp-28h] BYREF
  size_t Size; // [rsp+68h] [rbp-20h]
  __int64 v14; // [rsp+70h] [rbp-18h]
  _BYTE v15[16]; // [rsp+78h] [rbp-10h] BYREF

  v12 = 0;
  v9 = 0;
  v5 = 0;
  if ( (unsigned int)sub_140001C60(a2, (unsigned __int64 *)&v12) != 0 )
  {
    Block = sub_140001D20(&v9);
    if ( Block != nullptr )
    {
      if ( a1 != 0 && v9 % 8 != 0 )
      {
        free(Block);
        puts(aErrLen);
        return 3;
      }
      else
      {
        ElementCount = 8 * ((v9 + 7) / 8);
        if ( ElementCount != 0 )
          Size = 8 * ((v9 + 7) / 8);
        else
          Size = 1;
        Buffer = malloc(Size);
        if ( Buffer != nullptr )
        {
          while ( v5 < ElementCount )
          {
            for ( i = 0; i < 8; ++i )
            {
              if ( i + v5 >= v9 )
                v6 = 0;
              else
                v6 = Block[i + v5];
              v15[i] = v6;
            }
            v10 = sub_140001E40((__int64)v15);
            if ( a1 != 0 )
              v14 = sub_1400010B0(v12, v10);
            else
              v14 = sub_140001000(v12, v10);
            v10 = v14;
            sub_140001EA0((__int64)Buffer + v5, v14);
            v5 += 8LL;
          }
          if ( ElementCount != 0 )
          {
            v3 = __acrt_iob_func(1u);
            fwrite(Buffer, 1u, ElementCount, v3);
          }
          free(Block);
          free(Buffer);
          return 0;
        }
        else
        {
          free(Block);
          puts(aErrMem_0);
          return 3;
        }
      }
    }
    else
    {
      puts(aErrMem);
      return 3;
    }
  }
  else
  {
    puts(::Buffer);
    return 2;
  }
}

// ---- 0x1400021A0 sub_1400021A0 (size=463) ----
__int64 __fastcall sub_1400021A0(int a1, const char **a2)
{
  FILE *v2; // rax
  int v3; // eax
  FILE *v4; // rax
  int v5; // eax
  _BYTE v7[16]; // [rsp+20h] [rbp-68h] BYREF
  __int128 v8; // [rsp+30h] [rbp-58h] BYREF
  __int128 v9; // [rsp+40h] [rbp-48h] BYREF
  char Buffer[56]; // [rsp+50h] [rbp-38h] BYREF

  v2 = __acrt_iob_func(0);
  v3 = _fileno(v2);
  _setmode(v3, 0x8000);
  v4 = __acrt_iob_func(1u);
  v5 = _fileno(v4);
  _setmode(v5, 0x8000);
  if ( a1 == 3 && strcmp(a2[1], Str2) == 0 )
    return sub_140001F00(0, a2[2]);
  if ( a1 == 3 && strcmp(a2[1], aDec) == 0 )
    return sub_140001F00(1, a2[2]);
  if ( a1 == 4 && strcmp(a2[1], aPow) == 0 )
  {
    if ( sub_140001230(a2[2], (__int64)&v8) && sub_140001230(a2[3], (__int64)v7) )
    {
      sub_140001160(&v8, (__int64)v7, &v9);
      sub_140001360((__int64)&v9, (__int64)Buffer);
      puts(Buffer);
      return 0;
    }
    else
    {
      puts(aErrHex);
      return 2;
    }
  }
  else
  {
    puts(aErrUsage);
    return 2;
  }
}

// ---- 0x140002370 sub_140002370 (size=188) ----
__int64 sub_140002370()
{
  int v0; // eax

  sub_1400026A0();
  sub_1400026E0();
  sub_1400026C0();
  if ( (unsigned __int8)sub_140002AB0(1) == 0 )
    _report_securityfailure(7);
  sub_1400032C0();
  sub_140002D90(sub_140003310);
  if ( (unsigned int)sub_140002630() != 0 )
    _report_securityfailure(7);
  sub_140002F70();
  if ( (unsigned int)sub_140003050() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140002F60();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_140002FB0() != 0 )
    sub_140002650();
  sub_140003130();
  if ( (unsigned int)sub_140003120() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x140002430 sub_140002430 (size=16) ----
__int64 sub_140002430()
{
  sub_140003000();
  return 0;
}

// ---- 0x140002440 sub_140002440 (size=27) ----
int sub_140002440()
{
  int v0; // eax

  sub_1400031F0();
  v0 = sub_140002F50();
  return set_new_mode(v0);
}

// ---- 0x140002480 sub_140002480 (size=422) ----
__int64 sub_140002480()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140002A60(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_140002890();
  if ( dword_1400070E0 == 1 )
    _report_securityfailure(7);
  if ( dword_1400070E0 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_1400070E0 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_1400051E0, (_PVFV *)&qword_1400051F0);
    dword_1400070E0 = 2;
  }
  sub_140002C50(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_140003080();
  if ( *v5 != nullptr && (unsigned __int8)sub_140002BC0(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_140003090();
  if ( *v6 != nullptr && (unsigned __int8)sub_140002BC0(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002660();
  if ( (unsigned __int8)sub_140003140() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_140002C80(v1, 0);
  return Code;
}

// ---- 0x140002630 sub_140002630 (size=21) ----
errno_t sub_140002630()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_140002F20();
  return configure_narrow_argv(v0);
}

// ---- 0x140002650 sub_140002650 (size=14) ----
int sub_140002650()
{
  return initialize_narrow_environment();
}

// ---- 0x140002660 sub_140002660 (size=62) ----
__int64 sub_140002660()
{
  int v1; // [rsp+20h] [rbp-28h]
  char **v2; // [rsp+30h] [rbp-18h]

  get_initial_narrow_environment();
  v2 = *_p___argv();
  v1 = *_p___argc();
  return sub_1400021A0(v1, (const char **)v2);
}

// ---- 0x1400026A0 sub_1400026A0 (size=20) ----
void sub_1400026A0()
{
  set_app_type(_crt_console_app);
}

// ---- 0x1400026C0 sub_1400026C0 (size=29) ----
int *sub_1400026C0()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_140002F30();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x1400026E0 sub_1400026E0 (size=22) ----
errno_t sub_1400026E0()
{
  int v0; // eax

  v0 = sub_140002F40();
  return set_fmode(v0);
}

// ---- 0x140002720 sub_140002720 (size=198) ----
__int64 __fastcall sub_140002720(__int64 a1, unsigned __int64 a2)
{
  __int64 i; // [rsp+0h] [rbp-38h]
  __int64 v4; // [rsp+8h] [rbp-30h]

  v4 = *(int *)(a1 + 60) + a1;
  for ( i = v4 + *(unsigned __int16 *)(v4 + 20) + 24;
        i != 40LL * *(unsigned __int16 *)(v4 + 6) + v4 + *(unsigned __int16 *)(v4 + 20) + 24;
        i += 40 )
  {
    if ( a2 >= *(unsigned int *)(i + 12) && a2 < (unsigned int)(*(_DWORD *)(i + 8) + *(_DWORD *)(i + 12)) )
      return i;
  }
  return 0;
}

// ---- 0x1400027F0 sub_1400027F0 (size=138) ----
bool __fastcall sub_1400027F0(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x140002880 sub_140002880 (size=10) ----
_TEB *sub_140002880()
{
  return NtCurrentTeb();
}

// ---- 0x140002890 sub_140002890 (size=98) ----
char sub_140002890()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_140003C90() == 0 )
    return 0;
  StackBase = sub_140002880()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_1400070E8, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x140002900 sub_140002900 (size=47) ----
char sub_140002900()
{
  if ( (unsigned int)sub_140003C90() != 0 )
  {
    sub_1400037A0();
  }
  else
  {
    if ( sub_140002630() != 0 )
      return 0;
    sub_140002650();
  }
  return 1;
}

// ---- 0x140002930 sub_140002930 (size=29) ----
bool sub_140002930()
{
  return (unsigned __int8)sub_140002AB0(0) != 0;
}

// ---- 0x140002950 sub_140002950 (size=48) ----
char sub_140002950()
{
  if ( (unsigned __int8)sub_140003FB0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003FB0() != 0 )
    return 1;
  sub_140003FC0();
  return 0;
}

// ---- 0x140002980 sub_140002980 (size=21) ----
char sub_140002980()
{
  sub_140003FC0();
  sub_140003FC0();
  return 1;
}

// ---- 0x1400029A0 sub_1400029A0 (size=102) ----
int __fastcall sub_1400029A0(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_140003C90() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x140002A10 sub_140002A10 (size=48) ----
void sub_140002A10()
{
  if ( (unsigned int)sub_140003C90() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_140003FF0() == 0 )
  {
    cexit();
  }
}

// ---- 0x140002A40 sub_140002A40 (size=22) ----
__int64 sub_140002A40()
{
  __int64 v0; // rcx

  sub_140003FE0(0);
  return sub_140003FE0(v0);
}

// ---- 0x140002A60 sub_140002A60 (size=74) ----
char __fastcall sub_140002A60(int a1)
{
  if ( a1 == 0 )
    byte_1400070F0 = 1;
  sub_1400037A0();
  if ( (unsigned __int8)sub_140003FA0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003FA0() != 0 )
    return 1;
  sub_140003FD0(0);
  return 0;
}

// ---- 0x140002AB0 sub_140002AB0 (size=261) ----
char __fastcall sub_140002AB0(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_1400070F1 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_140003C90() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_140007110 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_140007110) != 0 )
      return 0;
  }
  byte_1400070F1 = 1;
  return 1;
}

// ---- 0x140002BC0 sub_140002BC0 (size=139) ----
bool __fastcall sub_140002BC0(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_1400027F0(0x140000000LL) )
    return false;
  v2 = sub_140002720(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140002C50 sub_140002C50 (size=47) ----
__int64 __fastcall sub_140002C50(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_140003C90();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_1400070E8, 0);
  }
  return result;
}

// ---- 0x140002C80 sub_140002C80 (size=63) ----
char __fastcall sub_140002C80(unsigned __int8 a1, char a2)
{
  if ( byte_1400070F0 != 0 && a2 != 0 )
    return 1;
  sub_140003FD0(a1);
  sub_140003FD0(a1);
  return 1;
}

// ---- 0x140002CC0 sub_140002CC0 (size=125) ----
void (__cdecl *__fastcall sub_140002CC0(void (__cdecl *a1)()))()
{
  if ( Table._first == (_PVFV *)-1LL )
  {
    if ( crt_atexit(a1) != 0 )
      return nullptr;
    else
      return a1;
  }
  else if ( register_onexit_function(&Table, (_onexit_t)a1) != 0 )
  {
    return nullptr;
  }
  else
  {
    return a1;
  }
}

// ---- 0x140002D40 sub_140002D40 (size=75) ----
int __fastcall sub_140002D40(void (__cdecl *a1)())
{
  if ( stru_140007110._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_140007110, (_onexit_t)a1);
}

// ---- 0x140002D90 sub_140002D90 (size=51) ----
__int64 __fastcall sub_140002D90(void (__cdecl *a1)())
{
  if ( sub_140002CC0(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x140002F10 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x140002F20 sub_140002F20 (size=6) ----
__int64 sub_140002F20()
{
  return 1;
}

// ---- 0x140002F30 sub_140002F30 (size=3) ----
__int64 sub_140002F30()
{
  return 0;
}

// ---- 0x140002F40 sub_140002F40 (size=6) ----
__int64 sub_140002F40()
{
  return 0x4000;
}

// ---- 0x140002F50 sub_140002F50 (size=3) ----
__int64 sub_140002F50()
{
  return 0;
}

// ---- 0x140002F60 sub_140002F60 (size=3) ----
__int64 sub_140002F60()
{
  return 0;
}

// ---- 0x140002F70 sub_140002F70 (size=23) ----
void sub_140002F70()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x140002F90 sub_140002F90 (size=22) ----
__int64 sub_140002F90()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x140002FB0 sub_140002FB0 (size=3) ----
char sub_140002FB0()
{
  return 1;
}

// ---- 0x140002FC0 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002FD0 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x140002FE0 sub_140002FE0 (size=8) ----
void *sub_140002FE0()
{
  return &unk_140007140;
}

// ---- 0x140002FF0 sub_140002FF0 (size=8) ----
void *sub_140002FF0()
{
  return &unk_140007148;
}

// ---- 0x140003000 sub_140003000 (size=69) ----
__int64 sub_140003000()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140002FE0();
  *v1 |= 0x24uLL;
  v2 = sub_140002FF0();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140003050 sub_140003050 (size=37) ----
_BOOL8 sub_140003050()
{
  return dword_140007048 == 0;
}

// ---- 0x140003080 sub_140003080 (size=8) ----
void *sub_140003080()
{
  return &unk_140007170;
}

// ---- 0x140003090 sub_140003090 (size=8) ----
void *sub_140003090()
{
  return &unk_140007168;
}

// ---- 0x1400030A0 sub_1400030A0 (size=15) ----
void sub_1400030A0()
{
  dword_140007150 = 0;
}

// ---- 0x1400030BC nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x1400030C0 sub_1400030C0 (size=81) ----
__int64 sub_1400030C0()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x140003120 sub_140003120 (size=14) ----
__int64 sub_140003120()
{
  return sub_140003210();
}

// ---- 0x140003130 sub_140003130 (size=3) ----
__int64 sub_140003130()
{
  return 0;
}

// ---- 0x140003140 sub_140003140 (size=166) ----
bool sub_140003140()
{
  HMODULE ModuleHandleW; // [rsp+20h] [rbp-18h]
  char *v2; // [rsp+28h] [rbp-10h]

  ModuleHandleW = GetModuleHandleW(nullptr);
  if ( ModuleHandleW == nullptr )
    return false;
  if ( *(_WORD *)ModuleHandleW != 23117 )
    return false;
  v2 = (char *)ModuleHandleW + *((int *)ModuleHandleW + 15);
  if ( *(_DWORD *)v2 != 17744 )
    return false;
  if ( *((_WORD *)v2 + 12) != 523 )
    return false;
  if ( *((_DWORD *)v2 + 33) > 0xEu )
    return *((_DWORD *)v2 + 62) != 0;
  return false;
}

// ---- 0x1400031F0 sub_1400031F0 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_1400031F0()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x140003210 sub_140003210 (size=3) ----
__int64 sub_140003210()
{
  return 0;
}

// ---- 0x140003220 TopLevelExceptionFilter (size=155) ----
__int64 __fastcall TopLevelExceptionFilter(struct _EXCEPTION_POINTERS *ExceptionInfo)
{
  PEXCEPTION_RECORD ExceptionRecord; // [rsp+20h] [rbp-18h]
  PCONTEXT ContextRecord; // [rsp+28h] [rbp-10h]

  ExceptionRecord = ExceptionInfo->ExceptionRecord;
  if ( ExceptionInfo->ExceptionRecord->ExceptionCode == -529697949
    && ExceptionRecord->NumberParameters == 4
    && (LODWORD(ExceptionRecord->ExceptionInformation[0]) == 429065504
     || LODWORD(ExceptionRecord->ExceptionInformation[0]) == 429065505
     || LODWORD(ExceptionRecord->ExceptionInformation[0]) == 429065506
     || LODWORD(ExceptionRecord->ExceptionInformation[0]) == 26820608) )
  {
    *(_QWORD *)_current_exception() = ExceptionRecord;
    ContextRecord = ExceptionInfo->ContextRecord;
    *(_QWORD *)_current_exception_context() = ContextRecord;
    terminate();
  }
  return 0;
}

// ---- 0x1400032C0 sub_1400032C0 (size=66) ----
void __spoils<> sub_1400032C0()
{
  ;
}

// ---- 0x140003310 sub_140003310 (size=66) ----
void __spoils<> sub_140003310()
{
  ;
}

// ---- 0x140003360 sub_140003360 (size=6) ----
void sub_140003360()
{
  ;
}

// ---- 0x140003370 sub_140003370 (size=30) ----
__int64 __fastcall sub_140003370(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140003390 sub_140003390 (size=24) ----
__int64 __fastcall sub_140003390(__int64 a1)
{
  return sub_140003370(a1);
}

// ---- 0x1400033B0 sub_1400033B0 (size=29) ----
__int64 __fastcall sub_1400033B0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003500(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x1400033D0 sub_1400033D0 (size=35) ----
__int64 __fastcall sub_1400033D0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003500(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x140003400 sub_140003400 (size=6) ----
void sub_140003400()
{
  ;
}

// ---- 0x140003410 sub_140003410 (size=39) ----
__int64 __fastcall sub_140003410(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003500(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003440(a1);
  return result;
}

// ---- 0x140003440 sub_140003440 (size=49) ----
__int64 (__fastcall *__fastcall sub_140003440(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003390((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003480 sub_140003480 (size=39) ----
__int64 __fastcall sub_140003480(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003500(a1);
  if ( (_DWORD)result != 0 )
    return sub_1400034B0(a1);
  return result;
}

// ---- 0x1400034B0 sub_1400034B0 (size=66) ----
__int64 (__fastcall *__fastcall sub_1400034B0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003390((__int64)&unk_140007158);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003500 sub_140003500 (size=107) ----
_BOOL8 __fastcall sub_140003500(void *a1)
{
  return a1 == &unk_140005500;
}

// ---- 0x140003570 sub_140003570 (size=37) ----
__int64 __fastcall sub_140003570(__int64 a1)
{
  return _InterlockedExchange64(&qword_140007158, a1);
}

// ---- 0x1400035A0 sub_1400035A0 (size=63) ----
__int64 __fastcall sub_1400035A0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_1400036E0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003500(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x1400035E0 sub_1400035E0 (size=69) ----
__int64 __fastcall sub_1400035E0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_1400036E0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003500(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x140003630 sub_140003630 (size=16) ----
void sub_140003630()
{
  ;
}

// ---- 0x140003640 sub_140003640 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003640(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400036E0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003500(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003440((__int64)a1);
  }
  return result;
}

// ---- 0x140003690 sub_140003690 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003690(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400036E0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003500(a1);
    if ( (_DWORD)result != 0 )
      return sub_1400034B0((__int64)a1);
  }
  return result;
}

// ---- 0x1400036E0 sub_1400036E0 (size=105) ----
_BOOL8 __fastcall sub_1400036E0(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140005500 + a2) > a3;
}

// ---- 0x140003750 sub_140003750 (size=55) ----
_BOOL8 sub_140003750()
{
  return sub_140003390((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140003360;
}

// ---- 0x140003790 sub_140003790 (size=3) ----
__int64 sub_140003790()
{
  return 0;
}

// ---- 0x1400037A0 sub_1400037A0 (size=1261) ----
__int64 sub_1400037A0()
{
  bool v26; // [rsp+0h] [rbp-68h]
  int v27; // [rsp+10h] [rbp-58h]
  int v28; // [rsp+24h] [rbp-44h]

  _RAX = 0;
  __asm { cpuid }
  v28 = _RAX;
  v26 = ((unsigned int)_RCX ^ 0x6C65746E | (unsigned int)_RDX ^ 0x49656E69 | (unsigned int)_RBX ^ 0x756E6547) == 0;
  _RAX = 1;
  __asm { cpuid }
  if ( v26 )
  {
    qword_140007058 = 0x8000;
    qword_140007060 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_140007160 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_140007160 |= 2u;
    if ( (int)_RAX >= 1 )
    {
      _RAX = 7;
      __asm { cpuid }
    }
    if ( v28 >= 36 )
    {
      _RAX = 36;
      __asm { cpuid }
    }
  }
  dword_140007050 = 1;
  dword_140007054 = 2;
  qword_140007068 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140007050 = 2;
    dword_140007054 |= 4u;
    qword_140007068 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x140003C90 sub_140003C90 (size=37) ----
_BOOL8 sub_140003C90()
{
  return dword_1400070D0 != 0;
}

// ---- 0x140003E3C nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140003E47 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x140003E5C nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140003E75 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x140003FA0 sub_140003FA0 (size=3) ----
char sub_140003FA0()
{
  return 1;
}

// ---- 0x140003FB0 sub_140003FB0 (size=3) ----
char sub_140003FB0()
{
  return 1;
}

// ---- 0x140003FC0 sub_140003FC0 (size=3) ----
char sub_140003FC0()
{
  return 1;
}

// ---- 0x140003FD0 sub_140003FD0 (size=7) ----
char sub_140003FD0()
{
  return 1;
}

// ---- 0x140003FE0 sub_140003FE0 (size=7) ----
char sub_140003FE0()
{
  return 1;
}

// ---- 0x140003FF0 sub_140003FF0 (size=3) ----
__int64 sub_140003FF0()
{
  return 0;
}

// ---- 0x140004010 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004030 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004040 sub_140004040 (size=48) ----
int __fastcall sub_140004040(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x140004070 sub_140004070 (size=61) ----
__int64 __fastcall sub_140004070(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
