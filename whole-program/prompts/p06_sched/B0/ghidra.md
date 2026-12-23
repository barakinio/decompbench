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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=518) ----

undefined8 FUN_140001000(char *param_1,int param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  bool bVar2;
  size_t sVar3;
  undefined8 uVar4;
  longlong lVar5;
  ulonglong local_20;
  
  sVar3 = strlen(param_1);
  if ((sVar3 == 0) || (0xf < sVar3)) {
    uVar4 = 0;
  }
  else {
    for (local_20 = 0; local_20 < sVar3; local_20 = local_20 + 1) {
      cVar1 = param_1[local_20];
      if ((((cVar1 < 'a') || ('z' < cVar1)) && ((cVar1 < 'A' || ('Z' < cVar1)))) &&
         (((cVar1 < '0' || ('9' < cVar1)) && (cVar1 != '_')))) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
      }
      if (!bVar2) {
        return 0;
      }
    }
    if ((param_2 < 0) || (7 < param_2)) {
      uVar4 = 0;
    }
    else if ((param_3 < 1) || (1000 < param_3)) {
      uVar4 = 0;
    }
    else if ((param_4 < 0) || (1000 < param_4)) {
      uVar4 = 0;
    }
    else if ((param_5 < 1) || (1000 < param_5)) {
      uVar4 = 0;
    }
    else if (DAT_140007720 < 0x20) {
      lVar5 = (longlong)DAT_140007720 * 0x30;
      memset(&DAT_140007120 + lVar5,0,0x30);
      memcpy(&DAT_140007120 + lVar5,param_1,sVar3 + 1);
      *(int *)(&DAT_140007130 + lVar5) = param_2;
      *(int *)(&DAT_140007134 + lVar5) = param_3;
      *(int *)(&DAT_140007138 + lVar5) = param_4;
      *(int *)(&DAT_14000713c + lVar5) = param_5;
      *(undefined8 *)(&DAT_140007148 + lVar5) = 0;
      DAT_140007720 = DAT_140007720 + 1;
      uVar4 = 1;
    }
    else {
      uVar4 = 0xffffffff;
    }
  }
  return uVar4;
}

// ---- 0x140001210 FUN_140001210 (size=887) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001210(undefined8 param_1,undefined8 param_2,ulonglong param_3,undefined8 param_4)

{
  uint uVar1;
  longlong *plVar2;
  undefined1 *puVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined1 *puVar7;
  int local_68;
  int local_64;
  int local_60;
  undefined1 local_48 [16];
  int local_38;
  undefined1 local_30 [32];
  
  DAT_1400097a0 = FUN_1400021f0();
  if (DAT_1400097a0 == (undefined8 *)0x0) {
    uVar5 = 0;
  }
  else {
    for (local_64 = 0; local_64 < 8; local_64 = local_64 + 1) {
      *(undefined4 *)(&DAT_140007f24 + (longlong)local_64 * 4) = 0;
      *(undefined4 *)(&DAT_140007f44 + (longlong)local_64 * 4) = 0;
      *(undefined4 *)(&DAT_140007f64 + (longlong)local_64 * 4) = 0;
    }
    DAT_140009788 = 0;
    DAT_140009790 = 0;
    DAT_140009798 = 0;
    for (local_68 = 0; local_68 < DAT_140007720; local_68 = local_68 + 1) {
      plVar2 = FUN_140002240(0x140001a80,(longlong)local_68);
      *(longlong **)(&DAT_140007148 + (longlong)local_68 * 0x30) = plVar2;
      if (*(longlong *)(&DAT_140007148 + (longlong)local_68 * 0x30) == 0) {
        return 0;
      }
      FUN_140001590(*(int *)(&DAT_140007130 + (longlong)local_68 * 0x30),local_68);
    }
    local_60 = DAT_140007720;
    while (0 < local_60) {
      while ((0 < DAT_140009788 && (_DAT_140007f88 <= DAT_140009790))) {
        puVar3 = FUN_140001890(local_30);
        puVar7 = local_48;
        for (lVar6 = 0x18; lVar6 != 0; lVar6 = lVar6 + -1) {
          *puVar7 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar7 = puVar7 + 1;
        }
        FUN_140001590(*(int *)(&DAT_140007130 + (longlong)local_38 * 0x30),local_38);
      }
      local_64 = -1;
      for (local_68 = 7; -1 < local_68; local_68 = local_68 + -1) {
        if (0 < *(int *)(&DAT_140007f64 + (longlong)local_68 * 4)) {
          local_64 = local_68;
          break;
        }
      }
      if (local_64 < 0) {
        if (DAT_140009788 == 0) break;
        DAT_140009790 = _DAT_140007f88;
      }
      else {
        uVar1 = FUN_140001620(local_64);
        lVar4 = (longlong)(int)uVar1 * 0x30;
        *(undefined4 *)(&DAT_140007144 + lVar4) = 0;
        FUN_1400022e0(*(undefined8 **)(&DAT_140007148 + lVar4));
        lVar6 = DAT_140009798;
        if (*(int *)(&DAT_140007140 + lVar4) == 0) {
          if (*(int *)(&DAT_140007144 + lVar4) == 0) {
            FUN_140001590(*(int *)(&DAT_140007130 + lVar4),uVar1);
          }
          else {
            DAT_140009798 = DAT_140009798 + 1;
            param_3 = (ulonglong)uVar1;
            FUN_140001730(DAT_140009790 + (longlong)*(int *)(&DAT_14000713c + lVar4),lVar6,uVar1);
          }
        }
        else {
          param_3 = DAT_140009790;
          FUN_140001bd0(s_done__s__llu_140007010,&DAT_140007120 + lVar4,DAT_140009790,param_4);
          local_60 = local_60 + -1;
        }
        DAT_140009790 = DAT_140009790 + 1;
      }
    }
    FUN_140001bd0(s_ticks__llu_140007020,DAT_140009790,param_3,param_4);
    for (local_68 = 0; local_68 < DAT_140007720; local_68 = local_68 + 1) {
      FUN_140002310(*(longlong **)(&DAT_140007148 + (longlong)local_68 * 0x30));
      *(undefined8 *)(&DAT_140007148 + (longlong)local_68 * 0x30) = 0;
    }
    uVar5 = 1;
  }
  return uVar5;
}

// ---- 0x140001590 FUN_140001590 (size=134) ----

void FUN_140001590(int param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(&DAT_140007f44 + (longlong)param_1 * 4);
  *(undefined4 *)(&DAT_140007724 + (longlong)iVar1 * 4 + (longlong)param_1 * 0x100) = param_2;
  iVar1 = iVar1 + 1;
  uVar2 = iVar1 >> 0x1f & 0x3f;
  *(uint *)(&DAT_140007f44 + (longlong)param_1 * 4) = (iVar1 + uVar2 & 0x3f) - uVar2;
  *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) =
       *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) + 1;
  return;
}

// ---- 0x140001620 FUN_140001620 (size=134) ----

undefined4 FUN_140001620(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = *(undefined4 *)
           (&DAT_140007724 +
           (longlong)*(int *)(&DAT_140007f24 + (longlong)param_1 * 4) * 4 +
           (longlong)param_1 * 0x100);
  iVar2 = *(int *)(&DAT_140007f24 + (longlong)param_1 * 4) + 1;
  uVar3 = iVar2 >> 0x1f & 0x3f;
  *(uint *)(&DAT_140007f24 + (longlong)param_1 * 4) = (iVar2 + uVar3 & 0x3f) - uVar3;
  *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) =
       *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) + -1;
  return uVar1;
}

// ---- 0x1400016B0 FUN_1400016b0 (size=118) ----

bool FUN_1400016b0(ulonglong *param_1,ulonglong *param_2)

{
  bool bVar1;
  
  if (*param_1 == *param_2) {
    bVar1 = param_2[1] <= param_1[1];
  }
  else {
    bVar1 = *param_2 <= *param_1;
  }
  return !bVar1;
}

// ---- 0x140001730 FUN_140001730 (size=340) ----

void FUN_140001730(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  bool bVar1;
  int iVar2;
  undefined7 extraout_var;
  longlong lVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  int local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined4 local_40;
  undefined1 local_38 [40];
  
  local_58 = DAT_140009788;
  local_50 = param_1;
  local_48 = param_2;
  local_40 = param_3;
  puVar4 = &local_50;
  puVar5 = &DAT_140007f88 + (longlong)DAT_140009788 * 0x18;
  DAT_140009788 = DAT_140009788 + 1;
  for (lVar3 = 0x18; lVar3 != 0; lVar3 = lVar3 + -1) {
    *puVar5 = *(undefined1 *)puVar4;
    puVar4 = (undefined8 *)((longlong)puVar4 + 1);
    puVar5 = puVar5 + 1;
  }
  while( true ) {
    if (local_58 < 1) {
      return;
    }
    iVar2 = (local_58 + -1) / 2;
    bVar1 = FUN_1400016b0((ulonglong *)(&DAT_140007f88 + (longlong)local_58 * 0x18),
                          (ulonglong *)(&DAT_140007f88 + (longlong)iVar2 * 0x18));
    if ((int)CONCAT71(extraout_var,bVar1) == 0) break;
    puVar5 = &DAT_140007f88 + (longlong)local_58 * 0x18;
    puVar6 = local_38;
    for (lVar3 = 0x18; lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    puVar5 = &DAT_140007f88 + (longlong)iVar2 * 0x18;
    puVar6 = &DAT_140007f88 + (longlong)local_58 * 0x18;
    for (lVar3 = 0x18; lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    puVar5 = local_38;
    puVar6 = &DAT_140007f88 + (longlong)iVar2 * 0x18;
    for (lVar3 = 0x18; local_58 = iVar2, lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
  }
  return;
}

// ---- 0x140001890 FUN_140001890 (size=486) ----

undefined1 * FUN_140001890(undefined1 *param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  int local_68;
  int local_64;
  undefined1 local_50 [24];
  undefined1 local_38 [40];
  
  puVar6 = &DAT_140007f88;
  puVar7 = local_38;
  for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  iVar4 = DAT_140009788 + -1;
  puVar6 = &DAT_140007f88 + (longlong)iVar4 * 0x18;
  puVar7 = &DAT_140007f88;
  DAT_140009788 = iVar4;
  for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  local_64 = 0;
  while( true ) {
    iVar1 = local_64 * 2 + 1;
    iVar2 = local_64 * 2 + 2;
    local_68 = local_64;
    if (iVar1 < iVar4) {
      bVar3 = FUN_1400016b0((ulonglong *)(&DAT_140007f88 + (longlong)iVar1 * 0x18),
                            (ulonglong *)(&DAT_140007f88 + (longlong)local_64 * 0x18));
      if ((int)CONCAT71(extraout_var,bVar3) != 0) {
        local_68 = iVar1;
      }
    }
    if (iVar2 < iVar4) {
      bVar3 = FUN_1400016b0((ulonglong *)(&DAT_140007f88 + (longlong)iVar2 * 0x18),
                            (ulonglong *)(&DAT_140007f88 + (longlong)local_68 * 0x18));
      if ((int)CONCAT71(extraout_var_00,bVar3) != 0) {
        local_68 = iVar2;
      }
    }
    if (local_68 == local_64) break;
    puVar6 = &DAT_140007f88 + (longlong)local_64 * 0x18;
    puVar7 = local_50;
    for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    puVar6 = &DAT_140007f88 + (longlong)local_68 * 0x18;
    puVar7 = &DAT_140007f88 + (longlong)local_64 * 0x18;
    for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    puVar6 = local_50;
    puVar7 = &DAT_140007f88 + (longlong)local_68 * 0x18;
    for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    local_64 = local_68;
  }
  puVar6 = local_38;
  puVar7 = param_1;
  for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  return param_1;
}

// ---- 0x140001A80 FUN_140001a80 (size=234) ----

void FUN_140001a80(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  longlong lVar2;
  uint local_28;
  
  lVar2 = (longlong)param_1 * 0x30;
  for (local_28 = 0; (int)local_28 < *(int *)(&DAT_140007134 + lVar2); local_28 = local_28 + 1) {
    iVar1 = *(int *)(&DAT_140007134 + lVar2);
    FUN_140001bd0(s_run__s__d_140007000,&DAT_140007120 + lVar2,(ulonglong)local_28,param_4);
    if (local_28 + 1 == iVar1) {
      *(undefined4 *)(&DAT_140007140 + lVar2) = 1;
    }
    else if ((0 < *(int *)(&DAT_140007138 + lVar2)) &&
            ((int)(local_28 + 1) % *(int *)(&DAT_140007138 + lVar2) == 0)) {
      *(undefined4 *)(&DAT_140007144 + lVar2) = 1;
    }
    FUN_1400022e0(DAT_1400097a0);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001B70 FUN_140001b70 (size=8) ----

undefined * FUN_140001b70(void)

{
  return &DAT_140009848;
}

// ---- 0x140001B80 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_140001b70();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x140001BD0 FUN_140001bd0 (size=88) ----

int FUN_140001bd0(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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

// ---- 0x140001C30 FUN_140001c30 (size=274) ----

void * FUN_140001c30(size_t *param_1)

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

// ---- 0x140001D50 FUN_140001d50 (size=142) ----

undefined8 FUN_140001d50(char *param_1,long *param_2)

{
  long lVar1;
  undefined8 uVar2;
  char *local_10 [2];
  
  local_10[0] = (char *)0x0;
  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar2 = 0;
  }
  else {
    lVar1 = strtol(param_1,local_10,10);
    if ((local_10[0] == param_1) ||
       (((*local_10[0] != '\0' || (lVar1 < -0x7fffffff)) || (0x7fffffff < lVar1)))) {
      uVar2 = 0;
    }
    else {
      *param_2 = lVar1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140001DF0 FUN_140001df0 (size=1009) ----

undefined4 FUN_140001df0(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  size_t sVar1;
  int iVar2;
  void *_Memory;
  undefined8 uVar3;
  size_t *_Str;
  size_t *psVar4;
  size_t *local_a8;
  uint local_a0;
  undefined4 local_9c;
  ulonglong local_98;
  ulonglong local_80;
  size_t local_70;
  int local_68;
  uint local_64;
  uint local_60;
  uint local_5c;
  size_t local_58;
  char *apcStack_48 [9];
  
  local_70 = 0;
  local_98 = 0;
  psVar4 = &local_70;
  _Memory = FUN_140001c30(psVar4);
  local_a0 = 0;
  local_9c = 0;
  if (_Memory == (void *)0x0) {
    puts(s_ERR_mem_140007030);
    local_9c = 3;
  }
  else {
    do {
      do {
        if (local_70 <= local_98) {
          uVar3 = FUN_140001210(psVar4,param_2,param_3,param_4);
          if ((int)uVar3 == 0) {
            puts(s_ERR_mem_140007080);
            local_9c = 3;
          }
          goto LAB_1400021ca;
        }
        local_80 = 0;
        local_a0 = local_a0 + 1;
        _Str = (size_t *)((longlong)_Memory + local_98);
        for (; (local_98 < local_70 && (*(char *)((longlong)_Memory + local_98) != '\n'));
            local_98 = local_98 + 1) {
        }
        if (local_98 < local_70) {
          *(undefined1 *)((longlong)_Memory + local_98) = 0;
          local_98 = local_98 + 1;
        }
        psVar4 = _Str;
        local_58 = strlen((char *)_Str);
        local_a8 = _Str;
        if ((local_58 != 0) &&
           (psVar4 = (size_t *)((longlong)_Str + local_58), *(char *)((longlong)psVar4 + -1) == '\r'
           )) {
          psVar4 = (size_t *)((longlong)_Str + local_58);
          *(undefined1 *)((longlong)psVar4 + -1) = 0;
        }
        for (; ((char)*local_a8 == ' ' || ((char)*local_a8 == '\t'));
            local_a8 = (size_t *)((longlong)local_a8 + 1)) {
        }
      } while (((char)*local_a8 == '\0') || (sVar1 = *local_a8, local_a8 = _Str, (char)sVar1 == '#')
              );
      while (((char)*local_a8 != '\0' && (local_80 < 8))) {
        for (; ((char)*local_a8 == ' ' || ((char)*local_a8 == '\t'));
            local_a8 = (size_t *)((longlong)local_a8 + 1)) {
        }
        if ((char)*local_a8 == '\0') break;
        apcStack_48[local_80] = (char *)local_a8;
        local_80 = local_80 + 1;
        for (; (((char)*local_a8 != '\0' && ((char)*local_a8 != ' ')) && ((char)*local_a8 != '\t'));
            local_a8 = (size_t *)((longlong)local_a8 + 1)) {
        }
        if ((char)*local_a8 != '\0') {
          *(undefined1 *)local_a8 = 0;
          local_a8 = (size_t *)((longlong)local_a8 + 1);
        }
      }
      if ((local_80 != 6) || (iVar2 = strcmp(apcStack_48[0],&DAT_140007038), iVar2 != 0)) {
        FUN_140001bd0(s_ERR_task__d_140007040,(ulonglong)local_a0,param_3,param_4);
        local_9c = 2;
        goto LAB_1400021ca;
      }
      uVar3 = FUN_140001d50(apcStack_48[2],(long *)&local_5c);
      if (((((int)uVar3 == 0) ||
           (uVar3 = FUN_140001d50(apcStack_48[3],(long *)&local_60), (int)uVar3 == 0)) ||
          (uVar3 = FUN_140001d50(apcStack_48[4],(long *)&local_64), (int)uVar3 == 0)) ||
         (uVar3 = FUN_140001d50(apcStack_48[5],&local_68), (int)uVar3 == 0)) {
        FUN_140001bd0(s_ERR_task__d_140007050,(ulonglong)local_a0,param_3,param_4);
        local_9c = 2;
        goto LAB_1400021ca;
      }
      param_4 = (ulonglong)local_64;
      param_3 = (ulonglong)local_60;
      param_2 = (ulonglong)local_5c;
      psVar4 = (size_t *)apcStack_48[1];
      uVar3 = FUN_140001000(apcStack_48[1],local_5c,local_60,local_64,local_68);
      if ((int)uVar3 == 0) {
        FUN_140001bd0(s_ERR_task__d_140007060,(ulonglong)local_a0,param_3,param_4);
        local_9c = 2;
        goto LAB_1400021ca;
      }
    } while (-1 < (int)uVar3);
    FUN_140001bd0(s_ERR_task__d_140007070,(ulonglong)local_a0,param_3,param_4);
    local_9c = 2;
LAB_1400021ca:
    free(_Memory);
  }
  return local_9c;
}

// ---- 0x1400021F0 FUN_1400021f0 (size=65) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_1400021f0(void)

{
  if (DAT_1400097a8 == (LPVOID)0x0) {
    DAT_1400097a8 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_1400097a8 == (LPVOID)0x0) {
      return (undefined8 *)0x0;
    }
    _DAT_1400097c0 = 1;
  }
  return &DAT_1400097a8;
}

// ---- 0x140002240 FUN_140002240 (size=149) ----

longlong * FUN_140002240(longlong param_1,longlong param_2)

{
  longlong *lpParameter;
  LPVOID pvVar1;
  
  lpParameter = (longlong *)malloc(0x20);
  if (lpParameter == (longlong *)0x0) {
    lpParameter = (longlong *)0x0;
  }
  else {
    lpParameter[1] = param_1;
    lpParameter[2] = param_2;
    *(undefined4 *)(lpParameter + 3) = 0;
    pvVar1 = CreateFiber(0x10000,FUN_140002360,lpParameter);
    *lpParameter = (longlong)pvVar1;
    if (*lpParameter == 0) {
      free(lpParameter);
      lpParameter = (longlong *)0x0;
    }
  }
  return lpParameter;
}

// ---- 0x1400022E0 FUN_1400022e0 (size=29) ----

void FUN_1400022e0(undefined8 *param_1)

{
  SwitchToFiber((LPVOID)*param_1);
  return;
}

// ---- 0x140002310 FUN_140002310 (size=71) ----

void FUN_140002310(longlong *param_1)

{
  if ((param_1 != (longlong *)0x0) && ((int)param_1[3] == 0)) {
    if (*param_1 != 0) {
      DeleteFiber((LPVOID)*param_1);
    }
    free(param_1);
  }
  return;
}

// ---- 0x140002360 FUN_140002360 (size=53) ----

void FUN_140002360(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_1400097a8);
  } while( true );
}

// ---- 0x1400023A0 FUN_1400023a0 (size=188) ----

undefined8 FUN_1400023a0(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_1400026d0();
  FUN_140002710();
  FUN_1400026f0();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_1400032e0();
  atexit(FUN_140003330);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140002fa0();
  bVar1 = FUN_140003070();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140002f40);
  }
  FUN_140002ff0();
  FUN_140003000();
  uVar5 = FUN_140002f90();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_140002fe0();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_140003150();
  iVar3 = FUN_140003140();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140002460 FUN_140002460 (size=16) ----

undefined8 FUN_140002460(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002470 FUN_140002470 (size=27) ----

void FUN_140002470(void)

{
  ulonglong uVar1;
  
  FUN_140003210();
  uVar1 = FUN_140002f80();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002490 __scrt_common_main (size=19) ----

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

// ---- 0x1400024B0 __scrt_common_main_seh (size=366) ----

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
  if (DAT_1400097c8 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_1400097c8 == 0) {
    DAT_1400097c8 = 1;
    iVar2 = _initterm_e(&DAT_140005218,&DAT_140005230);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_140005200);
    DAT_1400097c8 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_1400030a0();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_1400030b0();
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

// ---- 0x140002660 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140002f50();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140002680 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140002690 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong uVar3;
  ulonglong *puVar4;
  uint *puVar5;
  ulonglong in_R9;
  
  uVar3 = _get_initial_narrow_environment();
  puVar4 = (ulonglong *)__p___argv();
  uVar1 = *puVar4;
  puVar5 = (uint *)__p___argc();
  iVar2 = FUN_140001df0((ulonglong)*puVar5,uVar1,uVar3,in_R9);
  return iVar2;
}

// ---- 0x1400026D0 FUN_1400026d0 (size=20) ----

void FUN_1400026d0(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x1400026F0 FUN_1400026f0 (size=29) ----

void FUN_1400026f0(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140002f60();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140002710 FUN_140002710 (size=22) ----

void FUN_140002710(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002f70();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140002730 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140002750 find_pe_section (size=198) ----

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

// ---- 0x140002820 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x1400028B0 FUN_1400028b0 (size=10) ----

void ** FUN_1400028b0(void)

{
  return &ExceptionList;
}

// ---- 0x1400028C0 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_1400028b0();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_1400097d0 != (void *)0x0) {
        pvVar5 = DAT_1400097d0;
        pvVar1 = DAT_1400097d0;
      }
      DAT_1400097d0 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x140002930 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_1400037c0();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140002960 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140002980 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140003ff0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003ff0();
    if (cVar1 == '\0') {
      FUN_140004000();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x1400029B0 FUN_1400029b0 (size=21) ----

undefined1 FUN_1400029b0(void)

{
  FUN_140004000();
  FUN_140004000();
  return 1;
}

// ---- 0x1400029D0 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x140002A40 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_140004030();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400097e0);
  }
  return;
}

// ---- 0x140002A70 FUN_140002a70 (size=22) ----

void FUN_140002a70(void)

{
  FUN_140004020();
  FUN_140004020();
  return;
}

// ---- 0x140002A90 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_1400097d8 = 1;
  }
  FUN_1400037c0();
  cVar1 = FUN_140003fe0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003fe0();
    if (cVar1 == '\0') {
      FUN_140004010();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002AE0 __scrt_initialize_onexit_tables (size=261) ----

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
  
  if (DAT_1400097d9 != '\0') {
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
    puVar6 = &DAT_1400097e0;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_1400097f8;
    puVar5 = &local_38;
    puVar6 = &DAT_1400097f8;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400097e0);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined1 *)_initialize_onexit_table(&DAT_1400097f8);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400097d9 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140002BF0 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140002C80 __scrt_release_startup_lock (size=47) ----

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
  uVar1 = DAT_1400097d0;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_1400097d0 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140002CB0 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400097d8 == '\0') || (param_2 == '\0')) {
    FUN_140004010();
    FUN_140004010();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140002CF0 _onexit (size=123) ----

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
  if (_DAT_1400097e0 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400097e0,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140002D70 at_quick_exit (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (_DAT_1400097f8 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_1400097f8,param_1);
  }
  return;
}

// ---- 0x140002DC0 atexit (size=51) ----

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

// ---- 0x140002E00 __get_entropy (size=190) ----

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

// ---- 0x140002EC0 __security_init_cookie (size=116) ----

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

// ---- 0x140002F40 FUN_140002f40 (size=8) ----

undefined8 FUN_140002f40(void)

{
  return 0;
}

// ---- 0x140002F50 FUN_140002f50 (size=6) ----

undefined8 FUN_140002f50(void)

{
  return 1;
}

// ---- 0x140002F60 FUN_140002f60 (size=3) ----

undefined8 FUN_140002f60(void)

{
  return 0;
}

// ---- 0x140002F70 FUN_140002f70 (size=6) ----

undefined8 FUN_140002f70(void)

{
  return 0x4000;
}

// ---- 0x140002F80 FUN_140002f80 (size=3) ----

undefined8 FUN_140002f80(void)

{
  return 0;
}

// ---- 0x140002F90 FUN_140002f90 (size=3) ----

undefined8 FUN_140002f90(void)

{
  return 0;
}

// ---- 0x140002FA0 FUN_140002fa0 (size=23) ----

void FUN_140002fa0(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140009810);
  return;
}

// ---- 0x140002FC0 FUN_140002fc0 (size=22) ----

void FUN_140002fc0(void)

{
  __std_type_info_destroy_list(&DAT_140009810);
  return;
}

// ---- 0x140002FE0 FUN_140002fe0 (size=3) ----

undefined1 FUN_140002fe0(void)

{
  return 1;
}

// ---- 0x140002FF0 FUN_140002ff0 (size=3) ----

void FUN_140002ff0(void)

{
  return;
}

// ---- 0x140003000 FUN_140003000 (size=3) ----

void FUN_140003000(void)

{
  return;
}

// ---- 0x140003010 FUN_140003010 (size=8) ----

undefined * FUN_140003010(void)

{
  return &DAT_140009828;
}

// ---- 0x140003020 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001b70();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140003010();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140003070 FUN_140003070 (size=37) ----

bool FUN_140003070(void)

{
  return DAT_14000708c == 0;
}

// ---- 0x1400030A0 FUN_1400030a0 (size=8) ----

undefined * FUN_1400030a0(void)

{
  return &DAT_140009858;
}

// ---- 0x1400030B0 FUN_1400030b0 (size=8) ----

undefined * FUN_1400030b0(void)

{
  return &DAT_140009850;
}

// ---- 0x1400030D0 __scrt_fastfail (size=13) ----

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

// ---- 0x1400030E0 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x140003140 FUN_140003140 (size=14) ----

void FUN_140003140(void)

{
  FUN_140003230();
  return;
}

// ---- 0x140003150 FUN_140003150 (size=3) ----

undefined8 FUN_140003150(void)

{
  return 0;
}

// ---- 0x140003160 __scrt_is_managed_app (size=166) ----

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

// ---- 0x140003210 FUN_140003210 (size=23) ----

void FUN_140003210(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x140003230 FUN_140003230 (size=3) ----

undefined8 FUN_140003230(void)

{
  return 0;
}

// ---- 0x140003240 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x1400032E0 FUN_1400032e0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003300) */
/* WARNING: Removing unreachable block (ram,0x000140003308) */
/* WARNING: Removing unreachable block (ram,0x00014000330e) */

void FUN_1400032e0(void)

{
  return;
}

// ---- 0x140003330 FUN_140003330 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003350) */
/* WARNING: Removing unreachable block (ram,0x000140003358) */
/* WARNING: Removing unreachable block (ram,0x00014000335e) */

void FUN_140003330(void)

{
  return;
}

// ---- 0x140003380 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003390 FUN_140003390 (size=30) ----

undefined8 FUN_140003390(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x1400033B0 FUN_1400033b0 (size=24) ----

void FUN_1400033b0(undefined8 *param_1)

{
  FUN_140003390(param_1);
  return;
}

// ---- 0x1400033D0 FUN_1400033d0 (size=29) ----

void FUN_1400033d0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003520(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x1400033F0 FUN_1400033f0 (size=35) ----

void FUN_1400033f0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003520(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003420 FUN_140003420 (size=6) ----

void FUN_140003420(void)

{
  return;
}

// ---- 0x140003430 FUN_140003430 (size=39) ----

void FUN_140003430(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003520(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003460(param_1);
  }
  return;
}

// ---- 0x140003460 FUN_140003460 (size=49) ----

void FUN_140003460(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400033b0((undefined8 *)&DAT_1400051f0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x1400034A0 FUN_1400034a0 (size=39) ----

void FUN_1400034a0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003520(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_1400034d0(param_1);
  }
  return;
}

// ---- 0x1400034D0 FUN_1400034d0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400034d0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400033b0(&DAT_140009838);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003520 FUN_140003520 (size=107) ----

bool FUN_140003520(undefined *param_1)

{
  return param_1 == &DAT_140005500;
}

// ---- 0x140003590 FUN_140003590 (size=37) ----

undefined8 FUN_140003590(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140009838;
  LOCK();
  DAT_140009838 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x1400035C0 FUN_1400035c0 (size=63) ----

void FUN_1400035c0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003700((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003520(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003600 FUN_140003600 (size=69) ----

void FUN_140003600(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003700((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003520(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140003660 FUN_140003660 (size=73) ----

void FUN_140003660(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003700((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003520(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003460(param_1);
    }
  }
  return;
}

// ---- 0x1400036B0 FUN_1400036b0 (size=73) ----

void FUN_1400036b0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003700((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003520(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_1400034d0(param_1);
    }
  }
  return;
}

// ---- 0x140003700 FUN_140003700 (size=105) ----

bool FUN_140003700(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005500 + param_2));
}

// ---- 0x140003770 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400033b0(&PTR__guard_check_icall_1400051c8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x1400037C0 FUN_1400037c0 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x000140003a5a) */
/* WARNING: Removing unreachable block (ram,0x000140003a25) */
/* WARNING: Removing unreachable block (ram,0x0001400039b7) */
/* WARNING: Removing unreachable block (ram,0x0001400038bc) */
/* WARNING: Removing unreachable block (ram,0x0001400037d9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400037c0(void)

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
    _DAT_140007098 = 0x8000;
    _DAT_1400070a0 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140009840 = DAT_140009840 | 1;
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
      DAT_140009840 = DAT_140009840 | 2;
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
  _DAT_140007090 = 1;
  DAT_140007094 = 2;
  uVar4 = DAT_1400070a8 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140007090 = 2;
    DAT_140007094 = 6;
    uVar4 = DAT_1400070a8 & 0xffffffffffffffee;
  }
  DAT_1400070a8 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140007090 = 3;
      uVar3 = DAT_140007094 | 8;
      uVar4 = DAT_1400070a8;
      if ((local_60 & 0x20) != 0) {
        _DAT_140007090 = 5;
        uVar3 = DAT_140007094 | 0x28;
        uVar4 = DAT_1400070a8 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140007090 = 6;
          uVar3 = DAT_140007094 | 0x68;
          uVar4 = DAT_1400070a8 & 0xffffffffffffffd9;
        }
      }
      DAT_1400070a8 = uVar4;
      DAT_140007094 = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_1400070a8 = DAT_1400070a8 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140009844 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_1400070a8 = DAT_1400070a8 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_1400070a8 = DAT_1400070a8 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_1400070a8 = DAT_1400070a8 & 0xffffffffffffff7f;
    }
  }
  FUN_140003e30(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140003CB0 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140007110 != 0;
}

// ---- 0x140003CE0 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003D20 __GSHandlerCheckCommon (size=249) ----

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
  FUN_140003e30(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140003E30 FUN_140003e30 (size=43) ----

void FUN_140003e30(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_1400070c0) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140003FE0 FUN_140003fe0 (size=3) ----

undefined1 FUN_140003fe0(void)

{
  return 1;
}

// ---- 0x140003FF0 FUN_140003ff0 (size=3) ----

undefined1 FUN_140003ff0(void)

{
  return 1;
}

// ---- 0x140004000 FUN_140004000 (size=3) ----

undefined1 FUN_140004000(void)

{
  return 1;
}

// ---- 0x140004010 FUN_140004010 (size=7) ----

undefined1 FUN_140004010(void)

{
  return 1;
}

// ---- 0x140004020 FUN_140004020 (size=7) ----

undefined1 FUN_140004020(void)

{
  return 1;
}

// ---- 0x140004030 FUN_140004030 (size=3) ----

undefined8 FUN_140004030(void)

{
  return 0;
}

// ---- 0x140004050 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140004050. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140004080 FUN_140004080 (size=47) ----

void FUN_140004080(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x1400040B0 FUN_1400040b0 (size=60) ----

undefined4 FUN_1400040b0(undefined8 param_1,longlong param_2)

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
