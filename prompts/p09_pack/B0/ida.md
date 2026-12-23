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

- Program: `p09_pack`
- Variant: `B0`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p09_pack / B0

## File
- binary: `p09_pack.exe`
- sha256: `d77cd7bb23cbda62d03dd2ba40edfb49a363d303dcd92a9a7e7ac0147ee6aafa`
- size: 22528 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x3030 (VA 0x140003030)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x39ED | 0x3A00 | 5.547 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x113A | 0x1200 | 3.941 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x1B8 | 0x200 | 1.603 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x3A8 | 0x400 | 3.822 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x2C | 0x200 | 0.652 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`, `QueryPerformanceCounter`
- **VCRUNTIME140D.dll** (6): `memset`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (36): `free`, `malloc`, `__acrt_iob_func`, `_fileno`, `fread`, `fwrite`, `puts`, `realloc`, `strcmp`, `_setmode`, `_seh_filter_exe`, `_set_app_type`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x1400070C0)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

113 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005038 | .rdata | ascii | `x]` |
| 0x140005048 | .rdata | ascii | `J^` |
| 0x140005050 | .rdata | ascii | `T^` |
| 0x140005058 | .rdata | ascii | `l^` |
| 0x140005070 | .rdata | ascii | `@^` |
| 0x1400050C0 | .rdata | ascii | `$_` |
| 0x1400050C8 | .rdata | ascii | `._` |
| 0x1400050D0 | .rdata | ascii | `:_` |
| 0x1400050D8 | .rdata | ascii | `L_` |
| 0x1400050E0 | .rdata | ascii | `\\_` |
| 0x1400050E8 | .rdata | ascii | `p_` |
| 0x140005138 | .rdata | ascii | `"\`` |
| 0x140005140 | .rdata | ascii | `,\`` |
| 0x140005148 | .rdata | ascii | `6\`` |
| 0x140005150 | .rdata | ascii | `d\`` |
| 0x140005158 | .rdata | ascii | `z\`` |
| 0x140005198 | .rdata | ascii | ` a` |
| 0x1400051B8 | .rdata | ascii | `PI` |
| 0x1400051C0 | .rdata | ascii | `pI` |
| 0x1400051C8 | .rdata | ascii | `pI` |
| 0x1400051E8 | .rdata | ascii | `p-` |
| 0x140005208 | .rdata | ascii | `\`-` |
| 0x140005510 | .rdata | ascii | `HU` |
| 0x140005534 | .rdata | ascii | `%D` |
| 0x140005558 | .rdata | ascii | `\`G` |
| 0x1400059C4 | .rdata | ascii | `r5` |
| 0x1400059CC | .rdata | ascii | `r5` |
| 0x140005B88 | .rdata | ascii | `2^` |
| 0x140005BA0 | .rdata | ascii | `HP` |
| 0x140005BA4 | .rdata | ascii | `P\\` |
| 0x140005BB0 | .rdata | ascii | `,a` |
| 0x140005C08 | .rdata | ascii | `x]` |
| 0x140005C18 | .rdata | ascii | `J^` |
| 0x140005C20 | .rdata | ascii | `T^` |
| 0x140005C28 | .rdata | ascii | `l^` |
| 0x140005C40 | .rdata | ascii | `@^` |
| 0x140005C90 | .rdata | ascii | `$_` |
| 0x140005C98 | .rdata | ascii | `._` |
| 0x140005CA0 | .rdata | ascii | `:_` |
| 0x140005CA8 | .rdata | ascii | `L_` |
| 0x140005CB0 | .rdata | ascii | `\\_` |
| 0x140005CB8 | .rdata | ascii | `p_` |
| 0x140005D08 | .rdata | ascii | `"\`` |
| 0x140005D10 | .rdata | ascii | `,\`` |
| 0x140005D18 | .rdata | ascii | `6\`` |
| 0x140005D20 | .rdata | ascii | `d\`` |
| 0x140005D28 | .rdata | ascii | `z\`` |
| 0x140005D68 | .rdata | ascii | ` a` |
| 0x140005D7A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005D94 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005DAA | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005DC0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140005DDA | .rdata | ascii | `InitializeSListHead` |
| 0x140005DF0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005E0E | .rdata | ascii | `GetStartupInfoW` |
| 0x140005E20 | .rdata | ascii | `GetModuleHandleW` |
| 0x140005E32 | .rdata | ascii | `KERNEL32.dll` |
| 0x140005E42 | .rdata | ascii | `memcpy` |
| 0x140005E4C | .rdata | ascii | `memset` |
| 0x140005E56 | .rdata | ascii | `__C_specific_handler` |
| 0x140005E6E | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005E8E | .rdata | ascii | `__current_exception` |
| 0x140005EA4 | .rdata | ascii | `__current_exception_context` |
| 0x140005EC0 | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140005ED4 | .rdata | ascii | `free` |
| 0x140005EDC | .rdata | ascii | `malloc` |
| 0x140005EE6 | .rdata | ascii | `__acrt_iob_func` |
| 0x140005EF8 | .rdata | ascii | `_fileno` |
| 0x140005F02 | .rdata | ascii | `fread` |
| 0x140005F0A | .rdata | ascii | `fwrite` |
| 0x140005F14 | .rdata | ascii | `puts` |
| 0x140005F1C | .rdata | ascii | `realloc` |
| 0x140005F26 | .rdata | ascii | `strcmp` |
| 0x140005F30 | .rdata | ascii | `_setmode` |
| 0x140005F3C | .rdata | ascii | `_seh_filter_exe` |
| 0x140005F4E | .rdata | ascii | `_set_app_type` |
| 0x140005F5A | .rdata | utf16 | `e[` |
| 0x140005F5E | .rdata | ascii | `__setusermatherr` |
| 0x140005F72 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140005F8C | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140005FAE | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140005FD0 | .rdata | ascii | `_initterm` |
| 0x140005FDC | .rdata | ascii | `_initterm_e` |
| 0x140005FEA | .rdata | ascii | `exit` |
| 0x140005FF2 | .rdata | ascii | `_exit` |
| 0x140005FFA | .rdata | ascii | `_set_fmode` |
| 0x140006008 | .rdata | ascii | `__p___argc` |
| 0x140006016 | .rdata | ascii | `__p___argv` |
| 0x140006024 | .rdata | ascii | `_cexit` |
| 0x14000602E | .rdata | ascii | `_c_exit` |
| 0x140006038 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140006066 | .rdata | ascii | `_configthreadlocale` |
| 0x14000607C | .rdata | ascii | `_set_new_mode` |
| 0x140006088 | .rdata | utf16 | `eM` |
| 0x14000608C | .rdata | ascii | `__p__commode` |
| 0x14000609C | .rdata | ascii | `_seh_filter_dll` |
| 0x1400060AE | .rdata | ascii | `_initialize_onexit_table` |
| 0x1400060CA | .rdata | ascii | `_register_onexit_function` |
| 0x1400060E6 | .rdata | ascii | `_execute_onexit_table` |
| 0x1400060FE | .rdata | ascii | `_crt_atexit` |
| 0x14000610C | .rdata | ascii | `_crt_at_quick_exit` |
| 0x140006122 | .rdata | ascii | `terminate` |
| 0x14000612C | .rdata | ascii | `ucrtbased.dll` |
| 0x140007008 | .data | ascii | `ERR usage` |
| 0x140007018 | .data | ascii | `ERR mem` |
| 0x140007020 | .data | ascii | `ERR len` |
| 0x140007028 | .data | ascii | `ERR code` |
| 0x140007038 | .data | ascii | `ERR magic` |
| 0x140007048 | .data | ascii | `ERR trunc` |
| 0x140007058 | .data | ascii | `ERR len` |
| 0x140007060 | .data | ascii | `ERR code` |
| 0x140007070 | .data | ascii | `ERR mem` |
| 0x140007101 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  925d0000 00000000 a85d0000 00000000
140005010  be5d0000 00000000 d85d0000 00000000
140005020  ee5d0000 00000000 0c5e0000 00000000
140005030  1e5e0000 00000000 785d0000 00000000
140005040  00000000 00000000 4a5e0000 00000000
140005050  545e0000 00000000 6c5e0000 00000000
140005060  8c5e0000 00000000 a25e0000 00000000
140005070  405e0000 00000000 00000000 00000000
140005080  d25e0000 00000000 da5e0000 00000000
140005090  e45e0000 00000000 f65e0000 00000000
1400050A0  005f0000 00000000 085f0000 00000000
1400050B0  125f0000 00000000 1a5f0000 00000000
1400050C0  245f0000 00000000 2e5f0000 00000000
1400050D0  3a5f0000 00000000 4c5f0000 00000000
1400050E0  5c5f0000 00000000 705f0000 00000000
1400050F0  8a5f0000 00000000 ac5f0000 00000000
140005100  ce5f0000 00000000 da5f0000 00000000
140005110  e85f0000 00000000 f05f0000 00000000
140005120  f85f0000 00000000 06600000 00000000
140005130  14600000 00000000 22600000 00000000
140005140  2c600000 00000000 36600000 00000000
140005150  64600000 00000000 7a600000 00000000
140005160  8a600000 00000000 9a600000 00000000
140005170  ac600000 00000000 c8600000 00000000
140005180  e4600000 00000000 fc600000 00000000
140005190  0a610000 00000000 20610000 00000000
1400051A0  00000000 00000000 903c0040 01000000
1400051B0  903c0040 01000000 50490040 01000000
1400051C0  70490040 01000000 70490040 01000000
1400051D0  00000000 00000000 d6470040 01000000
1400051E0  00000000 00000000 702d0040 01000000
1400051F0  00000000 00000000 00000000 00000000
140005200  a02c0040 01000000 602d0040 01000000
140005210  00000000 00000000 00000000 00000000
140005220  00000000 00000000 00000000 00000000
140005230  00000000 00000000 00000000 00000000
140005240  40010000 00000000 00000000 00000000
140005250  00000000 00000000 00000000 00000000
140005260  00000000 00000000 00000000 00000000
140005270  00000000 00000000 00000000 00000000
140005280  00000000 00000000 00000000 00000000
140005290  00000000 00000000 c0700040 01000000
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
140005510  48550000 28000000 b0310000 f7310000
140005520  a7350000 ae3c0000 b53e0000 e0400000
140005530  0f440000 25440000 97440000 02450000
140005540  82450000 aa450000 00100000 401c0000
140005550  a02c0000 901a0000 60470000 46000000
140005560  e0480000 60000000 80490000 6d000000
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
1400058C0  00000000 00000000 011b0200 1b01b500
1400058D0  011b0200 1b015700 01180100 18e20000
1400058E0  011c0200 1c018b07 01110200 11011700
1400058F0  010d0100 0d220000 01120100 12620000
140005900  01090100 09a20000 010d0100 0de20000
140005910  01040100 04120000 01040100 04420000
140005920  01040100 04420000 01040100 04420000
140005930  01040100 04420000 01040100 04620000
140005940  01040100 04820000 01040100 04420000
140005950  01040100 04420000 01040100 04420000
140005960  09040100 04c20000 e2470000 01000000
140005970  d52d0000 1a2f0000 80490000 1a2f0000
140005980  01060200 06320250 01040100 04420000
140005990  01090100 09420000 01090100 09620000
1400059A0  01090100 09820000 01090100 09620000
1400059B0  09090100 09a20000 e2470000 01000000
1400059C0  0f350000 72350000 b0490000 72350000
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
140005B40  19150200 06b20230 f0450000 50000000
140005B50  01040100 04220000 01000000 00000000
140005B60  01000000 01130100 13a20000 01180100
140005B70  18420000 00000000 01000000 d05b0000
140005B80  00000000 00000000 325e0000 00500000
140005B90  185c0000 00000000 00000000 c05e0000
140005BA0  48500000 505c0000 00000000 00000000
140005BB0  2c610000 80500000 00000000 00000000
140005BC0  00000000 00000000 00000000 00000000
140005BD0  925d0000 00000000 a85d0000 00000000
140005BE0  be5d0000 00000000 d85d0000 00000000
140005BF0  ee5d0000 00000000 0c5e0000 00000000
140005C00  1e5e0000 00000000 785d0000 00000000
140005C10  00000000 00000000 4a5e0000 00000000
140005C20  545e0000 00000000 6c5e0000 00000000
140005C30  8c5e0000 00000000 a25e0000 00000000
140005C40  405e0000 00000000 00000000 00000000
140005C50  d25e0000 00000000 da5e0000 00000000
140005C60  e45e0000 00000000 f65e0000 00000000
140005C70  005f0000 00000000 085f0000 00000000
140005C80  125f0000 00000000 1a5f0000 00000000
140005C90  245f0000 00000000 2e5f0000 00000000
140005CA0  3a5f0000 00000000 4c5f0000 00000000
140005CB0  5c5f0000 00000000 705f0000 00000000
140005CC0  8a5f0000 00000000 ac5f0000 00000000
140005CD0  ce5f0000 00000000 da5f0000 00000000
140005CE0  e85f0000 00000000 f05f0000 00000000
140005CF0  f85f0000 00000000 06600000 00000000
140005D00  14600000 00000000 22600000 00000000
140005D10  2c600000 00000000 36600000 00000000
140005D20  64600000 00000000 7a600000 00000000
140005D30  8a600000 00000000 9a600000 00000000
140005D40  ac600000 00000000 c8600000 00000000
140005D50  e4600000 00000000 fc600000 00000000
140005D60  0a610000 00000000 20610000 00000000
140005D70  00000000 00000000 80045175 65727950
140005D80  6572666f 726d616e 6365436f 756e7465
140005D90  72004102 47657443 75727265 6e745072
140005DA0  6f636573 73496400 45024765 74437572
140005DB0  72656e74 54687265 61644964 00001903
140005DC0  47657453 79737465 6d54696d 65417346
140005DD0  696c6554 696d6500 9903496e 69746961
140005DE0  6c697a65 534c6973 74486561 6400b705
140005DF0  53657455 6e68616e 646c6564 45786365
140005E00  7074696f 6e46696c 74657200 00034765
140005E10  74537461 72747570 496e666f 5700a402
140005E20  4765744d 6f64756c 6548616e 646c6557
140005E30  00004b45 524e454c 33322e64 6c6c0000
140005E40  3c006d65 6d637079 00003e00 6d656d73
140005E50  65740000 08005f5f 435f7370 65636966
140005E60  69635f68 616e646c 65720000 25005f5f
140005E70  7374645f 74797065 5f696e66 6f5f6465
140005E80  7374726f 795f6c69 73740000 1b005f5f
140005E90  63757272 656e745f 65786365 7074696f
140005EA0  6e001c00 5f5f6375 7272656e 745f6578
140005EB0  63657074 696f6e5f 636f6e74 65787400
140005EC0  56435255 4e54494d 45313430 442e646c
140005ED0  6c008404 66726565 0000d804 6d616c6c
140005EE0  6f630000 35005f5f 61637274 5f696f62
140005EF0  5f66756e 63000501 5f66696c 656e6f00
140005F00  82046672 65616400 8b046677 72697465
140005F10  0000fc04 70757473 00000505 7265616c
140005F20  6c6f6300 29057374 72636d70 0000d402
140005F30  5f736574 6d6f6465 0000c302 5f736568
140005F40  5f66696c 7465725f 65786500 c6025f73
140005F50  65745f61 70705f74 79706500 5b005f5f
140005F60  73657475 7365726d 61746865 72720000
140005F70  b6005f63 6f6e6669 67757265 5f6e6172
140005F80  726f775f 61726776 00007101 5f696e69
140005F90  7469616c 697a655f 6e617272 6f775f65
140005FA0  6e766972 6f6e6d65 6e740000 3d015f67
140005FB0  65745f69 6e697469 616c5f6e 6172726f
140005FC0  775f656e 7669726f 6e6d656e 74007401
140005FD0  5f696e69 74746572 6d007501 5f696e69
140005FE0  74746572 6d5f6500 50046578 69740000
140005FF0  ea005f65 78697400 cb025f73 65745f66
140006000  6d6f6465 00004900 5f5f705f 5f5f6172
140006010  67630000 4a005f5f 705f5f5f 61726776
140006020  0000a400 5f636578 69740000 9f005f63
140006030  5f657869 7400b602 5f726567 69737465
140006040  725f7468 72656164 5f6c6f63 616c5f65
140006050  78655f61 74657869 745f6361 6c6c6261
140006060  636b0000 b5005f63 6f6e6669 67746872
140006070  6561646c 6f63616c 6500ce02 5f736574
140006080  5f6e6577 5f6d6f64 65004d00 5f5f705f
140006090  5f636f6d 6d6f6465 0000c202 5f736568
1400060A0  5f66696c 7465725f 646c6c00 72015f69
1400060B0  6e697469 616c697a 655f6f6e 65786974
1400060C0  5f746162 6c650000 b5025f72 65676973
1400060D0  7465725f 6f6e6578 69745f66 756e6374
1400060E0  696f6e00 e5005f65 78656375 74655f6f
1400060F0  6e657869 745f7461 626c6500 c2005f63
140006100  72745f61 74657869 7400c100 5f637274
140006110  5f61745f 71756963 6b5f6578 69740000
140006120  4b057465 726d696e 61746500 75637274
140006130  6261 7365642e 646c6c00
~~~

.data
~~~
140007000  63000000 64000000 45525220 75736167
140007010  65000000 00000000 45525220 6d656d00
140007020  45525220 6c656e00 45525220 636f6465
140007030  00000000 00000000 45525220 6d616769
140007040  63000000 00000000 45525220 7472756e
140007050  63000000 00000000 45525220 6c656e00
140007060  45525220 636f6465 00000000 00000000
140007070  45525220 6d656d00 00000000 00000000
140007080  ffffffff 01000000 01000000 02000000
140007090  00000800 00000000 00000002 00000000
1400070A0  ffffffff ffffffff 00000000 00000000
1400070B0  00000000 00000000 00000000 00000000
1400070C0  32a2df2d 992b0000 00000000 00000000
1400070D0  00000000 00000000 00000000 00000000
1400070E0  00000000 00000000 00000000 00000000
1400070F0  00000000 00000000 00000000 00000000
140007100  cd5d20d2 66d4ffff 00000000 00000000
140007110  01000000 00000000 00000000 00000000
140007120  00000000 00000000 00000000 00000000
140007130  00000000 00000000 00000000 00000000
140007140  00000000 00000000 00000000 00000000
140007150  00000000 00000000 00000000 00000000
140007160  00000000 00000000 00000000 00000000
140007170  00000000 00000000 00000000 00000000
140007180  00000000 00000000 00000000 00000000
140007190  00000000 00000000 00000000 00000000
1400071A0  00000000 00000000 00000000 00000000
1400071B0  00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400052B8 -> 1400051B8 "PI"  00000000 00000000
140005360 -> 1400051C0 "pI"  c8510040 01000000
140005368 -> 1400051C8 "pI"  d0510040 01000000
~~~

---

## CLI contract

# p09_pack — CLI contract

    p09_pack c
    p09_pack d

`c` reads raw bytes from stdin and writes a compressed stream to stdout.
`d` reads a compressed stream and writes the original bytes. Both modes
use binary I/O.

Exit 0 on success. Errors appear as a single line on stdout.

- 2 for `ERR usage`, `ERR magic` or `ERR trunc`
- 3 for `ERR len` or `ERR mem`
- 4 for `ERR code`

Example: `p09_pack d` with empty stdin prints `ERR trunc` and exits 2.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p09_pack
 * variant: B0
 * binary_sha256: d77cd7bb23cbda62d03dd2ba40edfb49a363d303dcd92a9a7e7ac0147ee6aafa
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=748) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  _BYTE *v5; // [rsp+28h] [rbp-580h]
  unsigned __int64 v6; // [rsp+30h] [rbp-578h]
  unsigned __int8 *Block; // [rsp+38h] [rbp-570h]
  unsigned __int64 i; // [rsp+48h] [rbp-560h]
  unsigned __int64 Size; // [rsp+50h] [rbp-558h]
  __int64 v10; // [rsp+58h] [rbp-550h]
  __int64 v11; // [rsp+68h] [rbp-540h]
  _QWORD v12[2]; // [rsp+78h] [rbp-530h] BYREF
  __int64 v13; // [rsp+88h] [rbp-520h]
  int v14; // [rsp+90h] [rbp-518h]
  _BYTE Src[256]; // [rsp+A0h] [rbp-508h] BYREF
  _DWORD v16[258]; // [rsp+1A0h] [rbp-408h] BYREF

  if ( a2 > 0x1000000 )
    return 3;
  Size = a2 + (a2 + 7) / 8 + 8;
  Block = (unsigned __int8 *)malloc(Size);
  if ( Block == nullptr )
    return 5;
  v6 = sub_140001CD0(a1, a2, Block, Size);
  sub_140002070(Block, v6, Src);
  if ( v6 != 0 )
    v10 = 2 * v6 + 2;
  else
    v10 = 0;
  v5 = malloc(v10 + 268);
  if ( v5 != nullptr )
  {
    *v5 = 68;
    v5[1] = 66;
    v5[2] = 72;
    v5[3] = 49;
    sub_140001C40(v5 + 4, (unsigned int)a2);
    sub_140001C40(v5 + 8, (unsigned int)v6);
    memcpy(v5 + 12, Src, 0x100u);
    v11 = 0;
    if ( v6 != 0 )
    {
      sub_1400024E0(Src, v16);
      v12[0] = v5 + 268;
      v12[1] = v10;
      v13 = 0;
      v14 = 0;
      for ( i = 0; i < v6; ++i )
        sub_140002750(v12, (unsigned int)v16[Block[i]], (unsigned __int8)Src[Block[i]]);
      v11 = (v14 != 0) + v13;
    }
    free(Block);
    *a3 = v5;
    *a4 = v11 + 268;
    return 0;
  }
  else
  {
    free(Block);
    return 5;
  }
}

// ---- 0x140001300 sub_140001300 (size=2235) ----
__int64 __fastcall sub_140001300(_BYTE *a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  unsigned int v5; // [rsp+20h] [rbp-298h]
  int j; // [rsp+24h] [rbp-294h]
  int k; // [rsp+24h] [rbp-294h]
  unsigned int v8; // [rsp+28h] [rbp-290h]
  int i; // [rsp+2Ch] [rbp-28Ch]
  int m; // [rsp+2Ch] [rbp-28Ch]
  unsigned int Size; // [rsp+30h] [rbp-288h]
  int Size_4; // [rsp+34h] [rbp-284h]
  unsigned int v13; // [rsp+38h] [rbp-280h]
  unsigned __int8 v14; // [rsp+3Ch] [rbp-27Ch]
  int v15; // [rsp+40h] [rbp-278h]
  unsigned __int8 *Block; // [rsp+48h] [rbp-270h]
  unsigned int v17; // [rsp+50h] [rbp-268h]
  int v18; // [rsp+54h] [rbp-264h]
  int ii; // [rsp+58h] [rbp-260h]
  int v20; // [rsp+5Ch] [rbp-25Ch]
  int v21; // [rsp+60h] [rbp-258h]
  unsigned int n; // [rsp+64h] [rbp-254h]
  int v23; // [rsp+68h] [rbp-250h]
  int v24; // [rsp+6Ch] [rbp-24Ch]
  int v25; // [rsp+70h] [rbp-248h]
  unsigned int jj; // [rsp+74h] [rbp-244h]
  _BYTE *v27; // [rsp+78h] [rbp-240h]
  unsigned __int8 v28; // [rsp+80h] [rbp-238h]
  unsigned int v29; // [rsp+84h] [rbp-234h]
  unsigned int v30; // [rsp+88h] [rbp-230h]
  unsigned int v31; // [rsp+8Ch] [rbp-22Ch]
  int v32; // [rsp+94h] [rbp-224h] BYREF
  int v33; // [rsp+98h] [rbp-220h]
  unsigned __int64 v34; // [rsp+A0h] [rbp-218h]
  _BYTE *v35; // [rsp+A8h] [rbp-210h]
  __int64 v36; // [rsp+B0h] [rbp-208h]
  unsigned __int64 v37; // [rsp+B8h] [rbp-200h]
  _BYTE *v38; // [rsp+C0h] [rbp-1F8h]
  __int64 v39; // [rsp+C8h] [rbp-1F0h]
  _QWORD v40[2]; // [rsp+D0h] [rbp-1E8h] BYREF
  __int64 v41; // [rsp+E0h] [rbp-1D8h]
  int v42; // [rsp+E8h] [rbp-1D0h]
  _DWORD v43[16]; // [rsp+F0h] [rbp-1C8h] BYREF
  _DWORD v44[16]; // [rsp+130h] [rbp-188h] BYREF
  _DWORD v45[82]; // [rsp+170h] [rbp-148h] BYREF

  Block = nullptr;
  v27 = nullptr;
  v20 = 0;
  v31 = 0;
  *a3 = 0;
  *a4 = 0;
  if ( a2 < 4 )
    return 2;
  if ( *a1 != 68 || a1[1] != 66 || a1[2] != 72 || a1[3] != 49 )
    return 1;
  if ( a2 < 0x10C )
    return 2;
  v13 = sub_140001BD0(a1 + 4);
  Size = sub_140001BD0(a1 + 8);
  if ( v13 > 0x1000000 )
    return 3;
  v36 = v13;
  v37 = ((unsigned __int64)v13 + 7) / 8 + 2LL * v13;
  if ( Size > v37 )
    return 3;
  v35 = a1 + 12;
  v38 = a1 + 268;
  v34 = a2 - 268;
  memset(v43, 0, sizeof(v43));
  memset(v44, 0, sizeof(v44));
  memset(v45, 0, 0x40u);
  for ( i = 0; i < 256; ++i )
  {
    v17 = (unsigned __int8)v35[i];
    if ( v17 > 0xF )
      return 4;
    if ( v35[i] != 0 )
    {
      ++v43[(unsigned __int8)v35[i]];
      ++v20;
      v31 = v17;
    }
  }
  if ( v20 != 0 )
  {
    v23 = 0;
    if ( Size == 0 )
      return 4;
    if ( v20 == 1 )
    {
      if ( v31 != 1 )
        return 4;
    }
    else
    {
      for ( j = 1; j <= 15; ++j )
        v23 += (1 << (15 - j)) * v43[j];
      if ( v23 > 0x8000 )
        return 4;
    }
    v24 = 0;
    v21 = 0;
    for ( k = 1; k <= 15; ++k )
    {
      v24 = 2 * (v43[k - 1] + v24);
      v44[k] = v24;
      v45[k] = v21;
      for ( m = 0; m < 256; ++m )
      {
        if ( (unsigned __int8)v35[m] == k )
          *((_BYTE *)&v45[16] + v21++) = m;
      }
    }
  }
  else if ( Size != 0 )
  {
    return 4;
  }
  if ( Size != 0 )
  {
    Block = (unsigned __int8 *)malloc(Size);
    if ( Block == nullptr )
      return 5;
    v40[0] = v38;
    v40[1] = v34;
    v41 = 0;
    v42 = 0;
    for ( n = 0; n < Size; ++n )
    {
      v18 = 0;
      v25 = -1;
      for ( Size_4 = 1; Size_4 <= 15; ++Size_4 )
      {
        if ( (unsigned int)sub_1400027B0(v40, &v32) == 0 )
        {
          free(Block);
          return 2;
        }
        v18 = v32 | (2 * v18);
        if ( (int)v43[Size_4] > 0 && v18 >= v44[Size_4] && v18 - v44[Size_4] < v43[Size_4] )
        {
          v25 = *((unsigned __int8 *)&v45[16] + v18 - v44[Size_4] + v45[Size_4]);
          break;
        }
      }
      if ( v25 < 0 )
      {
        free(Block);
        return 4;
      }
      Block[n] = v25;
    }
    v39 = (v42 != 0) + v41;
    if ( v39 != v34 )
    {
      free(Block);
      return 3;
    }
  }
  else if ( a2 != 268 )
  {
    return 3;
  }
  if ( v13 == 0 || (v27 = malloc(v13)) != nullptr )
  {
    v5 = 0;
    v8 = 0;
    v15 = 0;
    while ( v5 < Size && v15 == 0 )
    {
      v14 = Block[v5++];
      for ( ii = 0; ii < 8 && v5 < Size; ++ii )
      {
        if ( ((0x80u >> ii) & v14) != 0 )
        {
          if ( v8 >= v13 )
          {
            v15 = 1;
            break;
          }
          v27[v8++] = Block[v5++];
        }
        else
        {
          if ( v5 + 2 > Size )
          {
            v15 = 1;
            break;
          }
          v33 = Block[v5];
          v28 = Block[v5 + 1];
          v5 += 2;
          v30 = (((v28 & 0xF) << 8) | v33) + 1;
          v29 = (v28 >> 4) + 3;
          if ( v30 > v8 || v29 + v8 > v13 )
          {
            v15 = 1;
            break;
          }
          for ( jj = 0; jj < v29; ++jj )
          {
            v27[v8] = v27[v8 - v30];
            ++v8;
          }
        }
      }
      if ( ii == 0 )
        v15 = 1;
    }
    if ( v15 == 0 && v5 == Size && v8 == v13 )
    {
      free(Block);
      *a3 = v27;
      *a4 = v13;
      return 0;
    }
    else
    {
      free(Block);
      free(v27);
      return 3;
    }
  }
  else
  {
    free(Block);
    return 5;
  }
}

// ---- 0x140001BD0 sub_140001BD0 (size=93) ----
__int64 __fastcall sub_140001BD0(unsigned __int16 *a1)
{
  return (*((unsigned __int8 *)a1 + 3) << 24) | (*((unsigned __int8 *)a1 + 2) << 16) | (unsigned int)*a1;
}

// ---- 0x140001C40 sub_140001C40 (size=123) ----
__int64 __fastcall sub_140001C40(__int64 a1, unsigned int a2)
{
  *(_BYTE *)a1 = a2;
  *(_WORD *)(a1 + 1) = a2 >> 8;
  *(_BYTE *)(a1 + 3) = HIBYTE(a2);
  return HIBYTE(a2);
}

// ---- 0x140001CD0 sub_140001CD0 (size=910) ----
unsigned __int64 __fastcall sub_140001CD0(__int64 a1, unsigned __int64 a2, __int64 a3, unsigned __int64 a4)
{
  unsigned __int64 v5; // [rsp+0h] [rbp-78h]
  unsigned __int64 v6; // [rsp+0h] [rbp-78h]
  int v7; // [rsp+8h] [rbp-70h]
  int v8; // [rsp+Ch] [rbp-6Ch]
  unsigned __int64 v9; // [rsp+10h] [rbp-68h]
  unsigned __int64 j; // [rsp+18h] [rbp-60h]
  unsigned __int64 i; // [rsp+28h] [rbp-50h]
  unsigned __int64 v12; // [rsp+30h] [rbp-48h]
  unsigned __int64 v13; // [rsp+38h] [rbp-40h]
  unsigned __int64 v14; // [rsp+40h] [rbp-38h]
  unsigned __int64 v15; // [rsp+58h] [rbp-20h]
  __int16 v16; // [rsp+60h] [rbp-18h]

  v9 = 0;
  v5 = 0;
  v14 = 0;
  v8 = 0;
  v7 = 0;
  while ( v9 < a2 )
  {
    v13 = 0;
    v16 = 0;
    if ( v9 >= 0x1000 )
      v15 = 4096;
    else
      v15 = v9;
    v12 = a2 - v9;
    if ( a2 - v9 > 0x12 )
      v12 = 18;
    if ( v12 >= 3 )
    {
      for ( i = 1; i <= v15; ++i )
      {
        for ( j = 0; j < v12 && *(unsigned __int8 *)(a1 + j + v9 - i) == *(unsigned __int8 *)(a1 + j + v9); ++j )
          ;
        if ( j > v13 )
        {
          v13 = j;
          v16 = i;
          if ( j == v12 )
            break;
        }
      }
    }
    if ( v13 < 3 )
    {
      if ( v7 == 0 )
      {
        if ( v5 >= a4 )
          return 0;
        v14 = v5++;
        v8 = 0;
      }
      v8 |= 0x80u >> v7;
      if ( v5 >= a4 )
        return 0;
      *(_BYTE *)(v5 + a3) = *(_BYTE *)(v9 + a1);
      ++v5;
      ++v9;
    }
    else
    {
      if ( v7 == 0 )
      {
        if ( v5 >= a4 )
          return 0;
        v14 = v5++;
        v8 = 0;
      }
      if ( v5 + 2 > a4 )
        return 0;
      *(_BYTE *)(v5 + a3) = v16 - 1;
      v6 = v5 + 1;
      *(_BYTE *)(v6 + a3) = (16 * ((v13 - 3) & 0xF)) | ((unsigned __int16)(v16 - 1) >> 8) & 0xF;
      v5 = v6 + 1;
      v9 += v13;
    }
    if ( ++v7 == 8 )
    {
      *(_BYTE *)(v14 + a3) = v8;
      v7 = 0;
    }
  }
  if ( v7 != 0 )
    *(_BYTE *)(v14 + a3) = v8;
  return v5;
}

// ---- 0x140002070 sub_140002070 (size=1121) ----
__int64 __fastcall sub_140002070(__int64 a1, unsigned int a2, void *a3)
{
  __int64 result; // rax
  int j; // [rsp+20h] [rbp-3C38h]
  int k; // [rsp+20h] [rbp-3C38h]
  int m; // [rsp+20h] [rbp-3C38h]
  int n; // [rsp+20h] [rbp-3C38h]
  int jj; // [rsp+20h] [rbp-3C38h]
  int v9; // [rsp+24h] [rbp-3C34h]
  int i; // [rsp+28h] [rbp-3C30h]
  _DWORD v11[3]; // [rsp+28h] [rbp-3C30h]
  int v12; // [rsp+34h] [rbp-3C24h]
  int v13; // [rsp+38h] [rbp-3C20h]
  int v14; // [rsp+3Ch] [rbp-3C1Ch]
  int ii; // [rsp+40h] [rbp-3C18h]
  int v16; // [rsp+44h] [rbp-3C14h]
  _QWORD v17[1921]; // [rsp+50h] [rbp-3C08h] BYREF

  v9 = 0;
  v12 = 0;
  v14 = 0;
  v16 = 0;
  memset(a3, 0, 0x100u);
  memset(v17, 0, 0x800u);
  for ( i = 0; ; ++i )
  {
    result = a2;
    if ( i >= (int)a2 )
      break;
    ++v17[*(unsigned __int8 *)(a1 + i)];
  }
  for ( j = 0; j < 256; ++j )
  {
    if ( v17[j] != 0 )
      ++v14;
    result = (unsigned int)(j + 1);
  }
  if ( v14 != 0 )
  {
    if ( v14 == 1 )
    {
      for ( k = 0; k < 256; ++k )
      {
        if ( v17[k] != 0 )
        {
          *((_BYTE *)a3 + k) = 1;
          return k;
        }
        result = (unsigned int)(k + 1);
      }
    }
    else
    {
      for ( m = 0; m < 256; ++m )
      {
        if ( v17[m] != 0 )
        {
          v17[3 * v9 + 384] = v17[m];
          LODWORD(v17[3 * v9 + 385]) = -1;
          HIDWORD(v17[3 * v9 + 385]) = -1;
          LODWORD(v17[3 * v9 + 386]) = -1;
          *((_DWORD *)&v17[256] + m) = v9++;
          ++v12;
        }
        result = (unsigned int)(m + 1);
      }
      while ( v12 > 1 )
      {
        v11[2] = -1;
        *(_QWORD *)v11 = 0xFFFFFFFF00000000uLL;
        while ( v11[0] < v9 )
        {
          if ( LODWORD(v17[3 * v11[0] + 386]) == -1 )
          {
            if ( v11[1] >= 0 && v17[3 * v11[0] + 384] >= v17[3 * v11[1] + 384] )
            {
              if ( v11[2] < 0 || v17[3 * v11[0] + 384] < v17[3 * v11[2] + 384] )
                v11[2] = v11[0];
            }
            else
            {
              *(_QWORD *)&v11[1] = *(_QWORD *)v11;
            }
          }
          ++v11[0];
        }
        v17[3 * v9 + 384] = v17[3 * v11[2] + 384] + v17[3 * v11[1] + 384];
        LODWORD(v17[3 * v9 + 385]) = v11[1];
        HIDWORD(v17[3 * v9 + 385]) = v11[2];
        LODWORD(v17[3 * v9 + 386]) = -1;
        LODWORD(v17[3 * v11[1] + 386]) = v9;
        LODWORD(v17[3 * v11[2] + 386]) = v9++;
        result = (unsigned int)--v12;
      }
      for ( n = 0; n < 256; ++n )
      {
        if ( v17[n] != 0 )
        {
          v13 = 0;
          for ( ii = *((_DWORD *)&v17[256] + n); LODWORD(v17[3 * ii + 386]) != -1; ii = v17[3 * ii + 386] )
            ++v13;
          *((_BYTE *)a3 + n) = v13;
          if ( v13 > v16 )
            v16 = v13;
        }
        result = (unsigned int)(n + 1);
      }
      if ( v16 > 15 )
      {
        for ( jj = 0; jj < 256; ++jj )
        {
          if ( v17[jj] != 0 )
            *((_BYTE *)a3 + jj) = 8;
          result = (unsigned int)(jj + 1);
        }
      }
    }
  }
  return result;
}

// ---- 0x1400024E0 sub_1400024E0 (size=398) ----
unsigned __int64 __fastcall sub_1400024E0(__int64 a1, __int64 a2)
{
  unsigned __int64 result; // rax
  int i; // [rsp+20h] [rbp-98h]
  int k; // [rsp+20h] [rbp-98h]
  int j; // [rsp+24h] [rbp-94h]
  int v6; // [rsp+28h] [rbp-90h]
  _DWORD v7[16]; // [rsp+30h] [rbp-88h] BYREF
  _DWORD v8[18]; // [rsp+70h] [rbp-48h] BYREF

  v6 = 0;
  memset(v8, 0, 0x40u);
  result = (unsigned __int64)memset(v7, 0, sizeof(v7));
  for ( i = 0; i < 256; ++i )
  {
    if ( *(_BYTE *)(a1 + i) != 0 )
      ++v8[*(unsigned __int8 *)(a1 + i)];
    result = (unsigned int)(i + 1);
  }
  for ( j = 1; j <= 15; ++j )
  {
    v6 = 2 * (v8[j - 1] + v6);
    v7[j] = v6;
    result = (unsigned int)(j + 1);
  }
  for ( k = 0; k < 256; ++k )
  {
    if ( *(_BYTE *)(a1 + k) != 0 )
      *(_DWORD *)(a2 + 4LL * k) = v7[*(unsigned __int8 *)(a1 + k)]++;
    else
      *(_DWORD *)(a2 + 4LL * k) = 0;
    result = (unsigned int)(k + 1);
  }
  return result;
}

// ---- 0x140002680 sub_140002680 (size=197) ----
__int64 __fastcall sub_140002680(__int64 a1, int a2)
{
  __int64 result; // rax

  if ( *(_DWORD *)(a1 + 24) == 0 )
    *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) = 0;
  if ( a2 != 0 )
    *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) |= 0x80u >> *(_DWORD *)(a1 + 24);
  ++*(_DWORD *)(a1 + 24);
  result = a1;
  if ( *(_DWORD *)(a1 + 24) == 8 )
  {
    *(_DWORD *)(a1 + 24) = 0;
    result = *(_QWORD *)(a1 + 16) + 1LL;
    *(_QWORD *)(a1 + 16) = result;
  }
  return result;
}

// ---- 0x140002750 sub_140002750 (size=83) ----
__int64 __fastcall sub_140002750(__int64 a1, unsigned int a2, int a3)
{
  __int64 result; // rax
  int i; // [rsp+20h] [rbp-18h]

  result = (unsigned int)(a3 - 1);
  for ( i = a3 - 1; i >= 0; --i )
  {
    sub_140002680(a1, (a2 >> i) & 1);
    result = (unsigned int)(i - 1);
  }
  return result;
}

// ---- 0x1400027B0 sub_1400027B0 (size=150) ----
__int64 __fastcall sub_1400027B0(__int64 a1, int *a2)
{
  if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8) )
    return 0;
  *a2 = ((int)*(unsigned __int8 *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) >> (7 - *(_BYTE *)(a1 + 24))) & 1;
  if ( ++*(_DWORD *)(a1 + 24) == 8 )
  {
    *(_DWORD *)(a1 + 24) = 0;
    ++*(_QWORD *)(a1 + 16);
  }
  return 1;
}

// ---- 0x140002850 sub_140002850 (size=274) ----
char *__fastcall sub_140002850(_QWORD *a1)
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

// ---- 0x140002970 sub_140002970 (size=707) ----
__int64 __fastcall sub_140002970(int a1, __int64 a2)
{
  FILE *v3; // rax
  int v4; // eax
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  unsigned int v8; // [rsp+20h] [rbp-58h]
  int v9; // [rsp+28h] [rbp-50h]
  char *Buffer; // [rsp+30h] [rbp-48h]
  char *Block; // [rsp+40h] [rbp-38h]
  unsigned __int64 v12; // [rsp+48h] [rbp-30h] BYREF
  size_t ElementCount; // [rsp+50h] [rbp-28h] BYREF
  void *v14; // [rsp+58h] [rbp-20h] BYREF
  BOOL v15; // [rsp+60h] [rbp-18h]

  v12 = 0;
  ElementCount = 0;
  v14 = nullptr;
  if ( a1 != 2 || strcmp(*(const char **)(a2 + 8), Str2) != 0 && strcmp(*(const char **)(a2 + 8), aD) != 0 )
  {
    puts(::Buffer);
    return 2;
  }
  v3 = __acrt_iob_func(0);
  v4 = _fileno(v3);
  _setmode(v4, 0x8000);
  v5 = __acrt_iob_func(1u);
  v6 = _fileno(v5);
  _setmode(v6, 0x8000);
  v15 = **(char **)(a2 + 8) == 99;
  Block = sub_140002850(&v12);
  if ( Block == nullptr )
  {
    puts(aErrMem);
    return 3;
  }
  if ( v15 )
  {
    if ( v12 > 0x1000000 )
    {
      free(Block);
      puts(aErrLen);
      return 3;
    }
    v9 = sub_140001000((__int64)Block, v12, &v14, &ElementCount);
  }
  else
  {
    v9 = sub_140001300(Block, v12, &v14, &ElementCount);
  }
  free(Block);
  if ( v9 != 0 )
  {
    Buffer = aErrCode;
    v8 = 4;
    if ( v9 == 1 )
    {
      v8 = 2;
      puts(aErrMagic);
    }
    else if ( v9 == 2 )
    {
      v8 = 2;
      puts(aErrTrunc);
    }
    else if ( v9 == 3 )
    {
      v8 = 3;
      puts(aErrLen_0);
    }
    else if ( v9 == 4 )
    {
      v8 = 4;
      puts(aErrCode_0);
    }
    else
    {
      if ( v9 == 5 )
      {
        Buffer = aErrMem_0;
        v8 = 3;
      }
      puts(Buffer);
    }
    return v8;
  }
  else
  {
    if ( ElementCount != 0 )
    {
      v7 = __acrt_iob_func(1u);
      fwrite(v14, 1u, ElementCount, v7);
    }
    free(v14);
    return 0;
  }
}

// ---- 0x140002CA0 sub_140002CA0 (size=188) ----
__int64 sub_140002CA0()
{
  int v0; // eax

  sub_140002FD0();
  sub_140003010();
  sub_140002FF0();
  if ( (unsigned __int8)sub_1400033E0(1) == 0 )
    _report_securityfailure(7);
  sub_140003BF0();
  sub_1400036C0(sub_140003C40);
  if ( (unsigned int)sub_140002F60() != 0 )
    _report_securityfailure(7);
  sub_1400038A0();
  if ( (unsigned int)sub_140003980() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140003890();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_1400038E0() != 0 )
    sub_140002F80();
  sub_140003A60();
  if ( (unsigned int)sub_140003A50() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x140002D60 sub_140002D60 (size=16) ----
__int64 sub_140002D60()
{
  sub_140003930();
  return 0;
}

// ---- 0x140002D70 sub_140002D70 (size=27) ----
int sub_140002D70()
{
  int v0; // eax

  sub_140003B20();
  v0 = sub_140003880();
  return set_new_mode(v0);
}

// ---- 0x140002DB0 sub_140002DB0 (size=422) ----
__int64 sub_140002DB0()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140003390(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_1400031C0();
  if ( dword_140007120 == 1 )
    _report_securityfailure(7);
  if ( dword_140007120 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_140007120 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_1400051E0, (_PVFV *)&qword_1400051F0);
    dword_140007120 = 2;
  }
  sub_140003580(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_1400039B0();
  if ( *v5 != nullptr && (unsigned __int8)sub_1400034F0(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_1400039C0();
  if ( *v6 != nullptr && (unsigned __int8)sub_1400034F0(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002F90();
  if ( (unsigned __int8)sub_140003A70() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_1400035B0(v1, 0);
  return Code;
}

// ---- 0x140002F60 sub_140002F60 (size=21) ----
errno_t sub_140002F60()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_140003850();
  return configure_narrow_argv(v0);
}

// ---- 0x140002F80 sub_140002F80 (size=14) ----
int sub_140002F80()
{
  return initialize_narrow_environment();
}

// ---- 0x140002F90 sub_140002F90 (size=62) ----
__int64 sub_140002F90()
{
  int v1; // [rsp+20h] [rbp-28h]
  char **v2; // [rsp+30h] [rbp-18h]

  get_initial_narrow_environment();
  v2 = *_p___argv();
  v1 = *_p___argc();
  return sub_140002970(v1, (__int64)v2);
}

// ---- 0x140002FD0 sub_140002FD0 (size=20) ----
void sub_140002FD0()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002FF0 sub_140002FF0 (size=29) ----
int *sub_140002FF0()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_140003860();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x140003010 sub_140003010 (size=22) ----
errno_t sub_140003010()
{
  int v0; // eax

  v0 = sub_140003870();
  return set_fmode(v0);
}

// ---- 0x140003050 sub_140003050 (size=198) ----
__int64 __fastcall sub_140003050(__int64 a1, unsigned __int64 a2)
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

// ---- 0x140003120 sub_140003120 (size=138) ----
bool __fastcall sub_140003120(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x1400031B0 sub_1400031B0 (size=10) ----
_TEB *sub_1400031B0()
{
  return NtCurrentTeb();
}

// ---- 0x1400031C0 sub_1400031C0 (size=98) ----
char sub_1400031C0()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_1400045C0() == 0 )
    return 0;
  StackBase = sub_1400031B0()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_140007128, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x140003230 sub_140003230 (size=47) ----
char sub_140003230()
{
  if ( (unsigned int)sub_1400045C0() != 0 )
  {
    sub_1400040D0();
  }
  else
  {
    if ( sub_140002F60() != 0 )
      return 0;
    sub_140002F80();
  }
  return 1;
}

// ---- 0x140003260 sub_140003260 (size=29) ----
bool sub_140003260()
{
  return (unsigned __int8)sub_1400033E0(0) != 0;
}

// ---- 0x140003280 sub_140003280 (size=48) ----
char sub_140003280()
{
  if ( (unsigned __int8)sub_1400048F0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_1400048F0() != 0 )
    return 1;
  sub_140004900();
  return 0;
}

// ---- 0x1400032B0 sub_1400032B0 (size=21) ----
char sub_1400032B0()
{
  sub_140004900();
  sub_140004900();
  return 1;
}

// ---- 0x1400032D0 sub_1400032D0 (size=102) ----
int __fastcall sub_1400032D0(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_1400045C0() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x140003340 sub_140003340 (size=48) ----
void sub_140003340()
{
  if ( (unsigned int)sub_1400045C0() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_140004930() == 0 )
  {
    cexit();
  }
}

// ---- 0x140003370 sub_140003370 (size=22) ----
__int64 sub_140003370()
{
  __int64 v0; // rcx

  sub_140004920(0);
  return sub_140004920(v0);
}

// ---- 0x140003390 sub_140003390 (size=74) ----
char __fastcall sub_140003390(int a1)
{
  if ( a1 == 0 )
    byte_140007130 = 1;
  sub_1400040D0();
  if ( (unsigned __int8)sub_1400048E0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_1400048E0() != 0 )
    return 1;
  sub_140004910(0);
  return 0;
}

// ---- 0x1400033E0 sub_1400033E0 (size=261) ----
char __fastcall sub_1400033E0(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_140007131 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_1400045C0() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_140007150 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_140007150) != 0 )
      return 0;
  }
  byte_140007131 = 1;
  return 1;
}

// ---- 0x1400034F0 sub_1400034F0 (size=139) ----
bool __fastcall sub_1400034F0(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_140003120(0x140000000LL) )
    return false;
  v2 = sub_140003050(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140003580 sub_140003580 (size=47) ----
__int64 __fastcall sub_140003580(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_1400045C0();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_140007128, 0);
  }
  return result;
}

// ---- 0x1400035B0 sub_1400035B0 (size=63) ----
char __fastcall sub_1400035B0(unsigned __int8 a1, char a2)
{
  if ( byte_140007130 != 0 && a2 != 0 )
    return 1;
  sub_140004910(a1);
  sub_140004910(a1);
  return 1;
}

// ---- 0x1400035F0 sub_1400035F0 (size=125) ----
void (__cdecl *__fastcall sub_1400035F0(void (__cdecl *a1)()))()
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

// ---- 0x140003670 sub_140003670 (size=75) ----
int __fastcall sub_140003670(void (__cdecl *a1)())
{
  if ( stru_140007150._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_140007150, (_onexit_t)a1);
}

// ---- 0x1400036C0 sub_1400036C0 (size=51) ----
__int64 __fastcall sub_1400036C0(void (__cdecl *a1)())
{
  if ( sub_1400035F0(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x140003840 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x140003850 sub_140003850 (size=6) ----
__int64 sub_140003850()
{
  return 1;
}

// ---- 0x140003860 sub_140003860 (size=3) ----
__int64 sub_140003860()
{
  return 0;
}

// ---- 0x140003870 sub_140003870 (size=6) ----
__int64 sub_140003870()
{
  return 0x4000;
}

// ---- 0x140003880 sub_140003880 (size=3) ----
__int64 sub_140003880()
{
  return 0;
}

// ---- 0x140003890 sub_140003890 (size=3) ----
__int64 sub_140003890()
{
  return 0;
}

// ---- 0x1400038A0 sub_1400038A0 (size=23) ----
void sub_1400038A0()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x1400038C0 sub_1400038C0 (size=22) ----
__int64 sub_1400038C0()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x1400038E0 sub_1400038E0 (size=3) ----
char sub_1400038E0()
{
  return 1;
}

// ---- 0x1400038F0 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140003900 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x140003910 sub_140003910 (size=8) ----
void *sub_140003910()
{
  return &unk_140007180;
}

// ---- 0x140003920 sub_140003920 (size=8) ----
void *sub_140003920()
{
  return &unk_140007188;
}

// ---- 0x140003930 sub_140003930 (size=69) ----
__int64 sub_140003930()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140003910();
  *v1 |= 0x24uLL;
  v2 = sub_140003920();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140003980 sub_140003980 (size=37) ----
_BOOL8 sub_140003980()
{
  return dword_140007084 == 0;
}

// ---- 0x1400039B0 sub_1400039B0 (size=8) ----
void *sub_1400039B0()
{
  return &unk_1400071B0;
}

// ---- 0x1400039C0 sub_1400039C0 (size=8) ----
void *sub_1400039C0()
{
  return &unk_1400071A8;
}

// ---- 0x1400039D0 sub_1400039D0 (size=15) ----
void sub_1400039D0()
{
  dword_140007190 = 0;
}

// ---- 0x1400039EC nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x1400039F0 sub_1400039F0 (size=81) ----
__int64 sub_1400039F0()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x140003A50 sub_140003A50 (size=14) ----
__int64 sub_140003A50()
{
  return sub_140003B40();
}

// ---- 0x140003A60 sub_140003A60 (size=3) ----
__int64 sub_140003A60()
{
  return 0;
}

// ---- 0x140003A70 sub_140003A70 (size=166) ----
bool sub_140003A70()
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

// ---- 0x140003B20 sub_140003B20 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_140003B20()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x140003B40 sub_140003B40 (size=3) ----
__int64 sub_140003B40()
{
  return 0;
}

// ---- 0x140003B50 TopLevelExceptionFilter (size=155) ----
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

// ---- 0x140003BF0 sub_140003BF0 (size=66) ----
void __spoils<> sub_140003BF0()
{
  ;
}

// ---- 0x140003C40 sub_140003C40 (size=66) ----
void __spoils<> sub_140003C40()
{
  ;
}

// ---- 0x140003C90 sub_140003C90 (size=6) ----
void sub_140003C90()
{
  ;
}

// ---- 0x140003CA0 sub_140003CA0 (size=30) ----
__int64 __fastcall sub_140003CA0(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140003CC0 sub_140003CC0 (size=24) ----
__int64 __fastcall sub_140003CC0(__int64 a1)
{
  return sub_140003CA0(a1);
}

// ---- 0x140003CE0 sub_140003CE0 (size=29) ----
__int64 __fastcall sub_140003CE0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003E30(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x140003D00 sub_140003D00 (size=35) ----
__int64 __fastcall sub_140003D00(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003E30(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x140003D30 sub_140003D30 (size=6) ----
void sub_140003D30()
{
  ;
}

// ---- 0x140003D40 sub_140003D40 (size=39) ----
__int64 __fastcall sub_140003D40(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003E30(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003D70(a1);
  return result;
}

// ---- 0x140003D70 sub_140003D70 (size=49) ----
__int64 (__fastcall *__fastcall sub_140003D70(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003CC0((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003DB0 sub_140003DB0 (size=39) ----
__int64 __fastcall sub_140003DB0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003E30(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003DE0(a1);
  return result;
}

// ---- 0x140003DE0 sub_140003DE0 (size=66) ----
__int64 (__fastcall *__fastcall sub_140003DE0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003CC0((__int64)&unk_140007198);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003E30 sub_140003E30 (size=107) ----
_BOOL8 __fastcall sub_140003E30(void *a1)
{
  return a1 == &unk_140005480;
}

// ---- 0x140003EA0 sub_140003EA0 (size=37) ----
__int64 __fastcall sub_140003EA0(__int64 a1)
{
  return _InterlockedExchange64(&qword_140007198, a1);
}

// ---- 0x140003ED0 sub_140003ED0 (size=63) ----
__int64 __fastcall sub_140003ED0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140004010(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003E30(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x140003F10 sub_140003F10 (size=69) ----
__int64 __fastcall sub_140003F10(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140004010(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003E30(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x140003F60 sub_140003F60 (size=16) ----
void sub_140003F60()
{
  ;
}

// ---- 0x140003F70 sub_140003F70 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003F70(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140004010(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003E30(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003D70((__int64)a1);
  }
  return result;
}

// ---- 0x140003FC0 sub_140003FC0 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003FC0(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140004010(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003E30(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003DE0((__int64)a1);
  }
  return result;
}

// ---- 0x140004010 sub_140004010 (size=105) ----
_BOOL8 __fastcall sub_140004010(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140005480 + a2) > a3;
}

// ---- 0x140004080 sub_140004080 (size=55) ----
_BOOL8 sub_140004080()
{
  return sub_140003CC0((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140003C90;
}

// ---- 0x1400040C0 sub_1400040C0 (size=3) ----
__int64 sub_1400040C0()
{
  return 0;
}

// ---- 0x1400040D0 sub_1400040D0 (size=1261) ----
__int64 sub_1400040D0()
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
    qword_140007090 = 0x8000;
    qword_140007098 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_1400071A0 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_1400071A0 |= 2u;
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
  dword_140007088 = 1;
  dword_14000708C = 2;
  qword_1400070A0 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140007088 = 2;
    dword_14000708C |= 4u;
    qword_1400070A0 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x1400045C0 sub_1400045C0 (size=37) ----
_BOOL8 sub_1400045C0()
{
  return dword_140007110 != 0;
}

// ---- 0x14000476C nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140004777 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x14000478C nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x1400047A5 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x1400048E0 sub_1400048E0 (size=3) ----
char sub_1400048E0()
{
  return 1;
}

// ---- 0x1400048F0 sub_1400048F0 (size=3) ----
char sub_1400048F0()
{
  return 1;
}

// ---- 0x140004900 sub_140004900 (size=3) ----
char sub_140004900()
{
  return 1;
}

// ---- 0x140004910 sub_140004910 (size=7) ----
char sub_140004910()
{
  return 1;
}

// ---- 0x140004920 sub_140004920 (size=7) ----
char sub_140004920()
{
  return 1;
}

// ---- 0x140004930 sub_140004930 (size=3) ----
__int64 sub_140004930()
{
  return 0;
}

// ---- 0x140004950 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004970 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004980 sub_140004980 (size=48) ----
int __fastcall sub_140004980(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x1400049B0 sub_1400049B0 (size=61) ----
__int64 __fastcall sub_1400049B0(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
