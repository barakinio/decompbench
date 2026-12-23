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

- Program: `p02_vm`
- Variant: `B0`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p02_vm / B0

## File
- binary: `p02_vm.exe`
- sha256: `d8a470dbb44bb566dd065625090f0187c9504fd93e1c0a0489d0b8c361097220`
- size: 23040 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2FB0 (VA 0x140002FB0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x396D | 0x3A00 | 5.534 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140005000 | 0x13B0 | 0x1400 | 3.903 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140007000 | 0x280 | 0x200 | 3.287 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x3B4 | 0x400 | 3.845 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x68 | 0x200 | 1.516 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (6): `strchr`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (42): `isalnum`, `strtoull`, `strcmp`, `strcpy`, `strlen`, `__acrt_iob_func`, `_fileno`, `fread`, `fwrite`, `puts`, `__stdio_common_vfprintf`, `free`, `malloc`, `isalpha`, `_setmode`, `_seh_filter_exe`, `_set_app_type`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`, `realloc`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140007180)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

190 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140005030 | .rdata | ascii | `4\`` |
| 0x140005038 | .rdata | ascii | `F\`` |
| 0x140005048 | .rdata | ascii | `h\`` |
| 0x140005050 | .rdata | ascii | `r\`` |
| 0x1400050A0 | .rdata | ascii | `$a` |
| 0x1400050A8 | .rdata | ascii | `.a` |
| 0x1400050B0 | .rdata | ascii | `@a` |
| 0x1400050B8 | .rdata | ascii | `Ja` |
| 0x1400050C0 | .rdata | ascii | `Ra` |
| 0x1400050C8 | .rdata | ascii | `\\a` |
| 0x1400050D0 | .rdata | ascii | `da` |
| 0x1400050D8 | .rdata | ascii | `~a` |
| 0x140005128 | .rdata | ascii | `:b` |
| 0x140005130 | .rdata | ascii | `Fb` |
| 0x140005138 | .rdata | ascii | `Tb` |
| 0x140005140 | .rdata | ascii | `\\b` |
| 0x140005148 | .rdata | ascii | `db` |
| 0x140005150 | .rdata | ascii | `rb` |
| 0x1400051A0 | .rdata | ascii | `4c` |
| 0x1400051A8 | .rdata | ascii | `Pc` |
| 0x1400051B0 | .rdata | ascii | `hc` |
| 0x1400051B8 | .rdata | ascii | `vc` |
| 0x140005230 | .rdata | ascii | ` ,` |
| 0x1400052C0 | .rdata | ascii | `$p` |
| 0x1400052D0 | .rdata | ascii | `(p` |
| 0x1400052E0 | .rdata | ascii | `,p` |
| 0x1400052F0 | .rdata | ascii | `0p` |
| 0x140005300 | .rdata | ascii | `4p` |
| 0x140005310 | .rdata | ascii | `8p` |
| 0x140005320 | .rdata | ascii | `<p` |
| 0x140005330 | .rdata | ascii | `@p` |
| 0x140005340 | .rdata | ascii | `Dp` |
| 0x140005350 | .rdata | ascii | `Hp` |
| 0x140005360 | .rdata | ascii | `Lp` |
| 0x140005370 | .rdata | ascii | `Pp` |
| 0x140005380 | .rdata | ascii | `Tp` |
| 0x140005390 | .rdata | ascii | `Xp` |
| 0x1400053A0 | .rdata | ascii | `\\p` |
| 0x1400053B0 | .rdata | ascii | `\`p` |
| 0x1400053C0 | .rdata | ascii | `dp` |
| 0x1400053D0 | .rdata | ascii | `hp` |
| 0x1400053E0 | .rdata | ascii | `pp` |
| 0x1400053F0 | .rdata | ascii | `xp` |
| 0x140005710 | .rdata | ascii | `HW` |
| 0x140005718 | .rdata | ascii | `01` |
| 0x14000571C | .rdata | ascii | `w1` |
| 0x140005720 | .rdata | ascii | `'5` |
| 0x140005728 | .rdata | ascii | `%>` |
| 0x14000572C | .rdata | ascii | `P@` |
| 0x14000573C | .rdata | ascii | `rD` |
| 0x140005758 | .rdata | ascii | `\`H` |
| 0x140005B60 | .rdata | ascii | `LG` |
| 0x140005B68 | .rdata | ascii | `U-` |
| 0x140005BB0 | .rdata | ascii | `LG` |
| 0x140005BC0 | .rdata | ascii | `0I` |
| 0x140005D3F | .rdata | ascii | `0\`E` |
| 0x140005D80 | .rdata | ascii | `Z\`` |
| 0x140005D98 | .rdata | ascii | `HP` |
| 0x140005D9C | .rdata | ascii | `H^` |
| 0x140005DF8 | .rdata | ascii | `4\`` |
| 0x140005E00 | .rdata | ascii | `F\`` |
| 0x140005E10 | .rdata | ascii | `h\`` |
| 0x140005E18 | .rdata | ascii | `r\`` |
| 0x140005E68 | .rdata | ascii | `$a` |
| 0x140005E70 | .rdata | ascii | `.a` |
| 0x140005E78 | .rdata | ascii | `@a` |
| 0x140005E80 | .rdata | ascii | `Ja` |
| 0x140005E88 | .rdata | ascii | `Ra` |
| 0x140005E90 | .rdata | ascii | `\\a` |
| 0x140005E98 | .rdata | ascii | `da` |
| 0x140005EA0 | .rdata | ascii | `~a` |
| 0x140005EF0 | .rdata | ascii | `:b` |
| 0x140005EF8 | .rdata | ascii | `Fb` |
| 0x140005F00 | .rdata | ascii | `Tb` |
| 0x140005F08 | .rdata | ascii | `\\b` |
| 0x140005F10 | .rdata | ascii | `db` |
| 0x140005F18 | .rdata | ascii | `rb` |
| 0x140005F68 | .rdata | ascii | `4c` |
| 0x140005F70 | .rdata | ascii | `Pc` |
| 0x140005F78 | .rdata | ascii | `hc` |
| 0x140005F80 | .rdata | ascii | `vc` |
| 0x140005FA2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140005FBC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140005FD2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140005FE8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140006002 | .rdata | ascii | `InitializeSListHead` |
| 0x140006018 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140006036 | .rdata | ascii | `GetStartupInfoW` |
| 0x140006048 | .rdata | ascii | `GetModuleHandleW` |
| 0x14000605A | .rdata | ascii | `KERNEL32.dll` |
| 0x14000606A | .rdata | ascii | `strchr` |
| 0x140006074 | .rdata | ascii | `__C_specific_handler` |
| 0x14000608C | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x1400060AC | .rdata | ascii | `__current_exception` |
| 0x1400060C2 | .rdata | ascii | `__current_exception_context` |
| 0x1400060DE | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x1400060F2 | .rdata | ascii | `isalpha` |
| 0x1400060FC | .rdata | ascii | `isalnum` |
| 0x140006106 | .rdata | ascii | `strtoull` |
| 0x140006112 | .rdata | ascii | `strcmp` |
| 0x14000611C | .rdata | ascii | `strcpy` |
| 0x140006126 | .rdata | ascii | `strlen` |
| 0x140006130 | .rdata | ascii | `__acrt_iob_func` |
| 0x140006142 | .rdata | ascii | `_fileno` |
| 0x14000614C | .rdata | ascii | `fread` |
| 0x140006154 | .rdata | ascii | `fwrite` |
| 0x14000615E | .rdata | ascii | `puts` |
| 0x140006166 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140006180 | .rdata | ascii | `free` |
| 0x140006188 | .rdata | ascii | `malloc` |
| 0x140006192 | .rdata | ascii | `realloc` |
| 0x14000619C | .rdata | ascii | `_setmode` |
| 0x1400061A8 | .rdata | ascii | `_seh_filter_exe` |
| 0x1400061BA | .rdata | ascii | `_set_app_type` |
| 0x1400061C6 | .rdata | utf16 | `e[` |
| 0x1400061CA | .rdata | ascii | `__setusermatherr` |
| 0x1400061DE | .rdata | ascii | `_configure_narrow_argv` |
| 0x1400061F8 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x14000621A | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x14000623C | .rdata | ascii | `_initterm` |
| 0x140006248 | .rdata | ascii | `_initterm_e` |
| 0x140006256 | .rdata | ascii | `exit` |
| 0x14000625E | .rdata | ascii | `_exit` |
| 0x140006266 | .rdata | ascii | `_set_fmode` |
| 0x140006274 | .rdata | ascii | `__p___argc` |
| 0x140006282 | .rdata | ascii | `__p___argv` |
| 0x140006290 | .rdata | ascii | `_cexit` |
| 0x14000629A | .rdata | ascii | `_c_exit` |
| 0x1400062A4 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x1400062D2 | .rdata | ascii | `_configthreadlocale` |
| 0x1400062E8 | .rdata | ascii | `_set_new_mode` |
| 0x1400062F4 | .rdata | utf16 | `eM` |
| 0x1400062F8 | .rdata | ascii | `__p__commode` |
| 0x140006308 | .rdata | ascii | `_seh_filter_dll` |
| 0x14000631A | .rdata | ascii | `_initialize_onexit_table` |
| 0x140006336 | .rdata | ascii | `_register_onexit_function` |
| 0x140006352 | .rdata | ascii | `_execute_onexit_table` |
| 0x14000636A | .rdata | ascii | `_crt_atexit` |
| 0x140006378 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x14000638E | .rdata | ascii | `terminate` |
| 0x140006398 | .rdata | ascii | `ucrtbased.dll` |
| 0x1400063A4 | .rdata | utf16 | `l<` |
| 0x1400063A8 | .rdata | ascii | `memcpy` |
| 0x140007000 | .data | ascii | `halt` |
| 0x140007008 | .data | ascii | `push` |
| 0x140007010 | .data | ascii | `push16` |
| 0x140007018 | .data | ascii | `dup` |
| 0x14000701C | .data | ascii | `drop` |
| 0x140007024 | .data | ascii | `add` |
| 0x140007028 | .data | ascii | `sub` |
| 0x14000702C | .data | ascii | `mul` |
| 0x140007030 | .data | ascii | `div` |
| 0x140007034 | .data | ascii | `mod` |
| 0x140007038 | .data | ascii | `neg` |
| 0x14000703C | .data | ascii | `and` |
| 0x140007040 | .data | ascii | `or` |
| 0x140007044 | .data | ascii | `xor` |
| 0x140007048 | .data | ascii | `shl` |
| 0x14000704C | .data | ascii | `shr` |
| 0x140007050 | .data | ascii | `not` |
| 0x140007054 | .data | ascii | `lt` |
| 0x140007058 | .data | ascii | `eq` |
| 0x14000705C | .data | ascii | `jmp` |
| 0x140007060 | .data | ascii | `jz` |
| 0x140007064 | .data | ascii | `jnz` |
| 0x140007068 | .data | ascii | `load` |
| 0x140007070 | .data | ascii | `store` |
| 0x140007078 | .data | ascii | `print` |
| 0x140007080 | .data | ascii | `call` |
| 0x140007088 | .data | ascii | `ret` |
| 0x14000708C | .data | ascii | `swap` |
| 0x140007094 | .data | ascii | `over` |
| 0x14000709C | .data | ascii | `rot` |
| 0x1400070A0 | .data | ascii | `%llu` |
| 0x1400070A8 | .data | ascii | `asm` |
| 0x1400070AC | .data | ascii | `run` |
| 0x1400070B0 | .data | ascii | `ERR mem` |
| 0x1400070B8 | .data | ascii | `ERR mem` |
| 0x1400070C0 | .data | ascii | `ERR big` |
| 0x1400070C8 | .data | ascii | `ERR asm %d` |
| 0x1400070D8 | .data | ascii | `ERR mem` |
| 0x1400070E0 | .data | ascii | `ERR op` |
| 0x1400070E8 | .data | ascii | `ERR ip` |
| 0x1400070F0 | .data | ascii | `ERR stack` |
| 0x140007100 | .data | ascii | `ERR div` |
| 0x140007108 | .data | ascii | `ERR call` |
| 0x140007118 | .data | ascii | `ERR local` |
| 0x140007124 | .data | ascii | `ERR op` |
| 0x140007130 | .data | ascii | `ERR usage` |
| 0x1400071C1 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140005000  a05f0000 00000000 ba5f0000 00000000
140005010  d05f0000 00000000 e65f0000 00000000
140005020  00600000 00000000 16600000 00000000
140005030  34600000 00000000 46600000 00000000
140005040  00000000 00000000 68600000 00000000
140005050  72600000 00000000 8a600000 00000000
140005060  aa600000 00000000 c0600000 00000000
140005070  a6630000 00000000 00000000 00000000
140005080  fa600000 00000000 04610000 00000000
140005090  10610000 00000000 1a610000 00000000
1400050A0  24610000 00000000 2e610000 00000000
1400050B0  40610000 00000000 4a610000 00000000
1400050C0  52610000 00000000 5c610000 00000000
1400050D0  64610000 00000000 7e610000 00000000
1400050E0  86610000 00000000 f0600000 00000000
1400050F0  9a610000 00000000 a6610000 00000000
140005100  b8610000 00000000 c8610000 00000000
140005110  dc610000 00000000 f6610000 00000000
140005120  18620000 00000000 3a620000 00000000
140005130  46620000 00000000 54620000 00000000
140005140  5c620000 00000000 64620000 00000000
140005150  72620000 00000000 80620000 00000000
140005160  8e620000 00000000 98620000 00000000
140005170  a2620000 00000000 d0620000 00000000
140005180  e6620000 00000000 f6620000 00000000
140005190  06630000 00000000 18630000 00000000
1400051A0  34630000 00000000 50630000 00000000
1400051B0  68630000 00000000 76630000 00000000
1400051C0  8c630000 00000000 90610000 00000000
1400051D0  00000000 00000000 003c0040 01000000
1400051E0  003c0040 01000000 d0480040 01000000
1400051F0  f0480040 01000000 f0480040 01000000
140005200  00000000 00000000 b3480040 01000000
140005210  00000000 00000000 f02c0040 01000000
140005220  00000000 00000000 00000000 00000000
140005230  202c0040 01000000 e02c0040 01000000
140005240  00000000 00000000 00000000 00000000
140005250  00000000 00000000 00000000 00000000
140005260  00000000 00000000 00000000 00000000
140005270  00700040 01000000 00000000 00000000
140005280  08700040 01000000 01000000 01000000
140005290  10700040 01000000 02000000 02000000
1400052A0  18700040 01000000 03000000 00000000
1400052B0  1c700040 01000000 04000000 00000000
1400052C0  24700040 01000000 05000000 00000000
1400052D0  28700040 01000000 06000000 00000000
1400052E0  2c700040 01000000 07000000 00000000
1400052F0  30700040 01000000 08000000 00000000
140005300  34700040 01000000 09000000 00000000
140005310  38700040 01000000 0a000000 00000000
140005320  3c700040 01000000 0b000000 00000000
140005330  40700040 01000000 0c000000 00000000
140005340  44700040 01000000 0d000000 00000000
140005350  48700040 01000000 0e000000 00000000
140005360  4c700040 01000000 0f000000 00000000
140005370  50700040 01000000 10000000 00000000
140005380  54700040 01000000 11000000 00000000
140005390  58700040 01000000 12000000 00000000
1400053A0  5c700040 01000000 13000000 03000000
1400053B0  60700040 01000000 14000000 03000000
1400053C0  64700040 01000000 15000000 03000000
1400053D0  68700040 01000000 16000000 01000000
1400053E0  70700040 01000000 17000000 01000000
1400053F0  78700040 01000000 18000000 00000000
140005400  80700040 01000000 19000000 03000000
140005410  88700040 01000000 1a000000 00000000
140005420  8c700040 01000000 1b000000 00000000
140005430  94700040 01000000 1c000000 00000000
140005440  9c700040 01000000 1d000000 00000000
140005450  40010000 00000000 00000000 00000000
140005460  00000000 00000000 00000000 00000000
140005470  00000000 00000000 00000000 00000000
140005480  00000000 00000000 00000000 00000000
140005490  00000000 00000000 00000000 00000000
1400054A0  00000000 00000000 80710040 01000000
1400054B0  00000000 00000000 00000000 00000000
1400054C0  d8510040 01000000 e8510040 01000000
1400054D0  00000000 00000000 00000000 00000000
1400054E0  00010000 00000000 00000000 00000000
1400054F0  00000000 00000000 00000000 00000000
140005500  00000000 00000000 00000000 00000000
140005510  00000000 00000000 00000000 00000000
140005520  00000000 00000000 00000000 00000000
140005530  00000000 00000000 00000000 00000000
140005540  00000000 00000000 00000000 00000000
140005550  00570040 01000000 00000000 00000000
140005560  00000000 00000000 e0510040 01000000
140005570  f0510040 01000000 f8510040 01000000
140005580  00520040 01000000 08520040 01000000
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
140005700  18000000 03800380 18570000 30000000
140005710  48570000 20000000 30310000 77310000
140005720  27350000 1e3c0000 253e0000 50400000
140005730  7f430000 95430000 07440000 72440000
140005740  f2440000 1a450000 00100000 a0360000
140005750  d0460000 46000000 60480000 53000000
140005760  00490000 6d000000 00000000 00000000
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
140005940  00000000 00000000 00000000 00000000
140005950  00000000 00000000 00000000 00000000
140005960  00000000 00000000 00000000 00000000
140005970  00000000 00000000 00000000 00000000
140005980  00000000 00000000 00000000 00000000
140005990  00000000 00000000 00000000 00000000
1400059A0  00000000 00000000 00000000 00000000
1400059B0  00000000 00000000 00000000 00000000
1400059C0  00000000 00000000 00000000 00000000
1400059D0  00000000 00000000 00000000 00000000
1400059E0  00000000 00000000 00000000 00000000
1400059F0  00000000 00000000 00000000 00000000
140005A00  00000000 00000000 00000000 00000000
140005A10  00000000 00000000 00000000 00000000
140005A20  00000000 00000000 00000000 00000000
140005A30  00000000 00000000 00000000 00000000
140005A40  00000000 00000000 00000000 00000000
140005A50  00000000 00000000 00000000 00000000
140005A60  00000000 00000000 00000000 00000000
140005A70  00000000 00000000 00000000 00000000
140005A80  00000000 00000000 00000000 00000000
140005A90  00000000 00000000 00000000 00000000
140005AA0  00000000 00000000 00000000 00000000
140005AB0  00000000 00000000 011b0200 1b014d01
140005AC0  011b0200 1b018501 01090100 09620000
140005AD0  010e0100 0e620000 01170100 17620000
140005AE0  01090100 09620000 01180100 18620000
140005AF0  01180100 18620000 01090100 09a20000
140005B00  010e0100 0e420000 01100200 10011100
140005B10  01040100 04420000 01040100 04420000
140005B20  01040100 04420000 01040100 04420000
140005B30  01040100 04620000 01040100 04820000
140005B40  01040100 04420000 01040100 04420000
140005B50  01040100 04420000 09040100 04c20000
140005B60  4c470000 01000000 552d0000 9a2e0000
140005B70  00490000 9a2e0000 01060200 06320250
140005B80  01040100 04420000 01090100 09420000
140005B90  01090100 09620000 01090100 09820000
140005BA0  01090100 09620000 09090100 09a20000
140005BB0  4c470000 01000000 8f340000 f2340000
140005BC0  30490000 f2340000 01060200 06320250
140005BD0  01040100 04820000 01080100 08420000
140005BE0  01080100 08420000 010c0100 0c420000
140005BF0  010a0300 0ac20670 05600000 01170100
140005C00  17620000 01040100 04420000 01040100
140005C10  04420000 01040100 04420000 01040100
140005C20  04420000 01040100 04420000 01040100
140005C30  04420000 01090100 09420000 010e0100
140005C40  0e620000 01040100 04620000 01060200
140005C50  06720270 01040100 04420000 01040100
140005C60  04420000 01040100 04620000 01040100
140005C70  04220000 01090300 09011400 02700000
140005C80  01040100 04620000 01040100 04420000
140005C90  01040100 04420000 01090100 09620000
140005CA0  010a0400 0a340600 0a320670 010a0400
140005CB0  0a340600 0a320670 01090100 09220000
140005CC0  01090100 09420000 01090100 09220000
140005CD0  01040100 04620000 01090100 09420000
140005CE0  01090100 09620000 01090100 09620000
140005CF0  01090100 09420000 01090100 09420000
140005D00  01090100 09420000 01090100 09420000
140005D10  01130100 13420000 01130100 13420000
140005D20  01130100 13420000 01130100 13420000
140005D30  01130100 13420000 19150200 06b20230
140005D40  60450000 50000000 01040100 04220000
140005D50  01000000 00000000 01000000 01130100
140005D60  13a20000 01180100 18420000 00000000
140005D70  01000000 c85d0000 00000000 00000000
140005D80  5a600000 00500000 105e0000 00000000
140005D90  00000000 de600000 48500000 485e0000
140005DA0  00000000 00000000 98630000 80500000
140005DB0  00000000 00000000 00000000 00000000
140005DC0  00000000 00000000 a05f0000 00000000
140005DD0  ba5f0000 00000000 d05f0000 00000000
140005DE0  e65f0000 00000000 00600000 00000000
140005DF0  16600000 00000000 34600000 00000000
140005E00  46600000 00000000 00000000 00000000
140005E10  68600000 00000000 72600000 00000000
140005E20  8a600000 00000000 aa600000 00000000
140005E30  c0600000 00000000 a6630000 00000000
140005E40  00000000 00000000 fa600000 00000000
140005E50  04610000 00000000 10610000 00000000
140005E60  1a610000 00000000 24610000 00000000
140005E70  2e610000 00000000 40610000 00000000
140005E80  4a610000 00000000 52610000 00000000
140005E90  5c610000 00000000 64610000 00000000
140005EA0  7e610000 00000000 86610000 00000000
140005EB0  f0600000 00000000 9a610000 00000000
140005EC0  a6610000 00000000 b8610000 00000000
140005ED0  c8610000 00000000 dc610000 00000000
140005EE0  f6610000 00000000 18620000 00000000
140005EF0  3a620000 00000000 46620000 00000000
140005F00  54620000 00000000 5c620000 00000000
140005F10  64620000 00000000 72620000 00000000
140005F20  80620000 00000000 8e620000 00000000
140005F30  98620000 00000000 a2620000 00000000
140005F40  d0620000 00000000 e6620000 00000000
140005F50  f6620000 00000000 06630000 00000000
140005F60  18630000 00000000 34630000 00000000
140005F70  50630000 00000000 68630000 00000000
140005F80  76630000 00000000 8c630000 00000000
140005F90  90610000 00000000 00000000 00000000
140005FA0  80045175 65727950 6572666f 726d616e
140005FB0  6365436f 756e7465 72004102 47657443
140005FC0  75727265 6e745072 6f636573 73496400
140005FD0  45024765 74437572 72656e74 54687265
140005FE0  61644964 00001903 47657453 79737465
140005FF0  6d54696d 65417346 696c6554 696d6500
140006000  9903496e 69746961 6c697a65 534c6973
140006010  74486561 6400b705 53657455 6e68616e
140006020  646c6564 45786365 7074696f 6e46696c
140006030  74657200 00034765 74537461 72747570
140006040  496e666f 5700a402 4765744d 6f64756c
140006050  6548616e 646c6557 00004b45 524e454c
140006060  33322e64 6c6c0000 40007374 72636872
140006070  00000800 5f5f435f 73706563 69666963
140006080  5f68616e 646c6572 00002500 5f5f7374
140006090  645f7479 70655f69 6e666f5f 64657374
1400060A0  726f795f 6c697374 00001b00 5f5f6375
1400060B0  7272656e 745f6578 63657074 696f6e00
1400060C0  1c005f5f 63757272 656e745f 65786365
1400060D0  7074696f 6e5f636f 6e746578 74005643
1400060E0  52554e54 494d4531 3430442e 646c6c00
1400060F0  9c046973 616c7068 61009b04 6973616c
140006100  6e756d00 43057374 72746f75 6c6c0000
140006110  29057374 72636d70 00002b05 73747263
140006120  70790000 31057374 726c656e 00003500
140006130  5f5f6163 72745f69 6f625f66 756e6300
140006140  05015f66 696c656e 6f008204 66726561
140006150  64008b04 66777269 74650000 fc047075
140006160  74730000 5c005f5f 73746469 6f5f636f
140006170  6d6d6f6e 5f766670 72696e74 66008404
140006180  66726565 0000d804 6d616c6c 6f630000
140006190  05057265 616c6c6f 6300d402 5f736574
1400061A0  6d6f6465 0000c302 5f736568 5f66696c
1400061B0  7465725f 65786500 c6025f73 65745f61
1400061C0  70705f74 79706500 5b005f5f 73657475
1400061D0  7365726d 61746865 72720000 b6005f63
1400061E0  6f6e6669 67757265 5f6e6172 726f775f
1400061F0  61726776 00007101 5f696e69 7469616c
140006200  697a655f 6e617272 6f775f65 6e766972
140006210  6f6e6d65 6e740000 3d015f67 65745f69
140006220  6e697469 616c5f6e 6172726f 775f656e
140006230  7669726f 6e6d656e 74007401 5f696e69
140006240  74746572 6d007501 5f696e69 74746572
140006250  6d5f6500 50046578 69740000 ea005f65
140006260  78697400 cb025f73 65745f66 6d6f6465
140006270  00004900 5f5f705f 5f5f6172 67630000
140006280  4a005f5f 705f5f5f 61726776 0000a400
140006290  5f636578 69740000 9f005f63 5f657869
1400062A0  7400b602 5f726567 69737465 725f7468
1400062B0  72656164 5f6c6f63 616c5f65 78655f61
1400062C0  74657869 745f6361 6c6c6261 636b0000
1400062D0  b5005f63 6f6e6669 67746872 6561646c
1400062E0  6f63616c 6500ce02 5f736574 5f6e6577
1400062F0  5f6d6f64 65004d00 5f5f705f 5f636f6d
140006300  6d6f6465 0000c202 5f736568 5f66696c
140006310  7465725f 646c6c00 72015f69 6e697469
140006320  616c697a 655f6f6e 65786974 5f746162
140006330  6c650000 b5025f72 65676973 7465725f
140006340  6f6e6578 69745f66 756e6374 696f6e00
140006350  e5005f65 78656375 74655f6f 6e657869
140006360  745f7461 626c6500 c2005f63 72745f61
140006370  74657869 7400c100 5f637274 5f61745f
140006380  71756963 6b5f6578 69740000 4b057465
140006390  726d696e 61746500 75637274 62617365
1400063A0  642e646c 6c003c00 6d656d63 70790000
~~~

.data
~~~
140007000  68616c74 00000000 70757368 00000000
140007010  70757368 31360000 64757000 64726f70
140007020  00000000 61646400 73756200 6d756c00
140007030  64697600 6d6f6400 6e656700 616e6400
140007040  6f720000 786f7200 73686c00 73687200
140007050  6e6f7400 6c740000 65710000 6a6d7000
140007060  6a7a0000 6a6e7a00 6c6f6164 00000000
140007070  73746f72 65000000 7072696e 74000000
140007080  63616c6c 00000000 72657400 73776170
140007090  00000000 6f766572 00000000 726f7400
1400070A0  256c6c75 0a000000 61736d00 72756e00
1400070B0  45525220 6d656d00 45525220 6d656d00
1400070C0  45525220 62696700 45525220 61736d20
1400070D0  25640a00 00000000 45525220 6d656d00
1400070E0  45525220 6f700000 45525220 69700000
1400070F0  45525220 73746163 6b000000 00000000
140007100  45525220 64697600 45525220 63616c6c
140007110  00000000 00000000 45525220 6c6f6361
140007120  6c000000 45525220 6f700000 00000000
140007130  45525220 75736167 65000000 ffffffff
140007140  01000000 00000000 01000000 02000000
140007150  00000800 00000000 00000002 00000000
140007160  ffffffff ffffffff 00000000 00000000
140007170  00000000 00000000 00000000 00000000
140007180  32a2df2d 992b0000 00000000 00000000
140007190  00000000 00000000 00000000 00000000
1400071A0  00000000 00000000 00000000 00000000
1400071B0  00000000 00000000 00000000 00000000
1400071C0  cd5d20d2 66d4ffff 00000000 00000000
1400071D0  01000000 00000000 00000000 00000000
1400071E0  00000000 00000000 00000000 00000000
1400071F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140005270 -> 140007000 "halt"  00000000 00000000
140005280 -> 140007008 "push"  01000000 01000000
140005290 -> 140007010 "push16"  02000000 02000000
1400052A0 -> 140007018 "dup"  03000000 00000000
1400052B0 -> 14000701C "drop"  04000000 00000000
1400052C0 -> 140007024 "add"  05000000 00000000
1400052D0 -> 140007028 "sub"  06000000 00000000
1400052E0 -> 14000702C "mul"  07000000 00000000
1400052F0 -> 140007030 "div"  08000000 00000000
140005300 -> 140007034 "mod"  09000000 00000000
140005310 -> 140007038 "neg"  0a000000 00000000
140005320 -> 14000703C "and"  0b000000 00000000
140005330 -> 140007040 "or"  0c000000 00000000
140005340 -> 140007044 "xor"  0d000000 00000000
140005350 -> 140007048 "shl"  0e000000 00000000
140005360 -> 14000704C "shr"  0f000000 00000000
140005370 -> 140007050 "not"  10000000 00000000
140005380 -> 140007054 "lt"  11000000 00000000
140005390 -> 140007058 "eq"  12000000 00000000
1400053A0 -> 14000705C "jmp"  13000000 03000000
1400053B0 -> 140007060 "jz"  14000000 03000000
1400053C0 -> 140007064 "jnz"  15000000 03000000
1400053D0 -> 140007068 "load"  16000000 01000000
1400053E0 -> 140007070 "store"  17000000 01000000
1400053F0 -> 140007078 "print"  18000000 00000000
140005400 -> 140007080 "call"  19000000 03000000
140005410 -> 140007088 "ret"  1a000000 00000000
140005420 -> 14000708C "swap"  1b000000 00000000
140005430 -> 140007094 "over"  1c000000 00000000
140005440 -> 14000709C "rot"  1d000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400027B8  int 3
1400027B9  int 3
1400027BA  int 3
1400027BB  int 3
1400027BC  int 3
1400027BD  int 3
1400027BE  int 3
1400027BF  int 3
1400027C0  mov qword ptr [rsp+10h],rdx
1400027C5  mov qword ptr [rsp+8],rcx
1400027CA  sub rsp,28h
1400027CE  mov rdx,qword ptr [rsp+38h]
1400027D3  lea rcx,[00000001400070A0h]
1400027DA  call 0000000140002BC0

140002930  jne 0000000140002988
140002932  cmp dword ptr [rsp+3Ch],0
140002937  jne 0000000140002940
140002939  cmp dword ptr [rsp+38h],0
14000293E  je 0000000140002988
140002940  cmp dword ptr [rsp+38h],0
140002945  je 0000000140002957
140002947  lea rcx,[00000001400070C0h]
14000294E  call qword ptr [00000001400050C8h]
140002954  nop
140002955  jmp 0000000140002968
140002957  mov edx,dword ptr [rsp+3Ch]
14000295B  lea rcx,[00000001400070C8h]
140002962  call 0000000140002BC0
~~~

---

## CLI contract

# p02_vm — CLI contract

    p02_vm asm
    p02_vm run

`asm` reads text from stdin and writes raw bytecode to stdout. Each line can
contain a label ending in `:`, a lowercase mnemonic and an optional operand.
Operands are integers or labels. Comments start with `;` or `#`.
`run` reads bytecode and prints unsigned decimal integers, one per line.

Exit 0 on success. Errors go to stdout.

- 2 for `ERR usage`, `ERR asm <line>`, `ERR big`, `ERR op` or `ERR local`
- 3 for `ERR mem`
- 4 for `ERR ip`
- 5 for `ERR stack` or `ERR call`
- 6 for `ERR div`

Example: `asm` with the following input prints `ERR asm 2` and exits 2.

    push 1
    frobnicate
    halt

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p02_vm
 * variant: B0
 * binary_sha256: d8a470dbb44bb566dd065625090f0187c9504fd93e1c0a0489d0b8c361097220
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=2679) ----

undefined8 FUN_140001000(longlong param_1,ulonglong param_2,undefined *param_3,undefined8 param_4)

{
  char cVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  bool bVar5;
  uint local_a48;
  ulonglong local_a40;
  uint local_a38;
  ulonglong local_a20;
  int local_a18;
  uint local_a08;
  uint local_a04;
  ulonglong local_9e8;
  ulonglong local_9e0;
  ulonglong auStack_988 [16];
  ulonglong auStack_908 [256];
  uint auStack_108 [66];
  
  local_a48 = 0;
  local_a38 = 0;
  local_a40 = 0;
  for (local_a18 = 0; local_a18 < 0x10; local_a18 = local_a18 + 1) {
    auStack_988[local_a18] = 0;
  }
  do {
    if (param_2 <= local_a40) {
      return 1;
    }
    cVar1 = *(char *)(param_1 + local_a40);
    uVar4 = local_a40 + 1;
    switch(cVar1) {
    case '\0':
      return 0;
    case '\x01':
      if (param_2 < local_a40 + 2) {
        return 1;
      }
      if (0xff < local_a48) {
        return 2;
      }
      auStack_908[local_a48] = (ulonglong)*(byte *)(param_1 + uVar4);
      local_a48 = local_a48 + 1;
      local_a40 = local_a40 + 2;
      break;
    case '\x02':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      if (0xff < local_a48) {
        return 2;
      }
      auStack_908[local_a48] =
           (ulonglong)
           CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      local_a48 = local_a48 + 1;
      local_a40 = local_a40 + 3;
      break;
    case '\x03':
      if ((local_a48 == 0) || (0xff < local_a48)) {
        return 2;
      }
      auStack_908[local_a48] = auStack_908[local_a48 - 1];
      local_a48 = local_a48 + 1;
      local_a40 = uVar4;
      break;
    case '\x04':
      if (local_a48 == 0) {
        return 2;
      }
      local_a48 = local_a48 - 1;
      local_a40 = uVar4;
      break;
    case '\x05':
    case '\x06':
    case '\a':
    case '\b':
    case '\t':
    case '\v':
    case '\f':
    case '\r':
    case '\x0e':
    case '\x0f':
    case '\x11':
    case '\x12':
      if (local_a48 < 2) {
        return 2;
      }
      local_a20 = auStack_908[local_a48 - 1];
      local_9e0 = auStack_908[local_a48 - 2];
      switch(cVar1) {
      case '\x05':
        local_a20 = local_9e0 + local_a20;
        break;
      case '\x06':
        local_a20 = local_9e0 - local_a20;
        break;
      case '\a':
        local_a20 = local_9e0 * local_a20;
        break;
      case '\b':
        if (local_a20 == 0) {
          return 3;
        }
        local_a20 = local_9e0 / local_a20;
        break;
      case '\t':
        if (local_a20 == 0) {
          return 3;
        }
        local_a20 = local_9e0 % local_a20;
        break;
      default:
        local_a04 = (uint)(local_9e0 == local_a20);
        local_a20 = (ulonglong)(int)local_a04;
        break;
      case '\v':
        local_a20 = local_9e0 & local_a20;
        break;
      case '\f':
        local_a20 = local_9e0 | local_a20;
        break;
      case '\r':
        local_a20 = local_9e0 ^ local_a20;
        break;
      case '\x0e':
        if (local_a20 < 0x40) {
          local_9e8 = local_9e0 << ((byte)local_a20 & 0x3f);
        }
        else {
          local_9e8 = 0;
        }
        local_a20 = local_9e8;
        break;
      case '\x0f':
        if (local_a20 < 0x40) {
          local_9e0 = local_9e0 >> ((byte)local_a20 & 0x3f);
        }
        else {
          local_9e0 = 0;
        }
        local_a20 = local_9e0;
        break;
      case '\x11':
        local_a08 = (uint)(local_9e0 < local_a20);
        local_a20 = (ulonglong)(int)local_a08;
      }
      auStack_908[local_a48 - 2] = local_a20;
      local_a48 = local_a48 - 1;
      local_a40 = uVar4;
      break;
    case '\n':
      if (local_a48 == 0) {
        return 2;
      }
      auStack_908[local_a48 - 1] = -auStack_908[local_a48 - 1];
      local_a40 = uVar4;
      break;
    case '\x10':
      if (local_a48 == 0) {
        return 2;
      }
      auStack_908[local_a48 - 1] = ~auStack_908[local_a48 - 1];
      local_a40 = uVar4;
      break;
    case '\x13':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      local_a40 = (ulonglong)
                  CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      if (param_2 < local_a40) {
        return 1;
      }
      break;
    case '\x14':
    case '\x15':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      uVar4 = (ulonglong)
              CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      if (local_a48 == 0) {
        return 2;
      }
      local_a48 = local_a48 - 1;
      if (cVar1 == '\x14') {
        bVar5 = auStack_908[local_a48] != 0;
      }
      else {
        bVar5 = auStack_908[local_a48] == 0;
      }
      local_a40 = local_a40 + 3;
      if ((!bVar5) && (local_a40 = uVar4, param_2 < uVar4)) {
        return 1;
      }
      break;
    case '\x16':
      if (param_2 < local_a40 + 2) {
        return 1;
      }
      if (0xf < *(byte *)(param_1 + uVar4)) {
        return 5;
      }
      if (0xff < local_a48) {
        return 2;
      }
      auStack_908[local_a48] = auStack_988[(uint)*(byte *)(param_1 + uVar4)];
      local_a48 = local_a48 + 1;
      local_a40 = local_a40 + 2;
      break;
    case '\x17':
      if (param_2 < local_a40 + 2) {
        return 1;
      }
      if (0xf < *(byte *)(param_1 + uVar4)) {
        return 5;
      }
      if (local_a48 == 0) {
        return 2;
      }
      local_a48 = local_a48 - 1;
      auStack_988[(uint)*(byte *)(param_1 + uVar4)] = auStack_908[local_a48];
      local_a40 = local_a40 + 2;
      break;
    case '\x18':
      if (local_a48 == 0) {
        return 2;
      }
      if (param_3 != (undefined *)0x0) {
        (*(code *)param_3)(param_4);
      }
      local_a48 = local_a48 - 1;
      local_a40 = uVar4;
      break;
    case '\x19':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      uVar4 = (ulonglong)
              CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      local_a40._0_4_ = (int)local_a40 + 3;
      if (param_2 < uVar4) {
        return 1;
      }
      if (0x3f < local_a38) {
        return 4;
      }
      auStack_108[local_a38] = (uint)local_a40;
      local_a38 = local_a38 + 1;
      local_a40 = uVar4;
      break;
    case '\x1a':
      if (local_a38 == 0) {
        return 4;
      }
      local_a38 = local_a38 - 1;
      local_a40 = (ulonglong)auStack_108[local_a38];
      break;
    case '\x1b':
      if (local_a48 < 2) {
        return 2;
      }
      uVar2 = auStack_908[local_a48 - 1];
      auStack_908[local_a48 - 1] = auStack_908[local_a48 - 2];
      auStack_908[local_a48 - 2] = uVar2;
      local_a40 = uVar4;
      break;
    case '\x1c':
      if ((local_a48 < 2) || (0xff < local_a48)) {
        return 2;
      }
      auStack_908[local_a48] = auStack_908[local_a48 - 2];
      local_a48 = local_a48 + 1;
      local_a40 = uVar4;
      break;
    case '\x1d':
      if (local_a48 < 3) {
        return 2;
      }
      uVar2 = auStack_908[local_a48 - 3];
      uVar3 = auStack_908[local_a48 - 1];
      auStack_908[local_a48 - 3] = auStack_908[local_a48 - 2];
      auStack_908[local_a48 - 2] = uVar3;
      auStack_908[local_a48 - 1] = uVar2;
      local_a40 = uVar4;
      break;
    default:
      return 6;
    }
  } while( true );
}

// ---- 0x140001B30 FUN_140001b30 (size=2125) ----

uint FUN_140001b30(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4,
                  int *param_5,undefined4 *param_6)

{
  undefined1 uVar1;
  int iVar2;
  undefined8 uVar3;
  size_t sVar4;
  uint local_c08;
  int local_c04;
  int local_c00;
  byte *local_bf8;
  int local_bec;
  int local_be8;
  int local_be4;
  ulonglong local_be0;
  uint local_bd8 [2];
  ulonglong local_bd0;
  byte *local_bc8;
  longlong local_bc0;
  ulonglong local_bb8;
  ulonglong local_bb0;
  int local_ba8;
  int local_ba4;
  char *local_ba0;
  ulonglong local_b98;
  byte *local_b90;
  char local_b88 [256];
  char local_a88 [24];
  uint auStack_a70 [668];
  
  local_bec = 0;
  *param_5 = 0;
  *param_6 = 0;
  local_be8 = 0;
LAB_140001b83:
  if (1 < local_be8) {
    return local_c08;
  }
  local_bd0 = 0;
  local_c04 = 0;
  local_c08 = 0;
LAB_140001ba7:
  do {
    if (param_2 <= local_bd0) break;
    local_bb8 = 0;
    local_c00 = -1;
    local_be0 = 0;
    local_bd8[0] = 0;
    local_bc0 = 0;
    local_c04 = local_c04 + 1;
    for (; (local_bd0 < param_2 && (*(char *)(param_1 + local_bd0) != '\n'));
        local_bd0 = local_bd0 + 1) {
      if (0xff < local_bb8 + 1) {
        *param_5 = local_c04;
        return 0;
      }
      local_b88[local_bb8] = *(char *)(param_1 + local_bd0);
      local_bb8 = local_bb8 + 1;
    }
    if (local_bd0 < param_2) {
      local_bd0 = local_bd0 + 1;
    }
    local_b88[local_bb8] = '\0';
    for (local_bb0 = 0; local_bb0 < local_bb8; local_bb0 = local_bb0 + 1) {
      if ((local_b88[local_bb0] == ';') || (local_b88[local_bb0] == '#')) {
        local_b88[local_bb0] = '\0';
        break;
      }
    }
    local_bf8 = (byte *)FUN_1400025b0(local_b88);
    if (*local_bf8 != 0) {
      local_ba0 = strchr((char *)local_bf8,0x3a);
      if (local_ba0 != (char *)0x0) {
        *local_ba0 = '\0';
        uVar3 = FUN_140002390(local_bf8);
        if (((int)uVar3 == 0) || (sVar4 = strlen((char *)local_bf8), 0x17 < sVar4)) {
          *param_5 = local_c04;
          return 0;
        }
        if (local_be8 == 0) {
          if (0x5f < local_bec) {
            *param_5 = local_c04;
            return 0;
          }
          strcpy(local_a88 + (longlong)local_bec * 0x1c,(char *)local_bf8);
          auStack_a70[(longlong)local_bec * 7] = local_c08;
          local_bec = local_bec + 1;
        }
        local_bf8 = (byte *)FUN_1400025b0(local_ba0 + 1);
        if (*local_bf8 == 0) goto LAB_140001ba7;
      }
      local_b90 = local_bf8;
      for (; ((*local_bf8 != 0 && (*local_bf8 != 0x20)) && (*local_bf8 != 9));
          local_bf8 = local_bf8 + 1) {
      }
      if (*local_bf8 == 0) {
        local_bc8 = local_bf8;
      }
      else {
        *local_bf8 = 0;
        local_bc8 = (byte *)FUN_1400025b0((char *)(local_bf8 + 1));
      }
      if (*local_bc8 == 0) {
        local_bc8 = (byte *)0x0;
      }
      for (local_be4 = 0; local_be4 < 0x1e; local_be4 = local_be4 + 1) {
        iVar2 = strcmp((char *)local_b90,(&PTR_DAT_140005270)[(longlong)local_be4 * 2]);
        if (iVar2 == 0) {
          local_c00 = local_be4;
          break;
        }
      }
      if (local_c00 < 0) {
        *param_5 = local_c04;
        return 0;
      }
      iVar2 = *(int *)(&DAT_14000527c + (longlong)local_c00 * 0x10);
      if (iVar2 == 0) {
        if (local_bc8 != (byte *)0x0) {
          *param_5 = local_c04;
          return 0;
        }
        local_bc0 = 1;
      }
      else if ((iVar2 == 1) || (iVar2 == 2)) {
        if ((local_bc8 == (byte *)0x0) ||
           (uVar3 = FUN_140002470((char *)local_bc8,&local_be0), (int)uVar3 == 0)) {
          *param_5 = local_c04;
          return 0;
        }
        if ((*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 1) ||
           (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 2)) {
          local_b98 = 0xffff;
        }
        else if (iVar2 == 1) {
          local_b98 = 0xf;
        }
        else {
          local_b98 = 0xffff;
        }
        if (local_b98 < local_be0) {
          *param_5 = local_c04;
          return 0;
        }
        if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 1) {
          if (local_be0 < 0x100) {
            local_ba8 = 2;
          }
          else {
            local_ba8 = 3;
          }
          local_bc0 = (longlong)local_ba8;
        }
        else if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 2) {
          local_bc0 = 3;
        }
        else {
          if (iVar2 == 1) {
            local_ba4 = 2;
          }
          else {
            local_ba4 = 3;
          }
          local_bc0 = (longlong)local_ba4;
        }
      }
      else {
        if ((local_bc8 == (byte *)0x0) || (uVar3 = FUN_140002390(local_bc8), (int)uVar3 == 0)) {
          *param_5 = local_c04;
          return 0;
        }
        if (local_be8 == 1) {
          uVar3 = FUN_140002520((longlong)local_a88,local_bec,(char *)local_bc8,local_bd8);
          if ((int)uVar3 == 0) {
            *param_5 = local_c04;
            return 0;
          }
          if (0xffff < local_bd8[0]) {
            *param_5 = local_c04;
            return 0;
          }
        }
        local_bc0 = 3;
      }
      if (local_be8 == 1) {
        if (param_4 < (ulonglong)local_c08 + local_bc0) {
          *param_6 = 1;
          *param_5 = local_c04;
          return 0;
        }
        *(undefined *)(param_3 + (ulonglong)local_c08) =
             (&DAT_140005278)[(longlong)local_c00 * 0x10];
        uVar1 = (undefined1)(local_be0 >> 8);
        if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 1) {
          if (local_bc0 == 2) {
            *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
          }
          else {
            *(undefined1 *)(param_3 + (ulonglong)local_c08) = 2;
            *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
            *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 2)) = uVar1;
          }
        }
        else if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 2) {
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 2)) = uVar1;
        }
        else if (iVar2 == 1) {
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
        }
        else if (iVar2 == 2) {
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 2)) = uVar1;
        }
        else {
          *(char *)(param_3 + (ulonglong)(local_c08 + 1)) = (char)local_bd8[0];
          *(char *)(param_3 + (ulonglong)(local_c08 + 2)) = (char)(local_bd8[0] >> 8);
        }
      }
      local_c08 = local_c08 + (int)local_bc0;
      if (0xffff < local_c08) {
        *param_5 = local_c04;
        return 0;
      }
    }
  } while( true );
  local_be8 = local_be8 + 1;
  goto LAB_140001b83;
}

// ---- 0x140002390 FUN_140002390 (size=213) ----

undefined8 FUN_140002390(byte *param_1)

{
  int iVar1;
  undefined8 uVar2;
  longlong local_18;
  
  if (*param_1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = isalpha((uint)*param_1);
    if ((iVar1 == 0) && (*param_1 != 0x5f)) {
      uVar2 = 0;
    }
    else {
      for (local_18 = 1; param_1[local_18] != 0; local_18 = local_18 + 1) {
        iVar1 = isalnum((uint)param_1[local_18]);
        if ((iVar1 == 0) && (param_1[local_18] != 0x5f)) {
          return 0;
        }
      }
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140002470 FUN_140002470 (size=170) ----

undefined8 FUN_140002470(char *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  char *local_18 [3];
  
  local_18[0] = (char *)0x0;
  if (((*param_1 == '\0') || (*param_1 == '-')) || (*param_1 == '+')) {
    uVar1 = 0;
  }
  else {
    uVar1 = strtoull(param_1,local_18,0);
    if ((local_18[0] == param_1) || (*local_18[0] != '\0')) {
      uVar1 = 0;
    }
    else {
      *param_2 = uVar1;
      uVar1 = 1;
    }
  }
  return uVar1;
}

// ---- 0x140002520 FUN_140002520 (size=131) ----

undefined8 FUN_140002520(longlong param_1,int param_2,char *param_3,undefined4 *param_4)

{
  int iVar1;
  int local_18;
  
  local_18 = 0;
  while( true ) {
    if (param_2 <= local_18) {
      return 0;
    }
    iVar1 = strcmp((char *)(param_1 + (longlong)local_18 * 0x1c),param_3);
    if (iVar1 == 0) break;
    local_18 = local_18 + 1;
  }
  *param_4 = *(undefined4 *)(param_1 + 0x18 + (longlong)local_18 * 0x1c);
  return 1;
}

// ---- 0x1400025B0 FUN_1400025b0 (size=239) ----

char * FUN_1400025b0(char *param_1)

{
  size_t sVar1;
  char *local_res8;
  char *local_18;
  
  for (local_res8 = param_1;
      (((*local_res8 == ' ' || (*local_res8 == '\t')) || (*local_res8 == '\r')) ||
      (*local_res8 == '\n')); local_res8 = local_res8 + 1) {
  }
  sVar1 = strlen(local_res8);
  for (local_18 = local_res8 + sVar1;
      (local_res8 < local_18 &&
      (((local_18[-1] == ' ' || (local_18[-1] == '\t')) ||
       ((local_18[-1] == '\r' || (local_18[-1] == '\n')))))); local_18 = local_18 + -1) {
  }
  *local_18 = '\0';
  return local_res8;
}

// ---- 0x1400026A0 FUN_1400026a0 (size=274) ----

void * FUN_1400026a0(size_t *param_1)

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

// ---- 0x1400027C0 FUN_1400027c0 (size=37) ----

void FUN_1400027c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  FUN_140002bc0(s__llu_1400070a0,param_2,param_3,param_4);
  return;
}

// ---- 0x1400027F0 FUN_1400027f0 (size=875) ----

undefined4 FUN_1400027f0(int param_1,longlong param_2)

{
  int iVar1;
  uint uVar2;
  FILE *pFVar3;
  void *pvVar4;
  undefined4 extraout_var;
  undefined8 uVar5;
  undefined4 local_58;
  int local_50;
  uint local_4c;
  char *local_48;
  int local_40;
  void *local_38;
  void *local_30;
  void *local_28;
  size_t local_20;
  size_t local_18;
  size_t local_10 [2];
  
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  if ((param_1 == 2) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_1400070a8), iVar1 == 0)) {
    local_20 = 0;
    local_38 = FUN_1400026a0(&local_20);
    local_4c = 0;
    local_50 = 0;
    if (local_38 == (void *)0x0) {
      puts(s_ERR_mem_1400070b0);
      return 3;
    }
    pvVar4 = malloc(0x10000);
    local_30 = pvVar4;
    if (pvVar4 == (void *)0x0) {
      free(local_38);
      puts(s_ERR_mem_1400070b8);
      return 3;
    }
    uVar5 = 0x10000;
    uVar2 = FUN_140001b30((longlong)local_38,local_20,(longlong)pvVar4,0x10000,(int *)&local_4c,
                          &local_50);
    local_18 = CONCAT44(extraout_var,uVar2);
    if ((local_18 == 0) && ((local_4c != 0 || (local_50 != 0)))) {
      if (local_50 == 0) {
        FUN_140002bc0(s_ERR_asm__d_1400070c8,(ulonglong)local_4c,pvVar4,uVar5);
      }
      else {
        puts(s_ERR_big_1400070c0);
      }
      free(local_38);
      free(local_30);
      return 2;
    }
    pFVar3 = (FILE *)__acrt_iob_func(1);
    fwrite(local_30,1,local_18,pFVar3);
    free(local_38);
    free(local_30);
    return 0;
  }
  if ((param_1 != 2) || (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_1400070ac), iVar1 != 0)) {
    puts(s_ERR_usage_140007130);
    return 2;
  }
  local_10[0] = 0;
  local_28 = FUN_1400026a0(local_10);
  if (local_28 == (void *)0x0) {
    puts(s_ERR_mem_1400070d8);
    return 3;
  }
  uVar5 = FUN_140001000((longlong)local_28,local_10[0],FUN_1400027c0,0);
  local_40 = (int)uVar5;
  free(local_28);
  if (local_40 != 0) {
    if (local_40 == 1) {
      local_48 = s_ERR_ip_1400070e8;
      local_58 = 4;
    }
    else if (local_40 == 2) {
      local_48 = s_ERR_stack_1400070f0;
      local_58 = 5;
    }
    else if (local_40 == 3) {
      local_48 = s_ERR_div_140007100;
      local_58 = 6;
    }
    else if (local_40 == 4) {
      local_48 = s_ERR_call_140007108;
      local_58 = 5;
    }
    else if (local_40 == 5) {
      local_48 = s_ERR_local_140007118;
      local_58 = 2;
    }
    else {
      local_48 = s_ERR_op_140007124;
      local_58 = 2;
    }
    puts(local_48);
    return local_58;
  }
  return 0;
}

// ---- 0x140002B60 FUN_140002b60 (size=8) ----

undefined * FUN_140002b60(void)

{
  return &DAT_140007268;
}

// ---- 0x140002B70 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_140002b60();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x140002BC0 FUN_140002bc0 (size=88) ----

int FUN_140002bc0(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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

// ---- 0x140002C20 FUN_140002c20 (size=188) ----

undefined8 FUN_140002c20(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_140002f50();
  FUN_140002f90();
  FUN_140002f70();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_140003b60();
  atexit(FUN_140003bb0);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140003820();
  bVar1 = FUN_1400038f0();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_1400037c0);
  }
  FUN_140003870();
  FUN_140003880();
  uVar5 = FUN_140003810();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_140003860();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_1400039d0();
  iVar3 = FUN_1400039c0();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140002CE0 FUN_140002ce0 (size=16) ----

undefined8 FUN_140002ce0(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002CF0 FUN_140002cf0 (size=27) ----

void FUN_140002cf0(void)

{
  ulonglong uVar1;
  
  FUN_140003a90();
  uVar1 = FUN_140003800();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002D10 __scrt_common_main (size=19) ----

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

// ---- 0x140002D30 __scrt_common_main_seh (size=366) ----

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
  if (DAT_1400071e0 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_1400071e0 == 0) {
    DAT_1400071e0 = 1;
    iVar2 = _initterm_e(&DAT_140005228,&DAT_140005240);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_140005210);
    DAT_1400071e0 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_140003920();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_140003930();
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

// ---- 0x140002EE0 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_1400037d0();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140002F00 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140002F10 invoke_main (size=62) ----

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
  iVar2 = FUN_1400027f0(*piVar4,lVar1);
  return iVar2;
}

// ---- 0x140002F50 FUN_140002f50 (size=20) ----

void FUN_140002f50(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x140002F70 FUN_140002f70 (size=29) ----

void FUN_140002f70(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_1400037e0();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140002F90 FUN_140002f90 (size=22) ----

void FUN_140002f90(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_1400037f0();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140002FB0 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140002FD0 find_pe_section (size=198) ----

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

// ---- 0x1400030A0 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x140003130 FUN_140003130 (size=10) ----

void ** FUN_140003130(void)

{
  return &ExceptionList;
}

// ---- 0x140003140 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_140003130();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_1400071e8 != (void *)0x0) {
        pvVar5 = DAT_1400071e8;
        pvVar1 = DAT_1400071e8;
      }
      DAT_1400071e8 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x1400031B0 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_140004040();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x1400031E0 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140003200 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140004870();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140004870();
    if (cVar1 == '\0') {
      FUN_140004880();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140003230 FUN_140003230 (size=21) ----

undefined1 FUN_140003230(void)

{
  FUN_140004880();
  FUN_140004880();
  return 1;
}

// ---- 0x140003250 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x1400032C0 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_1400048b0();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400071f8);
  }
  return;
}

// ---- 0x1400032F0 FUN_1400032f0 (size=22) ----

void FUN_1400032f0(void)

{
  FUN_1400048a0();
  FUN_1400048a0();
  return;
}

// ---- 0x140003310 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_1400071f0 = 1;
  }
  FUN_140004040();
  cVar1 = FUN_140004860();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140004860();
    if (cVar1 == '\0') {
      FUN_140004890();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140003360 __scrt_initialize_onexit_tables (size=261) ----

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
  undefined1 *puVar6;
  undefined8 *puVar7;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  if (DAT_1400071f1 != '\0') {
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
    puVar6 = &DAT_1400071f8;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_140007210;
    puVar5 = &local_38;
    puVar7 = &DAT_140007210;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *(undefined1 *)puVar7 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar7 = (undefined8 *)((longlong)puVar7 + 1);
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400071f8);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined8 *)_initialize_onexit_table(&DAT_140007210);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400071f1 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140003470 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140003500 __scrt_release_startup_lock (size=47) ----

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
  uVar1 = DAT_1400071e8;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_1400071e8 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140003530 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400071f0 == '\0') || (param_2 == '\0')) {
    FUN_140004890();
    FUN_140004890();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140003570 _onexit (size=123) ----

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
  if (_DAT_1400071f8 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400071f8,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x1400035F0 at_quick_exit (size=73) ----

/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (DAT_140007210 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_140007210,param_1);
  }
  return;
}

// ---- 0x140003640 atexit (size=51) ----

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

// ---- 0x140003680 __get_entropy (size=190) ----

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

// ---- 0x140003740 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_140007180 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_140007180 = local_18;
    _DAT_1400071c0 = ~local_18;
  }
  else {
    _DAT_1400071c0 = ~DAT_140007180;
  }
  return;
}

// ---- 0x1400037C0 FUN_1400037c0 (size=8) ----

undefined8 FUN_1400037c0(void)

{
  return 0;
}

// ---- 0x1400037D0 FUN_1400037d0 (size=6) ----

undefined8 FUN_1400037d0(void)

{
  return 1;
}

// ---- 0x1400037E0 FUN_1400037e0 (size=3) ----

undefined8 FUN_1400037e0(void)

{
  return 0;
}

// ---- 0x1400037F0 FUN_1400037f0 (size=6) ----

undefined8 FUN_1400037f0(void)

{
  return 0x4000;
}

// ---- 0x140003800 FUN_140003800 (size=3) ----

undefined8 FUN_140003800(void)

{
  return 0;
}

// ---- 0x140003810 FUN_140003810 (size=3) ----

undefined8 FUN_140003810(void)

{
  return 0;
}

// ---- 0x140003820 FUN_140003820 (size=23) ----

void FUN_140003820(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140007230);
  return;
}

// ---- 0x140003840 FUN_140003840 (size=22) ----

void FUN_140003840(void)

{
  __std_type_info_destroy_list(&DAT_140007230);
  return;
}

// ---- 0x140003860 FUN_140003860 (size=3) ----

undefined1 FUN_140003860(void)

{
  return 1;
}

// ---- 0x140003870 FUN_140003870 (size=3) ----

void FUN_140003870(void)

{
  return;
}

// ---- 0x140003880 FUN_140003880 (size=3) ----

void FUN_140003880(void)

{
  return;
}

// ---- 0x140003890 FUN_140003890 (size=8) ----

undefined * FUN_140003890(void)

{
  return &DAT_140007248;
}

// ---- 0x1400038A0 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002b60();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140003890();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400038F0 FUN_1400038f0 (size=37) ----

bool FUN_1400038f0(void)

{
  return DAT_140007140 == 0;
}

// ---- 0x140003920 FUN_140003920 (size=8) ----

undefined * FUN_140003920(void)

{
  return &DAT_140007278;
}

// ---- 0x140003930 FUN_140003930 (size=8) ----

undefined * FUN_140003930(void)

{
  return &DAT_140007270;
}

// ---- 0x140003950 __scrt_fastfail (size=13) ----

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

// ---- 0x140003960 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x1400039C0 FUN_1400039c0 (size=14) ----

void FUN_1400039c0(void)

{
  FUN_140003ab0();
  return;
}

// ---- 0x1400039D0 FUN_1400039d0 (size=3) ----

undefined8 FUN_1400039d0(void)

{
  return 0;
}

// ---- 0x1400039E0 __scrt_is_managed_app (size=166) ----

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

// ---- 0x140003A90 FUN_140003a90 (size=23) ----

void FUN_140003a90(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x140003AB0 FUN_140003ab0 (size=3) ----

undefined8 FUN_140003ab0(void)

{
  return 0;
}

// ---- 0x140003AC0 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x140003B60 FUN_140003b60 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003b80) */
/* WARNING: Removing unreachable block (ram,0x000140003b88) */
/* WARNING: Removing unreachable block (ram,0x000140003b8e) */

void FUN_140003b60(void)

{
  return;
}

// ---- 0x140003BB0 FUN_140003bb0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003bd0) */
/* WARNING: Removing unreachable block (ram,0x000140003bd8) */
/* WARNING: Removing unreachable block (ram,0x000140003bde) */

void FUN_140003bb0(void)

{
  return;
}

// ---- 0x140003C00 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003C10 FUN_140003c10 (size=30) ----

undefined8 FUN_140003c10(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x140003C30 FUN_140003c30 (size=24) ----

void FUN_140003c30(undefined8 *param_1)

{
  FUN_140003c10(param_1);
  return;
}

// ---- 0x140003C50 FUN_140003c50 (size=29) ----

void FUN_140003c50(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003da0(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x140003C70 FUN_140003c70 (size=35) ----

void FUN_140003c70(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003da0(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003CA0 FUN_140003ca0 (size=6) ----

void FUN_140003ca0(void)

{
  return;
}

// ---- 0x140003CB0 FUN_140003cb0 (size=39) ----

void FUN_140003cb0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003da0(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003ce0(param_1);
  }
  return;
}

// ---- 0x140003CE0 FUN_140003ce0 (size=49) ----

void FUN_140003ce0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003c30((undefined8 *)&DAT_140005200);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003D20 FUN_140003d20 (size=39) ----

void FUN_140003d20(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003da0(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003d50(param_1);
  }
  return;
}

// ---- 0x140003D50 FUN_140003d50 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003d50(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003c30(&DAT_140007258);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003DA0 FUN_140003da0 (size=107) ----

bool FUN_140003da0(undefined *param_1)

{
  return param_1 == &DAT_140005680;
}

// ---- 0x140003E10 FUN_140003e10 (size=37) ----

undefined8 FUN_140003e10(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140007258;
  LOCK();
  DAT_140007258 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x140003E40 FUN_140003e40 (size=63) ----

void FUN_140003e40(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003f80((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003da0(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003E80 FUN_140003e80 (size=69) ----

void FUN_140003e80(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003f80((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003da0(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140003EE0 FUN_140003ee0 (size=73) ----

void FUN_140003ee0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003f80((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003da0(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003ce0(param_1);
    }
  }
  return;
}

// ---- 0x140003F30 FUN_140003f30 (size=73) ----

void FUN_140003f30(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003f80((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003da0(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003d50(param_1);
    }
  }
  return;
}

// ---- 0x140003F80 FUN_140003f80 (size=105) ----

bool FUN_140003f80(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140005680 + param_2));
}

// ---- 0x140003FF0 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140003c30(&PTR__guard_check_icall_1400051d8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x140004040 FUN_140004040 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x0001400042da) */
/* WARNING: Removing unreachable block (ram,0x0001400042a5) */
/* WARNING: Removing unreachable block (ram,0x000140004237) */
/* WARNING: Removing unreachable block (ram,0x00014000413c) */
/* WARNING: Removing unreachable block (ram,0x000140004059) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140004040(void)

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
  
  local_18 = DAT_140007180 ^ (ulonglong)local_68;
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
    _DAT_140007150 = 0x8000;
    _DAT_140007158 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140007260 = DAT_140007260 | 1;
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
      DAT_140007260 = DAT_140007260 | 2;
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
  _DAT_140007148 = 1;
  DAT_14000714c = 2;
  uVar4 = DAT_140007160 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140007148 = 2;
    DAT_14000714c = 6;
    uVar4 = DAT_140007160 & 0xffffffffffffffee;
  }
  DAT_140007160 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140007148 = 3;
      uVar3 = DAT_14000714c | 8;
      uVar4 = DAT_140007160;
      if ((local_60 & 0x20) != 0) {
        _DAT_140007148 = 5;
        uVar3 = DAT_14000714c | 0x28;
        uVar4 = DAT_140007160 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140007148 = 6;
          uVar3 = DAT_14000714c | 0x68;
          uVar4 = DAT_140007160 & 0xffffffffffffffd9;
        }
      }
      DAT_140007160 = uVar4;
      DAT_14000714c = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_140007160 = DAT_140007160 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140007264 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_140007160 = DAT_140007160 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_140007160 = DAT_140007160 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_140007160 = DAT_140007160 & 0xffffffffffffff7f;
    }
  }
  FUN_1400046b0(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140004530 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_1400071d0 != 0;
}

// ---- 0x140004560 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x1400045A0 __GSHandlerCheckCommon (size=249) ----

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
  FUN_1400046b0(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x1400046B0 FUN_1400046b0 (size=43) ----

void FUN_1400046b0(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_140007180) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140004860 FUN_140004860 (size=3) ----

undefined1 FUN_140004860(void)

{
  return 1;
}

// ---- 0x140004870 FUN_140004870 (size=3) ----

undefined1 FUN_140004870(void)

{
  return 1;
}

// ---- 0x140004880 FUN_140004880 (size=3) ----

undefined1 FUN_140004880(void)

{
  return 1;
}

// ---- 0x140004890 FUN_140004890 (size=7) ----

undefined1 FUN_140004890(void)

{
  return 1;
}

// ---- 0x1400048A0 FUN_1400048a0 (size=7) ----

undefined1 FUN_1400048a0(void)

{
  return 1;
}

// ---- 0x1400048B0 FUN_1400048b0 (size=3) ----

undefined8 FUN_1400048b0(void)

{
  return 0;
}

// ---- 0x1400048D0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400048d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140004900 FUN_140004900 (size=47) ----

void FUN_140004900(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x140004930 FUN_140004930 (size=60) ----

undefined4 FUN_140004930(undefined8 param_1,longlong param_2)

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
