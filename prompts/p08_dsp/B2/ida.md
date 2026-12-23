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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=1051) ----
__int64 __fastcall sub_140001000(int a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4)
{
  __int64 v4; // r13
  __int64 v6; // rbp
  __int64 result; // rax
  int v10; // r15d
  double v11; // xmm6_8
  double v12; // xmm0_8
  double v13; // xmm0_8
  int v14; // edx
  unsigned __int64 v15; // r9
  unsigned __int64 v16; // rcx
  unsigned __int64 v17; // r8
  __m128i v18; // xmm0
  __m128i v19; // xmm0
  __m128i v20; // xmm0
  __m128i v21; // xmm0
  __int64 v22; // rcx
  int v23; // r9d
  int v24; // r10d
  unsigned int v25; // r11d
  int v26; // ecx
  int v27; // ecx
  int v28; // r8d
  int v29; // r12d
  int v30; // r15d
  int v31; // ecx
  int v32; // r9d
  __int64 v33; // r11
  __int64 v34; // rbx
  __int64 v35; // rbp
  __int64 v36; // rcx
  __int64 v37; // rdx
  __int64 v38; // rdx
  __int64 v39; // rcx
  __int64 v40; // rcx
  __int64 v41; // r10
  __int64 v42; // r14
  __int64 v43; // rdx
  __int64 v44; // rbp
  __int64 v45; // r8
  __int64 v46; // r8
  __int64 v47; // rbx
  __int64 v48; // r8
  __int64 v49; // r8
  __int64 v50; // rdx
  __int64 v51; // rdx
  __int64 v52; // rcx
  __int64 v53; // rcx
  int v54; // [rsp+20h] [rbp-1078h]
  int i; // [rsp+24h] [rbp-1074h]
  _DWORD v56[1024]; // [rsp+30h] [rbp-1068h]

  v4 = a1;
  v6 = 0;
  result = (unsigned int)(a1 / 2);
  v10 = result;
  if ( (int)result > 0 )
  {
    do
    {
      v11 = (double)(int)v6 * -6.283185307179586 / (double)(int)v4;
      v12 = cos(v11);
      v56[v6 + 512] = llround(v12 * 32768.0);
      v13 = sin(v11);
      result = llround(v13 * 32768.0);
      v56[v6] = result;
      v6 = (unsigned int)(v6 + 1);
    }
    while ( (int)v6 < v10 );
  }
  if ( (int)v4 <= 0 )
    goto LABEL_15;
  v14 = 0;
  if ( (unsigned int)v4 < 0x10 )
    goto LABEL_50;
  v15 = a2 - 2 + 2 * v4;
  v16 = a4 - 4 + 4 * v4;
  if ( a4 <= v15 && v16 >= a2 )
    goto LABEL_50;
  v17 = a3 - 4 + 4 * v4;
  if ( a4 <= v17 && v16 >= a3 )
    goto LABEL_50;
  if ( a3 <= v15 && v17 >= a2 )
    goto LABEL_50;
  do
  {
    result = v14;
    v14 += 16;
    v18 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result));
    *(__m128i *)(a3 + 4 * result) = _mm_srai_epi32(_mm_unpacklo_epi16(v18, v18), 0x10u);
    v19 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 8));
    *(__m128i *)(a3 + 4 * result + 16) = _mm_srai_epi32(_mm_unpacklo_epi16(v19, v19), 0x10u);
    v20 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 16));
    *(__m128i *)(a3 + 4 * result + 32) = _mm_srai_epi32(_mm_unpacklo_epi16(v20, v20), 0x10u);
    v21 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 24));
    *(__m128i *)(a4 + 4 * result) = (__m128i)0LL;
    *(__m128i *)(a4 + 4 * result + 16) = (__m128i)0LL;
    *(__m128i *)(a4 + 4 * result + 32) = (__m128i)0LL;
    *(__m128i *)(a3 + 4 * result + 48) = _mm_srai_epi32(_mm_unpacklo_epi16(v21, v21), 0x10u);
    *(__m128i *)(a4 + 4 * result + 48) = (__m128i)0LL;
  }
  while ( v14 < (v4 & 0x7FFFFFF0) );
  if ( v14 >= (int)v4 )
  {
LABEL_15:
    v23 = 0;
    v24 = 0;
    if ( (int)v4 <= 0 )
      goto LABEL_23;
  }
  else
  {
LABEL_50:
    do
    {
      v22 = v14++;
      *(_DWORD *)(a3 + 4 * v22) = *(__int16 *)(a2 + 2 * v22);
      *(_DWORD *)(a4 + 4 * v22) = 0;
    }
    while ( v14 < (int)v4 );
    v23 = 0;
    v24 = 0;
  }
  v25 = (int)v4 >> 1;
  do
  {
    if ( v24 < v23 )
    {
      v26 = *(_DWORD *)(a3 + 4LL * v24);
      *(_DWORD *)(a3 + 4LL * v24) = *(_DWORD *)(a3 + 4LL * v23);
      *(_DWORD *)(a3 + 4LL * v23) = v26;
      v27 = *(_DWORD *)(a4 + 4LL * v24);
      *(_DWORD *)(a4 + 4LL * v24) = *(_DWORD *)(a4 + 4LL * v23);
      *(_DWORD *)(a4 + 4LL * v23) = v27;
    }
    result = v25;
    if ( v25 != 0 )
    {
      do
      {
        if ( ((unsigned int)result & v23) == 0 )
          break;
        v23 ^= result;
        result = (unsigned int)((int)result >> 1);
      }
      while ( (_DWORD)result != 0 );
    }
    v23 ^= result;
    ++v24;
  }
  while ( v24 < (int)v4 );
LABEL_23:
  v28 = 2;
  for ( i = 2; v28 <= (int)v4; i = v28 )
  {
    v29 = v28 >> 1;
    result = (unsigned int)((int)v4 / v28);
    v30 = 0;
    v31 = (int)v4 / v28;
    v54 = (int)v4 / v28;
    do
    {
      v32 = 0;
      if ( v29 > 0 )
      {
        do
        {
          v33 = v32 + v30 + v29;
          v34 = *(int *)(a4 + 4 * v33);
          v35 = *(int *)(a3 + 4 * v33);
          v36 = v32 * v31;
          result = v34 * (int)v56[v36];
          v37 = v35 * (int)v56[v36 + 512] - result + 0x4000;
          if ( v37 < 0 )
          {
            result = 0x7FFF - v37;
            v38 = -((0x7FFF - v37) >> 15);
          }
          else
          {
            v38 = v37 >> 15;
          }
          v39 = v35 * (int)v56[v36] + v34 * (int)v56[v36 + 512] + 0x4000;
          if ( v39 < 0 )
          {
            result = 0x7FFF - v39;
            v40 = -((0x7FFF - v39) >> 15);
          }
          else
          {
            v40 = v39 >> 15;
          }
          v41 = v32 + v30;
          v42 = (int)v38;
          v43 = *(int *)(a3 + 4 * v41);
          v44 = *(int *)(a4 + 4 * v41);
          v45 = v42 + v43;
          if ( v42 + v43 < 0 )
          {
            result = 1 - v45;
            v46 = -((1 - v45) >> 1);
          }
          else
          {
            v46 = v45 >> 1;
          }
          v47 = (int)v40;
          *(_DWORD *)(a3 + 4 * v41) = v46;
          v48 = (int)v40 + v44;
          if ( v48 < 0 )
          {
            result = 1 - v48;
            v49 = -((1 - v48) >> 1);
          }
          else
          {
            v49 = v48 >> 1;
          }
          v50 = v43 - v42;
          *(_DWORD *)(a4 + 4 * v41) = v49;
          if ( v50 < 0 )
          {
            result = 1 - v50;
            v51 = -((1 - v50) >> 1);
          }
          else
          {
            v51 = v50 >> 1;
          }
          v52 = v44 - (int)v40;
          *(_DWORD *)(a3 + 4 * v33) = v51;
          if ( v44 - v47 < 0 )
          {
            result = 1 - v52;
            v53 = -((1 - v52) >> 1);
          }
          else
          {
            v53 = v52 >> 1;
          }
          ++v32;
          *(_DWORD *)(a4 + 4 * v33) = v53;
          v31 = v54;
        }
        while ( v32 < v29 );
        LODWORD(v4) = a1;
        v28 = i;
      }
      v30 += v28;
    }
    while ( v30 < (int)v4 );
    v28 *= 2;
  }
  return result;
}

// ---- 0x140001420 sub_140001420 (size=207) ----
void __fastcall sub_140001420(__int64 a1, int a2, __int64 a3, unsigned __int64 a4, __int64 a5)
{
  unsigned __int64 i; // r10
  __int64 v8; // r9
  __int64 j; // rax
  __int64 v10; // rcx
  __int64 v11; // rcx

  if ( a4 != 0 )
  {
    for ( i = 0; i < a4; ++i )
    {
      v8 = 0;
      for ( j = 0; (int)j < a2; j = (unsigned int)(j + 1) )
      {
        if ( (unsigned int)j <= i )
          v8 += *(__int16 *)(a1 + 2 * j) * (__int64)*(__int16 *)(a3 + 2 * (i - (unsigned int)j));
      }
      v10 = v8 + 0x4000;
      if ( v8 + 0x4000 < 0 )
        v11 = -((0x7FFF - v10) >> 15);
      else
        v11 = v10 >> 15;
      if ( v11 <= 0x7FFF )
      {
        if ( v11 < -32768 )
          LOWORD(v11) = 0x8000;
      }
      else
      {
        LOWORD(v11) = 0x7FFF;
      }
      *(_WORD *)(a5 + 2 * i) = v11;
    }
  }
}

// ---- 0x1400014F0 sub_1400014F0 (size=277) ----
__int16 __fastcall sub_1400014F0(
        __int16 a1,
        __int16 a2,
        __int16 a3,
        __int16 a4,
        __int16 a5,
        __int64 a6,
        unsigned __int64 a7,
        __int64 a8)
{
  __int16 v8; // r10
  __int16 v9; // r11
  __int64 v10; // rax
  __int16 v11; // r9
  __int64 v12; // rbx
  __int16 v13; // r8
  __int64 v14; // rdi
  unsigned __int64 v15; // rdx
  __int64 v16; // r12
  __int64 v17; // r15
  __int16 v18; // bx
  __int64 v19; // rax

  v8 = 0;
  v9 = 0;
  v10 = a4;
  v11 = 0;
  v12 = a3;
  v13 = 0;
  v14 = a2;
  v15 = 0;
  if ( a7 != 0 )
  {
    v16 = v10;
    v17 = v12;
    do
    {
      v18 = *(_WORD *)(a6 + 2 * v15);
      v19 = a5 * (__int64)v11 + v17 * v18 - a1 * (__int64)v9 - v14 * v13 + v16 * v8 + 0x4000;
      if ( v19 < 0 )
        v10 = -((0x7FFF - v19) >> 15);
      else
        v10 = v19 >> 15;
      if ( v10 <= 0x7FFF )
      {
        if ( v10 < -32768 )
          LOWORD(v10) = 0x8000;
      }
      else
      {
        LOWORD(v10) = 0x7FFF;
      }
      *(_WORD *)(a8 + 2 * v15) = v10;
      v11 = v8;
      ++v15;
      v13 = v9;
      v8 = v18;
      v9 = v10;
    }
    while ( v15 < a7 );
  }
  return v10;
}

// ---- 0x140001620 main (size=1385) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v6; // rbx
  char *v7; // rsi
  __int64 v8; // r12
  char *v9; // rax
  FILE *v10; // rax
  size_t v11; // rax
  const char *v12; // rdx
  __int64 v13; // rcx
  char v14; // al
  int v15; // r14d
  int v16; // ebp
  size_t v17; // rax
  void *v18; // r15
  void *v19; // rax
  void *v20; // rdi
  int v21; // eax
  int v22; // ebp
  int j; // ebx
  void *v24; // rcx
  void *v25; // rcx
  void *v26; // rcx
  __int64 v27; // rcx
  char v28; // al
  int v29; // ebp
  size_t v30; // rax
  void *v31; // r14
  void *v32; // rax
  int v33; // eax
  int v34; // ebp
  int i; // ebx
  __int64 v36; // rcx
  char v37; // al
  __int64 v38; // rdi
  void *v39; // rbp
  void *v40; // r14
  void *v41; // rax
  void *v42; // r15
  int v43; // eax
  int v44; // ebx
  const char *v45; // rcx
  __int16 v46[8]; // [rsp+40h] [rbp-38h] BYREF
  char *EndPtr; // [rsp+90h] [rbp+18h] BYREF

  if ( argc >= 2 )
  {
    v6 = 4096;
    v7 = (char *)malloc(0x1000u);
    if ( v7 != nullptr )
    {
      v8 = 0;
      do
      {
        if ( v8 == v6 )
        {
          v6 *= 2LL;
          v9 = (char *)realloc(v7, v6);
          if ( v9 == nullptr )
          {
            free(v7);
            goto LABEL_23;
          }
          v7 = v9;
        }
        v10 = _acrt_iob_func(0);
        v11 = fread(&v7[v8], 1u, v6 - v8, v10);
        v8 += v11;
      }
      while ( v11 != 0 );
      v12 = argv[1];
      v13 = 0;
      do
      {
        v14 = v12[v13++];
        if ( v14 != aFir[v13 - 1] )
        {
          v27 = 0;
          do
          {
            v28 = v12[v27++];
            if ( v28 != aIir[v27 - 1] )
            {
              v36 = 0;
              while ( 1 )
              {
                v37 = v12[v36++];
                if ( v37 != aFft[v36 - 1] )
                  goto LABEL_64;
                if ( v36 == 4 )
                {
                  EndPtr = nullptr;
                  if ( argc != 3 )
                    goto LABEL_64;
                  v38 = strtol(argv[2], &EndPtr, 10);
                  if ( EndPtr == argv[2]
                    || *EndPtr != 0
                    || (unsigned int)(v38 - 2) > 0x3FE
                    || (((_DWORD)v38 - 1) & (unsigned int)v38) != 0 )
                  {
                    goto LABEL_64;
                  }
                  v39 = malloc(2 * v38);
                  v40 = malloc(4 * v38);
                  v41 = malloc(4 * v38);
                  v42 = v41;
                  if ( v39 != nullptr && v40 != nullptr && v41 != nullptr )
                  {
                    v43 = sub_140001C20(v7, v8, v39, (unsigned int)v38);
                    if ( v43 < 0 || v43 != (_DWORD)v38 )
                    {
                      free(v7);
                      free(v39);
                      free(v40);
                      v25 = v42;
                      goto LABEL_60;
                    }
                    sub_140001000(v38, (unsigned __int64)v39, (unsigned __int64)v40, (unsigned __int64)v42);
                    v44 = 0;
                    do
                    {
                      sub_140001D50("%d %d\n");
                      ++v44;
                    }
                    while ( v44 < (int)v38 );
                    free(v7);
                    free(v39);
                    free(v40);
                    free(v42);
                    return 0;
                  }
                  else
                  {
                    free(v7);
                    free(v39);
                    free(v40);
                    v26 = v42;
LABEL_63:
                    free(v26);
                    puts("ERR mem");
                    return 3;
                  }
                }
              }
            }
          }
          while ( v27 != 4 );
          if ( argc != 7 )
            goto LABEL_64;
          v29 = 0;
          while ( 1 )
          {
            v30 = strlen(argv[v29 + 2]);
            if ( (unsigned int)sub_140001B90((void *)argv[v29 + 2], v30) == 0 )
              goto LABEL_42;
            if ( ++v29 >= 5 )
            {
              v31 = malloc(0x30D40u);
              v32 = malloc(0x30D40u);
              v20 = v32;
              if ( v31 == nullptr || v32 == nullptr )
              {
                free(v7);
                free(v31);
                v26 = v20;
                goto LABEL_63;
              }
              v33 = sub_140001C20(v7, v8, v31, 100000);
              v34 = v33;
              if ( v33 < 0 )
              {
                free(v7);
                free(v31);
                v25 = v20;
                goto LABEL_60;
              }
              sub_1400014F0(v46[0], v46[1], v46[2], v46[3], v46[4], (__int64)v31, v33, (__int64)v20);
              for ( i = 0; i < v34; ++i )
                sub_140001D50("%d\n");
              free(v7);
              v24 = v31;
LABEL_40:
              free(v24);
              free(v20);
              return 0;
            }
          }
        }
      }
      while ( v13 != 4 );
      v15 = argc - 2;
      if ( (unsigned int)(argc - 3) > 7 )
      {
LABEL_64:
        free(v7);
        v45 = "ERR usage";
        goto LABEL_61;
      }
      v16 = 0;
      while ( 1 )
      {
        v17 = strlen(argv[v16 + 2]);
        if ( (unsigned int)sub_140001B90((void *)argv[v16 + 2], v17) == 0 )
          break;
        if ( ++v16 >= v15 )
        {
          v18 = malloc(0x30D40u);
          v19 = malloc(0x30D40u);
          v20 = v19;
          if ( v18 == nullptr || v19 == nullptr )
          {
            free(v7);
            free(v18);
            v26 = v20;
            goto LABEL_63;
          }
          v21 = sub_140001C20(v7, v8, v18, 100000);
          v22 = v21;
          if ( v21 < 0 )
          {
            free(v7);
            free(v18);
            v25 = v20;
            goto LABEL_60;
          }
          sub_140001420((__int64)v46, v15, (__int64)v18, v21, (__int64)v20);
          for ( j = 0; j < v22; ++j )
            sub_140001D50("%d\n");
          free(v7);
          v24 = v18;
          goto LABEL_40;
        }
      }
LABEL_42:
      v25 = v7;
LABEL_60:
      free(v25);
      v45 = "ERR input";
LABEL_61:
      puts(v45);
      return 2;
    }
    else
    {
LABEL_23:
      puts("ERR mem");
      return 3;
    }
  }
  else
  {
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140001B90 sub_140001B90 (size=144) ----
__int64 __fastcall sub_140001B90(void *Src, size_t Size, _WORD *a3)
{
  int v5; // eax
  char String[40]; // [rsp+20h] [rbp-28h] BYREF
  char *EndPtr; // [rsp+58h] [rbp+10h] BYREF

  EndPtr = nullptr;
  if ( Size - 1 > 0x16 )
    return 0;
  memcpy(String, Src, Size);
  String[Size] = 0;
  v5 = strtol(String, &EndPtr, 10);
  if ( EndPtr == String || *EndPtr != 0 || (unsigned int)(v5 + 0x8000) > 0xFFFF )
    return 0;
  *a3 = v5;
  return 1;
}

// ---- 0x140001C20 sub_140001C20 (size=289) ----
__int64 __fastcall sub_140001C20(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
{
  unsigned __int64 v4; // rbx
  unsigned int v5; // r14d
  __int64 v10; // r13
  char v11; // cl
  const void *v12; // rdx
  unsigned __int64 v14; // rcx
  unsigned __int8 v15; // al
  unsigned __int64 v16; // rbp
  int v17; // ecx
  __int64 v18; // rax
  char String[104]; // [rsp+20h] [rbp-68h] BYREF
  char *EndPtr; // [rsp+98h] [rbp+10h] BYREF

  v4 = 0;
  v5 = 0;
  if ( a2 == 0 )
    return v5;
  v10 = 0x100002600LL;
  while ( 1 )
  {
    v11 = *(_BYTE *)(a1 + v4);
    v12 = (const void *)(a1 + v4);
    if ( v11 == 32 || (unsigned __int8)(v11 - 9) <= 1u || v11 == 13 )
    {
      ++v4;
      goto LABEL_7;
    }
    v14 = v4;
    do
    {
      v15 = *(_BYTE *)(a1 + v4);
      if ( v15 <= 0x20u && _bittest64(&v10, v15) )
        break;
      ++v4;
    }
    while ( v4 < a2 );
    if ( (int)v5 >= a4 )
      return 4294967294LL;
    EndPtr = nullptr;
    v16 = v4 - v14;
    if ( v4 - v14 - 1 > 0x16 )
      return 0xFFFFFFFFLL;
    memcpy(String, v12, v4 - v14);
    String[v16] = 0;
    v17 = strtol(String, &EndPtr, 10);
    if ( EndPtr == String || *EndPtr != 0 || (unsigned int)(v17 + 0x8000) > 0xFFFF )
      return 0xFFFFFFFFLL;
    v18 = (int)v5++;
    *(_WORD *)(a3 + 2 * v18) = v17;
LABEL_7:
    if ( v4 >= a2 )
      return v5;
  }
}

// ---- 0x140001D50 sub_140001D50 (size=85) ----
int sub_140001D50(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x14000239C _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400023E4 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400028A0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400028C0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
