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

- Program: `p06_sched`
- Variant: `B0`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p06_sched / B0

## File
- binary: `p06_sched.exe`
- sha256: `a3acec3892d118308dd34d40bfb61c270f43292d971b55a125b67f250262dfd5`
- size: 21504 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2730 (VA 0x140002730)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x30ED | 0x3200 | 5.570 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x1274 | 0x1400 | 3.787 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x2860 | 0x200 | 1.975 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x14000A000 | 0x408 | 0x600 | 3.061 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x14000B000 | 0x2C | 0x200 | 0.672 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (12): `SwitchToFiber`, `DeleteFiber`, `CreateFiber`, `ConvertThreadToFiber`, `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (6): `memset`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (36): `__acrt_iob_func`, `__stdio_common_vfprintf`, `strlen`, `fread`, `puts`, `free`, `malloc`, `realloc`, `strtol`, `strcmp`, `_seh_filter_exe`, `_set_app_type`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`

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

140 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005000 | .rdata | ascii | `\`^` |
| 0x140005008 | .rdata | ascii | `p^` |
| 0x140005010 | .rdata | ascii | `~^` |
| 0x140005050 | .rdata | ascii | `8_` |
| 0x140005058 | .rdata | ascii | `J_` |
| 0x140005068 | .rdata | ascii | `v_` |
| 0x140005090 | .rdata | ascii | `l_` |
| 0x1400050B0 | .rdata | ascii | `*\`` |
| 0x1400050B8 | .rdata | ascii | `4\`` |
| 0x1400050C0 | .rdata | ascii | `<\`` |
| 0x1400050C8 | .rdata | ascii | `D\`` |
| 0x1400050D0 | .rdata | ascii | `L\`` |
| 0x1400050D8 | .rdata | ascii | `V\`` |
| 0x1400050E0 | .rdata | ascii | `\`\`` |
| 0x1400050E8 | .rdata | ascii | `j\`` |
| 0x1400050F0 | .rdata | ascii | `t\`` |
| 0x140005130 | .rdata | ascii | `"a` |
| 0x140005138 | .rdata | ascii | `*a` |
| 0x140005140 | .rdata | ascii | `2a` |
| 0x140005148 | .rdata | ascii | `@a` |
| 0x140005150 | .rdata | ascii | `Na` |
| 0x140005158 | .rdata | ascii | `\\a` |
| 0x140005160 | .rdata | ascii | `fa` |
| 0x140005168 | .rdata | ascii | `pa` |
| 0x1400051A8 | .rdata | ascii | `6b` |
| 0x1400051B0 | .rdata | ascii | `Db` |
| 0x1400051B8 | .rdata | ascii | `Zb` |
| 0x1400051D8 | .rdata | ascii | `P@` |
| 0x1400051E0 | .rdata | ascii | `p@` |
| 0x1400051E8 | .rdata | ascii | `p@` |
| 0x140005208 | .rdata | ascii | `p$` |
| 0x140005228 | .rdata | ascii | `\`$` |
| 0x1400055C0 | .rdata | ascii | `r<` |
| 0x1400055CC | .rdata | ascii | ` .` |
| 0x1400055D0 | .rdata | ascii | `P>` |
| 0x140005A88 | .rdata | ascii | `r,` |
| 0x140005A90 | .rdata | ascii | `r,` |
| 0x140005C50 | .rdata | ascii | `^_` |
| 0x140005C68 | .rdata | ascii | `hP` |
| 0x140005C6C | .rdata | ascii | `8]` |
| 0x140005C78 | .rdata | ascii | `fb` |
| 0x140005C98 | .rdata | ascii | `\`^` |
| 0x140005CA0 | .rdata | ascii | `p^` |
| 0x140005CA8 | .rdata | ascii | `~^` |
| 0x140005CE8 | .rdata | ascii | `8_` |
| 0x140005CF0 | .rdata | ascii | `J_` |
| 0x140005D00 | .rdata | ascii | `v_` |
| 0x140005D28 | .rdata | ascii | `l_` |
| 0x140005D48 | .rdata | ascii | `*\`` |
| 0x140005D50 | .rdata | ascii | `4\`` |
| 0x140005D58 | .rdata | ascii | `<\`` |
| 0x140005D60 | .rdata | ascii | `D\`` |
| 0x140005D68 | .rdata | ascii | `L\`` |
| 0x140005D70 | .rdata | ascii | `V\`` |
| 0x140005D78 | .rdata | ascii | `\`\`` |
| 0x140005D80 | .rdata | ascii | `j\`` |
| 0x140005D88 | .rdata | ascii | `t\`` |
| 0x140005DC8 | .rdata | ascii | `"a` |
| 0x140005DD0 | .rdata | ascii | `*a` |
| 0x140005DD8 | .rdata | ascii | `2a` |
| 0x140005DE0 | .rdata | ascii | `@a` |
| 0x140005DE8 | .rdata | ascii | `Na` |
| 0x140005DF0 | .rdata | ascii | `\\a` |
| 0x140005DF8 | .rdata | ascii | `fa` |
| 0x140005E00 | .rdata | ascii | `pa` |
| 0x140005E40 | .rdata | ascii | `6b` |
| 0x140005E48 | .rdata | ascii | `Db` |
| 0x140005E50 | .rdata | ascii | `Zb` |
| 0x140005E62 | .rdata | ascii | `SwitchToFiber` |
| 0x140005E72 | .rdata | ascii | `DeleteFiber` |
| 0x140005E80 | .rdata | ascii | `CreateFiber` |
| 0x140005E8E | .rdata | ascii | `ConvertThreadToFiber` |
| 0x140005EA6 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005EC0 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005ED6 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005EEC | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140005F06 | .rdata | ascii | `InitializeSListHead` |
| 0x140005F1C | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005F3A | .rdata | ascii | `GetStartupInfoW` |
| 0x140005F4C | .rdata | ascii | `GetModuleHandleW` |
| 0x140005F5E | .rdata | ascii | `KERNEL32.dll` |
| 0x140005F6E | .rdata | ascii | `memcpy` |
| 0x140005F78 | .rdata | ascii | `memset` |
| 0x140005F82 | .rdata | ascii | `__C_specific_handler` |
| 0x140005F9A | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005FBA | .rdata | ascii | `__current_exception` |
| 0x140005FD0 | .rdata | ascii | `__current_exception_context` |
| 0x140005FEC | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140005FFC | .rdata | utf16 | `l5` |
| 0x140006000 | .rdata | ascii | `__acrt_iob_func` |
| 0x14000600E | .rdata | utf16 | `c\\` |
| 0x140006012 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x14000602C | .rdata | ascii | `strlen` |
| 0x140006036 | .rdata | ascii | `fread` |
| 0x14000603E | .rdata | ascii | `puts` |
| 0x140006046 | .rdata | ascii | `free` |
| 0x14000604E | .rdata | ascii | `malloc` |
| 0x140006058 | .rdata | ascii | `realloc` |
| 0x140006062 | .rdata | ascii | `strtol` |
| 0x14000606C | .rdata | ascii | `strcmp` |
| 0x140006076 | .rdata | ascii | `_seh_filter_exe` |
| 0x140006088 | .rdata | ascii | `_set_app_type` |
| 0x140006094 | .rdata | utf16 | `e[` |
| 0x140006098 | .rdata | ascii | `__setusermatherr` |
| 0x1400060AC | .rdata | ascii | `_configure_narrow_argv` |
| 0x1400060C6 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x1400060E8 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x14000610A | .rdata | ascii | `_initterm` |
| 0x140006116 | .rdata | ascii | `_initterm_e` |
| 0x140006124 | .rdata | ascii | `exit` |
| 0x14000612C | .rdata | ascii | `_exit` |
| 0x140006134 | .rdata | ascii | `_set_fmode` |
| 0x140006142 | .rdata | ascii | `__p___argc` |
| 0x140006150 | .rdata | ascii | `__p___argv` |
| 0x14000615E | .rdata | ascii | `_cexit` |
| 0x140006168 | .rdata | ascii | `_c_exit` |
| 0x140006172 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x1400061A0 | .rdata | ascii | `_configthreadlocale` |
| 0x1400061B6 | .rdata | ascii | `_set_new_mode` |
| 0x1400061C2 | .rdata | utf16 | `eM` |
| 0x1400061C6 | .rdata | ascii | `__p__commode` |
| 0x1400061D6 | .rdata | ascii | `_seh_filter_dll` |
| 0x1400061E8 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140006204 | .rdata | ascii | `_register_onexit_function` |
| 0x140006220 | .rdata | ascii | `_execute_onexit_table` |
| 0x140006238 | .rdata | ascii | `_crt_atexit` |
| 0x140006246 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x14000625C | .rdata | ascii | `terminate` |
| 0x140006266 | .rdata | ascii | `ucrtbased.dll` |
| 0x140007000 | .data | ascii | `run %s %d` |
| 0x140007010 | .data | ascii | `done %s %llu` |
| 0x140007020 | .data | ascii | `ticks %llu` |
| 0x140007030 | .data | ascii | `ERR mem` |
| 0x140007038 | .data | ascii | `task` |
| 0x140007040 | .data | ascii | `ERR task %d` |
| 0x140007050 | .data | ascii | `ERR task %d` |
| 0x140007060 | .data | ascii | `ERR task %d` |
| 0x140007070 | .data | ascii | `ERR task %d` |
| 0x140007080 | .data | ascii | `ERR mem` |
| 0x140007101 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  605e0000 00000000 705e0000 00000000
140005010  7e5e0000 00000000 8c5e0000 00000000
140005020  a45e0000 00000000 be5e0000 00000000
140005030  d45e0000 00000000 ea5e0000 00000000
140005040  045f0000 00000000 1a5f0000 00000000
140005050  385f0000 00000000 4a5f0000 00000000
140005060  00000000 00000000 765f0000 00000000
140005070  805f0000 00000000 985f0000 00000000
140005080  b85f0000 00000000 ce5f0000 00000000
140005090  6c5f0000 00000000 00000000 00000000
1400050A0  fe5f0000 00000000 10600000 00000000
1400050B0  2a600000 00000000 34600000 00000000
1400050C0  3c600000 00000000 44600000 00000000
1400050D0  4c600000 00000000 56600000 00000000
1400050E0  60600000 00000000 6a600000 00000000
1400050F0  74600000 00000000 86600000 00000000
140005100  96600000 00000000 aa600000 00000000
140005110  c4600000 00000000 e6600000 00000000
140005120  08610000 00000000 14610000 00000000
140005130  22610000 00000000 2a610000 00000000
140005140  32610000 00000000 40610000 00000000
140005150  4e610000 00000000 5c610000 00000000
140005160  66610000 00000000 70610000 00000000
140005170  9e610000 00000000 b4610000 00000000
140005180  c4610000 00000000 d4610000 00000000
140005190  e6610000 00000000 02620000 00000000
1400051A0  1e620000 00000000 36620000 00000000
1400051B0  44620000 00000000 5a620000 00000000
1400051C0  00000000 00000000 80330040 01000000
1400051D0  80330040 01000000 50400040 01000000
1400051E0  70400040 01000000 70400040 01000000
1400051F0  00000000 00000000 de3e0040 01000000
140005200  00000000 00000000 70240040 01000000
140005210  00000000 00000000 00000000 00000000
140005220  a0230040 01000000 60240040 01000000
140005230  00000000 00000000 00000000 00000000
140005240  00000000 00000000 00000000 00000000
140005250  00000000 00000000 00000000 00000000
140005260  40010000 00000000 00000000 00000000
140005270  00000000 00000000 00000000 00000000
140005280  00000000 00000000 00000000 00000000
140005290  00000000 00000000 00000000 00000000
1400052A0  00000000 00000000 00000000 00000000
1400052B0  00000000 00000000 c0700040 01000000
1400052C0  00000000 00000000 00000000 00000000
1400052D0  c8510040 01000000 d8510040 01000000
1400052E0  00000000 00000000 00000000 00000000
1400052F0  00010000 00000000 00000000 00000000
140005300  00000000 00000000 00000000 00000000
140005310  00000000 00000000 00000000 00000000
140005320  00000000 00000000 00000000 00000000
140005330  00000000 00000000 00000000 00000000
140005340  00000000 00000000 00000000 00000000
140005350  00000000 00000000 00000000 00000000
140005360  80550040 01000000 00000000 00000000
140005370  00000000 00000000 d0510040 01000000
140005380  e0510040 01000000 e8510040 01000000
140005390  f0510040 01000000 f8510040 01000000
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
140005590  c8550000 20000000 b0280000 f7280000
1400055A0  a72c0000 9e330000 a5350000 d0370000
1400055B0  ff3a0000 153b0000 873b0000 f23b0000
1400055C0  723c0000 9a3c0000 00100000 202e0000
1400055D0  503e0000 46000000 e03f0000 60000000
1400055E0  80400000 6d000000 00000000 00000000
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
140005940  01170100 17a20000 01070300 07e20370
140005950  02600000 010c0100 0c220000 01080100
140005960  08220000 010e0100 0e220000 01150300
140005970  15c21170 10600000 010b0300 0be20770
140005980  06600000 01090100 09820000 01180100
140005990  18620000 01180100 18620000 01090100
1400059A0  09a20000 010e0100 0e620000 01070200
1400059B0  07011b00 01040100 04420000 010e0100
1400059C0  0e620000 01090100 09420000 01090100
1400059D0  09420000 01090100 09620000 01040100
1400059E0  04420000 01040100 04420000 01040100
1400059F0  04420000 01040100 04420000 01040100
140005A00  04620000 01040100 04820000 01040100
140005A10  04420000 01040100 04420000 01040100
140005A20  04420000 09040100 04c20000 ea3e0000
140005A30  01000000 d5240000 1a260000 80400000
140005A40  1a260000 01060200 06320250 01040100
140005A50  04420000 01090100 09420000 01090100
140005A60  09620000 01090100 09820000 01090100
140005A70  09620000 09090100 09a20000 ea3e0000
140005A80  01000000 0f2c0000 722c0000 b0400000
140005A90  722c0000 01060200 06320250 01040100
140005AA0  04820000 01080100 08420000 01080100
140005AB0  08420000 010c0100 0c420000 010a0300
140005AC0  0ac20670 05600000 01170100 17620000
140005AD0  01040100 04420000 01040100 04420000
140005AE0  01040100 04420000 01040100 04420000
140005AF0  01040100 04420000 01040100 04420000
140005B00  01090100 09420000 010e0100 0e620000
140005B10  01040100 04620000 01060200 06720270
140005B20  01040100 04420000 01040100 04420000
140005B30  01040100 04620000 01040100 04220000
140005B40  01090300 09011400 02700000 01040100
140005B50  04620000 01040100 04420000 01040100
140005B60  04420000 01090100 09620000 010a0400
140005B70  0a340600 0a320670 010a0400 0a340600
140005B80  0a320670 01090100 09220000 01090100
140005B90  09420000 01090100 09220000 01040100
140005BA0  04620000 01090100 09420000 01090100
140005BB0  09620000 01090100 09620000 01090100
140005BC0  09420000 01090100 09420000 01090100
140005BD0  09420000 01090100 09420000 01130100
140005BE0  13420000 01130100 13420000 01130100
140005BF0  13420000 01130100 13420000 01130100
140005C00  13420000 19150200 06b20230 e03c0000
140005C10  50000000 01040100 04220000 00000000
140005C20  01000000 00000000 01000000 01130100
140005C30  13a20000 01180100 18420000 00000000
140005C40  01000000 985c0000 00000000 00000000
140005C50  5e5f0000 00500000 005d0000 00000000
140005C60  00000000 ec5f0000 68500000 385d0000
140005C70  00000000 00000000 66620000 a0500000
140005C80  00000000 00000000 00000000 00000000
140005C90  00000000 00000000 605e0000 00000000
140005CA0  705e0000 00000000 7e5e0000 00000000
140005CB0  8c5e0000 00000000 a45e0000 00000000
140005CC0  be5e0000 00000000 d45e0000 00000000
140005CD0  ea5e0000 00000000 045f0000 00000000
140005CE0  1a5f0000 00000000 385f0000 00000000
140005CF0  4a5f0000 00000000 00000000 00000000
140005D00  765f0000 00000000 805f0000 00000000
140005D10  985f0000 00000000 b85f0000 00000000
140005D20  ce5f0000 00000000 6c5f0000 00000000
140005D30  00000000 00000000 fe5f0000 00000000
140005D40  10600000 00000000 2a600000 00000000
140005D50  34600000 00000000 3c600000 00000000
140005D60  44600000 00000000 4c600000 00000000
140005D70  56600000 00000000 60600000 00000000
140005D80  6a600000 00000000 74600000 00000000
140005D90  86600000 00000000 96600000 00000000
140005DA0  aa600000 00000000 c4600000 00000000
140005DB0  e6600000 00000000 08610000 00000000
140005DC0  14610000 00000000 22610000 00000000
140005DD0  2a610000 00000000 32610000 00000000
140005DE0  40610000 00000000 4e610000 00000000
140005DF0  5c610000 00000000 66610000 00000000
140005E00  70610000 00000000 9e610000 00000000
140005E10  b4610000 00000000 c4610000 00000000
140005E20  d4610000 00000000 e6610000 00000000
140005E30  02620000 00000000 1e620000 00000000
140005E40  36620000 00000000 44620000 00000000
140005E50  5a620000 00000000 00000000 00000000
140005E60  d1055377 69746368 546f4669 62657200
140005E70  2f014465 6c657465 46696265 7200d900
140005E80  43726561 74654669 62657200 bb00436f
140005E90  6e766572 74546872 65616454 6f466962
140005EA0  65720000 80045175 65727950 6572666f
140005EB0  726d616e 6365436f 756e7465 72004102
140005EC0  47657443 75727265 6e745072 6f636573
140005ED0  73496400 45024765 74437572 72656e74
140005EE0  54687265 61644964 00001903 47657453
140005EF0  79737465 6d54696d 65417346 696c6554
140005F00  696d6500 9903496e 69746961 6c697a65
140005F10  534c6973 74486561 6400b705 53657455
140005F20  6e68616e 646c6564 45786365 7074696f
140005F30  6e46696c 74657200 00034765 74537461
140005F40  72747570 496e666f 5700a402 4765744d
140005F50  6f64756c 6548616e 646c6557 00004b45
140005F60  524e454c 33322e64 6c6c0000 3c006d65
140005F70  6d637079 00003e00 6d656d73 65740000
140005F80  08005f5f 435f7370 65636966 69635f68
140005F90  616e646c 65720000 25005f5f 7374645f
140005FA0  74797065 5f696e66 6f5f6465 7374726f
140005FB0  795f6c69 73740000 1b005f5f 63757272
140005FC0  656e745f 65786365 7074696f 6e001c00
140005FD0  5f5f6375 7272656e 745f6578 63657074
140005FE0  696f6e5f 636f6e74 65787400 56435255
140005FF0  4e54494d 45313430 442e646c 6c003500
140006000  5f5f6163 72745f69 6f625f66 756e6300
140006010  5c005f5f 73746469 6f5f636f 6d6d6f6e
140006020  5f766670 72696e74 66003105 7374726c
140006030  656e0000 82046672 65616400 fc047075
140006040  74730000 84046672 65650000 d8046d61
140006050  6c6c6f63 00000505 7265616c 6c6f6300
140006060  3f057374 72746f6c 00002905 73747263
140006070  6d700000 c3025f73 65685f66 696c7465
140006080  725f6578 6500c602 5f736574 5f617070
140006090  5f747970 65005b00 5f5f7365 74757365
1400060A0  726d6174 68657272 0000b600 5f636f6e
1400060B0  66696775 72655f6e 6172726f 775f6172
1400060C0  67760000 71015f69 6e697469 616c697a
1400060D0  655f6e61 72726f77 5f656e76 69726f6e
1400060E0  6d656e74 00003d01 5f676574 5f696e69
1400060F0  7469616c 5f6e6172 726f775f 656e7669
140006100  726f6e6d 656e7400 74015f69 6e697474
140006110  65726d00 75015f69 6e697474 65726d5f
140006120  65005004 65786974 0000ea00 5f657869
140006130  7400cb02 5f736574 5f666d6f 64650000
140006140  49005f5f 705f5f5f 61726763 00004a00
140006150  5f5f705f 5f5f6172 67760000 a4005f63
140006160  65786974 00009f00 5f635f65 78697400
140006170  b6025f72 65676973 7465725f 74687265
140006180  61645f6c 6f63616c 5f657865 5f617465
140006190  7869745f 63616c6c 6261636b 0000b500
1400061A0  5f636f6e 66696774 68726561 646c6f63
1400061B0  616c6500 ce025f73 65745f6e 65775f6d
1400061C0  6f646500 4d005f5f 705f5f63 6f6d6d6f
1400061D0  64650000 c2025f73 65685f66 696c7465
1400061E0  725f646c 6c007201 5f696e69 7469616c
1400061F0  697a655f 6f6e6578 69745f74 61626c65
140006200  0000b502 5f726567 69737465 725f6f6e
140006210  65786974 5f66756e 6374696f 6e00e500
140006220  5f657865 63757465 5f6f6e65 7869745f
140006230  7461626c 6500c200 5f637274 5f617465
140006240  78697400 c1005f63 72745f61 745f7175
140006250  69636b5f 65786974 00004b05 7465726d
140006260  696e6174 65007563 72746261 7365642e
140006270  646c6c00
~~~

.data
~~~
140007000  72756e20 25732025 640a0000 00000000
140007010  646f6e65 20257320 256c6c75 0a000000
140007020  7469636b 7320256c 6c750a00 00000000
140007030  45525220 6d656d00 7461736b 00000000
140007040  45525220 7461736b 2025640a 00000000
140007050  45525220 7461736b 2025640a 00000000
140007060  45525220 7461736b 2025640a 00000000
140007070  45525220 7461736b 2025640a 00000000
140007080  45525220 6d656d00 ffffffff 01000000
140007090  01000000 02000000 00000800 00000000
1400070A0  00000002 00000000 ffffffff ffffffff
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
1400071B0  00000000 00000000 00000000 00000000
1400071C0  00000000 00000000 00000000 00000000
1400071D0  00000000 00000000 00000000 00000000
1400071E0  00000000 00000000 00000000 00000000
1400071F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400052D8 -> 1400051D8 "P@"  00000000 00000000
140005380 -> 1400051E0 "p@"  e8510040 01000000
140005388 -> 1400051E8 "p@"  f0510040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001446  mov qword ptr [rsp+30h],rax
14000144B  mov rax,qword ptr [rsp+30h]
140001450  mov dword ptr [rax+24h],0
140001457  mov rax,qword ptr [rsp+30h]
14000145C  mov rcx,qword ptr [rax+28h]
140001460  call 00000001400022E0
140001465  mov rax,qword ptr [rsp+30h]
14000146A  cmp dword ptr [rax+20h],0
14000146E  je 0000000140001497
140001470  mov rax,qword ptr [rsp+30h]
140001475  mov r8,qword ptr [0000000140009790h]
14000147C  mov rdx,rax
14000147F  lea rcx,[0000000140007010h]
140001486  call 0000000140001BD0

1400014E7  nop
1400014E8  jmp 00000001400014FC
1400014EA  mov edx,dword ptr [rsp+2Ch]
1400014EE  mov rax,qword ptr [rsp+30h]
1400014F3  mov ecx,dword ptr [rax+10h]
1400014F6  call 0000000140001590
1400014FB  nop
1400014FC  mov rax,qword ptr [0000000140009790h]
140001503  inc rax
140001506  mov qword ptr [0000000140009790h],rax
14000150D  jmp 000000014000133C
140001512  mov rdx,qword ptr [0000000140009790h]
140001519  lea rcx,[0000000140007020h]
140001520  call 0000000140001BD0

140001AD6  inc eax
140001AD8  mov rcx,qword ptr [rsp+30h]
140001ADD  cmp eax,dword ptr [rcx+14h]
140001AE0  jne 0000000140001AEC
140001AE2  mov dword ptr [rsp+24h],1
140001AEA  jmp 0000000140001AF4
140001AEC  mov dword ptr [rsp+24h],0
140001AF4  mov eax,dword ptr [rsp+24h]
140001AF8  mov dword ptr [rsp+2Ch],eax
140001AFC  mov rax,qword ptr [rsp+30h]
140001B01  mov r8d,dword ptr [rsp+20h]
140001B06  mov rdx,rax
140001B09  lea rcx,[0000000140007000h]
140001B10  call 0000000140001BD0

14000204C  mov qword ptr [rsp+30h],rax
140002051  jmp 0000000140001F89
140002056  cmp qword ptr [rsp+58h],6
14000205C  jne 000000014000207F
14000205E  mov eax,8
140002063  imul rax,rax,0
140002067  lea rdx,[0000000140007038h]
14000206E  mov rcx,qword ptr [rsp+rax+0000000000000090h]
140002076  call 0000000140003F38
14000207B  test eax,eax
14000207D  je 000000014000209C
14000207F  mov edx,dword ptr [rsp+38h]
140002083  lea rcx,[0000000140007040h]
14000208A  call 0000000140001BD0

1400020E8  mov rcx,qword ptr [rsp+rax+0000000000000090h]
1400020F0  call 0000000140001D50
1400020F5  test eax,eax
1400020F7  je 0000000140002118
1400020F9  mov eax,8
1400020FE  imul rax,rax,5
140002102  lea rdx,[rsp+70h]
140002107  mov rcx,qword ptr [rsp+rax+0000000000000090h]
14000210F  call 0000000140001D50
140002114  test eax,eax
140002116  jne 0000000140002135
140002118  mov edx,dword ptr [rsp+38h]
14000211C  lea rcx,[0000000140007050h]
140002123  call 0000000140001BD0

14000213A  imul rax,rax,1
14000213E  mov ecx,dword ptr [rsp+70h]
140002142  mov dword ptr [rsp+20h],ecx
140002146  mov r9d,dword ptr [rsp+74h]
14000214B  mov r8d,dword ptr [rsp+78h]
140002150  mov edx,dword ptr [rsp+7Ch]
140002154  mov rcx,qword ptr [rsp+rax+0000000000000090h]
14000215C  call 0000000140001000
140002161  mov dword ptr [rsp+48h],eax
140002165  cmp dword ptr [rsp+48h],0
14000216A  jne 0000000140002186
14000216C  mov edx,dword ptr [rsp+38h]
140002170  lea rcx,[0000000140007060h]
140002177  call 0000000140001BD0
14000217C  mov dword ptr [rsp+3Ch],2
140002184  jmp 00000001400021CA
140002186  cmp dword ptr [rsp+48h],0
14000218B  jge 00000001400021A7
14000218D  mov edx,dword ptr [rsp+38h]
140002191  lea rcx,[0000000140007070h]
140002198  call 0000000140001BD0
~~~

---

## CLI contract

# p06_sched — CLI contract

    p06_sched

Read task descriptions from stdin, one per line. The name is a text token
and the remaining fields are decimal integers.

    task <name> <prio> <burst> <sleep_every> <sleep_for>

Write a trace to stdout using `run <name> <i>` and `done <name> <tick>` lines,
followed by `ticks <total>`. Exit 0 on success, 2 for `ERR task <line>` and
3 for `ERR mem`. Errors go to stdout.

Example: the line `task a 0 3 0 1` produces the following trace.

    run a 0
    run a 1
    run a 2
    done a 2
    ticks 3

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p06_sched
 * variant: B0
 * binary_sha256: a3acec3892d118308dd34d40bfb61c270f43292d971b55a125b67f250262dfd5
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=518) ----
__int64 __fastcall sub_140001000(const char *a1, unsigned int a2, int a3, unsigned int a4, int a5)
{
  char v6; // [rsp+20h] [rbp-38h]
  char *v8; // [rsp+30h] [rbp-28h]
  size_t i; // [rsp+38h] [rbp-20h]
  size_t v10; // [rsp+40h] [rbp-18h]

  v10 = strlen(a1);
  if ( v10 == 0 || v10 >= 0x10 )
    return 0;
  for ( i = 0; i < v10; ++i )
  {
    v6 = a1[i];
    if ( (v6 < 97 || v6 > 122) && (v6 < 65 || v6 > 90) && (v6 < 48 || v6 > 57) && v6 != 95 )
      return 0;
  }
  if ( a2 >= 8 )
    return 0;
  if ( a3 < 1 || a3 > 1000 )
    return 0;
  if ( a4 > 0x3E8 )
    return 0;
  if ( a5 < 1 || a5 > 1000 )
    return 0;
  if ( dword_140007720 >= 32 )
    return 0xFFFFFFFFLL;
  v8 = (char *)&unk_140007120 + 48 * dword_140007720;
  memset(v8, 0, 0x30u);
  memcpy(v8, a1, v10 + 1);
  *((_DWORD *)v8 + 4) = a2;
  *((_DWORD *)v8 + 5) = a3;
  *((_DWORD *)v8 + 6) = a4;
  *((_DWORD *)v8 + 7) = a5;
  *((_QWORD *)v8 + 5) = 0;
  ++dword_140007720;
  return 1;
}

// ---- 0x140001210 sub_140001210 (size=887) ----
__int64 sub_140001210()
{
  int j; // [rsp+20h] [rbp-68h]
  int k; // [rsp+20h] [rbp-68h]
  int m; // [rsp+20h] [rbp-68h]
  int i; // [rsp+24h] [rbp-64h]
  int v5; // [rsp+24h] [rbp-64h]
  int v6; // [rsp+28h] [rbp-60h]
  unsigned int v7; // [rsp+2Ch] [rbp-5Ch]
  char *v8; // [rsp+30h] [rbp-58h]
  __int64 v9; // [rsp+38h] [rbp-50h]
  _DWORD v10[6]; // [rsp+40h] [rbp-48h]
  _BYTE v11[48]; // [rsp+58h] [rbp-30h] BYREF

  qword_1400097A0 = sub_1400021F0();
  if ( qword_1400097A0 == 0 )
    return 0;
  for ( i = 0; i < 8; ++i )
  {
    dword_140007F24[i] = 0;
    dword_140007F44[i] = 0;
    dword_140007F64[i] = 0;
  }
  dword_140009788 = 0;
  qword_140009790 = 0;
  qword_140009798 = 0;
  for ( j = 0; j < dword_140007720; ++j )
  {
    *((_QWORD *)&unk_140007120 + 6 * j + 5) = sub_140002240(sub_140001A80, j);
    if ( *((_QWORD *)&unk_140007120 + 6 * j + 5) == 0 )
      return 0;
    sub_140001590(*((unsigned int *)&unk_140007120 + 12 * j + 4), (unsigned int)j);
  }
  v6 = dword_140007720;
  while ( v6 > 0 )
  {
    while ( dword_140009788 > 0 && unk_140007F88 <= (unsigned __int64)qword_140009790 )
    {
      qmemcpy(v10, (const void *)sub_140001890(v11), sizeof(v10));
      sub_140001590(*((unsigned int *)&unk_140007120 + 12 * v10[4] + 4), v10[4]);
    }
    v5 = -1;
    for ( k = 7; k >= 0; --k )
    {
      if ( dword_140007F64[k] > 0 )
      {
        v5 = k;
        break;
      }
    }
    if ( v5 >= 0 )
    {
      v7 = sub_140001620((unsigned int)v5);
      v8 = (char *)&unk_140007120 + 48 * (int)v7;
      *((_DWORD *)v8 + 9) = 0;
      sub_1400022E0(*((_QWORD *)v8 + 5));
      if ( *((_DWORD *)v8 + 8) != 0 )
      {
        sub_140001BD0("done %s %llu\n", v8, qword_140009790);
        --v6;
      }
      else if ( *((_DWORD *)v8 + 9) != 0 )
      {
        v9 = qword_140009798++;
        sub_140001730(*((int *)v8 + 7) + qword_140009790, v9, v7);
      }
      else
      {
        sub_140001590(*((unsigned int *)v8 + 4), v7);
      }
      ++qword_140009790;
    }
    else
    {
      if ( dword_140009788 == 0 )
        break;
      qword_140009790 = unk_140007F88;
    }
  }
  sub_140001BD0("ticks %llu\n", qword_140009790);
  for ( m = 0; m < dword_140007720; ++m )
  {
    sub_140002310(*((_QWORD *)&unk_140007120 + 6 * m + 5));
    *((_QWORD *)&unk_140007120 + 6 * m + 5) = 0;
  }
  return 1;
}

// ---- 0x140001590 sub_140001590 (size=134) ----
__int64 __fastcall sub_140001590(int a1, int a2)
{
  __int64 result; // rax
  int v3; // [rsp+0h] [rbp-18h]

  v3 = dword_140007F44[a1];
  dword_140007724[64 * (__int64)a1 + v3] = a2;
  dword_140007F44[a1] = (v3 + 1) % 64;
  result = (unsigned int)(dword_140007F64[a1] + 1);
  dword_140007F64[a1] = result;
  return result;
}

// ---- 0x140001620 sub_140001620 (size=134) ----
__int64 __fastcall sub_140001620(int a1)
{
  int v2; // [rsp+0h] [rbp-18h]
  unsigned int v3; // [rsp+4h] [rbp-14h]

  v2 = dword_140007F24[a1];
  v3 = dword_140007724[64 * (__int64)a1 + v2];
  dword_140007F24[a1] = (v2 + 1) % 64;
  --dword_140007F64[a1];
  return v3;
}

// ---- 0x1400016B0 sub_1400016B0 (size=118) ----
_BOOL8 __fastcall sub_1400016B0(_QWORD *a1, _QWORD *a2)
{
  if ( *a1 == *a2 )
    return a1[1] < a2[1];
  else
    return *a1 < *a2;
}

// ---- 0x140001730 sub_140001730 (size=340) ----
__int64 __fastcall sub_140001730(__int64 a1, __int64 a2, int a3)
{
  __int64 result; // rax
  int v4; // [rsp+20h] [rbp-58h]
  unsigned int v5; // [rsp+24h] [rbp-54h]
  _QWORD v6[3]; // [rsp+28h] [rbp-50h]
  _BYTE v7[24]; // [rsp+40h] [rbp-38h]

  v4 = dword_140009788++;
  v6[0] = a1;
  v6[1] = a2;
  LODWORD(v6[2]) = a3;
  result = 24LL * v4;
  qmemcpy((char *)qword_140007F88 + result, v6, 24);
  while ( v4 > 0 )
  {
    v5 = (v4 - 1) / 2;
    result = sub_1400016B0(&qword_140007F88[3 * v4], &qword_140007F88[3 * (int)v5]);
    if ( (_DWORD)result == 0 )
      break;
    qmemcpy(v7, &qword_140007F88[3 * v4], sizeof(v7));
    qmemcpy(&qword_140007F88[3 * v4], &qword_140007F88[3 * (int)v5], 24);
    qmemcpy(&qword_140007F88[3 * (int)v5], v7, 24);
    result = v5;
    v4 = (v4 - 1) / 2;
  }
  return result;
}

// ---- 0x140001890 sub_140001890 (size=486) ----
void *__fastcall sub_140001890(void *a1)
{
  int v2; // [rsp+20h] [rbp-68h]
  int i; // [rsp+24h] [rbp-64h]
  int v4; // [rsp+28h] [rbp-60h]
  int v5; // [rsp+2Ch] [rbp-5Ch]
  int v6; // [rsp+30h] [rbp-58h]
  _BYTE v7[24]; // [rsp+38h] [rbp-50h]
  _BYTE v8[24]; // [rsp+50h] [rbp-38h]

  qmemcpy(v8, qword_140007F88, sizeof(v8));
  v5 = --dword_140009788;
  qmemcpy(qword_140007F88, &qword_140007F88[3 * dword_140009788], 24);
  for ( i = 0; ; i = v2 )
  {
    v4 = 2 * i + 1;
    v6 = 2 * i + 2;
    v2 = i;
    if ( v4 < v5 && sub_1400016B0(&qword_140007F88[3 * v4], &qword_140007F88[3 * i]) )
      v2 = 2 * i + 1;
    if ( v6 < v5 && sub_1400016B0(&qword_140007F88[3 * v6], &qword_140007F88[3 * v2]) )
      v2 = 2 * i + 2;
    if ( v2 == i )
      break;
    qmemcpy(v7, &qword_140007F88[3 * i], sizeof(v7));
    qmemcpy(&qword_140007F88[3 * i], &qword_140007F88[3 * v2], 24);
    qmemcpy(&qword_140007F88[3 * v2], v7, 24);
  }
  qmemcpy(a1, v8, 24);
  return a1;
}

// ---- 0x140001A80 sub_140001A80 (size=239) ----
void __fastcall __noreturn sub_140001A80(int a1)
{
  int i; // [rsp+20h] [rbp-28h]
  BOOL v2; // [rsp+2Ch] [rbp-1Ch]
  char *v3; // [rsp+30h] [rbp-18h]

  v3 = (char *)&unk_140007120 + 48 * a1;
  for ( i = 0; i < *((_DWORD *)v3 + 5); ++i )
  {
    v2 = i + 1 == *((_DWORD *)v3 + 5);
    sub_140001BD0("run %s %d\n", v3, i);
    if ( v2 )
    {
      *((_DWORD *)v3 + 8) = 1;
    }
    else if ( *((int *)v3 + 6) > 0 && (i + 1) % *((_DWORD *)v3 + 6) == 0 )
    {
      *((_DWORD *)v3 + 9) = 1;
    }
    sub_1400022E0(qword_1400097A0);
  }
  while ( 1 )
    ;
}

// ---- 0x140001B70 sub_140001B70 (size=8) ----
void *sub_140001B70()
{
  return &unk_140009848;
}

// ---- 0x140001B80 sub_140001B80 (size=68) ----
int __fastcall sub_140001B80(FILE *a1, const char *a2, __crt_locale_pointers *a3, va_list a4)
{
  unsigned __int64 *v4; // rax

  v4 = (unsigned __int64 *)sub_140001B70();
  return __stdio_common_vfprintf(*v4, a1, a2, a3, a4);
}

// ---- 0x140001BD0 sub_140001BD0 (size=88) ----
__int64 sub_140001BD0(const char *a1, ...)
{
  FILE *v1; // rax
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, a1);
  v1 = __acrt_iob_func(1u);
  return (unsigned int)sub_140001B80(v1, a1, nullptr, va);
}

// ---- 0x140001C30 sub_140001C30 (size=274) ----
char *__fastcall sub_140001C30(_QWORD *a1)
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

// ---- 0x140001D50 sub_140001D50 (size=142) ----
__int64 __fastcall sub_140001D50(const char *a1, int *a2)
{
  int v3; // [rsp+20h] [rbp-18h]
  char *EndPtr; // [rsp+28h] [rbp-10h] BYREF

  EndPtr = nullptr;
  if ( a1 == nullptr || *a1 == 0 )
    return 0;
  v3 = strtol(a1, &EndPtr, 10);
  if ( EndPtr == a1 || *EndPtr != 0 || v3 == 0x80000000 )
    return 0;
  *a2 = v3;
  return 1;
}

// ---- 0x140001DF0 sub_140001DF0 (size=1009) ----
__int64 sub_140001DF0()
{
  char *i; // [rsp+30h] [rbp-A8h]
  char *v2; // [rsp+30h] [rbp-A8h]
  int v3; // [rsp+38h] [rbp-A0h]
  unsigned int v4; // [rsp+3Ch] [rbp-9Ch]
  unsigned __int64 v5; // [rsp+40h] [rbp-98h]
  int v6; // [rsp+48h] [rbp-90h]
  char *Str; // [rsp+50h] [rbp-88h]
  unsigned __int64 v8; // [rsp+58h] [rbp-80h]
  char *Block; // [rsp+60h] [rbp-78h]
  unsigned __int64 v10; // [rsp+68h] [rbp-70h] BYREF
  int v11; // [rsp+70h] [rbp-68h] BYREF
  unsigned int v12; // [rsp+74h] [rbp-64h] BYREF
  int v13; // [rsp+78h] [rbp-60h] BYREF
  unsigned int v14; // [rsp+7Ch] [rbp-5Ch] BYREF
  size_t v15; // [rsp+80h] [rbp-58h]
  char *Str1[9]; // [rsp+90h] [rbp-48h]

  v10 = 0;
  v5 = 0;
  Block = sub_140001C30(&v10);
  v3 = 0;
  v4 = 0;
  if ( Block != nullptr )
  {
    while ( v5 < v10 )
    {
      v8 = 0;
      ++v3;
      Str = &Block[v5];
      while ( v5 < v10 && Block[v5] != 10 )
        ++v5;
      if ( v5 < v10 )
        Block[v5++] = 0;
      v15 = strlen(Str);
      if ( v15 != 0 && Str[v15 - 1] == 13 )
        Str[v15 - 1] = 0;
      for ( i = Str; *i == 32 || *i == 9; ++i )
        ;
      if ( *i != 0 && *i != 35 )
      {
        v2 = Str;
        while ( *v2 != 0 && v8 < 8 )
        {
          while ( *v2 == 32 || *v2 == 9 )
            ++v2;
          if ( *v2 == 0 )
            break;
          Str1[v8++] = v2;
          while ( *v2 != 0 && *v2 != 32 && *v2 != 9 )
            ++v2;
          if ( *v2 != 0 )
            *v2++ = 0;
        }
        if ( v8 != 6 || strcmp(Str1[0], Str2) != 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
        if ( (unsigned int)sub_140001D50(Str1[2], (int *)&v14) == 0
          || (unsigned int)sub_140001D50(Str1[3], &v13) == 0
          || (unsigned int)sub_140001D50(Str1[4], (int *)&v12) == 0
          || (unsigned int)sub_140001D50(Str1[5], &v11) == 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
        v6 = sub_140001000(Str1[1], v14, v13, v12, v11);
        if ( v6 == 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
        if ( v6 < 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
      }
    }
    if ( (unsigned int)sub_140001210() == 0 )
    {
      puts(aErrMem_0);
      v4 = 3;
    }
LABEL_50:
    free(Block);
    return v4;
  }
  else
  {
    puts(Buffer);
    return 3;
  }
}

// ---- 0x1400021F0 sub_1400021F0 (size=65) ----
LPVOID *sub_1400021F0()
{
  if ( lpFiber == nullptr )
  {
    lpFiber = ConvertThreadToFiber(nullptr);
    if ( lpFiber == nullptr )
      return nullptr;
    dword_1400097C0 = 1;
  }
  return &lpFiber;
}

// ---- 0x140002240 sub_140002240 (size=149) ----
_QWORD *__fastcall sub_140002240(__int64 a1, __int64 a2)
{
  _QWORD *lpParameter; // [rsp+20h] [rbp-18h]

  lpParameter = malloc(0x20u);
  if ( lpParameter == nullptr )
    return nullptr;
  lpParameter[1] = a1;
  lpParameter[2] = a2;
  *((_DWORD *)lpParameter + 6) = 0;
  *lpParameter = CreateFiber(0x10000u, StartAddress, lpParameter);
  if ( *lpParameter != 0 )
    return lpParameter;
  free(lpParameter);
  return nullptr;
}

// ---- 0x1400022E0 sub_1400022E0 (size=29) ----
void __fastcall sub_1400022E0(LPVOID *a1)
{
  SwitchToFiber(*a1);
}

// ---- 0x140002310 sub_140002310 (size=71) ----
void __fastcall sub_140002310(__int64 a1)
{
  if ( a1 != 0 && *(_DWORD *)(a1 + 24) == 0 )
  {
    if ( *(_QWORD *)a1 != 0 )
      DeleteFiber(*(LPVOID *)a1);
    free((void *)a1);
  }
}

// ---- 0x140002360 StartAddress (size=58) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

// ---- 0x1400023A0 sub_1400023A0 (size=188) ----
__int64 sub_1400023A0()
{
  int v0; // eax

  sub_1400026D0();
  sub_140002710();
  sub_1400026F0();
  if ( (unsigned __int8)sub_140002AE0(1) == 0 )
    _report_securityfailure(7);
  sub_1400032E0();
  sub_140002DC0(sub_140003330);
  if ( (unsigned int)sub_140002660() != 0 )
    _report_securityfailure(7);
  sub_140002FA0();
  if ( (unsigned int)sub_140003070() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140002F90();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_140002FE0() != 0 )
    sub_140002680();
  sub_140003150();
  if ( (unsigned int)sub_140003140() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x140002460 sub_140002460 (size=16) ----
__int64 sub_140002460()
{
  sub_140003020();
  return 0;
}

// ---- 0x140002470 sub_140002470 (size=27) ----
int sub_140002470()
{
  int v0; // eax

  sub_140003210();
  v0 = sub_140002F80();
  return set_new_mode(v0);
}

// ---- 0x1400024B0 sub_1400024B0 (size=422) ----
__int64 sub_1400024B0()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140002A90(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_1400028C0();
  if ( dword_1400097C8 == 1 )
    _report_securityfailure(7);
  if ( dword_1400097C8 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_1400097C8 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_140005200, (_PVFV *)&qword_140005210);
    dword_1400097C8 = 2;
  }
  sub_140002C80(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_1400030A0();
  if ( *v5 != nullptr && (unsigned __int8)sub_140002BF0(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_1400030B0();
  if ( *v6 != nullptr && (unsigned __int8)sub_140002BF0(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002690();
  if ( (unsigned __int8)sub_140003160() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_140002CB0(v1, 0);
  return Code;
}

// ---- 0x140002660 sub_140002660 (size=21) ----
errno_t sub_140002660()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_140002F50();
  return configure_narrow_argv(v0);
}

// ---- 0x140002680 sub_140002680 (size=14) ----
int sub_140002680()
{
  return initialize_narrow_environment();
}

// ---- 0x140002690 sub_140002690 (size=62) ----
__int64 sub_140002690()
{
  get_initial_narrow_environment();
  _p___argv();
  _p___argc();
  return sub_140001DF0();
}

// ---- 0x1400026D0 sub_1400026D0 (size=20) ----
void sub_1400026D0()
{
  set_app_type(_crt_console_app);
}

// ---- 0x1400026F0 sub_1400026F0 (size=29) ----
int *sub_1400026F0()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_140002F60();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x140002710 sub_140002710 (size=22) ----
errno_t sub_140002710()
{
  int v0; // eax

  v0 = sub_140002F70();
  return set_fmode(v0);
}

// ---- 0x140002750 sub_140002750 (size=198) ----
__int64 __fastcall sub_140002750(__int64 a1, unsigned __int64 a2)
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

// ---- 0x140002820 sub_140002820 (size=138) ----
bool __fastcall sub_140002820(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x1400028B0 sub_1400028B0 (size=10) ----
_TEB *sub_1400028B0()
{
  return NtCurrentTeb();
}

// ---- 0x1400028C0 sub_1400028C0 (size=98) ----
char sub_1400028C0()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_140003CB0() == 0 )
    return 0;
  StackBase = sub_1400028B0()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_1400097D0, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x140002930 sub_140002930 (size=47) ----
char sub_140002930()
{
  if ( (unsigned int)sub_140003CB0() != 0 )
  {
    sub_1400037C0();
  }
  else
  {
    if ( sub_140002660() != 0 )
      return 0;
    sub_140002680();
  }
  return 1;
}

// ---- 0x140002960 sub_140002960 (size=29) ----
bool sub_140002960()
{
  return (unsigned __int8)sub_140002AE0(0) != 0;
}

// ---- 0x140002980 sub_140002980 (size=48) ----
char sub_140002980()
{
  if ( (unsigned __int8)sub_140003FF0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003FF0() != 0 )
    return 1;
  sub_140004000();
  return 0;
}

// ---- 0x1400029B0 sub_1400029B0 (size=21) ----
char sub_1400029B0()
{
  sub_140004000();
  sub_140004000();
  return 1;
}

// ---- 0x1400029D0 sub_1400029D0 (size=102) ----
int __fastcall sub_1400029D0(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_140003CB0() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x140002A40 sub_140002A40 (size=48) ----
void sub_140002A40()
{
  if ( (unsigned int)sub_140003CB0() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_140004030() == 0 )
  {
    cexit();
  }
}

// ---- 0x140002A70 sub_140002A70 (size=22) ----
__int64 sub_140002A70()
{
  __int64 v0; // rcx

  sub_140004020(0);
  return sub_140004020(v0);
}

// ---- 0x140002A90 sub_140002A90 (size=74) ----
char __fastcall sub_140002A90(int a1)
{
  if ( a1 == 0 )
    byte_1400097D8 = 1;
  sub_1400037C0();
  if ( (unsigned __int8)sub_140003FE0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003FE0() != 0 )
    return 1;
  sub_140004010(0);
  return 0;
}

// ---- 0x140002AE0 sub_140002AE0 (size=261) ----
char __fastcall sub_140002AE0(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_1400097D9 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_140003CB0() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_1400097F8 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_1400097F8) != 0 )
      return 0;
  }
  byte_1400097D9 = 1;
  return 1;
}

// ---- 0x140002BF0 sub_140002BF0 (size=139) ----
bool __fastcall sub_140002BF0(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_140002820(0x140000000LL) )
    return false;
  v2 = sub_140002750(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140002C80 sub_140002C80 (size=47) ----
__int64 __fastcall sub_140002C80(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_140003CB0();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_1400097D0, 0);
  }
  return result;
}

// ---- 0x140002CB0 sub_140002CB0 (size=63) ----
char __fastcall sub_140002CB0(unsigned __int8 a1, char a2)
{
  if ( byte_1400097D8 != 0 && a2 != 0 )
    return 1;
  sub_140004010(a1);
  sub_140004010(a1);
  return 1;
}

// ---- 0x140002CF0 sub_140002CF0 (size=125) ----
void (__cdecl *__fastcall sub_140002CF0(void (__cdecl *a1)()))()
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

// ---- 0x140002D70 sub_140002D70 (size=75) ----
int __fastcall sub_140002D70(void (__cdecl *a1)())
{
  if ( stru_1400097F8._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_1400097F8, (_onexit_t)a1);
}

// ---- 0x140002DC0 sub_140002DC0 (size=51) ----
__int64 __fastcall sub_140002DC0(void (__cdecl *a1)())
{
  if ( sub_140002CF0(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x140002F40 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x140002F50 sub_140002F50 (size=6) ----
__int64 sub_140002F50()
{
  return 1;
}

// ---- 0x140002F60 sub_140002F60 (size=3) ----
__int64 sub_140002F60()
{
  return 0;
}

// ---- 0x140002F70 sub_140002F70 (size=6) ----
__int64 sub_140002F70()
{
  return 0x4000;
}

// ---- 0x140002F80 sub_140002F80 (size=3) ----
__int64 sub_140002F80()
{
  return 0;
}

// ---- 0x140002F90 sub_140002F90 (size=3) ----
__int64 sub_140002F90()
{
  return 0;
}

// ---- 0x140002FA0 sub_140002FA0 (size=23) ----
void sub_140002FA0()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x140002FC0 sub_140002FC0 (size=22) ----
__int64 sub_140002FC0()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x140002FE0 sub_140002FE0 (size=3) ----
char sub_140002FE0()
{
  return 1;
}

// ---- 0x140002FF0 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140003000 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x140003010 sub_140003010 (size=8) ----
void *sub_140003010()
{
  return &unk_140009828;
}

// ---- 0x140003020 sub_140003020 (size=69) ----
__int64 sub_140003020()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140001B70();
  *v1 |= 0x24uLL;
  v2 = sub_140003010();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140003070 sub_140003070 (size=37) ----
_BOOL8 sub_140003070()
{
  return dword_14000708C == 0;
}

// ---- 0x1400030A0 sub_1400030A0 (size=8) ----
void *sub_1400030A0()
{
  return &unk_140009858;
}

// ---- 0x1400030B0 sub_1400030B0 (size=8) ----
void *sub_1400030B0()
{
  return &unk_140009850;
}

// ---- 0x1400030C0 sub_1400030C0 (size=15) ----
void sub_1400030C0()
{
  dword_140009830 = 0;
}

// ---- 0x1400030DC nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x1400030E0 sub_1400030E0 (size=81) ----
__int64 sub_1400030E0()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x140003140 sub_140003140 (size=14) ----
__int64 sub_140003140()
{
  return sub_140003230();
}

// ---- 0x140003150 sub_140003150 (size=3) ----
__int64 sub_140003150()
{
  return 0;
}

// ---- 0x140003160 sub_140003160 (size=166) ----
bool sub_140003160()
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

// ---- 0x140003210 sub_140003210 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_140003210()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x140003230 sub_140003230 (size=3) ----
__int64 sub_140003230()
{
  return 0;
}

// ---- 0x140003240 TopLevelExceptionFilter (size=155) ----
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

// ---- 0x1400032E0 sub_1400032E0 (size=66) ----
void __spoils<> sub_1400032E0()
{
  ;
}

// ---- 0x140003330 sub_140003330 (size=66) ----
void __spoils<> sub_140003330()
{
  ;
}

// ---- 0x140003380 sub_140003380 (size=6) ----
void sub_140003380()
{
  ;
}

// ---- 0x140003390 sub_140003390 (size=30) ----
__int64 __fastcall sub_140003390(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x1400033B0 sub_1400033B0 (size=24) ----
__int64 __fastcall sub_1400033B0(__int64 a1)
{
  return sub_140003390(a1);
}

// ---- 0x1400033D0 sub_1400033D0 (size=29) ----
__int64 __fastcall sub_1400033D0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003520(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x1400033F0 sub_1400033F0 (size=35) ----
__int64 __fastcall sub_1400033F0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003520(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x140003420 sub_140003420 (size=6) ----
void sub_140003420()
{
  ;
}

// ---- 0x140003430 sub_140003430 (size=39) ----
__int64 __fastcall sub_140003430(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003520(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003460(a1);
  return result;
}

// ---- 0x140003460 sub_140003460 (size=49) ----
__int64 (__fastcall *__fastcall sub_140003460(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400033B0((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x1400034A0 sub_1400034A0 (size=39) ----
__int64 __fastcall sub_1400034A0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003520(a1);
  if ( (_DWORD)result != 0 )
    return sub_1400034D0(a1);
  return result;
}

// ---- 0x1400034D0 sub_1400034D0 (size=66) ----
__int64 (__fastcall *__fastcall sub_1400034D0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400033B0((__int64)&unk_140009838);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003520 sub_140003520 (size=107) ----
_BOOL8 __fastcall sub_140003520(void *a1)
{
  return a1 == &unk_140005500;
}

// ---- 0x140003590 sub_140003590 (size=37) ----
__int64 __fastcall sub_140003590(__int64 a1)
{
  return _InterlockedExchange64(&qword_140009838, a1);
}

// ---- 0x1400035C0 sub_1400035C0 (size=63) ----
__int64 __fastcall sub_1400035C0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003700(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003520(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x140003600 sub_140003600 (size=69) ----
__int64 __fastcall sub_140003600(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003700(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003520(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x140003650 sub_140003650 (size=16) ----
void sub_140003650()
{
  ;
}

// ---- 0x140003660 sub_140003660 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003660(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003700(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003520(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003460((__int64)a1);
  }
  return result;
}

// ---- 0x1400036B0 sub_1400036B0 (size=73) ----
__int64 (__fastcall *__fastcall sub_1400036B0(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003700(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003520(a1);
    if ( (_DWORD)result != 0 )
      return sub_1400034D0((__int64)a1);
  }
  return result;
}

// ---- 0x140003700 sub_140003700 (size=105) ----
_BOOL8 __fastcall sub_140003700(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140005500 + a2) > a3;
}

// ---- 0x140003770 sub_140003770 (size=55) ----
_BOOL8 sub_140003770()
{
  return sub_1400033B0((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140003380;
}

// ---- 0x1400037B0 sub_1400037B0 (size=3) ----
__int64 sub_1400037B0()
{
  return 0;
}

// ---- 0x1400037C0 sub_1400037C0 (size=1261) ----
__int64 sub_1400037C0()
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
    qword_140007098 = 0x8000;
    qword_1400070A0 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_140009840 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_140009840 |= 2u;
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
  dword_140007090 = 1;
  dword_140007094 = 2;
  qword_1400070A8 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140007090 = 2;
    dword_140007094 |= 4u;
    qword_1400070A8 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x140003CB0 sub_140003CB0 (size=37) ----
_BOOL8 sub_140003CB0()
{
  return dword_140007110 != 0;
}

// ---- 0x140003E5C nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140003E67 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x140003E7C nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140003E95 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x140003FE0 sub_140003FE0 (size=3) ----
char sub_140003FE0()
{
  return 1;
}

// ---- 0x140003FF0 sub_140003FF0 (size=3) ----
char sub_140003FF0()
{
  return 1;
}

// ---- 0x140004000 sub_140004000 (size=3) ----
char sub_140004000()
{
  return 1;
}

// ---- 0x140004010 sub_140004010 (size=7) ----
char sub_140004010()
{
  return 1;
}

// ---- 0x140004020 sub_140004020 (size=7) ----
char sub_140004020()
{
  return 1;
}

// ---- 0x140004030 sub_140004030 (size=3) ----
__int64 sub_140004030()
{
  return 0;
}

// ---- 0x140004050 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004070 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004080 sub_140004080 (size=48) ----
int __fastcall sub_140004080(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x1400040B0 sub_1400040B0 (size=61) ----
__int64 __fastcall sub_1400040B0(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
