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

- Program: `p00_calib`
- Variant: `B1`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p00_calib / B1

## File
- binary: `p00_calib.exe`
- sha256: `ec6768fe4993cec4a5a910de0f686d028ced867a96c930456dc2ea8b3fd687d6`
- size: 13824 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x163C (VA 0x14000163C)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x145C | 0x1600 | 5.860 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x1248 | 0x1400 | 3.886 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x140 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x264 | 0x400 | 2.635 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.638 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memset`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (5): `_set_fmode`, `puts`, `__stdio_common_vfprintf`, `__p__commode`, `__acrt_iob_func`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-runtime-l1-1-0.dll** (21): `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_configure_narrow_argv`, `_set_app_type`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_initterm_e`, `_register_thread_local_exe_atexit_callback`, `_seh_filter_exe`, `_c_exit`, `_crt_at_quick_exit`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-heap-l1-1-0.dll** (1): `_set_new_mode`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140005040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

126 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003010 | .rdata | ascii | `(>` |
| 0x140003018 | .rdata | ascii | `>>` |
| 0x140003020 | .rdata | ascii | `X>` |
| 0x140003028 | .rdata | ascii | `n>` |
| 0x140003068 | .rdata | ascii | `,?` |
| 0x140003070 | .rdata | ascii | `>B` |
| 0x1400030D8 | .rdata | ascii | `4@` |
| 0x1400030E0 | .rdata | ascii | `<@` |
| 0x1400030E8 | .rdata | ascii | `lA` |
| 0x1400030F0 | .rdata | ascii | `R@` |
| 0x1400030F8 | .rdata | ascii | `\`@` |
| 0x140003100 | .rdata | ascii | `n@` |
| 0x140003108 | .rdata | ascii | `&@` |
| 0x140003120 | .rdata | ascii | `x@` |
| 0x140003128 | .rdata | ascii | `VA` |
| 0x140003148 | .rdata | ascii | `0A` |
| 0x140003150 | .rdata | ascii | `HA` |
| 0x140003160 | .rdata | ascii | `D@` |
| 0x140003168 | .rdata | ascii | `Z?` |
| 0x140003170 | .rdata | ascii | `b?` |
| 0x140003180 | .rdata | ascii | `H?` |
| 0x140003190 | .rdata | ascii | `\|?` |
| 0x1400031B8 | .rdata | ascii | ` $` |
| 0x1400031C0 | .rdata | ascii | ` $` |
| 0x140003230 | .rdata | ascii | `ERR usage` |
| 0x140003240 | .rdata | ascii | `ERR hex` |
| 0x140003248 | .rdata | ascii | `ERR varint` |
| 0x140003258 | .rdata | ascii | `%llu %016llx` |
| 0x1400032D8 | .rdata | ascii | `@P` |
| 0x1400035D0 | .rdata | ascii | `e!` |
| 0x1400035D4 | .rdata | ascii | `t!` |
| 0x1400035DC | .rdata | ascii | `&"` |
| 0x1400035E0 | .rdata | ascii | `{"` |
| 0x1400035F4 | .rdata | ascii | `&$` |
| 0x140003A2C | .rdata | ascii | `&$` |
| 0x140003A3C | .rdata | ascii | `&$` |
| 0x140003A84 | .rdata | ascii | `D$` |
| 0x140003BA4 | .rdata | ascii | `X<` |
| 0x140003BC4 | .rdata | ascii | `6?` |
| 0x140003BC8 | .rdata | ascii | `H0` |
| 0x140003BD8 | .rdata | ascii | `xA` |
| 0x140003BDC | .rdata | ascii | `\`1` |
| 0x140003C68 | .rdata | ascii | `(>` |
| 0x140003C70 | .rdata | ascii | `>>` |
| 0x140003C78 | .rdata | ascii | `X>` |
| 0x140003C80 | .rdata | ascii | `n>` |
| 0x140003CC0 | .rdata | ascii | `,?` |
| 0x140003CC8 | .rdata | ascii | `>B` |
| 0x140003D30 | .rdata | ascii | `4@` |
| 0x140003D38 | .rdata | ascii | `<@` |
| 0x140003D40 | .rdata | ascii | `lA` |
| 0x140003D48 | .rdata | ascii | `R@` |
| 0x140003D50 | .rdata | ascii | `\`@` |
| 0x140003D58 | .rdata | ascii | `n@` |
| 0x140003D60 | .rdata | ascii | `&@` |
| 0x140003D78 | .rdata | ascii | `x@` |
| 0x140003D80 | .rdata | ascii | `VA` |
| 0x140003DA0 | .rdata | ascii | `0A` |
| 0x140003DA8 | .rdata | ascii | `HA` |
| 0x140003DB8 | .rdata | ascii | `D@` |
| 0x140003DC0 | .rdata | ascii | `Z?` |
| 0x140003DC8 | .rdata | ascii | `b?` |
| 0x140003DD8 | .rdata | ascii | `H?` |
| 0x140003DE8 | .rdata | ascii | `\|?` |
| 0x140003DFA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003E14 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003E2A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003E40 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003E5A | .rdata | ascii | `InitializeSListHead` |
| 0x140003E70 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003E8E | .rdata | ascii | `GetStartupInfoW` |
| 0x140003EA0 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003EB2 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003EC2 | .rdata | ascii | `__C_specific_handler` |
| 0x140003EDA | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140003EFA | .rdata | ascii | `__current_exception` |
| 0x140003F10 | .rdata | ascii | `__current_exception_context` |
| 0x140003F2A | .rdata | utf16 | `t>` |
| 0x140003F2E | .rdata | ascii | `memset` |
| 0x140003F36 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003F4A | .rdata | ascii | `__acrt_iob_func` |
| 0x140003F5C | .rdata | ascii | `puts` |
| 0x140003F64 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003F7E | .rdata | ascii | `strlen` |
| 0x140003F88 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003F96 | .rdata | utf16 | `eB` |
| 0x140003F9A | .rdata | ascii | `_set_app_type` |
| 0x140003FAA | .rdata | ascii | `__setusermatherr` |
| 0x140003FBE | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003FD8 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003FFA | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004018 | .rdata | utf16 | `t6` |
| 0x14000401C | .rdata | ascii | `_initterm` |
| 0x140004024 | .rdata | utf16 | `m7` |
| 0x140004028 | .rdata | ascii | `_initterm_e` |
| 0x140004032 | .rdata | utf16 | `eU` |
| 0x140004036 | .rdata | ascii | `exit` |
| 0x14000403E | .rdata | ascii | `_exit` |
| 0x140004042 | .rdata | utf16 | `tT` |
| 0x140004046 | .rdata | ascii | `_set_fmode` |
| 0x140004054 | .rdata | ascii | `__p___argc` |
| 0x140004062 | .rdata | ascii | `__p___argv` |
| 0x140004070 | .rdata | ascii | `_cexit` |
| 0x14000407A | .rdata | ascii | `_c_exit` |
| 0x140004080 | .rdata | utf16 | `t=` |
| 0x140004084 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x1400040B2 | .rdata | ascii | `_configthreadlocale` |
| 0x1400040C8 | .rdata | ascii | `_set_new_mode` |
| 0x1400040D8 | .rdata | ascii | `__p__commode` |
| 0x1400040E8 | .rdata | ascii | `_seh_filter_dll` |
| 0x1400040F6 | .rdata | utf16 | `l4` |
| 0x1400040FA | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004116 | .rdata | ascii | `_register_onexit_function` |
| 0x14000412E | .rdata | utf16 | `n"` |
| 0x140004132 | .rdata | ascii | `_execute_onexit_table` |
| 0x14000414A | .rdata | ascii | `_crt_atexit` |
| 0x140004158 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x14000416E | .rdata | ascii | `terminate` |
| 0x140004178 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004198 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x1400041BA | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x1400041DC | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x1400041FC | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x14000421E | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004240 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  f83d0000 00000000 123e0000 00000000
140003010  283e0000 00000000 3e3e0000 00000000
140003020  583e0000 00000000 6e3e0000 00000000
140003030  8c3e0000 00000000 9e3e0000 00000000
140003040  00000000 00000000 c03e0000 00000000
140003050  d83e0000 00000000 f83e0000 00000000
140003060  0e3f0000 00000000 2c3f0000 00000000
140003070  3e420000 00000000 00000000 00000000
140003080  c6400000 00000000 00000000 00000000
140003090  b0400000 00000000 00000000 00000000
1400030A0  a83f0000 00000000 00000000 00000000
1400030B0  d63f0000 00000000 f83f0000 00000000
1400030C0  1a400000 00000000 bc3f0000 00000000
1400030D0  983f0000 00000000 34400000 00000000
1400030E0  3c400000 00000000 6c410000 00000000
1400030F0  52400000 00000000 60400000 00000000
140003100  6e400000 00000000 26400000 00000000
140003110  82400000 00000000 863f0000 00000000
140003120  78400000 00000000 56410000 00000000
140003130  e6400000 00000000 f8400000 00000000
140003140  14410000 00000000 30410000 00000000
140003150  48410000 00000000 00000000 00000000
140003160  44400000 00000000 5a3f0000 00000000
140003170  623f0000 00000000 d6400000 00000000
140003180  483f0000 00000000 00000000 00000000
140003190  7c3f0000 00000000 00000000 00000000
1400031A0  a81d0040 01000000 a81d0040 01000000
1400031B0  00240040 01000000 20240040 01000000
1400031C0  20240040 01000000 00000000 00000000
1400031D0  db230040 01000000 00000000 00000000
1400031E0  00140040 01000000 00000000 00000000
1400031F0  00000000 00000000 38130040 01000000
140003200  f0130040 01000000 00000000 00000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  45525220 75736167 65000000 00000000
140003240  45525220 68657800 45525220 76617269
140003250  6e740000 00000000 256c6c75 20253031
140003260  366c6c78 0a000000 00000000 00000000
140003270  ffffffff ffffffff ffffffff ffffffff
140003280  40010000 00000000 00000000 00000000
140003290  00000000 00000000 00000000 00000000
1400032A0  00000000 00000000 00000000 00000000
1400032B0  00000000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 40500040 01000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  a0310040 01000000 b0310040 01000000
140003300  00000000 00000000 00000000 00000000
140003310  00010000 00000000 00000000 00000000
140003320  00000000 00000000 00000000 00000000
140003330  00000000 00000000 00000000 00000000
140003340  00000000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  80350040 01000000 00000000 00000000
140003390  00000000 00000000 a8310040 01000000
1400033A0  b8310040 01000000 c0310040 01000000
1400033B0  c8310040 01000000 d0310040 01000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  00000000 00000000 00000000 00000000
140003490  00000000 00000000 00000000 00000000
1400034A0  00000000 00000000 00000000 00000000
1400034B0  00000000 00000000 00000000 00000000
1400034C0  00000000 00000000 00000000 00000000
1400034D0  00000000 00000000 00000000 00000000
1400034E0  00000000 00000000 00000000 00000000
1400034F0  00000000 00000000 00000000 00000000
140003500  00000000 00000000 00000000 00000000
140003510  00000000 00000000 00000000 00000000
140003520  00000000 00000000 00000000 00000000
140003530  00000000 00000000 00000000 00000000
140003540  00000000 00000000 00000000 00000000
140003550  00000000 00000000 00000000 00000000
140003560  00000000 00000000 00000000 00000000
140003570  00000000 00000000 00000000 00000000
140003580  18000000 03800380 98350000 4c000000
140003590  e4350000 18000000 cc160000 e5160000
1400035A0  fb160000 bb190000 ac1d0000 b01d0000
1400035B0  181e0000 301e0000 641e0000 801e0000
1400035C0  b81e0000 711f0000 bd1f0000 f01f0000
1400035D0  65210000 74210000 d6210000 26220000
1400035E0  7b220000 00100000 c0120000 c4230000
1400035F0  17000000 26240000 36000000 00000000
140003600  00000000 00000000 00000000 00000000
140003610  00000000 00000000 00000000 00000000
140003620  00000000 00000000 00000000 00000000
140003630  00000000 00000000 00000000 00000000
140003640  00000000 00000000 00000000 00000000
140003650  00000000 00000000 00000000 00000000
140003660  00000000 00000000 00000000 00000000
140003670  00000000 00000000 00000000 00000000
140003680  00000000 00000000 00000000 00000000
140003690  00000000 00000000 00000000 00000000
1400036A0  00000000 00000000 00000000 00000000
1400036B0  00000000 00000000 00000000 00000000
1400036C0  00000000 00000000 00000000 00000000
1400036D0  00000000 00000000 00000000 00000000
1400036E0  00000000 00000000 00000000 00000000
1400036F0  00000000 00000000 00000000 00000000
140003700  00000000 00000000 00000000 00000000
140003710  00000000 00000000 00000000 00000000
140003720  00000000 00000000 00000000 00000000
140003730  00000000 00000000 00000000 00000000
140003740  00000000 00000000 00000000 00000000
140003750  00000000 00000000 00000000 00000000
140003760  00000000 00000000 00000000 00000000
140003770  00000000 00000000 00000000 00000000
140003780  00000000 00000000 00000000 00000000
140003790  00000000 00000000 00000000 00000000
1400037A0  00000000 00000000 00000000 00000000
1400037B0  00000000 00000000 00000000 00000000
1400037C0  00000000 00000000 00000000 00000000
1400037D0  00000000 00000000 00000000 00000000
1400037E0  00000000 00000000 00000000 00000000
1400037F0  00000000 00000000 00000000 00000000
140003800  00000000 00000000 00000000 00000000
140003810  00000000 00000000 00000000 00000000
140003820  00000000 00000000 00000000 00000000
140003830  00000000 00000000 00000000 00000000
140003840  00000000 00000000 00000000 00000000
140003850  00000000 00000000 00000000 00000000
140003860  00000000 00000000 00000000 00000000
140003870  00000000 00000000 00000000 00000000
140003880  00000000 00000000 00000000 00000000
140003890  00000000 00000000 00000000 00000000
1400038A0  00000000 00000000 00000000 00000000
1400038B0  00000000 00000000 00000000 00000000
1400038C0  00000000 00000000 00000000 00000000
1400038D0  00000000 00000000 00000000 00000000
1400038E0  00000000 00000000 00000000 00000000
1400038F0  00000000 00000000 00000000 00000000
140003900  00000000 00000000 00000000 00000000
140003910  00000000 00000000 00000000 00000000
140003920  00000000 00000000 00000000 00000000
140003930  00000000 00000000 00000000 00000000
140003940  00000000 00000000 00000000 00000000
140003950  00000000 00000000 010a0400 0a740200
140003960  05340100 01090500 09620570 04600350
140003970  02300000 011b0400 1b521770 16601530
140003980  01040100 04820000 210a0400 0a740800
140003990  05340a00 50110000 79110000 80390000
1400039A0  21000400 00740800 00340a00 50110000
1400039B0  79110000 80390000 21000400 00740800
1400039C0  00340a00 50110000 79110000 80390000
1400039D0  01040100 04420000 01040100 04420000
1400039E0  01060200 06320230 010a0400 0a340600
1400039F0  0a320670 01060200 06320230 01040100
140003A00  04420000 01040100 04420000 090f0600
140003A10  0f640900 0f340800 0f520b70 f0220000
140003A20  02000000 59140000 5e150000 26240000
140003A30  5e150000 92150000 a4150000 26240000
140003A40  5e150000 01060200 06320250 01040100
140003A50  04420000 01040100 04420000 01040100
140003A60  04420000 01060200 06320230 09040100
140003A70  04220000 f0220000 01000000 13190000
140003A80  9d190000 44240000 9d190000 01020100
140003A90  02500000 01040100 04420000 01060200
140003AA0  06320230 01040100 04420000 01060200
140003AB0  06320230 01060200 06320230 01140800
140003AC0  14640800 14540700 14340600 14321070
140003AD0  01040100 04420000 01040100 04420000
140003AE0  01040100 04420000 01040100 04420000
140003AF0  01040100 04420000 01040100 04420000
140003B00  010d0400 0d340a00 0d520650 01090200
140003B10  09320250 01040100 04420000 01070200
140003B20  07011300 01040100 04420000 010a0400
140003B30  0a340600 0a320670 010a0400 0a340600
140003B40  0a320670 010a0400 0a340600 0a320670
140003B50  01040100 04420000 01040100 04420000
140003B60  01040100 04420000 01040100 04420000
140003B70  01040100 04420000 01040100 04420000
140003B80  01140800 14640700 14540600 14340500
140003B90  14121070 00000000 01000000 00000000
140003BA0  01000000 583c0000 00000000 00000000
140003BB0  b23e0000 00300000 a03c0000 00000000
140003BC0  00000000 363f0000 48300000 b83d0000
140003BD0  00000000 00000000 78410000 60310000
140003BE0  e83d0000 00000000 00000000 98410000
140003BF0  90310000 083d0000 00000000 00000000
140003C00  ba410000 b0300000 f83c0000 00000000
140003C10  00000000 dc410000 a0300000 e83c0000
140003C20  00000000 00000000 fc410000 90300000
140003C30  d83c0000 00000000 00000000 1e420000
140003C40  80300000 00000000 00000000 00000000
140003C50  00000000 00000000 f83d0000 00000000
140003C60  123e0000 00000000 283e0000 00000000
140003C70  3e3e0000 00000000 583e0000 00000000
140003C80  6e3e0000 00000000 8c3e0000 00000000
140003C90  9e3e0000 00000000 00000000 00000000
140003CA0  c03e0000 00000000 d83e0000 00000000
140003CB0  f83e0000 00000000 0e3f0000 00000000
140003CC0  2c3f0000 00000000 3e420000 00000000
140003CD0  00000000 00000000 c6400000 00000000
140003CE0  00000000 00000000 b0400000 00000000
140003CF0  00000000 00000000 a83f0000 00000000
140003D00  00000000 00000000 d63f0000 00000000
140003D10  f83f0000 00000000 1a400000 00000000
140003D20  bc3f0000 00000000 983f0000 00000000
140003D30  34400000 00000000 3c400000 00000000
140003D40  6c410000 00000000 52400000 00000000
140003D50  60400000 00000000 6e400000 00000000
140003D60  26400000 00000000 82400000 00000000
140003D70  863f0000 00000000 78400000 00000000
140003D80  56410000 00000000 e6400000 00000000
140003D90  f8400000 00000000 14410000 00000000
140003DA0  30410000 00000000 48410000 00000000
140003DB0  00000000 00000000 44400000 00000000
140003DC0  5a3f0000 00000000 623f0000 00000000
140003DD0  d6400000 00000000 483f0000 00000000
140003DE0  00000000 00000000 7c3f0000 00000000
140003DF0  00000000 00000000 80045175 65727950
140003E00  6572666f 726d616e 6365436f 756e7465
140003E10  72004102 47657443 75727265 6e745072
140003E20  6f636573 73496400 45024765 74437572
140003E30  72656e74 54687265 61644964 00001903
140003E40  47657453 79737465 6d54696d 65417346
140003E50  696c6554 696d6500 9903496e 69746961
140003E60  6c697a65 534c6973 74486561 6400b705
140003E70  53657455 6e68616e 646c6564 45786365
140003E80  7074696f 6e46696c 74657200 00034765
140003E90  74537461 72747570 496e666f 5700a402
140003EA0  4765744d 6f64756c 6548616e 646c6557
140003EB0  00004b45 524e454c 33322e64 6c6c0000
140003EC0  08005f5f 435f7370 65636966 69635f68
140003ED0  616e646c 65720000 25005f5f 7374645f
140003EE0  74797065 5f696e66 6f5f6465 7374726f
140003EF0  795f6c69 73740000 1b005f5f 63757272
140003F00  656e745f 65786365 7074696f 6e001c00
140003F10  5f5f6375 7272656e 745f6578 63657074
140003F20  696f6e5f 636f6e74 65787400 3e006d65
140003F30  6d736574 00005643 52554e54 494d4531
140003F40  34302e64 6c6c0000 00005f5f 61637274
140003F50  5f696f62 5f66756e 63009300 70757473
140003F60  00000300 5f5f7374 64696f5f 636f6d6d
140003F70  6f6e5f76 66707269 6e746600 8b007374
140003F80  726c656e 00004000 5f736568 5f66696c
140003F90  7465725f 65786500 42005f73 65745f61
140003FA0  70705f74 79706500 09005f5f 73657475
140003FB0  7365726d 61746865 72720000 18005f63
140003FC0  6f6e6669 67757265 5f6e6172 726f775f
140003FD0  61726776 00003300 5f696e69 7469616c
140003FE0  697a655f 6e617272 6f775f65 6e766972
140003FF0  6f6e6d65 6e740000 28005f67 65745f69
140004000  6e697469 616c5f6e 6172726f 775f656e
140004010  7669726f 6e6d656e 74003600 5f696e69
140004020  74746572 6d003700 5f696e69 74746572
140004030  6d5f6500 55006578 69740000 23005f65
140004040  78697400 54005f73 65745f66 6d6f6465
140004050  00000400 5f5f705f 5f5f6172 67630000
140004060  05005f5f 705f5f5f 61726776 00001600
140004070  5f636578 69740000 15005f63 5f657869
140004080  74003d00 5f726567 69737465 725f7468
140004090  72656164 5f6c6f63 616c5f65 78655f61
1400040A0  74657869 745f6361 6c6c6261 636b0000
1400040B0  08005f63 6f6e6669 67746872 6561646c
1400040C0  6f63616c 65001600 5f736574 5f6e6577
1400040D0  5f6d6f64 65000100 5f5f705f 5f636f6d
1400040E0  6d6f6465 00003f00 5f736568 5f66696c
1400040F0  7465725f 646c6c00 34005f69 6e697469
140004100  616c697a 655f6f6e 65786974 5f746162
140004110  6c650000 3c005f72 65676973 7465725f
140004120  6f6e6578 69745f66 756e6374 696f6e00
140004130  22005f65 78656375 74655f6f 6e657869
140004140  745f7461 626c6500 1e005f63 72745f61
140004150  74657869 74001d00 5f637274 5f61745f
140004160  71756963 6b5f6578 69740000 67007465
140004170  726d696e 61746500 6170692d 6d732d77
140004180  696e2d63 72742d73 7464696f 2d6c312d
140004190  312d302e 646c6c00 6170692d 6d732d77
1400041A0  696e2d63 72742d73 7472696e 672d6c31
1400041B0  2d312d30 2e646c6c 00006170 692d6d73
1400041C0  2d77696e 2d637274 2d72756e 74696d65
1400041D0  2d6c312d 312d302e 646c6c00 6170692d
1400041E0  6d732d77 696e2d63 72742d6d 6174682d
1400041F0  6c312d31 2d302e64 6c6c0000 6170692d
140004200  6d732d77 696e2d63 72742d6c 6f63616c
140004210  652d6c31 2d312d30 2e646c6c 00006170
140004220  692d6d73 2d77696e 2d637274 2d686561
140004230  702d6c31 2d312d30 2e646c6c 00003c00
140004240  6d656d63 70790000
~~~

.data
~~~
140005000  ffffffff 01000000 01000000 02000000
140005010  00000800 00000000 00000002 00000000
140005020  ffffffff ffffffff 00000000 00000000
140005030  00000000 00000000 00000000 00000000
140005040  32a2df2d 992b0000 00000000 00000000
140005050  00000000 00000000 00000000 00000000
140005060  00000000 00000000 00000000 00000000
140005070  00000000 00000000 00000000 00000000
140005080  cd5d20d2 66d4ffff 00000000 00000000
140005090  01000000 00000000 00000000 00000000
1400050A0  00000000 00000000 00000000 00000000
1400050B0  00000000 00000000 00000000 00000000
1400050C0  00000000 00000000 00000000 00000000
1400050D0  00000000 00000000 00000000 00000000
1400050E0  00000000 00000000 00000000 00000000
1400050F0  00000000 00000000 00000000 00000000
140005100  00000000 00000000 00000000 00000000
140005110  00000000 00000000 00000000 00000000
140005120  00000000 00000000 00000000 00000000
140005130  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400033A0 -> 1400031B8 " $"  c0310040 01000000
1400033A8 -> 1400031C0 " $"  c8310040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000125E  jne 0000000140001281
140001260  lea rcx,[0000000140003248h]
140001267  call qword ptr [0000000140003168h]
14000126D  mov rbx,qword ptr [rsp+50h]
140001272  mov eax,3
140001277  mov rdi,qword ptr [rsp+40h]
14000127C  add rsp,48h
140001280  ret
140001281  mov rdx,rbx
140001284  lea rcx,[rsp+20h]
140001289  call 0000000140001000
14000128E  mov rdx,qword ptr [rsp+60h]
140001293  lea rcx,[0000000140003258h]
14000129A  mov r8,rax
14000129D  call 00000001400012E0
~~~

---

## CLI contract

# p00_calib — CLI contract

    p00_calib <hex>

Supply one hexadecimal byte string as an argument. On success, stdout contains
an unsigned decimal integer, one space and exactly 16 lowercase hexadecimal
digits on a single line.

Exit 0 on success, 2 for `ERR usage` or `ERR hex`, and 3 for `ERR varint`.
Errors are written to stdout.

Example: `p00_calib ac02` prints `300 9f21ad2968f8013b` and exits 0.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p00_calib
 * variant: B1
 * binary_sha256: ec6768fe4993cec4a5a910de0f686d028ced867a96c930456dc2ea8b3fd687d6
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=53) ----

ulonglong FUN_140001000(longlong param_1,ulonglong param_2)

{
  byte *pbVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  uVar2 = 0x9e3779b97f4a7c15;
  if (param_2 != 0) {
    do {
      pbVar1 = (byte *)(param_1 + uVar3);
      uVar3 = uVar3 + 1;
      uVar2 = (uVar2 ^ *pbVar1) * 0x100000001b3;
    } while (uVar3 < param_2);
  }
  return uVar2;
}

// ---- 0x140001040 FUN_140001040 (size=133) ----

longlong FUN_140001040(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  
  uVar4 = 0;
  iVar3 = 0;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      if (9 < uVar2) {
        return 0;
      }
      bVar1 = *(byte *)(param_1 + uVar2);
      if ((iVar3 == 0x3f) && (1 < (bVar1 & 0x7f))) {
        return 0;
      }
      uVar4 = uVar4 | (ulonglong)(bVar1 & 0x7f) << ((byte)iVar3 & 0x3f);
      if (-1 < (char)bVar1) {
        if ((uVar2 != 0) && (bVar1 == 0)) {
          return 0;
        }
        *param_3 = uVar4;
        return uVar2 + 1;
      }
      iVar3 = iVar3 + 7;
      uVar2 = uVar2 + 1;
    } while (uVar2 < param_2);
  }
  return 0;
}

// ---- 0x1400010D0 FUN_1400010d0 (size=8) ----

undefined * FUN_1400010d0(void)

{
  return &DAT_140005128;
}

// ---- 0x1400010E0 FUN_1400010e0 (size=58) ----

void FUN_1400010e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_1400010d0();
  __stdio_common_vfprintf(*puVar1,param_1,param_2,param_3,param_4);
  return;
}

// ---- 0x140001150 FUN_140001150 (size=388) ----

undefined8 FUN_140001150(int param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  byte bVar1;
  char *_Str;
  size_t sVar2;
  longlong lVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong local_res18 [2];
  byte local_28 [32];
  
  local_res18[0] = 0;
  if (param_1 != 2) {
    puts("ERR usage");
    return 2;
  }
  _Str = *(char **)(param_2 + 8);
  sVar2 = strlen(_Str);
  if (((sVar2 != 0) && ((sVar2 & 1) == 0)) && (sVar2 < 0x29)) {
    uVar6 = sVar2 >> 1;
    uVar7 = 0;
    if (uVar6 != 0) {
      do {
        bVar1 = _Str[uVar7 * 2];
        if (bVar1 - 0x30 < 10) {
          iVar4 = bVar1 - 0x30;
        }
        else if (bVar1 - 0x61 < 6) {
          iVar4 = bVar1 - 0x57;
        }
        else if (bVar1 - 0x41 < 6) {
          iVar4 = bVar1 - 0x37;
        }
        else {
          iVar4 = -1;
        }
        bVar1 = _Str[uVar7 * 2 + 1];
        if (bVar1 - 0x30 < 10) {
          iVar5 = bVar1 - 0x30;
        }
        else if (bVar1 - 0x61 < 6) {
          iVar5 = bVar1 - 0x57;
        }
        else if (bVar1 - 0x41 < 6) {
          iVar5 = bVar1 - 0x37;
        }
        else {
          iVar5 = -1;
        }
        if ((iVar4 < 0) || (iVar5 < 0)) goto LAB_1400012b3;
        local_28[uVar7] = (char)iVar4 << 4 | (byte)iVar5;
        uVar7 = uVar7 + 1;
      } while (uVar7 < uVar6);
    }
    lVar3 = FUN_140001040((longlong)local_28,uVar6,local_res18);
    if (lVar3 == 0) {
      puts("ERR varint");
      return 3;
    }
    uVar6 = FUN_140001000((longlong)local_28,uVar6);
    FUN_1400012e0("%llu %016llx\n",local_res18[0],uVar6,param_4);
    return 0;
  }
LAB_1400012b3:
  puts("ERR hex");
  return 2;
}

// ---- 0x1400012E0 FUN_1400012e0 (size=85) ----

void FUN_1400012e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  uVar1 = __acrt_iob_func(1);
  puVar2 = (undefined8 *)FUN_1400010d0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001338 FUN_140001338 (size=182) ----

void FUN_140001338(void)

{
  code *pcVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  undefined8 uVar5;
  undefined4 *puVar6;
  ulonglong uVar7;
  undefined7 extraout_var;
  
  _set_app_type(1);
  uVar5 = FUN_140001b98();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140001b94();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140001d30();
    atexit(FUN_140001d6c);
    uVar7 = FUN_140001b8c();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140001ba8();
      bVar2 = FUN_140001bf4();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(&LAB_140001b88);
      }
      FUN_140001bc8();
      FUN_140001bcc();
      uVar5 = FUN_140001ba4();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140001bc4();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140001c68();
      uVar5 = thunk_FUN_140001cd0();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140001c1c(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x1400013F0 FUN_1400013f0 (size=16) ----

undefined8 FUN_1400013f0(void)

{
  FUN_140001bd8();
  return 0;
}

// ---- 0x140001400 FUN_140001400 (size=25) ----

void FUN_140001400(void)

{
  ulonglong uVar1;
  
  FUN_140001cc0();
  uVar1 = FUN_140001ba0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x14000141C mainCRTStartup (size=18) ----

/* Library Function - Single Match
    mainCRTStartup
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void mainCRTStartup(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140001430 __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_common_main_seh(void)

{
  longlong lVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint *puVar8;
  ulonglong uVar9;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140001c1c(7);
  }
  else {
    bVar2 = false;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar4 = _initterm_e(&DAT_1400031f0,&DAT_140003208);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031d8,&DAT_1400031e8);
        DAT_1400050a0 = 2;
      }
      else {
        bVar2 = true;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140001c00();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2);
      }
      plVar6 = (longlong *)FUN_140001c08();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      uVar5 = _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001150(*puVar8,lVar1,uVar5,in_R9);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_14000159c;
    }
  }
  FUN_140001c1c(7);
LAB_14000159c:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x1400015C8 FUN_1400015c8 (size=54) ----

void FUN_1400015c8(void)

{
  longlong lVar1;
  undefined8 uVar2;
  longlong *plVar3;
  int *piVar4;
  undefined8 in_R9;
  
  uVar2 = _get_initial_narrow_environment();
  plVar3 = (longlong *)__p___argv();
  lVar1 = *plVar3;
  piVar4 = (int *)__p___argc();
  FUN_140001150(*piVar4,lVar1,uVar2,in_R9);
  return;
}

// ---- 0x14000160C FUN_14000160c (size=26) ----

void FUN_14000160c(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140001b94();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140001628 FUN_140001628 (size=20) ----

void FUN_140001628(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140001b98();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x14000163C entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x1400016D8 __scrt_acquire_startup_lock (size=57) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_acquire_startup_lock(void)

{
  void *pvVar1;
  bool bVar2;
  undefined7 extraout_var;
  ulonglong uVar4;
  void *pvVar3;
  
  bVar2 = __scrt_is_ucrt_dll_in_use();
  pvVar3 = (void *)CONCAT71(extraout_var,bVar2);
  if ((int)pvVar3 == 0) {
LAB_140001706:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400050a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400050a8;
        pvVar1 = DAT_1400050a8;
      }
      DAT_1400050a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001706;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001714 __scrt_dllmain_after_initialize_c (size=52) ----

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  ulonglong uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar3 = FUN_140001b8c();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = __isa_available_init();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

// ---- 0x140001748 __scrt_dllmain_before_initialize_c (size=21) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Release */

bool __scrt_dllmain_before_initialize_c(void)

{
  undefined8 uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (char)uVar1 != '\0';
}

// ---- 0x140001760 FUN_140001760 (size=40) ----

undefined1 FUN_140001760(void)

{
  char cVar1;
  
  cVar1 = FUN_1400023c8();
  if (cVar1 != '\0') {
    cVar1 = FUN_1400023c8();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_1400023cc();
  }
  return 0;
}

// ---- 0x140001788 FUN_140001788 (size=21) ----

undefined1 FUN_140001788(void)

{
  FUN_1400023cc();
  FUN_1400023cc();
  return 1;
}

// ---- 0x1400017A0 __scrt_dllmain_exception_filter (size=96) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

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

// ---- 0x140001800 __scrt_dllmain_uninitialize_c (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    _execute_onexit_table(&DAT_1400050b8);
    return;
  }
  uVar2 = FUN_1400023d8();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}

// ---- 0x140001830 FUN_140001830 (size=20) ----

void FUN_140001830(void)

{
  FUN_1400023d4();
  FUN_1400023d4();
  return;
}

// ---- 0x140001844 __scrt_initialize_crt (size=58) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400050b0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_1400023c4();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_1400023c4();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_1400023d0();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001880 __scrt_initialize_onexit_tables (size=139) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __scrt_initialize_onexit_tables
   
   Library: Visual Studio 2019 Release */

undefined8 __scrt_initialize_onexit_tables(uint param_1)

{
  code *pcVar1;
  bool bVar2;
  ulonglong in_RAX;
  undefined7 extraout_var;
  undefined8 uVar3;
  
  if (DAT_1400050b1 == '\0') {
    if (1 < param_1) {
      FUN_140001c1c(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400050b8 = 0xffffffffffffffff;
      uRam00000001400050c0 = 0xffffffffffffffff;
      _DAT_1400050c8 = 0xffffffffffffffff;
      _DAT_1400050d0 = 0xffffffffffffffff;
      uRam00000001400050d8 = 0xffffffffffffffff;
      _DAT_1400050e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400050b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400050d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400050b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x14000190C __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001999) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */
/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001982;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001982:
  if (pIVar3 == (IMAGE_SECTION_HEADER *)0x0) {
    uVar1 = uVar1 & 0xffffffffffffff00;
  }
  else {
    uVar2 = (uint7)(uVar1 >> 8);
    if ((int)pIVar3->Characteristics < 0) {
      uVar1 = (ulonglong)uVar2 << 8;
    }
    else {
      uVar1 = CONCAT71(uVar2,1);
    }
  }
  return uVar1;
}

// ---- 0x1400019A4 __scrt_release_startup_lock (size=36) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_1400050a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x1400019C8 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_1400023d0();
    FUN_1400023d0();
  }
  return 1;
}

// ---- 0x1400019F4 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400050b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400050b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140001A50 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140001A68 FUN_140001a68 (size=110) ----

ulonglong FUN_140001a68(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  _FILETIME local_res10;
  LARGE_INTEGER local_res18 [2];
  
  local_res10.dwLowDateTime = 0;
  local_res10.dwHighDateTime = 0;
  GetSystemTimeAsFileTime(&local_res10);
  local_res8 = local_res10;
  DVar1 = GetCurrentThreadId();
  local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
  DVar1 = GetCurrentProcessId();
  local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
  QueryPerformanceCounter(local_res18);
  return ((ulonglong)(uint)local_res18[0]._0_4_ << 0x20 ^
          CONCAT44(local_res18[0].s.HighPart,local_res18[0].s.LowPart) ^ (ulonglong)local_res8 ^
         (ulonglong)&local_res8) & 0xffffffffffff;
}

// ---- 0x140001AD8 __security_init_cookie (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __cdecl __security_init_cookie(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140005040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140005040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140005040 == 0x2b992ddfa232) {
      DAT_140005040 = 0x2b992ddfa233;
    }
  }
  _DAT_140005080 = ~DAT_140005040;
  return;
}

// ---- 0x140001B8C FUN_140001b8c (size=6) ----

undefined8 FUN_140001b8c(void)

{
  return 1;
}

// ---- 0x140001B94 FUN_140001b94 (size=3) ----

undefined8 FUN_140001b94(void)

{
  return 0;
}

// ---- 0x140001B98 FUN_140001b98 (size=6) ----

undefined8 FUN_140001b98(void)

{
  return 0x4000;
}

// ---- 0x140001BA0 FUN_140001ba0 (size=3) ----

undefined8 FUN_140001ba0(void)

{
  return 0;
}

// ---- 0x140001BA4 FUN_140001ba4 (size=3) ----

undefined8 FUN_140001ba4(void)

{
  return 0;
}

// ---- 0x140001BA8 FUN_140001ba8 (size=14) ----

void FUN_140001ba8(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001baf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x140001BC4 FUN_140001bc4 (size=3) ----

undefined1 FUN_140001bc4(void)

{
  return 1;
}

// ---- 0x140001BC8 FUN_140001bc8 (size=3) ----

void FUN_140001bc8(void)

{
  return;
}

// ---- 0x140001BCC FUN_140001bcc (size=3) ----

void FUN_140001bcc(void)

{
  return;
}

// ---- 0x140001BD0 FUN_140001bd0 (size=8) ----

undefined * FUN_140001bd0(void)

{
  return &DAT_140005108;
}

// ---- 0x140001BD8 FUN_140001bd8 (size=27) ----

void FUN_140001bd8(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400010d0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140001bd0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140001BF4 FUN_140001bf4 (size=12) ----

bool FUN_140001bf4(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x140001C00 FUN_140001c00 (size=8) ----

undefined * FUN_140001c00(void)

{
  return &DAT_140005138;
}

// ---- 0x140001C08 FUN_140001c08 (size=8) ----

undefined * FUN_140001c08(void)

{
  return &DAT_140005130;
}

// ---- 0x140001C1C FUN_140001c1c (size=5) ----

void FUN_140001c1c(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140001C24 __scrt_get_show_window_mode (size=58) ----

/* Library Function - Single Match
    __scrt_get_show_window_mode
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

WORD __scrt_get_show_window_mode(void)

{
  WORD WVar1;
  _STARTUPINFOW local_78;
  
  memset(&local_78,0,0x68);
  GetStartupInfoW(&local_78);
  WVar1 = 10;
  if (((byte)local_78.dwFlags & 1) != 0) {
    WVar1 = local_78.wShowWindow;
  }
  return WVar1;
}

// ---- 0x140001C68 FUN_140001c68 (size=3) ----

undefined8 FUN_140001c68(void)

{
  return 0;
}

// ---- 0x140001C6C __scrt_is_managed_app (size=82) ----

/* Library Function - Single Match
    __scrt_is_managed_app
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

bool __scrt_is_managed_app(void)

{
  HMODULE pHVar1;
  longlong lVar2;
  bool bVar3;
  
  pHVar1 = GetModuleHandleW((LPCWSTR)0x0);
  if ((((pHVar1 == (HMODULE)0x0) || ((short)pHVar1->unused != 0x5a4d)) ||
      (lVar2 = (longlong)pHVar1[0xf].unused, *(int *)((longlong)&pHVar1->unused + lVar2) != 0x4550))
     || ((*(short *)((longlong)&pHVar1[6].unused + lVar2) != 0x20b ||
         (*(uint *)((longlong)&pHVar1[0x21].unused + lVar2) < 0xf)))) {
    bVar3 = false;
  }
  else {
    bVar3 = *(int *)((longlong)&pHVar1[0x3e].unused + lVar2) != 0;
  }
  return bVar3;
}

// ---- 0x140001CC0 FUN_140001cc0 (size=14) ----

void FUN_140001cc0(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001cc7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140001cd4);
  return;
}

// ---- 0x140001CD0 FUN_140001cd0 (size=3) ----

undefined8 FUN_140001cd0(void)

{
  return 0;
}

// ---- 0x140001CD4 FUN_140001cd4 (size=90) ----

undefined8 FUN_140001cd4(undefined8 *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  piVar1 = (int *)*param_1;
  if ((*piVar1 == -0x1f928c9d) && (piVar1[6] == 4)) {
    if ((piVar1[8] + 0xe66cfae0U < 3) || (piVar1[8] == 0x1994000)) {
      puVar3 = (undefined8 *)__current_exception();
      *puVar3 = piVar1;
      uVar2 = param_1[1];
      puVar3 = (undefined8 *)__current_exception_context();
      *puVar3 = uVar2;
                    /* WARNING: Subroutine does not return */
      terminate();
    }
  }
  return 0;
}

// ---- 0x140001D30 FUN_140001d30 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001d30(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003940; puVar1 < &DAT_140003940; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001D6C FUN_140001d6c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001d6c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003950; puVar1 < &DAT_140003950; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001DA8 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001DF8 FUN_140001df8 (size=51) ----

/* WARNING: Removing unreachable block (ram,0x000140001e24) */

void FUN_140001df8(undefined *param_1)

{
  return;
}

// ---- 0x140001E2C FUN_140001e2c (size=23) ----

/* WARNING: Removing unreachable block (ram,0x000140001e3c) */

void FUN_140001e2c(void)

{
  return;
}

// ---- 0x140001E44 FUN_140001e44 (size=55) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001e44(undefined *param_1)

{
  if ((param_1 == &DAT_140003500) && (DAT_140005118 != 0)) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x140001E7C FUN_140001e7c (size=27) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001e7c(void)

{
  if (DAT_140005118 != 0) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x140001F38 FUN_140001f38 (size=76) ----

/* WARNING: Removing unreachable block (ram,0x000140001f7d) */

void FUN_140001f38(undefined *param_1,longlong param_2,undefined *param_3)

{
  return;
}

// ---- 0x140001F84 FUN_140001f84 (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001f84(undefined *param_1,longlong param_2,undefined *param_3)

{
  if (((param_3 < param_1 + (-0x140003500 - param_2)) && (param_1 == &DAT_140003500)) &&
     (DAT_140005118 != 0)) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x14000200C __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400020f7) */
/* WARNING: Removing unreachable block (ram,0x0001400020e7) */
/* WARNING: Removing unreachable block (ram,0x0001400020c2) */
/* WARNING: Removing unreachable block (ram,0x000140002046) */
/* WARNING: Removing unreachable block (ram,0x000140002024) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __isa_available_init
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined8 __isa_available_init(void)

{
  int *piVar1;
  uint *puVar2;
  int *piVar3;
  longlong lVar4;
  uint uVar5;
  byte bVar6;
  ulonglong uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint in_XCR0;
  
  piVar1 = (int *)cpuid_basic_info(0);
  puVar2 = (uint *)cpuid_Version_info(1);
  uVar5 = puVar2[3];
  if ((piVar1[2] == 0x49656e69 && piVar1[3] == 0x6c65746e) && piVar1[1] == 0x756e6547) {
    uVar8 = *puVar2 & 0xfff3ff0;
    _DAT_140005010 = 0x8000;
    _DAT_140005018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_140005120 = DAT_140005120 | 1;
    }
  }
  uVar10 = 0;
  uVar8 = 0;
  if (*piVar1 < 7) {
    uVar11 = 0;
    uVar9 = 0;
  }
  else {
    piVar3 = (int *)cpuid_Extended_Feature_Enumeration_info(7);
    uVar11 = piVar3[1];
    uVar9 = piVar3[2];
    if ((uVar11 >> 9 & 1) != 0) {
      DAT_140005120 = DAT_140005120 | 2;
    }
    if (0 < *piVar3) {
      lVar4 = cpuid_Extended_Feature_Enumeration_info(7);
      uVar10 = *(uint *)(lVar4 + 8);
    }
    if (0x23 < *piVar1) {
      lVar4 = cpuid(0x24);
      uVar8 = *(uint *)(lVar4 + 4);
    }
  }
  _DAT_140005008 = 1;
  DAT_14000500c = 2;
  uVar7 = DAT_140005020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005008 = 2;
    DAT_14000500c = 6;
    uVar7 = DAT_140005020 & 0xffffffffffffffee;
  }
  DAT_140005020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005008 = 3;
      uVar5 = DAT_14000500c | 8;
      uVar7 = DAT_140005020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005008 = 5;
        uVar5 = DAT_14000500c | 0x28;
        uVar7 = DAT_140005020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000500c = DAT_14000500c | 0x68;
          _DAT_140005008 = 6;
          uVar5 = DAT_14000500c;
          uVar7 = DAT_140005020 & 0xffffffffffffffd9;
        }
      }
      DAT_140005020 = uVar7;
      DAT_14000500c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005020 = DAT_140005020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140005124 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140005124) {
          DAT_140005020 = DAT_140005020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005020 = DAT_140005020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400022A8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x1400023C4 FUN_1400023c4 (size=3) ----

undefined1 FUN_1400023c4(void)

{
  return 1;
}

// ---- 0x1400023C8 FUN_1400023c8 (size=3) ----

undefined1 FUN_1400023c8(void)

{
  return 1;
}

// ---- 0x1400023CC FUN_1400023cc (size=3) ----

undefined1 FUN_1400023cc(void)

{
  return 1;
}

// ---- 0x1400023D0 FUN_1400023d0 (size=3) ----

undefined1 FUN_1400023d0(void)

{
  return 1;
}

// ---- 0x1400023D4 FUN_1400023d4 (size=3) ----

undefined1 FUN_1400023d4(void)

{
  return 1;
}

// ---- 0x1400023D8 FUN_1400023d8 (size=3) ----

undefined8 FUN_1400023d8(void)

{
  return 0;
}

// ---- 0x140002400 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002400. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002426 FUN_140002426 (size=29) ----

void FUN_140002426(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002444 FUN_140002444 (size=23) ----

bool FUN_140002444(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
