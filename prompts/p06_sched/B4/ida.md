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
- Decompiler track: `ida`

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

// ---- 0x140001070 sub_140001070 (size=130) ----
void __fastcall __noreturn sub_140001070(int a1)
{
  char *v1; // rbx
  int v2; // esi
  int v3; // edi
  int v4; // ecx

  v1 = (char *)&unk_140004100 + 48 * a1;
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
      SwitchToFiber(*(LPVOID *)qword_140006780);
      v2 = *((_DWORD *)v1 + 5);
    }
    while ( v3 < v2 );
  }
  while ( 1 )
    ;
}

// ---- 0x140001100 main (size=3011) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // rsi
  unsigned __int64 v5; // r13
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // rdi
  int v10; // eax
  char *v11; // rbp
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
  unsigned int v24; // r12d
  char *v25; // rbx
  int v26; // eax
  int v27; // r15d
  char *v28; // rbx
  int v29; // eax
  unsigned int v30; // r14d
  char *v31; // rbx
  int v32; // eax
  int v33; // ebp
  char *v34; // rsi
  size_t v35; // rax
  __int64 v36; // r8
  char v37; // dl
  unsigned __int8 v38; // dl
  __int64 v39; // rcx
  _OWORD *v40; // rbx
  int v41; // r12d
  int v42; // r11d
  int v43; // edi
  _QWORD *v44; // rbx
  __int64 v45; // r14
  LPVOID Fiber; // rax
  __int64 v47; // rdx
  __int64 v48; // r8
  __int64 v49; // rcx
  int v50; // r15d
  __int64 v51; // r14
  int v52; // r11d
  int v53; // r9d
  int v54; // r8d
  int v55; // eax
  __int64 v56; // rsi
  unsigned __int64 v57; // rdi
  unsigned __int64 v58; // rcx
  int v59; // edx
  bool v60; // cf
  __int64 v61; // rdi
  unsigned __int64 v62; // r10
  __int64 v63; // r8
  int v64; // edx
  unsigned __int64 v65; // rcx
  bool v66; // cf
  __int64 v67; // rcx
  char *v68; // r8
  __int64 v69; // rdx
  __int128 v70; // xmm2
  __int64 v71; // xmm3_8
  __int64 v72; // rdx
  __int64 v73; // r8
  __int64 v74; // rcx
  __int64 v75; // rdx
  __int64 v76; // r8
  __int64 v77; // rcx
  __int64 v78; // rdi
  char *v79; // rbx
  LPVOID *v80; // rcx
  int v81; // r9d
  __int64 v82; // r8
  __int64 v83; // rcx
  __int64 v84; // rdx
  int v85; // eax
  int v86; // r11d
  __int64 v87; // r10
  unsigned __int64 v88; // r8
  __int64 v89; // r9
  int v90; // ecx
  unsigned __int64 v91; // rdx
  bool v92; // cf
  __int64 v93; // xmm3_8
  __int128 v94; // xmm2
  __int64 v95; // rdx
  __int64 v96; // r8
  __int64 v97; // rcx
  int j; // edi
  __int64 v99; // rsi
  __int64 v100; // rbx
  int v101; // [rsp+20h] [rbp-B8h]
  char *Block; // [rsp+28h] [rbp-B0h]
  char *v103; // [rsp+30h] [rbp-A8h]
  __int64 v104; // [rsp+40h] [rbp-98h]
  char *Str; // [rsp+48h] [rbp-90h]
  char *String; // [rsp+50h] [rbp-88h]
  char *v107; // [rsp+58h] [rbp-80h]
  char *v108; // [rsp+60h] [rbp-78h]
  char *v109; // [rsp+68h] [rbp-70h]
  int v110; // [rsp+94h] [rbp-44h]
  char *EndPtr; // [rsp+98h] [rbp-40h] BYREF

  v3 = 4096;
  v103 = (char *)malloc(0x1000u);
  v4 = v103;
  if ( v103 == nullptr )
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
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
      v103 = v6;
    }
    v7 = _acrt_iob_func(0);
    v8 = fread(&v4[v5], 1u, v3 - v5, v7);
    v5 += v8;
  }
  while ( v8 != 0 );
  if ( v4 == nullptr )
    goto LABEL_14;
  v9 = 0;
  v10 = 0;
  v11 = v4;
  Block = v4;
  if ( v5 != 0 )
  {
    while ( 1 )
    {
      v12 = &v11[v9];
      v101 = v10 + 1;
      if ( v9 < v5 )
      {
        while ( 1 )
        {
          v13 = &v4[v9++];
          if ( *v13 == 10 )
            break;
          if ( v9 >= v5 )
            goto LABEL_16;
        }
        *v13 = 0;
        Block = v11;
        v103 = v4;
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
LABEL_75:
      if ( v9 >= v5 )
        goto LABEL_78;
      v10 = v101;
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
        *(&v104 + v18++) = (__int64)v12;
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
          v21 = *(_BYTE *)(v104 + v20++);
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
                v25 = v107;
                EndPtr = nullptr;
                if ( v107 != nullptr && *v107 != 0 )
                {
                  v26 = strtol(v107, &EndPtr, 10);
                  v27 = v26;
                  if ( EndPtr != v25 && *EndPtr == 0 && v26 != 0x80000000 )
                  {
                    v28 = v108;
                    EndPtr = nullptr;
                    if ( v108 != nullptr && *v108 != 0 )
                    {
                      v29 = strtol(v108, &EndPtr, 10);
                      v30 = v29;
                      if ( EndPtr != v28 && *EndPtr == 0 && v29 != 0x80000000 )
                      {
                        v31 = v109;
                        EndPtr = nullptr;
                        if ( v109 != nullptr && *v109 != 0 )
                        {
                          v32 = strtol(v109, &EndPtr, 10);
                          v33 = v32;
                          if ( EndPtr != v31 && *EndPtr == 0 && v32 != 0x80000000 )
                          {
                            v34 = Str;
                            v35 = strlen(Str);
                            if ( v35 - 1 <= 0xE )
                            {
                              v36 = 0;
                              while ( 1 )
                              {
                                v37 = Str[v36];
                                if ( (unsigned __int8)(v37 - 97) > 0x19u )
                                {
                                  v38 = v37 - 48;
                                  if ( v38 > 0x2Fu )
                                    break;
                                  v39 = 0x87FFFFFE03FFLL;
                                  if ( !_bittest64(&v39, v38) )
                                    break;
                                }
                                if ( ++v36 >= v35 )
                                {
                                  if ( v24 < 8
                                    && v27 >= 1
                                    && v27 <= 1000
                                    && v30 <= 0x3E8
                                    && v33 >= 1
                                    && v33 <= 1000
                                    && dword_140004700 < 32 )
                                  {
                                    v40 = (_OWORD *)((char *)&unk_140004100 + 48 * dword_140004700);
                                    *v40 = 0;
                                    v40[1] = 0;
                                    v40[2] = 0;
                                    memcpy(v40, v34, v35 + 1);
                                    v4 = v103;
                                    *((_DWORD *)v40 + 6) = v30;
                                    *((_DWORD *)v40 + 5) = v27;
                                    *((_DWORD *)v40 + 7) = v33;
                                    v11 = Block;
                                    *((_QWORD *)v40 + 5) = 0;
                                    *((_DWORD *)v40 + 4) = v24;
                                    ++dword_140004700;
                                    goto LABEL_75;
                                  }
                                  goto LABEL_77;
                                }
                              }
                            }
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
LABEL_77:
    sub_140001010("ERR task %d\n", v101);
    v41 = 2;
    goto LABEL_138;
  }
LABEL_78:
  if ( lpFiber != nullptr )
    goto LABEL_82;
  lpFiber = ConvertThreadToFiber(nullptr);
  if ( lpFiber != nullptr )
  {
    dword_1400067A0 = 1;
LABEL_82:
    v42 = 0;
    qword_140004F04 = 0;
    v43 = 0;
    qword_140004F24 = 0;
    qword_140006780 = (__int64)&lpFiber;
    qword_140004F44 = 0;
    qword_140004F0C = 0;
    qword_140004F2C = 0;
    qword_140004F4C = 0;
    qword_140004F14 = 0;
    qword_140004F34 = 0;
    qword_140004F54 = 0;
    qword_140004F1C = 0;
    qword_140004F3C = 0;
    qword_140004F5C = 0;
    dword_140006768 = 0;
    qword_140006770 = 0;
    qword_140006778 = 0;
    if ( dword_140004700 <= 0 )
      goto LABEL_87;
    do
    {
      v44 = malloc(0x20u);
      v45 = 48LL * v43;
      if ( v44 == nullptr )
        goto LABEL_104;
      v44[1] = sub_140001070;
      v44[2] = v43;
      *((_DWORD *)v44 + 6) = 0;
      Fiber = CreateFiber(0x10000u, StartAddress, v44);
      *v44 = Fiber;
      if ( Fiber == nullptr )
      {
        free(v44);
LABEL_104:
        *(_QWORD *)((char *)&unk_140004100 + v45 + 40) = 0;
        goto LABEL_105;
      }
      v47 = *((int *)&unk_140004100 + 12 * v43 + 4);
      *(_QWORD *)((char *)&unk_140004100 + v45 + 40) = v44;
      Block = v11;
      v48 = 4 * v47;
      v49 = *((int *)&unk_140004100 + v47 + 905);
      *((_DWORD *)&unk_140004100 + 64 * v47 + v49 + 385) = v43;
      *(_DWORD *)((char *)&unk_140004100 + v48 + 3620) = ((int)v49 + 1) % 64;
      ++v43;
      ++*(_DWORD *)((char *)&unk_140004100 + v48 + 3652);
    }
    while ( v43 < dword_140004700 );
    v42 = dword_140006768;
    Block = v11;
LABEL_87:
    v50 = dword_140004700;
    v41 = 0;
    if ( dword_140004700 > 0 )
    {
      while ( 2 )
      {
        if ( v42 > 0 )
        {
          do
          {
            if ( qword_140004F68 > (unsigned __int64)qword_140006770 )
              break;
            v51 = dword_140004F78;
            v52 = v42 - 1;
            v53 = 0;
            dword_140006768 = v52;
            qword_140004F68 = *((_QWORD *)&unk_140004100 + 3 * v52 + 461);
            unk_140004F70 = *(_OWORD *)((char *)&unk_140004100 + 24 * v52 + 3696);
            while ( 1 )
            {
              v54 = 2 * v53;
              v55 = v53;
              if ( 2 * v53 + 1 < v52 )
              {
                v56 = 24LL * v53;
                v57 = *(_QWORD *)((char *)&unk_140004100 + v56 + 3688);
                v58 = *((_QWORD *)&unk_140004100 + 3 * v54 + 464);
                v59 = 0;
                v60 = v58 < v57;
                if ( v58 == v57 )
                  v60 = *((_QWORD *)&unk_140004100 + 3 * v54 + 465) < *(_QWORD *)((char *)&unk_140004100 + v56 + 3696);
                LOBYTE(v59) = v60;
                if ( v59 != 0 )
                  v55 = 2 * v53 + 1;
              }
              if ( 2 * v53 + 2 < v52 )
              {
                v61 = 24LL * v55;
                v62 = *(_QWORD *)((char *)&unk_140004100 + v61 + 3688);
                v63 = 24LL * v54;
                v64 = 0;
                v65 = *(_QWORD *)((char *)&unk_140004100 + v63 + 3736);
                v66 = v65 < v62;
                if ( v65 == v62 )
                  v66 = *(_QWORD *)((char *)&unk_140004100 + v63 + 3744) < *(_QWORD *)((char *)&unk_140004100
                                                                                     + v61
                                                                                     + 3696);
                LOBYTE(v64) = v66;
                if ( v64 != 0 )
                  v55 = 2 * v53 + 2;
              }
              if ( v55 == v53 )
                break;
              v67 = v53;
              v53 = v55;
              v68 = (char *)&unk_140004100 + 24 * v67;
              v69 = 3LL * v55;
              v70 = *(_OWORD *)(v68 + 3688);
              v71 = *((_QWORD *)v68 + 463);
              *(_OWORD *)(v68 + 3688) = *(_OWORD *)((char *)&unk_140004100 + 24 * v55 + 3688);
              *((_QWORD *)v68 + 463) = *((_QWORD *)&unk_140004100 + 3 * v55 + 463);
              *(_OWORD *)((char *)&unk_140004100 + 8 * v69 + 3688) = v70;
              *((_QWORD *)&unk_140004100 + v69 + 463) = v71;
            }
            v72 = *((int *)&unk_140004100 + 12 * v51 + 4);
            v73 = 4 * v72;
            v74 = *((int *)&unk_140004100 + v72 + 905);
            *((_DWORD *)&unk_140004100 + 64 * v72 + v74 + 385) = v51;
            *(_DWORD *)((char *)&unk_140004100 + v73 + 3620) = ((int)v74 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_140004100 + v73 + 3652);
            v42 = dword_140006768;
          }
          while ( dword_140006768 > 0 );
          v11 = Block;
        }
        v75 = 7;
        if ( SHIDWORD(qword_140004F5C) > 0
          || (v75 = 6, (int)qword_140004F5C > 0)
          || (v75 = 5, SHIDWORD(qword_140004F54) > 0)
          || (v75 = 4, (int)qword_140004F54 > 0)
          || (v75 = 3, SHIDWORD(qword_140004F4C) > 0)
          || (v75 = 2, (int)qword_140004F4C > 0)
          || (v75 = 1, SHIDWORD(qword_140004F44) > 0) )
        {
LABEL_117:
          v76 = 4 * v75;
          v77 = *((int *)&unk_140004100 + v75 + 897);
          v78 = *((int *)&unk_140004100 + 64 * v75 + v77 + 385);
          *(_DWORD *)((char *)&unk_140004100 + v76 + 3588) = ((int)v77 + 1) % 64;
          --*(_DWORD *)((char *)&unk_140004100 + v76 + 3652);
          v79 = (char *)&unk_140004100 + 48 * v78;
          v80 = *((LPVOID **)v79 + 5);
          *((_DWORD *)v79 + 9) = 0;
          SwitchToFiber(*v80);
          if ( *((_DWORD *)v79 + 8) != 0 )
          {
            sub_140001010("done %s %llu\n", (const char *)&unk_140004100 + 48 * v78, qword_140006770);
            --v50;
          }
          else if ( *((_DWORD *)v79 + 9) != 0 )
          {
            v81 = dword_140006768;
            v82 = qword_140006778;
            v83 = 3LL * dword_140006768;
            ++qword_140006778;
            v84 = qword_140006770 + *((int *)v79 + 7);
            ++dword_140006768;
            v85 = v110;
            *((_QWORD *)&unk_140004100 + v83 + 461) = v84;
            *((_QWORD *)&unk_140004100 + v83 + 462) = v82;
            *((_DWORD *)&unk_140004100 + 2 * v83 + 926) = v78;
            *((_DWORD *)&unk_140004100 + 2 * v83 + 927) = v85;
            if ( v81 > 0 )
            {
              do
              {
                v86 = (v81 - 1) / 2;
                v87 = 24LL * v86;
                v88 = *(_QWORD *)((char *)&unk_140004100 + v87 + 3688);
                v89 = 24LL * (unsigned int)v81;
                v90 = 0;
                v91 = *(_QWORD *)((char *)&unk_140004100 + v89 + 3688);
                v92 = v91 < v88;
                if ( v91 == v88 )
                  v92 = *(_QWORD *)((char *)&unk_140004100 + v89 + 3696) < *(_QWORD *)((char *)&unk_140004100
                                                                                     + v87
                                                                                     + 3696);
                LOBYTE(v90) = v92;
                if ( v90 == 0 )
                  break;
                v93 = *(_QWORD *)((char *)&unk_140004100 + v89 + 3704);
                v94 = *(_OWORD *)((char *)&unk_140004100 + v89 + 3688);
                *(_OWORD *)((char *)&unk_140004100 + v89 + 3688) = *(_OWORD *)((char *)&unk_140004100 + v87 + 3688);
                *(_QWORD *)((char *)&unk_140004100 + v89 + 3704) = *(_QWORD *)((char *)&unk_140004100 + v87 + 3704);
                v81 = v86;
                *(_OWORD *)((char *)&unk_140004100 + v87 + 3688) = v94;
                *(_QWORD *)((char *)&unk_140004100 + v87 + 3704) = v93;
              }
              while ( v86 > 0 );
            }
          }
          else
          {
            v95 = *((int *)v79 + 4);
            v96 = 4 * v95;
            v97 = *((int *)&unk_140004100 + v95 + 905);
            *((_DWORD *)&unk_140004100 + 64 * v95 + v97 + 385) = v78;
            *(_DWORD *)((char *)&unk_140004100 + v96 + 3620) = ((int)v97 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_140004100 + v96 + 3652);
          }
          ++qword_140006770;
          v42 = dword_140006768;
        }
        else
        {
          if ( (int)qword_140004F44 > 0 )
          {
            v75 = 0;
            goto LABEL_117;
          }
          Block = v11;
          if ( v42 == 0 )
            break;
          qword_140006770 = qword_140004F68;
          Block = v11;
        }
        if ( v50 <= 0 )
          break;
        continue;
      }
    }
    sub_140001010("ticks %llu\n", qword_140006770);
    for ( j = 0; j < dword_140004700; *((_QWORD *)&unk_140004100 + v99 + 5) = 0 )
    {
      v99 = 6LL * j;
      v100 = *((_QWORD *)&unk_140004100 + 6 * j + 5);
      if ( v100 != 0 && *(_DWORD *)(v100 + 24) == 0 )
      {
        if ( *(_QWORD *)v100 != 0 )
          DeleteFiber(*(LPVOID *)v100);
        free((void *)v100);
      }
      ++j;
    }
    goto LABEL_138;
  }
  qword_140006780 = 0;
LABEL_105:
  puts("ERR mem");
  v41 = 3;
LABEL_138:
  free(Block);
  return v41;
}

// ---- 0x140001CD0 StartAddress (size=33) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

// ---- 0x140001FC7 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400022F0 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002338 nullsub_2 (size=1) ----
void nullsub_2()
{
  ;
}

// ---- 0x140002880 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400028A0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
