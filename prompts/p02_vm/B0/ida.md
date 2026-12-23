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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=2852) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, void (__fastcall *a3)(__int64, _QWORD), __int64 a4)
{
  unsigned int v5; // [rsp+20h] [rbp-A48h]
  unsigned int v6; // [rsp+20h] [rbp-A48h]
  unsigned int v7; // [rsp+20h] [rbp-A48h]
  unsigned __int64 v8; // [rsp+28h] [rbp-A40h]
  int v9; // [rsp+28h] [rbp-A40h]
  unsigned int v10; // [rsp+30h] [rbp-A38h]
  unsigned __int64 v11; // [rsp+38h] [rbp-A30h]
  unsigned __int64 v12; // [rsp+40h] [rbp-A28h]
  unsigned __int64 v13; // [rsp+48h] [rbp-A20h]
  int i; // [rsp+50h] [rbp-A18h]
  int v15; // [rsp+58h] [rbp-A10h]
  BOOL v16; // [rsp+70h] [rbp-9F8h]
  unsigned int v17; // [rsp+74h] [rbp-9F4h]
  unsigned int v18; // [rsp+78h] [rbp-9F0h]
  unsigned __int64 v19; // [rsp+80h] [rbp-9E8h]
  unsigned __int64 v20; // [rsp+88h] [rbp-9E0h]
  __int64 v21; // [rsp+90h] [rbp-9D8h]
  unsigned __int64 v22; // [rsp+98h] [rbp-9D0h]
  unsigned __int64 v23; // [rsp+A0h] [rbp-9C8h]
  __int64 v24; // [rsp+A8h] [rbp-9C0h]
  __int64 v25; // [rsp+B8h] [rbp-9B0h]
  __int64 v26; // [rsp+C8h] [rbp-9A0h]
  __int64 v27; // [rsp+D0h] [rbp-998h]
  _QWORD v28[305]; // [rsp+E0h] [rbp-988h]

  v5 = 0;
  v10 = 0;
  v8 = 0;
  for ( i = 0; i < 16; ++i )
    v28[i] = 0;
  while ( 2 )
  {
    if ( v8 >= a2 )
      return 1;
    v15 = *(unsigned __int8 *)(v8 + a1);
    ++v8;
    switch ( v15 )
    {
      case 0:
        return 0;
      case 1:
        if ( v8 + 1 > a2 )
          return 1;
        if ( v5 >= 0x100 )
          return 2;
        v28[v5++ + 16] = *(unsigned __int8 *)(v8 + a1);
        ++v8;
        continue;
      case 2:
        if ( v8 + 2 > a2 )
          return 1;
        v24 = *(unsigned __int16 *)(v8 + a1);
        v8 += 2LL;
        if ( v5 >= 0x100 )
          return 2;
        v28[v5++ + 16] = v24;
        continue;
      case 3:
        if ( v5 == 0 || v5 >= 0x100 )
          return 2;
        v28[v5 + 16] = v28[v5 + 15];
        ++v5;
        continue;
      case 4:
        if ( v5 == 0 )
          return 2;
        --v5;
        continue;
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 11:
      case 12:
      case 13:
      case 14:
      case 15:
      case 17:
      case 18:
        if ( v5 < 2 )
          return 2;
        v6 = v5 - 1;
        v11 = v28[v6 + 16];
        v7 = v6 - 1;
        v12 = v28[v7 + 16];
        switch ( v15 )
        {
          case 5:
            v13 = v11 + v12;
            goto LABEL_50;
          case 6:
            v13 = v12 - v11;
            goto LABEL_50;
          case 7:
            v13 = v11 * v12;
            goto LABEL_50;
          case 8:
            if ( v11 == 0 )
              return 3;
            v13 = v12 / v11;
            goto LABEL_50;
          case 9:
            if ( v11 == 0 )
              return 3;
            v13 = v12 % v11;
LABEL_50:
            v28[v7 + 16] = v13;
            v5 = v7 + 1;
            break;
          case 11:
            v13 = v11 & v12;
            goto LABEL_50;
          case 12:
            v13 = v11 | v12;
            goto LABEL_50;
          case 13:
            v13 = v11 ^ v12;
            goto LABEL_50;
          case 14:
            if ( v11 < 0x40 )
              v19 = v12 << v11;
            else
              v19 = 0;
            v13 = v19;
            goto LABEL_50;
          case 15:
            if ( v11 < 0x40 )
              v20 = v12 >> v11;
            else
              v20 = 0;
            v13 = v20;
            goto LABEL_50;
          case 17:
            v13 = v12 < v11;
            goto LABEL_50;
          default:
            v13 = v12 == v11;
            goto LABEL_50;
        }
        continue;
      case 10:
        if ( v5 == 0 )
          return 2;
        v28[v5 + 15] = -v28[v5 + 15];
        continue;
      case 16:
        if ( v5 == 0 )
          return 2;
        v28[v5 + 15] = ~v28[v5 + 15];
        continue;
      case 19:
        if ( v8 + 2 > a2 )
          return 1;
        v8 = *(unsigned __int16 *)(v8 + a1);
        if ( v8 <= a2 )
          continue;
        return 1;
      case 20:
      case 21:
        if ( v8 + 2 > a2 )
          return 1;
        v22 = *(unsigned __int16 *)(v8 + a1);
        v8 += 2LL;
        if ( v5 == 0 )
          return 2;
        v21 = v28[--v5 + 16];
        if ( v15 == 20 )
          v16 = v21 == 0;
        else
          v16 = v21 != 0;
        if ( !v16 )
          continue;
        if ( v22 > a2 )
          return 1;
        v8 = v22;
        continue;
      case 22:
        if ( v8 + 1 > a2 )
          return 1;
        v17 = *(unsigned __int8 *)(v8 + a1);
        ++v8;
        if ( v17 >= 0x10 )
          return 5;
        if ( v5 >= 0x100 )
          return 2;
        v28[v5++ + 16] = v28[v17];
        continue;
      case 23:
        if ( v8 + 1 > a2 )
          return 1;
        v18 = *(unsigned __int8 *)(v8 + a1);
        ++v8;
        if ( v18 >= 0x10 )
          return 5;
        if ( v5 == 0 )
          return 2;
        v28[v18] = v28[--v5 + 16];
        continue;
      case 24:
        if ( v5 == 0 )
          return 2;
        --v5;
        if ( a3 != nullptr )
          a3(a4, v28[v5 + 16]);
        continue;
      case 25:
        if ( v8 + 2 > a2 )
          return 1;
        v23 = *(unsigned __int16 *)(v8 + a1);
        v9 = v8 + 2;
        if ( v23 > a2 )
          return 1;
        if ( v10 >= 0x40 )
          return 4;
        *((_DWORD *)&v28[272] + v10++) = v9;
        v8 = v23;
        continue;
      case 26:
        if ( v10 == 0 )
          return 4;
        v8 = *((unsigned int *)&v28[272] + --v10);
        continue;
      case 27:
        if ( v5 < 2 )
          return 2;
        v25 = v28[v5 + 15];
        v28[v5 + 15] = v28[v5 + 14];
        v28[v5 + 14] = v25;
        continue;
      case 28:
        if ( v5 < 2 || v5 >= 0x100 )
          return 2;
        v28[v5 + 16] = v28[v5 + 14];
        ++v5;
        continue;
      case 29:
        if ( v5 >= 3 )
        {
          v27 = v28[v5 + 13];
          v26 = v28[v5 + 15];
          v28[v5 + 13] = v28[v5 + 14];
          v28[v5 + 14] = v26;
          v28[v5 + 15] = v27;
          continue;
        }
        return 2;
      default:
        return 6;
    }
  }
}

// ---- 0x140001B30 sub_140001B30 (size=2125) ----
__int64 __fastcall sub_140001B30(
        __int64 a1,
        unsigned __int64 a2,
        __int64 a3,
        unsigned __int64 a4,
        _DWORD *a5,
        _DWORD *a6)
{
  unsigned int v7; // [rsp+20h] [rbp-C08h]
  int v8; // [rsp+24h] [rbp-C04h]
  int v9; // [rsp+28h] [rbp-C00h]
  char *Str; // [rsp+30h] [rbp-BF8h]
  int v11; // [rsp+38h] [rbp-BF0h]
  int v12; // [rsp+3Ch] [rbp-BECh]
  int i; // [rsp+40h] [rbp-BE8h]
  int k; // [rsp+44h] [rbp-BE4h]
  unsigned __int64 v15; // [rsp+48h] [rbp-BE0h] BYREF
  unsigned int v16; // [rsp+50h] [rbp-BD8h] BYREF
  unsigned __int64 v17; // [rsp+58h] [rbp-BD0h]
  char *v18; // [rsp+60h] [rbp-BC8h]
  __int64 v19; // [rsp+68h] [rbp-BC0h]
  unsigned __int64 v20; // [rsp+70h] [rbp-BB8h]
  unsigned __int64 j; // [rsp+78h] [rbp-BB0h]
  int v22; // [rsp+80h] [rbp-BA8h]
  int v23; // [rsp+84h] [rbp-BA4h]
  char *v24; // [rsp+88h] [rbp-BA0h]
  unsigned __int64 v25; // [rsp+90h] [rbp-B98h]
  char *Str1; // [rsp+98h] [rbp-B90h]
  char v27[256]; // [rsp+A0h] [rbp-B88h] BYREF
  _DWORD Destination[674]; // [rsp+1A0h] [rbp-A88h] BYREF

  v12 = 0;
  *a5 = 0;
  *a6 = 0;
  for ( i = 0; i < 2; ++i )
  {
    v17 = 0;
    v8 = 0;
    v7 = 0;
    while ( v17 < a2 )
    {
      v20 = 0;
      v9 = -1;
      v15 = 0;
      v16 = 0;
      v19 = 0;
      ++v8;
      while ( v17 < a2 && *(_BYTE *)(v17 + a1) != 10 )
      {
        if ( v20 + 1 >= 0x100 )
        {
          *a5 = v8;
          return 0;
        }
        v27[v20++] = *(_BYTE *)(v17 + a1);
        ++v17;
      }
      if ( v17 < a2 )
        ++v17;
      v27[v20] = 0;
      for ( j = 0; j < v20; ++j )
      {
        if ( v27[j] == 59 || v27[j] == 35 )
        {
          v27[j] = 0;
          break;
        }
      }
      Str = (char *)sub_1400025B0(v27);
      if ( *Str != 0 )
      {
        v24 = strchr(Str, 58);
        if ( v24 == nullptr )
          goto LABEL_29;
        *v24 = 0;
        if ( (unsigned int)sub_140002390(Str) == 0 || strlen(Str) >= 0x18 )
        {
          *a5 = v8;
          return 0;
        }
        if ( i == 0 )
        {
          if ( v12 >= 96 )
          {
            *a5 = v8;
            return 0;
          }
          strcpy((char *)&Destination[7 * v12], Str);
          Destination[7 * v12++ + 6] = v7;
        }
        Str = (char *)sub_1400025B0(v24 + 1);
        if ( *Str != 0 )
        {
LABEL_29:
          Str1 = Str;
          while ( *Str != 0 && *Str != 32 && *Str != 9 )
            ++Str;
          if ( *Str != 0 )
          {
            *Str = 0;
            v18 = (char *)sub_1400025B0(Str + 1);
          }
          else
          {
            v18 = Str;
          }
          if ( *v18 == 0 )
            v18 = nullptr;
          for ( k = 0; k < 30; ++k )
          {
            if ( strcmp(Str1, (&off_140005270)[2 * k]) == 0 )
            {
              v9 = k;
              break;
            }
          }
          if ( v9 < 0 )
          {
            *a5 = v8;
            return 0;
          }
          v11 = *((_DWORD *)&off_140005270 + 4 * v9 + 3);
          if ( v11 != 0 )
          {
            if ( v11 == 1 || v11 == 2 )
            {
              if ( v18 == nullptr || (unsigned int)sub_140002470(v18, &v15) == 0 )
              {
                *a5 = v8;
                return 0;
              }
              if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 1 || LODWORD((&off_140005270)[2 * v9 + 1]) == 2 )
              {
                v25 = 0xFFFF;
              }
              else if ( v11 == 1 )
              {
                v25 = 15;
              }
              else
              {
                v25 = 0xFFFF;
              }
              if ( v15 > v25 )
              {
                *a5 = v8;
                return 0;
              }
              if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 1 )
              {
                if ( v15 > 0xFF )
                  v22 = 3;
                else
                  v22 = 2;
                v19 = v22;
              }
              else if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 2 )
              {
                v19 = 3;
              }
              else
              {
                if ( v11 == 1 )
                  v23 = 2;
                else
                  v23 = 3;
                v19 = v23;
              }
            }
            else
            {
              if ( v18 == nullptr || (unsigned int)sub_140002390(v18) == 0 )
              {
                *a5 = v8;
                return 0;
              }
              if ( i == 1 )
              {
                if ( (unsigned int)sub_140002520(Destination, (unsigned int)v12, v18, &v16) == 0 )
                {
                  *a5 = v8;
                  return 0;
                }
                if ( v16 > 0xFFFF )
                {
                  *a5 = v8;
                  return 0;
                }
              }
              v19 = 3;
            }
          }
          else
          {
            if ( v18 != nullptr )
            {
              *a5 = v8;
              return 0;
            }
            v19 = 1;
          }
          if ( i == 1 )
          {
            if ( v19 + (unsigned __int64)v7 > a4 )
            {
              *a6 = 1;
              *a5 = v8;
              return 0;
            }
            *(_BYTE *)(a3 + v7) = (&off_140005270)[2 * v9 + 1];
            if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 1 )
            {
              if ( v19 == 2 )
              {
                *(_BYTE *)(a3 + v7 + 1) = v15;
              }
              else
              {
                *(_BYTE *)(a3 + v7) = 2;
                *(_BYTE *)(a3 + v7 + 1) = v15;
                *(_BYTE *)(a3 + v7 + 2) = BYTE1(v15);
              }
            }
            else if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 2 )
            {
              *(_BYTE *)(a3 + v7 + 1) = v15;
              *(_BYTE *)(a3 + v7 + 2) = BYTE1(v15);
            }
            else if ( v11 == 1 )
            {
              *(_BYTE *)(a3 + v7 + 1) = v15;
            }
            else if ( v11 == 2 )
            {
              *(_BYTE *)(a3 + v7 + 1) = v15;
              *(_BYTE *)(a3 + v7 + 2) = BYTE1(v15);
            }
            else
            {
              *(_BYTE *)(a3 + v7 + 1) = v16;
              *(_BYTE *)(a3 + v7 + 2) = BYTE1(v16);
            }
          }
          v7 += v19;
          if ( v7 > 0xFFFF )
          {
            *a5 = v8;
            return 0;
          }
        }
      }
    }
  }
  return v7;
}

// ---- 0x140002390 sub_140002390 (size=213) ----
__int64 __fastcall sub_140002390(_BYTE *a1)
{
  __int64 i; // [rsp+20h] [rbp-18h]

  if ( *a1 == 0 )
    return 0;
  if ( isalpha((unsigned __int8)*a1) == 0 && *a1 != 95 )
    return 0;
  for ( i = 1; a1[i] != 0; ++i )
  {
    if ( isalnum((unsigned __int8)a1[i]) == 0 && a1[i] != 95 )
      return 0;
  }
  return 1;
}

// ---- 0x140002470 sub_140002470 (size=170) ----
__int64 __fastcall sub_140002470(const char *a1, unsigned __int64 *a2)
{
  char *EndPtr; // [rsp+20h] [rbp-18h] BYREF
  unsigned __int64 v4; // [rsp+28h] [rbp-10h]

  EndPtr = nullptr;
  if ( *a1 == 0 || *a1 == 45 || *a1 == 43 )
    return 0;
  v4 = strtoull(a1, &EndPtr, 0);
  if ( EndPtr == a1 || *EndPtr != 0 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140002520 sub_140002520 (size=131) ----
__int64 __fastcall sub_140002520(__int64 a1, int a2, const char *a3, _DWORD *a4)
{
  int i; // [rsp+20h] [rbp-18h]

  for ( i = 0; i < a2; ++i )
  {
    if ( strcmp((const char *)(28LL * i + a1), a3) == 0 )
    {
      *a4 = *(_DWORD *)(a1 + 28LL * i + 24);
      return 1;
    }
  }
  return 0;
}

// ---- 0x1400025B0 sub_1400025B0 (size=239) ----
const char *__fastcall sub_1400025B0(const char *a1)
{
  const char *i; // [rsp+20h] [rbp-18h]

  while ( *a1 == 32 || *a1 == 9 || *a1 == 13 || *a1 == 10 )
    ++a1;
  for ( i = &a1[strlen(a1)]; i > a1 && (*(i - 1) == 32 || *(i - 1) == 9 || *(i - 1) == 13 || *(i - 1) == 10); --i )
    ;
  *i = 0;
  return a1;
}

// ---- 0x1400026A0 sub_1400026A0 (size=274) ----
char *__fastcall sub_1400026A0(_QWORD *a1)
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

// ---- 0x1400027C0 sub_1400027C0 (size=37) ----
__int64 __fastcall sub_1400027C0(__int64 a1, __int64 a2)
{
  return sub_140002BC0("%llu\n", a2);
}

// ---- 0x1400027F0 sub_1400027F0 (size=875) ----
__int64 __fastcall sub_1400027F0(int a1, __int64 a2)
{
  FILE *v2; // rax
  int v3; // eax
  FILE *v4; // rax
  int v5; // eax
  FILE *v7; // rax
  unsigned int v8; // [rsp+30h] [rbp-58h]
  int v9; // [rsp+38h] [rbp-50h] BYREF
  int v10; // [rsp+3Ch] [rbp-4Ch] BYREF
  char *v11; // [rsp+40h] [rbp-48h]
  int v12; // [rsp+48h] [rbp-40h]
  void *Block; // [rsp+50h] [rbp-38h]
  void *Buffer; // [rsp+58h] [rbp-30h]
  void *v15; // [rsp+60h] [rbp-28h]
  unsigned __int64 v16; // [rsp+68h] [rbp-20h] BYREF
  size_t ElementCount; // [rsp+70h] [rbp-18h]
  unsigned __int64 v18; // [rsp+78h] [rbp-10h] BYREF

  v2 = __acrt_iob_func(0);
  v3 = _fileno(v2);
  _setmode(v3, 0x8000);
  v4 = __acrt_iob_func(1u);
  v5 = _fileno(v4);
  _setmode(v5, 0x8000);
  if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), Str2) == 0 )
  {
    v16 = 0;
    Block = sub_1400026A0(&v16);
    v10 = 0;
    v9 = 0;
    if ( Block != nullptr )
    {
      Buffer = malloc(0x10000u);
      if ( Buffer != nullptr )
      {
        ElementCount = sub_140001B30((__int64)Block, v16, (__int64)Buffer, 0x10000u, &v10, &v9);
        if ( ElementCount == 0 && (v10 != 0 || v9 != 0) )
        {
          if ( v9 != 0 )
            puts(aErrBig);
          else
            sub_140002BC0("ERR asm %d\n", v10);
          free(Block);
          free(Buffer);
          return 2;
        }
        else
        {
          v7 = __acrt_iob_func(1u);
          fwrite(Buffer, 1u, ElementCount, v7);
          free(Block);
          free(Buffer);
          return 0;
        }
      }
      else
      {
        free(Block);
        puts(aErrMem_0);
        return 3;
      }
    }
    else
    {
      puts(::Buffer);
      return 3;
    }
  }
  else if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), aRun) == 0 )
  {
    v18 = 0;
    v15 = sub_1400026A0(&v18);
    if ( v15 != nullptr )
    {
      v12 = sub_140001000((__int64)v15, v18, (void (__fastcall *)(__int64, _QWORD))sub_1400027C0, 0);
      free(v15);
      if ( v12 != 0 )
      {
        v11 = aErrOp;
        if ( v12 == 1 )
        {
          v11 = aErrIp;
          v8 = 4;
        }
        else if ( v12 == 2 )
        {
          v11 = aErrStack;
          v8 = 5;
        }
        else if ( v12 == 3 )
        {
          v11 = aErrDiv;
          v8 = 6;
        }
        else if ( v12 == 4 )
        {
          v11 = aErrCall;
          v8 = 5;
        }
        else
        {
          if ( v12 == 5 )
            v11 = aErrLocal;
          else
            v11 = aErrOp_0;
          v8 = 2;
        }
        puts(v11);
        return v8;
      }
      else
      {
        return 0;
      }
    }
    else
    {
      puts(aErrMem_1);
      return 3;
    }
  }
  else
  {
    puts(aErrUsage);
    return 2;
  }
}

// ---- 0x140002B60 sub_140002B60 (size=8) ----
void *sub_140002B60()
{
  return &unk_140007268;
}

// ---- 0x140002B70 sub_140002B70 (size=68) ----
int __fastcall sub_140002B70(FILE *a1, const char *a2, __crt_locale_pointers *a3, va_list a4)
{
  unsigned __int64 *v4; // rax

  v4 = (unsigned __int64 *)sub_140002B60();
  return __stdio_common_vfprintf(*v4, a1, a2, a3, a4);
}

// ---- 0x140002BC0 sub_140002BC0 (size=88) ----
__int64 sub_140002BC0(const char *a1, ...)
{
  FILE *v1; // rax
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, a1);
  v1 = __acrt_iob_func(1u);
  return (unsigned int)sub_140002B70(v1, a1, nullptr, va);
}

// ---- 0x140002C20 sub_140002C20 (size=188) ----
__int64 sub_140002C20()
{
  int v0; // eax

  sub_140002F50();
  sub_140002F90();
  sub_140002F70();
  if ( (unsigned __int8)sub_140003360(1) == 0 )
    _report_securityfailure(7);
  sub_140003B60();
  sub_140003640(sub_140003BB0);
  if ( (unsigned int)sub_140002EE0() != 0 )
    _report_securityfailure(7);
  sub_140003820();
  if ( (unsigned int)sub_1400038F0() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140003810();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_140003860() != 0 )
    sub_140002F00();
  sub_1400039D0();
  if ( (unsigned int)sub_1400039C0() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x140002CE0 sub_140002CE0 (size=16) ----
__int64 sub_140002CE0()
{
  sub_1400038A0();
  return 0;
}

// ---- 0x140002CF0 sub_140002CF0 (size=27) ----
int sub_140002CF0()
{
  int v0; // eax

  sub_140003A90();
  v0 = sub_140003800();
  return set_new_mode(v0);
}

// ---- 0x140002D30 sub_140002D30 (size=422) ----
__int64 sub_140002D30()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140003310(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_140003140();
  if ( dword_1400071E0 == 1 )
    _report_securityfailure(7);
  if ( dword_1400071E0 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_1400071E0 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_140005210, (_PVFV *)&qword_140005220);
    dword_1400071E0 = 2;
  }
  sub_140003500(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_140003920();
  if ( *v5 != nullptr && (unsigned __int8)sub_140003470(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_140003930();
  if ( *v6 != nullptr && (unsigned __int8)sub_140003470(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002F10();
  if ( (unsigned __int8)sub_1400039E0() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_140003530(v1, 0);
  return Code;
}

// ---- 0x140002EE0 sub_140002EE0 (size=21) ----
errno_t sub_140002EE0()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_1400037D0();
  return configure_narrow_argv(v0);
}

// ---- 0x140002F00 sub_140002F00 (size=14) ----
int sub_140002F00()
{
  return initialize_narrow_environment();
}

// ---- 0x140002F10 sub_140002F10 (size=62) ----
__int64 sub_140002F10()
{
  int v1; // [rsp+20h] [rbp-28h]
  char **v2; // [rsp+30h] [rbp-18h]

  get_initial_narrow_environment();
  v2 = *_p___argv();
  v1 = *_p___argc();
  return sub_1400027F0(v1, (__int64)v2);
}

// ---- 0x140002F50 sub_140002F50 (size=20) ----
void sub_140002F50()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002F70 sub_140002F70 (size=29) ----
int *sub_140002F70()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_1400037E0();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x140002F90 sub_140002F90 (size=22) ----
errno_t sub_140002F90()
{
  int v0; // eax

  v0 = sub_1400037F0();
  return set_fmode(v0);
}

// ---- 0x140002FD0 sub_140002FD0 (size=198) ----
__int64 __fastcall sub_140002FD0(__int64 a1, unsigned __int64 a2)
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

// ---- 0x1400030A0 sub_1400030A0 (size=138) ----
bool __fastcall sub_1400030A0(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x140003130 sub_140003130 (size=10) ----
_TEB *sub_140003130()
{
  return NtCurrentTeb();
}

// ---- 0x140003140 sub_140003140 (size=98) ----
char sub_140003140()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_140004530() == 0 )
    return 0;
  StackBase = sub_140003130()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_1400071E8, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x1400031B0 sub_1400031B0 (size=47) ----
char sub_1400031B0()
{
  if ( (unsigned int)sub_140004530() != 0 )
  {
    sub_140004040();
  }
  else
  {
    if ( sub_140002EE0() != 0 )
      return 0;
    sub_140002F00();
  }
  return 1;
}

// ---- 0x1400031E0 sub_1400031E0 (size=29) ----
bool sub_1400031E0()
{
  return (unsigned __int8)sub_140003360(0) != 0;
}

// ---- 0x140003200 sub_140003200 (size=48) ----
char sub_140003200()
{
  if ( (unsigned __int8)sub_140004870() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140004870() != 0 )
    return 1;
  sub_140004880();
  return 0;
}

// ---- 0x140003230 sub_140003230 (size=21) ----
char sub_140003230()
{
  sub_140004880();
  sub_140004880();
  return 1;
}

// ---- 0x140003250 sub_140003250 (size=102) ----
int __fastcall sub_140003250(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_140004530() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x1400032C0 sub_1400032C0 (size=48) ----
void sub_1400032C0()
{
  if ( (unsigned int)sub_140004530() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_1400048B0() == 0 )
  {
    cexit();
  }
}

// ---- 0x1400032F0 sub_1400032F0 (size=22) ----
__int64 sub_1400032F0()
{
  __int64 v0; // rcx

  sub_1400048A0(0);
  return sub_1400048A0(v0);
}

// ---- 0x140003310 sub_140003310 (size=74) ----
char __fastcall sub_140003310(int a1)
{
  if ( a1 == 0 )
    byte_1400071F0 = 1;
  sub_140004040();
  if ( (unsigned __int8)sub_140004860() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140004860() != 0 )
    return 1;
  sub_140004890(0);
  return 0;
}

// ---- 0x140003360 sub_140003360 (size=261) ----
char __fastcall sub_140003360(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_1400071F1 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_140004530() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_140007210 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_140007210) != 0 )
      return 0;
  }
  byte_1400071F1 = 1;
  return 1;
}

// ---- 0x140003470 sub_140003470 (size=139) ----
bool __fastcall sub_140003470(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_1400030A0(0x140000000LL) )
    return false;
  v2 = sub_140002FD0(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140003500 sub_140003500 (size=47) ----
__int64 __fastcall sub_140003500(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_140004530();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_1400071E8, 0);
  }
  return result;
}

// ---- 0x140003530 sub_140003530 (size=63) ----
char __fastcall sub_140003530(unsigned __int8 a1, char a2)
{
  if ( byte_1400071F0 != 0 && a2 != 0 )
    return 1;
  sub_140004890(a1);
  sub_140004890(a1);
  return 1;
}

// ---- 0x140003570 sub_140003570 (size=125) ----
void (__cdecl *__fastcall sub_140003570(void (__cdecl *a1)()))()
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

// ---- 0x1400035F0 sub_1400035F0 (size=75) ----
int __fastcall sub_1400035F0(void (__cdecl *a1)())
{
  if ( stru_140007210._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_140007210, (_onexit_t)a1);
}

// ---- 0x140003640 sub_140003640 (size=51) ----
__int64 __fastcall sub_140003640(void (__cdecl *a1)())
{
  if ( sub_140003570(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x1400037C0 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x1400037D0 sub_1400037D0 (size=6) ----
__int64 sub_1400037D0()
{
  return 1;
}

// ---- 0x1400037E0 sub_1400037E0 (size=3) ----
__int64 sub_1400037E0()
{
  return 0;
}

// ---- 0x1400037F0 sub_1400037F0 (size=6) ----
__int64 sub_1400037F0()
{
  return 0x4000;
}

// ---- 0x140003800 sub_140003800 (size=3) ----
__int64 sub_140003800()
{
  return 0;
}

// ---- 0x140003810 sub_140003810 (size=3) ----
__int64 sub_140003810()
{
  return 0;
}

// ---- 0x140003820 sub_140003820 (size=23) ----
void sub_140003820()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x140003840 sub_140003840 (size=22) ----
__int64 sub_140003840()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x140003860 sub_140003860 (size=3) ----
char sub_140003860()
{
  return 1;
}

// ---- 0x140003870 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140003880 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x140003890 sub_140003890 (size=8) ----
void *sub_140003890()
{
  return &unk_140007248;
}

// ---- 0x1400038A0 sub_1400038A0 (size=69) ----
__int64 sub_1400038A0()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140002B60();
  *v1 |= 0x24uLL;
  v2 = sub_140003890();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x1400038F0 sub_1400038F0 (size=37) ----
_BOOL8 sub_1400038F0()
{
  return dword_140007140 == 0;
}

// ---- 0x140003920 sub_140003920 (size=8) ----
void *sub_140003920()
{
  return &unk_140007278;
}

// ---- 0x140003930 sub_140003930 (size=8) ----
void *sub_140003930()
{
  return &unk_140007270;
}

// ---- 0x140003940 sub_140003940 (size=15) ----
void sub_140003940()
{
  dword_140007250 = 0;
}

// ---- 0x14000395C nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140003960 sub_140003960 (size=81) ----
__int64 sub_140003960()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x1400039C0 sub_1400039C0 (size=14) ----
__int64 sub_1400039C0()
{
  return sub_140003AB0();
}

// ---- 0x1400039D0 sub_1400039D0 (size=3) ----
__int64 sub_1400039D0()
{
  return 0;
}

// ---- 0x1400039E0 sub_1400039E0 (size=166) ----
bool sub_1400039E0()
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

// ---- 0x140003A90 sub_140003A90 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_140003A90()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x140003AB0 sub_140003AB0 (size=3) ----
__int64 sub_140003AB0()
{
  return 0;
}

// ---- 0x140003AC0 TopLevelExceptionFilter (size=155) ----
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

// ---- 0x140003B60 sub_140003B60 (size=66) ----
void __spoils<> sub_140003B60()
{
  ;
}

// ---- 0x140003BB0 sub_140003BB0 (size=66) ----
void __spoils<> sub_140003BB0()
{
  ;
}

// ---- 0x140003C00 sub_140003C00 (size=6) ----
void sub_140003C00()
{
  ;
}

// ---- 0x140003C10 sub_140003C10 (size=30) ----
__int64 __fastcall sub_140003C10(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140003C30 sub_140003C30 (size=24) ----
__int64 __fastcall sub_140003C30(__int64 a1)
{
  return sub_140003C10(a1);
}

// ---- 0x140003C50 sub_140003C50 (size=29) ----
__int64 __fastcall sub_140003C50(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003DA0(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x140003C70 sub_140003C70 (size=35) ----
__int64 __fastcall sub_140003C70(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003DA0(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x140003CA0 sub_140003CA0 (size=6) ----
void sub_140003CA0()
{
  ;
}

// ---- 0x140003CB0 sub_140003CB0 (size=39) ----
__int64 __fastcall sub_140003CB0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003DA0(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003CE0(a1);
  return result;
}

// ---- 0x140003CE0 sub_140003CE0 (size=49) ----
__int64 (__fastcall *__fastcall sub_140003CE0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003C30((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003D20 sub_140003D20 (size=39) ----
__int64 __fastcall sub_140003D20(__int64 a1)
{
  __int64 result; // rax

  result = sub_140003DA0(a1);
  if ( (_DWORD)result != 0 )
    return sub_140003D50(a1);
  return result;
}

// ---- 0x140003D50 sub_140003D50 (size=66) ----
__int64 (__fastcall *__fastcall sub_140003D50(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003C30((__int64)&unk_140007258);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140003DA0 sub_140003DA0 (size=107) ----
_BOOL8 __fastcall sub_140003DA0(void *a1)
{
  return a1 == &unk_140005680;
}

// ---- 0x140003E10 sub_140003E10 (size=37) ----
__int64 __fastcall sub_140003E10(__int64 a1)
{
  return _InterlockedExchange64(&qword_140007258, a1);
}

// ---- 0x140003E40 sub_140003E40 (size=63) ----
__int64 __fastcall sub_140003E40(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003F80(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003DA0(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x140003E80 sub_140003E80 (size=69) ----
__int64 __fastcall sub_140003E80(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_140003F80(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140003DA0(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x140003ED0 sub_140003ED0 (size=16) ----
void sub_140003ED0()
{
  ;
}

// ---- 0x140003EE0 sub_140003EE0 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003EE0(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003F80(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003DA0(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003CE0((__int64)a1);
  }
  return result;
}

// ---- 0x140003F30 sub_140003F30 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003F30(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140003F80(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140003DA0(a1);
    if ( (_DWORD)result != 0 )
      return sub_140003D50((__int64)a1);
  }
  return result;
}

// ---- 0x140003F80 sub_140003F80 (size=105) ----
_BOOL8 __fastcall sub_140003F80(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140005680 + a2) > a3;
}

// ---- 0x140003FF0 sub_140003FF0 (size=55) ----
_BOOL8 sub_140003FF0()
{
  return sub_140003C30((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140003C00;
}

// ---- 0x140004030 sub_140004030 (size=3) ----
__int64 sub_140004030()
{
  return 0;
}

// ---- 0x140004040 sub_140004040 (size=1261) ----
__int64 sub_140004040()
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
    qword_140007150 = 0x8000;
    qword_140007158 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_140007260 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_140007260 |= 2u;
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
  dword_140007148 = 1;
  dword_14000714C = 2;
  qword_140007160 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140007148 = 2;
    dword_14000714C |= 4u;
    qword_140007160 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x140004530 sub_140004530 (size=37) ----
_BOOL8 sub_140004530()
{
  return dword_1400071D0 != 0;
}

// ---- 0x1400046DC nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x1400046E7 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x1400046FC nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140004715 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x140004860 sub_140004860 (size=3) ----
char sub_140004860()
{
  return 1;
}

// ---- 0x140004870 sub_140004870 (size=3) ----
char sub_140004870()
{
  return 1;
}

// ---- 0x140004880 sub_140004880 (size=3) ----
char sub_140004880()
{
  return 1;
}

// ---- 0x140004890 sub_140004890 (size=7) ----
char sub_140004890()
{
  return 1;
}

// ---- 0x1400048A0 sub_1400048A0 (size=7) ----
char sub_1400048A0()
{
  return 1;
}

// ---- 0x1400048B0 sub_1400048B0 (size=3) ----
__int64 sub_1400048B0()
{
  return 0;
}

// ---- 0x1400048D0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400048F0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140004900 sub_140004900 (size=48) ----
int __fastcall sub_140004900(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x140004930 sub_140004930 (size=61) ----
__int64 __fastcall sub_140004930(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
