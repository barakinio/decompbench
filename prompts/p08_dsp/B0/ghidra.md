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

- Program: `p08_dsp`
- Variant: `B0`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p08_dsp / B0

## File
- binary: `p08_dsp.exe`
- sha256: `cce5a1b407c8da46f3793e5df577030d95b194002c67eb01c1d152c907a2a2d0`
- size: 20992 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x28C0 (VA 0x1400028C0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x326D | 0x3400 | 5.554 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x11F4 | 0x1200 | 3.984 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x240 | 0x200 | 2.567 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x3C0 | 0x400 | 3.911 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x2C | 0x200 | 0.668 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (5): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (39): `cos`, `sin`, `llround`, `__acrt_iob_func`, `fread`, `puts`, `__stdio_common_vfprintf`, `free`, `malloc`, `realloc`, `strtol`, `strcmp`, `strlen`, `_seh_filter_exe`, `_set_app_type`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`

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

136 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005008 | .rdata | ascii | `2^` |
| 0x140005010 | .rdata | ascii | `H^` |
| 0x140005018 | .rdata | ascii | `^^` |
| 0x140005020 | .rdata | ascii | `x^` |
| 0x140005058 | .rdata | ascii | `"_` |
| 0x140005060 | .rdata | ascii | `8_` |
| 0x140005078 | .rdata | ascii | `h_` |
| 0x140005080 | .rdata | ascii | `n_` |
| 0x140005088 | .rdata | ascii | `t_` |
| 0x140005090 | .rdata | ascii | `~_` |
| 0x1400050F8 | .rdata | ascii | `*\`` |
| 0x140005100 | .rdata | ascii | `D\`` |
| 0x140005108 | .rdata | ascii | `f\`` |
| 0x140005168 | .rdata | ascii | `4a` |
| 0x140005170 | .rdata | ascii | `Da` |
| 0x140005178 | .rdata | ascii | `Ta` |
| 0x140005180 | .rdata | ascii | `fa` |
| 0x1400051E8 | .rdata | ascii | `V@` |
| 0x140005210 | .rdata | ascii | `0%` |
| 0x140005259 | .rdata | ascii | `-DT` |
| 0x1400052B8 | .rdata | ascii | `@q` |
| 0x140005598 | .rdata | ascii | `@*` |
| 0x1400055A0 | .rdata | ascii | `7.` |
| 0x1400055A4 | .rdata | ascii | `.5` |
| 0x1400055A8 | .rdata | ascii | `57` |
| 0x1400055AC | .rdata | ascii | `\`9` |
| 0x1400055C4 | .rdata | ascii | `*>` |
| 0x1400055D0 | .rdata | ascii | `0%` |
| 0x1400055E0 | .rdata | ascii | `\`A` |
| 0x1400059F8 | .rdata | ascii | `\\@` |
| 0x140005A00 | .rdata | ascii | `e&` |
| 0x140005A48 | .rdata | ascii | `\\@` |
| 0x140005A58 | .rdata | ascii | `0B` |
| 0x140005BD7 | .rdata | ascii | `0p>` |
| 0x140005C0C | .rdata | ascii | `\`\\` |
| 0x140005C2C | .rdata | ascii | `V_` |
| 0x140005C30 | .rdata | ascii | `HP` |
| 0x140005C44 | .rdata | ascii | `xP` |
| 0x140005C68 | .rdata | ascii | `2^` |
| 0x140005C70 | .rdata | ascii | `H^` |
| 0x140005C78 | .rdata | ascii | `^^` |
| 0x140005C80 | .rdata | ascii | `x^` |
| 0x140005CB8 | .rdata | ascii | `"_` |
| 0x140005CC0 | .rdata | ascii | `8_` |
| 0x140005CD8 | .rdata | ascii | `h_` |
| 0x140005CE0 | .rdata | ascii | `n_` |
| 0x140005CE8 | .rdata | ascii | `t_` |
| 0x140005CF0 | .rdata | ascii | `~_` |
| 0x140005D58 | .rdata | ascii | `*\`` |
| 0x140005D60 | .rdata | ascii | `D\`` |
| 0x140005D68 | .rdata | ascii | `f\`` |
| 0x140005DC8 | .rdata | ascii | `4a` |
| 0x140005DD0 | .rdata | ascii | `Da` |
| 0x140005DD8 | .rdata | ascii | `Ta` |
| 0x140005DE0 | .rdata | ascii | `fa` |
| 0x140005E1A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005E34 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005E4A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005E60 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140005E7A | .rdata | ascii | `InitializeSListHead` |
| 0x140005E90 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005EAE | .rdata | ascii | `GetStartupInfoW` |
| 0x140005EC0 | .rdata | ascii | `GetModuleHandleW` |
| 0x140005ED2 | .rdata | ascii | `KERNEL32.dll` |
| 0x140005EE2 | .rdata | ascii | `memcpy` |
| 0x140005EEC | .rdata | ascii | `__C_specific_handler` |
| 0x140005F04 | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005F24 | .rdata | ascii | `__current_exception` |
| 0x140005F3A | .rdata | ascii | `__current_exception_context` |
| 0x140005F56 | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140005F6A | .rdata | ascii | `cos` |
| 0x140005F70 | .rdata | ascii | `sin` |
| 0x140005F76 | .rdata | ascii | `llround` |
| 0x140005F7C | .rdata | utf16 | `d5` |
| 0x140005F80 | .rdata | ascii | `__acrt_iob_func` |
| 0x140005F92 | .rdata | ascii | `fread` |
| 0x140005F9A | .rdata | ascii | `puts` |
| 0x140005FA2 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140005FBC | .rdata | ascii | `free` |
| 0x140005FC4 | .rdata | ascii | `malloc` |
| 0x140005FCE | .rdata | ascii | `realloc` |
| 0x140005FD8 | .rdata | ascii | `strtol` |
| 0x140005FE2 | .rdata | ascii | `strcmp` |
| 0x140005FEC | .rdata | ascii | `strlen` |
| 0x140005FF6 | .rdata | ascii | `_seh_filter_exe` |
| 0x140006008 | .rdata | ascii | `_set_app_type` |
| 0x140006014 | .rdata | utf16 | `e[` |
| 0x140006018 | .rdata | ascii | `__setusermatherr` |
| 0x14000602C | .rdata | ascii | `_configure_narrow_argv` |
| 0x140006046 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140006068 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x14000608A | .rdata | ascii | `_initterm` |
| 0x140006096 | .rdata | ascii | `_initterm_e` |
| 0x1400060A4 | .rdata | ascii | `exit` |
| 0x1400060AC | .rdata | ascii | `_exit` |
| 0x1400060B4 | .rdata | ascii | `_set_fmode` |
| 0x1400060C2 | .rdata | ascii | `__p___argc` |
| 0x1400060D0 | .rdata | ascii | `__p___argv` |
| 0x1400060DE | .rdata | ascii | `_cexit` |
| 0x1400060E8 | .rdata | ascii | `_c_exit` |
| 0x1400060F2 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140006120 | .rdata | ascii | `_configthreadlocale` |
| 0x140006136 | .rdata | ascii | `_set_new_mode` |
| 0x140006142 | .rdata | utf16 | `eM` |
| 0x140006146 | .rdata | ascii | `__p__commode` |
| 0x140006156 | .rdata | ascii | `_seh_filter_dll` |
| 0x140006168 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140006184 | .rdata | ascii | `_register_onexit_function` |
| 0x1400061A0 | .rdata | ascii | `_execute_onexit_table` |
| 0x1400061B8 | .rdata | ascii | `_crt_atexit` |
| 0x1400061C6 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x1400061DC | .rdata | ascii | `terminate` |
| 0x1400061E6 | .rdata | ascii | `ucrtbased.dll` |
| 0x140007000 | .data | ascii | `ERR usage` |
| 0x140007010 | .data | ascii | `ERR mem` |
| 0x140007018 | .data | ascii | `fir` |
| 0x140007020 | .data | ascii | `ERR usage` |
| 0x140007030 | .data | ascii | `ERR input` |
| 0x140007040 | .data | ascii | `ERR mem` |
| 0x140007048 | .data | ascii | `ERR input` |
| 0x140007058 | .data | ascii | `ERR input` |
| 0x140007064 | .data | ascii | `%d` |
| 0x140007068 | .data | ascii | `iir` |
| 0x140007070 | .data | ascii | `ERR usage` |
| 0x140007080 | .data | ascii | `ERR input` |
| 0x140007090 | .data | ascii | `ERR mem` |
| 0x140007098 | .data | ascii | `ERR input` |
| 0x1400070A4 | .data | ascii | `%d` |
| 0x1400070A8 | .data | ascii | `fft` |
| 0x1400070B0 | .data | ascii | `ERR usage` |
| 0x1400070C0 | .data | ascii | `ERR usage` |
| 0x1400070D0 | .data | ascii | `ERR mem` |
| 0x1400070D8 | .data | ascii | `ERR input` |
| 0x1400070E4 | .data | ascii | `%d %d` |
| 0x1400070F0 | .data | ascii | `ERR usage` |
| 0x140007181 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  185e0000 00000000 325e0000 00000000
140005010  485e0000 00000000 5e5e0000 00000000
140005020  785e0000 00000000 8e5e0000 00000000
140005030  ac5e0000 00000000 be5e0000 00000000
140005040  00000000 00000000 ea5e0000 00000000
140005050  025f0000 00000000 225f0000 00000000
140005060  385f0000 00000000 e05e0000 00000000
140005070  00000000 00000000 685f0000 00000000
140005080  6e5f0000 00000000 745f0000 00000000
140005090  7e5f0000 00000000 905f0000 00000000
1400050A0  985f0000 00000000 a05f0000 00000000
1400050B0  ba5f0000 00000000 c25f0000 00000000
1400050C0  cc5f0000 00000000 d65f0000 00000000
1400050D0  e05f0000 00000000 ea5f0000 00000000
1400050E0  f45f0000 00000000 06600000 00000000
1400050F0  16600000 00000000 2a600000 00000000
140005100  44600000 00000000 66600000 00000000
140005110  88600000 00000000 94600000 00000000
140005120  a2600000 00000000 aa600000 00000000
140005130  b2600000 00000000 c0600000 00000000
140005140  ce600000 00000000 dc600000 00000000
140005150  e6600000 00000000 f0600000 00000000
140005160  1e610000 00000000 34610000 00000000
140005170  44610000 00000000 54610000 00000000
140005180  66610000 00000000 82610000 00000000
140005190  9e610000 00000000 b6610000 00000000
1400051A0  c4610000 00000000 da610000 00000000
1400051B0  00000000 00000000 10350040 01000000
1400051C0  10350040 01000000 d0410040 01000000
1400051D0  f0410040 01000000 f0410040 01000000
1400051E0  00000000 00000000 56400040 01000000
1400051F0  00000000 00000000 00260040 01000000
140005200  00000000 00000000 00000000 00000000
140005210  30250040 01000000 f0250040 01000000
140005220  00000000 00000000 00000000 00000000
140005230  00000000 00000000 00000000 00000000
140005240  00000000 00000000 00000000 00000000
140005250  00000000 0000e040 182d4454 fb2119c0
140005260  40010000 00000000 00000000 00000000
140005270  00000000 00000000 00000000 00000000
140005280  00000000 00000000 00000000 00000000
140005290  00000000 00000000 00000000 00000000
1400052A0  00000000 00000000 00000000 00000000
1400052B0  00000000 00000000 40710040 01000000
1400052C0  00000000 00000000 00000000 00000000
1400052D0  b8510040 01000000 c8510040 01000000
1400052E0  00000000 00000000 00000000 00000000
1400052F0  00010000 00000000 00000000 00000000
140005300  00000000 00000000 00000000 00000000
140005310  00000000 00000000 00000000 00000000
140005320  00000000 00000000 00000000 00000000
140005330  00000000 00000000 00000000 00000000
140005340  00000000 00000000 00000000 00000000
140005350  00000000 00000000 00000000 00000000
140005360  80550040 01000000 00000000 00000000
140005370  00000000 00000000 c0510040 01000000
140005380  d0510040 01000000 d8510040 01000000
140005390  e0510040 01000000 e8510040 01000000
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
140005590  c8550000 28000000 402a0000 872a0000
1400055A0  372e0000 2e350000 35370000 60390000
1400055B0  8f3c0000 a53c0000 173d0000 823d0000
1400055C0  023e0000 2a3e0000 00100000 d0140000
1400055D0  30250000 801a0000 e03f0000 46000000
1400055E0  60410000 60000000 00420000 6d000000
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
140005940  00000000 00000000 01170100 17820000
140005950  011a0100 1aa20000 01200200 20011102
140005960  01090100 09420000 01180100 18620000
140005970  01180100 18620000 01090100 09a20000
140005980  01130100 13a20000 01180100 18820000
140005990  010e0100 0e620000 01100200 10011d00
1400059A0  01040100 04120000 01040100 04420000
1400059B0  01040100 04420000 01040100 04420000
1400059C0  01040100 04420000 01040100 04620000
1400059D0  01040100 04820000 01040100 04420000
1400059E0  01040100 04420000 01040100 04420000
1400059F0  09040100 04c20000 5c400000 01000000
140005A00  65260000 aa270000 00420000 aa270000
140005A10  01060200 06320250 01040100 04420000
140005A20  01090100 09420000 01090100 09620000
140005A30  01090100 09820000 01090100 09620000
140005A40  09090100 09a20000 5c400000 01000000
140005A50  9f2d0000 022e0000 30420000 022e0000
140005A60  01060200 06320250 01040100 04820000
140005A70  01080100 08420000 01080100 08420000
140005A80  010c0100 0c420000 010a0300 0ac20670
140005A90  05600000 01170100 17620000 01040100
140005AA0  04420000 01040100 04420000 01040100
140005AB0  04420000 01040100 04420000 01040100
140005AC0  04420000 01040100 04420000 01090100
140005AD0  09420000 010e0100 0e620000 01040100
140005AE0  04620000 01060200 06720270 01040100
140005AF0  04420000 01040100 04420000 01040100
140005B00  04620000 01040100 04220000 01090300
140005B10  09011400 02700000 01040100 04620000
140005B20  01040100 04420000 01040100 04420000
140005B30  01090100 09620000 010a0400 0a340600
140005B40  0a320670 010a0400 0a340600 0a320670
140005B50  01090100 09220000 01090100 09420000
140005B60  01090100 09220000 01040100 04620000
140005B70  01090100 09420000 01090100 09620000
140005B80  01090100 09620000 01090100 09420000
140005B90  01090100 09420000 01090100 09420000
140005BA0  01090100 09420000 01130100 13420000
140005BB0  01130100 13420000 01130100 13420000
140005BC0  01130100 13420000 01130100 13420000
140005BD0  19150200 06b20230 703e0000 50000000
140005BE0  01040100 04220000 01000000 00000000
140005BF0  01000000 01130100 13a20000 01180100
140005C00  18420000 00000000 01000000 605c0000
140005C10  00000000 00000000 d25e0000 00500000
140005C20  a85c0000 00000000 00000000 565f0000
140005C30  48500000 d85c0000 00000000 00000000
140005C40  e6610000 78500000 00000000 00000000
140005C50  00000000 00000000 00000000 00000000
140005C60  185e0000 00000000 325e0000 00000000
140005C70  485e0000 00000000 5e5e0000 00000000
140005C80  785e0000 00000000 8e5e0000 00000000
140005C90  ac5e0000 00000000 be5e0000 00000000
140005CA0  00000000 00000000 ea5e0000 00000000
140005CB0  025f0000 00000000 225f0000 00000000
140005CC0  385f0000 00000000 e05e0000 00000000
140005CD0  00000000 00000000 685f0000 00000000
140005CE0  6e5f0000 00000000 745f0000 00000000
140005CF0  7e5f0000 00000000 905f0000 00000000
140005D00  985f0000 00000000 a05f0000 00000000
140005D10  ba5f0000 00000000 c25f0000 00000000
140005D20  cc5f0000 00000000 d65f0000 00000000
140005D30  e05f0000 00000000 ea5f0000 00000000
140005D40  f45f0000 00000000 06600000 00000000
140005D50  16600000 00000000 2a600000 00000000
140005D60  44600000 00000000 66600000 00000000
140005D70  88600000 00000000 94600000 00000000
140005D80  a2600000 00000000 aa600000 00000000
140005D90  b2600000 00000000 c0600000 00000000
140005DA0  ce600000 00000000 dc600000 00000000
140005DB0  e6600000 00000000 f0600000 00000000
140005DC0  1e610000 00000000 34610000 00000000
140005DD0  44610000 00000000 54610000 00000000
140005DE0  66610000 00000000 82610000 00000000
140005DF0  9e610000 00000000 b6610000 00000000
140005E00  c4610000 00000000 da610000 00000000
140005E10  00000000 00000000 80045175 65727950
140005E20  6572666f 726d616e 6365436f 756e7465
140005E30  72004102 47657443 75727265 6e745072
140005E40  6f636573 73496400 45024765 74437572
140005E50  72656e74 54687265 61644964 00001903
140005E60  47657453 79737465 6d54696d 65417346
140005E70  696c6554 696d6500 9903496e 69746961
140005E80  6c697a65 534c6973 74486561 6400b705
140005E90  53657455 6e68616e 646c6564 45786365
140005EA0  7074696f 6e46696c 74657200 00034765
140005EB0  74537461 72747570 496e666f 5700a402
140005EC0  4765744d 6f64756c 6548616e 646c6557
140005ED0  00004b45 524e454c 33322e64 6c6c0000
140005EE0  3c006d65 6d637079 00000800 5f5f435f
140005EF0  73706563 69666963 5f68616e 646c6572
140005F00  00002500 5f5f7374 645f7479 70655f69
140005F10  6e666f5f 64657374 726f795f 6c697374
140005F20  00001b00 5f5f6375 7272656e 745f6578
140005F30  63657074 696f6e00 1c005f5f 63757272
140005F40  656e745f 65786365 7074696f 6e5f636f
140005F50  6e746578 74005643 52554e54 494d4531
140005F60  3430442e 646c6c00 2d04636f 73002005
140005F70  73696e00 c1046c6c 726f756e 64003500
140005F80  5f5f6163 72745f69 6f625f66 756e6300
140005F90  82046672 65616400 fc047075 74730000
140005FA0  5c005f5f 73746469 6f5f636f 6d6d6f6e
140005FB0  5f766670 72696e74 66008404 66726565
140005FC0  0000d804 6d616c6c 6f630000 05057265
140005FD0  616c6c6f 63003f05 73747274 6f6c0000
140005FE0  29057374 72636d70 00003105 7374726c
140005FF0  656e0000 c3025f73 65685f66 696c7465
140006000  725f6578 6500c602 5f736574 5f617070
140006010  5f747970 65005b00 5f5f7365 74757365
140006020  726d6174 68657272 0000b600 5f636f6e
140006030  66696775 72655f6e 6172726f 775f6172
140006040  67760000 71015f69 6e697469 616c697a
140006050  655f6e61 72726f77 5f656e76 69726f6e
140006060  6d656e74 00003d01 5f676574 5f696e69
140006070  7469616c 5f6e6172 726f775f 656e7669
140006080  726f6e6d 656e7400 74015f69 6e697474
140006090  65726d00 75015f69 6e697474 65726d5f
1400060A0  65005004 65786974 0000ea00 5f657869
1400060B0  7400cb02 5f736574 5f666d6f 64650000
1400060C0  49005f5f 705f5f5f 61726763 00004a00
1400060D0  5f5f705f 5f5f6172 67760000 a4005f63
1400060E0  65786974 00009f00 5f635f65 78697400
1400060F0  b6025f72 65676973 7465725f 74687265
140006100  61645f6c 6f63616c 5f657865 5f617465
140006110  7869745f 63616c6c 6261636b 0000b500
140006120  5f636f6e 66696774 68726561 646c6f63
140006130  616c6500 ce025f73 65745f6e 65775f6d
140006140  6f646500 4d005f5f 705f5f63 6f6d6d6f
140006150  64650000 c2025f73 65685f66 696c7465
140006160  725f646c 6c007201 5f696e69 7469616c
140006170  697a655f 6f6e6578 69745f74 61626c65
140006180  0000b502 5f726567 69737465 725f6f6e
140006190  65786974 5f66756e 6374696f 6e00e500
1400061A0  5f657865 63757465 5f6f6e65 7869745f
1400061B0  7461626c 6500c200 5f637274 5f617465
1400061C0  78697400 c1005f63 72745f61 745f7175
1400061D0  69636b5f 65786974 00004b05 7465726d
1400061E0  696e6174 65007563 72746261 7365642e
1400061F0  646c6c00
~~~

.data
~~~
140007000  45525220 75736167 65000000 00000000
140007010  45525220 6d656d00 66697200 00000000
140007020  45525220 75736167 65000000 00000000
140007030  45525220 696e7075 74000000 00000000
140007040  45525220 6d656d00 45525220 696e7075
140007050  74000000 00000000 45525220 696e7075
140007060  74000000 25640a00 69697200 00000000
140007070  45525220 75736167 65000000 00000000
140007080  45525220 696e7075 74000000 00000000
140007090  45525220 6d656d00 45525220 696e7075
1400070A0  74000000 25640a00 66667400 00000000
1400070B0  45525220 75736167 65000000 00000000
1400070C0  45525220 75736167 65000000 00000000
1400070D0  45525220 6d656d00 45525220 696e7075
1400070E0  74000000 25642025 640a0000 00000000
1400070F0  45525220 75736167 65000000 00000000
140007100  75980000 ffffffff 01000000 00000000
140007110  01000000 02000000 00000800 00000000
140007120  00000002 00000000 ffffffff ffffffff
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
140005398 -> 1400051E8 "V@"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001DF6  mov dword ptr [rsp+44h],0
140001DFE  jmp 0000000140001E0A
140001E00  mov eax,dword ptr [rsp+44h]
140001E04  inc eax
140001E06  mov dword ptr [rsp+44h],eax
140001E0A  mov eax,dword ptr [rsp+60h]
140001E0E  cmp dword ptr [rsp+44h],eax
140001E12  jge 0000000140001E33
140001E14  movsxd rax,dword ptr [rsp+44h]
140001E19  mov rcx,qword ptr [rsp+70h]
140001E1E  movsx eax,word ptr [rcx+rax*2]
140001E22  mov edx,eax
140001E24  lea rcx,[0000000140007064h]
140001E2B  call 0000000140002470

140002089  mov dword ptr [rsp+48h],0
140002091  jmp 000000014000209D
140002093  mov eax,dword ptr [rsp+48h]
140002097  inc eax
140002099  mov dword ptr [rsp+48h],eax
14000209D  mov eax,dword ptr [rsp+64h]
1400020A1  cmp dword ptr [rsp+48h],eax
1400020A5  jge 00000001400020C9
1400020A7  movsxd rax,dword ptr [rsp+48h]
1400020AC  mov rcx,qword ptr [rsp+0000000000000080h]
1400020B4  movsx eax,word ptr [rcx+rax*2]
1400020B8  mov edx,eax
1400020BA  lea rcx,[00000001400070A4h]
1400020C1  call 0000000140002470

14000236C  mov eax,dword ptr [rsp+58h]
140002370  inc eax
140002372  mov dword ptr [rsp+58h],eax
140002376  mov eax,dword ptr [rsp+40h]
14000237A  cmp dword ptr [rsp+58h],eax
14000237E  jge 00000001400023B0
140002380  movsxd rax,dword ptr [rsp+58h]
140002385  movsxd rcx,dword ptr [rsp+58h]
14000238A  mov rdx,qword ptr [rsp+0000000000000098h]
140002392  mov r8d,dword ptr [rdx+rax*4]
140002396  mov rax,qword ptr [rsp+0000000000000090h]
14000239E  mov edx,dword ptr [rax+rcx*4]
1400023A1  lea rcx,[00000001400070E4h]
1400023A8  call 0000000140002470
~~~

---

## CLI contract

# p08_dsp — CLI contract

    p08_dsp fir <t0> [t1 ... t7]
    p08_dsp iir <a1> <a2> <b0> <b1> <b2>
    p08_dsp fft <N>

Coefficients and samples are signed decimal integers. Read whitespace-separated
samples from stdin. `fir` and `iir` print one integer per line. `fft` reads N
samples and prints N lines of the form `<re> <im>`.

Exit 0 on success, 2 for `ERR usage` or `ERR input` and 3 for `ERR mem`.
Errors go to stdout.

Example: `p08_dsp fft 2` with stdin `1000 -1000` prints these two lines.

    0 0
    1000 0

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p08_dsp
 * variant: B0
 * binary_sha256: cce5a1b407c8da46f3793e5df577030d95b194002c67eb01c1d152c907a2a2d0
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=47) ----

ulonglong FUN_140001000(ulonglong param_1)

{
  ulonglong uVar1;
  
  if ((longlong)param_1 < 0x8000) {
    if ((longlong)param_1 < -0x8000) {
      uVar1 = 0xffff8000;
    }
    else {
      uVar1 = param_1 & 0xffff;
    }
  }
  else {
    uVar1 = 0x7fff;
  }
  return uVar1;
}

// ---- 0x140001040 FUN_140001040 (size=219) ----

void FUN_140001040(longlong param_1,int param_2,longlong param_3,ulonglong param_4,longlong param_5)

{
  ulonglong uVar1;
  undefined4 local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  for (local_20 = 0; local_20 < param_4; local_20 = local_20 + 1) {
    local_18 = 0;
    for (local_28 = 0; local_28 < param_2; local_28 = local_28 + 1) {
      if ((ulonglong)(longlong)local_28 <= local_20) {
        local_18 = local_18 +
                   (longlong)*(short *)(param_1 + (longlong)local_28 * 2) *
                   (longlong)*(short *)(param_3 + (local_20 - (longlong)local_28) * 2);
      }
    }
    uVar1 = FUN_140001750(local_18);
    uVar1 = FUN_140001000(uVar1);
    *(short *)(param_5 + local_20 * 2) = (short)uVar1;
  }
  return;
}

// ---- 0x140001130 FUN_140001130 (size=314) ----

void FUN_140001130(short param_1,short param_2,short param_3,short param_4,short param_5,
                  longlong param_6,ulonglong param_7,longlong param_8)

{
  short sVar1;
  ulonglong uVar2;
  undefined2 local_38;
  undefined2 local_34;
  undefined2 local_30;
  undefined2 local_28;
  undefined8 local_20;
  
  local_38 = 0;
  local_30 = 0;
  local_34 = 0;
  local_28 = 0;
  for (local_20 = 0; local_20 < param_7; local_20 = local_20 + 1) {
    sVar1 = *(short *)(param_6 + local_20 * 2);
    uVar2 = FUN_140001750((((longlong)param_3 * (longlong)sVar1 +
                            (longlong)param_4 * (longlong)local_38 +
                           (longlong)param_5 * (longlong)local_30) -
                          (longlong)param_1 * (longlong)local_34) -
                          (longlong)param_2 * (longlong)local_28);
    uVar2 = FUN_140001000(uVar2);
    *(short *)(param_8 + local_20 * 2) = (short)uVar2;
    local_30 = local_38;
    local_28 = local_34;
    local_38 = sVar1;
    local_34 = (short)uVar2;
  }
  return;
}

// ---- 0x140001270 FUN_140001270 (size=1162) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001270(int param_1,longlong param_2,longlong param_3,longlong param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  int local_1068;
  uint local_1064;
  int local_1060;
  uint local_105c;
  int local_1058;
  int aiStack_1008 [512];
  int aiStack_808 [512];
  undefined8 uStack_8;
  
  uStack_8 = 0x14000128d;
  for (local_1060 = 0; local_1060 < param_1 / 2; local_1060 = local_1060 + 1) {
    dVar10 = ((double)local_1060 * -6.283185307179586) / (double)param_1;
    dVar11 = cos(dVar10);
    iVar4 = llround(dVar11 * 32768.0);
    aiStack_1008[local_1060] = iVar4;
    dVar10 = sin(dVar10);
    iVar4 = llround(dVar10 * 32768.0);
    aiStack_808[local_1060] = iVar4;
  }
  for (local_1068 = 0; local_1068 < param_1; local_1068 = local_1068 + 1) {
    *(int *)(param_3 + (longlong)local_1068 * 4) =
         (int)*(short *)(param_2 + (longlong)local_1068 * 2);
    *(undefined4 *)(param_4 + (longlong)local_1068 * 4) = 0;
  }
  local_1064 = 0;
  for (local_1068 = 0; local_1068 < param_1; local_1068 = local_1068 + 1) {
    if (local_1068 < (int)local_1064) {
      uVar1 = *(undefined4 *)(param_3 + (longlong)local_1068 * 4);
      *(undefined4 *)(param_3 + (longlong)local_1068 * 4) =
           *(undefined4 *)(param_3 + (longlong)(int)local_1064 * 4);
      *(undefined4 *)(param_3 + (longlong)(int)local_1064 * 4) = uVar1;
      uVar1 = *(undefined4 *)(param_4 + (longlong)local_1068 * 4);
      *(undefined4 *)(param_4 + (longlong)local_1068 * 4) =
           *(undefined4 *)(param_4 + (longlong)(int)local_1064 * 4);
      *(undefined4 *)(param_4 + (longlong)(int)local_1064 * 4) = uVar1;
    }
    local_105c = param_1 >> 1;
    while ((local_105c != 0 && ((local_1064 & local_105c) != 0))) {
      local_1064 = local_1064 ^ local_105c;
      local_105c = (int)local_105c >> 1;
    }
    local_1064 = local_1064 ^ local_105c;
  }
  for (local_1058 = 2; local_1058 <= param_1; local_1058 = local_1058 << 1) {
    for (local_1068 = 0; local_1068 < param_1; local_1068 = local_1068 + local_1058) {
      for (local_1064 = 0; (int)local_1064 < local_1058 >> 1; local_1064 = local_1064 + 1) {
        iVar8 = local_1068 + local_1064;
        iVar9 = iVar8 + (local_1058 >> 1);
        iVar4 = aiStack_1008[(int)(local_1064 * (param_1 / local_1058))];
        iVar2 = aiStack_808[(int)(local_1064 * (param_1 / local_1058))];
        iVar6 = *(int *)(param_3 + (longlong)iVar9 * 4);
        iVar3 = *(int *)(param_4 + (longlong)iVar9 * 4);
        iVar5 = FUN_140001750((longlong)*(int *)(param_3 + (longlong)iVar9 * 4) * (longlong)iVar4 -
                              (longlong)*(int *)(param_4 + (longlong)iVar9 * 4) * (longlong)iVar2);
        iVar6 = FUN_140001750((longlong)iVar6 * (longlong)iVar2 + (longlong)iVar3 * (longlong)iVar4)
        ;
        iVar4 = *(int *)(param_3 + (longlong)iVar8 * 4);
        iVar2 = *(int *)(param_4 + (longlong)iVar8 * 4);
        lVar7 = FUN_140001700((longlong)iVar4 + (longlong)iVar5,1);
        *(int *)(param_3 + (longlong)iVar8 * 4) = (int)lVar7;
        lVar7 = FUN_140001700((longlong)iVar2 + (longlong)iVar6,1);
        *(int *)(param_4 + (longlong)iVar8 * 4) = (int)lVar7;
        lVar7 = FUN_140001700((longlong)iVar4 - (longlong)iVar5,1);
        *(int *)(param_3 + (longlong)iVar9 * 4) = (int)lVar7;
        lVar7 = FUN_140001700((longlong)iVar2 - (longlong)iVar6,1);
        *(int *)(param_4 + (longlong)iVar9 * 4) = (int)lVar7;
      }
    }
  }
  return;
}

// ---- 0x140001700 FUN_140001700 (size=73) ----

longlong FUN_140001700(longlong param_1,byte param_2)

{
  longlong lVar1;
  
  if (param_1 < 0) {
    lVar1 = -((-1 - param_1) + (1L << (param_2 & 0x3f)) >> (param_2 & 0x3f));
  }
  else {
    lVar1 = param_1 >> (param_2 & 0x3f);
  }
  return lVar1;
}

// ---- 0x140001750 FUN_140001750 (size=38) ----

void FUN_140001750(longlong param_1)

{
  FUN_140001700(param_1 + 0x4000,0xf);
  return;
}

// ---- 0x140001780 FUN_140001780 (size=274) ----

void * FUN_140001780(size_t *param_1)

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

// ---- 0x1400018A0 FUN_1400018a0 (size=179) ----

undefined8 FUN_1400018a0(void *param_1,ulonglong param_2,undefined2 *param_3)

{
  long lVar1;
  undefined8 uVar2;
  undefined2 local_38;
  char *local_30;
  char local_28 [40];
  
  local_30 = (char *)0x0;
  if ((param_2 == 0) || (0x17 < param_2)) {
    uVar2 = 0;
  }
  else {
    memcpy(local_28,param_1,param_2);
    local_28[param_2] = '\0';
    lVar1 = strtol(local_28,&local_30,10);
    if ((local_30 == local_28) || (*local_30 != '\0')) {
      uVar2 = 0;
    }
    else if ((lVar1 < -0x8000) || (0x7fff < lVar1)) {
      uVar2 = 0;
    }
    else {
      local_38 = (undefined2)lVar1;
      *param_3 = local_38;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140001960 FUN_140001960 (size=452) ----

int FUN_140001960(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  ulonglong uVar1;
  undefined8 uVar2;
  int local_28;
  ulonglong local_20;
  
  local_20 = 0;
  local_28 = 0;
  while( true ) {
    if (param_2 <= local_20) {
      return local_28;
    }
    for (; (uVar1 = local_20, local_20 < param_2 &&
           ((((*(char *)(param_1 + local_20) == ' ' || (*(char *)(param_1 + local_20) == '\t')) ||
             (*(char *)(param_1 + local_20) == '\n')) || (*(char *)(param_1 + local_20) == '\r'))));
        local_20 = local_20 + 1) {
    }
    if (param_2 <= local_20) break;
    for (; ((local_20 < param_2 && (*(char *)(param_1 + local_20) != ' ')) &&
           ((*(char *)(param_1 + local_20) != '\t' &&
            ((*(char *)(param_1 + local_20) != '\n' && (*(char *)(param_1 + local_20) != '\r'))))));
        local_20 = local_20 + 1) {
    }
    if (param_4 <= local_28) {
      return -2;
    }
    uVar2 = FUN_1400018a0((void *)(param_1 + uVar1),local_20 - uVar1,
                          (undefined2 *)(param_3 + (longlong)local_28 * 2));
    if ((int)uVar2 == 0) {
      return -1;
    }
    local_28 = local_28 + 1;
  }
  return local_28;
}

// ---- 0x140001B30 FUN_140001b30 (size=67) ----

bool FUN_140001b30(char *param_1,undefined2 *param_2)

{
  size_t sVar1;
  undefined8 uVar2;
  
  sVar1 = strlen(param_1);
  uVar2 = FUN_1400018a0(param_1,sVar1,param_2);
  return (int)uVar2 != 0;
}

// ---- 0x140001B80 FUN_140001b80 (size=2190) ----

undefined8 FUN_140001b80(int param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined8 uVar6;
  void *_Memory;
  undefined7 extraout_var;
  void *pvVar7;
  void *pvVar8;
  ulonglong uVar9;
  undefined7 extraout_var_00;
  void *pvVar10;
  ulonglong uVar11;
  void *pvVar12;
  int local_a4;
  int local_a0;
  int local_90;
  size_t local_40;
  short asStack_38 [4];
  short sStack_30;
  char *local_28;
  undefined8 local_20;
  undefined2 local_18 [12];
  
  local_40 = 0;
  if (param_1 < 2) {
    puts(s_ERR_usage_140007000);
    uVar6 = 2;
  }
  else {
    _Memory = FUN_140001780(&local_40);
    if (_Memory == (void *)0x0) {
      puts(s_ERR_mem_140007010);
      uVar6 = 3;
    }
    else {
      iVar2 = strcmp(*(char **)(param_2 + 8),&DAT_140007018);
      if (iVar2 == 0) {
        iVar2 = param_1 + -2;
        if ((iVar2 < 1) || (8 < iVar2)) {
          free(_Memory);
          puts(s_ERR_usage_140007020);
          uVar6 = 2;
        }
        else {
          for (local_a4 = 0; local_a4 < iVar2; local_a4 = local_a4 + 1) {
            bVar1 = FUN_140001b30(*(char **)(param_2 + (longlong)(local_a4 + 2) * 8),
                                  local_18 + local_a4);
            if ((int)CONCAT71(extraout_var,bVar1) == 0) {
              free(_Memory);
              puts(s_ERR_input_140007030);
              return 2;
            }
          }
          pvVar7 = malloc(200000);
          pvVar8 = malloc(200000);
          if ((pvVar7 == (void *)0x0) || (pvVar8 == (void *)0x0)) {
            free(_Memory);
            free(pvVar7);
            free(pvVar8);
            puts(s_ERR_mem_140007040);
            uVar6 = 3;
          }
          else {
            iVar3 = FUN_140001960((longlong)_Memory,local_40,(longlong)pvVar7,100000);
            if (iVar3 == -2) {
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              puts(s_ERR_input_140007048);
              uVar6 = 2;
            }
            else if (iVar3 < 0) {
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              puts(s_ERR_input_140007058);
              uVar6 = 2;
            }
            else {
              uVar9 = (ulonglong)iVar3;
              pvVar10 = pvVar7;
              FUN_140001040((longlong)local_18,iVar2,(longlong)pvVar7,uVar9,(longlong)pvVar8);
              for (local_a4 = 0; local_a4 < iVar3; local_a4 = local_a4 + 1) {
                FUN_140002470(&DAT_140007064,
                              (ulonglong)
                              (uint)(int)*(short *)((longlong)pvVar8 + (longlong)local_a4 * 2),
                              pvVar10,uVar9);
              }
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              uVar6 = 0;
            }
          }
        }
      }
      else {
        iVar2 = strcmp(*(char **)(param_2 + 8),&DAT_140007068);
        if (iVar2 == 0) {
          if (param_1 == 7) {
            for (local_a0 = 0; local_a0 < 5; local_a0 = local_a0 + 1) {
              bVar1 = FUN_140001b30(*(char **)(param_2 + (longlong)(local_a0 + 2) * 8),
                                    asStack_38 + local_a0);
              if ((int)CONCAT71(extraout_var_00,bVar1) == 0) {
                free(_Memory);
                puts(s_ERR_input_140007080);
                return 2;
              }
            }
            pvVar7 = malloc(200000);
            pvVar8 = malloc(200000);
            if ((pvVar7 == (void *)0x0) || (pvVar8 == (void *)0x0)) {
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              puts(s_ERR_mem_140007090);
              uVar6 = 3;
            }
            else {
              iVar2 = FUN_140001960((longlong)_Memory,local_40,(longlong)pvVar7,100000);
              if (iVar2 < 0) {
                free(_Memory);
                free(pvVar7);
                free(pvVar8);
                puts(s_ERR_input_140007098);
                uVar6 = 2;
              }
              else {
                local_20 = 2;
                uVar11 = (ulonglong)(ushort)asStack_38[3];
                uVar9 = (ulonglong)(ushort)asStack_38[2];
                FUN_140001130(asStack_38[0],asStack_38[1],asStack_38[2],asStack_38[3],sStack_30,
                              (longlong)pvVar7,(longlong)iVar2,(longlong)pvVar8);
                for (local_a0 = 0; local_a0 < iVar2; local_a0 = local_a0 + 1) {
                  FUN_140002470(&DAT_1400070a4,
                                (ulonglong)
                                (uint)(int)*(short *)((longlong)pvVar8 + (longlong)local_a0 * 2),
                                uVar9,uVar11);
                }
                free(_Memory);
                free(pvVar7);
                free(pvVar8);
                uVar6 = 0;
              }
            }
          }
          else {
            free(_Memory);
            puts(s_ERR_usage_140007070);
            uVar6 = 2;
          }
        }
        else {
          iVar2 = strcmp(*(char **)(param_2 + 8),&DAT_1400070a8);
          if (iVar2 == 0) {
            local_28 = (char *)0x0;
            if (param_1 == 3) {
              uVar4 = strtol(*(char **)(param_2 + 0x10),&local_28,10);
              if ((((local_28 == *(char **)(param_2 + 0x10)) || (*local_28 != '\0')) ||
                  ((int)uVar4 < 2)) || ((0x400 < (int)uVar4 || ((uVar4 & uVar4 - 1) != 0)))) {
                free(_Memory);
                puts(s_ERR_usage_1400070c0);
                uVar6 = 2;
              }
              else {
                pvVar7 = malloc((longlong)(int)uVar4 << 1);
                pvVar8 = malloc((longlong)(int)uVar4 << 2);
                pvVar10 = malloc((longlong)(int)uVar4 << 2);
                if (((pvVar7 == (void *)0x0) || (pvVar8 == (void *)0x0)) || (pvVar10 == (void *)0x0)
                   ) {
                  free(_Memory);
                  free(pvVar7);
                  free(pvVar8);
                  free(pvVar10);
                  puts(s_ERR_mem_1400070d0);
                  uVar6 = 3;
                }
                else {
                  uVar5 = FUN_140001960((longlong)_Memory,local_40,(longlong)pvVar7,uVar4);
                  if (((int)uVar5 < 0) || (uVar5 != uVar4)) {
                    free(_Memory);
                    free(pvVar7);
                    free(pvVar8);
                    free(pvVar10);
                    puts(s_ERR_input_1400070d8);
                    uVar6 = 2;
                  }
                  else {
                    pvVar12 = pvVar10;
                    FUN_140001270(uVar4,(longlong)pvVar7,(longlong)pvVar8,(longlong)pvVar10);
                    for (local_90 = 0; local_90 < (int)uVar4; local_90 = local_90 + 1) {
                      FUN_140002470(s__d__d_1400070e4,
                                    (ulonglong)*(uint *)((longlong)pvVar8 + (longlong)local_90 * 4),
                                    (ulonglong)*(uint *)((longlong)pvVar10 + (longlong)local_90 * 4)
                                    ,pvVar12);
                    }
                    free(_Memory);
                    free(pvVar7);
                    free(pvVar8);
                    free(pvVar10);
                    uVar6 = 0;
                  }
                }
              }
            }
            else {
              free(_Memory);
              puts(s_ERR_usage_1400070b0);
              uVar6 = 2;
            }
          }
          else {
            free(_Memory);
            puts(s_ERR_usage_1400070f0);
            uVar6 = 2;
          }
        }
      }
    }
  }
  return uVar6;
}

// ---- 0x140002410 FUN_140002410 (size=8) ----

undefined * FUN_140002410(void)

{
  return &DAT_140007228;
}

// ---- 0x140002420 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_140002410();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x140002470 FUN_140002470 (size=88) ----

int FUN_140002470(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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

// ---- 0x1400024E0 __chkstk (size=78) ----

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

// ---- 0x140002530 FUN_140002530 (size=188) ----

undefined8 FUN_140002530(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_140002860();
  FUN_1400028a0();
  FUN_140002880();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_140003470();
  atexit(FUN_1400034c0);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140003130();
  bVar1 = FUN_140003200();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_1400030d0);
  }
  FUN_140003180();
  FUN_140003190();
  uVar5 = FUN_140003120();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_140003170();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_1400032e0();
  iVar3 = FUN_1400032d0();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x1400025F0 FUN_1400025f0 (size=16) ----

undefined8 FUN_1400025f0(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002600 FUN_140002600 (size=27) ----

void FUN_140002600(void)

{
  ulonglong uVar1;
  
  FUN_1400033a0();
  uVar1 = FUN_140003110();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002620 __scrt_common_main (size=19) ----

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

// ---- 0x140002640 __scrt_common_main_seh (size=366) ----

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
  plVar5 = (longlong *)FUN_140003230();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_140003240();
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

// ---- 0x1400027F0 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_1400030e0();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140002810 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140002820 invoke_main (size=62) ----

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
  uVar4 = FUN_140001b80(*piVar3,lVar1);
  return (int)uVar4;
}

// ---- 0x140002860 FUN_140002860 (size=20) ----

void FUN_140002860(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x140002880 FUN_140002880 (size=29) ----

void FUN_140002880(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_1400030f0();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x1400028A0 FUN_1400028a0 (size=22) ----

void FUN_1400028a0(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140003100();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x1400028C0 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x1400028E0 find_pe_section (size=198) ----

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

// ---- 0x1400029B0 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x140002A40 FUN_140002a40 (size=10) ----

void ** FUN_140002a40(void)

{
  return &ExceptionList;
}

// ---- 0x140002A50 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_140002a40();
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

// ---- 0x140002AC0 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_140003950();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140002AF0 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140002B10 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140004170();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140004170();
    if (cVar1 == '\0') {
      FUN_140004180();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002B40 FUN_140002b40 (size=21) ----

undefined1 FUN_140002b40(void)

{
  FUN_140004180();
  FUN_140004180();
  return 1;
}

// ---- 0x140002B60 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x140002BD0 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_1400041b0();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400071b8);
  }
  return;
}

// ---- 0x140002C00 FUN_140002c00 (size=22) ----

void FUN_140002c00(void)

{
  FUN_1400041a0();
  FUN_1400041a0();
  return;
}

// ---- 0x140002C20 __scrt_initialize_crt (size=74) ----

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
  FUN_140003950();
  cVar1 = FUN_140004160();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140004160();
    if (cVar1 == '\0') {
      FUN_140004190();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002C70 __scrt_initialize_onexit_tables (size=261) ----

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
    puVar7 = &DAT_1400071d0;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar7 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar7 = puVar7 + 1;
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400071b8);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined1 *)_initialize_onexit_table(&DAT_1400071d0);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400071b1 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140002D80 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140002E10 __scrt_release_startup_lock (size=47) ----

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

// ---- 0x140002E40 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400071b0 == '\0') || (param_2 == '\0')) {
    FUN_140004190();
    FUN_140004190();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140002E80 _onexit (size=123) ----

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

// ---- 0x140002F00 at_quick_exit (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (_DAT_1400071d0 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_1400071d0,param_1);
  }
  return;
}

// ---- 0x140002F50 atexit (size=51) ----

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

// ---- 0x140002F90 __get_entropy (size=190) ----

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

// ---- 0x140003050 __security_init_cookie (size=116) ----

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

// ---- 0x1400030D0 FUN_1400030d0 (size=8) ----

undefined8 FUN_1400030d0(void)

{
  return 0;
}

// ---- 0x1400030E0 FUN_1400030e0 (size=6) ----

undefined8 FUN_1400030e0(void)

{
  return 1;
}

// ---- 0x1400030F0 FUN_1400030f0 (size=3) ----

undefined8 FUN_1400030f0(void)

{
  return 0;
}

// ---- 0x140003100 FUN_140003100 (size=6) ----

undefined8 FUN_140003100(void)

{
  return 0x4000;
}

// ---- 0x140003110 FUN_140003110 (size=3) ----

undefined8 FUN_140003110(void)

{
  return 0;
}

// ---- 0x140003120 FUN_140003120 (size=3) ----

undefined8 FUN_140003120(void)

{
  return 0;
}

// ---- 0x140003130 FUN_140003130 (size=23) ----

void FUN_140003130(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_1400071f0);
  return;
}

// ---- 0x140003150 FUN_140003150 (size=22) ----

void FUN_140003150(void)

{
  __std_type_info_destroy_list(&DAT_1400071f0);
  return;
}

// ---- 0x140003170 FUN_140003170 (size=3) ----

undefined1 FUN_140003170(void)

{
  return 1;
}

// ---- 0x140003180 FUN_140003180 (size=3) ----

void FUN_140003180(void)

{
  return;
}

// ---- 0x140003190 FUN_140003190 (size=3) ----

void FUN_140003190(void)

{
  return;
}

// ---- 0x1400031A0 FUN_1400031a0 (size=8) ----

undefined * FUN_1400031a0(void)

{
  return &DAT_140007208;
}

// ---- 0x1400031B0 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002410();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400031a0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140003200 FUN_140003200 (size=37) ----

bool FUN_140003200(void)

{
  return DAT_140007108 == 0;
}

// ---- 0x140003230 FUN_140003230 (size=8) ----

undefined * FUN_140003230(void)

{
  return &DAT_140007238;
}

// ---- 0x140003240 FUN_140003240 (size=8) ----

undefined * FUN_140003240(void)

{
  return &DAT_140007230;
}

// ---- 0x140003260 __scrt_fastfail (size=13) ----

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

// ---- 0x140003270 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x1400032D0 FUN_1400032d0 (size=14) ----

void FUN_1400032d0(void)

{
  FUN_1400033c0();
  return;
}

// ---- 0x1400032E0 FUN_1400032e0 (size=3) ----

undefined8 FUN_1400032e0(void)

{
  return 0;
}

// ---- 0x1400032F0 __scrt_is_managed_app (size=166) ----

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

// ---- 0x1400033A0 FUN_1400033a0 (size=23) ----

void FUN_1400033a0(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x1400033C0 FUN_1400033c0 (size=3) ----

undefined8 FUN_1400033c0(void)

{
  return 0;
}

// ---- 0x1400033D0 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x140003470 FUN_140003470 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003490) */
/* WARNING: Removing unreachable block (ram,0x000140003498) */
/* WARNING: Removing unreachable block (ram,0x00014000349e) */

void FUN_140003470(void)

{
  return;
}

// ---- 0x1400034C0 FUN_1400034c0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x0001400034e0) */
/* WARNING: Removing unreachable block (ram,0x0001400034e8) */
/* WARNING: Removing unreachable block (ram,0x0001400034ee) */

void FUN_1400034c0(void)

{
  return;
}

// ---- 0x140003510 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003520 FUN_140003520 (size=30) ----

undefined8 FUN_140003520(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x140003540 FUN_140003540 (size=24) ----

void FUN_140003540(undefined8 *param_1)

{
  FUN_140003520(param_1);
  return;
}

// ---- 0x140003560 FUN_140003560 (size=29) ----

void FUN_140003560(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_1400036b0(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x140003580 FUN_140003580 (size=35) ----

void FUN_140003580(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_1400036b0(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x1400035B0 FUN_1400035b0 (size=6) ----

void FUN_1400035b0(void)

{
  return;
}

// ---- 0x1400035C0 FUN_1400035c0 (size=39) ----

void FUN_1400035c0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_1400036b0(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_1400035f0(param_1);
  }
  return;
}

// ---- 0x1400035F0 FUN_1400035f0 (size=49) ----

void FUN_1400035f0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003540((undefined8 *)&DAT_1400051e0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003630 FUN_140003630 (size=39) ----

void FUN_140003630(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_1400036b0(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003660(param_1);
  }
  return;
}

// ---- 0x140003660 FUN_140003660 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003660(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003540(&DAT_140007218);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x1400036B0 FUN_1400036b0 (size=107) ----

bool FUN_1400036b0(undefined *param_1)

{
  return param_1 == &DAT_140005500;
}

// ---- 0x140003720 FUN_140003720 (size=37) ----

undefined8 FUN_140003720(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140007218;
  LOCK();
  DAT_140007218 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x140003750 FUN_140003750 (size=63) ----

void FUN_140003750(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003890((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_1400036b0(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003790 FUN_140003790 (size=69) ----

void FUN_140003790(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003890((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_1400036b0(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x1400037F0 FUN_1400037f0 (size=73) ----

void FUN_1400037f0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003890((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_1400036b0(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_1400035f0(param_1);
    }
  }
  return;
}

// ---- 0x140003840 FUN_140003840 (size=73) ----

void FUN_140003840(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003890((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_1400036b0(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003660(param_1);
    }
  }
  return;
}

// ---- 0x140003890 FUN_140003890 (size=105) ----

bool FUN_140003890(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005500 + param_2));
}

// ---- 0x140003900 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003540(&PTR__guard_check_icall_1400051b8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x140003950 FUN_140003950 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x000140003bea) */
/* WARNING: Removing unreachable block (ram,0x000140003bb5) */
/* WARNING: Removing unreachable block (ram,0x000140003b47) */
/* WARNING: Removing unreachable block (ram,0x000140003a4c) */
/* WARNING: Removing unreachable block (ram,0x000140003969) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140003950(void)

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
    _DAT_140007118 = 0x8000;
    _DAT_140007120 = 0xffffffffffffffff;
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
  _DAT_140007110 = 1;
  DAT_140007114 = 2;
  uVar4 = DAT_140007128 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140007110 = 2;
    DAT_140007114 = 6;
    uVar4 = DAT_140007128 & 0xffffffffffffffee;
  }
  DAT_140007128 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140007110 = 3;
      uVar3 = DAT_140007114 | 8;
      uVar4 = DAT_140007128;
      if ((local_60 & 0x20) != 0) {
        _DAT_140007110 = 5;
        uVar3 = DAT_140007114 | 0x28;
        uVar4 = DAT_140007128 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140007110 = 6;
          uVar3 = DAT_140007114 | 0x68;
          uVar4 = DAT_140007128 & 0xffffffffffffffd9;
        }
      }
      DAT_140007128 = uVar4;
      DAT_140007114 = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_140007128 = DAT_140007128 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140007224 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_140007128 = DAT_140007128 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_140007128 = DAT_140007128 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_140007128 = DAT_140007128 & 0xffffffffffffff7f;
    }
  }
  FUN_140003fc0(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140003E40 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140007190 != 0;
}

// ---- 0x140003E70 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003EB0 __GSHandlerCheckCommon (size=249) ----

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
  FUN_140003fc0(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140003FC0 FUN_140003fc0 (size=43) ----

void FUN_140003fc0(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_140007140) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140004160 FUN_140004160 (size=3) ----

undefined1 FUN_140004160(void)

{
  return 1;
}

// ---- 0x140004170 FUN_140004170 (size=3) ----

undefined1 FUN_140004170(void)

{
  return 1;
}

// ---- 0x140004180 FUN_140004180 (size=3) ----

undefined1 FUN_140004180(void)

{
  return 1;
}

// ---- 0x140004190 FUN_140004190 (size=7) ----

undefined1 FUN_140004190(void)

{
  return 1;
}

// ---- 0x1400041A0 FUN_1400041a0 (size=7) ----

undefined1 FUN_1400041a0(void)

{
  return 1;
}

// ---- 0x1400041B0 FUN_1400041b0 (size=3) ----

undefined8 FUN_1400041b0(void)

{
  return 0;
}

// ---- 0x1400041D0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400041d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140004200 FUN_140004200 (size=47) ----

void FUN_140004200(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x140004230 FUN_140004230 (size=60) ----

undefined4 FUN_140004230(undefined8 param_1,longlong param_2)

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
