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

- Program: `p01_wire`
- Variant: `B0`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p01_wire / B0

## File
- binary: `p01_wire.exe`
- sha256: `975f617410ba7f62c2554258bfa9a0e3ad661ae06d5b846c874e99c14cf72f01`
- size: 20480 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x26A0 (VA 0x1400026A0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x304D | 0x3200 | 5.464 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x116E | 0x1200 | 3.996 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x240 | 0x200 | 2.949 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x3B4 | 0x400 | 3.852 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x2C | 0x200 | 0.668 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (5): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (39): `__acrt_iob_func`, `_fileno`, `fread`, `fwrite`, `putchar`, `puts`, `__stdio_common_vfprintf`, `free`, `malloc`, `realloc`, `strtoul`, `strcmp`, `_setmode`, `_seh_filter_exe`, `_set_app_type`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140007140)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

138 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005038 | .rdata | ascii | `.^` |
| 0x140005048 | .rdata | ascii | `Z^` |
| 0x140005050 | .rdata | ascii | `r^` |
| 0x140005068 | .rdata | ascii | `P^` |
| 0x1400050B0 | .rdata | ascii | `2_` |
| 0x1400050B8 | .rdata | ascii | `:_` |
| 0x1400050C0 | .rdata | ascii | `D_` |
| 0x1400050C8 | .rdata | ascii | `N_` |
| 0x1400050D0 | .rdata | ascii | `X_` |
| 0x1400050D8 | .rdata | ascii | `b_` |
| 0x1400050E0 | .rdata | ascii | `n_` |
| 0x140005128 | .rdata | ascii | `$\`` |
| 0x140005130 | .rdata | ascii | `,\`` |
| 0x140005138 | .rdata | ascii | `:\`` |
| 0x140005140 | .rdata | ascii | `H\`` |
| 0x140005148 | .rdata | ascii | `V\`` |
| 0x140005150 | .rdata | ascii | `\`\`` |
| 0x140005158 | .rdata | ascii | `j\`` |
| 0x140005198 | .rdata | ascii | `0a` |
| 0x1400051A0 | .rdata | ascii | `>a` |
| 0x1400051A8 | .rdata | ascii | `Ta` |
| 0x1400051E8 | .rdata | ascii | `6>` |
| 0x1400052A8 | .rdata | ascii | `@q` |
| 0x140005510 | .rdata | ascii | `HU` |
| 0x140005518 | .rdata | ascii | ` (` |
| 0x14000551C | .rdata | ascii | `g(` |
| 0x14000552C | .rdata | ascii | `@7` |
| 0x140005530 | .rdata | ascii | `o:` |
| 0x14000553C | .rdata | ascii | `b;` |
| 0x140005558 | .rdata | ascii | `@?` |
| 0x140005968 | .rdata | ascii | `<>` |
| 0x140005970 | .rdata | ascii | `E$` |
| 0x1400059B8 | .rdata | ascii | `<>` |
| 0x140005B47 | .rdata | ascii | `0P<` |
| 0x140005B88 | .rdata | ascii | `B^` |
| 0x140005BA0 | .rdata | ascii | `HP` |
| 0x140005BA4 | .rdata | ascii | `H\\` |
| 0x140005BB0 | .rdata | ascii | `\`a` |
| 0x140005BB4 | .rdata | ascii | `xP` |
| 0x140005C08 | .rdata | ascii | `.^` |
| 0x140005C18 | .rdata | ascii | `Z^` |
| 0x140005C20 | .rdata | ascii | `r^` |
| 0x140005C38 | .rdata | ascii | `P^` |
| 0x140005C80 | .rdata | ascii | `2_` |
| 0x140005C88 | .rdata | ascii | `:_` |
| 0x140005C90 | .rdata | ascii | `D_` |
| 0x140005C98 | .rdata | ascii | `N_` |
| 0x140005CA0 | .rdata | ascii | `X_` |
| 0x140005CA8 | .rdata | ascii | `b_` |
| 0x140005CB0 | .rdata | ascii | `n_` |
| 0x140005CF8 | .rdata | ascii | `$\`` |
| 0x140005D00 | .rdata | ascii | `,\`` |
| 0x140005D08 | .rdata | ascii | `:\`` |
| 0x140005D10 | .rdata | ascii | `H\`` |
| 0x140005D18 | .rdata | ascii | `V\`` |
| 0x140005D20 | .rdata | ascii | `\`\`` |
| 0x140005D28 | .rdata | ascii | `j\`` |
| 0x140005D68 | .rdata | ascii | `0a` |
| 0x140005D70 | .rdata | ascii | `>a` |
| 0x140005D78 | .rdata | ascii | `Ta` |
| 0x140005D8A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005DA4 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005DBA | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005DD0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140005DEA | .rdata | ascii | `InitializeSListHead` |
| 0x140005E00 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005E1E | .rdata | ascii | `GetStartupInfoW` |
| 0x140005E30 | .rdata | ascii | `GetModuleHandleW` |
| 0x140005E42 | .rdata | ascii | `KERNEL32.dll` |
| 0x140005E52 | .rdata | ascii | `memcpy` |
| 0x140005E5C | .rdata | ascii | `__C_specific_handler` |
| 0x140005E74 | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005E94 | .rdata | ascii | `__current_exception` |
| 0x140005EAA | .rdata | ascii | `__current_exception_context` |
| 0x140005EC6 | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140005ED6 | .rdata | utf16 | `l5` |
| 0x140005EDA | .rdata | ascii | `__acrt_iob_func` |
| 0x140005EEC | .rdata | ascii | `_fileno` |
| 0x140005EF6 | .rdata | ascii | `fread` |
| 0x140005EFE | .rdata | ascii | `fwrite` |
| 0x140005F08 | .rdata | ascii | `putchar` |
| 0x140005F12 | .rdata | ascii | `puts` |
| 0x140005F1A | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140005F34 | .rdata | ascii | `free` |
| 0x140005F3C | .rdata | ascii | `malloc` |
| 0x140005F46 | .rdata | ascii | `realloc` |
| 0x140005F50 | .rdata | ascii | `strtoul` |
| 0x140005F5A | .rdata | ascii | `strcmp` |
| 0x140005F64 | .rdata | ascii | `_setmode` |
| 0x140005F70 | .rdata | ascii | `_seh_filter_exe` |
| 0x140005F82 | .rdata | ascii | `_set_app_type` |
| 0x140005F8E | .rdata | utf16 | `e[` |
| 0x140005F92 | .rdata | ascii | `__setusermatherr` |
| 0x140005FA6 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140005FC0 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140005FE2 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140006004 | .rdata | ascii | `_initterm` |
| 0x140006010 | .rdata | ascii | `_initterm_e` |
| 0x14000601E | .rdata | ascii | `exit` |
| 0x140006026 | .rdata | ascii | `_exit` |
| 0x14000602E | .rdata | ascii | `_set_fmode` |
| 0x14000603C | .rdata | ascii | `__p___argc` |
| 0x14000604A | .rdata | ascii | `__p___argv` |
| 0x140006058 | .rdata | ascii | `_cexit` |
| 0x140006062 | .rdata | ascii | `_c_exit` |
| 0x14000606C | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x14000609A | .rdata | ascii | `_configthreadlocale` |
| 0x1400060B0 | .rdata | ascii | `_set_new_mode` |
| 0x1400060BC | .rdata | utf16 | `eM` |
| 0x1400060C0 | .rdata | ascii | `__p__commode` |
| 0x1400060D0 | .rdata | ascii | `_seh_filter_dll` |
| 0x1400060E2 | .rdata | ascii | `_initialize_onexit_table` |
| 0x1400060FE | .rdata | ascii | `_register_onexit_function` |
| 0x14000611A | .rdata | ascii | `_execute_onexit_table` |
| 0x140006132 | .rdata | ascii | `_crt_atexit` |
| 0x140006140 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x140006156 | .rdata | ascii | `terminate` |
| 0x140006160 | .rdata | ascii | `ucrtbased.dll` |
| 0x140007000 | .data | ascii | `ERR mem` |
| 0x140007008 | .data | ascii | `ERR line %lu` |
| 0x140007018 | .data | ascii | `ERR line %lu` |
| 0x140007028 | .data | ascii | `ERR line %lu` |
| 0x140007038 | .data | ascii | `ERR line %lu` |
| 0x140007048 | .data | ascii | `ERR line %lu` |
| 0x140007058 | .data | ascii | `ERR line %lu` |
| 0x140007068 | .data | ascii | `ERR line %lu` |
| 0x140007078 | .data | ascii | `ERR mem` |
| 0x140007080 | .data | ascii | `ERR hdr` |
| 0x140007088 | .data | ascii | `ERR type` |
| 0x140007098 | .data | ascii | `ERR trunc` |
| 0x1400070A8 | .data | ascii | `ERR crc` |
| 0x1400070B0 | .data | ascii | `ERR len` |
| 0x1400070B8 | .data | ascii | `type=%u flags=%u len=%zu data=` |
| 0x1400070D8 | .data | ascii | `%02x` |
| 0x1400070E0 | .data | ascii | `enc` |
| 0x1400070E4 | .data | ascii | `dec` |
| 0x1400070E8 | .data | ascii | `ERR usage` |
| 0x140007181 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  885d0000 00000000 a25d0000 00000000
140005010  b85d0000 00000000 ce5d0000 00000000
140005020  e85d0000 00000000 fe5d0000 00000000
140005030  1c5e0000 00000000 2e5e0000 00000000
140005040  00000000 00000000 5a5e0000 00000000
140005050  725e0000 00000000 925e0000 00000000
140005060  a85e0000 00000000 505e0000 00000000
140005070  00000000 00000000 d85e0000 00000000
140005080  ea5e0000 00000000 f45e0000 00000000
140005090  fc5e0000 00000000 065f0000 00000000
1400050A0  105f0000 00000000 185f0000 00000000
1400050B0  325f0000 00000000 3a5f0000 00000000
1400050C0  445f0000 00000000 4e5f0000 00000000
1400050D0  585f0000 00000000 625f0000 00000000
1400050E0  6e5f0000 00000000 805f0000 00000000
1400050F0  905f0000 00000000 a45f0000 00000000
140005100  be5f0000 00000000 e05f0000 00000000
140005110  02600000 00000000 0e600000 00000000
140005120  1c600000 00000000 24600000 00000000
140005130  2c600000 00000000 3a600000 00000000
140005140  48600000 00000000 56600000 00000000
140005150  60600000 00000000 6a600000 00000000
140005160  98600000 00000000 ae600000 00000000
140005170  be600000 00000000 ce600000 00000000
140005180  e0600000 00000000 fc600000 00000000
140005190  18610000 00000000 30610000 00000000
1400051A0  3e610000 00000000 54610000 00000000
1400051B0  00000000 00000000 f0320040 01000000
1400051C0  f0320040 01000000 b03f0040 01000000
1400051D0  d03f0040 01000000 d03f0040 01000000
1400051E0  00000000 00000000 363e0040 01000000
1400051F0  00000000 00000000 e0230040 01000000
140005200  00000000 00000000 00000000 00000000
140005210  10230040 01000000 d0230040 01000000
140005220  00000000 00000000 00000000 00000000
140005230  00000000 00000000 00000000 00000000
140005240  00000000 00000000 00000000 00000000
140005250  40010000 00000000 00000000 00000000
140005260  00000000 00000000 00000000 00000000
140005270  00000000 00000000 00000000 00000000
140005280  00000000 00000000 00000000 00000000
140005290  00000000 00000000 00000000 00000000
1400052A0  00000000 00000000 40710040 01000000
1400052B0  00000000 00000000 00000000 00000000
1400052C0  b8510040 01000000 c8510040 01000000
1400052D0  00000000 00000000 00000000 00000000
1400052E0  00010000 00000000 00000000 00000000
1400052F0  00000000 00000000 00000000 00000000
140005300  00000000 00000000 00000000 00000000
140005310  00000000 00000000 00000000 00000000
140005320  00000000 00000000 00000000 00000000
140005330  00000000 00000000 00000000 00000000
140005340  00000000 00000000 00000000 00000000
140005350  00550040 01000000 00000000 00000000
140005360  00000000 00000000 c0510040 01000000
140005370  d0510040 01000000 d8510040 01000000
140005380  e0510040 01000000 e8510040 01000000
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
140005510  48550000 20000000 20280000 67280000
140005520  172c0000 0e330000 15350000 40370000
140005530  6f3a0000 853a0000 f73a0000 623b0000
140005540  e23b0000 0a3c0000 00100000 902d0000
140005550  c03d0000 46000000 403f0000 60000000
140005560  e03f0000 6d000000 00000000 00000000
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
1400058C0  01160100 16820000 01180100 18e20000
1400058D0  010e0100 0e220000 010e0100 0e220000
1400058E0  01130100 13420000 01180100 18620000
1400058F0  01180100 18620000 01090100 09a20000
140005900  01070200 07012700 01070200 07011300
140005910  010d0100 0d420000 01040100 04420000
140005920  01040100 04420000 01040100 04420000
140005930  01040100 04420000 01040100 04620000
140005940  01040100 04820000 01040100 04420000
140005950  01040100 04420000 01040100 04420000
140005960  09040100 04c20000 3c3e0000 01000000
140005970  45240000 8a250000 e03f0000 8a250000
140005980  01060200 06320250 01040100 04420000
140005990  01090100 09420000 01090100 09620000
1400059A0  01090100 09820000 01090100 09620000
1400059B0  09090100 09a20000 3c3e0000 01000000
1400059C0  7f2b0000 e22b0000 10400000 e22b0000
1400059D0  01060200 06320250 01040100 04820000
1400059E0  01080100 08420000 01080100 08420000
1400059F0  010c0100 0c420000 010a0300 0ac20670
140005A00  05600000 01170100 17620000 01040100
140005A10  04420000 01040100 04420000 01040100
140005A20  04420000 01040100 04420000 01040100
140005A30  04420000 01040100 04420000 01090100
140005A40  09420000 010e0100 0e620000 01040100
140005A50  04620000 01060200 06720270 01040100
140005A60  04420000 01040100 04420000 01040100
140005A70  04620000 01040100 04220000 01090300
140005A80  09011400 02700000 01040100 04620000
140005A90  01040100 04420000 01040100 04420000
140005AA0  01090100 09620000 010a0400 0a340600
140005AB0  0a320670 010a0400 0a340600 0a320670
140005AC0  01090100 09220000 01090100 09420000
140005AD0  01090100 09220000 01040100 04620000
140005AE0  01090100 09420000 01090100 09620000
140005AF0  01090100 09620000 01090100 09420000
140005B00  01090100 09420000 01090100 09420000
140005B10  01090100 09420000 01130100 13420000
140005B20  01130100 13420000 01130100 13420000
140005B30  01130100 13420000 01130100 13420000
140005B40  19150200 06b20230 503c0000 50000000
140005B50  01040100 04220000 01000000 00000000
140005B60  01000000 01130100 13a20000 01180100
140005B70  18420000 00000000 01000000 d05b0000
140005B80  00000000 00000000 425e0000 00500000
140005B90  185c0000 00000000 00000000 c65e0000
140005BA0  48500000 485c0000 00000000 00000000
140005BB0  60610000 78500000 00000000 00000000
140005BC0  00000000 00000000 00000000 00000000
140005BD0  885d0000 00000000 a25d0000 00000000
140005BE0  b85d0000 00000000 ce5d0000 00000000
140005BF0  e85d0000 00000000 fe5d0000 00000000
140005C00  1c5e0000 00000000 2e5e0000 00000000
140005C10  00000000 00000000 5a5e0000 00000000
140005C20  725e0000 00000000 925e0000 00000000
140005C30  a85e0000 00000000 505e0000 00000000
140005C40  00000000 00000000 d85e0000 00000000
140005C50  ea5e0000 00000000 f45e0000 00000000
140005C60  fc5e0000 00000000 065f0000 00000000
140005C70  105f0000 00000000 185f0000 00000000
140005C80  325f0000 00000000 3a5f0000 00000000
140005C90  445f0000 00000000 4e5f0000 00000000
140005CA0  585f0000 00000000 625f0000 00000000
140005CB0  6e5f0000 00000000 805f0000 00000000
140005CC0  905f0000 00000000 a45f0000 00000000
140005CD0  be5f0000 00000000 e05f0000 00000000
140005CE0  02600000 00000000 0e600000 00000000
140005CF0  1c600000 00000000 24600000 00000000
140005D00  2c600000 00000000 3a600000 00000000
140005D10  48600000 00000000 56600000 00000000
140005D20  60600000 00000000 6a600000 00000000
140005D30  98600000 00000000 ae600000 00000000
140005D40  be600000 00000000 ce600000 00000000
140005D50  e0600000 00000000 fc600000 00000000
140005D60  18610000 00000000 30610000 00000000
140005D70  3e610000 00000000 54610000 00000000
140005D80  00000000 00000000 80045175 65727950
140005D90  6572666f 726d616e 6365436f 756e7465
140005DA0  72004102 47657443 75727265 6e745072
140005DB0  6f636573 73496400 45024765 74437572
140005DC0  72656e74 54687265 61644964 00001903
140005DD0  47657453 79737465 6d54696d 65417346
140005DE0  696c6554 696d6500 9903496e 69746961
140005DF0  6c697a65 534c6973 74486561 6400b705
140005E00  53657455 6e68616e 646c6564 45786365
140005E10  7074696f 6e46696c 74657200 00034765
140005E20  74537461 72747570 496e666f 5700a402
140005E30  4765744d 6f64756c 6548616e 646c6557
140005E40  00004b45 524e454c 33322e64 6c6c0000
140005E50  3c006d65 6d637079 00000800 5f5f435f
140005E60  73706563 69666963 5f68616e 646c6572
140005E70  00002500 5f5f7374 645f7479 70655f69
140005E80  6e666f5f 64657374 726f795f 6c697374
140005E90  00001b00 5f5f6375 7272656e 745f6578
140005EA0  63657074 696f6e00 1c005f5f 63757272
140005EB0  656e745f 65786365 7074696f 6e5f636f
140005EC0  6e746578 74005643 52554e54 494d4531
140005ED0  3430442e 646c6c00 35005f5f 61637274
140005EE0  5f696f62 5f66756e 63000501 5f66696c
140005EF0  656e6f00 82046672 65616400 8b046677
140005F00  72697465 0000fb04 70757463 68617200
140005F10  fc047075 74730000 5c005f5f 73746469
140005F20  6f5f636f 6d6d6f6e 5f766670 72696e74
140005F30  66008404 66726565 0000d804 6d616c6c
140005F40  6f630000 05057265 616c6c6f 63004205
140005F50  73747274 6f756c00 29057374 72636d70
140005F60  0000d402 5f736574 6d6f6465 0000c302
140005F70  5f736568 5f66696c 7465725f 65786500
140005F80  c6025f73 65745f61 70705f74 79706500
140005F90  5b005f5f 73657475 7365726d 61746865
140005FA0  72720000 b6005f63 6f6e6669 67757265
140005FB0  5f6e6172 726f775f 61726776 00007101
140005FC0  5f696e69 7469616c 697a655f 6e617272
140005FD0  6f775f65 6e766972 6f6e6d65 6e740000
140005FE0  3d015f67 65745f69 6e697469 616c5f6e
140005FF0  6172726f 775f656e 7669726f 6e6d656e
140006000  74007401 5f696e69 74746572 6d007501
140006010  5f696e69 74746572 6d5f6500 50046578
140006020  69740000 ea005f65 78697400 cb025f73
140006030  65745f66 6d6f6465 00004900 5f5f705f
140006040  5f5f6172 67630000 4a005f5f 705f5f5f
140006050  61726776 0000a400 5f636578 69740000
140006060  9f005f63 5f657869 7400b602 5f726567
140006070  69737465 725f7468 72656164 5f6c6f63
140006080  616c5f65 78655f61 74657869 745f6361
140006090  6c6c6261 636b0000 b5005f63 6f6e6669
1400060A0  67746872 6561646c 6f63616c 6500ce02
1400060B0  5f736574 5f6e6577 5f6d6f64 65004d00
1400060C0  5f5f705f 5f636f6d 6d6f6465 0000c202
1400060D0  5f736568 5f66696c 7465725f 646c6c00
1400060E0  72015f69 6e697469 616c697a 655f6f6e
1400060F0  65786974 5f746162 6c650000 b5025f72
140006100  65676973 7465725f 6f6e6578 69745f66
140006110  756e6374 696f6e00 e5005f65 78656375
140006120  74655f6f 6e657869 745f7461 626c6500
140006130  c2005f63 72745f61 74657869 7400c100
140006140  5f637274 5f61745f 71756963 6b5f6578
140006150  69740000 4b057465 726d696e 61746500
140006160  7563 72746261 7365642e 646c6c00
~~~

.data
~~~
140007000  45525220 6d656d00 45525220 6c696e65
140007010  20256c75 0a000000 45525220 6c696e65
140007020  20256c75 0a000000 45525220 6c696e65
140007030  20256c75 0a000000 45525220 6c696e65
140007040  20256c75 0a000000 45525220 6c696e65
140007050  20256c75 0a000000 45525220 6c696e65
140007060  20256c75 0a000000 45525220 6c696e65
140007070  20256c75 0a000000 45525220 6d656d00
140007080  45525220 68647200 45525220 74797065
140007090  00000000 00000000 45525220 7472756e
1400070A0  63000000 00000000 45525220 63726300
1400070B0  45525220 6c656e00 74797065 3d257520
1400070C0  666c6167 733d2575 206c656e 3d257a75
1400070D0  20646174 613d0000 25303278 00000000
1400070E0  656e6300 64656300 45525220 75736167
1400070F0  65000000 ffffffff 01000000 00000000
140007100  01000000 02000000 00000800 00000000
140007110  00000002 00000000 ffffffff ffffffff
140007120  00000000 00000000 00000000 00000000
140007130  00000000 00000000 00000000 00000000
140007140  32a2df2d 992b0000 00000000 00000000
140007150  00000000 00000000 00000000 00000000
140007160  00000000 00000000 00000000 00000000
140007170  00000000 00000000 00000000 00000000
140007180  cd5d20d2 66d4ffff 00000000 00000000
140007190  01000000 00000000 00000000 00000000
1400071A0  00000000 00000000 00000000 00000000
1400071B0  00000000 00000000 00000000 00000000
1400071C0  00000000 00000000 00000000 00000000
1400071D0  00000000 00000000 00000000 00000000
1400071E0  00000000 00000000 00000000 00000000
1400071F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140005388 -> 1400051E8 "6>"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001A70  mov qword ptr [rsp+rcx*8+00000000000000C8h],rax
140001A78  mov rax,qword ptr [rsp+38h]
140001A7D  inc rax
140001A80  mov qword ptr [rsp+38h],rax
140001A85  jmp 0000000140001A37
140001A87  mov rax,qword ptr [rsp+58h]
140001A8C  inc rax
140001A8F  mov qword ptr [rsp+58h],rax
140001A94  jmp 00000001400019A9
140001A99  cmp qword ptr [rsp+58h],4
140001A9F  je 0000000140001ABE
140001AA1  mov edx,dword ptr [rsp+50h]
140001AA5  lea rcx,[0000000140007008h]
140001AAC  call 00000001400022B0

140001B09  mov dword ptr [rsp+70h],eax
140001B0D  mov rax,qword ptr [rsp+0000000000000088h]
140001B15  movsx eax,byte ptr [rax]
140001B18  test eax,eax
140001B1A  jne 0000000140001B37
140001B1C  mov eax,8
140001B21  imul rax,rax,0
140001B25  cmp qword ptr [rsp+rax+00000000000000C8h],0
140001B2E  je 0000000140001B37
140001B30  cmp dword ptr [rsp+70h],5
140001B35  jbe 0000000140001B54
140001B37  mov edx,dword ptr [rsp+50h]
140001B3B  lea rcx,[0000000140007018h]
140001B42  call 00000001400022B0

140001BB6  mov dword ptr [rsp+0000000000000080h],eax
140001BBD  mov rax,qword ptr [rsp+0000000000000088h]
140001BC5  movsx eax,byte ptr [rax]
140001BC8  test eax,eax
140001BCA  jne 0000000140001BEA
140001BCC  mov eax,8
140001BD1  imul rax,rax,1
140001BD5  cmp qword ptr [rsp+rax+00000000000000C8h],0
140001BDE  je 0000000140001BEA
140001BE0  cmp dword ptr [rsp+0000000000000080h],1
140001BE8  jbe 0000000140001C07
140001BEA  mov edx,dword ptr [rsp+50h]
140001BEE  lea rcx,[0000000140007028h]
140001BF5  call 00000001400022B0

140001C52  mov dword ptr [rsp+7Ch],eax
140001C56  mov rax,qword ptr [rsp+0000000000000088h]
140001C5E  movsx eax,byte ptr [rax]
140001C61  test eax,eax
140001C63  jne 0000000140001C80
140001C65  mov eax,8
140001C6A  imul rax,rax,2
140001C6E  cmp qword ptr [rsp+rax+00000000000000C8h],0
140001C77  je 0000000140001C80
140001C79  cmp dword ptr [rsp+7Ch],1
140001C7E  jbe 0000000140001C9D
140001C80  mov edx,dword ptr [rsp+50h]
140001C84  lea rcx,[0000000140007038h]
140001C8B  call 00000001400022B0

140001CF3  mov rax,rdx
140001CF6  test rax,rax
140001CF9  jne 0000000140001D1E
140001CFB  mov eax,8
140001D00  imul rax,rax,3
140001D04  xor edx,edx
140001D06  mov rax,qword ptr [rsp+rax+00000000000000C8h]
140001D0E  mov ecx,2
140001D13  div rax,rcx
140001D16  cmp rax,10000h
140001D1C  jbe 0000000140001D3B
140001D1E  mov edx,dword ptr [rsp+50h]
140001D22  lea rcx,[0000000140007048h]
140001D29  call 00000001400022B0

140001DB3  imul rax,rax,3
140001DB7  mov rax,qword ptr [rsp+rax+00000000000000F8h]
140001DBF  mov rcx,qword ptr [rsp+68h]
140001DC4  movzx eax,byte ptr [rax+rcx*2+1]
140001DC9  mov ecx,eax
140001DCB  call 0000000140001680
140001DD0  mov dword ptr [rsp+78h],eax
140001DD4  cmp dword ptr [rsp+74h],0
140001DD9  jl 0000000140001DE2
140001DDB  cmp dword ptr [rsp+78h],0
140001DE0  jge 0000000140001DFF
140001DE2  mov edx,dword ptr [rsp+50h]
140001DE6  lea rcx,[0000000140007058h]
140001DED  call 00000001400022B0

140001E2C  mov qword ptr [rsp+28h],rax
140001E31  mov rax,qword ptr [rsp+00000000000000B8h]
140001E39  mov qword ptr [rsp+20h],rax
140001E3E  mov r9,qword ptr [rsp+0000000000000098h]
140001E46  movzx r8d,byte ptr [rsp+7Ch]
140001E4C  movzx edx,byte ptr [rsp+0000000000000080h]
140001E54  movzx ecx,byte ptr [rsp+00000000000000A8h]
140001E5C  call 0000000140001000
140001E61  mov qword ptr [rsp+00000000000000C0h],rax
140001E69  cmp qword ptr [rsp+00000000000000C0h],0
140001E72  jne 0000000140001E8E
140001E74  mov edx,dword ptr [rsp+50h]
140001E78  lea rcx,[0000000140007068h]
140001E7F  call 00000001400022B0

14000208D  mov qword ptr [rsp+50h],rax
140002092  mov dword ptr [rsp+48h],5
14000209A  mov rcx,qword ptr [rsp+50h]
14000209F  call qword ptr [00000001400050A0h]
1400020A5  mov eax,dword ptr [rsp+48h]
1400020A9  mov dword ptr [rsp+4Ch],eax
1400020AD  jmp 0000000140002158
1400020B2  movzx eax,byte ptr [rsp+40h]
1400020B7  movzx ecx,byte ptr [rsp+41h]
1400020BC  mov r9,qword ptr [rsp+68h]
1400020C1  mov r8d,eax
1400020C4  mov edx,ecx
1400020C6  lea rcx,[00000001400070B8h]
1400020CD  call 00000001400022B0

1400020F3  mov rax,qword ptr [rsp+70h]
1400020F8  inc rax
1400020FB  mov qword ptr [rsp+70h],rax
140002100  mov rax,qword ptr [rsp+68h]
140002105  cmp qword ptr [rsp+70h],rax
14000210A  jae 0000000140002130
14000210C  mov rax,qword ptr [rsp+70h]
140002111  mov rcx,qword ptr [rsp+60h]
140002116  add rcx,rax
140002119  mov rax,rcx
14000211C  movzx eax,byte ptr [rax]
14000211F  mov edx,eax
140002121  lea rcx,[00000001400070D8h]
140002128  call 00000001400022B0
~~~

---

## CLI contract

# p01_wire — CLI contract

    p01_wire enc
    p01_wire dec

`enc` reads text lines of the form `TYPE URGENT ACK HEX` and writes binary
frames to stdout. The first three fields are decimal. Use `-` for empty data.
`dec` reads binary frames and prints one line per frame in this format.

    type=<t> flags=<f> len=<n> data=<lowercase hex or ->

Exit 0 on success. Errors go to stdout.

- 2 for `ERR usage`, `ERR line <n>`, `ERR hdr` or `ERR type`
- 3 for `ERR crc` or `ERR mem`
- 4 for `ERR trunc`
- 5 for `ERR len`

Example: with `dec`, input bytes `0b 00 97 70` produce `type=3 flags=1 len=0 data=-`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p01_wire
 * variant: B0
 * binary_sha256: 975f617410ba7f62c2554258bfa9a0e3ad661ae06d5b846c874e99c14cf72f01
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=400) ----
__int64 __fastcall sub_140001000(
        unsigned __int8 a1,
        unsigned __int8 a2,
        unsigned __int8 a3,
        const void *a4,
        size_t Size,
        _BYTE *a6)
{
  __int16 v7; // ax
  char v8; // [rsp+28h] [rbp-20h]
  __int64 v9; // [rsp+30h] [rbp-18h]
  __int64 v10; // [rsp+30h] [rbp-18h]

  if ( a1 >= 6u || a2 > 1u || a3 > 1u || Size > 0x10000 )
    return 0;
  if ( Size < 0x100 )
    v8 = 0;
  else
    v8 = 32;
  *a6 = v8 | (16 * (a3 & 1)) | (8 * (a2 & 1)) | a1 & 7;
  v9 = sub_140001520(Size, a6 + 1) + 1;
  if ( Size != 0 )
  {
    memcpy(&a6[v9], a4, Size);
    v9 += Size;
  }
  v7 = sub_140001460(a6, v9);
  a6[v9] = v7;
  v10 = v9 + 1;
  a6[v10] = HIBYTE(v7);
  return v10 + 1;
}

// ---- 0x1400011A0 sub_1400011A0 (size=689) ----
__int64 __fastcall sub_1400011A0(
        unsigned __int8 *a1,
        unsigned __int64 a2,
        _QWORD *a3,
        _BYTE *a4,
        _BYTE *a5,
        void *a6,
        size_t *a7)
{
  unsigned __int8 v8; // [rsp+20h] [rbp-58h]
  size_t Size; // [rsp+28h] [rbp-50h]
  __int64 v10; // [rsp+38h] [rbp-40h]
  unsigned int v11; // [rsp+44h] [rbp-34h]
  int v12; // [rsp+48h] [rbp-30h]
  unsigned __int64 v13; // [rsp+50h] [rbp-28h] BYREF
  int v14; // [rsp+58h] [rbp-20h]
  int v15; // [rsp+5Ch] [rbp-1Ch]
  __int64 v16; // [rsp+60h] [rbp-18h]

  v13 = 0;
  if ( a2 == 0 )
    return 3;
  v8 = *a1;
  if ( (*a1 & 0xC0) != 0 )
    return 1;
  v11 = v8 & 7;
  if ( v11 >= 6 )
    return 2;
  v15 = ((int)v8 >> 3) & 1;
  v14 = ((int)v8 >> 4) & 1;
  v12 = ((int)v8 >> 5) & 1;
  if ( a2 < 2 )
    return 3;
  v16 = sub_1400015A0(a1 + 1, a2 - 1, &v13);
  if ( v16 == 0 )
    return 1;
  if ( v13 > 0x10000 )
    return 5;
  if ( v13 >= 0x100 != v12 )
    return 1;
  v10 = v16 + 1;
  Size = v13;
  if ( a2 - (v16 + 1) < v13 || a2 - v10 - v13 < 2 )
    return 3;
  if ( (unsigned __int16)sub_140001460(a1, v13 + v10) != *(unsigned __int16 *)&a1[Size + v10] )
    return 4;
  if ( Size != 0 )
    memcpy(a6, &a1[v10], Size);
  *a4 = v11;
  *a5 = (4 * v12) | (2 * v14) | v15;
  *a7 = Size;
  *a3 = v10 + Size + 2;
  return 0;
}

// ---- 0x140001460 sub_140001460 (size=179) ----
__int64 __fastcall sub_140001460(__int64 a1, unsigned __int64 a2)
{
  unsigned __int16 v3; // [rsp+0h] [rbp-18h]
  int j; // [rsp+4h] [rbp-14h]
  unsigned __int64 i; // [rsp+8h] [rbp-10h]

  v3 = 0xFFFFu;
  for ( i = 0; i < a2; ++i )
  {
    v3 ^= *(unsigned __int8 *)(i + a1) << 8;
    for ( j = 0; j < 8; ++j )
    {
      if ( (v3 & 0x8000) != 0 )
        v3 = (2 * v3) ^ 0x8BB7;
      else
        v3 *= 2;
    }
  }
  return v3;
}

// ---- 0x140001520 sub_140001520 (size=121) ----
__int64 __fastcall sub_140001520(unsigned __int64 a1, __int64 a2)
{
  char v3; // [rsp+0h] [rbp-18h]
  __int64 v4; // [rsp+8h] [rbp-10h]

  v4 = 0;
  do
  {
    v3 = a1 & 0x7F;
    a1 >>= 7;
    if ( a1 != 0 )
      v3 |= 0x80u;
    *(_BYTE *)(v4 + a2) = v3;
    ++v4;
  }
  while ( a1 != 0 );
  return v4;
}

// ---- 0x1400015A0 sub_1400015A0 (size=217) ----
unsigned __int64 __fastcall sub_1400015A0(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  char v4; // [rsp+0h] [rbp-28h]
  char v5; // [rsp+4h] [rbp-24h]
  unsigned __int64 i; // [rsp+8h] [rbp-20h]
  __int64 v7; // [rsp+10h] [rbp-18h]

  v7 = 0;
  v5 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= a2 || i >= 5 )
      return 0;
    v4 = *(_BYTE *)(i + a1);
    v7 |= (unsigned __int64)(v4 & 0x7F) << v5;
    if ( (v4 & 0x80) == 0 )
      break;
    v5 += 7;
  }
  if ( i != 0 && v4 == 0 )
    return 0;
  *a3 = v7;
  return i + 1;
}

// ---- 0x140001680 sub_140001680 (size=79) ----
__int64 __fastcall sub_140001680(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x1400016E0 sub_1400016E0 (size=274) ----
char *__fastcall sub_1400016E0(_QWORD *a1)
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

// ---- 0x140001800 sub_140001800 (size=1776) ----
__int64 sub_140001800()
{
  FILE *v1; // rax
  unsigned int v2; // [rsp+30h] [rbp-108h]
  unsigned __int64 v3; // [rsp+38h] [rbp-100h]
  unsigned __int64 v4; // [rsp+40h] [rbp-F8h]
  unsigned __int64 v5; // [rsp+48h] [rbp-F0h]
  int v6; // [rsp+50h] [rbp-E8h]
  unsigned __int64 v7; // [rsp+58h] [rbp-E0h]
  char *Block; // [rsp+60h] [rbp-D8h]
  size_t i; // [rsp+68h] [rbp-D0h]
  unsigned int v10; // [rsp+70h] [rbp-C8h]
  int v11; // [rsp+74h] [rbp-C4h]
  int v12; // [rsp+78h] [rbp-C0h]
  unsigned int v13; // [rsp+7Ch] [rbp-BCh]
  unsigned int v14; // [rsp+80h] [rbp-B8h]
  char *EndPtr; // [rsp+88h] [rbp-B0h] BYREF
  void *Buffer; // [rsp+90h] [rbp-A8h]
  void *v17; // [rsp+98h] [rbp-A0h]
  unsigned __int64 v18; // [rsp+A0h] [rbp-98h] BYREF
  unsigned int v19; // [rsp+A8h] [rbp-90h]
  unsigned __int64 v20; // [rsp+B0h] [rbp-88h]
  size_t Size; // [rsp+B8h] [rbp-80h]
  size_t ElementCount; // [rsp+C0h] [rbp-78h]
  __int64 v23; // [rsp+C8h] [rbp-70h]
  __int64 v24; // [rsp+D0h] [rbp-68h]
  __int64 v25; // [rsp+D8h] [rbp-60h]
  unsigned __int64 v26; // [rsp+E0h] [rbp-58h]
  char *String; // [rsp+F8h] [rbp-40h]
  const char *v28; // [rsp+100h] [rbp-38h]
  const char *v29; // [rsp+108h] [rbp-30h]
  _BYTE *v30; // [rsp+110h] [rbp-28h]

  v18 = 0;
  v4 = 0;
  v6 = 0;
  Block = sub_1400016E0(&v18);
  Buffer = malloc(0x10008u);
  v17 = malloc(0x10000u);
  v2 = 0;
  if ( Block != nullptr && Buffer != nullptr && v17 != nullptr )
  {
    while ( v4 < v18 )
    {
      v20 = v4;
      v7 = 0;
      ++v6;
      while ( v4 < v18 && Block[v4] != 10 )
        ++v4;
      v5 = v4;
      if ( v4 < v18 )
        ++v4;
      if ( v5 > v20 && Block[v5 - 1] == 13 )
        --v5;
      if ( v5 != v20 )
      {
        v3 = v20;
        while ( v3 < v5 && v7 < 6 )
        {
          while ( v3 < v5 && Block[v3] == 32 )
            ++v3;
          if ( v3 >= v5 )
            break;
          (&String)[v7] = &Block[v3];
          *(&v23 + v7) = 0;
          while ( v3 < v5 && Block[v3] != 32 )
          {
            ++*(&v23 + v7);
            ++v3;
          }
          ++v7;
        }
        if ( v7 != 4 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        String[v23] = 0;
        v10 = strtoul(String, &EndPtr, 10);
        if ( *EndPtr != 0 || v23 == 0 || v10 > 5 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        v19 = v10;
        Size = 0;
        v28[v24] = 0;
        v14 = strtoul(v28, &EndPtr, 10);
        if ( *EndPtr != 0 || v24 == 0 || v14 > 1 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        v29[v25] = 0;
        v13 = strtoul(v29, &EndPtr, 10);
        if ( *EndPtr != 0 || v25 == 0 || v13 > 1 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        if ( v26 != 1 || *v30 != 45 )
        {
          if ( v26 % 2 != 0 || v26 / 2 > 0x10000 )
          {
            sub_1400022B0("ERR line %lu\n", v6);
            v2 = 2;
            break;
          }
          Size = v26 / 2;
          for ( i = 0; i < Size; ++i )
          {
            v11 = sub_140001680((unsigned __int8)v30[2 * i]);
            v12 = sub_140001680((unsigned __int8)v30[2 * i + 1]);
            if ( v11 < 0 || v12 < 0 )
            {
              sub_1400022B0("ERR line %lu\n", v6);
              v2 = 2;
              goto LABEL_56;
            }
            *((_BYTE *)v17 + i) = v12 | (16 * v11);
          }
        }
        ElementCount = sub_140001000(v19, v14, v13, v17, Size, Buffer);
        if ( ElementCount == 0 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        v1 = __acrt_iob_func(1u);
        fwrite(Buffer, 1u, ElementCount, v1);
      }
    }
LABEL_56:
    free(Block);
    free(Buffer);
    free(v17);
    return v2;
  }
  else
  {
    free(Block);
    free(Buffer);
    free(v17);
    puts(::Buffer);
    return 3;
  }
}

// ---- 0x140001F00 sub_140001F00 (size=634) ----
__int64 sub_140001F00()
{
  _WORD v1[2]; // [rsp+40h] [rbp-58h] BYREF
  int v2; // [rsp+44h] [rbp-54h]
  int v3; // [rsp+48h] [rbp-50h]
  unsigned int v4; // [rsp+4Ch] [rbp-4Ch]
  char *Buffer; // [rsp+50h] [rbp-48h]
  unsigned __int64 v6; // [rsp+58h] [rbp-40h]
  void *v7; // [rsp+60h] [rbp-38h]
  __int64 v8; // [rsp+68h] [rbp-30h] BYREF
  unsigned __int64 i; // [rsp+70h] [rbp-28h]
  void *Block; // [rsp+78h] [rbp-20h]
  unsigned __int64 v11; // [rsp+80h] [rbp-18h] BYREF
  int v12[2]; // [rsp+88h] [rbp-10h] BYREF

  v11 = 0;
  v6 = 0;
  Block = sub_1400016E0(&v11);
  v7 = malloc(0x10000u);
  v4 = 0;
  if ( Block != nullptr && v7 != nullptr )
  {
    while ( v6 < v11 )
    {
      *(_QWORD *)v12 = 0;
      v8 = 0;
      v1[0] = 0;
      v2 = sub_1400011A0((unsigned __int8 *)Block + v6, v11 - v6, v12, (_BYTE *)v1 + 1, v1, v7, (size_t *)&v8);
      if ( v2 != 0 )
      {
        Buffer = aErrHdr;
        v3 = 2;
        if ( v2 == 2 )
        {
          Buffer = aErrType;
          v3 = 2;
        }
        if ( v2 == 3 )
        {
          Buffer = aErrTrunc;
          v3 = 4;
        }
        if ( v2 == 4 )
        {
          Buffer = aErrCrc;
          v3 = 3;
        }
        if ( v2 == 5 )
        {
          Buffer = aErrLen;
          v3 = 5;
        }
        puts(Buffer);
        v4 = v3;
        break;
      }
      sub_1400022B0("type=%u flags=%u len=%zu data=", HIBYTE(v1[0]), LOBYTE(v1[0]), v8);
      if ( v8 != 0 )
      {
        for ( i = 0; i < v8; ++i )
          sub_1400022B0("%02x", *((unsigned __int8 *)v7 + i));
      }
      else
      {
        putchar(45);
      }
      putchar(10);
      v6 += *(_QWORD *)v12;
    }
    free(Block);
    free(v7);
    return v4;
  }
  else
  {
    free(Block);
    free(v7);
    puts(aErrMem_0);
    return 3;
  }
}

// ---- 0x140002180 sub_140002180 (size=195) ----
__int64 __fastcall sub_140002180(int a1, __int64 a2)
{
  FILE *v2; // rax
  int v3; // eax
  FILE *v4; // rax
  int v5; // eax

  v2 = __acrt_iob_func(0);
  v3 = _fileno(v2);
  _setmode(v3, 0x8000);
  v4 = __acrt_iob_func(1u);
  v5 = _fileno(v4);
  _setmode(v5, 0x8000);
  if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), Str2) == 0 )
    return sub_140001800();
  if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), aDec) == 0 )
    return sub_140001F00();
  puts(aErrUsage);
  return 2;
}

// ---- 0x140002250 sub_140002250 (size=8) ----
void *sub_140002250()
{
  return &unk_140007228;
}

// ---- 0x140002260 sub_140002260 (size=68) ----
int __fastcall sub_140002260(FILE *a1, const char *a2, __crt_locale_pointers *a3, va_list a4)
{
  unsigned __int64 *v4; // rax

  v4 = (unsigned __int64 *)sub_140002250();
  return __stdio_common_vfprintf(*v4, a1, a2, a3, a4);
}

// ---- 0x1400022B0 sub_1400022B0 (size=88) ----
__int64 sub_1400022B0(const char *a1, ...)
{
  FILE *v1; // rax
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, a1);
  v1 = __acrt_iob_func(1u);
  return (unsigned int)sub_140002260(v1, a1, nullptr, va);
}

// ---- 0x140002310 sub_140002310 (size=188) ----
__int64 sub_140002310()
{
  int v0; // eax

  sub_140002640();
  sub_140002680();
  sub_140002660();
  if ( (unsigned __int8)sub_140002A50(1) == 0 )
    _report_securityfailure(7);
  sub_140003250();
  sub_140002D30(sub_1400032A0);
  if ( (unsigned int)sub_1400025D0() != 0 )
    _report_securityfailure(7);
  sub_140002F10();
  if ( (unsigned int)sub_140002FE0() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140002F00();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_140002F50() != 0 )
    sub_1400025F0();
  sub_1400030C0();
  if ( (unsigned int)sub_1400030B0() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x1400023D0 sub_1400023D0 (size=16) ----
__int64 sub_1400023D0()
{
  sub_140002F90();
  return 0;
}

// ---- 0x1400023E0 sub_1400023E0 (size=27) ----
int sub_1400023E0()
{
  int v0; // eax

  sub_140003180();
  v0 = sub_140002EF0();
  return set_new_mode(v0);
}

// ---- 0x140002420 sub_140002420 (size=422) ----
__int64 sub_140002420()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140002A00(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_140002830();
  if ( dword_1400071A0 == 1 )
    _report_securityfailure(7);
  if ( dword_1400071A0 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_1400071A0 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_1400051F0, (_PVFV *)&qword_140005200);
    dword_1400071A0 = 2;
  }
  sub_140002BF0(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_140003010();
  if ( *v5 != nullptr && (unsigned __int8)sub_140002B60(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_140003020();
  if ( *v6 != nullptr && (unsigned __int8)sub_140002B60(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002600();
  if ( (unsigned __int8)sub_1400030D0() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_140002C20(v1, 0);
  return Code;
}

// ---- 0x1400025D0 sub_1400025D0 (size=21) ----
errno_t sub_1400025D0()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_140002EC0();
  return configure_narrow_argv(v0);
}

// ---- 0x1400025F0 sub_1400025F0 (size=14) ----
int sub_1400025F0()
{
  return initialize_narrow_environment();
}

// ---- 0x140002600 sub_140002600 (size=62) ----
__int64 sub_140002600()
{
  int v1; // [rsp+20h] [rbp-28h]
  char **v2; // [rsp+30h] [rbp-18h]

  get_initial_narrow_environment();
  v2 = *_p___argv();
  v1 = *_p___argc();
  return sub_140002180(v1, (__int64)v2);
}

// ---- 0x140002640 sub_140002640 (size=20) ----
void sub_140002640()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002660 sub_140002660 (size=29) ----
int *sub_140002660()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_140002ED0();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x140002680 sub_140002680 (size=22) ----
errno_t sub_140002680()
{
  int v0; // eax

  v0 = sub_140002EE0();
  return set_fmode(v0);
}

// ---- 0x1400026C0 sub_1400026C0 (size=198) ----
__int64 __fastcall sub_1400026C0(__int64 a1, unsigned __int64 a2)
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

// ---- 0x140002790 sub_140002790 (size=138) ----
bool __fastcall sub_140002790(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x140002820 sub_140002820 (size=10) ----
_TEB *sub_140002820()
{
  return NtCurrentTeb();
}

// ---- 0x140002830 sub_140002830 (size=98) ----
char sub_140002830()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_140003C20() == 0 )
    return 0;
  StackBase = sub_140002820()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_1400071A8, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x1400028A0 sub_1400028A0 (size=47) ----
char sub_1400028A0()
{
  if ( (unsigned int)sub_140003C20() != 0 )
  {
    sub_140003730();
  }
  else
  {
    if ( sub_1400025D0() != 0 )
      return 0;
    sub_1400025F0();
  }
  return 1;
}

// ---- 0x1400028D0 sub_1400028D0 (size=29) ----
bool sub_1400028D0()
{
  return (unsigned __int8)sub_140002A50(0) != 0;
}

// ---- 0x1400028F0 sub_1400028F0 (size=48) ----
char sub_1400028F0()
{
  if ( (unsigned __int8)sub_140003F50() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003F50() != 0 )
    return 1;
  sub_140003F60();
  return 0;
}

// ---- 0x140002920 sub_140002920 (size=21) ----
char sub_140002920()
{
  sub_140003F60();
  sub_140003F60();
  return 1;
}

// ---- 0x140002940 sub_140002940 (size=102) ----
int __fastcall sub_140002940(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_140003C20() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x1400029B0 sub_1400029B0 (size=48) ----
void sub_1400029B0()
{
  if ( (unsigned int)sub_140003C20() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_140003F90() == 0 )
  {
    cexit();
  }
}

// ---- 0x1400029E0 sub_1400029E0 (size=22) ----
__int64 sub_1400029E0()
{
  __int64 v0; // rcx

  sub_140003F80(0);
  return sub_140003F80(v0);
}

// ---- 0x140002A00 sub_140002A00 (size=74) ----
char __fastcall sub_140002A00(int a1)
{
  if ( a1 == 0 )
    byte_1400071B0 = 1;
  sub_140003730();
  if ( (unsigned __int8)sub_140003F40() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003F40() != 0 )
    return 1;
  sub_140003F70(0);
  return 0;
}

// ---- 0x140002A50 sub_140002A50 (size=261) ----
char __fastcall sub_140002A50(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_1400071B1 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_140003C20() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_1400071D0 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_1400071D0) != 0 )
      return 0;
  }
  byte_1400071B1 = 1;
  return 1;
}

// ---- 0x140002B60 sub_140002B60 (size=139) ----
bool __fastcall sub_140002B60(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_140002790(0x140000000LL) )
    return false;
  v2 = sub_1400026C0(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140002BF0 sub_140002BF0 (size=47) ----
__int64 __fastcall sub_140002BF0(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_140003C20();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_1400071A8, 0);
  }
  return result;
}

// ---- 0x140002C20 sub_140002C20 (size=63) ----
char __fastcall sub_140002C20(unsigned __int8 a1, char a2)
{
  if ( byte_1400071B0 != 0 && a2 != 0 )
    return 1;
  sub_140003F70(a1);
  sub_140003F70(a1);
  return 1;
}

// ---- 0x140002C60 sub_140002C60 (size=125) ----
void (__cdecl *__fastcall sub_140002C60(void (__cdecl *a1)()))()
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

// ---- 0x140002CE0 sub_140002CE0 (size=75) ----
int __fastcall sub_140002CE0(void (__cdecl *a1)())
{
  if ( stru_1400071D0._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_1400071D0, (_onexit_t)a1);
}

// ---- 0x140002D30 sub_140002D30 (size=51) ----
__int64 __fastcall sub_140002D30(void (__cdecl *a1)())
{
  if ( sub_140002C60(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x140002EB0 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x140002EC0 sub_140002EC0 (size=6) ----
__int64 sub_140002EC0()
{
  return 1;
}

// ---- 0x140002ED0 sub_140002ED0 (size=3) ----
__int64 sub_140002ED0()
{
  return 0;
}

// ---- 0x140002EE0 sub_140002EE0 (size=6) ----
__int64 sub_140002EE0()
{
  return 0x4000;
}

// ---- 0x140002EF0 sub_140002EF0 (size=3) ----
__int64 sub_140002EF0()
{
  return 0;
}

// ---- 0x140002F00 sub_140002F00 (size=3) ----
__int64 sub_140002F00()
{
  return 0;
}

// ---- 0x140002F10 sub_140002F10 (size=23) ----
void sub_140002F10()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x140002F30 sub_140002F30 (size=22) ----
__int64 sub_140002F30()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x140002F50 sub_140002F50 (size=3) ----
char sub_140002F50()
{
  return 1;
}

// ---- 0x140002F60 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002F70 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x140002F80 sub_140002F80 (size=8) ----
void *sub_140002F80()
{
  return &unk_140007208;
}

// ---- 0x140002F90 sub_140002F90 (size=69) ----
__int64 sub_140002F90()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140002250();
  *v1 |= 0x24uLL;
  v2 = sub_140002F80();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140002FE0 sub_140002FE0 (size=37) ----
_BOOL8 sub_140002FE0()
{
  return dword_1400070F8 == 0;
}

// ---- 0x140003010 sub_140003010 (size=8) ----
void *sub_140003010()
{
  return &unk_140007238;
}

// ---- 0x140003020 sub_140003020 (size=8) ----
void *sub_140003020()
{
  return &unk_140007230;
}

// ---- 0x140003030 sub_140003030 (size=15) ----
void sub_140003030()
{
  dword_140007210 = 0;
}

// ---- 0x14000304C nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140003050 sub_140003050 (size=81) ----
__int64 sub_140003050()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x1400030B0 sub_1400030B0 (size=14) ----
__int64 sub_1400030B0()
{
  return sub_1400031A0();
}

// ---- 0x1400030C0 sub_1400030C0 (size=3) ----
__int64 sub_1400030C0()
{
  return 0;
}

// ---- 0x1400030D0 sub_1400030D0 (size=166) ----
bool sub_1400030D0()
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

// ---- 0x140003180 sub_140003180 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_140003180()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x1400031A0 sub_1400031A0 (size=3) ----
__int64 sub_1400031A0()
{
  return 0;
}

// ---- 0x1400031B0 TopLevelExceptionFilter (size=155) ----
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

// ---- 0x140003250 sub_140003250 (size=66) ----
void __spoils<> sub_140003250()
{
  ;
}

// ---- 0x1400032A0 sub_1400032A0 (size=66) ----
void __spoils<> sub_1400032A0()
{
  ;
}

// ---- 0x1400032F0 sub_1400032F0 (size=6) ----
void sub_1400032F0()
{
  ;
}

// ---- 0x140003300 sub_140003300 (size=30) ----
__int64 __fastcall sub_140003300(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140003320 sub_140003320 (size=24) ----
__int64 __fastcall sub_140003320(__int64 a1)
{
  return sub_140003300(a1);
}

// ---- 0x140003340 sub_140003340 (size=29) ----
__int64 __fastcall sub_140003340(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003490(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x140003360 sub_140003360 (size=35) ----
__int64 __fastcall sub_140003360(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003490(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x140003390 sub_140003390 (size=6) ----
void sub_140003390()
{
  ;
}

// ---- 0x1400033A0 sub_1400033A0 (size=39) ----
__int64 __fastcall sub_1400033A0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003490(a1);
  if ( (_DWORD)result != 0 )
    return sub_1400033D0(a1);
  return result;
}

// ---- 0x1400033D0 sub_1400033D0 (size=49) ----
__int64 (__fastcall *__fastcall sub_1400033D0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003320((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003410 sub_140003410 (size=39) ----
__int64 __fastcall sub_140003410(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003490(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003440(a1);
  return result;
}

// ---- 0x140003440 sub_140003440 (size=66) ----
__int64 (__fastcall *__fastcall sub_140003440(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003320((__int64)&unk_140007218);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003490 sub_140003490 (size=107) ----
_BOOL8 __fastcall sub_140003490(void *a1)
{
  return a1 == &unk_140005480;
}

// ---- 0x140003500 sub_140003500 (size=37) ----
__int64 __fastcall sub_140003500(__int64 a1)
{
  return _InterlockedExchange64(&qword_140007218, a1);
}

// ---- 0x140003530 sub_140003530 (size=63) ----
__int64 __fastcall sub_140003530(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003670(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003490(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x140003570 sub_140003570 (size=69) ----
__int64 __fastcall sub_140003570(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003670(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003490(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x1400035C0 sub_1400035C0 (size=16) ----
void sub_1400035C0()
{
  ;
}

// ---- 0x1400035D0 sub_1400035D0 (size=73) ----
__int64 (__fastcall *__fastcall sub_1400035D0(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003670(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003490(a1);
    if ( (_DWORD)result != 0 )
      return sub_1400033D0((__int64)a1);
  }
  return result;
}

// ---- 0x140003620 sub_140003620 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003620(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003670(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003490(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003440((__int64)a1);
  }
  return result;
}

// ---- 0x140003670 sub_140003670 (size=105) ----
_BOOL8 __fastcall sub_140003670(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140005480 + a2) > a3;
}

// ---- 0x1400036E0 sub_1400036E0 (size=55) ----
_BOOL8 sub_1400036E0()
{
  return sub_140003320((__int64)_guard_check_icall_fptr) != (_QWORD)sub_1400032F0;
}

// ---- 0x140003720 sub_140003720 (size=3) ----
__int64 sub_140003720()
{
  return 0;
}

// ---- 0x140003730 sub_140003730 (size=1261) ----
__int64 sub_140003730()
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
    qword_140007108 = 0x8000;
    qword_140007110 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_140007220 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_140007220 |= 2u;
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
  dword_140007100 = 1;
  dword_140007104 = 2;
  qword_140007118 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140007100 = 2;
    dword_140007104 |= 4u;
    qword_140007118 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x140003C20 sub_140003C20 (size=37) ----
_BOOL8 sub_140003C20()
{
  return dword_140007190 != 0;
}

// ---- 0x140003DCC nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140003DD7 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x140003DEC nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140003E05 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x140003F40 sub_140003F40 (size=3) ----
char sub_140003F40()
{
  return 1;
}

// ---- 0x140003F50 sub_140003F50 (size=3) ----
char sub_140003F50()
{
  return 1;
}

// ---- 0x140003F60 sub_140003F60 (size=3) ----
char sub_140003F60()
{
  return 1;
}

// ---- 0x140003F70 sub_140003F70 (size=7) ----
char sub_140003F70()
{
  return 1;
}

// ---- 0x140003F80 sub_140003F80 (size=7) ----
char sub_140003F80()
{
  return 1;
}

// ---- 0x140003F90 sub_140003F90 (size=3) ----
__int64 sub_140003F90()
{
  return 0;
}

// ---- 0x140003FB0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003FD0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003FE0 sub_140003FE0 (size=48) ----
int __fastcall sub_140003FE0(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x140004010 sub_140004010 (size=61) ----
__int64 __fastcall sub_140004010(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
