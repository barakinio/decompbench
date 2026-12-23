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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001010 sub_140001010 (size=85) ----
int sub_140001010(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001070 sub_140001070 (size=300) ----
__int64 __fastcall sub_140001070(const char *Src, unsigned int a2, int a3, unsigned int a4, int a5)
{
  size_t v9; // r8
  __int64 v10; // r9
  __int64 v11; // rdx
  char v12; // al
  unsigned __int8 v13; // al
  _OWORD *v15; // rbx

  v9 = strlen(Src);
  if ( v9 - 1 <= 0xE )
  {
    v10 = 0;
    v11 = 0x87FFFFFE03FFLL;
    while ( 1 )
    {
      v12 = Src[v10];
      if ( (unsigned __int8)(v12 - 97) > 0x19u )
      {
        v13 = v12 - 48;
        if ( v13 > 0x2Fu || !_bittest64(&v11, v13) )
          break;
      }
      if ( ++v10 >= v9 )
      {
        if ( a2 <= 7 && (unsigned int)(a3 - 1) <= 0x3E7 && a4 <= 0x3E8 && (unsigned int)(a5 - 1) <= 0x3E7 )
        {
          if ( dword_1400056A0 >= 32 )
            return 0xFFFFFFFFLL;
          v15 = (_OWORD *)((char *)&unk_1400050A0 + 48 * dword_1400056A0);
          *v15 = 0;
          v15[1] = 0;
          v15[2] = 0;
          memcpy(v15, Src, v9 + 1);
          *((_DWORD *)v15 + 4) = a2;
          *((_DWORD *)v15 + 5) = a3;
          *((_DWORD *)v15 + 6) = a4;
          *((_DWORD *)v15 + 7) = a5;
          *((_QWORD *)v15 + 5) = 0;
          ++dword_1400056A0;
          return 1;
        }
        return 0;
      }
    }
  }
  return 0;
}

// ---- 0x1400011A0 sub_1400011A0 (size=1556) ----
__int64 sub_1400011A0()
{
  int v0; // edi
  __int64 v1; // rax
  __int64 v2; // rdx
  __int64 v3; // r8
  __int64 v4; // rcx
  int v5; // r15d
  int v6; // r11d
  __int64 v7; // r14
  int v8; // r11d
  int v9; // r9d
  int v10; // r8d
  int v11; // eax
  __int64 v12; // rsi
  unsigned __int64 v13; // rdi
  __int64 v14; // rbp
  int v15; // edx
  bool v16; // cf
  __int64 v17; // rdi
  unsigned __int64 v18; // r10
  __int64 v19; // r8
  int v20; // edx
  bool v21; // cf
  __int64 v22; // rcx
  char *v23; // r8
  __int128 v24; // xmm2
  __int64 v25; // xmm3_8
  __int64 v26; // rdx
  __int64 v27; // rdx
  __int64 v28; // r8
  __int64 v29; // rcx
  __int64 v30; // rdx
  __int64 v31; // r8
  __int64 v32; // rcx
  __int64 v33; // rdi
  char *v34; // rbx
  __int64 v35; // rcx
  int v36; // r9d
  __int64 v37; // r8
  __int64 v38; // rcx
  __int64 v39; // rdx
  int v40; // r11d
  __int64 v41; // r10
  unsigned __int64 v42; // r8
  __int64 v43; // r9
  int v44; // ecx
  bool v45; // cf
  __int64 v46; // xmm3_8
  __int128 v47; // xmm2
  __int64 v48; // rdx
  __int64 v49; // r8
  __int64 v50; // rcx
  int i; // edi
  __int64 v52; // rbx
  int v54; // [rsp+34h] [rbp-34h]

  qword_140007720 = sub_140001D30();
  if ( qword_140007720 == 0 )
    return 0;
  qword_140005EA4 = 0;
  qword_140005EC4 = 0;
  v0 = 0;
  qword_140005EE4 = 0;
  qword_140005EAC = 0;
  qword_140005ECC = 0;
  qword_140005EEC = 0;
  qword_140005EB4 = 0;
  qword_140005ED4 = 0;
  qword_140005EF4 = 0;
  qword_140005EBC = 0;
  qword_140005EDC = 0;
  qword_140005EFC = 0;
  dword_140007708 = 0;
  qword_140007710 = 0;
  qword_140007718 = 0;
  if ( dword_1400056A0 > 0 )
  {
    do
    {
      v1 = sub_140001C70(sub_1400017C0, v0);
      *((_QWORD *)&unk_1400050A0 + 6 * v0 + 5) = v1;
      if ( v1 == 0 )
        return 0;
      v2 = *((int *)&unk_1400050A0 + 12 * v0 + 4);
      v3 = 4 * v2;
      v4 = *((int *)&unk_1400050A0 + v2 + 905);
      *((_DWORD *)&unk_1400050A0 + 64 * v2 + v4 + 385) = v0;
      *(_DWORD *)((char *)&unk_1400050A0 + v3 + 3620) = ((int)v4 + 1) % 64;
      ++v0;
      ++*(_DWORD *)((char *)&unk_1400050A0 + v3 + 3652);
      v5 = dword_1400056A0;
    }
    while ( v0 < dword_1400056A0 );
    v6 = dword_140007708;
    if ( dword_1400056A0 > 0 )
    {
      do
      {
        if ( v6 > 0 )
        {
          do
          {
            if ( qword_140005F08 > (unsigned __int64)qword_140007710 )
              break;
            v7 = dword_140005F18;
            v8 = v6 - 1;
            v9 = 0;
            dword_140007708 = v8;
            qword_140005F08 = *((_QWORD *)&unk_1400050A0 + 3 * v8 + 461);
            unk_140005F10 = *(_OWORD *)((char *)&unk_1400050A0 + 24 * v8 + 3696);
            while ( 1 )
            {
              v10 = 2 * v9;
              v11 = v9;
              if ( 2 * v9 + 1 < v8 )
              {
                v12 = 24LL * v9;
                v13 = *(_QWORD *)((char *)&unk_1400050A0 + v12 + 3688);
                v14 = 24LL * v10;
                v15 = 0;
                v16 = *(_QWORD *)((char *)&unk_1400050A0 + v14 + 3712) < v13;
                if ( *(_QWORD *)((char *)&unk_1400050A0 + v14 + 3712) == v13 )
                  v16 = *(_QWORD *)((char *)&unk_1400050A0 + v14 + 3720) < *(_QWORD *)((char *)&unk_1400050A0
                                                                                     + v12
                                                                                     + 3696);
                LOBYTE(v15) = v16;
                if ( v15 != 0 )
                  v11 = 2 * v9 + 1;
              }
              if ( 2 * v9 + 2 < v8 )
              {
                v17 = 24LL * v11;
                v18 = *(_QWORD *)((char *)&unk_1400050A0 + v17 + 3688);
                v19 = 24LL * v10;
                v20 = 0;
                v21 = *(_QWORD *)((char *)&unk_1400050A0 + v19 + 3736) < v18;
                if ( *(_QWORD *)((char *)&unk_1400050A0 + v19 + 3736) == v18 )
                  v21 = *(_QWORD *)((char *)&unk_1400050A0 + v19 + 3744) < *(_QWORD *)((char *)&unk_1400050A0
                                                                                     + v17
                                                                                     + 3696);
                LOBYTE(v20) = v21;
                if ( v20 != 0 )
                  v11 = 2 * v9 + 2;
              }
              if ( v11 == v9 )
                break;
              v22 = v9;
              v9 = v11;
              v23 = (char *)&unk_1400050A0 + 24 * v22;
              v24 = *(_OWORD *)(v23 + 3688);
              v25 = *((_QWORD *)v23 + 463);
              v26 = 3LL * v11;
              *(_OWORD *)(v23 + 3688) = *(_OWORD *)((char *)&unk_1400050A0 + 24 * v11 + 3688);
              *((_QWORD *)v23 + 463) = *((_QWORD *)&unk_1400050A0 + 3 * v11 + 463);
              *(_OWORD *)((char *)&unk_1400050A0 + 8 * v26 + 3688) = v24;
              *((_QWORD *)&unk_1400050A0 + v26 + 463) = v25;
            }
            v27 = *((int *)&unk_1400050A0 + 12 * v7 + 4);
            v28 = 4 * v27;
            v29 = *((int *)&unk_1400050A0 + v27 + 905);
            *((_DWORD *)&unk_1400050A0 + 64 * v27 + v29 + 385) = v7;
            *(_DWORD *)((char *)&unk_1400050A0 + v28 + 3620) = ((int)v29 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_1400050A0 + v28 + 3652);
            v6 = dword_140007708;
          }
          while ( dword_140007708 > 0 );
        }
        v30 = 7;
        if ( SHIDWORD(qword_140005EFC) <= 0 )
        {
          v30 = 6;
          if ( (int)qword_140005EFC <= 0 )
          {
            v30 = 5;
            if ( SHIDWORD(qword_140005EF4) <= 0 )
            {
              v30 = 4;
              if ( (int)qword_140005EF4 <= 0 )
              {
                v30 = 3;
                if ( SHIDWORD(qword_140005EEC) <= 0 )
                {
                  v30 = 2;
                  if ( (int)qword_140005EEC <= 0 )
                  {
                    v30 = 1;
                    if ( SHIDWORD(qword_140005EE4) <= 0 )
                    {
                      if ( (int)qword_140005EE4 <= 0 )
                      {
                        if ( v6 == 0 )
                          break;
                        qword_140007710 = qword_140005F08;
                        continue;
                      }
                      v30 = 0;
                    }
                  }
                }
              }
            }
          }
        }
        v31 = 4 * v30;
        v32 = *((int *)&unk_1400050A0 + v30 + 897);
        v33 = *((int *)&unk_1400050A0 + 64 * v30 + v32 + 385);
        *(_DWORD *)((char *)&unk_1400050A0 + v31 + 3588) = ((int)v32 + 1) % 64;
        --*(_DWORD *)((char *)&unk_1400050A0 + v31 + 3652);
        v34 = (char *)&unk_1400050A0 + 48 * v33;
        v35 = *((_QWORD *)v34 + 5);
        *((_DWORD *)v34 + 9) = 0;
        sub_140001D70(v35);
        if ( *((_DWORD *)v34 + 8) != 0 )
        {
          sub_140001010("done %s %llu\n", (const char *)&unk_1400050A0 + 48 * v33, qword_140007710);
          --v5;
        }
        else if ( *((_DWORD *)v34 + 9) != 0 )
        {
          v36 = dword_140007708;
          v37 = qword_140007718;
          v38 = 3LL * dword_140007708;
          ++qword_140007718;
          v39 = qword_140007710 + *((int *)v34 + 7);
          ++dword_140007708;
          *((_QWORD *)&unk_1400050A0 + v38 + 461) = v39;
          *((_QWORD *)&unk_1400050A0 + v38 + 462) = v37;
          *((_DWORD *)&unk_1400050A0 + 2 * v38 + 926) = v33;
          *((_DWORD *)&unk_1400050A0 + 2 * v38 + 927) = v54;
          if ( v36 > 0 )
          {
            do
            {
              v40 = (v36 - 1) / 2;
              v41 = 24LL * v40;
              v42 = *(_QWORD *)((char *)&unk_1400050A0 + v41 + 3688);
              v43 = 24LL * (unsigned int)v36;
              v44 = 0;
              v45 = *(_QWORD *)((char *)&unk_1400050A0 + v43 + 3688) < v42;
              if ( *(_QWORD *)((char *)&unk_1400050A0 + v43 + 3688) == v42 )
                v45 = *(_QWORD *)((char *)&unk_1400050A0 + v43 + 3696) < *(_QWORD *)((char *)&unk_1400050A0 + v41 + 3696);
              LOBYTE(v44) = v45;
              if ( v44 == 0 )
                break;
              v46 = *(_QWORD *)((char *)&unk_1400050A0 + v43 + 3704);
              v47 = *(_OWORD *)((char *)&unk_1400050A0 + v43 + 3688);
              *(_OWORD *)((char *)&unk_1400050A0 + v43 + 3688) = *(_OWORD *)((char *)&unk_1400050A0 + v41 + 3688);
              *(_QWORD *)((char *)&unk_1400050A0 + v43 + 3704) = *(_QWORD *)((char *)&unk_1400050A0 + v41 + 3704);
              v36 = v40;
              *(_OWORD *)((char *)&unk_1400050A0 + v41 + 3688) = v47;
              *(_QWORD *)((char *)&unk_1400050A0 + v41 + 3704) = v46;
            }
            while ( v40 > 0 );
          }
        }
        else
        {
          v48 = *((int *)v34 + 4);
          v49 = 4 * v48;
          v50 = *((int *)&unk_1400050A0 + v48 + 905);
          *((_DWORD *)&unk_1400050A0 + 64 * v48 + v50 + 385) = v33;
          *(_DWORD *)((char *)&unk_1400050A0 + v49 + 3620) = ((int)v50 + 1) % 64;
          ++*(_DWORD *)((char *)&unk_1400050A0 + v49 + 3652);
        }
        ++qword_140007710;
        v6 = dword_140007708;
      }
      while ( v5 > 0 );
    }
  }
  sub_140001010("ticks %llu\n", qword_140007710);
  for ( i = 0; i < dword_1400056A0; *((_QWORD *)&unk_1400050A0 + v52 + 5) = 0 )
  {
    v52 = 6LL * i;
    sub_140001D00(*((void **)&unk_1400050A0 + 6 * i++ + 5));
  }
  return 1;
}

// ---- 0x1400017C0 sub_1400017C0 (size=130) ----
void __fastcall __noreturn sub_1400017C0(int a1)
{
  char *v1; // rbx
  int v2; // esi
  int v3; // edi
  int v4; // ecx

  v1 = (char *)&unk_1400050A0 + 48 * a1;
  v2 = *((_DWORD *)v1 + 5);
  if ( v2 > 0 )
  {
    v3 = 0;
    do
    {
      sub_140001010("run %s %d\n", v1, v3++);
      if ( v3 == v2 )
      {
        *((_DWORD *)v1 + 8) = 1;
      }
      else
      {
        v4 = *((_DWORD *)v1 + 6);
        if ( v4 > 0 && v3 % v4 == 0 )
          *((_DWORD *)v1 + 9) = 1;
      }
      sub_140001D70(qword_140007720);
      v2 = *((_DWORD *)v1 + 5);
    }
    while ( v3 < v2 );
  }
  while ( 1 )
    ;
}

// ---- 0x140001850 main (size=1021) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r12
  unsigned __int64 v5; // r15
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  int v9; // r13d
  unsigned __int64 v10; // r14
  char *v11; // rdi
  const char *v12; // rbx
  char *v13; // rax
  size_t v15; // rax
  const char *i; // rcx
  char v17; // al
  unsigned __int64 v18; // rcx
  char v19; // al
  __int64 v20; // rcx
  char v21; // al
  char *v22; // rbx
  int v23; // eax
  unsigned int v24; // ebp
  char *v25; // rbx
  int v26; // eax
  int v27; // esi
  char *v28; // rbx
  int v29; // eax
  unsigned int v30; // edi
  char *v31; // rbx
  int v32; // eax
  int v33; // ebx
  _QWORD v34[2]; // [rsp+30h] [rbp-78h]
  char *String; // [rsp+40h] [rbp-68h]
  char *v36; // [rsp+48h] [rbp-60h]
  char *v37; // [rsp+50h] [rbp-58h]
  char *v38; // [rsp+58h] [rbp-50h]
  char *v39; // [rsp+B0h] [rbp+8h]
  char *EndPtr; // [rsp+B8h] [rbp+10h] BYREF

  v3 = 4096;
  v4 = (char *)malloc(0x1000u);
  if ( v4 != nullptr )
  {
    v5 = 0;
    do
    {
      if ( v5 == v3 )
      {
        v3 *= 2LL;
        v6 = (char *)realloc(v4, v3);
        if ( v6 == nullptr )
        {
          free(v4);
          goto LABEL_14;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = 0;
    v10 = 0;
    if ( v5 != 0 )
    {
      v11 = v4;
      v39 = v4;
      while ( 1 )
      {
        ++v9;
        v12 = &v11[v10];
        if ( v10 < v5 )
        {
          while ( 1 )
          {
            v13 = &v4[v10++];
            if ( *v13 == 10 )
              break;
            if ( v10 >= v5 )
              goto LABEL_16;
          }
          *v13 = 0;
          v39 = v11;
        }
LABEL_16:
        v15 = strlen(v12);
        if ( v15 != 0 && v12[v15 - 1] == 13 )
          v12[v15 - 1] = 0;
        for ( i = v12; ; ++i )
        {
          v17 = *i;
          if ( *i != 32 && v17 != 9 )
            break;
        }
        if ( v17 != 0 && v17 != 35 )
          break;
LABEL_63:
        if ( v10 >= v5 )
        {
          v4 = v39;
          goto LABEL_65;
        }
      }
      v18 = 0;
      if ( *v12 != 0 )
      {
        do
        {
          if ( v18 >= 8 )
            break;
          while ( 1 )
          {
            v19 = *v12;
            if ( *v12 != 32 && v19 != 9 )
              break;
            ++v12;
          }
          if ( v19 == 0 )
            break;
          v34[v18++] = v12;
          do
          {
            if ( v19 == 32 )
              break;
            if ( v19 == 9 )
              break;
            v19 = *++v12;
          }
          while ( v19 != 0 );
          if ( *v12 == 0 )
            break;
          *v12++ = 0;
        }
        while ( *v12 != 0 );
        if ( v18 == 6 )
        {
          v20 = 0;
          while ( 1 )
          {
            v21 = *(_BYTE *)(v34[0] + v20++);
            if ( v21 != aTask[v20 - 1] )
              break;
            if ( v20 == 5 )
            {
              v22 = String;
              EndPtr = nullptr;
              if ( String != nullptr && *String != 0 )
              {
                v23 = strtol(String, &EndPtr, 10);
                v24 = v23;
                if ( EndPtr != v22 && *EndPtr == 0 && v23 != 0x80000000 )
                {
                  v25 = v36;
                  EndPtr = nullptr;
                  if ( v36 != nullptr && *v36 != 0 )
                  {
                    v26 = strtol(v36, &EndPtr, 10);
                    v27 = v26;
                    if ( EndPtr != v25 && *EndPtr == 0 && v26 != 0x80000000 )
                    {
                      v28 = v37;
                      EndPtr = nullptr;
                      if ( v37 != nullptr && *v37 != 0 )
                      {
                        v29 = strtol(v37, &EndPtr, 10);
                        v30 = v29;
                        if ( EndPtr != v28 && *EndPtr == 0 && v29 != 0x80000000 )
                        {
                          v31 = v38;
                          EndPtr = nullptr;
                          if ( v38 != nullptr && *v38 != 0 )
                          {
                            v32 = strtol(v38, &EndPtr, 10);
                            if ( EndPtr != v31
                              && *EndPtr == 0
                              && v32 != 0x80000000
                              && (int)sub_140001070((const char *)v34[1], v24, v27, v30, v32) > 0 )
                            {
                              v11 = v39;
                              goto LABEL_63;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
              break;
            }
          }
        }
      }
      sub_140001010("ERR task %d\n", v9);
      v4 = v39;
      v33 = 2;
    }
    else
    {
LABEL_65:
      v33 = 0;
      if ( (unsigned int)sub_1400011A0() == 0 )
      {
        puts("ERR mem");
        v33 = 3;
      }
    }
    free(v4);
    return v33;
  }
  else
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140001C50 StartAddress (size=31) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

// ---- 0x140001C70 sub_140001C70 (size=130) ----
_QWORD *__fastcall sub_140001C70(__int64 a1, __int64 a2)
{
  _QWORD *v4; // rax
  _QWORD *v5; // rbx
  LPVOID Fiber; // rax

  v4 = malloc(0x20u);
  v5 = v4;
  if ( v4 == nullptr )
    return nullptr;
  v4[1] = a1;
  v4[2] = a2;
  *((_DWORD *)v4 + 6) = 0;
  Fiber = CreateFiber(0x10000u, (LPFIBER_START_ROUTINE)StartAddress, v4);
  *v5 = Fiber;
  if ( Fiber == nullptr )
  {
    free(v5);
    return nullptr;
  }
  return v5;
}

// ---- 0x140001D00 sub_140001D00 (size=48) ----
void __fastcall sub_140001D00(void **Block)
{
  void *v2; // rcx

  if ( Block != nullptr && *((_DWORD *)Block + 6) == 0 )
  {
    v2 = *Block;
    if ( v2 != nullptr )
      DeleteFiber(v2);
    free(Block);
  }
}

// ---- 0x140001D30 sub_140001D30 (size=61) ----
LPVOID *sub_140001D30()
{
  LPVOID *result; // rax

  if ( lpFiber == nullptr )
  {
    result = (LPVOID *)ConvertThreadToFiber(nullptr);
    lpFiber = result;
    if ( result == nullptr )
      return result;
    dword_140007740 = 1;
  }
  return &lpFiber;
}

// ---- 0x140001D70 sub_140001D70 (size=10) ----
void __fastcall sub_140001D70(LPVOID *a1)
{
  SwitchToFiber(*a1);
}

// ---- 0x140002308 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002350 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002800 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002820 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
