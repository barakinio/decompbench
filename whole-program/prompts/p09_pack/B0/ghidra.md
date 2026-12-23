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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=748) ----

undefined8 FUN_140001000(longlong param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  size_t _Size;
  undefined8 uVar1;
  void *_Memory;
  ulonglong extraout_RAX;
  undefined1 *puVar2;
  undefined4 local_res10;
  uint local_568;
  ulonglong local_560;
  longlong local_550;
  longlong local_540;
  undefined1 *local_530;
  longlong local_528;
  longlong local_520;
  int local_518;
  byte local_508 [256];
  uint local_408 [258];
  
  if (param_2 < 0x1000001) {
    _Size = param_2 + 8 + (param_2 + 7) / 8;
    _Memory = malloc(_Size);
    if (_Memory == (void *)0x0) {
      uVar1 = 5;
    }
    else {
      FUN_140001cd0(param_1,param_2,(longlong)_Memory,_Size);
      FUN_140002070((longlong)_Memory,(int)extraout_RAX,local_508);
      if (extraout_RAX == 0) {
        local_550 = 0;
      }
      else {
        local_550 = extraout_RAX * 2 + 2;
      }
      puVar2 = (undefined1 *)malloc(local_550 + 0x10c);
      if (puVar2 == (undefined1 *)0x0) {
        free(_Memory);
        uVar1 = 5;
      }
      else {
        *puVar2 = 0x44;
        puVar2[1] = 0x42;
        puVar2[2] = 0x48;
        puVar2[3] = 0x31;
        local_res10 = (undefined4)param_2;
        FUN_140001c40(puVar2 + 4,local_res10);
        FUN_140001c40(puVar2 + 8,(int)extraout_RAX);
        memcpy(puVar2 + 0xc,local_508,0x100);
        local_540 = 0;
        if (extraout_RAX != 0) {
          FUN_1400024e0((longlong)local_508,(longlong)local_408);
          local_530 = puVar2 + 0x10c;
          local_528 = local_550;
          local_520 = 0;
          local_518 = 0;
          for (local_560 = 0; local_560 < extraout_RAX; local_560 = local_560 + 1) {
            FUN_140002750((longlong *)&local_530,local_408[*(byte *)((longlong)_Memory + local_560)]
                          ,(uint)local_508[*(byte *)((longlong)_Memory + local_560)]);
          }
          local_568 = (uint)(local_518 != 0);
          local_540 = local_520 + (int)local_568;
        }
        free(_Memory);
        *param_3 = puVar2;
        *param_4 = local_540 + 0x10c;
        uVar1 = 0;
      }
    }
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}

// ---- 0x140001300 FUN_140001300 (size=2235) ----

undefined8 FUN_140001300(char *param_1,ulonglong param_2,undefined8 *param_3,ulonglong *param_4)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined8 uVar8;
  uint local_298;
  uint local_294;
  uint local_290;
  int local_28c;
  int local_284;
  void *local_270;
  uint local_264;
  int local_260;
  int local_25c;
  int local_258;
  uint local_254;
  int local_250;
  int local_24c;
  uint local_248;
  uint local_244;
  void *local_240;
  uint local_22c;
  uint local_228;
  uint local_224;
  uint local_220;
  longlong local_218;
  char *local_210;
  ulonglong local_208;
  ulonglong local_200;
  char *local_1f8;
  longlong local_1f0;
  char *local_1e8;
  longlong local_1e0;
  longlong local_1d8;
  int local_1d0;
  int local_1c8 [16];
  int local_188 [16];
  int local_148 [16];
  byte abStack_108 [264];
  
  local_270 = (void *)0x0;
  local_240 = (void *)0x0;
  local_25c = 0;
  local_22c = 0;
  *param_3 = 0;
  *param_4 = 0;
  if (param_2 < 4) {
    uVar8 = 2;
  }
  else if ((((*param_1 == 'D') && (param_1[1] == 'B')) && (param_1[2] == 'H')) &&
          (param_1[3] == '1')) {
    if (param_2 < 0x10c) {
      uVar8 = 2;
    }
    else {
      uVar4 = FUN_140001bd0((undefined4 *)(param_1 + 4));
      uVar5 = FUN_140001bd0((undefined4 *)(param_1 + 8));
      if (uVar4 < 0x1000001) {
        local_208 = (ulonglong)uVar4;
        local_200 = ((ulonglong)uVar4 + 7) / 8 + local_208 * 2;
        if (local_200 < uVar5) {
          uVar8 = 3;
        }
        else {
          local_210 = param_1 + 0xc;
          local_1f8 = param_1 + 0x10c;
          local_218 = param_2 - 0x10c;
          memset(local_1c8,0,0x40);
          memset(local_188,0,0x40);
          memset(local_148,0,0x40);
          for (local_28c = 0; local_28c < 0x100; local_28c = local_28c + 1) {
            uVar6 = (uint)(byte)local_210[local_28c];
            if (0xf < uVar6) {
              return 4;
            }
            if (uVar6 != 0) {
              local_1c8[(int)uVar6] = local_1c8[(int)uVar6] + 1;
              local_25c = local_25c + 1;
              local_22c = uVar6;
            }
          }
          if (local_25c == 0) {
            if (uVar5 != 0) {
              return 4;
            }
          }
          else {
            local_250 = 0;
            if (uVar5 == 0) {
              return 4;
            }
            if (local_25c == 1) {
              if (local_22c != 1) {
                return 4;
              }
            }
            else {
              for (local_294 = 1; (int)local_294 < 0x10; local_294 = local_294 + 1) {
                local_250 = local_250 +
                            local_1c8[(int)local_294] * (1 << (0xfU - (char)local_294 & 0x1f));
              }
              if (0x8000 < local_250) {
                return 4;
              }
            }
            local_24c = 0;
            local_258 = 0;
            for (local_294 = 1; (int)local_294 < 0x10; local_294 = local_294 + 1) {
              local_24c = (local_24c + local_1c8[(int)(local_294 - 1)]) * 2;
              local_188[(int)local_294] = local_24c;
              local_148[(int)local_294] = local_258;
              for (local_28c = 0; local_28c < 0x100; local_28c = local_28c + 1) {
                if ((byte)local_210[local_28c] == local_294) {
                  abStack_108[local_258] = (byte)local_28c;
                  local_258 = local_258 + 1;
                }
              }
            }
          }
          if (uVar5 == 0) {
            if (local_218 != 0) {
              return 3;
            }
          }
          else {
            local_270 = malloc((ulonglong)uVar5);
            if (local_270 == (void *)0x0) {
              return 5;
            }
            local_1e8 = local_1f8;
            local_1e0 = local_218;
            local_1d8 = 0;
            local_1d0 = 0;
            for (local_254 = 0; local_254 < uVar5; local_254 = local_254 + 1) {
              local_264 = 0;
              local_248 = 0xffffffff;
              for (local_284 = 1; local_284 < 0x10; local_284 = local_284 + 1) {
                uVar8 = FUN_1400027b0((longlong *)&local_1e8,&local_224);
                if ((int)uVar8 == 0) {
                  free(local_270);
                  return 2;
                }
                local_264 = local_264 << 1 | local_224;
                if (((0 < local_1c8[local_284]) && (local_188[local_284] <= (int)local_264)) &&
                   ((int)(local_264 - local_188[local_284]) < local_1c8[local_284])) {
                  local_248 = (uint)abStack_108
                                    [(int)(local_148[local_284] + (local_264 - local_188[local_284])
                                          )];
                  break;
                }
              }
              if ((int)local_248 < 0) {
                free(local_270);
                return 4;
              }
              *(undefined1 *)((longlong)local_270 + (ulonglong)local_254) = (undefined1)local_248;
            }
            local_228 = (uint)(local_1d0 != 0);
            local_1f0 = local_1d8 + (int)local_228;
            if (local_1f0 != local_218) {
              free(local_270);
              return 3;
            }
          }
          if ((uVar4 == 0) || (local_240 = malloc((ulonglong)uVar4), local_240 != (void *)0x0)) {
            local_298 = 0;
            local_290 = 0;
            bVar3 = false;
            while ((local_298 < uVar5 && (!bVar3))) {
              bVar1 = *(byte *)((longlong)local_270 + (ulonglong)local_298);
              local_298 = local_298 + 1;
              local_260 = 0;
LAB_1400019b2:
              if ((7 < local_260) || (uVar5 <= local_298)) goto LAB_140001b3b;
              if (((uint)bVar1 & 0x80U >> ((byte)local_260 & 0x1f)) != 0) {
                if (uVar4 <= local_290) {
                  bVar3 = true;
                  goto LAB_140001b3b;
                }
                *(undefined1 *)((longlong)local_240 + (ulonglong)local_290) =
                     *(undefined1 *)((longlong)local_270 + (ulonglong)local_298);
                local_290 = local_290 + 1;
                local_298 = local_298 + 1;
LAB_1400019a8:
                local_260 = local_260 + 1;
                goto LAB_1400019b2;
              }
              if (local_298 + 2 <= uVar5) {
                local_220 = (uint)*(byte *)((longlong)local_270 + (ulonglong)local_298);
                bVar2 = *(byte *)((longlong)local_270 + (ulonglong)(local_298 + 1));
                local_298 = local_298 + 2;
                uVar6 = (local_220 | (bVar2 & 0xf) << 8) + 1;
                uVar7 = (bVar2 >> 4) + 3;
                if ((local_290 < uVar6) || (uVar4 < local_290 + uVar7)) {
                  bVar3 = true;
                  goto LAB_140001b3b;
                }
                for (local_244 = 0; local_244 < uVar7; local_244 = local_244 + 1) {
                  *(undefined1 *)((longlong)local_240 + (ulonglong)local_290) =
                       *(undefined1 *)((longlong)local_240 + (ulonglong)(local_290 - uVar6));
                  local_290 = local_290 + 1;
                }
                goto LAB_1400019a8;
              }
              bVar3 = true;
LAB_140001b3b:
              if (local_260 == 0) {
                bVar3 = true;
              }
            }
            if (((bVar3) || (local_298 != uVar5)) || (local_290 != uVar4)) {
              free(local_270);
              free(local_240);
              uVar8 = 3;
            }
            else {
              free(local_270);
              *param_3 = local_240;
              *param_4 = (ulonglong)uVar4;
              uVar8 = 0;
            }
          }
          else {
            free(local_270);
            uVar8 = 5;
          }
        }
      }
      else {
        uVar8 = 3;
      }
    }
  }
  else {
    uVar8 = 1;
  }
  return uVar8;
}

// ---- 0x140001BD0 FUN_140001bd0 (size=93) ----

undefined4 FUN_140001bd0(undefined4 *param_1)

{
  return *param_1;
}

// ---- 0x140001C40 FUN_140001c40 (size=123) ----

void FUN_140001c40(undefined1 *param_1,undefined4 param_2)

{
  *param_1 = (char)param_2;
  param_1[1] = (char)((uint)param_2 >> 8);
  param_1[2] = (char)((uint)param_2 >> 0x10);
  param_1[3] = (char)((uint)param_2 >> 0x18);
  return;
}

// ---- 0x140001CD0 FUN_140001cd0 (size=910) ----

ulonglong FUN_140001cd0(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_70;
  uint local_6c;
  ulonglong local_68;
  ulonglong local_60;
  ulonglong local_50;
  ulonglong local_48;
  ulonglong local_40;
  ulonglong local_38;
  undefined1 local_30;
  byte local_2c;
  ulonglong local_20;
  ulonglong local_18;
  
  local_68 = 0;
  uVar2 = 0;
  local_38 = 0;
  local_6c = 0;
  local_70 = 0;
  do {
    if (param_2 <= local_68) {
      if (local_70 != 0) {
        *(undefined1 *)(param_3 + local_38) = (undefined1)local_6c;
      }
      return uVar2;
    }
    local_40 = 0;
    local_18 = 0;
    local_18._0_4_ = 0;
    if (local_68 < 0x1000) {
      local_20 = local_68;
    }
    else {
      local_20 = 0x1000;
    }
    local_48 = param_2 - local_68;
    if (0x12 < local_48) {
      local_48 = 0x12;
    }
    if (2 < local_48) {
      for (local_50 = 1; local_50 <= local_20; local_50 = local_50 + 1) {
        for (local_60 = 0;
            (local_60 < local_48 &&
            (*(char *)(param_1 + (local_68 - local_50) + local_60) ==
             *(char *)(param_1 + local_68 + local_60))); local_60 = local_60 + 1) {
        }
        uVar1 = local_18;
        if (local_40 < local_60) {
          local_40 = local_60;
          local_18._0_4_ = (int)local_50;
          uVar1 = local_50;
          if (local_60 == local_48) break;
        }
        local_18 = uVar1;
      }
    }
    if (local_40 < 3) {
      uVar1 = uVar2;
      if (local_70 == 0) {
        if (param_4 <= uVar2) {
          return uVar2;
        }
        uVar1 = uVar2 + 1;
        local_6c = 0;
        local_38 = uVar2;
      }
      local_6c = local_6c | 0x80U >> ((byte)local_70 & 0x1f);
      if (param_4 <= uVar1) {
        return uVar1;
      }
      *(undefined1 *)(param_3 + uVar1) = *(undefined1 *)(param_1 + local_68);
      uVar2 = uVar1 + 1;
      local_68 = local_68 + 1;
    }
    else {
      local_2c = (byte)((uint)((int)local_18 + -1) >> 8) & 0xf |
                 (byte)(((int)local_40 - 3U & 0xf) << 4);
      uVar1 = uVar2;
      if (local_70 == 0) {
        if (param_4 <= uVar2) {
          return uVar2;
        }
        uVar1 = uVar2 + 1;
        local_6c = 0;
        local_38 = uVar2;
      }
      if (param_4 < uVar1 + 2) {
        return uVar1;
      }
      local_30 = (undefined1)((int)local_18 + -1);
      *(undefined1 *)(param_3 + uVar1) = local_30;
      *(byte *)(param_3 + uVar1 + 1) = local_2c;
      uVar2 = uVar1 + 2;
      local_68 = local_68 + local_40;
    }
    local_70 = local_70 + 1;
    if (local_70 == 8) {
      *(undefined1 *)(param_3 + local_38) = (undefined1)local_6c;
      local_70 = 0;
    }
  } while( true );
}

// ---- 0x140002070 FUN_140002070 (size=1121) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140002070(longlong param_1,int param_2,void *param_3)

{
  int local_3c38;
  int local_3c34;
  int local_3c30;
  int local_3c2c;
  int local_3c28;
  int local_3c24;
  int local_3c20;
  int local_3c1c;
  int local_3c18;
  int local_3c14;
  ulonglong local_3c08 [256];
  int aiStack_3408 [256];
  ulonglong uStack_3008;
  int aiStack_3000 [3070];
  undefined8 uStack_8;
  
  uStack_8 = 0x140002089;
  local_3c34 = 0;
  local_3c24 = 0;
  local_3c1c = 0;
  local_3c14 = 0;
  memset(param_3,0,0x100);
  memset(local_3c08,0,0x800);
  for (local_3c30 = 0; local_3c30 < param_2; local_3c30 = local_3c30 + 1) {
    local_3c08[*(byte *)(param_1 + local_3c30)] = local_3c08[*(byte *)(param_1 + local_3c30)] + 1;
  }
  for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
    if (local_3c08[local_3c38] != 0) {
      local_3c1c = local_3c1c + 1;
    }
  }
  if (local_3c1c != 0) {
    if (local_3c1c == 1) {
      for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
        if (local_3c08[local_3c38] != 0) {
          *(undefined1 *)((longlong)param_3 + (longlong)local_3c38) = 1;
          return;
        }
      }
    }
    else {
      for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
        if (local_3c08[local_3c38] != 0) {
          (&uStack_3008)[(longlong)local_3c34 * 3] = local_3c08[local_3c38];
          aiStack_3000[(longlong)local_3c34 * 6] = -1;
          aiStack_3000[(longlong)local_3c34 * 6 + 1] = -1;
          aiStack_3000[(longlong)local_3c34 * 6 + 2] = -1;
          aiStack_3408[local_3c38] = local_3c34;
          local_3c34 = local_3c34 + 1;
          local_3c24 = local_3c24 + 1;
        }
      }
      for (; 1 < local_3c24; local_3c24 = local_3c24 + -1) {
        local_3c2c = -1;
        local_3c28 = -1;
        for (local_3c30 = 0; local_3c30 < local_3c34; local_3c30 = local_3c30 + 1) {
          if (aiStack_3000[(longlong)local_3c30 * 6 + 2] == -1) {
            if ((local_3c2c < 0) ||
               ((&uStack_3008)[(longlong)local_3c30 * 3] < (&uStack_3008)[(longlong)local_3c2c * 3])
               ) {
              local_3c28 = local_3c2c;
              local_3c2c = local_3c30;
            }
            else if ((local_3c28 < 0) ||
                    ((&uStack_3008)[(longlong)local_3c30 * 3] <
                     (&uStack_3008)[(longlong)local_3c28 * 3])) {
              local_3c28 = local_3c30;
            }
          }
        }
        (&uStack_3008)[(longlong)local_3c34 * 3] =
             (&uStack_3008)[(longlong)local_3c2c * 3] + (&uStack_3008)[(longlong)local_3c28 * 3];
        aiStack_3000[(longlong)local_3c34 * 6] = local_3c2c;
        aiStack_3000[(longlong)local_3c34 * 6 + 1] = local_3c28;
        aiStack_3000[(longlong)local_3c34 * 6 + 2] = -1;
        aiStack_3000[(longlong)local_3c2c * 6 + 2] = local_3c34;
        aiStack_3000[(longlong)local_3c28 * 6 + 2] = local_3c34;
        local_3c34 = local_3c34 + 1;
      }
      for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
        if (local_3c08[local_3c38] != 0) {
          local_3c20 = 0;
          local_3c18 = aiStack_3408[local_3c38];
          while (aiStack_3000[(longlong)local_3c18 * 6 + 2] != -1) {
            local_3c20 = local_3c20 + 1;
            local_3c18 = aiStack_3000[(longlong)local_3c18 * 6 + 2];
          }
          *(undefined1 *)((longlong)param_3 + (longlong)local_3c38) = (undefined1)local_3c20;
          if (local_3c14 < local_3c20) {
            local_3c14 = local_3c20;
          }
        }
      }
      if (0xf < local_3c14) {
        for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
          if (local_3c08[local_3c38] != 0) {
            *(undefined1 *)((longlong)param_3 + (longlong)local_3c38) = 8;
          }
        }
      }
    }
  }
  return;
}

// ---- 0x1400024E0 FUN_1400024e0 (size=398) ----

void FUN_1400024e0(longlong param_1,longlong param_2)

{
  int local_98;
  int local_94;
  int local_90;
  int local_88 [16];
  int local_48 [18];
  
  local_90 = 0;
  memset(local_48,0,0x40);
  memset(local_88,0,0x40);
  for (local_98 = 0; local_98 < 0x100; local_98 = local_98 + 1) {
    if (*(char *)(param_1 + local_98) != '\0') {
      local_48[*(byte *)(param_1 + local_98)] = local_48[*(byte *)(param_1 + local_98)] + 1;
    }
  }
  for (local_94 = 1; local_94 < 0x10; local_94 = local_94 + 1) {
    local_90 = (local_90 + local_48[local_94 + -1]) * 2;
    local_88[local_94] = local_90;
  }
  for (local_98 = 0; local_98 < 0x100; local_98 = local_98 + 1) {
    if (*(char *)(param_1 + local_98) == '\0') {
      *(undefined4 *)(param_2 + (longlong)local_98 * 4) = 0;
    }
    else {
      *(int *)(param_2 + (longlong)local_98 * 4) = local_88[*(byte *)(param_1 + local_98)];
      local_88[*(byte *)(param_1 + local_98)] = local_88[*(byte *)(param_1 + local_98)] + 1;
    }
  }
  return;
}

// ---- 0x140002680 FUN_140002680 (size=197) ----

void FUN_140002680(longlong *param_1,int param_2)

{
  if ((int)param_1[3] == 0) {
    *(undefined1 *)(*param_1 + param_1[2]) = 0;
  }
  if (param_2 != 0) {
    *(byte *)(*param_1 + param_1[2]) =
         *(byte *)(*param_1 + param_1[2]) | (byte)(0x80 >> ((byte)(int)param_1[3] & 0x1f));
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + 1;
  if ((int)param_1[3] == 8) {
    *(undefined4 *)(param_1 + 3) = 0;
    param_1[2] = param_1[2] + 1;
  }
  return;
}

// ---- 0x140002750 FUN_140002750 (size=83) ----

void FUN_140002750(longlong *param_1,uint param_2,int param_3)

{
  undefined4 local_18;
  
  for (local_18 = param_3 + -1; -1 < local_18; local_18 = local_18 + -1) {
    FUN_140002680(param_1,param_2 >> ((byte)local_18 & 0x1f) & 1);
  }
  return;
}

// ---- 0x1400027B0 FUN_1400027b0 (size=150) ----

undefined8 FUN_1400027b0(longlong *param_1,uint *param_2)

{
  undefined8 uVar1;
  
  if ((ulonglong)param_1[2] < (ulonglong)param_1[1]) {
    *param_2 = (int)(uint)*(byte *)(*param_1 + param_1[2]) >> (7U - (char)(int)param_1[3] & 0x1f) &
               1;
    *(int *)(param_1 + 3) = (int)param_1[3] + 1;
    if ((int)param_1[3] == 8) {
      *(undefined4 *)(param_1 + 3) = 0;
      param_1[2] = param_1[2] + 1;
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

// ---- 0x140002850 FUN_140002850 (size=274) ----

void * FUN_140002850(size_t *param_1)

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

// ---- 0x140002970 FUN_140002970 (size=707) ----

undefined4 FUN_140002970(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  char *_Memory;
  undefined8 uVar3;
  undefined4 local_58;
  int local_50;
  char *local_48;
  uint local_40;
  size_t local_30;
  ulonglong local_28;
  void *local_20;
  uint local_18;
  
  local_30 = 0;
  local_28 = 0;
  local_20 = (void *)0x0;
  if ((param_1 == 2) &&
     ((iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007000), iVar1 == 0 ||
      (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007004), iVar1 == 0)))) {
    pFVar2 = (FILE *)__acrt_iob_func(0);
    iVar1 = _fileno(pFVar2);
    _setmode(iVar1,0x8000);
    pFVar2 = (FILE *)__acrt_iob_func(1);
    iVar1 = _fileno(pFVar2);
    _setmode(iVar1,0x8000);
    local_40 = (uint)(**(char **)(param_2 + 8) == 'c');
    local_18 = local_40;
    _Memory = (char *)FUN_140002850(&local_30);
    if (_Memory == (char *)0x0) {
      puts(s_ERR_mem_140007018);
      local_58 = 3;
    }
    else {
      if (local_18 == 0) {
        uVar3 = FUN_140001300(_Memory,local_30,&local_20,&local_28);
        local_50 = (int)uVar3;
      }
      else {
        if (0x1000000 < local_30) {
          free(_Memory);
          puts(s_ERR_len_140007020);
          return 3;
        }
        uVar3 = FUN_140001000((longlong)_Memory,local_30,&local_20,(longlong *)&local_28);
        local_50 = (int)uVar3;
      }
      free(_Memory);
      if (local_50 == 0) {
        if (local_28 != 0) {
          pFVar2 = (FILE *)__acrt_iob_func(1);
          fwrite(local_20,1,local_28,pFVar2);
        }
        free(local_20);
        local_58 = 0;
      }
      else {
        local_48 = s_ERR_code_140007028;
        local_58 = 4;
        if (local_50 == 1) {
          local_48 = s_ERR_magic_140007038;
          local_58 = 2;
        }
        else if (local_50 == 2) {
          local_48 = s_ERR_trunc_140007048;
          local_58 = 2;
        }
        else if (local_50 == 3) {
          local_48 = s_ERR_len_140007058;
          local_58 = 3;
        }
        else if (local_50 == 4) {
          local_48 = s_ERR_code_140007060;
          local_58 = 4;
        }
        else if (local_50 == 5) {
          local_48 = s_ERR_mem_140007070;
          local_58 = 3;
        }
        puts(local_48);
      }
    }
  }
  else {
    puts(s_ERR_usage_140007008);
    local_58 = 2;
  }
  return local_58;
}

// ---- 0x140002C50 __chkstk (size=78) ----

/* WARNING: This is an inlined function */
/* Library Function - Single Match
    __chkstk
   
   Libraries: Visual Studio 2005, Visual Studio 2008, Visual Studio 2010, Visual Studio 2012 */

void __chkstk(void)

{
  undefined1 *in_RAX;
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 local_res8 [32];
  
  puVar1 = local_res8 + -(longlong)in_RAX;
  if (local_res8 < in_RAX) {
    puVar1 = (undefined1 *)0x0;
  }
  if (puVar1 < StackLimit) {
    puVar2 = (undefined1 *)StackLimit;
    do {
      puVar2 = puVar2 + -0x1000;
      *puVar2 = 0;
    } while ((undefined1 *)((ulonglong)puVar1 & 0xfffffffffffff000) != puVar2);
  }
  return;
}

// ---- 0x140002CA0 FUN_140002ca0 (size=188) ----

undefined8 FUN_140002ca0(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_140002fd0();
  FUN_140003010();
  FUN_140002ff0();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_140003bf0();
  atexit(FUN_140003c40);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_1400038a0();
  bVar1 = FUN_140003980();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140003840);
  }
  FUN_1400038f0();
  FUN_140003900();
  uVar5 = FUN_140003890();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_1400038e0();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_140003a60();
  iVar3 = FUN_140003a50();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140002D60 FUN_140002d60 (size=16) ----

undefined8 FUN_140002d60(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002D70 FUN_140002d70 (size=27) ----

void FUN_140002d70(void)

{
  ulonglong uVar1;
  
  FUN_140003b20();
  uVar1 = FUN_140003880();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002D90 __scrt_common_main (size=19) ----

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

// ---- 0x140002DB0 __scrt_common_main_seh (size=366) ----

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
  if (DAT_140007120 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_140007120 == 0) {
    DAT_140007120 = 1;
    iVar2 = _initterm_e(&DAT_1400051f8,&DAT_140005210);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_1400051e0);
    DAT_140007120 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_1400039b0();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_1400039c0();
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

// ---- 0x140002F60 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140003850();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140002F80 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140002F90 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  longlong lVar1;
  int iVar2;
  longlong *plVar3;
  int *piVar4;
  
  _get_initial_narrow_environment();
  plVar3 = (longlong *)__p___argv();
  lVar1 = *plVar3;
  piVar4 = (int *)__p___argc();
  iVar2 = FUN_140002970(*piVar4,lVar1);
  return iVar2;
}

// ---- 0x140002FD0 FUN_140002fd0 (size=20) ----

void FUN_140002fd0(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x140002FF0 FUN_140002ff0 (size=29) ----

void FUN_140002ff0(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140003860();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140003010 FUN_140003010 (size=22) ----

void FUN_140003010(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140003870();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140003030 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140003050 find_pe_section (size=198) ----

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

// ---- 0x140003120 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x1400031B0 FUN_1400031b0 (size=10) ----

void ** FUN_1400031b0(void)

{
  return &ExceptionList;
}

// ---- 0x1400031C0 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_1400031b0();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_140007128 != (void *)0x0) {
        pvVar5 = DAT_140007128;
        pvVar1 = DAT_140007128;
      }
      DAT_140007128 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x140003230 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_1400040d0();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140003260 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140003280 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_1400048f0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_1400048f0();
    if (cVar1 == '\0') {
      FUN_140004900();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x1400032B0 FUN_1400032b0 (size=21) ----

undefined1 FUN_1400032b0(void)

{
  FUN_140004900();
  FUN_140004900();
  return 1;
}

// ---- 0x1400032D0 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x140003340 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_140004930();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_140007138);
  }
  return;
}

// ---- 0x140003370 FUN_140003370 (size=22) ----

void FUN_140003370(void)

{
  FUN_140004920();
  FUN_140004920();
  return;
}

// ---- 0x140003390 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_140007130 = 1;
  }
  FUN_1400040d0();
  cVar1 = FUN_1400048e0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_1400048e0();
    if (cVar1 == '\0') {
      FUN_140004910();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x1400033E0 __scrt_initialize_onexit_tables (size=261) ----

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
  
  if (DAT_140007131 != '\0') {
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
    puVar6 = &DAT_140007138;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_140007150;
    puVar5 = &local_38;
    puVar6 = &DAT_140007150;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_140007138);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined1 *)_initialize_onexit_table(&DAT_140007150);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_140007131 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x1400034F0 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140003580 __scrt_release_startup_lock (size=47) ----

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
  uVar1 = DAT_140007128;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_140007128 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x1400035B0 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_140007130 == '\0') || (param_2 == '\0')) {
    FUN_140004910();
    FUN_140004910();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x1400035F0 _onexit (size=123) ----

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
  if (_DAT_140007138 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140007138,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140003670 at_quick_exit (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (_DAT_140007150 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_140007150,param_1);
  }
  return;
}

// ---- 0x1400036C0 atexit (size=51) ----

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

// ---- 0x140003700 __get_entropy (size=190) ----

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

// ---- 0x1400037C0 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_1400070c0 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_1400070c0 = local_18;
    _DAT_140007100 = ~local_18;
  }
  else {
    _DAT_140007100 = ~DAT_1400070c0;
  }
  return;
}

// ---- 0x140003840 FUN_140003840 (size=8) ----

undefined8 FUN_140003840(void)

{
  return 0;
}

// ---- 0x140003850 FUN_140003850 (size=6) ----

undefined8 FUN_140003850(void)

{
  return 1;
}

// ---- 0x140003860 FUN_140003860 (size=3) ----

undefined8 FUN_140003860(void)

{
  return 0;
}

// ---- 0x140003870 FUN_140003870 (size=6) ----

undefined8 FUN_140003870(void)

{
  return 0x4000;
}

// ---- 0x140003880 FUN_140003880 (size=3) ----

undefined8 FUN_140003880(void)

{
  return 0;
}

// ---- 0x140003890 FUN_140003890 (size=3) ----

undefined8 FUN_140003890(void)

{
  return 0;
}

// ---- 0x1400038A0 FUN_1400038a0 (size=23) ----

void FUN_1400038a0(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140007170);
  return;
}

// ---- 0x1400038C0 FUN_1400038c0 (size=22) ----

void FUN_1400038c0(void)

{
  __std_type_info_destroy_list(&DAT_140007170);
  return;
}

// ---- 0x1400038E0 FUN_1400038e0 (size=3) ----

undefined1 FUN_1400038e0(void)

{
  return 1;
}

// ---- 0x1400038F0 FUN_1400038f0 (size=3) ----

void FUN_1400038f0(void)

{
  return;
}

// ---- 0x140003900 FUN_140003900 (size=3) ----

void FUN_140003900(void)

{
  return;
}

// ---- 0x140003910 FUN_140003910 (size=8) ----

undefined * FUN_140003910(void)

{
  return &DAT_140007180;
}

// ---- 0x140003920 FUN_140003920 (size=8) ----

undefined * FUN_140003920(void)

{
  return &DAT_140007188;
}

// ---- 0x140003930 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140003910();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140003920();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140003980 FUN_140003980 (size=37) ----

bool FUN_140003980(void)

{
  return DAT_140007084 == 0;
}

// ---- 0x1400039B0 FUN_1400039b0 (size=8) ----

undefined * FUN_1400039b0(void)

{
  return &DAT_1400071b0;
}

// ---- 0x1400039C0 FUN_1400039c0 (size=8) ----

undefined * FUN_1400039c0(void)

{
  return &DAT_1400071a8;
}

// ---- 0x1400039E0 __scrt_fastfail (size=13) ----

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

// ---- 0x1400039F0 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x140003A50 FUN_140003a50 (size=14) ----

void FUN_140003a50(void)

{
  FUN_140003b40();
  return;
}

// ---- 0x140003A60 FUN_140003a60 (size=3) ----

undefined8 FUN_140003a60(void)

{
  return 0;
}

// ---- 0x140003A70 __scrt_is_managed_app (size=166) ----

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

// ---- 0x140003B20 FUN_140003b20 (size=23) ----

void FUN_140003b20(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x140003B40 FUN_140003b40 (size=3) ----

undefined8 FUN_140003b40(void)

{
  return 0;
}

// ---- 0x140003B50 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x140003BF0 FUN_140003bf0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003c10) */
/* WARNING: Removing unreachable block (ram,0x000140003c18) */
/* WARNING: Removing unreachable block (ram,0x000140003c1e) */

void FUN_140003bf0(void)

{
  return;
}

// ---- 0x140003C40 FUN_140003c40 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003c60) */
/* WARNING: Removing unreachable block (ram,0x000140003c68) */
/* WARNING: Removing unreachable block (ram,0x000140003c6e) */

void FUN_140003c40(void)

{
  return;
}

// ---- 0x140003C90 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003CA0 FUN_140003ca0 (size=30) ----

undefined8 FUN_140003ca0(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x140003CC0 FUN_140003cc0 (size=24) ----

void FUN_140003cc0(undefined8 *param_1)

{
  FUN_140003ca0(param_1);
  return;
}

// ---- 0x140003CE0 FUN_140003ce0 (size=29) ----

void FUN_140003ce0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003e30(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x140003D00 FUN_140003d00 (size=35) ----

void FUN_140003d00(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003e30(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003D30 FUN_140003d30 (size=6) ----

void FUN_140003d30(void)

{
  return;
}

// ---- 0x140003D40 FUN_140003d40 (size=39) ----

void FUN_140003d40(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003e30(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003d70(param_1);
  }
  return;
}

// ---- 0x140003D70 FUN_140003d70 (size=49) ----

void FUN_140003d70(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003cc0((undefined8 *)&DAT_1400051d0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003DB0 FUN_140003db0 (size=39) ----

void FUN_140003db0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003e30(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003de0(param_1);
  }
  return;
}

// ---- 0x140003DE0 FUN_140003de0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003de0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003cc0(&DAT_140007198);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003E30 FUN_140003e30 (size=107) ----

bool FUN_140003e30(undefined *param_1)

{
  return param_1 == &DAT_140005480;
}

// ---- 0x140003EA0 FUN_140003ea0 (size=37) ----

undefined8 FUN_140003ea0(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140007198;
  LOCK();
  DAT_140007198 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x140003ED0 FUN_140003ed0 (size=63) ----

void FUN_140003ed0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140004010((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003e30(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003F10 FUN_140003f10 (size=69) ----

void FUN_140003f10(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140004010((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003e30(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140003F70 FUN_140003f70 (size=73) ----

void FUN_140003f70(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140004010((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003e30(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003d70(param_1);
    }
  }
  return;
}

// ---- 0x140003FC0 FUN_140003fc0 (size=73) ----

void FUN_140003fc0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140004010((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003e30(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003de0(param_1);
    }
  }
  return;
}

// ---- 0x140004010 FUN_140004010 (size=105) ----

bool FUN_140004010(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005480 + param_2));
}

// ---- 0x140004080 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003cc0(&PTR__guard_check_icall_1400051a8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x1400040D0 FUN_1400040d0 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x00014000436a) */
/* WARNING: Removing unreachable block (ram,0x000140004335) */
/* WARNING: Removing unreachable block (ram,0x0001400042c7) */
/* WARNING: Removing unreachable block (ram,0x0001400041cc) */
/* WARNING: Removing unreachable block (ram,0x0001400040e9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400040d0(void)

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
  
  local_18 = DAT_1400070c0 ^ (ulonglong)local_68;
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
    _DAT_140007090 = 0x8000;
    _DAT_140007098 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_1400071a0 = DAT_1400071a0 | 1;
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
      DAT_1400071a0 = DAT_1400071a0 | 2;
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
  _DAT_140007088 = 1;
  DAT_14000708c = 2;
  uVar4 = DAT_1400070a0 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140007088 = 2;
    DAT_14000708c = 6;
    uVar4 = DAT_1400070a0 & 0xffffffffffffffee;
  }
  DAT_1400070a0 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140007088 = 3;
      uVar3 = DAT_14000708c | 8;
      uVar4 = DAT_1400070a0;
      if ((local_60 & 0x20) != 0) {
        _DAT_140007088 = 5;
        uVar3 = DAT_14000708c | 0x28;
        uVar4 = DAT_1400070a0 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140007088 = 6;
          uVar3 = DAT_14000708c | 0x68;
          uVar4 = DAT_1400070a0 & 0xffffffffffffffd9;
        }
      }
      DAT_1400070a0 = uVar4;
      DAT_14000708c = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_1400070a0 = DAT_1400070a0 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_1400071a4 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_1400070a0 = DAT_1400070a0 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_1400070a0 = DAT_1400070a0 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_1400070a0 = DAT_1400070a0 & 0xffffffffffffff7f;
    }
  }
  FUN_140004740(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x1400045C0 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140007110 != 0;
}

// ---- 0x1400045F0 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140004630 __GSHandlerCheckCommon (size=249) ----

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
  FUN_140004740(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140004740 FUN_140004740 (size=43) ----

void FUN_140004740(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_1400070c0) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x1400048E0 FUN_1400048e0 (size=3) ----

undefined1 FUN_1400048e0(void)

{
  return 1;
}

// ---- 0x1400048F0 FUN_1400048f0 (size=3) ----

undefined1 FUN_1400048f0(void)

{
  return 1;
}

// ---- 0x140004900 FUN_140004900 (size=3) ----

undefined1 FUN_140004900(void)

{
  return 1;
}

// ---- 0x140004910 FUN_140004910 (size=7) ----

undefined1 FUN_140004910(void)

{
  return 1;
}

// ---- 0x140004920 FUN_140004920 (size=7) ----

undefined1 FUN_140004920(void)

{
  return 1;
}

// ---- 0x140004930 FUN_140004930 (size=3) ----

undefined8 FUN_140004930(void)

{
  return 0;
}

// ---- 0x140004950 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140004950. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140004980 FUN_140004980 (size=47) ----

void FUN_140004980(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x1400049B0 FUN_1400049b0 (size=60) ----

undefined4 FUN_1400049b0(undefined8 param_1,longlong param_2)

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
