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
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p06_sched / B2

## File
- binary: `p06_sched.exe`
- sha256: `aa1aa2ad7a61dc679a1b39286adb58e60fd89a059822e1a5d11c1d4dafe9ae3c`
- size: 13824 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1FDC (VA 0x140001FDC)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x185C | 0x1A00 | 5.957 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x1008 | 0x1200 | 3.904 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x27D0 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140008000 | 0x1EC | 0x200 | 3.673 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140009000 | 0x2C | 0x200 | 0.636 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (11): `SwitchToFiber`, `DeleteFiber`, `CreateFiber`, `ConvertThreadToFiber`, `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `memcpy`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `puts`, `__p__commode`, `__acrt_iob_func`, `__stdio_common_vfprintf`, `fread`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `_set_new_mode`, `free`, `malloc`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtol`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_set_app_type`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_seh_filter_exe`, `_crt_atexit`, `_initialize_onexit_table`, `_register_onexit_function`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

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

135 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003038 | .rdata | ascii | `*<` |
| 0x140003040 | .rdata | ascii | `D<` |
| 0x140003048 | .rdata | ascii | `Z<` |
| 0x140003050 | .rdata | ascii | `x<` |
| 0x140003088 | .rdata | ascii | `d=` |
| 0x140003098 | .rdata | ascii | `Z=` |
| 0x1400030A8 | .rdata | ascii | `H=` |
| 0x1400030B0 | .rdata | ascii | `P=` |
| 0x140003118 | .rdata | ascii | `$>` |
| 0x140003128 | .rdata | ascii | `:>` |
| 0x140003130 | .rdata | ascii | `H>` |
| 0x140003138 | .rdata | ascii | `V>` |
| 0x140003140 | .rdata | ascii | `\`>` |
| 0x140003148 | .rdata | ascii | `j>` |
| 0x140003150 | .rdata | ascii | `n=` |
| 0x140003178 | .rdata | ascii | `,>` |
| 0x140003180 | .rdata | ascii | `@=` |
| 0x1400031A0 | .rdata | ascii | `8=` |
| 0x1400031B0 | .rdata | ascii | `.=` |
| 0x1400031D8 | .rdata | ascii | ` (` |
| 0x1400031E0 | .rdata | ascii | ` (` |
| 0x1400031F0 | .rdata | ascii | `@'` |
| 0x140003250 | .rdata | ascii | `run %s %d` |
| 0x140003260 | .rdata | ascii | `done %s %llu` |
| 0x140003270 | .rdata | ascii | `ticks %llu` |
| 0x140003280 | .rdata | ascii | `ERR mem` |
| 0x140003288 | .rdata | ascii | `task` |
| 0x140003290 | .rdata | ascii | `ERR task %d` |
| 0x140003308 | .rdata | ascii | `@P` |
| 0x1400034AC | .rdata | ascii | `^&` |
| 0x1400034C0 | .rdata | ascii | `&(` |
| 0x14000377B | .rdata | ascii | `p!` |
| 0x14000378C | .rdata | ascii | `h7` |
| 0x14000379C | .rdata | ascii | `h7` |
| 0x1400037AF | .rdata | ascii | `0!` |
| 0x140003807 | .rdata | ascii | `0! ` |
| 0x14000380C | .rdata | ascii | ` t` |
| 0x14000387F | .rdata | ascii | `pF'` |
| 0x140003890 | .rdata | ascii | `&(` |
| 0x1400038A0 | .rdata | ascii | `&(` |
| 0x1400038B8 | .rdata | ascii | `F'` |
| 0x1400038C8 | .rdata | ascii | `D(` |
| 0x140003928 | .rdata | ascii | `@:` |
| 0x140003938 | .rdata | ascii | `\`0` |
| 0x14000393C | .rdata | ascii | `X;` |
| 0x140003948 | .rdata | ascii | ` ?` |
| 0x14000394C | .rdata | ascii | `x1` |
| 0x14000395C | .rdata | ascii | `@?` |
| 0x140003964 | .rdata | ascii | `x:` |
| 0x140003970 | .rdata | ascii | `b?` |
| 0x140003978 | .rdata | ascii | `h:` |
| 0x140003A18 | .rdata | ascii | `*<` |
| 0x140003A20 | .rdata | ascii | `D<` |
| 0x140003A28 | .rdata | ascii | `Z<` |
| 0x140003A30 | .rdata | ascii | `x<` |
| 0x140003A68 | .rdata | ascii | `d=` |
| 0x140003A78 | .rdata | ascii | `Z=` |
| 0x140003A88 | .rdata | ascii | `H=` |
| 0x140003A90 | .rdata | ascii | `P=` |
| 0x140003AF8 | .rdata | ascii | `$>` |
| 0x140003B08 | .rdata | ascii | `:>` |
| 0x140003B10 | .rdata | ascii | `H>` |
| 0x140003B18 | .rdata | ascii | `V>` |
| 0x140003B20 | .rdata | ascii | `\`>` |
| 0x140003B28 | .rdata | ascii | `j>` |
| 0x140003B30 | .rdata | ascii | `n=` |
| 0x140003B58 | .rdata | ascii | `,>` |
| 0x140003B60 | .rdata | ascii | `@=` |
| 0x140003B80 | .rdata | ascii | `8=` |
| 0x140003B90 | .rdata | ascii | `.=` |
| 0x140003BA2 | .rdata | ascii | `SwitchToFiber` |
| 0x140003BB2 | .rdata | ascii | `DeleteFiber` |
| 0x140003BC0 | .rdata | ascii | `CreateFiber` |
| 0x140003BCE | .rdata | ascii | `ConvertThreadToFiber` |
| 0x140003BE6 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003C00 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003C16 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C2C | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003C46 | .rdata | ascii | `InitializeSListHead` |
| 0x140003C5C | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C7A | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C8C | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C9C | .rdata | ascii | `memcpy` |
| 0x140003CA6 | .rdata | ascii | `__C_specific_handler` |
| 0x140003CBE | .rdata | ascii | `__current_exception` |
| 0x140003CD4 | .rdata | ascii | `__current_exception_context` |
| 0x140003CF0 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003D04 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003D16 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003D30 | .rdata | ascii | `strlen` |
| 0x140003D3A | .rdata | ascii | `fread` |
| 0x140003D42 | .rdata | ascii | `puts` |
| 0x140003D4A | .rdata | ascii | `free` |
| 0x140003D52 | .rdata | ascii | `malloc` |
| 0x140003D5C | .rdata | ascii | `realloc` |
| 0x140003D62 | .rdata | utf16 | `ca` |
| 0x140003D66 | .rdata | ascii | `strtol` |
| 0x140003D70 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D7E | .rdata | utf16 | `eB` |
| 0x140003D82 | .rdata | ascii | `_set_app_type` |
| 0x140003D92 | .rdata | ascii | `__setusermatherr` |
| 0x140003DA6 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003DC0 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003DE2 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003E00 | .rdata | utf16 | `t6` |
| 0x140003E04 | .rdata | ascii | `_initterm` |
| 0x140003E0C | .rdata | utf16 | `m7` |
| 0x140003E10 | .rdata | ascii | `_initterm_e` |
| 0x140003E1A | .rdata | utf16 | `eU` |
| 0x140003E1E | .rdata | ascii | `exit` |
| 0x140003E26 | .rdata | ascii | `_exit` |
| 0x140003E2A | .rdata | utf16 | `tT` |
| 0x140003E2E | .rdata | ascii | `_set_fmode` |
| 0x140003E3C | .rdata | ascii | `__p___argc` |
| 0x140003E4A | .rdata | ascii | `__p___argv` |
| 0x140003E58 | .rdata | ascii | `_cexit` |
| 0x140003E62 | .rdata | ascii | `_c_exit` |
| 0x140003E68 | .rdata | utf16 | `t=` |
| 0x140003E6C | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E9A | .rdata | ascii | `_configthreadlocale` |
| 0x140003EB0 | .rdata | ascii | `_set_new_mode` |
| 0x140003EC0 | .rdata | ascii | `__p__commode` |
| 0x140003ED0 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003EEC | .rdata | ascii | `_register_onexit_function` |
| 0x140003F08 | .rdata | ascii | `_crt_atexit` |
| 0x140003F12 | .rdata | utf16 | `tg` |
| 0x140003F16 | .rdata | ascii | `terminate` |
| 0x140003F20 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003F40 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140003F62 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003F82 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003FA4 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003FC6 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003FE6 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  a03b0000 00000000 b03b0000 00000000
140003010  be3b0000 00000000 cc3b0000 00000000
140003020  e43b0000 00000000 fe3b0000 00000000
140003030  143c0000 00000000 2a3c0000 00000000
140003040  443c0000 00000000 5a3c0000 00000000
140003050  783c0000 00000000 00000000 00000000
140003060  9a3c0000 00000000 a43c0000 00000000
140003070  bc3c0000 00000000 d23c0000 00000000
140003080  00000000 00000000 643d0000 00000000
140003090  00000000 00000000 5a3d0000 00000000
1400030A0  ae3e0000 00000000 483d0000 00000000
1400030B0  503d0000 00000000 00000000 00000000
1400030C0  983e0000 00000000 00000000 00000000
1400030D0  903d0000 00000000 00000000 00000000
1400030E0  803d0000 00000000 a43d0000 00000000
1400030F0  be3d0000 00000000 e03d0000 00000000
140003100  023e0000 00000000 0e3e0000 00000000
140003110  1c3e0000 00000000 243e0000 00000000
140003120  143f0000 00000000 3a3e0000 00000000
140003130  483e0000 00000000 563e0000 00000000
140003140  603e0000 00000000 6a3e0000 00000000
140003150  6e3d0000 00000000 063f0000 00000000
140003160  ce3e0000 00000000 ea3e0000 00000000
140003170  00000000 00000000 2c3e0000 00000000
140003180  403d0000 00000000 be3e0000 00000000
140003190  023d0000 00000000 143d0000 00000000
1400031A0  383d0000 00000000 00000000 00000000
1400031B0  2e3d0000 00000000 00000000 00000000
1400031C0  08230040 01000000 08230040 01000000
1400031D0  00280040 01000000 20280040 01000000
1400031E0  20280040 01000000 00000000 00000000
1400031F0  40270040 01000000 00000000 00000000
140003200  441e0040 01000000 00000000 00000000
140003210  00000000 00000000 7c1d0040 01000000
140003220  341e0040 01000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  00000000 00000000 00000000 00000000
140003250  72756e20 25732025 640a0000 00000000
140003260  646f6e65 20257320 256c6c75 0a000000
140003270  7469636b 7320256c 6c750a00 00000000
140003280  45525220 6d656d00 7461736b 00000000
140003290  45525220 7461736b 2025640a 00000000
1400032A0  ffffffff ffffffff ffffffff ffffffff
1400032B0  40010000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 00000000 00000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 40500040 01000000
140003310  00000000 00000000 00000000 00000000
140003320  c0310040 01000000 d0310040 01000000
140003330  00000000 00000000 00000000 00000000
140003340  00010000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  80340040 01000000 00000000 00000000
1400033C0  00000000 00000000 c8310040 01000000
1400033D0  d8310040 01000000 e0310040 01000000
1400033E0  e8310040 01000000 f0310040 01000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  18000000 03800380 98340000 20000000
140003490  b8340000 10000000 fd1f0000 13200000
1400034A0  a3210000 ed250000 fc250000 5e260000
1400034B0  ae260000 03270000 00100000 40170000
1400034C0  26280000 36000000 00000000 00000000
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
140003580  00000000 00000000 00000000 00000000
140003590  00000000 00000000 00000000 00000000
1400035A0  00000000 00000000 00000000 00000000
1400035B0  00000000 00000000 00000000 00000000
1400035C0  00000000 00000000 00000000 00000000
1400035D0  00000000 00000000 00000000 00000000
1400035E0  00000000 00000000 00000000 00000000
1400035F0  00000000 00000000 00000000 00000000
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
140003760  00000000 00000000 01130800 13640a00
140003770  13540900 13320ff0 0de00b70 21050200
140003780  05340800 70100000 2e110000 68370000
140003790  21000000 70100000 2e110000 68370000
1400037A0  010d0600 0d7209f0 07d005c0 03700230
1400037B0  21120600 12e41000 0a640f00 05540e00
1400037C0  a0110000 da120000 a0370000 21000000
1400037D0  a0110000 da120000 a0370000 011b0400
1400037E0  1b521770 16601530 010f0600 0f640700
1400037F0  0f340600 0f320b70 010e0600 0e011100
140003800  07f005c0 03600230 21200800 20741000
140003810  18541800 0de40e00 05d40f00 50180000
140003820  cd180000 f8370000 21000000 50180000
140003830  cd180000 f8370000 21000800 00e40e00
140003840  00d40f00 00741000 00541800 50180000
140003850  cd180000 f8370000 01040100 04420000
140003860  010a0200 0a320630 01060200 06320230
140003870  090f0600 0f640900 0f340800 0f520b70
140003880  46270000 02000000 891e0000 8e1f0000
140003890  26280000 8e1f0000 c21f0000 d41f0000
1400038A0  26280000 8e1f0000 01060200 06320250
1400038B0  09040100 04220000 46270000 01000000
1400038C0  fb200000 85210000 44280000 85210000
1400038D0  01020100 02500000 010d0400 0d340a00
1400038E0  0d520650 010a0400 0a340600 0a320670
1400038F0  01140800 14640700 14540600 14340500
140003900  14121070 00000000 01000000 00000000
140003910  01000000 e0390000 00000000 00000000
140003920  8c3c0000 00300000 403a0000 00000000
140003930  00000000 f03c0000 60300000 583b0000
140003940  00000000 00000000 203f0000 78310000
140003950  903b0000 00000000 00000000 403f0000
140003960  b0310000 783a0000 00000000 00000000
140003970  623f0000 98300000 683a0000 00000000
140003980  00000000 823f0000 88300000 c03a0000
140003990  00000000 00000000 a43f0000 e0300000
1400039A0  b03a0000 00000000 00000000 c63f0000
1400039B0  d0300000 a03a0000 00000000 00000000
1400039C0  e63f0000 c0300000 00000000 00000000
1400039D0  00000000 00000000 00000000 00000000
1400039E0  a03b0000 00000000 b03b0000 00000000
1400039F0  be3b0000 00000000 cc3b0000 00000000
140003A00  e43b0000 00000000 fe3b0000 00000000
140003A10  143c0000 00000000 2a3c0000 00000000
140003A20  443c0000 00000000 5a3c0000 00000000
140003A30  783c0000 00000000 00000000 00000000
140003A40  9a3c0000 00000000 a43c0000 00000000
140003A50  bc3c0000 00000000 d23c0000 00000000
140003A60  00000000 00000000 643d0000 00000000
140003A70  00000000 00000000 5a3d0000 00000000
140003A80  ae3e0000 00000000 483d0000 00000000
140003A90  503d0000 00000000 00000000 00000000
140003AA0  983e0000 00000000 00000000 00000000
140003AB0  903d0000 00000000 00000000 00000000
140003AC0  803d0000 00000000 a43d0000 00000000
140003AD0  be3d0000 00000000 e03d0000 00000000
140003AE0  023e0000 00000000 0e3e0000 00000000
140003AF0  1c3e0000 00000000 243e0000 00000000
140003B00  143f0000 00000000 3a3e0000 00000000
140003B10  483e0000 00000000 563e0000 00000000
140003B20  603e0000 00000000 6a3e0000 00000000
140003B30  6e3d0000 00000000 063f0000 00000000
140003B40  ce3e0000 00000000 ea3e0000 00000000
140003B50  00000000 00000000 2c3e0000 00000000
140003B60  403d0000 00000000 be3e0000 00000000
140003B70  023d0000 00000000 143d0000 00000000
140003B80  383d0000 00000000 00000000 00000000
140003B90  2e3d0000 00000000 00000000 00000000
140003BA0  d1055377 69746368 546f4669 62657200
140003BB0  2f014465 6c657465 46696265 7200d900
140003BC0  43726561 74654669 62657200 bb00436f
140003BD0  6e766572 74546872 65616454 6f466962
140003BE0  65720000 80045175 65727950 6572666f
140003BF0  726d616e 6365436f 756e7465 72004102
140003C00  47657443 75727265 6e745072 6f636573
140003C10  73496400 45024765 74437572 72656e74
140003C20  54687265 61644964 00001903 47657453
140003C30  79737465 6d54696d 65417346 696c6554
140003C40  696d6500 9903496e 69746961 6c697a65
140003C50  534c6973 74486561 6400b705 53657455
140003C60  6e68616e 646c6564 45786365 7074696f
140003C70  6e46696c 74657200 a4024765 744d6f64
140003C80  756c6548 616e646c 65570000 4b45524e
140003C90  454c3332 2e646c6c 00003c00 6d656d63
140003CA0  70790000 08005f5f 435f7370 65636966
140003CB0  69635f68 616e646c 65720000 1b005f5f
140003CC0  63757272 656e745f 65786365 7074696f
140003CD0  6e001c00 5f5f6375 7272656e 745f6578
140003CE0  63657074 696f6e5f 636f6e74 65787400
140003CF0  56435255 4e54494d 45313430 2e646c6c
140003D00  00000000 5f5f6163 72745f69 6f625f66
140003D10  756e6300 03005f5f 73746469 6f5f636f
140003D20  6d6d6f6e 5f766670 72696e74 66008b00
140003D30  7374726c 656e0000 83006672 65616400
140003D40  93007075 74730000 18006672 65650000
140003D50  19006d61 6c6c6f63 00001a00 7265616c
140003D60  6c6f6300 61007374 72746f6c 00004000
140003D70  5f736568 5f66696c 7465725f 65786500
140003D80  42005f73 65745f61 70705f74 79706500
140003D90  09005f5f 73657475 7365726d 61746865
140003DA0  72720000 18005f63 6f6e6669 67757265
140003DB0  5f6e6172 726f775f 61726776 00003300
140003DC0  5f696e69 7469616c 697a655f 6e617272
140003DD0  6f775f65 6e766972 6f6e6d65 6e740000
140003DE0  28005f67 65745f69 6e697469 616c5f6e
140003DF0  6172726f 775f656e 7669726f 6e6d656e
140003E00  74003600 5f696e69 74746572 6d003700
140003E10  5f696e69 74746572 6d5f6500 55006578
140003E20  69740000 23005f65 78697400 54005f73
140003E30  65745f66 6d6f6465 00000400 5f5f705f
140003E40  5f5f6172 67630000 05005f5f 705f5f5f
140003E50  61726776 00001600 5f636578 69740000
140003E60  15005f63 5f657869 74003d00 5f726567
140003E70  69737465 725f7468 72656164 5f6c6f63
140003E80  616c5f65 78655f61 74657869 745f6361
140003E90  6c6c6261 636b0000 08005f63 6f6e6669
140003EA0  67746872 6561646c 6f63616c 65001600
140003EB0  5f736574 5f6e6577 5f6d6f64 65000100
140003EC0  5f5f705f 5f636f6d 6d6f6465 00003400
140003ED0  5f696e69 7469616c 697a655f 6f6e6578
140003EE0  69745f74 61626c65 00003c00 5f726567
140003EF0  69737465 725f6f6e 65786974 5f66756e
140003F00  6374696f 6e001e00 5f637274 5f617465
140003F10  78697400 67007465 726d696e 61746500
140003F20  6170692d 6d732d77 696e2d63 72742d73
140003F30  7464696f 2d6c312d 312d302e 646c6c00
140003F40  6170692d 6d732d77 696e2d63 72742d73
140003F50  7472696e 672d6c31 2d312d30 2e646c6c
140003F60  00006170 692d6d73 2d77696e 2d637274
140003F70  2d686561 702d6c31 2d312d30 2e646c6c
140003F80  00006170 692d6d73 2d77696e 2d637274
140003F90  2d636f6e 76657274 2d6c312d 312d302e
140003FA0  646c6c00 6170692d 6d732d77 696e2d63
140003FB0  72742d72 756e7469 6d652d6c 312d312d
140003FC0  302e646c 6c006170 692d6d73 2d77696e
140003FD0  2d637274 2d6d6174 682d6c31 2d312d30
140003FE0  2e646c6c 00006170 692d6d73 2d77696e
140003FF0  2d637274 2d6c6f63 616c652d 6c312d31
140004000  2d302e64 6c6c0000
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
140005140  00000000 00000000 00000000 00000000
140005150  00000000 00000000 00000000 00000000
140005160  00000000 00000000 00000000 00000000
140005170  00000000 00000000 00000000 00000000
140005180  00000000 00000000 00000000 00000000
140005190  00000000 00000000 00000000 00000000
1400051A0  00000000 00000000 00000000 00000000
1400051B0  00000000 00000000 00000000 00000000
1400051C0  00000000 00000000 00000000 00000000
1400051D0  00000000 00000000 00000000 00000000
1400051E0  00000000 00000000 00000000 00000000
1400051F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400033D0 -> 1400031D8 " ("  e0310040 01000000
1400033D8 -> 1400031E0 " ("  e8310040 01000000
1400033E8 -> 1400031F0 "@'"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000155F  inc ecx
140001561  mov dword ptr [r8+r12+0000000000000E04h],ecx
140001569  lea rbx,[rdi+rdi*2]
14000156D  dec dword ptr [r8+r12+0000000000000E44h]
140001575  shl rbx,4
140001579  add rbx,r12
14000157C  mov rcx,qword ptr [rbx+28h]
140001580  mov dword ptr [rbx+24h],r13d
140001584  call 0000000140001D70
140001589  cmp dword ptr [rbx+20h],r13d
14000158D  je 00000001400015C9
14000158F  mov r8,qword ptr [0000000140007710h]
140001596  lea rcx,[0000000140003260h]
14000159D  mov rdx,rbx
1400015A0  call 0000000140001010

140001712  or ecx,0FFFFFFC0h
140001715  inc ecx
140001717  mov dword ptr [r8+r12+0000000000000E24h],ecx
14000171F  inc dword ptr [r8+r12+0000000000000E44h]
140001727  inc qword ptr [0000000140007710h]
14000172E  mov r11d,dword ptr [0000000140007708h]
140001735  test r15d,r15d
140001738  jg 00000001400012F0
14000173E  mov rsi,qword ptr [rsp+78h]
140001743  mov rbp,qword ptr [rsp+70h]
140001748  mov r14,qword ptr [rsp+0000000000000080h]
140001750  mov rdx,qword ptr [0000000140007710h]
140001757  lea rcx,[0000000140003270h]
14000175E  call 0000000140001010

1400017CB  sub rsp,20h
1400017CF  movsxd rax,ecx
1400017D2  lea rbx,[rax+rax*2]
1400017D6  shl rbx,4
1400017DA  lea rax,[00000001400050A0h]
1400017E1  add rbx,rax
1400017E4  mov esi,dword ptr [rbx+14h]
1400017E7  test esi,esi
1400017E9  jle 0000000140001840
1400017EB  xor edi,edi
1400017ED  nop dword ptr [rax]
1400017F0  mov r8d,edi
1400017F3  lea rcx,[0000000140003250h]
1400017FA  mov rdx,rbx
1400017FD  call 0000000140001010

140001C05  mov r14,qword ptr [rsp+70h]
140001C0A  mov eax,ebx
140001C0C  mov r13,qword ptr [rsp+78h]
140001C11  mov rdi,qword ptr [rsp+0000000000000080h]
140001C19  mov rbp,qword ptr [rsp+00000000000000C0h]
140001C21  add rsp,88h
140001C28  pop r15
140001C2A  pop r12
140001C2C  pop rsi
140001C2D  pop rbx
140001C2E  ret
140001C2F  mov edx,r13d
140001C32  lea rcx,[0000000140003290h]
140001C39  call 0000000140001010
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
 * variant: B2
 * binary_sha256: aa1aa2ad7a61dc679a1b39286adb58e60fd89a059822e1a5d11c1d4dafe9ae3c
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_1400077b8;
}

// ---- 0x140001010 FUN_140001010 (size=85) ----

void FUN_140001010(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001000();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001070 FUN_140001070 (size=300) ----

undefined8 FUN_140001070(char *param_1,uint param_2,int param_3,uint param_4,int param_5)

{
  byte bVar1;
  size_t sVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  sVar2 = strlen(param_1);
  if (sVar2 - 1 < 0xf) {
    uVar4 = 0;
    if (sVar2 != 0) {
      do {
        if (0x19 < (byte)(param_1[uVar4] + 0x9fU)) {
          bVar1 = param_1[uVar4] - 0x30;
          if (0x2f < bVar1) {
            return 0;
          }
          if ((0x87fffffe03ffU >> ((ulonglong)bVar1 & 0x3f) & 1) == 0) {
            return 0;
          }
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < sVar2);
    }
    if ((((param_2 < 8) && (param_3 - 1U < 1000)) && (param_4 < 0x3e9)) && (param_5 - 1U < 1000)) {
      if (DAT_1400056a0 < 0x20) {
        lVar3 = (longlong)DAT_1400056a0 * 0x30;
        *(undefined8 *)(&DAT_1400050a0 + lVar3) = 0;
        *(undefined8 *)(lVar3 + 0x1400050a8) = 0;
        *(undefined8 *)(&DAT_1400050b0 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400050b8 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400050c0 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400050c8 + lVar3) = 0;
        memcpy(&DAT_1400050a0 + lVar3,param_1,sVar2 + 1);
        *(uint *)(&DAT_1400050b0 + lVar3) = param_2;
        *(int *)(&DAT_1400050b4 + lVar3) = param_3;
        *(uint *)(&DAT_1400050b8 + lVar3) = param_4;
        *(int *)(&DAT_1400050bc + lVar3) = param_5;
        *(undefined8 *)(&DAT_1400050c8 + lVar3) = 0;
        DAT_1400056a0 = DAT_1400056a0 + 1;
        return 1;
      }
      return 0xffffffff;
    }
  }
  return 0;
}

// ---- 0x1400011A0 FUN_1400011a0 (size=1556) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1400011a0(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  undefined8 uVar1;
  int iVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  uint uVar8;
  undefined8 *puVar9;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  int iVar14;
  ulonglong uVar15;
  longlong lVar16;
  int iVar17;
  bool bVar18;
  undefined4 local_34;
  ulonglong uVar10;
  
  DAT_140007720 = FUN_140001d30();
  if (DAT_140007720 == (undefined8 *)0x0) {
    return 0;
  }
  uVar15 = 0;
  _DAT_140005ea4 = 0;
  _DAT_140005ec4 = 0;
  _DAT_140005ee4 = 0;
  _DAT_140005eac = 0;
  _DAT_140005ecc = 0;
  _DAT_140005eec = 0;
  _DAT_140005eb4 = 0;
  _DAT_140005ed4 = 0;
  _DAT_140005ef4 = 0;
  _DAT_140005ebc = 0;
  _DAT_140005edc = 0;
  _DAT_140005efc = 0;
  DAT_140007708 = 0;
  DAT_140007710 = 0;
  DAT_140007718 = 0;
  uVar10 = uVar15;
  if (0 < DAT_1400056a0) {
    do {
      iVar14 = (int)uVar10;
      lVar13 = (longlong)iVar14;
      puVar9 = FUN_140001c70(FUN_1400017c0,lVar13);
      *(undefined8 **)(&DAT_1400050c8 + lVar13 * 0x30) = puVar9;
      if (puVar9 == (undefined8 *)0x0) {
        return 0;
      }
      lVar13 = (longlong)*(int *)(&DAT_1400050b0 + lVar13 * 0x30);
      param_3 = lVar13 * 4;
      iVar17 = *(int *)(&DAT_140005ec4 + param_3);
      *(int *)(&DAT_1400056a4 + (lVar13 * 0x40 + (longlong)iVar17) * 4) = iVar14;
      uVar11 = iVar17 + 1U & 0x8000003f;
      if ((int)uVar11 < 0) {
        uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)(&DAT_140005ec4 + param_3) = uVar11;
      (&DAT_140005ee4)[lVar13] = (&DAT_140005ee4)[lVar13] + 1;
      uVar10 = (ulonglong)(iVar14 + 1U);
      iVar17 = DAT_1400056a0;
      uVar1 = _DAT_140005ee4;
      uVar4 = _DAT_140005eec;
      uVar5 = _DAT_140005ef4;
      uVar6 = _DAT_140005efc;
      uVar11 = DAT_140007708;
      uVar7 = DAT_140007710;
    } while ((int)(iVar14 + 1U) < DAT_1400056a0);
    do {
      while( true ) {
        DAT_140007710 = uVar7;
        _DAT_140005ee4 = uVar1;
        _DAT_140005eec = uVar4;
        _DAT_140005ef4 = uVar5;
        _DAT_140005efc = uVar6;
        if (iVar17 < 1) goto LAB_140001750;
        while ((_DAT_140005ee4 = uVar1, _DAT_140005eec = uVar4, _DAT_140005ef4 = uVar5,
               _DAT_140005efc = uVar6, 0 < (int)uVar11 && (DAT_140005f08 <= DAT_140007710))) {
          iVar14 = DAT_140005f18;
          lVar16 = (longlong)DAT_140005f18;
          uVar11 = uVar11 - 1;
          lVar13 = (longlong)(int)uVar11;
          DAT_140005f08 = (&DAT_140005f08)[lVar13 * 3];
          _DAT_140005f10 = *(undefined8 *)(&DAT_140005f10 + lVar13 * 0x18);
          _DAT_140005f18 = *(undefined8 *)(&DAT_140005f18 + lVar13 * 6);
          param_4 = uVar15;
          DAT_140007708 = uVar11;
          while( true ) {
            uVar3 = (uint)param_4;
            iVar2 = uVar3 * 2;
            uVar10 = param_4;
            if ((int)(iVar2 + 1U) < (int)uVar11) {
              bVar18 = (ulonglong)(&DAT_140005f20)[(longlong)iVar2 * 3] <
                       (&DAT_140005f08)[(longlong)(int)uVar3 * 3];
              if ((&DAT_140005f20)[(longlong)iVar2 * 3] ==
                  (&DAT_140005f08)[(longlong)(int)uVar3 * 3]) {
                bVar18 = (ulonglong)(&DAT_140005f28)[(longlong)iVar2 * 3] <
                         *(ulonglong *)(&DAT_140005f10 + (longlong)(int)uVar3 * 0x18);
              }
              if (bVar18) {
                uVar10 = (ulonglong)(iVar2 + 1U);
              }
            }
            uVar8 = (uint)uVar10;
            if ((int)(iVar2 + 2U) < (int)uVar11) {
              bVar18 = (ulonglong)(&DAT_140005f38)[(longlong)iVar2 * 3] <
                       (&DAT_140005f08)[(longlong)(int)uVar8 * 3];
              if ((&DAT_140005f38)[(longlong)iVar2 * 3] ==
                  (&DAT_140005f08)[(longlong)(int)uVar8 * 3]) {
                bVar18 = (ulonglong)(&DAT_140005f40)[(longlong)iVar2 * 3] <
                         *(ulonglong *)(&DAT_140005f10 + (longlong)(int)uVar8 * 0x18);
              }
              if (bVar18) {
                uVar8 = iVar2 + 2U;
              }
            }
            if (uVar8 == uVar3) break;
            lVar13 = (longlong)(int)uVar3;
            param_4 = (ulonglong)uVar8;
            lVar12 = (longlong)(int)uVar8;
            uVar4 = (&DAT_140005f08)[lVar13 * 3];
            uVar5 = *(undefined8 *)(&DAT_140005f10 + lVar13 * 0x18);
            uVar1 = *(undefined8 *)(&DAT_140005f18 + lVar13 * 6);
            uVar6 = *(undefined8 *)(&DAT_140005f10 + lVar12 * 0x18);
            (&DAT_140005f08)[lVar13 * 3] = (&DAT_140005f08)[lVar12 * 3];
            *(undefined8 *)(&DAT_140005f10 + lVar13 * 0x18) = uVar6;
            *(undefined8 *)(&DAT_140005f18 + lVar13 * 6) =
                 *(undefined8 *)(&DAT_140005f18 + lVar12 * 6);
            (&DAT_140005f08)[lVar12 * 3] = uVar4;
            *(undefined8 *)(&DAT_140005f10 + lVar12 * 0x18) = uVar5;
            *(undefined8 *)(&DAT_140005f18 + lVar12 * 6) = uVar1;
          }
          lVar13 = (longlong)*(int *)(&DAT_1400050b0 + lVar16 * 0x30);
          param_3 = lVar13 * 4;
          iVar2 = *(int *)(&DAT_140005ec4 + param_3);
          *(int *)(&DAT_1400056a4 + (lVar13 * 0x40 + (longlong)iVar2) * 4) = iVar14;
          uVar11 = iVar2 + 1U & 0x8000003f;
          if ((int)uVar11 < 0) {
            uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
          }
          *(uint *)(&DAT_140005ec4 + param_3) = uVar11;
          (&DAT_140005ee4)[lVar13] = (&DAT_140005ee4)[lVar13] + 1;
          uVar11 = DAT_140007708;
          uVar1 = _DAT_140005ee4;
          uVar4 = _DAT_140005eec;
          uVar5 = _DAT_140005ef4;
          uVar6 = _DAT_140005efc;
        }
        DAT_140005f00 = (int)((ulonglong)uVar6 >> 0x20);
        uVar10 = 7;
        if (DAT_140005f00 < 1) break;
LAB_140001531:
        iVar14 = *(int *)(&DAT_1400056a4 +
                         (uVar10 * 0x40 + (longlong)(int)(&DAT_140005ea4)[uVar10]) * 4);
        uVar11 = (&DAT_140005ea4)[uVar10] + 1 & 0x8000003f;
        if ((int)uVar11 < 0) {
          uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
        }
        (&DAT_140005ea4)[uVar10] = uVar11;
        (&DAT_140005ee4)[uVar10] = (&DAT_140005ee4)[uVar10] + -1;
        lVar13 = (longlong)iVar14 * 0x30;
        *(undefined4 *)(&DAT_1400050c4 + lVar13) = 0;
        FUN_140001d70(*(undefined8 **)(&DAT_1400050c8 + lVar13));
        param_3 = DAT_140007718;
        uVar11 = DAT_140007708;
        if (*(int *)(&DAT_1400050c0 + lVar13) == 0) {
          if (*(int *)(&DAT_1400050c4 + lVar13) == 0) {
            lVar13 = (longlong)*(int *)(&DAT_1400050b0 + lVar13);
            param_3 = lVar13 * 4;
            iVar2 = *(int *)(&DAT_140005ec4 + param_3);
            *(int *)(&DAT_1400056a4 + (lVar13 * 0x40 + (longlong)iVar2) * 4) = iVar14;
            uVar11 = iVar2 + 1U & 0x8000003f;
            if ((int)uVar11 < 0) {
              uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
            }
            *(uint *)(&DAT_140005ec4 + param_3) = uVar11;
            (&DAT_140005ee4)[lVar13] = (&DAT_140005ee4)[lVar13] + 1;
          }
          else {
            param_4 = (ulonglong)(int)DAT_140007708;
            DAT_140007718 = DAT_140007718 + 1;
            DAT_140007708 = DAT_140007708 + 1;
            (&DAT_140005f08)[param_4 * 3] =
                 (longlong)*(int *)(&DAT_1400050bc + lVar13) + DAT_140007710;
            *(ulonglong *)(&DAT_140005f10 + param_4 * 0x18) = param_3;
            (&DAT_140005f18)[param_4 * 6] = iVar14;
            *(undefined4 *)(&DAT_140005f1c + param_4 * 0x18) = local_34;
            while (0 < (int)uVar11) {
              uVar10 = param_4 & 0xffffffff;
              uVar11 = ((int)param_4 + -1) / 2;
              lVar16 = (longlong)(int)uVar11;
              lVar13 = lVar16 * 0x18;
              param_3 = (&DAT_140005f08)[lVar16 * 3];
              param_4 = uVar10 * 0x18;
              bVar18 = (&DAT_140005f08)[uVar10 * 3] < param_3;
              if ((&DAT_140005f08)[uVar10 * 3] == param_3) {
                bVar18 = *(ulonglong *)(&DAT_140005f10 + param_4) <
                         *(ulonglong *)(&DAT_140005f10 + lVar13);
              }
              if (!bVar18) break;
              uVar1 = *(undefined8 *)(&DAT_140005f18 + uVar10 * 6);
              uVar4 = (&DAT_140005f08)[uVar10 * 3];
              uVar5 = *(undefined8 *)(&DAT_140005f10 + param_4);
              uVar6 = *(undefined8 *)(&DAT_140005f10 + lVar13);
              (&DAT_140005f08)[uVar10 * 3] = (&DAT_140005f08)[lVar16 * 3];
              *(undefined8 *)(&DAT_140005f10 + param_4) = uVar6;
              *(undefined8 *)(&DAT_140005f18 + uVar10 * 6) =
                   *(undefined8 *)(&DAT_140005f18 + lVar16 * 6);
              param_4 = (ulonglong)uVar11;
              (&DAT_140005f08)[lVar16 * 3] = uVar4;
              *(undefined8 *)(&DAT_140005f10 + lVar13) = uVar5;
              *(undefined8 *)(&DAT_140005f18 + lVar16 * 6) = uVar1;
            }
          }
        }
        else {
          param_3 = DAT_140007710;
          FUN_140001010("done %s %llu\n",&DAT_1400050a0 + lVar13,DAT_140007710,param_4);
          iVar17 = iVar17 + -1;
        }
        DAT_140007710 = DAT_140007710 + 1;
        uVar1 = _DAT_140005ee4;
        uVar4 = _DAT_140005eec;
        uVar5 = _DAT_140005ef4;
        uVar6 = _DAT_140005efc;
        uVar11 = DAT_140007708;
        uVar7 = DAT_140007710;
      }
      DAT_140005efc = (int)uVar6;
      uVar10 = 6;
      if (0 < DAT_140005efc) goto LAB_140001531;
      DAT_140005ef8 = (int)((ulonglong)uVar5 >> 0x20);
      uVar10 = 5;
      if (0 < DAT_140005ef8) goto LAB_140001531;
      DAT_140005ef4 = (int)uVar5;
      uVar10 = 4;
      if (0 < DAT_140005ef4) goto LAB_140001531;
      DAT_140005ef0 = (int)((ulonglong)uVar4 >> 0x20);
      uVar10 = 3;
      if (0 < DAT_140005ef0) goto LAB_140001531;
      DAT_140005eec = (int)uVar4;
      uVar10 = 2;
      if (0 < DAT_140005eec) goto LAB_140001531;
      DAT_140005ee8 = (int)((ulonglong)uVar1 >> 0x20);
      uVar10 = 1;
      if ((0 < DAT_140005ee8) || (DAT_140005ee4 = (int)uVar1, uVar10 = uVar15, 0 < DAT_140005ee4))
      goto LAB_140001531;
      uVar7 = DAT_140005f08;
    } while (uVar11 != 0);
  }
LAB_140001750:
  FUN_140001010("ticks %llu\n",DAT_140007710,param_3,param_4);
  if (0 < DAT_1400056a0) {
    do {
      iVar14 = (int)uVar15;
      FUN_140001d00(*(undefined8 **)(&DAT_1400050c8 + (longlong)iVar14 * 0x30));
      uVar15 = (ulonglong)(iVar14 + 1U);
      *(undefined8 *)(&DAT_1400050c8 + (longlong)iVar14 * 0x30) = 0;
    } while ((int)(iVar14 + 1U) < DAT_1400056a0);
  }
  return 1;
}

// ---- 0x1400017C0 FUN_1400017c0 (size=130) ----

void FUN_1400017c0(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_1400050b4 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001010("run %s %d\n",&DAT_1400050a0 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_1400050c0 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_1400050b8 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_1400050b8 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_1400050c4 + lVar1) = 1;
      }
      FUN_140001d70(DAT_140007720);
      uVar2 = *(uint *)(&DAT_1400050b4 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001850 FUN_140001850 (size=1021) ----

undefined8 FUN_140001850(void)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  long lVar5;
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  char *pcVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  size_t sVar12;
  char *pcVar13;
  size_t sVar14;
  ulonglong _Count;
  ulonglong uVar15;
  size_t sVar16;
  char *local_res10;
  longlong local_78;
  char *local_70;
  char *local_68;
  char *local_60;
  char *local_58;
  char *local_50;
  
  sVar12 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    sVar14 = 0;
    sVar16 = sVar14;
    do {
      _Memory_00 = _Memory;
      if (sVar16 == sVar12) {
        sVar12 = sVar12 * 2;
        _Memory_00 = realloc(_Memory,sVar12);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_14000193c;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      pcVar9 = (char *)((longlong)_Memory_00 + sVar16);
      _Count = sVar12 - sVar16;
      uVar11 = 1;
      sVar6 = fread(pcVar9,1,_Count,_File);
      sVar16 = sVar16 + sVar6;
      _Memory = _Memory_00;
    } while (sVar6 != 0);
    if (_Memory_00 != (void *)0x0) {
      uVar15 = sVar14;
      if (sVar16 != 0) {
        do {
          uVar10 = 0;
          sVar14 = (size_t)((int)sVar14 + 1);
          pcVar13 = (char *)((longlong)_Memory_00 + uVar15);
          do {
            if (sVar16 <= uVar15) goto LAB_140001967;
            pcVar9 = (char *)((longlong)_Memory_00 + uVar15);
            uVar15 = uVar15 + 1;
          } while (*pcVar9 != '\n');
          *pcVar9 = '\0';
LAB_140001967:
          sVar12 = strlen(pcVar13);
          pcVar9 = pcVar13;
          if ((sVar12 != 0) && (pcVar13[sVar12 - 1] == '\r')) {
            pcVar13[sVar12 - 1] = '\0';
          }
          for (; (cVar1 = *pcVar9, cVar1 == ' ' || (cVar1 == '\t')); pcVar9 = pcVar9 + 1) {
          }
          if ((cVar1 != '\0') && (cVar1 != '#')) {
            uVar11 = uVar10;
            if (*pcVar13 != '\0') {
              do {
                if (7 < uVar11) break;
                for (; (cVar1 = *pcVar13, cVar1 == ' ' || (cVar1 == '\t')); pcVar13 = pcVar13 + 1) {
                }
                if (cVar1 == '\0') break;
                (&local_78)[uVar11] = (longlong)pcVar13;
                uVar11 = uVar11 + 1;
                do {
                  if ((cVar1 == ' ') || (cVar1 == '\t')) break;
                  cVar1 = pcVar13[1];
                  pcVar13 = pcVar13 + 1;
                } while (cVar1 != '\0');
                if (*pcVar13 == '\0') break;
                *pcVar13 = '\0';
                pcVar13 = pcVar13 + 1;
              } while (*pcVar13 != '\0');
              pcVar9 = local_68;
              if (uVar11 == 6) {
                do {
                  uVar11 = uVar10 + 1;
                  if (*(char *)(local_78 + uVar10) != (&DAT_140003288)[uVar10]) goto LAB_140001c2f;
                  uVar10 = uVar11;
                } while (uVar11 != 5);
                local_res10 = (char *)0x0;
                if ((local_68 != (char *)0x0) && (*local_68 != '\0')) {
                  _Count = 10;
                  uVar2 = strtol(local_68,&local_res10,10);
                  pcVar13 = local_60;
                  uVar11 = (ulonglong)uVar2;
                  if ((local_res10 != pcVar9) &&
                     ((((*local_res10 == '\0' && (-0x80000000 < (int)uVar2)) &&
                       (local_res10 = (char *)0x0, local_60 != (char *)0x0)) && (*local_60 != '\0'))
                     )) {
                    _Count = 10;
                    uVar3 = strtol(local_60,&local_res10,10);
                    pcVar9 = local_58;
                    if ((((local_res10 != pcVar13) && (*local_res10 == '\0')) &&
                        (-0x80000000 < (int)uVar3)) &&
                       ((local_res10 = (char *)0x0, local_58 != (char *)0x0 && (*local_58 != '\0')))
                       ) {
                      _Count = 10;
                      uVar4 = strtol(local_58,&local_res10,10);
                      pcVar13 = local_50;
                      if (((local_res10 != pcVar9) &&
                          (((*local_res10 == '\0' && (-0x80000000 < (int)uVar4)) &&
                           (local_res10 = (char *)0x0, local_50 != (char *)0x0)))) &&
                         (*local_50 != '\0')) {
                        _Count = 10;
                        lVar5 = strtol(local_50,&local_res10,10);
                        if (((local_res10 != pcVar13) && (*local_res10 == '\0')) &&
                           (-0x80000000 < lVar5)) {
                          _File = (FILE *)(ulonglong)uVar4;
                          _Count = (ulonglong)uVar3;
                          pcVar9 = local_70;
                          uVar7 = FUN_140001070(local_70,uVar2,uVar3,uVar4,lVar5);
                          if (((int)uVar7 != 0) && (-1 < (int)uVar7)) goto LAB_140001bce;
                        }
                      }
                    }
                  }
                }
              }
            }
LAB_140001c2f:
            FUN_140001010("ERR task %d\n",sVar14,_Count,_File);
            uVar7 = 2;
            goto LAB_140001bfc;
          }
LAB_140001bce:
        } while (uVar15 < sVar16);
      }
      uVar7 = 0;
      uVar8 = FUN_1400011a0(pcVar9,uVar11,_Count,(ulonglong)_File);
      if ((int)uVar8 == 0) {
        puts("ERR mem");
        uVar7 = 3;
      }
LAB_140001bfc:
      free(_Memory_00);
      return uVar7;
    }
  }
LAB_14000193c:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001C50 FUN_140001c50 (size=31) ----

void FUN_140001c50(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_140007728);
  } while( true );
}

// ---- 0x140001C70 FUN_140001c70 (size=130) ----

undefined8 * FUN_140001c70(undefined8 param_1,undefined8 param_2)

{
  undefined8 *lpParameter;
  LPVOID pvVar1;
  
  lpParameter = (undefined8 *)malloc(0x20);
  if (lpParameter != (undefined8 *)0x0) {
    lpParameter[1] = param_1;
    lpParameter[2] = param_2;
    *(undefined4 *)(lpParameter + 3) = 0;
    pvVar1 = CreateFiber(0x10000,FUN_140001c50,lpParameter);
    *lpParameter = pvVar1;
    if (pvVar1 != (LPVOID)0x0) {
      return lpParameter;
    }
    free(lpParameter);
  }
  return (undefined8 *)0x0;
}

// ---- 0x140001D00 FUN_140001d00 (size=48) ----

void FUN_140001d00(undefined8 *param_1)

{
  if ((param_1 != (undefined8 *)0x0) && (*(int *)(param_1 + 3) == 0)) {
    if ((LPVOID)*param_1 != (LPVOID)0x0) {
      DeleteFiber((LPVOID)*param_1);
    }
    free(param_1);
  }
  return;
}

// ---- 0x140001D30 FUN_140001d30 (size=61) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001d30(void)

{
  if (DAT_140007728 == (LPVOID)0x0) {
    DAT_140007728 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_140007728 == (LPVOID)0x0) {
      return (undefined8 *)0x0;
    }
    _DAT_140007740 = 1;
  }
  return &DAT_140007728;
}

// ---- 0x140001D70 FUN_140001d70 (size=10) ----

void FUN_140001d70(undefined8 *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x000140001d73. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SwitchToFiber((LPVOID)*param_1);
  return;
}

// ---- 0x140001D7C FUN_140001d7c (size=182) ----

void FUN_140001d7c(void)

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
  uVar5 = FUN_1400022ec();
  _set_fmode((int)uVar5);
  uVar5 = FUN_1400022e0();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000241c();
    atexit(FUN_140002458);
    uVar7 = FUN_1400022e4();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400022f4();
      bVar2 = FUN_140002330();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_1400022e0);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_1400022e0();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002304();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400022e0();
      uVar5 = thunk_FUN_1400022e0();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_14000234c(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001E34 FUN_140001e34 (size=16) ----

undefined8 FUN_140001e34(void)

{
  FUN_140002314();
  return 0;
}

// ---- 0x140001E44 FUN_140001e44 (size=25) ----

void FUN_140001e44(void)

{
  ulonglong uVar1;
  
  FUN_1400023b0();
  uVar1 = FUN_1400022e0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001E60 FUN_140001e60 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001e60(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  ulonglong uVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_14000202c(1);
  if ((char)uVar4 == '\0') {
    FUN_14000234c(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_140007748 != 1) {
      if (DAT_140007748 == 0) {
        DAT_140007748 = 1;
        iVar3 = _initterm_e(&DAT_140003210,&DAT_140003228);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031f8,&DAT_140003208);
        DAT_140007748 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_14000233c();
      if ((*plVar5 != 0) && (uVar6 = FUN_1400020f4((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_140002344();
      if ((*plVar5 != 0) && (uVar6 = FUN_1400020f4((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar8 = (ulonglong)*puVar7;
      uVar6 = FUN_140001850();
      iVar3 = (int)uVar6;
      bVar2 = FUN_14000235c();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar8 >> 8),1),'\0');
        return uVar6 & 0xffffffff;
      }
      goto LAB_140001fcc;
    }
  }
  FUN_14000234c(7);
LAB_140001fcc:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001FDC entry (size=18) ----

void entry(void)

{
  FUN_140002230();
  FUN_140001e60();
  return;
}

// ---- 0x140001FF0 __scrt_acquire_startup_lock (size=57) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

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
LAB_14000201e:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140007750 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140007750;
        pvVar1 = DAT_140007750;
      }
      DAT_140007750 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_14000201e;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x14000202C FUN_14000202c (size=58) ----

longlong FUN_14000202c(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140007758 = 1;
  }
  FUN_140002494();
  cVar1 = FUN_140002304();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002304();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002304();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002068 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_140007759 == '\0') {
    if (1 < param_1) {
      FUN_14000234c(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_140007760 = 0xffffffffffffffff;
      uRam0000000140007768 = 0xffffffffffffffff;
      _DAT_140007770 = 0xffffffffffffffff;
      _DAT_140007778 = 0xffffffffffffffff;
      uRam0000000140007780 = 0xffffffffffffffff;
      _DAT_140007788 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_140007760);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_140007778), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_140007759 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x1400020F4 FUN_1400020f4 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002181) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_1400020f4(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_14000216a;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000216a:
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

// ---- 0x14000218C __scrt_release_startup_lock (size=36) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_release_startup_lock(char param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (param_1 == '\0')) {
    LOCK();
    DAT_140007750 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x1400021B0 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140007758 == '\0') || (param_2 == '\0')) {
    FUN_140002304();
    FUN_140002304();
  }
  return 1;
}

// ---- 0x1400021DC _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_140007760 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140007760);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002218 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002230 FUN_140002230 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002230(void)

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

// ---- 0x1400022E0 FUN_1400022e0 (size=3) ----

undefined8 FUN_1400022e0(void)

{
  return 0;
}

// ---- 0x1400022E4 FUN_1400022e4 (size=6) ----

undefined8 FUN_1400022e4(void)

{
  return 1;
}

// ---- 0x1400022EC FUN_1400022ec (size=6) ----

undefined8 FUN_1400022ec(void)

{
  return 0x4000;
}

// ---- 0x1400022F4 FUN_1400022f4 (size=14) ----

void FUN_1400022f4(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400022fb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_140007790);
  return;
}

// ---- 0x140002304 FUN_140002304 (size=3) ----

undefined1 FUN_140002304(void)

{
  return 1;
}

// ---- 0x140002308 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x14000230C FUN_14000230c (size=8) ----

undefined * FUN_14000230c(void)

{
  return &DAT_1400077a0;
}

// ---- 0x140002314 FUN_140002314 (size=27) ----

void FUN_140002314(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_14000230c();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002330 FUN_140002330 (size=12) ----

bool FUN_140002330(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x14000233C FUN_14000233c (size=8) ----

undefined * FUN_14000233c(void)

{
  return &DAT_1400077c8;
}

// ---- 0x140002344 FUN_140002344 (size=8) ----

undefined * FUN_140002344(void)

{
  return &DAT_1400077c0;
}

// ---- 0x14000234C FUN_14000234c (size=5) ----

void FUN_14000234c(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x14000235C FUN_14000235c (size=82) ----

bool FUN_14000235c(void)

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

// ---- 0x1400023B0 FUN_1400023b0 (size=14) ----

void FUN_1400023b0(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400023b7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400023c0);
  return;
}

// ---- 0x1400023C0 FUN_1400023c0 (size=90) ----

undefined8 FUN_1400023c0(undefined8 *param_1)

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

// ---- 0x14000241C FUN_14000241c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000241c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003750; puVar1 < &DAT_140003750; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002458 FUN_140002458 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002458(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003760; puVar1 < &DAT_140003760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002494 FUN_140002494 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x00014000257f) */
/* WARNING: Removing unreachable block (ram,0x00014000256f) */
/* WARNING: Removing unreachable block (ram,0x00014000254a) */
/* WARNING: Removing unreachable block (ram,0x0001400024ce) */
/* WARNING: Removing unreachable block (ram,0x0001400024ac) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002494(void)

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
      DAT_1400077ac = DAT_1400077ac | 1;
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
      DAT_1400077ac = DAT_1400077ac | 2;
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
        _DAT_1400077b0 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400077b0) {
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

// ---- 0x140002730 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140002800 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002800. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002826 FUN_140002826 (size=29) ----

void FUN_140002826(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002844 FUN_140002844 (size=23) ----

bool FUN_140002844(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
