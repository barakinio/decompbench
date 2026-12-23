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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=47) ----
__int64 __fastcall sub_140001000(__int64 a1)
{
  if ( a1 > 0x7FFF )
    return 0x7FFF;
  if ( a1 >= -32768 )
    return (unsigned __int16)a1;
  return 4294934528LL;
}

// ---- 0x140001040 sub_140001040 (size=219) ----
unsigned __int64 __fastcall sub_140001040(__int64 a1, int a2, __int64 a3, unsigned __int64 a4, __int64 a5)
{
  unsigned __int64 result; // rax
  __int64 v6; // rax
  int j; // [rsp+20h] [rbp-28h]
  unsigned __int64 i; // [rsp+28h] [rbp-20h]
  __int64 v9; // [rsp+30h] [rbp-18h]

  for ( i = 0; ; ++i )
  {
    result = a4;
    if ( i >= a4 )
      break;
    v9 = 0;
    for ( j = 0; j < a2; ++j )
    {
      if ( j <= i )
        v9 += *(__int16 *)(a3 + 2 * (i - j)) * (__int64)*(__int16 *)(a1 + 2LL * j);
    }
    v6 = sub_140001750(v9);
    *(_WORD *)(a5 + 2 * i) = sub_140001000(v6);
  }
  return result;
}

// ---- 0x140001130 sub_140001130 (size=314) ----
unsigned __int64 __fastcall sub_140001130(
        __int16 a1,
        __int16 a2,
        __int16 a3,
        __int16 a4,
        __int16 a5,
        __int64 a6,
        unsigned __int64 a7,
        __int64 a8)
{
  unsigned __int64 result; // rax
  __int64 v9; // rax
  __int16 v10; // [rsp+20h] [rbp-38h]
  __int16 v11; // [rsp+24h] [rbp-34h]
  __int16 v12; // [rsp+28h] [rbp-30h]
  __int16 v13; // [rsp+2Ch] [rbp-2Ch]
  __int16 v14; // [rsp+30h] [rbp-28h]
  __int16 v15; // [rsp+34h] [rbp-24h]
  unsigned __int64 i; // [rsp+38h] [rbp-20h]

  v10 = 0;
  v12 = 0;
  v11 = 0;
  v14 = 0;
  for ( i = 0; ; ++i )
  {
    result = a7;
    if ( i >= a7 )
      break;
    v13 = *(_WORD *)(a6 + 2 * i);
    v9 = sub_140001750(v12 * (__int64)a5 + v10 * (__int64)a4 + v13 * (__int64)a3 - v11 * (__int64)a1 - v14 * (__int64)a2);
    v15 = sub_140001000(v9);
    *(_WORD *)(a8 + 2 * i) = v15;
    v12 = v10;
    v10 = v13;
    v14 = v11;
    v11 = v15;
  }
  return result;
}

// ---- 0x140001270 sub_140001270 (size=1162) ----
__int64 __fastcall sub_140001270(int a1, __int64 a2, __int64 a3, __int64 a4)
{
  double v4; // xmm0_8
  double v5; // xmm0_8
  __int64 result; // rax
  int j; // [rsp+20h] [rbp-1068h]
  int k; // [rsp+20h] [rbp-1068h]
  int ii; // [rsp+20h] [rbp-1068h]
  int v10; // [rsp+24h] [rbp-1064h]
  int jj; // [rsp+24h] [rbp-1064h]
  int i; // [rsp+28h] [rbp-1060h]
  int m; // [rsp+2Ch] [rbp-105Ch]
  int n; // [rsp+30h] [rbp-1058h]
  int v15; // [rsp+34h] [rbp-1054h]
  int v16; // [rsp+38h] [rbp-1050h]
  int v17; // [rsp+3Ch] [rbp-104Ch]
  int v18; // [rsp+40h] [rbp-1048h]
  int v19; // [rsp+44h] [rbp-1044h]
  int v20; // [rsp+48h] [rbp-1040h]
  int v21; // [rsp+4Ch] [rbp-103Ch]
  int v22; // [rsp+50h] [rbp-1038h]
  int v23; // [rsp+54h] [rbp-1034h]
  int v24; // [rsp+58h] [rbp-1030h]
  int v25; // [rsp+5Ch] [rbp-102Ch]
  int v26; // [rsp+60h] [rbp-1028h]
  __int64 v27; // [rsp+78h] [rbp-1010h]
  _DWORD v28[1026]; // [rsp+80h] [rbp-1008h]

  for ( i = 0; i < a1 / 2; ++i )
  {
    v4 = cos(-6.283185307179586 * (double)i / (double)a1);
    v28[i] = llround(v4 * 32768.0);
    v5 = sin(-6.283185307179586 * (double)i / (double)a1);
    v28[i + 512] = llround(v5 * 32768.0);
  }
  for ( j = 0; j < a1; ++j )
  {
    *(_DWORD *)(a3 + 4LL * j) = *(__int16 *)(a2 + 2LL * j);
    *(_DWORD *)(a4 + 4LL * j) = 0;
  }
  v10 = 0;
  for ( k = 0; k < a1; ++k )
  {
    if ( k < v10 )
    {
      v25 = *(_DWORD *)(a3 + 4LL * k);
      *(_DWORD *)(a3 + 4LL * k) = *(_DWORD *)(a3 + 4LL * v10);
      *(_DWORD *)(a3 + 4LL * v10) = v25;
      v26 = *(_DWORD *)(a4 + 4LL * k);
      *(_DWORD *)(a4 + 4LL * k) = *(_DWORD *)(a4 + 4LL * v10);
      *(_DWORD *)(a4 + 4LL * v10) = v26;
    }
    for ( m = a1 >> 1; m != 0 && (m & v10) != 0; m >>= 1 )
      v10 ^= m;
    v10 ^= m;
  }
  for ( n = 2; ; n *= 2 )
  {
    result = (unsigned int)a1;
    if ( n > a1 )
      break;
    v17 = n >> 1;
    v18 = a1 / n;
    for ( ii = 0; ii < a1; ii += n )
    {
      for ( jj = 0; jj < v17; ++jj )
      {
        v16 = jj + ii;
        v15 = v17 + jj + ii;
        v20 = v28[v18 * jj];
        v19 = v28[v18 * jj + 512];
        v27 = v20 * (__int64)*(int *)(a4 + 4LL * v15) + v19 * (__int64)*(int *)(a3 + 4LL * v15);
        v22 = sub_140001750(v20 * (__int64)*(int *)(a3 + 4LL * v15) - v19 * (__int64)*(int *)(a4 + 4LL * v15));
        v24 = sub_140001750(v27);
        v21 = *(_DWORD *)(a3 + 4LL * (jj + ii));
        v23 = *(_DWORD *)(a4 + 4LL * (jj + ii));
        *(_DWORD *)(a3 + 4LL * v16) = sub_140001700(v22 + (__int64)v21, 1);
        *(_DWORD *)(a4 + 4LL * v16) = sub_140001700(v24 + (__int64)v23, 1);
        *(_DWORD *)(a3 + 4LL * v15) = sub_140001700(v21 - (__int64)v22, 1);
        *(_DWORD *)(a4 + 4LL * v15) = sub_140001700(v23 - (__int64)v24, 1);
      }
    }
  }
  return result;
}

// ---- 0x140001700 sub_140001700 (size=73) ----
__int64 __fastcall sub_140001700(__int64 a1, char a2)
{
  if ( a1 < 0 )
    return -(((1LL << a2) - a1 - 1) >> a2);
  else
    return a1 >> a2;
}

// ---- 0x140001750 sub_140001750 (size=38) ----
__int64 __fastcall sub_140001750(__int64 a1)
{
  return sub_140001700(a1 + 0x4000, 15);
}

// ---- 0x140001780 sub_140001780 (size=274) ----
char *__fastcall sub_140001780(_QWORD *a1)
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

// ---- 0x1400018A0 sub_1400018A0 (size=179) ----
__int64 __fastcall sub_1400018A0(const void *a1, size_t a2, _WORD *a3)
{
  int v4; // [rsp+20h] [rbp-38h]
  char *EndPtr; // [rsp+28h] [rbp-30h] BYREF
  char String[40]; // [rsp+30h] [rbp-28h] BYREF

  EndPtr = nullptr;
  if ( a2 == 0 || a2 >= 0x18 )
    return 0;
  memcpy(String, a1, a2);
  String[a2] = 0;
  v4 = strtol(String, &EndPtr, 10);
  if ( EndPtr == String || *EndPtr != 0 )
    return 0;
  if ( v4 < -32768 || v4 > 0x7FFF )
    return 0;
  *a3 = v4;
  return 1;
}

// ---- 0x140001960 sub_140001960 (size=452) ----
__int64 __fastcall sub_140001960(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
{
  unsigned int i; // [rsp+20h] [rbp-28h]
  unsigned __int64 v6; // [rsp+28h] [rbp-20h]
  unsigned __int64 v7; // [rsp+30h] [rbp-18h]

  v6 = 0;
  for ( i = 0; v6 < a2; ++i )
  {
    while ( v6 < a2
         && (*(_BYTE *)(v6 + a1) == 32
          || *(_BYTE *)(v6 + a1) == 9
          || *(_BYTE *)(v6 + a1) == 10
          || *(_BYTE *)(v6 + a1) == 13) )
      ++v6;
    if ( v6 >= a2 )
      break;
    v7 = v6;
    while ( v6 < a2
         && *(_BYTE *)(v6 + a1) != 32
         && *(_BYTE *)(v6 + a1) != 9
         && *(_BYTE *)(v6 + a1) != 10
         && *(_BYTE *)(v6 + a1) != 13 )
      ++v6;
    if ( (int)i >= a4 )
      return 4294967294LL;
    if ( (unsigned int)sub_1400018A0((const void *)(v7 + a1), v6 - v7, (_WORD *)(a3 + 2LL * (int)i)) == 0 )
      return 0xFFFFFFFFLL;
  }
  return i;
}

// ---- 0x140001B30 sub_140001B30 (size=67) ----
_BOOL8 __fastcall sub_140001B30(const char *a1, _WORD *a2)
{
  size_t v3; // [rsp+20h] [rbp-18h]

  v3 = strlen(a1);
  return (unsigned int)sub_1400018A0(a1, v3, a2) != 0;
}

// ---- 0x140001B80 sub_140001B80 (size=2190) ----
__int64 __fastcall sub_140001B80(int a1, __int64 a2)
{
  int v3; // [rsp+40h] [rbp-A8h]
  int i; // [rsp+44h] [rbp-A4h]
  int j; // [rsp+44h] [rbp-A4h]
  int k; // [rsp+48h] [rbp-A0h]
  int m; // [rsp+48h] [rbp-A0h]
  char *Block; // [rsp+50h] [rbp-98h]
  int n; // [rsp+58h] [rbp-90h]
  int v10; // [rsp+5Ch] [rbp-8Ch]
  int v11; // [rsp+60h] [rbp-88h]
  int v12; // [rsp+64h] [rbp-84h]
  void *v13; // [rsp+68h] [rbp-80h]
  __int16 *v14; // [rsp+70h] [rbp-78h]
  void *v15; // [rsp+78h] [rbp-70h]
  __int16 *v16; // [rsp+80h] [rbp-68h]
  void *v17; // [rsp+88h] [rbp-60h]
  _DWORD *v18; // [rsp+90h] [rbp-58h]
  _DWORD *v19; // [rsp+98h] [rbp-50h]
  int v20; // [rsp+A0h] [rbp-48h]
  unsigned __int64 v21; // [rsp+A8h] [rbp-40h] BYREF
  __int16 v22[8]; // [rsp+B0h] [rbp-38h] BYREF
  char *EndPtr[2]; // [rsp+C0h] [rbp-28h] BYREF
  _WORD v24[12]; // [rsp+D0h] [rbp-18h] BYREF

  v21 = 0;
  if ( a1 >= 2 )
  {
    Block = sub_140001780(&v21);
    if ( Block != nullptr )
    {
      if ( strcmp(*(const char **)(a2 + 8), Str2) == 0 )
      {
        v10 = a1 - 2;
        if ( a1 - 2 >= 1 && v10 <= 8 )
        {
          for ( i = 0; i < v10; ++i )
          {
            if ( !sub_140001B30(*(const char **)(a2 + 8LL * (i + 2)), &v24[i]) )
            {
              free(Block);
              puts(aErrInput);
              return 2;
            }
          }
          v13 = malloc(0x30D40u);
          v14 = (__int16 *)malloc(0x30D40u);
          if ( v13 != nullptr && v14 != nullptr )
          {
            v11 = sub_140001960((__int64)Block, v21, (__int64)v13, 100000);
            if ( v11 == -2 )
            {
              free(Block);
              free(v13);
              free(v14);
              puts(aErrInput_0);
              return 2;
            }
            else if ( v11 >= 0 )
            {
              sub_140001040((__int64)v24, v10, (__int64)v13, v11, (__int64)v14);
              for ( j = 0; j < v11; ++j )
                sub_140002470("%d\n", v14[j]);
              free(Block);
              free(v13);
              free(v14);
              return 0;
            }
            else
            {
              free(Block);
              free(v13);
              free(v14);
              puts(aErrInput_1);
              return 2;
            }
          }
          else
          {
            free(Block);
            free(v13);
            free(v14);
            puts(aErrMem_0);
            return 3;
          }
        }
        else
        {
          free(Block);
          puts(aErrUsage_0);
          return 2;
        }
      }
      else if ( strcmp(*(const char **)(a2 + 8), aIir) == 0 )
      {
        if ( a1 == 7 )
        {
          for ( k = 0; k < 5; ++k )
          {
            if ( !sub_140001B30(*(const char **)(a2 + 8LL * (k + 2)), &v22[k]) )
            {
              free(Block);
              puts(aErrInput_2);
              return 2;
            }
          }
          v15 = malloc(0x30D40u);
          v16 = (__int16 *)malloc(0x30D40u);
          if ( v15 != nullptr && v16 != nullptr )
          {
            v12 = sub_140001960((__int64)Block, v21, (__int64)v15, 100000);
            if ( v12 >= 0 )
            {
              EndPtr[1] = (char *)2;
              sub_140001130(v22[0], v22[1], v22[2], v22[3], v22[4], (__int64)v15, v12, (__int64)v16);
              for ( m = 0; m < v12; ++m )
                sub_140002470("%d\n", v16[m]);
              free(Block);
              free(v15);
              free(v16);
              return 0;
            }
            else
            {
              free(Block);
              free(v15);
              free(v16);
              puts(aErrInput_3);
              return 2;
            }
          }
          else
          {
            free(Block);
            free(v15);
            free(v16);
            puts(aErrMem_1);
            return 3;
          }
        }
        else
        {
          free(Block);
          puts(aErrUsage_1);
          return 2;
        }
      }
      else if ( strcmp(*(const char **)(a2 + 8), aFft) == 0 )
      {
        EndPtr[0] = nullptr;
        if ( a1 == 3 )
        {
          v3 = strtol(*(const char **)(a2 + 16), EndPtr, 10);
          if ( EndPtr[0] == *(char **)(a2 + 16) || *EndPtr[0] != 0 || v3 < 2 || v3 > 1024 || ((v3 - 1) & v3) != 0 )
          {
            free(Block);
            puts(aErrUsage_3);
            return 2;
          }
          else
          {
            v17 = malloc(2LL * v3);
            v18 = malloc(4LL * v3);
            v19 = malloc(4LL * v3);
            if ( v17 != nullptr && v18 != nullptr && v19 != nullptr )
            {
              v20 = sub_140001960((__int64)Block, v21, (__int64)v17, v3);
              if ( v20 >= 0 && v20 == v3 )
              {
                sub_140001270(v3, (__int64)v17, (__int64)v18, (__int64)v19);
                for ( n = 0; n < v3; ++n )
                  sub_140002470("%d %d\n", v18[n], v19[n]);
                free(Block);
                free(v17);
                free(v18);
                free(v19);
                return 0;
              }
              else
              {
                free(Block);
                free(v17);
                free(v18);
                free(v19);
                puts(aErrInput_4);
                return 2;
              }
            }
            else
            {
              free(Block);
              free(v17);
              free(v18);
              free(v19);
              puts(aErrMem_2);
              return 3;
            }
          }
        }
        else
        {
          free(Block);
          puts(aErrUsage_2);
          return 2;
        }
      }
      else
      {
        free(Block);
        puts(aErrUsage_4);
        return 2;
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
    puts(Buffer);
    return 2;
  }
}

// ---- 0x140002410 sub_140002410 (size=8) ----
void *sub_140002410()
{
  return &unk_140007228;
}

// ---- 0x140002420 sub_140002420 (size=68) ----
int __fastcall sub_140002420(FILE *a1, const char *a2, __crt_locale_pointers *a3, va_list a4)
{
  unsigned __int64 *v4; // rax

  v4 = (unsigned __int64 *)sub_140002410();
  return __stdio_common_vfprintf(*v4, a1, a2, a3, a4);
}

// ---- 0x140002470 sub_140002470 (size=88) ----
__int64 sub_140002470(const char *a1, ...)
{
  FILE *v1; // rax
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, a1);
  v1 = __acrt_iob_func(1u);
  return (unsigned int)sub_140002420(v1, a1, nullptr, va);
}

// ---- 0x140002530 sub_140002530 (size=188) ----
__int64 sub_140002530()
{
  int v0; // eax

  sub_140002860();
  sub_1400028A0();
  sub_140002880();
  if ( (unsigned __int8)sub_140002C70(1) == 0 )
    _report_securityfailure(7);
  sub_140003470();
  sub_140002F50(sub_1400034C0);
  if ( (unsigned int)sub_1400027F0() != 0 )
    _report_securityfailure(7);
  sub_140003130();
  if ( (unsigned int)sub_140003200() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140003120();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_140003170() != 0 )
    sub_140002810();
  sub_1400032E0();
  if ( (unsigned int)sub_1400032D0() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x1400025F0 sub_1400025F0 (size=16) ----
__int64 sub_1400025F0()
{
  sub_1400031B0();
  return 0;
}

// ---- 0x140002600 sub_140002600 (size=27) ----
int sub_140002600()
{
  int v0; // eax

  sub_1400033A0();
  v0 = sub_140003110();
  return set_new_mode(v0);
}

// ---- 0x140002640 sub_140002640 (size=422) ----
__int64 sub_140002640()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140002C20(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_140002A50();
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
  sub_140002E10(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_140003230();
  if ( *v5 != nullptr && (unsigned __int8)sub_140002D80(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_140003240();
  if ( *v6 != nullptr && (unsigned __int8)sub_140002D80(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002820();
  if ( (unsigned __int8)sub_1400032F0() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_140002E40(v1, 0);
  return Code;
}

// ---- 0x1400027F0 sub_1400027F0 (size=21) ----
errno_t sub_1400027F0()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_1400030E0();
  return configure_narrow_argv(v0);
}

// ---- 0x140002810 sub_140002810 (size=14) ----
int sub_140002810()
{
  return initialize_narrow_environment();
}

// ---- 0x140002820 sub_140002820 (size=62) ----
__int64 sub_140002820()
{
  int v1; // [rsp+20h] [rbp-28h]
  char **v2; // [rsp+30h] [rbp-18h]

  get_initial_narrow_environment();
  v2 = *_p___argv();
  v1 = *_p___argc();
  return sub_140001B80(v1, (__int64)v2);
}

// ---- 0x140002860 sub_140002860 (size=20) ----
void sub_140002860()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002880 sub_140002880 (size=29) ----
int *sub_140002880()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_1400030F0();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x1400028A0 sub_1400028A0 (size=22) ----
errno_t sub_1400028A0()
{
  int v0; // eax

  v0 = sub_140003100();
  return set_fmode(v0);
}

// ---- 0x1400028E0 sub_1400028E0 (size=198) ----
__int64 __fastcall sub_1400028E0(__int64 a1, unsigned __int64 a2)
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

// ---- 0x1400029B0 sub_1400029B0 (size=138) ----
bool __fastcall sub_1400029B0(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x140002A40 sub_140002A40 (size=10) ----
_TEB *sub_140002A40()
{
  return NtCurrentTeb();
}

// ---- 0x140002A50 sub_140002A50 (size=98) ----
char sub_140002A50()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_140003E40() == 0 )
    return 0;
  StackBase = sub_140002A40()->NtTib.StackBase;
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

// ---- 0x140002AC0 sub_140002AC0 (size=47) ----
char sub_140002AC0()
{
  if ( (unsigned int)sub_140003E40() != 0 )
  {
    sub_140003950();
  }
  else
  {
    if ( sub_1400027F0() != 0 )
      return 0;
    sub_140002810();
  }
  return 1;
}

// ---- 0x140002AF0 sub_140002AF0 (size=29) ----
bool sub_140002AF0()
{
  return (unsigned __int8)sub_140002C70(0) != 0;
}

// ---- 0x140002B10 sub_140002B10 (size=48) ----
char sub_140002B10()
{
  if ( (unsigned __int8)sub_140004170() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140004170() != 0 )
    return 1;
  sub_140004180();
  return 0;
}

// ---- 0x140002B40 sub_140002B40 (size=21) ----
char sub_140002B40()
{
  sub_140004180();
  sub_140004180();
  return 1;
}

// ---- 0x140002B60 sub_140002B60 (size=102) ----
int __fastcall sub_140002B60(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_140003E40() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x140002BD0 sub_140002BD0 (size=48) ----
void sub_140002BD0()
{
  if ( (unsigned int)sub_140003E40() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_1400041B0() == 0 )
  {
    cexit();
  }
}

// ---- 0x140002C00 sub_140002C00 (size=22) ----
__int64 sub_140002C00()
{
  __int64 v0; // rcx

  sub_1400041A0(0);
  return sub_1400041A0(v0);
}

// ---- 0x140002C20 sub_140002C20 (size=74) ----
char __fastcall sub_140002C20(int a1)
{
  if ( a1 == 0 )
    byte_1400071B0 = 1;
  sub_140003950();
  if ( (unsigned __int8)sub_140004160() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140004160() != 0 )
    return 1;
  sub_140004190(0);
  return 0;
}

// ---- 0x140002C70 sub_140002C70 (size=261) ----
char __fastcall sub_140002C70(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_1400071B1 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_140003E40() == 0 || a1 != 0 )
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

// ---- 0x140002D80 sub_140002D80 (size=139) ----
bool __fastcall sub_140002D80(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_1400029B0(0x140000000LL) )
    return false;
  v2 = sub_1400028E0(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140002E10 sub_140002E10 (size=47) ----
__int64 __fastcall sub_140002E10(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_140003E40();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_1400071A8, 0);
  }
  return result;
}

// ---- 0x140002E40 sub_140002E40 (size=63) ----
char __fastcall sub_140002E40(unsigned __int8 a1, char a2)
{
  if ( byte_1400071B0 != 0 && a2 != 0 )
    return 1;
  sub_140004190(a1);
  sub_140004190(a1);
  return 1;
}

// ---- 0x140002E80 sub_140002E80 (size=125) ----
void (__cdecl *__fastcall sub_140002E80(void (__cdecl *a1)()))()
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

// ---- 0x140002F00 sub_140002F00 (size=75) ----
int __fastcall sub_140002F00(void (__cdecl *a1)())
{
  if ( stru_1400071D0._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_1400071D0, (_onexit_t)a1);
}

// ---- 0x140002F50 sub_140002F50 (size=51) ----
__int64 __fastcall sub_140002F50(void (__cdecl *a1)())
{
  if ( sub_140002E80(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x1400030D0 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x1400030E0 sub_1400030E0 (size=6) ----
__int64 sub_1400030E0()
{
  return 1;
}

// ---- 0x1400030F0 sub_1400030F0 (size=3) ----
__int64 sub_1400030F0()
{
  return 0;
}

// ---- 0x140003100 sub_140003100 (size=6) ----
__int64 sub_140003100()
{
  return 0x4000;
}

// ---- 0x140003110 sub_140003110 (size=3) ----
__int64 sub_140003110()
{
  return 0;
}

// ---- 0x140003120 sub_140003120 (size=3) ----
__int64 sub_140003120()
{
  return 0;
}

// ---- 0x140003130 sub_140003130 (size=23) ----
void sub_140003130()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x140003150 sub_140003150 (size=22) ----
__int64 sub_140003150()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x140003170 sub_140003170 (size=3) ----
char sub_140003170()
{
  return 1;
}

// ---- 0x140003180 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140003190 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x1400031A0 sub_1400031A0 (size=8) ----
void *sub_1400031A0()
{
  return &unk_140007208;
}

// ---- 0x1400031B0 sub_1400031B0 (size=69) ----
__int64 sub_1400031B0()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140002410();
  *v1 |= 0x24uLL;
  v2 = sub_1400031A0();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140003200 sub_140003200 (size=37) ----
_BOOL8 sub_140003200()
{
  return dword_140007108 == 0;
}

// ---- 0x140003230 sub_140003230 (size=8) ----
void *sub_140003230()
{
  return &unk_140007238;
}

// ---- 0x140003240 sub_140003240 (size=8) ----
void *sub_140003240()
{
  return &unk_140007230;
}

// ---- 0x140003250 sub_140003250 (size=15) ----
void sub_140003250()
{
  dword_140007210 = 0;
}

// ---- 0x14000326C nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140003270 sub_140003270 (size=81) ----
__int64 sub_140003270()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x1400032D0 sub_1400032D0 (size=14) ----
__int64 sub_1400032D0()
{
  return sub_1400033C0();
}

// ---- 0x1400032E0 sub_1400032E0 (size=3) ----
__int64 sub_1400032E0()
{
  return 0;
}

// ---- 0x1400032F0 sub_1400032F0 (size=166) ----
bool sub_1400032F0()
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

// ---- 0x1400033A0 sub_1400033A0 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_1400033A0()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x1400033C0 sub_1400033C0 (size=3) ----
__int64 sub_1400033C0()
{
  return 0;
}

// ---- 0x1400033D0 TopLevelExceptionFilter (size=155) ----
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

// ---- 0x140003470 sub_140003470 (size=66) ----
void __spoils<> sub_140003470()
{
  ;
}

// ---- 0x1400034C0 sub_1400034C0 (size=66) ----
void __spoils<> sub_1400034C0()
{
  ;
}

// ---- 0x140003510 sub_140003510 (size=6) ----
void sub_140003510()
{
  ;
}

// ---- 0x140003520 sub_140003520 (size=30) ----
__int64 __fastcall sub_140003520(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140003540 sub_140003540 (size=24) ----
__int64 __fastcall sub_140003540(__int64 a1)
{
  return sub_140003520(a1);
}

// ---- 0x140003560 sub_140003560 (size=29) ----
__int64 __fastcall sub_140003560(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400036B0(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x140003580 sub_140003580 (size=35) ----
__int64 __fastcall sub_140003580(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400036B0(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x1400035B0 sub_1400035B0 (size=6) ----
void sub_1400035B0()
{
  ;
}

// ---- 0x1400035C0 sub_1400035C0 (size=39) ----
__int64 __fastcall sub_1400035C0(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400036B0(a1);
  if ( (_DWORD)result != 0 )
    return sub_1400035F0(a1);
  return result;
}

// ---- 0x1400035F0 sub_1400035F0 (size=49) ----
__int64 (__fastcall *__fastcall sub_1400035F0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003540((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003630 sub_140003630 (size=39) ----
__int64 __fastcall sub_140003630(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400036B0(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003660(a1);
  return result;
}

// ---- 0x140003660 sub_140003660 (size=66) ----
__int64 (__fastcall *__fastcall sub_140003660(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003540((__int64)&unk_140007218);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x1400036B0 sub_1400036B0 (size=107) ----
_BOOL8 __fastcall sub_1400036B0(void *a1)
{
  return a1 == &unk_140005500;
}

// ---- 0x140003720 sub_140003720 (size=37) ----
__int64 __fastcall sub_140003720(__int64 a1)
{
  return _InterlockedExchange64(&qword_140007218, a1);
}

// ---- 0x140003750 sub_140003750 (size=63) ----
__int64 __fastcall sub_140003750(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003890(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_1400036B0(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x140003790 sub_140003790 (size=69) ----
__int64 __fastcall sub_140003790(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003890(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_1400036B0(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x1400037E0 sub_1400037E0 (size=16) ----
void sub_1400037E0()
{
  ;
}

// ---- 0x1400037F0 sub_1400037F0 (size=73) ----
__int64 (__fastcall *__fastcall sub_1400037F0(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003890(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_1400036B0(a1);
    if ( (_DWORD)result != 0 )
      return sub_1400035F0((__int64)a1);
  }
  return result;
}

// ---- 0x140003840 sub_140003840 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003840(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003890(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_1400036B0(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003660((__int64)a1);
  }
  return result;
}

// ---- 0x140003890 sub_140003890 (size=105) ----
_BOOL8 __fastcall sub_140003890(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140005500 + a2) > a3;
}

// ---- 0x140003900 sub_140003900 (size=55) ----
_BOOL8 sub_140003900()
{
  return sub_140003540((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140003510;
}

// ---- 0x140003940 sub_140003940 (size=3) ----
__int64 sub_140003940()
{
  return 0;
}

// ---- 0x140003950 sub_140003950 (size=1261) ----
__int64 sub_140003950()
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
    qword_140007118 = 0x8000;
    qword_140007120 = -1;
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
  dword_140007110 = 1;
  dword_140007114 = 2;
  qword_140007128 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140007110 = 2;
    dword_140007114 |= 4u;
    qword_140007128 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x140003E40 sub_140003E40 (size=37) ----
_BOOL8 sub_140003E40()
{
  return dword_140007190 != 0;
}

// ---- 0x140003FEC nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140003FF7 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x14000400C nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140004025 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x140004160 sub_140004160 (size=3) ----
char sub_140004160()
{
  return 1;
}

// ---- 0x140004170 sub_140004170 (size=3) ----
char sub_140004170()
{
  return 1;
}

// ---- 0x140004180 sub_140004180 (size=3) ----
char sub_140004180()
{
  return 1;
}

// ---- 0x140004190 sub_140004190 (size=7) ----
char sub_140004190()
{
  return 1;
}

// ---- 0x1400041A0 sub_1400041A0 (size=7) ----
char sub_1400041A0()
{
  return 1;
}

// ---- 0x1400041B0 sub_1400041B0 (size=3) ----
__int64 sub_1400041B0()
{
  return 0;
}

// ---- 0x1400041D0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400041F0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004200 sub_140004200 (size=48) ----
int __fastcall sub_140004200(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x140004230 sub_140004230 (size=61) ----
__int64 __fastcall sub_140004230(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
