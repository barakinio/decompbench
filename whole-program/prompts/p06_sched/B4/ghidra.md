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
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p06_sched / B4

## File
- binary: `p06_sched.exe`
- sha256: `6a441cb05e8cb70edf1acb8fbedd0a7b09516f504b078566e46a7cd552e855c9`
- size: 13312 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1FA0 (VA 0x140001FA0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x18DC | 0x1A00 | 5.985 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xFC0 | 0x1000 | 4.237 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x27C0 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x18C | 0x200 | 3.041 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x30 | 0x200 | 0.674 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (11): `DeleteFiber`, `SwitchToFiber`, `ConvertThreadToFiber`, `CreateFiber`, `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `fread`, `__acrt_iob_func`, `__p__commode`, `puts`, `__stdio_common_vfprintf`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `_set_new_mode`, `free`, `realloc`, `malloc`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtol`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `_configure_narrow_argv`, `_exit`, `_set_app_type`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_seh_filter_exe`, `exit`, `terminate`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140004000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140003250, count 12)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

121 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `X;` |
| 0x140003008 | .rdata | ascii | `f;` |
| 0x140003010 | .rdata | ascii | `v;` |
| 0x140003050 | .rdata | ascii | `0<` |
| 0x140003060 | .rdata | ascii | `R<` |
| 0x140003068 | .rdata | ascii | `j<` |
| 0x140003098 | .rdata | ascii | `R>` |
| 0x1400030C0 | .rdata | ascii | `<>` |
| 0x1400030D0 | .rdata | ascii | `4=` |
| 0x1400030E0 | .rdata | ascii | `b=` |
| 0x140003100 | .rdata | ascii | `H=` |
| 0x140003110 | .rdata | ascii | `$=` |
| 0x140003158 | .rdata | ascii | `r>` |
| 0x140003190 | .rdata | ascii | `b>` |
| 0x1400031F0 | .rdata | ascii | `\`(` |
| 0x140003278 | .rdata | ascii | `P$` |
| 0x14000327C | .rdata | ascii | `\`(` |
| 0x140003290 | .rdata | ascii | `run %s %d` |
| 0x1400032A0 | .rdata | ascii | `done %s %llu` |
| 0x1400032B0 | .rdata | ascii | `ticks %llu` |
| 0x1400032C0 | .rdata | ascii | `ERR mem` |
| 0x1400032C8 | .rdata | ascii | `task` |
| 0x1400032D0 | .rdata | ascii | `ERR task %d` |
| 0x140003360 | .rdata | ascii | `P2` |
| 0x1400034A0 | .rdata | ascii | `{!` |
| 0x1400034AC | .rdata | ascii | `V&` |
| 0x1400037C4 | .rdata | ascii | `!)` |
| 0x14000383B | .rdata | ascii | `p@'` |
| 0x140003874 | .rdata | ascii | `@'` |
| 0x140003880 | .rdata | ascii | `]!` |
| 0x140003888 | .rdata | ascii | `]!` |
| 0x1400038D8 | .rdata | ascii | `D<` |
| 0x1400038F0 | .rdata | ascii | `\`0` |
| 0x140003904 | .rdata | ascii | `x1` |
| 0x140003908 | .rdata | ascii | `0:` |
| 0x14000391C | .rdata | ascii | ` :` |
| 0x140003930 | .rdata | ascii | `x:` |
| 0x14000393C | .rdata | ascii | `&?` |
| 0x140003944 | .rdata | ascii | `h:` |
| 0x140003950 | .rdata | ascii | `H?` |
| 0x140003958 | .rdata | ascii | `X:` |
| 0x140003964 | .rdata | ascii | `h?` |
| 0x14000396C | .rdata | ascii | `H;` |
| 0x140003998 | .rdata | ascii | `X;` |
| 0x1400039A0 | .rdata | ascii | `f;` |
| 0x1400039A8 | .rdata | ascii | `v;` |
| 0x1400039E8 | .rdata | ascii | `0<` |
| 0x1400039F8 | .rdata | ascii | `R<` |
| 0x140003A00 | .rdata | ascii | `j<` |
| 0x140003A30 | .rdata | ascii | `R>` |
| 0x140003A58 | .rdata | ascii | `<>` |
| 0x140003A68 | .rdata | ascii | `4=` |
| 0x140003A78 | .rdata | ascii | `b=` |
| 0x140003A98 | .rdata | ascii | `H=` |
| 0x140003AA8 | .rdata | ascii | `$=` |
| 0x140003AF0 | .rdata | ascii | `r>` |
| 0x140003B28 | .rdata | ascii | `b>` |
| 0x140003B5A | .rdata | ascii | `DeleteFiber` |
| 0x140003B68 | .rdata | ascii | `SwitchToFiber` |
| 0x140003B78 | .rdata | ascii | `ConvertThreadToFiber` |
| 0x140003B90 | .rdata | ascii | `CreateFiber` |
| 0x140003B9E | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003BB8 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003BCE | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003BE4 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003BFE | .rdata | ascii | `InitializeSListHead` |
| 0x140003C14 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C32 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C44 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C54 | .rdata | ascii | `__C_specific_handler` |
| 0x140003C6C | .rdata | ascii | `__current_exception` |
| 0x140003C82 | .rdata | ascii | `__current_exception_context` |
| 0x140003C9E | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003CB2 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003CC4 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003CDE | .rdata | ascii | `realloc` |
| 0x140003CE8 | .rdata | ascii | `puts` |
| 0x140003CF0 | .rdata | ascii | `strtol` |
| 0x140003CFA | .rdata | ascii | `free` |
| 0x140003D02 | .rdata | ascii | `fread` |
| 0x140003D0A | .rdata | ascii | `malloc` |
| 0x140003D14 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D22 | .rdata | utf16 | `eB` |
| 0x140003D26 | .rdata | ascii | `_set_app_type` |
| 0x140003D36 | .rdata | ascii | `__setusermatherr` |
| 0x140003D4A | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D64 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003D86 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003DA4 | .rdata | utf16 | `t6` |
| 0x140003DA8 | .rdata | ascii | `_initterm` |
| 0x140003DB0 | .rdata | utf16 | `m7` |
| 0x140003DB4 | .rdata | ascii | `_initterm_e` |
| 0x140003DBE | .rdata | utf16 | `eU` |
| 0x140003DC2 | .rdata | ascii | `exit` |
| 0x140003DCA | .rdata | ascii | `_exit` |
| 0x140003DCE | .rdata | utf16 | `tT` |
| 0x140003DD2 | .rdata | ascii | `_set_fmode` |
| 0x140003DE0 | .rdata | ascii | `__p___argc` |
| 0x140003DEE | .rdata | ascii | `__p___argv` |
| 0x140003DFC | .rdata | ascii | `_cexit` |
| 0x140003E06 | .rdata | ascii | `_c_exit` |
| 0x140003E0C | .rdata | utf16 | `t=` |
| 0x140003E10 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E3E | .rdata | ascii | `_configthreadlocale` |
| 0x140003E54 | .rdata | ascii | `_set_new_mode` |
| 0x140003E64 | .rdata | ascii | `__p__commode` |
| 0x140003E74 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003E90 | .rdata | ascii | `_register_onexit_function` |
| 0x140003EAC | .rdata | ascii | `_crt_atexit` |
| 0x140003EB6 | .rdata | utf16 | `tg` |
| 0x140003EBA | .rdata | ascii | `terminate` |
| 0x140003EC4 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003EE4 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003F04 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F26 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003F48 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003F68 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003F8C | .rdata | ascii | `memcpy` |
| 0x140003F96 | .rdata | ascii | `strlen` |
| 0x140003F9E | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  583b0000 00000000 663b0000 00000000
140003010  763b0000 00000000 8e3b0000 00000000
140003020  9c3b0000 00000000 b63b0000 00000000
140003030  cc3b0000 00000000 e23b0000 00000000
140003040  fc3b0000 00000000 123c0000 00000000
140003050  303c0000 00000000 00000000 00000000
140003060  523c0000 00000000 6a3c0000 00000000
140003070  803c0000 00000000 8a3f0000 00000000
140003080  00000000 00000000 ee3c0000 00000000
140003090  00000000 00000000 523e0000 00000000
1400030A0  f83c0000 00000000 dc3c0000 00000000
1400030B0  083d0000 00000000 00000000 00000000
1400030C0  3c3e0000 00000000 00000000 00000000
1400030D0  343d0000 00000000 00000000 00000000
1400030E0  623d0000 00000000 843d0000 00000000
1400030F0  a63d0000 00000000 b23d0000 00000000
140003100  483d0000 00000000 c83d0000 00000000
140003110  243d0000 00000000 de3d0000 00000000
140003120  ec3d0000 00000000 fa3d0000 00000000
140003130  043e0000 00000000 0e3e0000 00000000
140003140  123d0000 00000000 c03d0000 00000000
140003150  b83e0000 00000000 723e0000 00000000
140003160  8e3e0000 00000000 aa3e0000 00000000
140003170  00000000 00000000 d03d0000 00000000
140003180  003d0000 00000000 b03c0000 00000000
140003190  623e0000 00000000 e63c0000 00000000
1400031A0  c23c0000 00000000 00000000 00000000
1400031B0  943f0000 00000000 00000000 00000000
1400031C0  f0220040 01000000 f0220040 01000000
1400031D0  80280040 01000000 a0280040 01000000
1400031E0  a0280040 01000000 00000000 00000000
1400031F0  60280040 01000000 00000000 00000000
140003200  001e0040 01000000 00000000 00000000
140003210  00000000 00000000 301d0040 01000000
140003220  f01d0040 01000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  00000000 00000000 00000000 00000000
140003250  70100000 d01c0000 301d0000 f01d0000
140003260  001e0000 a01f0000 c01f0000 c0220000
140003270  f0220000 b0230000 50240000 60280000
140003280  ffffffff ffffffff ffffffff ffffffff
140003290  72756e20 25732025 640a0000 00000000
1400032A0  646f6e65 20257320 256c6c75 0a000000
1400032B0  7469636b 7320256c 6c750a00 00000000
1400032C0  45525220 6d656d00 7461736b 00000000
1400032D0  45525220 7461736b 2025640a 00000000
1400032E0  40010000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 00000000 00000000
140003310  00000000 00000000 00000000 00000000
140003320  00000000 00000000 00000000 00000000
140003330  00000000 00000000 00400040 01000000
140003340  00000000 00000000 00000000 00000000
140003350  c0310040 01000000 d0310040 01000000
140003360  50320040 01000000 0c000000 00000000
140003370  00750100 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  80340040 01000000 00000000 00000000
1400033F0  00000000 00000000 c8310040 01000000
140003400  d8310040 01000000 e0310040 01000000
140003410  e8310040 01000000 f0310040 01000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  18000000 03800380 98340000 20000000
140003490  b8340000 20000000 d51f0000 eb1f0000
1400034A0  7b210000 e5250000 f4250000 56260000
1400034B0  a6260000 fb260000 00100000 000d0000
1400034C0  301d0000 100a0000 dc270000 84000000
1400034D0  a6280000 36000000 00000000 00000000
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
140003760  00000000 00000000 00000000 00000000
140003770  00000000 00000000 00000000 00000000
140003780  00000000 00000000 00000000 00000000
140003790  011b0400 1b521770 16601530 010f0600
1400037A0  0f640700 0f340600 0f320b70 19200600
1400037B0  0e011700 07e005d0 03600230 dc270000
1400037C0  a0000000 21290800 29f41600 1e541c00
1400037D0  13c41e00 08741d00 00110000 96110000
1400037E0  ac370000 21000000 00110000 96110000
1400037F0  ac370000 21000800 00f41600 00c41e00
140003800  00741d00 00541c00 00110000 96110000
140003810  ac370000 01040100 04420000 00000000
140003820  01000000 01060200 06320230 090f0600
140003830  0f640900 0f340800 0f520b70 40270000
140003840  02000000 451e0000 4a1f0000 a6280000
140003850  4a1f0000 7e1f0000 901f0000 a6280000
140003860  4a1f0000 01060200 06320250 09040100
140003870  04220000 40270000 01000000 d3200000
140003880  5d210000 c4280000 5d210000 01020100
140003890  02500000 010d0400 0d340a00 0d520650
1400038A0  010a0400 0a340600 0a320670 01140800
1400038B0  14640700 14540600 14340500 14121070
1400038C0  01000000 00000000 01000000 98390000
1400038D0  00000000 00000000 443c0000 00300000
1400038E0  f8390000 00000000 00000000 9e3c0000
1400038F0  60300000 103b0000 00000000 00000000
140003900  c43e0000 78310000 303a0000 00000000
140003910  00000000 e43e0000 98300000 203a0000
140003920  00000000 00000000 043f0000 88300000
140003930  783a0000 00000000 00000000 263f0000
140003940  e0300000 683a0000 00000000 00000000
140003950  483f0000 d0300000 583a0000 00000000
140003960  00000000 683f0000 c0300000 483b0000
140003970  00000000 00000000 9e3f0000 b0310000
140003980  00000000 00000000 00000000 00000000
140003990  00000000 00000000 583b0000 00000000
1400039A0  663b0000 00000000 763b0000 00000000
1400039B0  8e3b0000 00000000 9c3b0000 00000000
1400039C0  b63b0000 00000000 cc3b0000 00000000
1400039D0  e23b0000 00000000 fc3b0000 00000000
1400039E0  123c0000 00000000 303c0000 00000000
1400039F0  00000000 00000000 523c0000 00000000
140003A00  6a3c0000 00000000 803c0000 00000000
140003A10  8a3f0000 00000000 00000000 00000000
140003A20  ee3c0000 00000000 00000000 00000000
140003A30  523e0000 00000000 f83c0000 00000000
140003A40  dc3c0000 00000000 083d0000 00000000
140003A50  00000000 00000000 3c3e0000 00000000
140003A60  00000000 00000000 343d0000 00000000
140003A70  00000000 00000000 623d0000 00000000
140003A80  843d0000 00000000 a63d0000 00000000
140003A90  b23d0000 00000000 483d0000 00000000
140003AA0  c83d0000 00000000 243d0000 00000000
140003AB0  de3d0000 00000000 ec3d0000 00000000
140003AC0  fa3d0000 00000000 043e0000 00000000
140003AD0  0e3e0000 00000000 123d0000 00000000
140003AE0  c03d0000 00000000 b83e0000 00000000
140003AF0  723e0000 00000000 8e3e0000 00000000
140003B00  aa3e0000 00000000 00000000 00000000
140003B10  d03d0000 00000000 003d0000 00000000
140003B20  b03c0000 00000000 623e0000 00000000
140003B30  e63c0000 00000000 c23c0000 00000000
140003B40  00000000 00000000 943f0000 00000000
140003B50  00000000 00000000 2f014465 6c657465
140003B60  46696265 7200d105 53776974 6368546f
140003B70  46696265 7200bb00 436f6e76 65727454
140003B80  68726561 64546f46 69626572 0000d900
140003B90  43726561 74654669 62657200 80045175
140003BA0  65727950 6572666f 726d616e 6365436f
140003BB0  756e7465 72004102 47657443 75727265
140003BC0  6e745072 6f636573 73496400 45024765
140003BD0  74437572 72656e74 54687265 61644964
140003BE0  00001903 47657453 79737465 6d54696d
140003BF0  65417346 696c6554 696d6500 9903496e
140003C00  69746961 6c697a65 534c6973 74486561
140003C10  6400b705 53657455 6e68616e 646c6564
140003C20  45786365 7074696f 6e46696c 74657200
140003C30  a4024765 744d6f64 756c6548 616e646c
140003C40  65570000 4b45524e 454c3332 2e646c6c
140003C50  00000800 5f5f435f 73706563 69666963
140003C60  5f68616e 646c6572 00001b00 5f5f6375
140003C70  7272656e 745f6578 63657074 696f6e00
140003C80  1c005f5f 63757272 656e745f 65786365
140003C90  7074696f 6e5f636f 6e746578 74005643
140003CA0  52554e54 494d4531 34302e64 6c6c0000
140003CB0  00005f5f 61637274 5f696f62 5f66756e
140003CC0  63000300 5f5f7374 64696f5f 636f6d6d
140003CD0  6f6e5f76 66707269 6e746600 1a007265
140003CE0  616c6c6f 63009300 70757473 00006100
140003CF0  73747274 6f6c0000 18006672 65650000
140003D00  83006672 65616400 19006d61 6c6c6f63
140003D10  00004000 5f736568 5f66696c 7465725f
140003D20  65786500 42005f73 65745f61 70705f74
140003D30  79706500 09005f5f 73657475 7365726d
140003D40  61746865 72720000 18005f63 6f6e6669
140003D50  67757265 5f6e6172 726f775f 61726776
140003D60  00003300 5f696e69 7469616c 697a655f
140003D70  6e617272 6f775f65 6e766972 6f6e6d65
140003D80  6e740000 28005f67 65745f69 6e697469
140003D90  616c5f6e 6172726f 775f656e 7669726f
140003DA0  6e6d656e 74003600 5f696e69 74746572
140003DB0  6d003700 5f696e69 74746572 6d5f6500
140003DC0  55006578 69740000 23005f65 78697400
140003DD0  54005f73 65745f66 6d6f6465 00000400
140003DE0  5f5f705f 5f5f6172 67630000 05005f5f
140003DF0  705f5f5f 61726776 00001600 5f636578
140003E00  69740000 15005f63 5f657869 74003d00
140003E10  5f726567 69737465 725f7468 72656164
140003E20  5f6c6f63 616c5f65 78655f61 74657869
140003E30  745f6361 6c6c6261 636b0000 08005f63
140003E40  6f6e6669 67746872 6561646c 6f63616c
140003E50  65001600 5f736574 5f6e6577 5f6d6f64
140003E60  65000100 5f5f705f 5f636f6d 6d6f6465
140003E70  00003400 5f696e69 7469616c 697a655f
140003E80  6f6e6578 69745f74 61626c65 00003c00
140003E90  5f726567 69737465 725f6f6e 65786974
140003EA0  5f66756e 6374696f 6e001e00 5f637274
140003EB0  5f617465 78697400 67007465 726d696e
140003EC0  61746500 6170692d 6d732d77 696e2d63
140003ED0  72742d73 7464696f 2d6c312d 312d302e
140003EE0  646c6c00 6170692d 6d732d77 696e2d63
140003EF0  72742d68 6561702d 6c312d31 2d302e64
140003F00  6c6c0000 6170692d 6d732d77 696e2d63
140003F10  72742d63 6f6e7665 72742d6c 312d312d
140003F20  302e646c 6c006170 692d6d73 2d77696e
140003F30  2d637274 2d72756e 74696d65 2d6c312d
140003F40  312d302e 646c6c00 6170692d 6d732d77
140003F50  696e2d63 72742d6d 6174682d 6c312d31
140003F60  2d302e64 6c6c0000 6170692d 6d732d77
140003F70  696e2d63 72742d6c 6f63616c 652d6c31
140003F80  2d312d30 2e646c6c 00003c00 6d656d63
140003F90  70790000 8b007374 726c656e 00006170
140003FA0  692d6d73 2d77696e 2d637274 2d737472
140003FB0  696e672d 6c312d31 2d302e64 6c6c0000
~~~

.data
~~~
140004000  32a2df2d 992b0000 00000000 00000000
140004010  00000000 00000000 00000000 00000000
140004020  00000000 00000000 00000000 00000000
140004030  00000000 00000000 00000000 00000000
140004040  cd5d20d2 66d4ffff ffffffff 01000000
140004050  01000000 02000000 00000800 00000000
140004060  00000002 00000000 ffffffff ffffffff
140004070  01000000 00000000 00000000 00000000
140004080  00000000 00000000 00000000 00000000
140004090  00000000 00000000 00000000 00000000
1400040A0  00000000 00000000 00000000 00000000
1400040B0  00000000 00000000 00000000 00000000
1400040C0  00000000 00000000 00000000 00000000
1400040D0  00000000 00000000 00000000 00000000
1400040E0  00000000 00000000 00000000 00000000
1400040F0  00000000 00000000 00000000 00000000
140004100  00000000 00000000 00000000 00000000
140004110  00000000 00000000 00000000 00000000
140004120  00000000 00000000 00000000 00000000
140004130  00000000 00000000 00000000 00000000
140004140  00000000 00000000 00000000 00000000
140004150  00000000 00000000 00000000 00000000
140004160  00000000 00000000 00000000 00000000
140004170  00000000 00000000 00000000 00000000
140004180  00000000 00000000 00000000 00000000
140004190  00000000 00000000 00000000 00000000
1400041A0  00000000 00000000 00000000 00000000
1400041B0  00000000 00000000 00000000 00000000
1400041C0  00000000 00000000 00000000 00000000
1400041D0  00000000 00000000 00000000 00000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140003418 -> 1400031F0 "`("  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000107B  sub rsp,20h
14000107F  movsxd rax,ecx
140001082  lea rbx,[rax+rax*2]
140001086  shl rbx,4
14000108A  lea rax,[0000000140004100h]
140001091  add rbx,rax
140001094  mov esi,dword ptr [rbx+14h]
140001097  test esi,esi
140001099  jle 00000001400010F0
14000109B  xor edi,edi
14000109D  nop dword ptr [rax]
1400010A0  mov r8d,edi
1400010A3  lea rcx,[0000000140003290h]
1400010AA  mov rdx,rbx
1400010AD  call 0000000140001010

140001579  mov dword ptr [rbx+14h],r15d
14000157D  lea r15,[00000001400032C8h]
140001584  mov dword ptr [rbx+1Ch],ebp
140001587  mov rbp,qword ptr [rsp+28h]
14000158C  mov qword ptr [rbx+28h],r14
140001590  mov dword ptr [rbx+10h],r12d
140001594  inc dword ptr [0000000140004700h]
14000159A  cmp rdi,r13
14000159D  jae 00000001400015C3
14000159F  mov eax,dword ptr [rsp+20h]
1400015A3  jmp 00000001400011E0
1400015A8  mov edx,dword ptr [rsp+20h]
1400015AC  lea rcx,[00000001400032D0h]
1400015B3  call 0000000140001010

140001A3E  mov dword ptr [r8+r13+0000000000000E04h],ecx
140001A46  lea rbx,[rdi+rdi*2]
140001A4A  dec dword ptr [r8+r13+0000000000000E44h]
140001A52  shl rbx,4
140001A56  add rbx,r13
140001A59  mov rcx,qword ptr [rbx+28h]
140001A5D  mov dword ptr [rbx+24h],r12d
140001A61  mov rcx,qword ptr [rcx]
140001A64  call qword ptr [0000000140003008h]
140001A6A  cmp dword ptr [rbx+20h],r12d
140001A6E  je 0000000140001AB4
140001A70  mov r8,qword ptr [0000000140006770h]
140001A77  lea rcx,[00000001400032A0h]
140001A7E  mov rdx,rbx
140001A81  call 0000000140001010

140001BF8  and ecx,8000003Fh
140001BFE  jge 0000000140001C07
140001C00  dec ecx
140001C02  or ecx,0FFFFFFC0h
140001C05  inc ecx
140001C07  mov dword ptr [r8+r13+0000000000000E24h],ecx
140001C0F  inc dword ptr [r8+r13+0000000000000E44h]
140001C17  inc qword ptr [0000000140006770h]
140001C1E  mov r11d,dword ptr [0000000140006768h]
140001C25  test r15d,r15d
140001C28  jg 0000000140001792
140001C2E  mov rdx,qword ptr [0000000140006770h]
140001C35  lea rcx,[00000001400032B0h]
140001C3C  call 0000000140001010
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
 * variant: B4
 * binary_sha256: 6a441cb05e8cb70edf1acb8fbedd0a7b09516f504b078566e46a7cd552e855c9
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_1400067b8;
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

// ---- 0x140001070 FUN_140001070 (size=130) ----

void FUN_140001070(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_140004114 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001010("run %s %d\n",&DAT_140004100 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_140004120 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_140004118 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_140004118 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_140004124 + lVar1) = 1;
      }
      SwitchToFiber((LPVOID)*DAT_140006780);
      uVar2 = *(uint *)(&DAT_140004114 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001100 FUN_140001100 (size=3011) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001100(void)

{
  int *piVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  void *pvVar8;
  FILE *pFVar9;
  char cVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  uint uVar15;
  void *pvVar16;
  FILE *_File;
  size_t sVar17;
  longlong lVar18;
  size_t sVar19;
  undefined8 *puVar20;
  LPVOID pvVar21;
  uint uVar22;
  char *pcVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  longlong lVar26;
  byte bVar27;
  size_t sVar28;
  char *pcVar29;
  longlong lVar30;
  void *pvVar31;
  int iVar32;
  ulonglong uVar33;
  FILE *pFVar34;
  size_t sVar35;
  int iVar36;
  bool bVar37;
  undefined1 auStack_d8 [32];
  uint local_b8;
  void *local_b0;
  void *local_a8;
  longlong local_98;
  char *local_90;
  char *local_88;
  char *local_80;
  char *local_78;
  char *local_70;
  undefined4 local_44;
  char *local_40;
  ulonglong local_38;
  
  local_38 = DAT_140004000 ^ (ulonglong)auStack_d8;
  sVar28 = 0x1000;
  local_a8 = malloc(0x1000);
  if (local_a8 != (void *)0x0) {
    sVar19 = 0;
    pvVar31 = local_a8;
    sVar35 = sVar19;
    do {
      pvVar16 = pvVar31;
      pvVar8 = local_a8;
      if (sVar35 == sVar28) {
        sVar28 = sVar28 * 2;
        pvVar16 = realloc(pvVar31,sVar28);
        pvVar8 = pvVar16;
        if (pvVar16 == (void *)0x0) {
          free(pvVar31);
          goto LAB_14000120c;
        }
      }
      local_a8 = pvVar8;
      _File = (FILE *)__acrt_iob_func(0);
      pFVar34 = (FILE *)(sVar28 - sVar35);
      sVar17 = fread((void *)((longlong)pvVar16 + sVar35),1,(size_t)pFVar34,_File);
      sVar35 = sVar35 + sVar17;
      pvVar31 = pvVar16;
    } while (sVar17 != 0);
    if (pvVar16 != (void *)0x0) {
      uVar33 = sVar19;
      local_b0 = pvVar16;
      if (sVar35 != 0) {
        do {
          uVar25 = 0;
          local_b8 = (int)sVar19 + 1;
          pcVar29 = (char *)(uVar33 + (longlong)pvVar16);
          do {
            if (sVar35 <= uVar33) goto LAB_140001249;
            pcVar23 = (char *)((longlong)pvVar31 + uVar33);
            uVar33 = uVar33 + 1;
          } while (*pcVar23 != '\n');
          *pcVar23 = '\0';
          local_b0 = pvVar16;
          local_a8 = pvVar31;
LAB_140001249:
          sVar28 = strlen(pcVar29);
          pcVar23 = pcVar29;
          if ((sVar28 != 0) && (pcVar29[sVar28 - 1] == '\r')) {
            pcVar29[sVar28 - 1] = '\0';
          }
          for (; (cVar10 = *pcVar23, cVar10 == ' ' || (cVar10 == '\t')); pcVar23 = pcVar23 + 1) {
          }
          if ((cVar10 != '\0') && (cVar10 != '#')) {
            uVar24 = uVar25;
            if (*pcVar29 != '\0') {
              do {
                if (7 < uVar24) break;
                for (; (cVar10 = *pcVar29, cVar10 == ' ' || (cVar10 == '\t')); pcVar29 = pcVar29 + 1
                    ) {
                }
                if (cVar10 == '\0') break;
                (&local_98)[uVar24] = (longlong)pcVar29;
                uVar24 = uVar24 + 1;
                do {
                  if ((cVar10 == ' ') || (cVar10 == '\t')) break;
                  cVar10 = pcVar29[1];
                  pcVar29 = pcVar29 + 1;
                } while (cVar10 != '\0');
                if (*pcVar29 == '\0') break;
                *pcVar29 = '\0';
                pcVar29 = pcVar29 + 1;
              } while (*pcVar29 != '\0');
              pcVar29 = local_88;
              if (uVar24 == 6) {
                do {
                  uVar24 = uVar25 + 1;
                  if (*(char *)(local_98 + uVar25) != (&DAT_1400032c8)[uVar25]) goto LAB_1400015a8;
                  uVar25 = uVar24;
                } while (uVar24 != 5);
                local_40 = (char *)0x0;
                if ((local_88 != (char *)0x0) && (*local_88 != '\0')) {
                  pFVar34 = (FILE *)0xa;
                  lVar11 = strtol(local_88,&local_40,10);
                  pcVar23 = local_80;
                  if ((local_40 != pcVar29) &&
                     ((((*local_40 == '\0' && (-0x80000000 < lVar11)) &&
                       (local_40 = (char *)0x0, local_80 != (char *)0x0)) && (*local_80 != '\0'))))
                  {
                    pFVar34 = (FILE *)0xa;
                    lVar12 = strtol(local_80,&local_40,10);
                    pcVar29 = local_78;
                    if ((((local_40 != pcVar23) && (*local_40 == '\0')) && (-0x80000000 < lVar12))
                       && ((local_40 = (char *)0x0, local_78 != (char *)0x0 && (*local_78 != '\0')))
                       ) {
                      pFVar34 = (FILE *)0xa;
                      lVar13 = strtol(local_78,&local_40,10);
                      pcVar23 = local_70;
                      if (((local_40 != pcVar29) &&
                          (((*local_40 == '\0' && (-0x80000000 < lVar13)) &&
                           (local_40 = (char *)0x0, local_70 != (char *)0x0)))) &&
                         (*local_70 != '\0')) {
                        pFVar34 = (FILE *)0xa;
                        lVar14 = strtol(local_70,&local_40,10);
                        pcVar29 = local_90;
                        if (((local_40 != pcVar23) && (*local_40 == '\0')) &&
                           ((-0x80000000 < lVar14 &&
                            (_File = (FILE *)strlen(local_90),
                            (undefined1 *)((longlong)&_File[-1]._tmpfname + 7U) < (undefined1 *)0xf)
                            ))) {
                          pFVar34 = (FILE *)0x0;
                          if (_File != (FILE *)0x0) {
                            do {
                              cVar10 = pcVar29[(longlong)pFVar34];
                              if ((0x19 < (byte)(cVar10 + 0x9fU)) &&
                                 ((bVar27 = cVar10 - 0x30, 0x2f < bVar27 ||
                                  ((0x87fffffe03ffU >> ((ulonglong)bVar27 & 0x3f) & 1) == 0))))
                              goto LAB_1400015a8;
                              pFVar34 = (FILE *)((longlong)&pFVar34->_ptr + 1);
                            } while (pFVar34 < _File);
                          }
                          if (((((-1 < lVar11) && (lVar11 < 8)) && (0 < lVar12)) &&
                              (((lVar12 < 0x3e9 && (-1 < lVar13)) &&
                               ((lVar13 < 0x3e9 && ((0 < lVar14 && (lVar14 < 0x3e9)))))))) &&
                             (lVar18 = (longlong)DAT_140004700, DAT_140004700 < 0x20)) {
                            lVar30 = lVar18 * 0x30;
                            pFVar34 = (FILE *)((longlong)&_File->_ptr + 1);
                            *(undefined8 *)(&DAT_140004100 + lVar30) = 0;
                            *(undefined8 *)(lVar30 + 0x140004108) = 0;
                            *(undefined8 *)(&DAT_140004110 + lVar18 * 0xc) = 0;
                            *(undefined8 *)(&DAT_140004118 + lVar30) = 0;
                            *(undefined8 *)(&DAT_140004120 + lVar30) = 0;
                            (&DAT_140004128)[lVar18 * 6] = 0;
                            memcpy(&DAT_140004100 + lVar30,pcVar29,(size_t)pFVar34);
                            *(long *)(&DAT_140004118 + lVar30) = lVar13;
                            *(long *)(&DAT_140004114 + lVar30) = lVar12;
                            *(long *)(&DAT_14000411c + lVar30) = lVar14;
                            (&DAT_140004128)[lVar18 * 6] = 0;
                            (&DAT_140004110)[lVar18 * 0xc] = lVar11;
                            DAT_140004700 = DAT_140004700 + 1;
                            pvVar16 = local_b0;
                            pvVar31 = local_a8;
                            goto LAB_14000159a;
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
LAB_1400015a8:
            FUN_140001010("ERR task %d\n",(ulonglong)local_b8,pFVar34,_File);
            goto LAB_140001c90;
          }
LAB_14000159a:
          if (sVar35 <= uVar33) break;
          sVar19 = (size_t)local_b8;
        } while( true );
      }
      if (DAT_140006788 == (LPVOID)0x0) {
        DAT_140006788 = ConvertThreadToFiber((LPVOID)0x0);
        if (DAT_140006788 != (LPVOID)0x0) {
          _DAT_1400067a0 = 1;
          goto LAB_1400015f7;
        }
        DAT_140006780 = (undefined8 *)0x0;
LAB_140001924:
        puts("ERR mem");
      }
      else {
LAB_1400015f7:
        _DAT_140004f04 = 0;
        iVar32 = 0;
        _DAT_140004f24 = 0;
        DAT_140006780 = &DAT_140006788;
        _DAT_140004f44 = 0;
        _DAT_140004f0c = 0;
        _DAT_140004f2c = 0;
        _DAT_140004f4c = 0;
        _DAT_140004f14 = 0;
        _DAT_140004f34 = 0;
        _DAT_140004f54 = 0;
        _DAT_140004f1c = 0;
        _DAT_140004f3c = 0;
        _DAT_140004f5c = 0;
        DAT_140006768 = 0;
        DAT_140006770 = (FILE *)0x0;
        DAT_140006778 = (FILE *)0x0;
        iVar36 = DAT_140004700;
        uVar2 = _DAT_140004f44;
        uVar3 = _DAT_140004f4c;
        uVar6 = _DAT_140004f54;
        uVar7 = _DAT_140004f5c;
        uVar22 = DAT_140006768;
        pFVar9 = DAT_140006770;
        if (0 < DAT_140004700) {
          do {
            puVar20 = (undefined8 *)malloc(0x20);
            lVar18 = (longlong)iVar32;
            if (puVar20 == (undefined8 *)0x0) {
LAB_14000191f:
              (&DAT_140004128)[lVar18 * 6] = 0;
              goto LAB_140001924;
            }
            puVar20[1] = FUN_140001070;
            puVar20[2] = lVar18;
            *(undefined4 *)(puVar20 + 3) = 0;
            pvVar21 = CreateFiber(0x10000,FUN_140001cd0,puVar20);
            *puVar20 = pvVar21;
            if (pvVar21 == (LPVOID)0x0) {
              free(puVar20);
              goto LAB_14000191f;
            }
            iVar36 = (&DAT_140004110)[lVar18 * 0xc];
            (&DAT_140004128)[lVar18 * 6] = puVar20;
            pFVar34 = (FILE *)((longlong)iVar36 * 4);
            iVar4 = pFVar34[0x6aaac50]._bufsiz;
            (&DAT_140004704)[(longlong)iVar36 * 0x40 + (longlong)iVar4] = iVar32;
            uVar22 = iVar4 + 1U & 0x8000003f;
            if ((int)uVar22 < 0) {
              uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
            }
            pFVar34[0x6aaac50]._bufsiz = uVar22;
            iVar32 = iVar32 + 1;
            piVar1 = (int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
            *piVar1 = *piVar1 + 1;
            local_b0 = pvVar16;
            iVar36 = DAT_140004700;
            uVar2 = _DAT_140004f44;
            uVar3 = _DAT_140004f4c;
            uVar6 = _DAT_140004f54;
            uVar7 = _DAT_140004f5c;
            uVar22 = DAT_140006768;
            pFVar9 = DAT_140006770;
          } while (iVar32 < DAT_140004700);
        }
        do {
          while( true ) {
            DAT_140006770 = pFVar9;
            _DAT_140004f44 = uVar2;
            _DAT_140004f4c = uVar3;
            _DAT_140004f54 = uVar6;
            _DAT_140004f5c = uVar7;
            if (iVar36 < 1) goto LAB_140001c2e;
            while ((_DAT_140004f44 = uVar2, _DAT_140004f4c = uVar3, _DAT_140004f54 = uVar6,
                   _DAT_140004f5c = uVar7, 0 < (int)uVar22 &&
                   (pvVar16 = local_b0, DAT_140004f68 <= DAT_140006770))) {
              iVar32 = DAT_140004f78;
              lVar30 = (longlong)DAT_140004f78;
              uVar22 = uVar22 - 1;
              lVar18 = (longlong)(int)uVar22;
              _File = (FILE *)0x0;
              DAT_140004f68 = (&DAT_140004f68)[lVar18 * 3];
              DAT_140004f70 = (&DAT_140004f70)[lVar18 * 3];
              _DAT_140004f78 = *(undefined8 *)(&DAT_140004f78 + lVar18 * 6);
              DAT_140006768 = uVar22;
              while( true ) {
                uVar5 = (uint)_File;
                iVar4 = uVar5 * 2;
                pFVar34 = _File;
                if ((int)(iVar4 + 1U) < (int)uVar22) {
                  bVar37 = (ulonglong)(&DAT_140004f80)[(longlong)iVar4 * 3] <
                           (&DAT_140004f68)[(longlong)(int)uVar5 * 3];
                  if ((FILE *)(&DAT_140004f80)[(longlong)iVar4 * 3] ==
                      (&DAT_140004f68)[(longlong)(int)uVar5 * 3]) {
                    bVar37 = (ulonglong)(&DAT_140004f88)[(longlong)iVar4 * 3] <
                             (ulonglong)(&DAT_140004f70)[(longlong)(int)uVar5 * 3];
                  }
                  if (bVar37) {
                    pFVar34 = (FILE *)(ulonglong)(iVar4 + 1U);
                  }
                }
                uVar15 = (uint)pFVar34;
                if ((int)(iVar4 + 2U) < (int)uVar22) {
                  bVar37 = (ulonglong)(&DAT_140004f98)[(longlong)iVar4 * 3] <
                           (&DAT_140004f68)[(longlong)(int)uVar15 * 3];
                  if ((FILE *)(&DAT_140004f98)[(longlong)iVar4 * 3] ==
                      (&DAT_140004f68)[(longlong)(int)uVar15 * 3]) {
                    bVar37 = (ulonglong)(&DAT_140004fa0)[(longlong)iVar4 * 3] <
                             (ulonglong)(&DAT_140004f70)[(longlong)(int)uVar15 * 3];
                  }
                  if (bVar37) {
                    uVar15 = iVar4 + 2U;
                  }
                }
                if (uVar15 == uVar5) break;
                lVar18 = (longlong)(int)uVar5;
                _File = (FILE *)(ulonglong)uVar15;
                lVar26 = (longlong)(int)uVar15;
                uVar3 = (&DAT_140004f70)[lVar26 * 3];
                uVar6 = (&DAT_140004f68)[lVar18 * 3];
                uVar7 = (&DAT_140004f70)[lVar18 * 3];
                uVar2 = *(undefined8 *)(&DAT_140004f78 + lVar18 * 6);
                (&DAT_140004f68)[lVar18 * 3] = (&DAT_140004f68)[lVar26 * 3];
                (&DAT_140004f70)[lVar18 * 3] = uVar3;
                *(undefined8 *)(&DAT_140004f78 + lVar18 * 6) =
                     *(undefined8 *)(&DAT_140004f78 + lVar26 * 6);
                (&DAT_140004f68)[lVar26 * 3] = (FILE *)uVar6;
                (&DAT_140004f70)[lVar26 * 3] = uVar7;
                *(undefined8 *)(&DAT_140004f78 + lVar26 * 6) = uVar2;
              }
              pFVar34 = (FILE *)((longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 4);
              iVar4 = pFVar34[0x6aaac50]._bufsiz;
              (&DAT_140004704)
              [(longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] = iVar32;
              uVar22 = iVar4 + 1U & 0x8000003f;
              if ((int)uVar22 < 0) {
                uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
              }
              pFVar34[0x6aaac50]._bufsiz = uVar22;
              piVar1 = (int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
              *piVar1 = *piVar1 + 1;
              uVar2 = _DAT_140004f44;
              uVar3 = _DAT_140004f4c;
              uVar6 = _DAT_140004f54;
              uVar7 = _DAT_140004f5c;
              uVar22 = DAT_140006768;
            }
            DAT_140004f60 = (int)((ulonglong)uVar7 >> 0x20);
            lVar18 = 7;
            if (DAT_140004f60 < 1) break;
LAB_140001a0e:
            iVar32 = (&DAT_140004704)[lVar18 * 0x40 + (longlong)(int)(&DAT_140004f04)[lVar18]];
            lVar30 = (longlong)iVar32;
            uVar22 = (&DAT_140004f04)[lVar18] + 1 & 0x8000003f;
            if ((int)uVar22 < 0) {
              uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
            }
            (&DAT_140004f04)[lVar18] = uVar22;
            (&DAT_140004f44)[lVar18] = (&DAT_140004f44)[lVar18] + -1;
            lVar18 = lVar30 * 0x30;
            puVar20 = (undefined8 *)(&DAT_140004128)[lVar30 * 6];
            *(undefined4 *)(&DAT_140004124 + lVar18) = 0;
            SwitchToFiber((LPVOID)*puVar20);
            pFVar34 = DAT_140006778;
            uVar22 = DAT_140006768;
            if (*(int *)(&DAT_140004120 + lVar18) == 0) {
              if (*(int *)(&DAT_140004124 + lVar18) == 0) {
                pFVar34 = (FILE *)((longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 4);
                iVar4 = pFVar34[0x6aaac50]._bufsiz;
                (&DAT_140004704)
                [(longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] = iVar32;
                uVar22 = iVar4 + 1U & 0x8000003f;
                if ((int)uVar22 < 0) {
                  uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
                }
                pFVar34[0x6aaac50]._bufsiz = uVar22;
                piVar1 = (int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
                *piVar1 = *piVar1 + 1;
              }
              else {
                _File = (FILE *)(longlong)(int)DAT_140006768;
                DAT_140006778 = (FILE *)((longlong)&DAT_140006778->_ptr + 1);
                DAT_140006768 = DAT_140006768 + 1;
                (&DAT_140004f68)[(longlong)_File * 3] =
                     (FILE *)((longlong)&DAT_140006770->_ptr +
                             (longlong)*(int *)(&DAT_14000411c + lVar18));
                (&DAT_140004f70)[(longlong)_File * 3] = pFVar34;
                (&DAT_140004f78)[(longlong)_File * 6] = iVar32;
                *(undefined4 *)(&DAT_140004f7c + (longlong)_File * 0x18) = local_44;
                while (0 < (int)uVar22) {
                  uVar22 = ((int)_File + -1) / 2;
                  lVar18 = (longlong)(int)uVar22;
                  pFVar34 = (&DAT_140004f68)[lVar18 * 3];
                  _File = (FILE *)(((ulonglong)_File & 0xffffffff) * 0x18);
                  bVar37 = *(FILE **)&_File[0x6aaac52]._cnt < pFVar34;
                  if (*(FILE **)&_File[0x6aaac52]._cnt == pFVar34) {
                    bVar37 = _File[0x6aaac52]._base < (char *)(&DAT_140004f70)[lVar18 * 3];
                  }
                  if (!bVar37) break;
                  uVar2 = *(undefined8 *)&_File[0x6aaac52]._flag;
                  uVar6 = *(undefined8 *)&_File[0x6aaac52]._cnt;
                  pcVar29 = _File[0x6aaac52]._base;
                  pcVar23 = (char *)(&DAT_140004f70)[lVar18 * 3];
                  *(FILE **)&_File[0x6aaac52]._cnt = (&DAT_140004f68)[lVar18 * 3];
                  _File[0x6aaac52]._base = pcVar23;
                  uVar3 = *(undefined8 *)(&DAT_140004f78 + lVar18 * 6);
                  _File[0x15556fd]._cnt = (int)uVar3;
                  *(int *)&_File[0x15556fd].field_0xc = (int)((ulonglong)uVar3 >> 0x20);
                  _File = (FILE *)(ulonglong)uVar22;
                  (&DAT_140004f68)[lVar18 * 3] = (FILE *)uVar6;
                  (&DAT_140004f70)[lVar18 * 3] = pcVar29;
                  *(undefined8 *)(&DAT_140004f78 + lVar18 * 6) = uVar2;
                }
              }
            }
            else {
              pFVar34 = DAT_140006770;
              FUN_140001010("done %s %llu\n",&DAT_140004100 + lVar18,DAT_140006770,_File);
              iVar36 = iVar36 + -1;
            }
            DAT_140006770 = (FILE *)((longlong)&DAT_140006770->_ptr + 1);
            uVar2 = _DAT_140004f44;
            uVar3 = _DAT_140004f4c;
            uVar6 = _DAT_140004f54;
            uVar7 = _DAT_140004f5c;
            uVar22 = DAT_140006768;
            pFVar9 = DAT_140006770;
          }
          DAT_140004f5c = (int)uVar7;
          lVar18 = 6;
          if (0 < DAT_140004f5c) goto LAB_140001a0e;
          DAT_140004f58 = (int)((ulonglong)uVar6 >> 0x20);
          lVar18 = 5;
          if (0 < DAT_140004f58) goto LAB_140001a0e;
          DAT_140004f54 = (int)uVar6;
          lVar18 = 4;
          if (0 < DAT_140004f54) goto LAB_140001a0e;
          DAT_140004f50 = (int)((ulonglong)uVar3 >> 0x20);
          lVar18 = 3;
          if (0 < DAT_140004f50) goto LAB_140001a0e;
          DAT_140004f4c = (int)uVar3;
          lVar18 = 2;
          if (0 < DAT_140004f4c) goto LAB_140001a0e;
          DAT_140004f48 = (int)((ulonglong)uVar2 >> 0x20);
          lVar18 = 1;
          if (0 < DAT_140004f48) goto LAB_140001a0e;
          DAT_140004f44 = (int)uVar2;
          if (0 < DAT_140004f44) {
            lVar18 = 0;
            goto LAB_140001a0e;
          }
          local_b0 = pvVar16;
          pFVar9 = DAT_140004f68;
        } while (uVar22 != 0);
LAB_140001c2e:
        FUN_140001010("ticks %llu\n",DAT_140006770,pFVar34,_File);
        iVar36 = 0;
        if (0 < DAT_140004700) {
          do {
            lVar18 = (longlong)iVar36;
            puVar20 = (undefined8 *)(&DAT_140004128)[lVar18 * 6];
            if ((puVar20 != (undefined8 *)0x0) && (*(int *)(puVar20 + 3) == 0)) {
              if ((LPVOID)*puVar20 != (LPVOID)0x0) {
                DeleteFiber((LPVOID)*puVar20);
              }
              free(puVar20);
            }
            iVar36 = iVar36 + 1;
            (&DAT_140004128)[lVar18 * 6] = 0;
          } while (iVar36 < DAT_140004700);
        }
      }
LAB_140001c90:
      free(local_b0);
      goto LAB_14000121e;
    }
  }
LAB_14000120c:
  puts("ERR mem");
LAB_14000121e:
  FUN_140001d10(local_38 ^ (ulonglong)auStack_d8);
  return;
}

// ---- 0x140001CD0 FUN_140001cd0 (size=33) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001cd0(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_140006788);
  } while( true );
}

// ---- 0x140001D10 FUN_140001d10 (size=30) ----

void FUN_140001d10(longlong param_1)

{
  if ((param_1 == DAT_140004000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001fc0();
  return;
}

// ---- 0x140001D30 FUN_140001d30 (size=182) ----

void FUN_140001d30(void)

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
  uVar5 = FUN_1400022cc();
  _set_fmode((int)uVar5);
  uVar5 = FUN_1400022c0();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000240c();
    atexit(FUN_140002450);
    uVar7 = FUN_1400022c4();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400022d4();
      bVar2 = FUN_140002318();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_1400022c0);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_1400022c0();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_1400022e4();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400022c0();
      uVar5 = thunk_FUN_1400022c0();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002334(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001DF0 FUN_140001df0 (size=16) ----

undefined8 FUN_140001df0(void)

{
  FUN_1400022fc();
  return 0;
}

// ---- 0x140001E00 FUN_140001e00 (size=25) ----

void FUN_140001e00(void)

{
  ulonglong uVar1;
  
  FUN_140002398();
  uVar1 = FUN_1400022c0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001E1C FUN_140001e1c (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_140001e1c(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar8;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140002004(1);
  if ((char)uVar4 == '\0') {
    FUN_140002334(7);
  }
  else {
    bVar1 = false;
    uVar8 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_140004080 != 1) {
      if (DAT_140004080 == 0) {
        DAT_140004080 = 1;
        iVar3 = _initterm_e(&DAT_140003210,&DAT_140003228);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031f8,&DAT_140003208);
        DAT_140004080 = 2;
      }
      else {
        bVar1 = true;
        uVar8 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_140002324();
      if ((*plVar5 != 0) && (uVar6 = FUN_1400020cc((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar8);
      }
      plVar5 = (longlong *)FUN_14000232c();
      if ((*plVar5 != 0) && (uVar6 = FUN_1400020cc((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      iVar3 = FUN_140001100();
      bVar2 = FUN_140002344();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return iVar3;
      }
      goto LAB_140001f88;
    }
  }
  FUN_140002334(7);
LAB_140001f88:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001FA0 entry (size=18) ----

void entry(void)

{
  FUN_140002208();
  FUN_140001e1c();
  return;
}

// ---- 0x140001FC0 FUN_140001fc0 (size=8) ----

void FUN_140001fc0(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001FC8 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001ff6:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140004088 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140004088;
        pvVar1 = DAT_140004088;
      }
      DAT_140004088 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001ff6;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002004 FUN_140002004 (size=58) ----

longlong FUN_140002004(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140004090 = 1;
  }
  FUN_14000248c();
  cVar1 = FUN_1400022e4();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_1400022e4();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_1400022e4();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002040 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_140004091 == '\0') {
    if (1 < param_1) {
      FUN_140002334(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_140004098 = 0xffffffffffffffff;
      uRam00000001400040a0 = 0xffffffffffffffff;
      _DAT_1400040a8 = 0xffffffffffffffff;
      _DAT_1400040b0 = 0xffffffffffffffff;
      uRam00000001400040b8 = 0xffffffffffffffff;
      _DAT_1400040c0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_140004098);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400040b0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_140004091 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x1400020CC FUN_1400020cc (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002159) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_1400020cc(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002142;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002142:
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

// ---- 0x140002164 __scrt_release_startup_lock (size=36) ----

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
    DAT_140004088 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002188 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140004090 == '\0') || (param_2 == '\0')) {
    FUN_1400022e4();
    FUN_1400022e4();
  }
  return 1;
}

// ---- 0x1400021B4 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_140004098 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140004098);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x1400021F0 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002208 FUN_140002208 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002208(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140004000 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140004000 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140004000 == 0x2b992ddfa232) {
      DAT_140004000 = 0x2b992ddfa233;
    }
  }
  _DAT_140004040 = ~DAT_140004000;
  return;
}

// ---- 0x1400022C0 FUN_1400022c0 (size=3) ----

undefined8 FUN_1400022c0(void)

{
  return 0;
}

// ---- 0x1400022C4 FUN_1400022c4 (size=6) ----

undefined8 FUN_1400022c4(void)

{
  return 1;
}

// ---- 0x1400022CC FUN_1400022cc (size=6) ----

undefined8 FUN_1400022cc(void)

{
  return 0x4000;
}

// ---- 0x1400022D4 FUN_1400022d4 (size=14) ----

void FUN_1400022d4(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400022db. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040d0);
  return;
}

// ---- 0x1400022E4 FUN_1400022e4 (size=3) ----

undefined1 FUN_1400022e4(void)

{
  return 1;
}

// ---- 0x1400022F0 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400022F4 FUN_1400022f4 (size=8) ----

undefined * FUN_1400022f4(void)

{
  return &DAT_1400040e0;
}

// ---- 0x1400022FC FUN_1400022fc (size=27) ----

void FUN_1400022fc(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400022f4();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002318 FUN_140002318 (size=12) ----

bool FUN_140002318(void)

{
  return DAT_14000404c == 0;
}

// ---- 0x140002324 FUN_140002324 (size=8) ----

undefined * FUN_140002324(void)

{
  return &DAT_1400067b0;
}

// ---- 0x14000232C FUN_14000232c (size=8) ----

undefined * FUN_14000232c(void)

{
  return &DAT_1400067a8;
}

// ---- 0x140002334 FUN_140002334 (size=5) ----

void FUN_140002334(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002344 FUN_140002344 (size=82) ----

bool FUN_140002344(void)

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

// ---- 0x140002398 FUN_140002398 (size=14) ----

void FUN_140002398(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000239f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400023b0);
  return;
}

// ---- 0x1400023B0 FUN_1400023b0 (size=90) ----

undefined8 FUN_1400023b0(undefined8 *param_1)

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

// ---- 0x14000240C FUN_14000240c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000240c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003778; puVar1 < &DAT_140003778; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002450 FUN_140002450 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002450(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003788; puVar1 < &DAT_140003788; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000248C FUN_14000248c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002577) */
/* WARNING: Removing unreachable block (ram,0x000140002567) */
/* WARNING: Removing unreachable block (ram,0x000140002542) */
/* WARNING: Removing unreachable block (ram,0x0001400024c6) */
/* WARNING: Removing unreachable block (ram,0x0001400024a4) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000248c(void)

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
    _DAT_140004058 = 0x8000;
    _DAT_140004060 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400040ec = DAT_1400040ec | 1;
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
      DAT_1400040ec = DAT_1400040ec | 2;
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
  _DAT_140004050 = 1;
  DAT_140004054 = 2;
  uVar7 = DAT_140004068 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140004050 = 2;
    DAT_140004054 = 6;
    uVar7 = DAT_140004068 & 0xffffffffffffffee;
  }
  DAT_140004068 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140004050 = 3;
      uVar5 = DAT_140004054 | 8;
      uVar7 = DAT_140004068;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140004050 = 5;
        uVar5 = DAT_140004054 | 0x28;
        uVar7 = DAT_140004068 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140004054 = DAT_140004054 | 0x68;
          _DAT_140004050 = 6;
          uVar5 = DAT_140004054;
          uVar7 = DAT_140004068 & 0xffffffffffffffd9;
        }
      }
      DAT_140004068 = uVar7;
      DAT_140004054 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140004068 = DAT_140004068 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_1400040f0 = uVar8 & 0x400ff;
        DAT_140004068 = DAT_140004068 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400040f0) {
          DAT_140004068 = DAT_140004068 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140004068 = DAT_140004068 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140002728 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004070 != 0;
}

// ---- 0x1400027DC FUN_1400027dc (size=29) ----

undefined8 FUN_1400027dc(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_1400027fc(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x1400027FC FUN_1400027fc (size=99) ----

void FUN_1400027fc(ulonglong param_1,longlong param_2,uint *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  uVar2 = param_1;
  if ((*param_3 & 4) != 0) {
    uVar2 = (longlong)(int)param_3[1] + param_1 & (longlong)(int)-param_3[2];
  }
  uVar1 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8);
  if ((*(byte *)(uVar1 + 3 + *(longlong *)(param_2 + 8)) & 0xf) != 0) {
    param_1 = ((ulonglong)*(byte *)(uVar1 + 3 + *(longlong *)(param_2 + 8)) & 0xfffffff0) + param_1;
  }
  FUN_140001d10(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140002880 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002880. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400028A6 FUN_1400028a6 (size=29) ----

void FUN_1400028a6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400028C4 FUN_1400028c4 (size=23) ----

bool FUN_1400028c4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
