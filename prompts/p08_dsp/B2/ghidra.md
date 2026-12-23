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
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p08_dsp / B2

## File
- binary: `p08_dsp.exe`
- sha256: `6c91c7ef36450e6f46fb477ae95d5786d1cc5d4ad568b9ec4035a24bf5ba0693`
- size: 14336 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2070 (VA 0x140002070)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x18FC | 0x1A00 | 6.211 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x108A | 0x1200 | 4.023 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x130 | 0x200 | 0.573 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x228 | 0x400 | 2.357 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.657 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `memcpy`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`
- **api-ms-win-crt-math-l1-1-0.dll** (4): `__setusermatherr`, `llround`, `cos`, `sin`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `fread`, `__acrt_iob_func`, `__p__commode`, `__stdio_common_vfprintf`, `puts`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `malloc`, `_set_new_mode`, `free`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtol`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_set_app_type`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_seh_filter_exe`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_initterm_e`, `_crt_atexit`, `_initialize_onexit_table`, `_register_onexit_function`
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

130 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `P<` |
| 0x140003008 | .rdata | ascii | `j<` |
| 0x140003050 | .rdata | ascii | `(=` |
| 0x140003058 | .rdata | ascii | `>=` |
| 0x140003088 | .rdata | ascii | `0?` |
| 0x1400030B8 | .rdata | ascii | `n=` |
| 0x1400030C0 | .rdata | ascii | `x=` |
| 0x1400030C8 | .rdata | ascii | `~=` |
| 0x1400030E0 | .rdata | ascii | `&>` |
| 0x1400030E8 | .rdata | ascii | `@>` |
| 0x1400030F0 | .rdata | ascii | `b>` |
| 0x140003158 | .rdata | ascii | `P?` |
| 0x140003160 | .rdata | ascii | `l?` |
| 0x140003188 | .rdata | ascii | `@?` |
| 0x140003259 | .rdata | ascii | `-DT` |
| 0x140003260 | .rdata | ascii | `ERR usage` |
| 0x140003270 | .rdata | ascii | `ERR mem` |
| 0x140003278 | .rdata | ascii | `fir` |
| 0x140003280 | .rdata | ascii | `ERR input` |
| 0x14000328C | .rdata | ascii | `%d` |
| 0x140003290 | .rdata | ascii | `iir` |
| 0x140003294 | .rdata | ascii | `fft` |
| 0x140003298 | .rdata | ascii | `%d %d` |
| 0x140003308 | .rdata | ascii | `@P` |
| 0x1400034A0 | .rdata | ascii | `7"` |
| 0x1400034B0 | .rdata | ascii | `B'` |
| 0x14000377F | .rdata | ascii | `p!` |
| 0x140003794 | .rdata | ascii | `p7` |
| 0x1400037A4 | .rdata | ascii | `p7` |
| 0x1400037B3 | .rdata | ascii | `0!` |
| 0x1400037E8 | .rdata | ascii | `#T` |
| 0x1400037EC | .rdata | ascii | `#4` |
| 0x140003800 | .rdata | ascii | `!/` |
| 0x140003840 | .rdata | ascii | ` 8` |
| 0x140003850 | .rdata | ascii | ` 8` |
| 0x140003944 | .rdata | ascii | `" ` |
| 0x14000394C | .rdata | ascii | `" ` |
| 0x140003950 | .rdata | ascii | `V ` |
| 0x140003954 | .rdata | ascii | `h ` |
| 0x14000395C | .rdata | ascii | `" ` |
| 0x1400039EC | .rdata | ascii | `\\=` |
| 0x1400039F0 | .rdata | ascii | `@0` |
| 0x1400039F4 | .rdata | ascii | `H;` |
| 0x140003A18 | .rdata | ascii | `p1` |
| 0x140003A2C | .rdata | ascii | `x0` |
| 0x140003A40 | .rdata | ascii | `h0` |
| 0x140003A44 | .rdata | ascii | `@<` |
| 0x140003A50 | .rdata | ascii | `$@` |
| 0x140003A58 | .rdata | ascii | `p;` |
| 0x140003A64 | .rdata | ascii | `F@` |
| 0x140003A6C | .rdata | ascii | `8;` |
| 0x140003A78 | .rdata | ascii | `h@` |
| 0x140003A98 | .rdata | ascii | `P<` |
| 0x140003AA0 | .rdata | ascii | `j<` |
| 0x140003AE8 | .rdata | ascii | `(=` |
| 0x140003AF0 | .rdata | ascii | `>=` |
| 0x140003B20 | .rdata | ascii | `0?` |
| 0x140003B50 | .rdata | ascii | `n=` |
| 0x140003B58 | .rdata | ascii | `x=` |
| 0x140003B60 | .rdata | ascii | `~=` |
| 0x140003B78 | .rdata | ascii | `&>` |
| 0x140003B80 | .rdata | ascii | `@>` |
| 0x140003B88 | .rdata | ascii | `b>` |
| 0x140003BF0 | .rdata | ascii | `P?` |
| 0x140003BF8 | .rdata | ascii | `l?` |
| 0x140003C20 | .rdata | ascii | `@?` |
| 0x140003C52 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003C6C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003C82 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C98 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003CB2 | .rdata | ascii | `InitializeSListHead` |
| 0x140003CC8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003CE6 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003CF8 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003D08 | .rdata | ascii | `memcpy` |
| 0x140003D12 | .rdata | ascii | `__C_specific_handler` |
| 0x140003D2A | .rdata | ascii | `__current_exception` |
| 0x140003D40 | .rdata | ascii | `__current_exception_context` |
| 0x140003D5C | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003D70 | .rdata | ascii | `llround` |
| 0x140003D7A | .rdata | ascii | `cos` |
| 0x140003D80 | .rdata | ascii | `sin` |
| 0x140003D86 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003D98 | .rdata | ascii | `fread` |
| 0x140003DA0 | .rdata | ascii | `puts` |
| 0x140003DA8 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003DC2 | .rdata | ascii | `free` |
| 0x140003DCA | .rdata | ascii | `malloc` |
| 0x140003DD4 | .rdata | ascii | `realloc` |
| 0x140003DDA | .rdata | utf16 | `ca` |
| 0x140003DDE | .rdata | ascii | `strtol` |
| 0x140003DE8 | .rdata | ascii | `strlen` |
| 0x140003DF2 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003E00 | .rdata | utf16 | `eB` |
| 0x140003E04 | .rdata | ascii | `_set_app_type` |
| 0x140003E14 | .rdata | ascii | `__setusermatherr` |
| 0x140003E28 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003E42 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003E64 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003E82 | .rdata | utf16 | `t6` |
| 0x140003E86 | .rdata | ascii | `_initterm` |
| 0x140003E8E | .rdata | utf16 | `m7` |
| 0x140003E92 | .rdata | ascii | `_initterm_e` |
| 0x140003E9C | .rdata | utf16 | `eU` |
| 0x140003EA0 | .rdata | ascii | `exit` |
| 0x140003EA8 | .rdata | ascii | `_exit` |
| 0x140003EAC | .rdata | utf16 | `tT` |
| 0x140003EB0 | .rdata | ascii | `_set_fmode` |
| 0x140003EBE | .rdata | ascii | `__p___argc` |
| 0x140003ECC | .rdata | ascii | `__p___argv` |
| 0x140003EDA | .rdata | ascii | `_cexit` |
| 0x140003EE4 | .rdata | ascii | `_c_exit` |
| 0x140003EEA | .rdata | utf16 | `t=` |
| 0x140003EEE | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003F1C | .rdata | ascii | `_configthreadlocale` |
| 0x140003F32 | .rdata | ascii | `_set_new_mode` |
| 0x140003F42 | .rdata | ascii | `__p__commode` |
| 0x140003F52 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003F6E | .rdata | ascii | `_register_onexit_function` |
| 0x140003F8A | .rdata | ascii | `_crt_atexit` |
| 0x140003F94 | .rdata | utf16 | `tg` |
| 0x140003F98 | .rdata | ascii | `terminate` |
| 0x140003FA2 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003FC2 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003FE2 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004002 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140004024 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004046 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004068 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  503c0000 00000000 6a3c0000 00000000
140003010  803c0000 00000000 963c0000 00000000
140003020  b03c0000 00000000 c63c0000 00000000
140003030  e43c0000 00000000 00000000 00000000
140003040  063d0000 00000000 103d0000 00000000
140003050  283d0000 00000000 3e3d0000 00000000
140003060  00000000 00000000 dc3d0000 00000000
140003070  00000000 00000000 d23d0000 00000000
140003080  c83d0000 00000000 303f0000 00000000
140003090  c03d0000 00000000 00000000 00000000
1400030A0  1a3f0000 00000000 00000000 00000000
1400030B0  123e0000 00000000 6e3d0000 00000000
1400030C0  783d0000 00000000 7e3d0000 00000000
1400030D0  00000000 00000000 023e0000 00000000
1400030E0  263e0000 00000000 403e0000 00000000
1400030F0  623e0000 00000000 843e0000 00000000
140003100  f03d0000 00000000 9e3e0000 00000000
140003110  a63e0000 00000000 963f0000 00000000
140003120  bc3e0000 00000000 ca3e0000 00000000
140003130  d83e0000 00000000 e23e0000 00000000
140003140  ec3e0000 00000000 903e0000 00000000
140003150  883f0000 00000000 503f0000 00000000
140003160  6c3f0000 00000000 00000000 00000000
140003170  ae3e0000 00000000 963d0000 00000000
140003180  843d0000 00000000 403f0000 00000000
140003190  a63d0000 00000000 9e3d0000 00000000
1400031A0  00000000 00000000 e63d0000 00000000
1400031B0  00000000 00000000 9c230040 01000000
1400031C0  9c230040 01000000 a0280040 01000000
1400031D0  c0280040 01000000 c0280040 01000000
1400031E0  00000000 00000000 d0270040 01000000
1400031F0  00000000 00000000 d81e0040 01000000
140003200  00000000 00000000 00000000 00000000
140003210  101e0040 01000000 c81e0040 01000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  00000000 00000000 00000000 00000000
140003250  00000000 0000e040 182d4454 fb2119c0
140003260  45525220 75736167 65000000 00000000
140003270  45525220 6d656d00 66697200 00000000
140003280  45525220 696e7075 74000000 25640a00
140003290  69697200 66667400 25642025 640a0000
1400032A0  ffffffff ffffffff ffffffff ffffffff
1400032B0  40010000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 00000000 00000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 40500040 01000000
140003310  00000000 00000000 00000000 00000000
140003320  b8310040 01000000 c8310040 01000000
140003330  00000000 00000000 00000000 00000000
140003340  00010000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  80340040 01000000 00000000 00000000
1400033C0  00000000 00000000 c0310040 01000000
1400033D0  d0310040 01000000 d8310040 01000000
1400033E0  e0310040 01000000 e8310040 01000000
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
140003490  b8340000 18000000 91200000 a7200000
1400034A0  37220000 81260000 90260000 f2260000
1400034B0  42270000 97270000 00100000 b00d0000
1400034C0  101e0000 c0090000 c6280000 36000000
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
140003760  00000000 00000000 00000000 00000000
140003770  01160600 16640600 16340500 16e01470
140003780  210d0400 0df40400 05540300 20140000
140003790  3e140000 70370000 21000000 20140000
1400037A0  3e140000 70370000 01060400 06e00470
1400037B0  03600230 211d0800 1df40800 12d40700
1400037C0  0ac40600 05540500 f0140000 23150000
1400037D0  a8370000 21000000 f0140000 23150000
1400037E0  a8370000 01230b00 23541702 23341602
1400037F0  23010e02 16f014e0 12d01070 0f600000
140003800  212f0800 2f980301 21880401 10780501
140003810  08680601 00100000 44100000 e4370000
140003820  21000000 00100000 44100000 e4370000
140003830  21080200 08c41502 eb100000 5c120000
140003840  20380000 21000000 eb100000 5c120000
140003850  20380000 011b0400 1b521770 16601530
140003860  010a0400 0a340a00 0a720670 01110900
140003870  11820df0 0be009d0 07c00570 04600350
140003880  02300000 01080300 08c204f0 02700000
140003890  21190600 19c40b00 14640c00 08341000
1400038A0  20160000 4c160000 84380000 210f0400
1400038B0  0fe40a00 08541100 4c160000 dc160000
1400038C0  90380000 21000000 4c160000 dc160000
1400038D0  90380000 21000400 00e40a00 00541100
1400038E0  4c160000 dc160000 90380000 21000a00
1400038F0  00e40a00 00c40b00 00640c00 00541100
140003900  00341000 20160000 4c160000 84380000
140003910  01040100 04120000 01060200 06320230
140003920  01040100 04420000 090f0600 0f640900
140003930  0f340800 0f520b70 d6270000 02000000
140003940  1d1f0000 22200000 c6280000 22200000
140003950  56200000 68200000 c6280000 22200000
140003960  01060200 06320250 09040100 04220000
140003970  d6270000 01000000 8f210000 19220000
140003980  e4280000 19220000 01020100 02500000
140003990  010d0400 0d340a00 0d520650 010a0400
1400039A0  0a340600 0a320670 01140800 14640700
1400039B0  14540600 14340500 14121070 00000000
1400039C0  01000000 00000000 01000000 983a0000
1400039D0  00000000 00000000 f83c0000 00300000
1400039E0  d83a0000 00000000 00000000 5c3d0000
1400039F0  40300000 483b0000 00000000 00000000
140003A00  a23f0000 b0300000 083c0000 00000000
140003A10  00000000 c23f0000 70310000 103b0000
140003A20  00000000 00000000 e23f0000 78300000
140003A30  003b0000 00000000 00000000 02400000
140003A40  68300000 403c0000 00000000 00000000
140003A50  24400000 a8310000 703b0000 00000000
140003A60  00000000 46400000 d8300000 383b0000
140003A70  00000000 00000000 68400000 a0300000
140003A80  00000000 00000000 00000000 00000000
140003A90  00000000 00000000 503c0000 00000000
140003AA0  6a3c0000 00000000 803c0000 00000000
140003AB0  963c0000 00000000 b03c0000 00000000
140003AC0  c63c0000 00000000 e43c0000 00000000
140003AD0  00000000 00000000 063d0000 00000000
140003AE0  103d0000 00000000 283d0000 00000000
140003AF0  3e3d0000 00000000 00000000 00000000
140003B00  dc3d0000 00000000 00000000 00000000
140003B10  d23d0000 00000000 c83d0000 00000000
140003B20  303f0000 00000000 c03d0000 00000000
140003B30  00000000 00000000 1a3f0000 00000000
140003B40  00000000 00000000 123e0000 00000000
140003B50  6e3d0000 00000000 783d0000 00000000
140003B60  7e3d0000 00000000 00000000 00000000
140003B70  023e0000 00000000 263e0000 00000000
140003B80  403e0000 00000000 623e0000 00000000
140003B90  843e0000 00000000 f03d0000 00000000
140003BA0  9e3e0000 00000000 a63e0000 00000000
140003BB0  963f0000 00000000 bc3e0000 00000000
140003BC0  ca3e0000 00000000 d83e0000 00000000
140003BD0  e23e0000 00000000 ec3e0000 00000000
140003BE0  903e0000 00000000 883f0000 00000000
140003BF0  503f0000 00000000 6c3f0000 00000000
140003C00  00000000 00000000 ae3e0000 00000000
140003C10  963d0000 00000000 843d0000 00000000
140003C20  403f0000 00000000 a63d0000 00000000
140003C30  9e3d0000 00000000 00000000 00000000
140003C40  e63d0000 00000000 00000000 00000000
140003C50  80045175 65727950 6572666f 726d616e
140003C60  6365436f 756e7465 72004102 47657443
140003C70  75727265 6e745072 6f636573 73496400
140003C80  45024765 74437572 72656e74 54687265
140003C90  61644964 00001903 47657453 79737465
140003CA0  6d54696d 65417346 696c6554 696d6500
140003CB0  9903496e 69746961 6c697a65 534c6973
140003CC0  74486561 6400b705 53657455 6e68616e
140003CD0  646c6564 45786365 7074696f 6e46696c
140003CE0  74657200 a4024765 744d6f64 756c6548
140003CF0  616e646c 65570000 4b45524e 454c3332
140003D00  2e646c6c 00003c00 6d656d63 70790000
140003D10  08005f5f 435f7370 65636966 69635f68
140003D20  616e646c 65720000 1b005f5f 63757272
140003D30  656e745f 65786365 7074696f 6e001c00
140003D40  5f5f6375 7272656e 745f6578 63657074
140003D50  696f6e5f 636f6e74 65787400 56435255
140003D60  4e54494d 45313430 2e646c6c 0000d700
140003D70  6c6c726f 756e6400 9000636f 73001201
140003D80  73696e00 00005f5f 61637274 5f696f62
140003D90  5f66756e 63008300 66726561 64009300
140003DA0  70757473 00000300 5f5f7374 64696f5f
140003DB0  636f6d6d 6f6e5f76 66707269 6e746600
140003DC0  18006672 65650000 19006d61 6c6c6f63
140003DD0  00001a00 7265616c 6c6f6300 61007374
140003DE0  72746f6c 00008b00 7374726c 656e0000
140003DF0  40005f73 65685f66 696c7465 725f6578
140003E00  65004200 5f736574 5f617070 5f747970
140003E10  65000900 5f5f7365 74757365 726d6174
140003E20  68657272 00001800 5f636f6e 66696775
140003E30  72655f6e 6172726f 775f6172 67760000
140003E40  33005f69 6e697469 616c697a 655f6e61
140003E50  72726f77 5f656e76 69726f6e 6d656e74
140003E60  00002800 5f676574 5f696e69 7469616c
140003E70  5f6e6172 726f775f 656e7669 726f6e6d
140003E80  656e7400 36005f69 6e697474 65726d00
140003E90  37005f69 6e697474 65726d5f 65005500
140003EA0  65786974 00002300 5f657869 74005400
140003EB0  5f736574 5f666d6f 64650000 04005f5f
140003EC0  705f5f5f 61726763 00000500 5f5f705f
140003ED0  5f5f6172 67760000 16005f63 65786974
140003EE0  00001500 5f635f65 78697400 3d005f72
140003EF0  65676973 7465725f 74687265 61645f6c
140003F00  6f63616c 5f657865 5f617465 7869745f
140003F10  63616c6c 6261636b 00000800 5f636f6e
140003F20  66696774 68726561 646c6f63 616c6500
140003F30  16005f73 65745f6e 65775f6d 6f646500
140003F40  01005f5f 705f5f63 6f6d6d6f 64650000
140003F50  34005f69 6e697469 616c697a 655f6f6e
140003F60  65786974 5f746162 6c650000 3c005f72
140003F70  65676973 7465725f 6f6e6578 69745f66
140003F80  756e6374 696f6e00 1e005f63 72745f61
140003F90  74657869 74006700 7465726d 696e6174
140003FA0  65006170 692d6d73 2d77696e 2d637274
140003FB0  2d6d6174 682d6c31 2d312d30 2e646c6c
140003FC0  00006170 692d6d73 2d77696e 2d637274
140003FD0  2d737464 696f2d6c 312d312d 302e646c
140003FE0  6c006170 692d6d73 2d77696e 2d637274
140003FF0  2d686561 702d6c31 2d312d30 2e646c6c
140004000  00006170 692d6d73 2d77696e 2d637274
140004010  2d636f6e 76657274 2d6c312d 312d302e
140004020  646c6c00 6170692d 6d732d77 696e2d63
140004030  72742d73 7472696e 672d6c31 2d312d30
140004040  2e646c6c 00006170 692d6d73 2d77696e
140004050  2d637274 2d72756e 74696d65 2d6c312d
140004060  312d302e 646c6c00 6170692d 6d732d77
140004070  696e2d63 72742d6c 6f63616c 652d6c31
140004080  2d31 2d302e64 6c6c0000
~~~

.data
~~~
140005000  75980000 ffffffff 01000000 00000000
140005010  01000000 02000000 00000800 00000000
140005020  00000002 00000000 ffffffff ffffffff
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
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001799  js 0000000140001807
14000179B  mov r9,rbp
14000179E  mov qword ptr [rsp+20h],rdi
1400017A3  mov r8,r15
1400017A6  lea rcx,[rsp+40h]
1400017AB  mov edx,r14d
1400017AE  call 0000000140001420
1400017B3  xor ebx,ebx
1400017B5  test ebp,ebp
1400017B7  jle 00000001400017D6
1400017B9  nop dword ptr [rax+0000000000000000h]
1400017C0  movsx edx,word ptr [rdi+rbx*2]
1400017C4  lea rcx,[000000014000328Ch]
1400017CB  call 0000000140001D50

140001916  movzx edx,word ptr [rsp+42h]
14000191B  movzx ecx,word ptr [rsp+40h]
140001920  mov qword ptr [rsp+38h],rdi
140001925  mov qword ptr [rsp+30h],rbp
14000192A  mov qword ptr [rsp+28h],r14
14000192F  mov word ptr [rsp+20h],ax
140001934  call 00000001400014F0
140001939  xor ebx,ebx
14000193B  test ebp,ebp
14000193D  jle 0000000140001956
14000193F  nop
140001940  movsx edx,word ptr [rdi+rbx*2]
140001944  lea rcx,[000000014000328Ch]
14000194B  call 0000000140001D50

140001A81  cmp eax,edi
140001A83  jne 0000000140001AE2
140001A89  mov r9,r15
140001A8C  mov r8,r14
140001A8F  mov rdx,rbp
140001A92  mov ecx,edi
140001A94  call 0000000140001000
140001A99  xor ebx,ebx
140001A9B  test edi,edi
140001A9D  jle 0000000140001ABA
140001A9F  nop
140001AA0  mov r8d,dword ptr [r15+rbx*4]
140001AA4  lea rcx,[0000000140003298h]
140001AAB  mov edx,dword ptr [r14+rbx*4]
140001AAF  call 0000000140001D50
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
 * variant: B2
 * binary_sha256: 6c91c7ef36450e6f46fb477ae95d5786d1cc5d4ad568b9ec4035a24bf5ba0693
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=1051) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001000(uint param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int *piVar3;
  undefined8 *puVar4;
  undefined4 uVar5;
  undefined1 auVar6 [12];
  undefined1 auVar7 [12];
  undefined1 auVar8 [12];
  undefined1 auVar9 [12];
  uint uVar10;
  int iVar11;
  longlong lVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  ulonglong uVar17;
  longlong lVar18;
  int iVar19;
  longlong lVar20;
  int iVar21;
  longlong lVar22;
  longlong lVar23;
  int iVar24;
  ulonglong uVar25;
  double dVar26;
  undefined1 auVar27 [16];
  undefined1 auVar30 [16];
  undefined1 auVar33 [16];
  undefined1 auVar36 [16];
  double _X;
  int local_1074;
  int aiStack_1068 [512];
  int aiStack_868 [526];
  undefined8 uStack_30;
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar37 [16];
  undefined1 auVar38 [16];
  undefined2 uVar39;
  
  uStack_30 = 0x140001020;
  uVar25 = (ulonglong)(int)param_1;
  uVar17 = 0;
  if (0 < (int)param_1 / 2) {
    do {
      _X = ((double)(int)uVar17 * -6.283185307179586) / (double)(int)param_1;
      dVar26 = cos(_X);
      iVar11 = llround(dVar26 * 32768.0);
      aiStack_868[uVar17] = iVar11;
      dVar26 = sin(_X);
      iVar11 = llround(dVar26 * 32768.0);
      aiStack_1068[uVar17] = iVar11;
      uVar16 = (int)uVar17 + 1;
      uVar17 = (ulonglong)uVar16;
    } while ((int)uVar16 < (int)param_1 / 2);
  }
  if ((int)param_1 < 1) {
LAB_1400011f1:
    if ((int)param_1 < 1) goto LAB_140001248;
  }
  else {
    iVar14 = 0;
    iVar24 = 0;
    iVar11 = iVar14;
    if (0xf < param_1) {
      uVar17 = (param_2 - 2) + uVar25 * 2;
      uVar1 = (param_4 - 4) + uVar25 * 4;
      iVar11 = iVar24;
      if ((((uVar17 < param_4) || (uVar1 < param_2)) &&
          ((uVar2 = (param_3 - 4) + uVar25 * 4, uVar2 < param_4 || (uVar1 < param_3)))) &&
         ((uVar17 < param_3 || (uVar2 < param_2)))) {
        do {
          lVar12 = (longlong)iVar14;
          iVar14 = iVar14 + 0x10;
          uVar17 = *(ulonglong *)(param_2 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar29._8_4_ = 0;
          auVar29._0_8_ = uVar17;
          auVar29._12_2_ = uVar39;
          auVar29._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar28._12_4_ = auVar29._12_4_;
          auVar28._8_2_ = 0;
          auVar28._0_8_ = uVar17;
          auVar28._10_2_ = uVar39;
          auVar27._10_6_ = auVar28._10_6_;
          auVar27._8_2_ = uVar39;
          auVar27._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar6._4_8_ = auVar27._8_8_;
          auVar6._2_2_ = uVar39;
          auVar6._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar6._0_4_ >> 0x10;
          piVar3[2] = auVar27._8_4_ >> 0x10;
          piVar3[3] = auVar28._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 8 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar32._8_4_ = 0;
          auVar32._0_8_ = uVar17;
          auVar32._12_2_ = uVar39;
          auVar32._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar31._12_4_ = auVar32._12_4_;
          auVar31._8_2_ = 0;
          auVar31._0_8_ = uVar17;
          auVar31._10_2_ = uVar39;
          auVar30._10_6_ = auVar31._10_6_;
          auVar30._8_2_ = uVar39;
          auVar30._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar7._4_8_ = auVar30._8_8_;
          auVar7._2_2_ = uVar39;
          auVar7._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + 0x10 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar7._0_4_ >> 0x10;
          piVar3[2] = auVar30._8_4_ >> 0x10;
          piVar3[3] = auVar31._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 0x10 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar35._8_4_ = 0;
          auVar35._0_8_ = uVar17;
          auVar35._12_2_ = uVar39;
          auVar35._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar34._12_4_ = auVar35._12_4_;
          auVar34._8_2_ = 0;
          auVar34._0_8_ = uVar17;
          auVar34._10_2_ = uVar39;
          auVar33._10_6_ = auVar34._10_6_;
          auVar33._8_2_ = uVar39;
          auVar33._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar8._4_8_ = auVar33._8_8_;
          auVar8._2_2_ = uVar39;
          auVar8._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + 0x20 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar8._0_4_ >> 0x10;
          piVar3[2] = auVar33._8_4_ >> 0x10;
          piVar3[3] = auVar34._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 0x18 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar38._8_4_ = 0;
          auVar38._0_8_ = uVar17;
          auVar38._12_2_ = uVar39;
          auVar38._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar37._12_4_ = auVar38._12_4_;
          auVar37._8_2_ = 0;
          auVar37._0_8_ = uVar17;
          auVar37._10_2_ = uVar39;
          auVar36._10_6_ = auVar37._10_6_;
          auVar36._8_2_ = uVar39;
          auVar36._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar9._4_8_ = auVar36._8_8_;
          auVar9._2_2_ = uVar39;
          auVar9._0_2_ = uVar39;
          puVar4 = (undefined8 *)(param_4 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4 = (undefined8 *)(param_4 + 0x10 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4 = (undefined8 *)(param_4 + 0x20 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          piVar3 = (int *)(param_3 + 0x30 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar9._0_4_ >> 0x10;
          piVar3[2] = auVar36._8_4_ >> 0x10;
          piVar3[3] = auVar37._12_4_ >> 0x10;
          puVar4 = (undefined8 *)(param_4 + 0x30 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
        } while (iVar14 < (int)(param_1 & 0xfffffff0));
        iVar11 = iVar14;
        if ((int)param_1 <= iVar14) goto LAB_1400011f1;
      }
    }
    do {
      lVar12 = (longlong)iVar11;
      iVar11 = iVar11 + 1;
      *(int *)(param_3 + lVar12 * 4) = (int)*(short *)(param_2 + lVar12 * 2);
      *(undefined4 *)(param_4 + lVar12 * 4) = 0;
    } while (iVar11 < (int)param_1);
  }
  iVar11 = 0;
  uVar16 = 0;
  do {
    uVar10 = (int)param_1 >> 1;
    if (iVar11 < (int)uVar16) {
      lVar20 = (longlong)iVar11;
      lVar12 = (longlong)(int)uVar16;
      uVar5 = *(undefined4 *)(param_3 + lVar20 * 4);
      *(undefined4 *)(param_3 + lVar20 * 4) = *(undefined4 *)(param_3 + lVar12 * 4);
      *(undefined4 *)(param_3 + lVar12 * 4) = uVar5;
      uVar5 = *(undefined4 *)(param_4 + lVar20 * 4);
      *(undefined4 *)(param_4 + lVar20 * 4) = *(undefined4 *)(param_4 + lVar12 * 4);
      *(undefined4 *)(param_4 + lVar12 * 4) = uVar5;
    }
    while ((uVar10 != 0 && ((uVar16 & uVar10) != 0))) {
      uVar16 = uVar16 ^ uVar10;
      uVar10 = (int)uVar10 >> 1;
    }
    uVar16 = uVar16 ^ uVar10;
    iVar11 = iVar11 + 1;
  } while (iVar11 < (int)param_1);
LAB_140001248:
  local_1074 = 2;
  if (1 < (int)param_1) {
    do {
      iVar11 = (int)uVar25;
      iVar24 = local_1074 >> 1;
      uVar17 = uVar25 & 0xffffffff;
      iVar14 = 0;
      do {
        iVar21 = 0;
        if (0 < iVar24) {
          do {
            iVar13 = (int)((longlong)((ulonglong)(uint)(iVar11 >> 0x1f) << 0x20 | uVar17) /
                          (longlong)local_1074) * iVar21;
            lVar23 = (longlong)(iVar21 + iVar14 + iVar24);
            lVar20 = (longlong)*(int *)(param_4 + lVar23 * 4);
            lVar18 = (longlong)*(int *)(param_3 + lVar23 * 4);
            lVar12 = (aiStack_868[iVar13] * lVar18 - aiStack_1068[iVar13] * lVar20) + 0x4000;
            if (lVar12 < 0) {
              iVar15 = -(int)(0x7fff - lVar12 >> 0xf);
            }
            else {
              iVar15 = (int)(lVar12 >> 0xf);
            }
            lVar12 = aiStack_868[iVar13] * lVar20 + 0x4000 + aiStack_1068[iVar13] * lVar18;
            if (lVar12 < 0) {
              iVar13 = -(int)(0x7fff - lVar12 >> 0xf);
            }
            else {
              iVar13 = (int)(lVar12 >> 0xf);
            }
            lVar22 = (longlong)(iVar21 + iVar14);
            lVar18 = (longlong)*(int *)(param_3 + lVar22 * 4);
            lVar20 = (longlong)*(int *)(param_4 + lVar22 * 4);
            lVar12 = iVar15 + lVar18;
            if (lVar12 < 0) {
              iVar19 = -(int)(1 - lVar12 >> 1);
            }
            else {
              iVar19 = (int)(lVar12 >> 1);
            }
            *(int *)(param_3 + lVar22 * 4) = iVar19;
            lVar12 = iVar13 + lVar20;
            if (lVar12 < 0) {
              iVar19 = -(int)(1 - lVar12 >> 1);
            }
            else {
              iVar19 = (int)(lVar12 >> 1);
            }
            lVar18 = lVar18 - iVar15;
            *(int *)(param_4 + lVar22 * 4) = iVar19;
            if (lVar18 < 0) {
              iVar15 = -(int)(1 - lVar18 >> 1);
            }
            else {
              iVar15 = (int)(lVar18 >> 1);
            }
            lVar20 = lVar20 - iVar13;
            *(int *)(param_3 + lVar23 * 4) = iVar15;
            if (lVar20 < 0) {
              iVar13 = -(int)(1 - lVar20 >> 1);
            }
            else {
              iVar13 = (int)(lVar20 >> 1);
            }
            iVar21 = iVar21 + 1;
            *(int *)(param_4 + lVar23 * 4) = iVar13;
          } while (iVar21 < iVar24);
          uVar25 = (ulonglong)param_1;
        }
        iVar14 = iVar14 + local_1074;
      } while (iVar14 < (int)uVar25);
      local_1074 = local_1074 * 2;
    } while (local_1074 <= (int)uVar25);
  }
  return;
}

// ---- 0x140001420 FUN_140001420 (size=207) ----

void FUN_140001420(longlong param_1,int param_2,longlong param_3,ulonglong param_4,longlong param_5)

{
  uint uVar1;
  ulonglong uVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  if (param_4 != 0) {
    uVar4 = 0;
    do {
      lVar3 = 0;
      uVar2 = 0;
      if (0 < param_2) {
        do {
          if (uVar2 <= uVar4) {
            lVar3 = lVar3 + (longlong)*(short *)(param_3 + (uVar4 - uVar2) * 2) *
                            (longlong)*(short *)(param_1 + uVar2 * 2);
          }
          uVar1 = (int)uVar2 + 1;
          uVar2 = (ulonglong)uVar1;
        } while ((int)uVar1 < param_2);
      }
      lVar3 = lVar3 + 0x4000;
      if (lVar3 < 0) {
        lVar3 = -(0x7fff - lVar3 >> 0xf);
      }
      else {
        lVar3 = lVar3 >> 0xf;
      }
      if (lVar3 < 0x8000) {
        if (lVar3 < -0x8000) {
          lVar3 = 0x8000;
        }
      }
      else {
        lVar3 = 0x7fff;
      }
      *(short *)(param_5 + uVar4 * 2) = (short)lVar3;
      uVar4 = uVar4 + 1;
    } while (uVar4 < param_4);
  }
  return;
}

// ---- 0x1400014F0 FUN_1400014f0 (size=277) ----

void FUN_1400014f0(short param_1,short param_2,short param_3,short param_4,short param_5,
                  longlong param_6,ulonglong param_7,longlong param_8)

{
  short sVar1;
  short sVar2;
  longlong lVar3;
  ulonglong uVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  
  uVar4 = 0;
  if (param_7 != 0) {
    sVar2 = 0;
    sVar5 = 0;
    sVar6 = 0;
    sVar7 = 0;
    do {
      sVar8 = sVar2;
      sVar1 = *(short *)(param_6 + uVar4 * 2);
      lVar3 = (longlong)sVar7 * (longlong)param_4 + 0x4000 +
              (((longlong)sVar1 * (longlong)param_3 - (longlong)sVar8 * (longlong)param_1) -
              (longlong)sVar5 * (longlong)param_2) + (longlong)sVar6 * (longlong)param_5;
      if (lVar3 < 0) {
        lVar3 = -(0x7fff - lVar3 >> 0xf);
      }
      else {
        lVar3 = lVar3 >> 0xf;
      }
      if (lVar3 < 0x8000) {
        if (lVar3 < -0x8000) {
          lVar3 = 0x8000;
        }
      }
      else {
        lVar3 = 0x7fff;
      }
      *(short *)(param_8 + uVar4 * 2) = (short)lVar3;
      uVar4 = uVar4 + 1;
      sVar2 = (short)lVar3;
      sVar5 = sVar8;
      sVar6 = sVar7;
      sVar7 = sVar1;
    } while (uVar4 < param_7);
  }
  return;
}

// ---- 0x140001610 FUN_140001610 (size=8) ----

undefined * FUN_140001610(void)

{
  return &DAT_140005118;
}

// ---- 0x140001620 FUN_140001620 (size=1385) ----

undefined8 FUN_140001620(int param_1,longlong param_2)

{
  uint uVar1;
  void *pvVar2;
  void *_Memory;
  FILE *_File;
  size_t sVar3;
  undefined8 uVar4;
  void *pvVar5;
  void *pvVar6;
  longlong lVar7;
  longlong lVar8;
  char *_Str;
  uint uVar9;
  size_t sVar10;
  longlong lVar11;
  ulonglong uVar12;
  int iVar13;
  int iVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  void *pvVar17;
  size_t sVar18;
  char *local_res18 [2];
  short local_38 [4];
  short local_30;
  
  if (param_1 < 2) {
    puts("ERR usage");
    return 2;
  }
  sVar10 = 0x1000;
  pvVar2 = malloc(0x1000);
  if (pvVar2 == (void *)0x0) {
LAB_1400017f0:
    puts("ERR mem");
    return 3;
  }
  sVar18 = 0;
  do {
    _Memory = pvVar2;
    if (sVar18 == sVar10) {
      sVar10 = sVar10 * 2;
      _Memory = realloc(pvVar2,sVar10);
      if (_Memory == (void *)0x0) {
        free(pvVar2);
        goto LAB_1400017f0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar3 = fread((void *)((longlong)_Memory + sVar18),1,sVar10 - sVar18,_File);
    sVar18 = sVar18 + sVar3;
    pvVar2 = _Memory;
  } while (sVar3 != 0);
  if (_Memory == (void *)0x0) goto LAB_1400017f0;
  lVar11 = *(longlong *)(param_2 + 8);
  lVar8 = 0;
  do {
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_140003278)[lVar8]) {
      lVar8 = 0;
      goto LAB_140001844;
    }
    lVar8 = lVar7;
  } while (lVar7 != 4);
  iVar14 = param_1 + -2;
  if (7 < param_1 - 3U) goto LAB_140001b77;
  iVar13 = 0;
  if (0 < iVar14) {
    do {
      lVar11 = (longlong)iVar13;
      sVar10 = strlen(*(char **)(param_2 + 0x10 + lVar11 * 8));
      uVar4 = FUN_140001b90(*(void **)(param_2 + 0x10 + lVar11 * 8),sVar10,local_38 + lVar11);
      if ((int)uVar4 == 0) goto LAB_140001b00;
      iVar13 = iVar13 + 1;
    } while (iVar13 < iVar14);
  }
  pvVar5 = malloc(200000);
  pvVar2 = malloc(200000);
  if ((pvVar5 == (void *)0x0) || (pvVar2 == (void *)0x0)) {
    free(_Memory);
    free(pvVar5);
    goto LAB_140001b5d;
  }
  iVar13 = FUN_140001c20((longlong)_Memory,sVar18,(longlong)pvVar5,100000);
  uVar15 = (ulonglong)iVar13;
  if (-1 < iVar13) {
    pvVar6 = pvVar5;
    FUN_140001420((longlong)local_38,iVar14,(longlong)pvVar5,uVar15,(longlong)pvVar2);
    uVar12 = 0;
    if (0 < iVar13) {
      do {
        FUN_140001d50(&DAT_14000328c,(ulonglong)(uint)(int)*(short *)((longlong)pvVar2 + uVar12 * 2)
                      ,pvVar6,uVar15);
        uVar9 = (int)uVar12 + 1;
        uVar12 = (ulonglong)uVar9;
      } while ((int)uVar9 < iVar13);
    }
    free(_Memory);
    goto LAB_140001962;
  }
  free(_Memory);
  free(pvVar5);
  _Memory = pvVar2;
  goto LAB_140001b00;
  while (lVar8 = lVar7, lVar7 != 4) {
LAB_1400019a3:
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_140003294)[lVar8]) goto LAB_140001b77;
  }
  local_res18[0] = (char *)0x0;
  if (param_1 == 3) {
    uVar9 = strtol(*(char **)(param_2 + 0x10),local_res18,10);
    if ((((local_res18[0] != *(char **)(param_2 + 0x10)) && (*local_res18[0] == '\0')) &&
        (uVar9 - 2 < 0x3ff)) && ((uVar9 & uVar9 - 1) == 0)) {
      pvVar5 = malloc((longlong)(int)uVar9 * 2);
      sVar10 = (longlong)(int)uVar9 * 4;
      pvVar6 = malloc(sVar10);
      pvVar2 = malloc(sVar10);
      if (((pvVar5 == (void *)0x0) || (pvVar6 == (void *)0x0)) || (pvVar2 == (void *)0x0)) {
        free(_Memory);
        free(pvVar5);
        free(pvVar6);
        goto LAB_140001b5d;
      }
      uVar1 = FUN_140001c20((longlong)_Memory,sVar18,(longlong)pvVar5,uVar9);
      if ((-1 < (int)uVar1) && (uVar1 == uVar9)) {
        pvVar17 = pvVar2;
        FUN_140001000(uVar9,(ulonglong)pvVar5,(ulonglong)pvVar6,(ulonglong)pvVar2);
        uVar15 = 0;
        if (0 < (int)uVar9) {
          do {
            FUN_140001d50("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar6 + uVar15 * 4),
                          (ulonglong)*(uint *)((longlong)pvVar2 + uVar15 * 4),pvVar17);
            uVar1 = (int)uVar15 + 1;
            uVar15 = (ulonglong)uVar1;
          } while ((int)uVar1 < (int)uVar9);
        }
        free(_Memory);
        free(pvVar5);
        free(pvVar6);
        free(pvVar2);
        return 0;
      }
      free(_Memory);
      free(pvVar5);
      free(pvVar6);
      _Memory = pvVar2;
      goto LAB_140001b00;
    }
  }
LAB_140001b77:
  free(_Memory);
  _Str = "ERR usage";
  goto LAB_140001b0d;
  while (lVar8 = lVar7, lVar7 != 4) {
LAB_140001844:
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_140003290)[lVar8]) {
      lVar8 = 0;
      goto LAB_1400019a3;
    }
  }
  if (param_1 != 7) goto LAB_140001b77;
  iVar14 = 0;
  do {
    lVar11 = (longlong)iVar14;
    sVar10 = strlen(*(char **)(param_2 + 0x10 + lVar11 * 8));
    uVar4 = FUN_140001b90(*(void **)(param_2 + 0x10 + lVar11 * 8),sVar10,local_38 + lVar11);
    if ((int)uVar4 == 0) goto LAB_140001b00;
    iVar14 = iVar14 + 1;
  } while (iVar14 < 5);
  pvVar5 = malloc(200000);
  pvVar2 = malloc(200000);
  if ((pvVar5 == (void *)0x0) || (pvVar2 == (void *)0x0)) {
    free(_Memory);
    free(pvVar5);
LAB_140001b5d:
    free(pvVar2);
    puts("ERR mem");
    return 3;
  }
  iVar14 = FUN_140001c20((longlong)_Memory,sVar18,(longlong)pvVar5,100000);
  if (-1 < iVar14) {
    uVar16 = (ulonglong)(ushort)local_38[3];
    uVar12 = (ulonglong)(ushort)local_38[2];
    FUN_1400014f0(local_38[0],local_38[1],local_38[2],local_38[3],local_30,(longlong)pvVar5,
                  (longlong)iVar14,(longlong)pvVar2);
    uVar15 = 0;
    if (0 < iVar14) {
      do {
        FUN_140001d50(&DAT_14000328c,(ulonglong)(uint)(int)*(short *)((longlong)pvVar2 + uVar15 * 2)
                      ,uVar12,uVar16);
        uVar9 = (int)uVar15 + 1;
        uVar15 = (ulonglong)uVar9;
      } while ((int)uVar9 < iVar14);
    }
    free(_Memory);
LAB_140001962:
    free(pvVar5);
    free(pvVar2);
    return 0;
  }
  free(_Memory);
  free(pvVar5);
  _Memory = pvVar2;
LAB_140001b00:
  free(_Memory);
  _Str = "ERR input";
LAB_140001b0d:
  puts(_Str);
  return 2;
}

// ---- 0x140001B90 FUN_140001b90 (size=144) ----

undefined8 FUN_140001b90(void *param_1,size_t param_2,undefined2 *param_3)

{
  long lVar1;
  char *local_res10 [3];
  char local_28 [32];
  
  local_res10[0] = (char *)0x0;
  if (param_2 - 1 < 0x17) {
    memcpy(local_28,param_1,param_2);
    local_28[param_2] = '\0';
    lVar1 = strtol(local_28,local_res10,10);
    if (((local_res10[0] != local_28) && (*local_res10[0] == '\0')) && (lVar1 + 0x8000U < 0x10000))
    {
      *param_3 = (short)lVar1;
      return 1;
    }
  }
  return 0;
}

// ---- 0x140001C20 FUN_140001c20 (size=289) ----

int FUN_140001c20(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  char cVar1;
  long lVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  size_t _Size;
  int iVar6;
  char *local_res10 [3];
  char local_68 [40];
  
  uVar4 = 0;
  iVar6 = 0;
  if (param_2 != 0) {
    do {
      cVar1 = *(char *)(param_1 + uVar4);
      if (((cVar1 == ' ') || ((byte)(cVar1 - 9U) < 2)) || (uVar5 = uVar4, cVar1 == '\r')) {
        uVar5 = uVar4 + 1;
      }
      else {
        do {
          if ((*(byte *)(param_1 + uVar5) < 0x21) &&
             ((0x100002600U >> ((longlong)(char)*(byte *)(param_1 + uVar5) & 0x3fU) & 1) != 0))
          break;
          uVar5 = uVar5 + 1;
        } while (uVar5 < param_2);
        if (param_4 <= iVar6) {
          return -2;
        }
        local_res10[0] = (char *)0x0;
        _Size = uVar5 - uVar4;
        if (0x16 < _Size - 1) {
          return -1;
        }
        memcpy(local_68,(void *)(param_1 + uVar4),_Size);
        local_68[_Size] = '\0';
        lVar2 = strtol(local_68,local_res10,10);
        if (local_res10[0] == local_68) {
          return -1;
        }
        if (*local_res10[0] != '\0') {
          return -1;
        }
        if (0xffff < lVar2 + 0x8000U) {
          return -1;
        }
        lVar3 = (longlong)iVar6;
        iVar6 = iVar6 + 1;
        *(short *)(param_3 + lVar3 * 2) = (short)lVar2;
      }
      uVar4 = uVar5;
    } while (uVar5 < param_2);
  }
  return iVar6;
}

// ---- 0x140001D50 FUN_140001d50 (size=85) ----

void FUN_140001d50(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001610();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001DC0 __chkstk (size=78) ----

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

// ---- 0x140001E10 FUN_140001e10 (size=182) ----

void FUN_140001e10(void)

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
  uVar5 = FUN_140002380();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002374();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400024b0();
    atexit(FUN_1400024ec);
    uVar7 = FUN_140002378();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002388();
      bVar2 = FUN_1400023c4();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002374);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002374();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002398();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002374();
      uVar5 = thunk_FUN_140002374();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400023e0(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001EC8 FUN_140001ec8 (size=16) ----

undefined8 FUN_140001ec8(void)

{
  FUN_1400023a8();
  return 0;
}

// ---- 0x140001ED8 FUN_140001ed8 (size=25) ----

void FUN_140001ed8(void)

{
  ulonglong uVar1;
  
  FUN_140002444();
  uVar1 = FUN_140002374();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001EF4 FUN_140001ef4 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001ef4(void)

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
  undefined1 uVar10;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = FUN_1400020c0(1);
  if ((char)uVar5 == '\0') {
    FUN_1400023e0(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar4 = _initterm_e(&DAT_140003208,&DAT_140003220);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031f0,&DAT_140003200);
        DAT_1400050a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_1400023d0();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002188((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_1400023d8();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002188((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001620(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = FUN_1400023f0();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002060;
    }
  }
  FUN_1400023e0(7);
LAB_140002060:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002070 entry (size=18) ----

void entry(void)

{
  FUN_1400022c4();
  FUN_140001ef4();
  return;
}

// ---- 0x140002084 __scrt_acquire_startup_lock (size=57) ----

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
LAB_1400020b2:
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
      if (bVar2) goto LAB_1400020b2;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x1400020C0 FUN_1400020c0 (size=58) ----

longlong FUN_1400020c0(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400050b0 = 1;
  }
  FUN_140002528();
  cVar1 = FUN_140002398();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002398();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002398();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400020FC __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_1400023e0(5);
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

// ---- 0x140002188 FUN_140002188 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002215) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002188(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400021fe;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400021fe:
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

// ---- 0x140002220 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400050a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002244 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_140002398();
    FUN_140002398();
  }
  return 1;
}

// ---- 0x140002270 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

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

// ---- 0x1400022AC atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400022C4 FUN_1400022c4 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400022c4(void)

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

// ---- 0x140002374 FUN_140002374 (size=3) ----

undefined8 FUN_140002374(void)

{
  return 0;
}

// ---- 0x140002378 FUN_140002378 (size=6) ----

undefined8 FUN_140002378(void)

{
  return 1;
}

// ---- 0x140002380 FUN_140002380 (size=6) ----

undefined8 FUN_140002380(void)

{
  return 0x4000;
}

// ---- 0x140002388 FUN_140002388 (size=14) ----

void FUN_140002388(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000238f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x140002398 FUN_140002398 (size=3) ----

undefined1 FUN_140002398(void)

{
  return 1;
}

// ---- 0x14000239C _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400023A0 FUN_1400023a0 (size=8) ----

undefined * FUN_1400023a0(void)

{
  return &DAT_140005100;
}

// ---- 0x1400023A8 FUN_1400023a8 (size=27) ----

void FUN_1400023a8(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001610();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400023a0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400023C4 FUN_1400023c4 (size=12) ----

bool FUN_1400023c4(void)

{
  return DAT_140005008 == 0;
}

// ---- 0x1400023D0 FUN_1400023d0 (size=8) ----

undefined * FUN_1400023d0(void)

{
  return &DAT_140005128;
}

// ---- 0x1400023D8 FUN_1400023d8 (size=8) ----

undefined * FUN_1400023d8(void)

{
  return &DAT_140005120;
}

// ---- 0x1400023E0 FUN_1400023e0 (size=5) ----

void FUN_1400023e0(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400023F0 FUN_1400023f0 (size=82) ----

bool FUN_1400023f0(void)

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

// ---- 0x140002444 FUN_140002444 (size=14) ----

void FUN_140002444(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000244b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002454);
  return;
}

// ---- 0x140002454 FUN_140002454 (size=90) ----

undefined8 FUN_140002454(undefined8 *param_1)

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

// ---- 0x1400024B0 FUN_1400024b0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400024b0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003758; puVar1 < &DAT_140003758; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400024EC FUN_1400024ec (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400024ec(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003768; puVar1 < &DAT_140003768; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002528 FUN_140002528 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002613) */
/* WARNING: Removing unreachable block (ram,0x000140002603) */
/* WARNING: Removing unreachable block (ram,0x0001400025de) */
/* WARNING: Removing unreachable block (ram,0x000140002562) */
/* WARNING: Removing unreachable block (ram,0x000140002540) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002528(void)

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
    _DAT_140005018 = 0x8000;
    _DAT_140005020 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_14000510c = DAT_14000510c | 1;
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
      DAT_14000510c = DAT_14000510c | 2;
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
  _DAT_140005010 = 1;
  DAT_140005014 = 2;
  uVar7 = DAT_140005028 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005010 = 2;
    DAT_140005014 = 6;
    uVar7 = DAT_140005028 & 0xffffffffffffffee;
  }
  DAT_140005028 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005010 = 3;
      uVar5 = DAT_140005014 | 8;
      uVar7 = DAT_140005028;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005010 = 5;
        uVar5 = DAT_140005014 | 0x28;
        uVar7 = DAT_140005028 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140005014 = DAT_140005014 | 0x68;
          _DAT_140005010 = 6;
          uVar5 = DAT_140005014;
          uVar7 = DAT_140005028 & 0xffffffffffffffd9;
        }
      }
      DAT_140005028 = uVar7;
      DAT_140005014 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005028 = DAT_140005028 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140005110 = uVar8 & 0x400ff;
        DAT_140005028 = DAT_140005028 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140005110) {
          DAT_140005028 = DAT_140005028 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005028 = DAT_140005028 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400027C4 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x1400028A0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400028a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400028C6 FUN_1400028c6 (size=29) ----

void FUN_1400028c6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400028E4 FUN_1400028e4 (size=23) ----

bool FUN_1400028e4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
