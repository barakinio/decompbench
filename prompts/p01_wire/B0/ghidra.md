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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=400) ----

longlong FUN_140001000(byte param_1,byte param_2,byte param_3,void *param_4,ulonglong param_5,
                      byte *param_6)

{
  ushort uVar1;
  longlong lVar2;
  byte local_20;
  ulonglong local_18;
  
  if ((((param_1 < 6) && (param_2 < 2)) && (param_3 < 2)) && (param_5 < 0x10001)) {
    if (param_5 < 0x100) {
      local_20 = 0;
    }
    else {
      local_20 = 0x20;
    }
    *param_6 = param_1 & 7 | (param_2 & 1) << 3 | (param_3 & 1) << 4 | local_20;
    lVar2 = FUN_140001520(param_5,(longlong)(param_6 + 1));
    local_18 = lVar2 + 1;
    if (param_5 != 0) {
      memcpy(param_6 + local_18,param_4,param_5);
      local_18 = local_18 + param_5;
    }
    uVar1 = FUN_140001460((longlong)param_6,local_18);
    param_6[local_18] = (byte)uVar1;
    param_6[local_18 + 1] = (byte)(uVar1 >> 8);
    lVar2 = local_18 + 2;
  }
  else {
    lVar2 = 0;
  }
  return lVar2;
}

// ---- 0x1400011A0 FUN_1400011a0 (size=689) ----

undefined8
FUN_1400011a0(byte *param_1,ulonglong param_2,longlong *param_3,byte *param_4,byte *param_5,
             void *param_6,ulonglong *param_7)

{
  byte bVar1;
  ulonglong _Size;
  ushort uVar2;
  uint uVar3;
  undefined8 uVar4;
  longlong lVar5;
  longlong lVar6;
  uint local_38;
  ulonglong local_28;
  uint local_20;
  uint local_1c;
  longlong local_18;
  
  local_28 = 0;
  if (param_2 == 0) {
    uVar4 = 3;
  }
  else {
    bVar1 = *param_1;
    if ((bVar1 & 0xc0) == 0) {
      if ((bVar1 & 7) < 6) {
        local_1c = (int)(uint)bVar1 >> 3 & 1;
        local_20 = (int)(uint)bVar1 >> 4 & 1;
        uVar3 = (int)(uint)bVar1 >> 5 & 1;
        if (param_2 < 2) {
          uVar4 = 3;
        }
        else {
          lVar5 = FUN_1400015a0((longlong)(param_1 + 1),param_2 - 1,&local_28);
          _Size = local_28;
          if (lVar5 == 0) {
            uVar4 = 1;
          }
          else if (local_28 < 0x10001) {
            local_38 = (uint)(0xff < local_28);
            if (local_38 == uVar3) {
              lVar6 = lVar5 + 1;
              if ((param_2 - lVar6 < local_28) || ((param_2 - lVar6) - local_28 < 2)) {
                uVar4 = 3;
              }
              else {
                local_18 = lVar5;
                uVar2 = FUN_140001460((longlong)param_1,lVar6 + local_28);
                if (uVar2 == CONCAT11(param_1[lVar6 + _Size + 1],param_1[lVar6 + _Size])) {
                  if (_Size != 0) {
                    memcpy(param_6,param_1 + lVar6,_Size);
                  }
                  *param_4 = bVar1 & 7;
                  *param_5 = (byte)local_1c | (byte)(local_20 << 1) | (byte)(uVar3 << 2);
                  *param_7 = _Size;
                  *param_3 = lVar5 + 3 + _Size;
                  uVar4 = 0;
                }
                else {
                  uVar4 = 4;
                }
              }
            }
            else {
              uVar4 = 1;
            }
          }
          else {
            uVar4 = 5;
          }
        }
      }
      else {
        uVar4 = 2;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  return uVar4;
}

// ---- 0x140001460 FUN_140001460 (size=179) ----

ushort FUN_140001460(longlong param_1,ulonglong param_2)

{
  undefined2 local_18;
  undefined4 local_14;
  undefined8 local_10;
  
  local_18 = 0xffff;
  for (local_10 = 0; local_10 < param_2; local_10 = local_10 + 1) {
    local_18 = local_18 ^ (ushort)*(byte *)(param_1 + local_10) << 8;
    for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
      if ((local_18 & 0x8000) == 0) {
        local_18 = local_18 << 1;
      }
      else {
        local_18 = local_18 << 1 ^ 0x8bb7;
      }
    }
  }
  return local_18;
}

// ---- 0x140001520 FUN_140001520 (size=121) ----

longlong FUN_140001520(ulonglong param_1,longlong param_2)

{
  undefined8 local_res8;
  undefined1 local_18;
  undefined8 local_10;
  
  local_10 = 0;
  local_res8 = param_1;
  do {
    local_18 = (byte)local_res8 & 0x7f;
    local_res8 = local_res8 >> 7;
    if (local_res8 != 0) {
      local_18 = local_18 | 0x80;
    }
    *(byte *)(param_2 + local_10) = local_18;
    local_10 = local_10 + 1;
  } while (local_res8 != 0);
  return local_10;
}

// ---- 0x1400015A0 FUN_1400015a0 (size=217) ----

longlong FUN_1400015a0(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  byte bVar2;
  ulonglong local_20;
  ulonglong local_18;
  
  local_18 = 0;
  bVar2 = 0;
  local_20 = 0;
  while( true ) {
    if ((param_2 <= local_20) || (4 < local_20)) {
      return 0;
    }
    bVar1 = *(byte *)(param_1 + local_20);
    local_18 = local_18 | (ulonglong)(bVar1 & 0x7f) << (bVar2 & 0x3f);
    if ((bVar1 & 0x80) == 0) break;
    bVar2 = bVar2 + 7;
    local_20 = local_20 + 1;
  }
  if ((local_20 != 0) && (bVar1 == 0)) {
    return 0;
  }
  *param_3 = local_18;
  return local_20 + 1;
}

// ---- 0x140001680 tohex (size=79) ----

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

// ---- 0x1400016E0 FUN_1400016e0 (size=274) ----

void * FUN_1400016e0(size_t *param_1)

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

// ---- 0x140001800 FUN_140001800 (size=1776) ----

undefined4 FUN_140001800(undefined8 param_1,undefined8 param_2,size_t param_3,FILE *param_4)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  void *_Memory;
  undefined8 uVar5;
  ulonglong uVar6;
  void *pvVar7;
  undefined4 local_108;
  ulonglong local_100;
  ulonglong local_f8;
  ulonglong local_f0;
  ulonglong local_e8;
  ulonglong local_e0;
  ulonglong local_d0;
  byte local_bc;
  byte local_b8;
  char *local_b0;
  byte *local_a8;
  void *local_a0;
  size_t local_98;
  ulong local_90;
  ulonglong local_88;
  ulonglong local_80;
  size_t local_78;
  longlong alStack_70 [6];
  char *apcStack_40 [8];
  
  local_98 = 0;
  local_f8 = 0;
  local_e8 = 0;
  _Memory = FUN_1400016e0(&local_98);
  local_a8 = (byte *)malloc(0x10008);
  local_a0 = malloc(0x10000);
  local_108 = 0;
  if (((_Memory == (void *)0x0) || (local_a8 == (byte *)0x0)) || (local_a0 == (void *)0x0)) {
    free(_Memory);
    free(local_a8);
    free(local_a0);
    puts(s_ERR_mem_140007000);
    local_108 = 3;
  }
  else {
    while (local_100 = local_f8, local_f8 < local_98) {
      local_88 = local_f8;
      local_e0 = 0;
      local_e8 = local_e8 + 1;
      for (; (local_f0 = local_f8, local_f8 < local_98 &&
             (*(char *)((longlong)_Memory + local_f8) != '\n')); local_f8 = local_f8 + 1) {
      }
      if (local_f8 < local_98) {
        local_f8 = local_f8 + 1;
      }
      if ((local_100 < local_f0) && (*(char *)((longlong)_Memory + (local_f0 - 1)) == '\r')) {
        local_f0 = local_f0 - 1;
      }
      if (local_f0 != local_100) {
        for (; (local_100 < local_f0 && (local_e0 < 6)); local_e0 = local_e0 + 1) {
          for (; (local_100 < local_f0 && (*(char *)((longlong)_Memory + local_100) == ' '));
              local_100 = local_100 + 1) {
          }
          if (local_f0 <= local_100) break;
          apcStack_40[local_e0] = (char *)((longlong)_Memory + local_100);
          alStack_70[local_e0] = 0;
          for (; (local_100 < local_f0 && (*(char *)((longlong)_Memory + local_100) != ' '));
              local_100 = local_100 + 1) {
            alStack_70[local_e0] = alStack_70[local_e0] + 1;
          }
        }
        if (local_e0 != 4) {
          FUN_1400022b0(s_ERR_line__lu_140007008,local_e8 & 0xffffffff,param_3,param_4);
          local_108 = 2;
          break;
        }
        apcStack_40[0][alStack_70[0]] = '\0';
        uVar5 = 10;
        uVar1 = strtoul(apcStack_40[0],&local_b0,10);
        if (((*local_b0 != '\0') || (alStack_70[0] == 0)) || (5 < uVar1)) {
          FUN_1400022b0(s_ERR_line__lu_140007018,local_e8 & 0xffffffff,uVar5,param_4);
          local_108 = 2;
          break;
        }
        local_80 = 0;
        apcStack_40[1][alStack_70[1]] = '\0';
        uVar5 = 10;
        local_90 = uVar1;
        uVar1 = strtoul(apcStack_40[1],&local_b0,10);
        if (((*local_b0 != '\0') || (alStack_70[1] == 0)) || (1 < uVar1)) {
          FUN_1400022b0(s_ERR_line__lu_140007028,local_e8 & 0xffffffff,uVar5,param_4);
          local_108 = 2;
          break;
        }
        apcStack_40[2][alStack_70[2]] = '\0';
        uVar5 = 10;
        uVar2 = strtoul(apcStack_40[2],&local_b0,10);
        if (((*local_b0 != '\0') || (alStack_70[2] == 0)) || (1 < uVar2)) {
          FUN_1400022b0(s_ERR_line__lu_140007038,local_e8 & 0xffffffff,uVar5,param_4);
          local_108 = 2;
          break;
        }
        if ((alStack_70[3] != 1) || (*apcStack_40[3] != '-')) {
          if (((ulonglong)alStack_70[3] % 2 != 0) || (0x10000 < (ulonglong)alStack_70[3] / 2)) {
            FUN_1400022b0(s_ERR_line__lu_140007048,local_e8 & 0xffffffff,uVar5,param_4);
            local_108 = 2;
            break;
          }
          local_80 = (ulonglong)alStack_70[3] / 2;
          for (local_d0 = 0; local_d0 < local_80; local_d0 = local_d0 + 1) {
            iVar3 = tohex((uint)(byte)apcStack_40[3][local_d0 * 2]);
            iVar4 = tohex((uint)(byte)apcStack_40[3][local_d0 * 2 + 1]);
            if ((iVar3 < 0) || (iVar4 < 0)) {
              FUN_1400022b0(s_ERR_line__lu_140007058,local_e8 & 0xffffffff,uVar5,param_4);
              local_108 = 2;
              goto LAB_140001ebd;
            }
            *(byte *)((longlong)local_a0 + local_d0) = (byte)(iVar3 << 4) | (byte)iVar4;
          }
        }
        local_bc = (byte)uVar2;
        uVar6 = (ulonglong)local_bc;
        local_b8 = (byte)uVar1;
        pvVar7 = local_a0;
        local_78 = FUN_140001000((byte)local_90,local_b8,local_bc,local_a0,local_80,local_a8);
        if (local_78 == 0) {
          FUN_1400022b0(s_ERR_line__lu_140007068,local_e8 & 0xffffffff,uVar6,pvVar7);
          local_108 = 2;
          break;
        }
        param_4 = (FILE *)__acrt_iob_func(1);
        param_3 = local_78;
        fwrite(local_a8,1,local_78,param_4);
      }
    }
LAB_140001ebd:
    free(_Memory);
    free(local_a8);
    free(local_a0);
  }
  return local_108;
}

// ---- 0x140001F00 FUN_140001f00 (size=634) ----

undefined4 FUN_140001f00(void)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  byte local_58;
  byte local_57 [3];
  int local_54;
  undefined4 local_50;
  undefined4 local_4c;
  char *local_48;
  ulonglong local_40;
  void *local_38;
  ulonglong local_30;
  ulonglong local_28;
  void *local_20;
  size_t local_18;
  longlong local_10 [2];
  
  local_18 = 0;
  local_40 = 0;
  local_20 = FUN_1400016e0(&local_18);
  local_38 = malloc(0x10000);
  local_4c = 0;
  if ((local_20 == (void *)0x0) || (local_38 == (void *)0x0)) {
    free(local_20);
    free(local_38);
    puts(s_ERR_mem_140007078);
    local_4c = 3;
  }
  else {
    for (; local_40 < local_18; local_40 = local_40 + local_10[0]) {
      local_10[0] = 0;
      local_30 = 0;
      local_57[0] = 0;
      local_58 = 0;
      uVar1 = FUN_1400011a0((byte *)((longlong)local_20 + local_40),local_18 - local_40,local_10,
                            local_57,&local_58,local_38,&local_30);
      local_54 = (int)uVar1;
      if (local_54 != 0) {
        local_48 = s_ERR_hdr_140007080;
        if (local_54 == 2) {
          local_48 = s_ERR_type_140007088;
        }
        local_50 = 2;
        if (local_54 == 3) {
          local_48 = s_ERR_trunc_140007098;
          local_50 = 4;
        }
        if (local_54 == 4) {
          local_48 = s_ERR_crc_1400070a8;
          local_50 = 3;
        }
        if (local_54 == 5) {
          local_48 = s_ERR_len_1400070b0;
          local_50 = 5;
        }
        puts(local_48);
        local_4c = local_50;
        break;
      }
      uVar2 = (ulonglong)local_58;
      uVar3 = local_30;
      FUN_1400022b0(s_type__u_flags__u_len__zu_data__1400070b8,(ulonglong)local_57[0],uVar2,local_30
                   );
      if (local_30 == 0) {
        putchar(0x2d);
      }
      else {
        for (local_28 = 0; local_28 < local_30; local_28 = local_28 + 1) {
          FUN_1400022b0(&DAT_1400070d8,(ulonglong)*(byte *)((longlong)local_38 + local_28),uVar2,
                        uVar3);
        }
      }
      putchar(10);
    }
    free(local_20);
    free(local_38);
  }
  return local_4c;
}

// ---- 0x140002180 FUN_140002180 (size=195) ----

undefined4 FUN_140002180(int param_1,longlong param_2,size_t param_3,FILE *param_4)

{
  int iVar1;
  undefined4 uVar2;
  FILE *pFVar3;
  char *_Str1;
  undefined *puVar4;
  
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  if (param_1 == 2) {
    puVar4 = &DAT_1400070e0;
    _Str1 = *(char **)(param_2 + 8);
    iVar1 = strcmp(_Str1,&DAT_1400070e0);
    if (iVar1 == 0) {
      uVar2 = FUN_140001800(_Str1,puVar4,param_3,param_4);
      return uVar2;
    }
  }
  if ((param_1 == 2) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_1400070e4), iVar1 == 0)) {
    uVar2 = FUN_140001f00();
    return uVar2;
  }
  puts(s_ERR_usage_1400070e8);
  return 2;
}

// ---- 0x140002250 FUN_140002250 (size=8) ----

undefined * FUN_140002250(void)

{
  return &DAT_140007228;
}

// ---- 0x140002260 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_140002250();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x1400022B0 FUN_1400022b0 (size=88) ----

int FUN_1400022b0(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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

// ---- 0x140002310 FUN_140002310 (size=188) ----

undefined8 FUN_140002310(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_140002640();
  FUN_140002680();
  FUN_140002660();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_140003250();
  atexit(FUN_1400032a0);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140002f10();
  bVar1 = FUN_140002fe0();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140002eb0);
  }
  FUN_140002f60();
  FUN_140002f70();
  uVar5 = FUN_140002f00();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_140002f50();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_1400030c0();
  iVar3 = FUN_1400030b0();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x1400023D0 FUN_1400023d0 (size=16) ----

undefined8 FUN_1400023d0(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x1400023E0 FUN_1400023e0 (size=27) ----

void FUN_1400023e0(void)

{
  ulonglong uVar1;
  
  FUN_140003180();
  uVar1 = FUN_140002ef0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002400 __scrt_common_main (size=19) ----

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

// ---- 0x140002420 __scrt_common_main_seh (size=366) ----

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
  if (DAT_1400071a0 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_1400071a0 == 0) {
    DAT_1400071a0 = 1;
    iVar2 = _initterm_e(&DAT_140005208,&DAT_140005220);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_1400051f0);
    DAT_1400071a0 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_140003010();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_140003020();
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

// ---- 0x1400025D0 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140002ec0();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x1400025F0 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140002600 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  longlong lVar1;
  int iVar2;
  size_t sVar3;
  longlong *plVar4;
  int *piVar5;
  FILE *in_R9;
  
  sVar3 = _get_initial_narrow_environment();
  plVar4 = (longlong *)__p___argv();
  lVar1 = *plVar4;
  piVar5 = (int *)__p___argc();
  iVar2 = FUN_140002180(*piVar5,lVar1,sVar3,in_R9);
  return iVar2;
}

// ---- 0x140002640 FUN_140002640 (size=20) ----

void FUN_140002640(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x140002660 FUN_140002660 (size=29) ----

void FUN_140002660(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140002ed0();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140002680 FUN_140002680 (size=22) ----

void FUN_140002680(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002ee0();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x1400026A0 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x1400026C0 find_pe_section (size=198) ----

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

// ---- 0x140002790 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x140002820 FUN_140002820 (size=10) ----

void ** FUN_140002820(void)

{
  return &ExceptionList;
}

// ---- 0x140002830 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_140002820();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_1400071a8 != (void *)0x0) {
        pvVar5 = DAT_1400071a8;
        pvVar1 = DAT_1400071a8;
      }
      DAT_1400071a8 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x1400028A0 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_140003730();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x1400028D0 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x1400028F0 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140003f50();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003f50();
    if (cVar1 == '\0') {
      FUN_140003f60();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002920 FUN_140002920 (size=21) ----

undefined1 FUN_140002920(void)

{
  FUN_140003f60();
  FUN_140003f60();
  return 1;
}

// ---- 0x140002940 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x1400029B0 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_140003f90();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400071b8);
  }
  return;
}

// ---- 0x1400029E0 FUN_1400029e0 (size=22) ----

void FUN_1400029e0(void)

{
  FUN_140003f80();
  FUN_140003f80();
  return;
}

// ---- 0x140002A00 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_1400071b0 = 1;
  }
  FUN_140003730();
  cVar1 = FUN_140003f40();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003f40();
    if (cVar1 == '\0') {
      FUN_140003f70();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002A50 __scrt_initialize_onexit_tables (size=261) ----

/* Library Function - Single Match
    __scrt_initialize_onexit_tables
   
   Library: Visual Studio 2019 Debug */

undefined8 __scrt_initialize_onexit_tables(int param_1)

{
  bool bVar1;
  undefined7 extraout_var;
  ulonglong uVar2;
  undefined8 *puVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  if (DAT_1400071b1 != '\0') {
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
    puVar6 = &DAT_1400071b8;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = (undefined8 *)((longlong)puVar6 + 1);
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_1400071d0;
    puVar5 = &local_38;
    puVar6 = &DAT_1400071d0;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = (undefined8 *)((longlong)puVar6 + 1);
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400071b8);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined8 *)_initialize_onexit_table(&DAT_1400071d0);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400071b1 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140002B60 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140002BF0 __scrt_release_startup_lock (size=47) ----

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
  uVar1 = DAT_1400071a8;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_1400071a8 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140002C20 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400071b0 == '\0') || (param_2 == '\0')) {
    FUN_140003f70();
    FUN_140003f70();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140002C60 _onexit (size=123) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Debug */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t local_28;
  _onexit_t local_20;
  
  local_20 = _Func;
  if (DAT_1400071b8 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400071b8,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140002CE0 at_quick_exit (size=73) ----

/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (DAT_1400071d0 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_1400071d0,param_1);
  }
  return;
}

// ---- 0x140002D30 atexit (size=51) ----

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

// ---- 0x140002D70 __get_entropy (size=190) ----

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

// ---- 0x140002E30 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_140007140 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_140007140 = local_18;
    _DAT_140007180 = ~local_18;
  }
  else {
    _DAT_140007180 = ~DAT_140007140;
  }
  return;
}

// ---- 0x140002EB0 FUN_140002eb0 (size=8) ----

undefined8 FUN_140002eb0(void)

{
  return 0;
}

// ---- 0x140002EC0 FUN_140002ec0 (size=6) ----

undefined8 FUN_140002ec0(void)

{
  return 1;
}

// ---- 0x140002ED0 FUN_140002ed0 (size=3) ----

undefined8 FUN_140002ed0(void)

{
  return 0;
}

// ---- 0x140002EE0 FUN_140002ee0 (size=6) ----

undefined8 FUN_140002ee0(void)

{
  return 0x4000;
}

// ---- 0x140002EF0 FUN_140002ef0 (size=3) ----

undefined8 FUN_140002ef0(void)

{
  return 0;
}

// ---- 0x140002F00 FUN_140002f00 (size=3) ----

undefined8 FUN_140002f00(void)

{
  return 0;
}

// ---- 0x140002F10 FUN_140002f10 (size=23) ----

void FUN_140002f10(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_1400071f0);
  return;
}

// ---- 0x140002F30 FUN_140002f30 (size=22) ----

void FUN_140002f30(void)

{
  __std_type_info_destroy_list(&DAT_1400071f0);
  return;
}

// ---- 0x140002F50 FUN_140002f50 (size=3) ----

undefined1 FUN_140002f50(void)

{
  return 1;
}

// ---- 0x140002F60 FUN_140002f60 (size=3) ----

void FUN_140002f60(void)

{
  return;
}

// ---- 0x140002F70 FUN_140002f70 (size=3) ----

void FUN_140002f70(void)

{
  return;
}

// ---- 0x140002F80 FUN_140002f80 (size=8) ----

undefined * FUN_140002f80(void)

{
  return &DAT_140007208;
}

// ---- 0x140002F90 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002250();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002f80();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002FE0 FUN_140002fe0 (size=37) ----

bool FUN_140002fe0(void)

{
  return DAT_1400070f8 == 0;
}

// ---- 0x140003010 FUN_140003010 (size=8) ----

undefined * FUN_140003010(void)

{
  return &DAT_140007238;
}

// ---- 0x140003020 FUN_140003020 (size=8) ----

undefined * FUN_140003020(void)

{
  return &DAT_140007230;
}

// ---- 0x140003040 __scrt_fastfail (size=13) ----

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

// ---- 0x140003050 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x1400030B0 FUN_1400030b0 (size=14) ----

void FUN_1400030b0(void)

{
  FUN_1400031a0();
  return;
}

// ---- 0x1400030C0 FUN_1400030c0 (size=3) ----

undefined8 FUN_1400030c0(void)

{
  return 0;
}

// ---- 0x1400030D0 __scrt_is_managed_app (size=166) ----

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

// ---- 0x140003180 FUN_140003180 (size=23) ----

void FUN_140003180(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x1400031A0 FUN_1400031a0 (size=3) ----

undefined8 FUN_1400031a0(void)

{
  return 0;
}

// ---- 0x1400031B0 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x140003250 FUN_140003250 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003270) */
/* WARNING: Removing unreachable block (ram,0x000140003278) */
/* WARNING: Removing unreachable block (ram,0x00014000327e) */

void FUN_140003250(void)

{
  return;
}

// ---- 0x1400032A0 FUN_1400032a0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x0001400032c0) */
/* WARNING: Removing unreachable block (ram,0x0001400032c8) */
/* WARNING: Removing unreachable block (ram,0x0001400032ce) */

void FUN_1400032a0(void)

{
  return;
}

// ---- 0x1400032F0 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003300 FUN_140003300 (size=30) ----

undefined8 FUN_140003300(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x140003320 FUN_140003320 (size=24) ----

void FUN_140003320(undefined8 *param_1)

{
  FUN_140003300(param_1);
  return;
}

// ---- 0x140003340 FUN_140003340 (size=29) ----

void FUN_140003340(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003490(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x140003360 FUN_140003360 (size=35) ----

void FUN_140003360(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003490(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003390 FUN_140003390 (size=6) ----

void FUN_140003390(void)

{
  return;
}

// ---- 0x1400033A0 FUN_1400033a0 (size=39) ----

void FUN_1400033a0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003490(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_1400033d0(param_1);
  }
  return;
}

// ---- 0x1400033D0 FUN_1400033d0 (size=49) ----

void FUN_1400033d0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003320((undefined8 *)&DAT_1400051e0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003410 FUN_140003410 (size=39) ----

void FUN_140003410(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003490(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003440(param_1);
  }
  return;
}

// ---- 0x140003440 FUN_140003440 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003440(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003320(&DAT_140007218);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003490 FUN_140003490 (size=107) ----

bool FUN_140003490(undefined *param_1)

{
  return param_1 == &DAT_140005480;
}

// ---- 0x140003500 FUN_140003500 (size=37) ----

undefined8 FUN_140003500(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140007218;
  LOCK();
  DAT_140007218 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x140003530 FUN_140003530 (size=63) ----

void FUN_140003530(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003670((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003490(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003570 FUN_140003570 (size=69) ----

void FUN_140003570(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003670((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003490(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x1400035D0 FUN_1400035d0 (size=73) ----

void FUN_1400035d0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003670((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003490(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_1400033d0(param_1);
    }
  }
  return;
}

// ---- 0x140003620 FUN_140003620 (size=73) ----

void FUN_140003620(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003670((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003490(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003440(param_1);
    }
  }
  return;
}

// ---- 0x140003670 FUN_140003670 (size=105) ----

bool FUN_140003670(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005480 + param_2));
}

// ---- 0x1400036E0 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003320(&PTR__guard_check_icall_1400051b8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x140003730 FUN_140003730 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x0001400039ca) */
/* WARNING: Removing unreachable block (ram,0x000140003995) */
/* WARNING: Removing unreachable block (ram,0x000140003927) */
/* WARNING: Removing unreachable block (ram,0x00014000382c) */
/* WARNING: Removing unreachable block (ram,0x000140003749) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140003730(void)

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
  
  local_18 = DAT_140007140 ^ (ulonglong)local_68;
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
    _DAT_140007108 = 0x8000;
    _DAT_140007110 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140007220 = DAT_140007220 | 1;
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
      DAT_140007220 = DAT_140007220 | 2;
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
  _DAT_140007100 = 1;
  DAT_140007104 = 2;
  uVar4 = DAT_140007118 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140007100 = 2;
    DAT_140007104 = 6;
    uVar4 = DAT_140007118 & 0xffffffffffffffee;
  }
  DAT_140007118 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140007100 = 3;
      uVar3 = DAT_140007104 | 8;
      uVar4 = DAT_140007118;
      if ((local_60 & 0x20) != 0) {
        _DAT_140007100 = 5;
        uVar3 = DAT_140007104 | 0x28;
        uVar4 = DAT_140007118 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140007100 = 6;
          uVar3 = DAT_140007104 | 0x68;
          uVar4 = DAT_140007118 & 0xffffffffffffffd9;
        }
      }
      DAT_140007118 = uVar4;
      DAT_140007104 = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_140007118 = DAT_140007118 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140007224 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_140007118 = DAT_140007118 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_140007118 = DAT_140007118 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_140007118 = DAT_140007118 & 0xffffffffffffff7f;
    }
  }
  FUN_140003da0(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140003C20 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140007190 != 0;
}

// ---- 0x140003C50 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003C90 __GSHandlerCheckCommon (size=249) ----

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
  FUN_140003da0(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140003DA0 FUN_140003da0 (size=43) ----

void FUN_140003da0(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_140007140) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140003F40 FUN_140003f40 (size=3) ----

undefined1 FUN_140003f40(void)

{
  return 1;
}

// ---- 0x140003F50 FUN_140003f50 (size=3) ----

undefined1 FUN_140003f50(void)

{
  return 1;
}

// ---- 0x140003F60 FUN_140003f60 (size=3) ----

undefined1 FUN_140003f60(void)

{
  return 1;
}

// ---- 0x140003F70 FUN_140003f70 (size=7) ----

undefined1 FUN_140003f70(void)

{
  return 1;
}

// ---- 0x140003F80 FUN_140003f80 (size=7) ----

undefined1 FUN_140003f80(void)

{
  return 1;
}

// ---- 0x140003F90 FUN_140003f90 (size=3) ----

undefined8 FUN_140003f90(void)

{
  return 0;
}

// ---- 0x140003FB0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003fb0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003FE0 FUN_140003fe0 (size=47) ----

void FUN_140003fe0(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x140004010 FUN_140004010 (size=60) ----

undefined4 FUN_140004010(undefined8 param_1,longlong param_2)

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
