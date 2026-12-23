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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=155) ----

undefined8 FUN_140001000(ulonglong param_1,undefined8 param_2)

{
  uint uVar1;
  uint local_res10;
  int local_58;
  uint local_54;
  uint local_50;
  uint local_48 [18];
  
  local_50 = (uint)((ulonglong)param_2 >> 0x20);
  local_res10 = (uint)param_2;
  local_54 = local_res10;
  FUN_1400014f0(param_1,(longlong)local_48);
  for (local_58 = 0; local_58 < 0x10; local_58 = local_58 + 1) {
    uVar1 = FUN_140001550(local_54,local_48[local_58]);
    uVar1 = local_50 ^ uVar1;
    local_50 = local_54;
    local_54 = uVar1;
  }
  return CONCAT44(local_50,local_54);
}

// ---- 0x1400010B0 FUN_1400010b0 (size=169) ----

undefined8 FUN_1400010b0(ulonglong param_1,undefined8 param_2)

{
  uint uVar1;
  uint local_res10;
  int local_68;
  uint local_64;
  uint local_60;
  uint local_48 [18];
  
  local_res10 = (uint)param_2;
  local_60 = local_res10;
  FUN_1400014f0(param_1,(longlong)local_48);
  local_64 = (uint)((ulonglong)param_2 >> 0x20);
  for (local_68 = 0xf; -1 < local_68; local_68 = local_68 + -1) {
    uVar1 = FUN_140001550(local_64,local_48[local_68]);
    uVar1 = local_60 ^ uVar1;
    local_60 = local_64;
    local_64 = uVar1;
  }
  return CONCAT44(local_64,local_60);
}

// ---- 0x140001160 FUN_140001160 (size=201) ----

void FUN_140001160(undefined1 *param_1,longlong param_2,undefined1 *param_3)

{
  longlong lVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  uint local_48;
  undefined4 local_40 [4];
  undefined1 local_30 [32];
  
  FUN_1400015e0(local_40);
  local_40[0] = 1;
  puVar3 = local_30;
  for (lVar1 = 0x10; lVar1 != 0; lVar1 = lVar1 + -1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  for (local_48 = 0x7e; -1 < (int)local_48; local_48 = local_48 - 1) {
    FUN_140001990((undefined1 *)local_40,(longlong)local_40,(longlong)local_40);
    if ((*(uint *)(param_2 + (ulonglong)(local_48 >> 5) * 4) >> ((byte)local_48 & 0x1f) & 1) != 0) {
      FUN_140001990((undefined1 *)local_40,(longlong)local_40,(longlong)local_30);
    }
  }
  puVar2 = local_40;
  for (lVar1 = 0x10; lVar1 != 0; lVar1 = lVar1 + -1) {
    *param_3 = *(undefined1 *)puVar2;
    puVar2 = (undefined4 *)((longlong)puVar2 + 1);
    param_3 = param_3 + 1;
  }
  return;
}

// ---- 0x140001230 FUN_140001230 (size=296) ----

undefined8 FUN_140001230(char *param_1,undefined4 *param_2)

{
  uint uVar1;
  size_t sVar2;
  undefined8 uVar3;
  uint local_28;
  uint local_24;
  ulonglong local_18;
  
  sVar2 = strlen(param_1);
  if ((sVar2 == 0) || (0x20 < sVar2)) {
    uVar3 = 0;
  }
  else {
    FUN_1400015e0(param_2);
    for (local_18 = 0; local_18 < sVar2; local_18 = local_18 + 1) {
      local_24 = tohex((uint)(byte)param_1[local_18]);
      if ((int)local_24 < 0) {
        return 0;
      }
      for (local_28 = 0; local_28 < 4; local_28 = local_28 + 1) {
        uVar1 = param_2[local_28] << 4 | local_24;
        local_24 = (uint)param_2[local_28] >> 0x1c;
        param_2[local_28] = uVar1;
      }
      if (local_24 != 0) {
        return 0;
      }
    }
    if ((int)param_2[3] < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}

// ---- 0x140001360 FUN_140001360 (size=175) ----

void FUN_140001360(longlong param_1,longlong param_2)

{
  bool bVar1;
  uint uVar2;
  uint local_18;
  int local_14;
  
  local_14 = 0;
  bVar1 = false;
  for (local_18 = 0x1f; -1 < (int)local_18; local_18 = local_18 - 1) {
    uVar2 = *(uint *)(param_1 + (ulonglong)(local_18 >> 3) * 4) >> (sbyte)((local_18 & 7) << 2) &
            0xf;
    if (((uVar2 != 0) || (bVar1)) || (local_18 == 0)) {
      *(char *)(param_2 + local_14) = "0123456789abcdef"[uVar2];
      local_14 = local_14 + 1;
      bVar1 = true;
    }
  }
  *(undefined1 *)(param_2 + local_14) = 0;
  return;
}

// ---- 0x140001420 FUN_140001420 (size=41) ----

uint FUN_140001420(uint param_1,byte param_2)

{
  return param_1 << (param_2 & 0x1f) | param_1 >> (0x20 - param_2 & 0x1f);
}

// ---- 0x140001450 FUN_140001450 (size=145) ----

ulonglong FUN_140001450(ulonglong *param_1)

{
  ulonglong uVar1;
  
  *param_1 = *param_1 + 0x9e3779b97f4a7c15;
  uVar1 = (*param_1 ^ *param_1 >> 0x1e) * -0x40a7b892e31b1a47;
  uVar1 = (uVar1 ^ uVar1 >> 0x1b) * -0x6b2fb644ecceee15;
  return uVar1 ^ uVar1 >> 0x1f;
}

// ---- 0x1400014F0 FUN_1400014f0 (size=85) ----

void FUN_1400014f0(ulonglong param_1,longlong param_2)

{
  ulonglong uVar1;
  int local_18;
  ulonglong local_10 [2];
  
  local_10[0] = param_1;
  for (local_18 = 0; local_18 < 0x10; local_18 = local_18 + 1) {
    uVar1 = FUN_140001450(local_10);
    *(int *)(param_2 + (longlong)local_18 * 4) = (int)(uVar1 >> 0x20);
  }
  return;
}

// ---- 0x140001550 FUN_140001550 (size=125) ----

uint FUN_140001550(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = FUN_140001420(param_1 ^ param_2,7);
  uVar1 = (param_1 ^ param_2 ^ uVar1) * -0x7a143595;
  uVar1 = (uVar1 ^ uVar1 >> 0xd) * -0x3d4d51cb;
  return uVar1 ^ uVar1 >> 0x10;
}

// ---- 0x1400015E0 FUN_1400015e0 (size=90) ----

void FUN_1400015e0(undefined4 *param_1)

{
  param_1[3] = 0;
  param_1[2] = 0;
  param_1[1] = 0;
  *param_1 = 0;
  return;
}

// ---- 0x140001640 FUN_140001640 (size=108) ----

bool FUN_140001640(int *param_1)

{
  return ((*param_1 == 0 && param_1[1] == 0) && param_1[2] == 0) && param_1[3] == 0;
}

// ---- 0x1400016C0 FUN_1400016c0 (size=116) ----

undefined4 FUN_1400016c0(int *param_1)

{
  undefined4 local_18;
  
  if ((((*param_1 == -1) && (param_1[1] == -1)) && (param_1[2] == -1)) && (param_1[3] == 0x7fffffff)
     ) {
    local_18 = 1;
  }
  else {
    local_18 = 0;
  }
  return local_18;
}

// ---- 0x140001740 FUN_140001740 (size=380) ----

void FUN_140001740(undefined1 *param_1,longlong param_2,longlong param_3)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  uint *puVar4;
  uint local_48;
  uint local_44;
  uint local_38;
  uint local_30 [8];
  
  local_44 = 0;
  for (local_48 = 0; local_48 < 4; local_48 = local_48 + 1) {
    lVar3 = (ulonglong)*(uint *)(param_2 + (ulonglong)local_48 * 4) +
            (ulonglong)*(uint *)(param_3 + (ulonglong)local_48 * 4) + (ulonglong)local_44;
    local_38 = (uint)lVar3;
    local_30[local_48] = local_38;
    local_44 = (uint)((ulonglong)lVar3 >> 0x20);
  }
  while (iVar2 = (int)local_30[3] >> 0x1f, -iVar2 != 0) {
    local_30[3] = local_30[3] & 0x7fffffff;
    lVar3 = (ulonglong)local_30[0] + (ulonglong)(uint)-iVar2;
    local_38 = (uint)lVar3;
    local_30[0] = local_38;
    local_48 = 1;
    for (local_44 = (uint)((ulonglong)lVar3 >> 0x20); (local_48 < 4 && (local_44 != 0));
        local_44 = (uint)((ulonglong)uVar1 + (ulonglong)local_44 >> 0x20)) {
      uVar1 = local_30[local_48];
      local_38 = (uint)((ulonglong)uVar1 + (ulonglong)local_44);
      local_30[local_48] = local_38;
      local_48 = local_48 + 1;
    }
  }
  iVar2 = FUN_1400016c0((int *)local_30);
  if (iVar2 != 0) {
    FUN_1400015e0(local_30);
  }
  puVar4 = local_30;
  for (lVar3 = 0x10; lVar3 != 0; lVar3 = lVar3 + -1) {
    *param_1 = (char)*puVar4;
    puVar4 = (uint *)((longlong)puVar4 + 1);
    param_1 = param_1 + 1;
  }
  return;
}

// ---- 0x1400018D0 FUN_1400018d0 (size=171) ----

void FUN_1400018d0(longlong param_1,int param_2,uint param_3,undefined4 *param_4)

{
  uint local_18;
  
  FUN_1400015e0(param_4);
  for (local_18 = 0; local_18 < param_3; local_18 = local_18 + 1) {
    param_4[local_18 >> 5] =
         param_4[local_18 >> 5] |
         (*(uint *)(param_1 + (ulonglong)(param_2 + local_18 >> 5) * 4) >>
          ((byte)(param_2 + local_18) & 0x1f) & 1) << ((byte)local_18 & 0x1f);
  }
  return;
}

// ---- 0x140001990 FUN_140001990 (size=533) ----

void FUN_140001990(undefined1 *param_1,longlong param_2,longlong param_3)

{
  uint uVar1;
  bool bVar2;
  longlong lVar3;
  undefined7 extraout_var;
  undefined1 *puVar4;
  uint local_b8;
  uint local_b4;
  uint local_b0;
  uint local_ac;
  ulonglong local_a8;
  uint local_a0;
  uint local_98;
  int local_90 [4];
  undefined1 local_80 [16];
  uint local_70 [8];
  undefined4 local_50 [4];
  undefined4 local_40 [4];
  undefined1 local_30 [32];
  
  for (local_b8 = 0; local_b8 < 8; local_b8 = local_b8 + 1) {
    local_70[local_b8] = 0;
  }
  for (local_b8 = 0; local_b8 < 4; local_b8 = local_b8 + 1) {
    local_ac = 0;
    for (local_b4 = 0; local_b4 < 4; local_b4 = local_b4 + 1) {
      lVar3 = (ulonglong)local_70[local_b8 + local_b4] +
              (ulonglong)*(uint *)(param_2 + (ulonglong)local_b8 * 4) *
              (ulonglong)*(uint *)(param_3 + (ulonglong)local_b4 * 4) + (ulonglong)local_ac;
      local_a0 = (uint)lVar3;
      local_70[local_b8 + local_b4] = local_a0;
      local_ac = (uint)((ulonglong)lVar3 >> 0x20);
    }
    local_a8 = (ulonglong)local_ac;
    for (local_b0 = local_b8 + 4; (local_a8 != 0 && (local_b0 < 8)); local_b0 = local_b0 + 1) {
      uVar1 = local_70[local_b0];
      local_98 = (uint)(uVar1 + local_a8);
      local_70[local_b0] = local_98;
      local_a8 = uVar1 + local_a8 >> 0x20;
    }
  }
  FUN_1400018d0((longlong)local_70,0,0x7f,local_40);
  FUN_1400018d0((longlong)local_70,0x7f,0x7f,local_50);
  FUN_1400018d0((longlong)local_70,0xfe,2,local_90);
  FUN_140001740(local_80,(longlong)local_40,(longlong)local_50);
  bVar2 = FUN_140001640(local_90);
  if ((int)CONCAT71(extraout_var,bVar2) == 0) {
    FUN_140001740(local_30,(longlong)local_80,(longlong)local_90);
    FUN_140001740(local_80,(longlong)local_30,(longlong)local_90);
  }
  puVar4 = local_80;
  for (lVar3 = 0x10; lVar3 != 0; lVar3 = lVar3 + -1) {
    *param_1 = *puVar4;
    puVar4 = puVar4 + 1;
    param_1 = param_1 + 1;
  }
  return;
}

// ---- 0x140001BB0 tohex (size=79) ----

/* Library Function - Single Match
    tohex
   
   Library: Visual Studio 2019 Release */

int tohex(int param_1)

{
  int iVar1;
  
  if ((param_1 < 0x30) || (0x39 < param_1)) {
    if ((param_1 < 0x61) || (0x66 < param_1)) {
      if ((param_1 < 0x41) || (0x46 < param_1)) {
        iVar1 = -1;
      }
      else {
        iVar1 = param_1 + -0x37;
      }
    }
    else {
      iVar1 = param_1 + -0x57;
    }
  }
  else {
    iVar1 = param_1 + -0x30;
  }
  return iVar1;
}

// ---- 0x140001C00 tohex (size=79) ----

/* Library Function - Single Match
    tohex
   
   Library: Visual Studio 2019 Release */

int tohex(int param_1)

{
  int iVar1;
  
  if ((param_1 < 0x30) || (0x39 < param_1)) {
    if ((param_1 < 0x61) || (0x66 < param_1)) {
      if ((param_1 < 0x41) || (0x46 < param_1)) {
        iVar1 = -1;
      }
      else {
        iVar1 = param_1 + -0x37;
      }
    }
    else {
      iVar1 = param_1 + -0x57;
    }
  }
  else {
    iVar1 = param_1 + -0x30;
  }
  return iVar1;
}

// ---- 0x140001C60 FUN_140001c60 (size=182) ----

undefined8 FUN_140001c60(char *param_1,ulonglong *param_2)

{
  int iVar1;
  size_t sVar2;
  undefined8 uVar3;
  ulonglong local_20;
  ulonglong local_10;
  
  sVar2 = strlen(param_1);
  local_10 = 0;
  if ((sVar2 == 0) || (0x10 < sVar2)) {
    uVar3 = 0;
  }
  else {
    for (local_20 = 0; local_20 < sVar2; local_20 = local_20 + 1) {
      iVar1 = tohex((uint)(byte)param_1[local_20]);
      if (iVar1 < 0) {
        return 0;
      }
      local_10 = local_10 << 4 | (longlong)iVar1;
    }
    *param_2 = local_10;
    uVar3 = 1;
  }
  return uVar3;
}

// ---- 0x140001D20 FUN_140001d20 (size=274) ----

void * FUN_140001d20(size_t *param_1)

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

// ---- 0x140001E40 FUN_140001e40 (size=83) ----

ulonglong FUN_140001e40(longlong param_1)

{
  undefined4 local_18;
  undefined8 local_10;
  
  local_10 = 0;
  for (local_18 = 7; -1 < local_18; local_18 = local_18 + -1) {
    local_10 = local_10 << 8 | (ulonglong)*(byte *)(param_1 + local_18);
  }
  return local_10;
}

// ---- 0x140001EA0 FUN_140001ea0 (size=81) ----

void FUN_140001ea0(longlong param_1,ulonglong param_2)

{
  undefined8 local_res10;
  undefined4 local_18;
  
  local_res10 = param_2;
  for (local_18 = 0; local_18 < 8; local_18 = local_18 + 1) {
    *(char *)(param_1 + local_18) = (char)local_res10;
    local_res10 = local_res10 >> 8;
  }
  return;
}

// ---- 0x140001F00 FUN_140001f00 (size=655) ----

undefined8 FUN_140001f00(int param_1,char *param_2)

{
  undefined1 uVar1;
  undefined8 uVar2;
  void *_Memory;
  ulonglong uVar3;
  ulonglong _Count;
  FILE *_File;
  ulonglong local_68;
  ulonglong local_60;
  size_t local_40;
  ulonglong local_38;
  void *local_30;
  ulonglong local_28;
  size_t local_20;
  ulonglong local_18;
  undefined1 local_10 [16];
  
  local_28 = 0;
  local_40 = 0;
  local_60 = 0;
  uVar2 = FUN_140001c60(param_2,&local_28);
  if ((int)uVar2 == 0) {
    puts(s_ERR_key_140007000);
    uVar2 = 2;
  }
  else {
    _Memory = FUN_140001d20(&local_40);
    if (_Memory == (void *)0x0) {
      puts(s_ERR_mem_140007008);
      uVar2 = 3;
    }
    else if ((param_1 == 0) || (local_40 % 8 == 0)) {
      uVar3 = (local_40 + 7) / 8;
      _Count = uVar3 << 3;
      local_20 = _Count;
      if (uVar3 == 0) {
        local_20 = 1;
      }
      local_30 = malloc(local_20);
      if (local_30 == (void *)0x0) {
        free(_Memory);
        puts(s_ERR_mem_140007018);
        uVar2 = 3;
      }
      else {
        for (; local_60 < _Count; local_60 = local_60 + 8) {
          for (local_68 = 0; local_68 < 8; local_68 = local_68 + 1) {
            if (local_60 + local_68 < local_40) {
              uVar1 = *(undefined1 *)((longlong)_Memory + local_60 + local_68);
            }
            else {
              uVar1 = 0;
            }
            local_10[local_68] = uVar1;
          }
          local_38 = FUN_140001e40((longlong)local_10);
          if (param_1 == 0) {
            local_18 = FUN_140001000(local_28,local_38);
          }
          else {
            local_18 = FUN_1400010b0(local_28,local_38);
          }
          local_38 = local_18;
          FUN_140001ea0((longlong)local_30 + local_60,local_18);
        }
        if (uVar3 != 0) {
          _File = (FILE *)__acrt_iob_func(1);
          fwrite(local_30,1,_Count,_File);
        }
        free(_Memory);
        free(local_30);
        uVar2 = 0;
      }
    }
    else {
      free(_Memory);
      puts(s_ERR_len_140007010);
      uVar2 = 3;
    }
  }
  return uVar2;
}

// ---- 0x1400021A0 FUN_1400021a0 (size=463) ----

undefined8 FUN_1400021a0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  undefined8 uVar3;
  undefined4 local_68 [4];
  undefined4 local_58 [4];
  undefined1 local_48 [16];
  char local_38 [56];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if ((param_1 == 3) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007020), iVar1 == 0)) {
    uVar3 = FUN_140001f00(0,*(char **)(param_2 + 0x10));
    return uVar3;
  }
  if ((param_1 == 3) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007024), iVar1 == 0)) {
    uVar3 = FUN_140001f00(1,*(char **)(param_2 + 0x10));
    return uVar3;
  }
  if ((param_1 != 4) || (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007028), iVar1 != 0)) {
    puts(s_ERR_usage_140007038);
    return 2;
  }
  uVar3 = FUN_140001230(*(char **)(param_2 + 0x10),local_58);
  if (((int)uVar3 != 0) &&
     (uVar3 = FUN_140001230(*(char **)(param_2 + 0x18),local_68), (int)uVar3 != 0)) {
    FUN_140001160((undefined1 *)local_58,(longlong)local_68,local_48);
    FUN_140001360((longlong)local_48,(longlong)local_38);
    puts(local_38);
    return 0;
  }
  puts(s_ERR_hex_140007030);
  return 2;
}

// ---- 0x140002370 FUN_140002370 (size=188) ----

undefined8 FUN_140002370(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_1400026a0();
  FUN_1400026e0();
  FUN_1400026c0();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_1400032c0();
  atexit(FUN_140003310);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140002f70();
  bVar1 = FUN_140003050();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140002f10);
  }
  FUN_140002fc0();
  FUN_140002fd0();
  uVar5 = FUN_140002f60();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_140002fb0();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_140003130();
  iVar3 = FUN_140003120();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140002430 FUN_140002430 (size=16) ----

undefined8 FUN_140002430(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002440 FUN_140002440 (size=27) ----

void FUN_140002440(void)

{
  ulonglong uVar1;
  
  FUN_1400031f0();
  uVar1 = FUN_140002f50();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002460 __scrt_common_main (size=19) ----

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

// ---- 0x140002480 __scrt_common_main_seh (size=366) ----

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
  if (DAT_1400070e0 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_1400070e0 == 0) {
    DAT_1400070e0 = 1;
    iVar2 = _initterm_e(&DAT_1400051f8,&DAT_140005210);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_1400051e0);
    DAT_1400070e0 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_140003080();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_140003090();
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

// ---- 0x140002630 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140002f20();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140002650 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140002660 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  longlong lVar1;
  longlong *plVar2;
  int *piVar3;
  undefined8 uVar4;
  
  _get_initial_narrow_environment();
  plVar2 = (longlong *)__p___argv();
  lVar1 = *plVar2;
  piVar3 = (int *)__p___argc();
  uVar4 = FUN_1400021a0(*piVar3,lVar1);
  return (int)uVar4;
}

// ---- 0x1400026A0 FUN_1400026a0 (size=20) ----

void FUN_1400026a0(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x1400026C0 FUN_1400026c0 (size=29) ----

void FUN_1400026c0(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140002f30();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x1400026E0 FUN_1400026e0 (size=22) ----

void FUN_1400026e0(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002f40();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140002700 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140002720 find_pe_section (size=198) ----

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

// ---- 0x1400027F0 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x140002880 FUN_140002880 (size=10) ----

void ** FUN_140002880(void)

{
  return &ExceptionList;
}

// ---- 0x140002890 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_140002880();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_1400070e8 != (void *)0x0) {
        pvVar5 = DAT_1400070e8;
        pvVar1 = DAT_1400070e8;
      }
      DAT_1400070e8 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x140002900 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_1400037a0();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140002930 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140002950 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140003fb0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003fb0();
    if (cVar1 == '\0') {
      FUN_140003fc0();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002980 FUN_140002980 (size=21) ----

undefined1 FUN_140002980(void)

{
  FUN_140003fc0();
  FUN_140003fc0();
  return 1;
}

// ---- 0x1400029A0 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x140002A10 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_140003ff0();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400070f8);
  }
  return;
}

// ---- 0x140002A40 FUN_140002a40 (size=22) ----

void FUN_140002a40(void)

{
  FUN_140003fe0();
  FUN_140003fe0();
  return;
}

// ---- 0x140002A60 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_1400070f0 = 1;
  }
  FUN_1400037a0();
  cVar1 = FUN_140003fa0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003fa0();
    if (cVar1 == '\0') {
      FUN_140003fd0();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002AB0 __scrt_initialize_onexit_tables (size=261) ----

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
  undefined8 *puVar6;
  undefined1 *puVar7;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  if (DAT_1400070f1 != '\0') {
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
    puVar6 = &DAT_1400070f8;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = (undefined8 *)((longlong)puVar6 + 1);
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_140007110;
    puVar5 = &local_38;
    puVar7 = &DAT_140007110;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar7 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar7 = puVar7 + 1;
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400070f8);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined1 *)_initialize_onexit_table(&DAT_140007110);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400070f1 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140002BC0 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140002C50 __scrt_release_startup_lock (size=47) ----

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
  uVar1 = DAT_1400070e8;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_1400070e8 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140002C80 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400070f0 == '\0') || (param_2 == '\0')) {
    FUN_140003fd0();
    FUN_140003fd0();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140002CC0 _onexit (size=123) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Debug */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t local_28;
  _onexit_t local_20;
  
  local_20 = _Func;
  if (DAT_1400070f8 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400070f8,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140002D40 at_quick_exit (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (_DAT_140007110 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_140007110,param_1);
  }
  return;
}

// ---- 0x140002D90 atexit (size=51) ----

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

// ---- 0x140002DD0 __get_entropy (size=190) ----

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

// ---- 0x140002E90 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_140007080 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_140007080 = local_18;
    _DAT_1400070c0 = ~local_18;
  }
  else {
    _DAT_1400070c0 = ~DAT_140007080;
  }
  return;
}

// ---- 0x140002F10 FUN_140002f10 (size=8) ----

undefined8 FUN_140002f10(void)

{
  return 0;
}

// ---- 0x140002F20 FUN_140002f20 (size=6) ----

undefined8 FUN_140002f20(void)

{
  return 1;
}

// ---- 0x140002F30 FUN_140002f30 (size=3) ----

undefined8 FUN_140002f30(void)

{
  return 0;
}

// ---- 0x140002F40 FUN_140002f40 (size=6) ----

undefined8 FUN_140002f40(void)

{
  return 0x4000;
}

// ---- 0x140002F50 FUN_140002f50 (size=3) ----

undefined8 FUN_140002f50(void)

{
  return 0;
}

// ---- 0x140002F60 FUN_140002f60 (size=3) ----

undefined8 FUN_140002f60(void)

{
  return 0;
}

// ---- 0x140002F70 FUN_140002f70 (size=23) ----

void FUN_140002f70(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140007130);
  return;
}

// ---- 0x140002F90 FUN_140002f90 (size=22) ----

void FUN_140002f90(void)

{
  __std_type_info_destroy_list(&DAT_140007130);
  return;
}

// ---- 0x140002FB0 FUN_140002fb0 (size=3) ----

undefined1 FUN_140002fb0(void)

{
  return 1;
}

// ---- 0x140002FC0 FUN_140002fc0 (size=3) ----

void FUN_140002fc0(void)

{
  return;
}

// ---- 0x140002FD0 FUN_140002fd0 (size=3) ----

void FUN_140002fd0(void)

{
  return;
}

// ---- 0x140002FE0 FUN_140002fe0 (size=8) ----

undefined * FUN_140002fe0(void)

{
  return &DAT_140007140;
}

// ---- 0x140002FF0 FUN_140002ff0 (size=8) ----

undefined * FUN_140002ff0(void)

{
  return &DAT_140007148;
}

// ---- 0x140003000 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002fe0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002ff0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140003050 FUN_140003050 (size=37) ----

bool FUN_140003050(void)

{
  return DAT_140007048 == 0;
}

// ---- 0x140003080 FUN_140003080 (size=8) ----

undefined * FUN_140003080(void)

{
  return &DAT_140007170;
}

// ---- 0x140003090 FUN_140003090 (size=8) ----

undefined * FUN_140003090(void)

{
  return &DAT_140007168;
}

// ---- 0x1400030B0 __scrt_fastfail (size=13) ----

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

// ---- 0x1400030C0 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x140003120 FUN_140003120 (size=14) ----

void FUN_140003120(void)

{
  FUN_140003210();
  return;
}

// ---- 0x140003130 FUN_140003130 (size=3) ----

undefined8 FUN_140003130(void)

{
  return 0;
}

// ---- 0x140003140 __scrt_is_managed_app (size=166) ----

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

// ---- 0x1400031F0 FUN_1400031f0 (size=23) ----

void FUN_1400031f0(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x140003210 FUN_140003210 (size=3) ----

undefined8 FUN_140003210(void)

{
  return 0;
}

// ---- 0x140003220 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x1400032C0 FUN_1400032c0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x0001400032e0) */
/* WARNING: Removing unreachable block (ram,0x0001400032e8) */
/* WARNING: Removing unreachable block (ram,0x0001400032ee) */

void FUN_1400032c0(void)

{
  return;
}

// ---- 0x140003310 FUN_140003310 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003330) */
/* WARNING: Removing unreachable block (ram,0x000140003338) */
/* WARNING: Removing unreachable block (ram,0x00014000333e) */

void FUN_140003310(void)

{
  return;
}

// ---- 0x140003360 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003370 FUN_140003370 (size=30) ----

undefined8 FUN_140003370(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x140003390 FUN_140003390 (size=24) ----

void FUN_140003390(undefined8 *param_1)

{
  FUN_140003370(param_1);
  return;
}

// ---- 0x1400033B0 FUN_1400033b0 (size=29) ----

void FUN_1400033b0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003500(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x1400033D0 FUN_1400033d0 (size=35) ----

void FUN_1400033d0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003500(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003400 FUN_140003400 (size=6) ----

void FUN_140003400(void)

{
  return;
}

// ---- 0x140003410 FUN_140003410 (size=39) ----

void FUN_140003410(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003500(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003440(param_1);
  }
  return;
}

// ---- 0x140003440 FUN_140003440 (size=49) ----

void FUN_140003440(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003390((undefined8 *)&DAT_1400051d0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003480 FUN_140003480 (size=39) ----

void FUN_140003480(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003500(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_1400034b0(param_1);
  }
  return;
}

// ---- 0x1400034B0 FUN_1400034b0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400034b0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003390(&DAT_140007158);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003500 FUN_140003500 (size=107) ----

bool FUN_140003500(undefined *param_1)

{
  return param_1 == &DAT_140005500;
}

// ---- 0x140003570 FUN_140003570 (size=37) ----

undefined8 FUN_140003570(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140007158;
  LOCK();
  DAT_140007158 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x1400035A0 FUN_1400035a0 (size=63) ----

void FUN_1400035a0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_1400036e0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003500(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x1400035E0 FUN_1400035e0 (size=69) ----

void FUN_1400035e0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_1400036e0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003500(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140003640 FUN_140003640 (size=73) ----

void FUN_140003640(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_1400036e0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003500(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003440(param_1);
    }
  }
  return;
}

// ---- 0x140003690 FUN_140003690 (size=73) ----

void FUN_140003690(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_1400036e0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003500(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_1400034b0(param_1);
    }
  }
  return;
}

// ---- 0x1400036E0 FUN_1400036e0 (size=105) ----

bool FUN_1400036e0(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005500 + param_2));
}

// ---- 0x140003750 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003390(&PTR__guard_check_icall_1400051a8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x1400037A0 FUN_1400037a0 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x000140003a3a) */
/* WARNING: Removing unreachable block (ram,0x000140003a05) */
/* WARNING: Removing unreachable block (ram,0x000140003997) */
/* WARNING: Removing unreachable block (ram,0x00014000389c) */
/* WARNING: Removing unreachable block (ram,0x0001400037b9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400037a0(void)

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
  
  local_18 = DAT_140007080 ^ (ulonglong)local_68;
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
    _DAT_140007058 = 0x8000;
    _DAT_140007060 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140007160 = DAT_140007160 | 1;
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
      DAT_140007160 = DAT_140007160 | 2;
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
  _DAT_140007050 = 1;
  DAT_140007054 = 2;
  uVar4 = DAT_140007068 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140007050 = 2;
    DAT_140007054 = 6;
    uVar4 = DAT_140007068 & 0xffffffffffffffee;
  }
  DAT_140007068 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140007050 = 3;
      uVar3 = DAT_140007054 | 8;
      uVar4 = DAT_140007068;
      if ((local_60 & 0x20) != 0) {
        _DAT_140007050 = 5;
        uVar3 = DAT_140007054 | 0x28;
        uVar4 = DAT_140007068 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140007050 = 6;
          uVar3 = DAT_140007054 | 0x68;
          uVar4 = DAT_140007068 & 0xffffffffffffffd9;
        }
      }
      DAT_140007068 = uVar4;
      DAT_140007054 = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_140007068 = DAT_140007068 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140007164 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_140007068 = DAT_140007068 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_140007068 = DAT_140007068 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_140007068 = DAT_140007068 & 0xffffffffffffff7f;
    }
  }
  FUN_140003e10(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140003C90 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_1400070d0 != 0;
}

// ---- 0x140003CC0 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003D00 __GSHandlerCheckCommon (size=249) ----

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
  FUN_140003e10(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140003E10 FUN_140003e10 (size=43) ----

void FUN_140003e10(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_140007080) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140003FA0 FUN_140003fa0 (size=3) ----

undefined1 FUN_140003fa0(void)

{
  return 1;
}

// ---- 0x140003FB0 FUN_140003fb0 (size=3) ----

undefined1 FUN_140003fb0(void)

{
  return 1;
}

// ---- 0x140003FC0 FUN_140003fc0 (size=3) ----

undefined1 FUN_140003fc0(void)

{
  return 1;
}

// ---- 0x140003FD0 FUN_140003fd0 (size=7) ----

undefined1 FUN_140003fd0(void)

{
  return 1;
}

// ---- 0x140003FE0 FUN_140003fe0 (size=7) ----

undefined1 FUN_140003fe0(void)

{
  return 1;
}

// ---- 0x140003FF0 FUN_140003ff0 (size=3) ----

undefined8 FUN_140003ff0(void)

{
  return 0;
}

// ---- 0x140004010 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140004010. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140004040 FUN_140004040 (size=47) ----

void FUN_140004040(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x140004070 FUN_140004070 (size=60) ----

undefined4 FUN_140004070(undefined8 param_1,longlong param_2)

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
