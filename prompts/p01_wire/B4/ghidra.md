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

- Program: `p01_wire`
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p01_wire / B4

## File
- binary: `p01_wire.exe`
- sha256: `6d718314ec63500757dcb20a0cc669f235e97184383b2360349ec79619a6970b`
- size: 12800 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1D00 (VA 0x140001D00)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x163C | 0x1800 | 5.885 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xF7A | 0x1000 | 4.061 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x110 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x150 | 0x200 | 2.626 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x30 | 0x200 | 0.710 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (10): `fwrite`, `putchar`, `_set_fmode`, `_setmode`, `__stdio_common_vfprintf`, `puts`, `_fileno`, `fread`, `__p__commode`, `__acrt_iob_func`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `_set_new_mode`, `malloc`, `free`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoul`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_seh_filter_exe`, `_set_app_type`, `terminate`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_crt_atexit`, `_initterm_e`, `exit`, `_exit`, `_register_onexit_function`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_initterm`, `_initialize_onexit_table`, `_configure_narrow_argv`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140004000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140003240, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

129 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `X;` |
| 0x140003008 | .rdata | ascii | `r;` |
| 0x140003048 | .rdata | ascii | `&<` |
| 0x140003050 | .rdata | ascii | `<<` |
| 0x140003058 | .rdata | ascii | `p?` |
| 0x140003078 | .rdata | ascii | `~<` |
| 0x140003080 | .rdata | ascii | `8>` |
| 0x1400030A0 | .rdata | ascii | `">` |
| 0x1400030D8 | .rdata | ascii | `H=` |
| 0x1400030E0 | .rdata | ascii | `j=` |
| 0x140003108 | .rdata | ascii | `t>` |
| 0x140003140 | .rdata | ascii | `X>` |
| 0x140003148 | .rdata | ascii | `.=` |
| 0x140003198 | .rdata | ascii | `H>` |
| 0x1400031A0 | .rdata | ascii | `l<` |
| 0x1400031B0 | .rdata | ascii | `P ` |
| 0x1400031B8 | .rdata | ascii | `P ` |
| 0x140003254 | .rdata | ascii | `  ` |
| 0x140003258 | .rdata | ascii | `P ` |
| 0x140003280 | .rdata | ascii | `ERR mem` |
| 0x140003288 | .rdata | ascii | `ERR line %lu` |
| 0x140003298 | .rdata | ascii | `ERR hdr` |
| 0x1400032A0 | .rdata | ascii | `ERR type` |
| 0x1400032B0 | .rdata | ascii | `ERR trunc` |
| 0x1400032C0 | .rdata | ascii | `ERR crc` |
| 0x1400032C8 | .rdata | ascii | `ERR len` |
| 0x1400032D0 | .rdata | ascii | `type=%u flags=%u len=%zu data=` |
| 0x1400032F0 | .rdata | ascii | `%02x` |
| 0x1400032F8 | .rdata | ascii | `enc` |
| 0x1400032FC | .rdata | ascii | `dec` |
| 0x140003300 | .rdata | ascii | `ERR usage` |
| 0x140003390 | .rdata | ascii | `@2` |
| 0x140003510 | .rdata | ascii | `85` |
| 0x140003524 | .rdata | ascii | `E#` |
| 0x140003528 | .rdata | ascii | `T#` |
| 0x140003534 | .rdata | ascii | `[$` |
| 0x140003548 | .rdata | ascii | `<%` |
| 0x140003833 | .rdata | ascii | `0<%` |
| 0x1400038AC | .rdata | ascii | `$&` |
| 0x140003914 | .rdata | ascii | `Z<` |
| 0x140003918 | .rdata | ascii | `@0` |
| 0x14000392C | .rdata | ascii | `X1` |
| 0x140003930 | .rdata | ascii | ` :` |
| 0x140003940 | .rdata | ascii | `x0` |
| 0x140003954 | .rdata | ascii | `h0` |
| 0x140003958 | .rdata | ascii | `h:` |
| 0x14000396C | .rdata | ascii | `X:` |
| 0x140003978 | .rdata | ascii | `.?` |
| 0x140003980 | .rdata | ascii | `H:` |
| 0x14000398C | .rdata | ascii | `N?` |
| 0x1400039A8 | .rdata | ascii | `X;` |
| 0x1400039B0 | .rdata | ascii | `r;` |
| 0x1400039F0 | .rdata | ascii | `&<` |
| 0x1400039F8 | .rdata | ascii | `<<` |
| 0x140003A00 | .rdata | ascii | `p?` |
| 0x140003A20 | .rdata | ascii | `~<` |
| 0x140003A28 | .rdata | ascii | `8>` |
| 0x140003A48 | .rdata | ascii | `">` |
| 0x140003A80 | .rdata | ascii | `H=` |
| 0x140003A88 | .rdata | ascii | `j=` |
| 0x140003AB0 | .rdata | ascii | `t>` |
| 0x140003AE8 | .rdata | ascii | `X>` |
| 0x140003AF0 | .rdata | ascii | `.=` |
| 0x140003B40 | .rdata | ascii | `H>` |
| 0x140003B48 | .rdata | ascii | `l<` |
| 0x140003B5A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003B74 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003B8A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003BA0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003BBA | .rdata | ascii | `InitializeSListHead` |
| 0x140003BD0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003BEE | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C00 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C10 | .rdata | ascii | `__C_specific_handler` |
| 0x140003C28 | .rdata | ascii | `__current_exception` |
| 0x140003C3E | .rdata | ascii | `__current_exception_context` |
| 0x140003C5A | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003C6E | .rdata | ascii | `__acrt_iob_func` |
| 0x140003C80 | .rdata | ascii | `realloc` |
| 0x140003C86 | .rdata | utf16 | `cd` |
| 0x140003C8A | .rdata | ascii | `strtoul` |
| 0x140003C94 | .rdata | ascii | `puts` |
| 0x140003C9C | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003CB2 | .rdata | utf16 | `fW` |
| 0x140003CB6 | .rdata | ascii | `_setmode` |
| 0x140003CC2 | .rdata | ascii | `_fileno` |
| 0x140003CCC | .rdata | ascii | `putchar` |
| 0x140003CD6 | .rdata | ascii | `fwrite` |
| 0x140003CE0 | .rdata | ascii | `free` |
| 0x140003CE8 | .rdata | ascii | `fread` |
| 0x140003CF0 | .rdata | ascii | `malloc` |
| 0x140003CFA | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D08 | .rdata | utf16 | `eB` |
| 0x140003D0C | .rdata | ascii | `_set_app_type` |
| 0x140003D1C | .rdata | ascii | `__setusermatherr` |
| 0x140003D30 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D4A | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003D6C | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003D8A | .rdata | utf16 | `t6` |
| 0x140003D8E | .rdata | ascii | `_initterm` |
| 0x140003D96 | .rdata | utf16 | `m7` |
| 0x140003D9A | .rdata | ascii | `_initterm_e` |
| 0x140003DA4 | .rdata | utf16 | `eU` |
| 0x140003DA8 | .rdata | ascii | `exit` |
| 0x140003DB0 | .rdata | ascii | `_exit` |
| 0x140003DB4 | .rdata | utf16 | `tT` |
| 0x140003DB8 | .rdata | ascii | `_set_fmode` |
| 0x140003DC6 | .rdata | ascii | `__p___argc` |
| 0x140003DD4 | .rdata | ascii | `__p___argv` |
| 0x140003DE2 | .rdata | ascii | `_cexit` |
| 0x140003DEC | .rdata | ascii | `_c_exit` |
| 0x140003DF2 | .rdata | utf16 | `t=` |
| 0x140003DF6 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E24 | .rdata | ascii | `_configthreadlocale` |
| 0x140003E3A | .rdata | ascii | `_set_new_mode` |
| 0x140003E4A | .rdata | ascii | `__p__commode` |
| 0x140003E5A | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003E76 | .rdata | ascii | `_register_onexit_function` |
| 0x140003E92 | .rdata | ascii | `_crt_atexit` |
| 0x140003E9C | .rdata | utf16 | `tg` |
| 0x140003EA0 | .rdata | ascii | `terminate` |
| 0x140003EAA | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003ECA | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003EEA | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F0C | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003F2E | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003F4E | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003F72 | .rdata | ascii | `memcpy` |
| 0x140004041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  583b0000 00000000 723b0000 00000000
140003010  883b0000 00000000 9e3b0000 00000000
140003020  b83b0000 00000000 ce3b0000 00000000
140003030  ec3b0000 00000000 00000000 00000000
140003040  0e3c0000 00000000 263c0000 00000000
140003050  3c3c0000 00000000 703f0000 00000000
140003060  00000000 00000000 883c0000 00000000
140003070  00000000 00000000 7e3c0000 00000000
140003080  383e0000 00000000 ee3c0000 00000000
140003090  de3c0000 00000000 00000000 00000000
1400030A0  223e0000 00000000 00000000 00000000
1400030B0  1a3d0000 00000000 00000000 00000000
1400030C0  f83c0000 00000000 0a3d0000 00000000
1400030D0  9e3e0000 00000000 483d0000 00000000
1400030E0  6a3d0000 00000000 903e0000 00000000
1400030F0  983d0000 00000000 a63d0000 00000000
140003100  ae3d0000 00000000 743e0000 00000000
140003110  c43d0000 00000000 d23d0000 00000000
140003120  e03d0000 00000000 ea3d0000 00000000
140003130  f43d0000 00000000 8c3d0000 00000000
140003140  583e0000 00000000 2e3d0000 00000000
140003150  00000000 00000000 d43c0000 00000000
140003160  ca3c0000 00000000 b63d0000 00000000
140003170  b43c0000 00000000 9a3c0000 00000000
140003180  923c0000 00000000 c03c0000 00000000
140003190  e63c0000 00000000 483e0000 00000000
1400031A0  6c3c0000 00000000 00000000 00000000
1400031B0  50200040 01000000 50200040 01000000
1400031C0  e0250040 01000000 00260040 01000000
1400031D0  00260040 01000000 00000000 00000000
1400031E0  c0250040 01000000 00000000 00000000
1400031F0  601b0040 01000000 00000000 00000000
140003200  00000000 00000000 901a0040 01000000
140003210  501b0040 01000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  901a0000 501b0000 601b0000 001d0000
140003250  201d0000 20200000 50200000 10210000
140003260  b0210000 c0250000 00000000 00000000
140003270  ffffffff ffffffff ffffffff ffffffff
140003280  45525220 6d656d00 45525220 6c696e65
140003290  20256c75 0a000000 45525220 68647200
1400032A0  45525220 74797065 00000000 00000000
1400032B0  45525220 7472756e 63000000 00000000
1400032C0  45525220 63726300 45525220 6c656e00
1400032D0  74797065 3d257520 666c6167 733d2575
1400032E0  206c656e 3d257a75 20646174 613d0000
1400032F0  25303278 00000000 656e6300 64656300
140003300  45525220 75736167 65000000 00000000
140003310  40010000 00000000 00000000 00000000
140003320  00000000 00000000 00000000 00000000
140003330  00000000 00000000 00000000 00000000
140003340  00000000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00400040 01000000
140003370  00000000 00000000 00000000 00000000
140003380  b0310040 01000000 c0310040 01000000
140003390  40320040 01000000 0a000000 00000000
1400033A0  00750100 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00350040 01000000 00000000 00000000
140003420  00000000 00000000 b8310040 01000000
140003430  c8310040 01000000 d0310040 01000000
140003440  d8310040 01000000 e0310040 01000000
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
140003500  18000000 03800380 18350000 20000000
140003510  38350000 20000000 351d0000 4b1d0000
140003520  db1e0000 45230000 54230000 b6230000
140003530  06240000 5b240000 00100000 600a0000
140003540  901a0000 100a0000 3c250000 84000000
140003550  06260000 36000000 00000000 00000000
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
140003790  00000000 00000000 00000000 00000000
1400037A0  00000000 00000000 00000000 00000000
1400037B0  00000000 00000000 00000000 00000000
1400037C0  00000000 00000000 00000000 00000000
1400037D0  00000000 00000000 00000000 00000000
1400037E0  00000000 00000000 00000000 00000000
1400037F0  00000000 00000000 00000000 00000000
140003800  00000000 00000000 00000000 00000000
140003810  011b0400 1b521770 16601530 19260a00
140003820  14011900 0df00be0 09d007c0 05700460
140003830  03500230 3c250000 b0000000 00000000
140003840  01000000 01060200 06320230 01040100
140003850  04420000 090f0600 0f640900 0f340800
140003860  0f520b70 a0240000 02000000 a51b0000
140003870  aa1c0000 06260000 aa1c0000 de1c0000
140003880  f01c0000 06260000 aa1c0000 01060200
140003890  06320250 09040100 04220000 a0240000
1400038A0  01000000 331e0000 bd1e0000 24260000
1400038B0  bd1e0000 01020100 02500000 010d0400
1400038C0  0d340a00 0d520650 010a0400 0a340600
1400038D0  0a320670 01140800 14640700 14540600
1400038E0  14340500 14121070 01000000 00000000
1400038F0  01000000 a8390000 00000000 00000000
140003900  003c0000 00300000 e8390000 00000000
140003910  00000000 5a3c0000 40300000 003b0000
140003920  00000000 00000000 aa3e0000 58310000
140003930  203a0000 00000000 00000000 ca3e0000
140003940  78300000 103a0000 00000000 00000000
140003950  ea3e0000 68300000 683a0000 00000000
140003960  00000000 0c3f0000 c0300000 583a0000
140003970  00000000 00000000 2e3f0000 b0300000
140003980  483a0000 00000000 00000000 4e3f0000
140003990  a0300000 00000000 00000000 00000000
1400039A0  00000000 00000000 583b0000 00000000
1400039B0  723b0000 00000000 883b0000 00000000
1400039C0  9e3b0000 00000000 b83b0000 00000000
1400039D0  ce3b0000 00000000 ec3b0000 00000000
1400039E0  00000000 00000000 0e3c0000 00000000
1400039F0  263c0000 00000000 3c3c0000 00000000
140003A00  703f0000 00000000 00000000 00000000
140003A10  883c0000 00000000 00000000 00000000
140003A20  7e3c0000 00000000 383e0000 00000000
140003A30  ee3c0000 00000000 de3c0000 00000000
140003A40  00000000 00000000 223e0000 00000000
140003A50  00000000 00000000 1a3d0000 00000000
140003A60  00000000 00000000 f83c0000 00000000
140003A70  0a3d0000 00000000 9e3e0000 00000000
140003A80  483d0000 00000000 6a3d0000 00000000
140003A90  903e0000 00000000 983d0000 00000000
140003AA0  a63d0000 00000000 ae3d0000 00000000
140003AB0  743e0000 00000000 c43d0000 00000000
140003AC0  d23d0000 00000000 e03d0000 00000000
140003AD0  ea3d0000 00000000 f43d0000 00000000
140003AE0  8c3d0000 00000000 583e0000 00000000
140003AF0  2e3d0000 00000000 00000000 00000000
140003B00  d43c0000 00000000 ca3c0000 00000000
140003B10  b63d0000 00000000 b43c0000 00000000
140003B20  9a3c0000 00000000 923c0000 00000000
140003B30  c03c0000 00000000 e63c0000 00000000
140003B40  483e0000 00000000 6c3c0000 00000000
140003B50  00000000 00000000 80045175 65727950
140003B60  6572666f 726d616e 6365436f 756e7465
140003B70  72004102 47657443 75727265 6e745072
140003B80  6f636573 73496400 45024765 74437572
140003B90  72656e74 54687265 61644964 00001903
140003BA0  47657453 79737465 6d54696d 65417346
140003BB0  696c6554 696d6500 9903496e 69746961
140003BC0  6c697a65 534c6973 74486561 6400b705
140003BD0  53657455 6e68616e 646c6564 45786365
140003BE0  7074696f 6e46696c 74657200 a4024765
140003BF0  744d6f64 756c6548 616e646c 65570000
140003C00  4b45524e 454c3332 2e646c6c 00000800
140003C10  5f5f435f 73706563 69666963 5f68616e
140003C20  646c6572 00001b00 5f5f6375 7272656e
140003C30  745f6578 63657074 696f6e00 1c005f5f
140003C40  63757272 656e745f 65786365 7074696f
140003C50  6e5f636f 6e746578 74005643 52554e54
140003C60  494d4531 34302e64 6c6c0000 00005f5f
140003C70  61637274 5f696f62 5f66756e 63001a00
140003C80  7265616c 6c6f6300 64007374 72746f75
140003C90  6c009300 70757473 00000300 5f5f7374
140003CA0  64696f5f 636f6d6d 6f6e5f76 66707269
140003CB0  6e746600 57005f73 65746d6f 64650000
140003CC0  26005f66 696c656e 6f009200 70757463
140003CD0  68617200 8a006677 72697465 00001800
140003CE0  66726565 00008300 66726561 64001900
140003CF0  6d616c6c 6f630000 40005f73 65685f66
140003D00  696c7465 725f6578 65004200 5f736574
140003D10  5f617070 5f747970 65000900 5f5f7365
140003D20  74757365 726d6174 68657272 00001800
140003D30  5f636f6e 66696775 72655f6e 6172726f
140003D40  775f6172 67760000 33005f69 6e697469
140003D50  616c697a 655f6e61 72726f77 5f656e76
140003D60  69726f6e 6d656e74 00002800 5f676574
140003D70  5f696e69 7469616c 5f6e6172 726f775f
140003D80  656e7669 726f6e6d 656e7400 36005f69
140003D90  6e697474 65726d00 37005f69 6e697474
140003DA0  65726d5f 65005500 65786974 00002300
140003DB0  5f657869 74005400 5f736574 5f666d6f
140003DC0  64650000 04005f5f 705f5f5f 61726763
140003DD0  00000500 5f5f705f 5f5f6172 67760000
140003DE0  16005f63 65786974 00001500 5f635f65
140003DF0  78697400 3d005f72 65676973 7465725f
140003E00  74687265 61645f6c 6f63616c 5f657865
140003E10  5f617465 7869745f 63616c6c 6261636b
140003E20  00000800 5f636f6e 66696774 68726561
140003E30  646c6f63 616c6500 16005f73 65745f6e
140003E40  65775f6d 6f646500 01005f5f 705f5f63
140003E50  6f6d6d6f 64650000 34005f69 6e697469
140003E60  616c697a 655f6f6e 65786974 5f746162
140003E70  6c650000 3c005f72 65676973 7465725f
140003E80  6f6e6578 69745f66 756e6374 696f6e00
140003E90  1e005f63 72745f61 74657869 74006700
140003EA0  7465726d 696e6174 65006170 692d6d73
140003EB0  2d77696e 2d637274 2d737464 696f2d6c
140003EC0  312d312d 302e646c 6c006170 692d6d73
140003ED0  2d77696e 2d637274 2d686561 702d6c31
140003EE0  2d312d30 2e646c6c 00006170 692d6d73
140003EF0  2d77696e 2d637274 2d636f6e 76657274
140003F00  2d6c312d 312d302e 646c6c00 6170692d
140003F10  6d732d77 696e2d63 72742d72 756e7469
140003F20  6d652d6c 312d312d 302e646c 6c006170
140003F30  692d6d73 2d77696e 2d637274 2d6d6174
140003F40  682d6c31 2d312d30 2e646c6c 00006170
140003F50  692d6d73 2d77696e 2d637274 2d6c6f63
140003F60  616c652d 6c312d31 2d302e64 6c6c0000
140003F70  3c00 6d656d63 70790000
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
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140003380 -> 1400031B0 "P "  c0310040 01000000
140003428 -> 1400031B8 "P "  c8310040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001630  mov r8,rdi
140001633  mov edx,r14d
140001636  mov r9,rax
140001639  mov rcx,r12
14000163C  call qword ptr [0000000140003158h]
140001642  mov rbp,qword ptr [rsp+28h]
140001647  xor r9d,r9d
14000164A  cmp r13,r15
14000164D  jae 0000000140001672
14000164F  mov rcx,r13
140001652  jmp 0000000140001290
140001657  mov edx,dword ptr [rsp+28h]
14000165B  lea rcx,[0000000140003288h]
140001662  call 00000001400010D0

1400018CD  shr r13d,4
1400018D1  shr ebx,3
1400018D4  and r13d,1
1400018D8  and ebx,1
1400018DB  test rdi,rdi
1400018DE  je 00000001400018F6
1400018E0  mov rdx,qword ptr [rsp+00000000000000A8h]
1400018E8  mov r8,rdi
1400018EB  add rdx,r11
1400018EE  mov rcx,r12
1400018F1  call 00000001400025C0
1400018F6  mov r8d,dword ptr [rsp+28h]
1400018FB  lea rcx,[00000001400032D0h]
140001902  mov edx,dword ptr [rsp+20h]
140001906  add r8d,r8d
140001909  or r8d,r13d
14000190C  mov r9,rdi
14000190F  add r8d,r8d
140001912  add r14,2
140001916  or r8d,ebx
140001919  call 00000001400010D0
14000191E  test rdi,rdi
140001921  jne 0000000140001930
140001923  mov ecx,2Dh
140001928  call qword ptr [0000000140003160h]
14000192E  jmp 0000000140001959
140001930  xor ebx,ebx
140001932  test rdi,rdi
140001935  je 0000000140001959
140001937  nop word ptr [rax+rax+0000000000000000h]
140001940  movzx edx,byte ptr [r12+rbx]
140001945  lea rcx,[00000001400032F0h]
14000194C  call 00000001400010D0
~~~

---

## CLI contract

# p01_wire — CLI contract

    p01_wire enc
    p01_wire dec

`enc` reads text lines of the form `TYPE URGENT ACK HEX` and writes binary
frames to stdout. The first three fields are decimal. Use `-` for empty data.
`dec` reads binary frames and prints one line per frame in this format.

    type=<t> flags=<f> len=<n> data=<lowercase hex or ->

Exit 0 on success. Errors go to stdout.

- 2 for `ERR usage`, `ERR line <n>`, `ERR hdr` or `ERR type`
- 3 for `ERR crc` or `ERR mem`
- 4 for `ERR trunc`
- 5 for `ERR len`

Example: with `dec`, input bytes `0b 00 97 70` produce `type=3 flags=1 len=0 data=-`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p01_wire
 * variant: B4
 * binary_sha256: 6d718314ec63500757dcb20a0cc669f235e97184383b2360349ec79619a6970b
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=188) ----

void FUN_140001000(longlong param_1,ulonglong param_2)

{
  ushort uVar1;
  ushort uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  uVar2 = 0xffff;
  if (param_2 != 0) {
    do {
      uVar2 = (ushort)*(byte *)(param_1 + uVar3) << 8 ^ uVar2;
      uVar1 = uVar2 * 2;
      if ((short)uVar2 < 0) {
        uVar1 = uVar1 ^ 0x8bb7;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar2 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar2 = uVar1 * 2;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < param_2);
  }
  return;
}

// ---- 0x1400010C0 FUN_1400010c0 (size=8) ----

undefined * FUN_1400010c0(void)

{
  return &DAT_140004108;
}

// ---- 0x1400010D0 FUN_1400010d0 (size=85) ----

void FUN_1400010d0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_1400010c0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001130 FUN_140001130 (size=2349) ----

void FUN_140001130(int param_1,longlong param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined2 uVar4;
  short sVar5;
  int iVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  FILE *pFVar10;
  void *pvVar11;
  void *pvVar12;
  size_t sVar13;
  byte *_Memory;
  ulonglong uVar14;
  longlong lVar15;
  ulonglong uVar16;
  char *pcVar17;
  int iVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  size_t sVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  longlong lVar25;
  size_t sVar26;
  undefined1 auStack_108 [32];
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_d8;
  ulonglong local_d0;
  ulonglong local_c0 [6];
  char *local_90 [6];
  char *local_60;
  ulonglong local_58;
  
  local_58 = DAT_140004000 ^ (ulonglong)auStack_108;
  pFVar10 = (FILE *)__acrt_iob_func(0);
  iVar6 = _fileno(pFVar10);
  _setmode(iVar6,0x8000);
  pFVar10 = (FILE *)__acrt_iob_func(1);
  iVar6 = _fileno(pFVar10);
  _setmode(iVar6,0x8000);
  if (param_1 == 2) {
    lVar25 = 0;
    do {
      lVar15 = lVar25 + 1;
      if (*(char *)(*(longlong *)(param_2 + 8) + lVar25) != (&DAT_1400032f8)[lVar25]) {
        lVar25 = 0;
        goto LAB_1400016b0;
      }
      lVar25 = lVar15;
    } while (lVar15 != 4);
    sVar22 = 0x1000;
    pvVar11 = malloc(0x1000);
    if (pvVar11 == (void *)0x0) {
LAB_140001310:
      pvVar12 = (void *)0x0;
      _Memory = (byte *)malloc(0x10008);
      pvVar11 = malloc(0x10000);
    }
    else {
      sVar26 = 0;
      do {
        pvVar12 = pvVar11;
        if (sVar26 == sVar22) {
          sVar22 = sVar22 * 2;
          pvVar12 = realloc(pvVar11,sVar22);
          if (pvVar12 == (void *)0x0) {
            free(pvVar11);
            goto LAB_140001310;
          }
        }
        pFVar10 = (FILE *)__acrt_iob_func(0);
        sVar13 = fread((void *)((longlong)pvVar12 + sVar26),1,sVar22 - sVar26,pFVar10);
        sVar26 = sVar26 + sVar13;
        pvVar11 = pvVar12;
      } while (sVar13 != 0);
      _Memory = (byte *)malloc(0x10008);
      pvVar11 = malloc(0x10000);
      local_e8 = pvVar11;
      if (((pvVar12 != (void *)0x0) && (_Memory != (byte *)0x0)) && (pvVar11 != (void *)0x0)) {
        local_d8 = 0;
        uVar14 = 0;
        uVar21 = 0;
        if (sVar26 != 0) {
          do {
            uVar23 = 0;
            uVar21 = uVar21 + 1;
            for (uVar16 = uVar14;
                (uVar16 < sVar26 && (*(char *)((longlong)pvVar12 + uVar16) != '\n'));
                uVar16 = uVar16 + 1) {
            }
            uVar20 = uVar16 + 1;
            if (sVar26 <= uVar16) {
              uVar20 = uVar16;
            }
            local_e0 = uVar21;
            if (uVar14 < uVar16) {
              if (*(char *)((longlong)pvVar12 + (uVar16 - 1)) == '\r') {
                uVar16 = uVar16 - 1;
                goto LAB_1400012cb;
              }
LAB_1400012d1:
              uVar24 = uVar23;
              if (uVar14 < uVar16) {
                while (uVar24 < 6) {
                  while (*(char *)((longlong)pvVar12 + uVar14) == ' ') {
                    uVar14 = uVar14 + 1;
                    if (uVar16 <= uVar14) goto LAB_140001392;
                  }
                  local_90[uVar24] = (char *)((longlong)pvVar12 + uVar14);
                  local_c0[uVar24] = 0;
                  uVar19 = uVar23;
                  do {
                    if (*(char *)((longlong)pvVar12 + uVar14) == ' ') break;
                    uVar19 = uVar19 + 1;
                    uVar14 = uVar14 + 1;
                    local_c0[uVar24] = uVar19;
                  } while (uVar14 < uVar16);
                  uVar24 = uVar24 + 1;
                  if (uVar16 <= uVar14) break;
                }
LAB_140001392:
                uVar14 = local_c0[0];
                if (uVar24 == 4) {
                  uVar24 = 10;
                  local_90[0][local_c0[0]] = '\0';
                  uVar7 = strtoul(local_90[0],&local_60,10);
                  uVar16 = local_c0[1];
                  if (((*local_60 == '\0') && (uVar14 != 0)) && (uVar7 < 6)) {
                    uVar24 = 10;
                    local_90[1][local_c0[1]] = '\0';
                    uVar8 = strtoul(local_90[1],&local_60,10);
                    uVar14 = local_c0[2];
                    uVar21 = local_e0;
                    if (((*local_60 == '\0') && (uVar16 != 0)) && (uVar8 < 2)) {
                      uVar24 = 10;
                      local_90[2][local_c0[2]] = '\0';
                      uVar9 = strtoul(local_90[2],&local_60,10);
                      uVar23 = (ulonglong)uVar9;
                      uVar21 = local_e0;
                      if (((*local_60 == '\0') && (uVar14 != 0)) && (uVar9 < 2)) {
                        if ((local_c0[3] != 1) || (uVar14 = 0, *local_90[3] != '-')) {
                          if (((local_c0[3] & 1) != 0) ||
                             (uVar14 = local_c0[3] >> 1, 0x10000 < uVar14)) goto LAB_14000165b;
                          if (uVar14 != 0) {
                            uVar24 = 0;
                            do {
                              bVar2 = local_90[3][uVar24 * 2];
                              if (bVar2 - 0x30 < 10) {
                                iVar6 = bVar2 - 0x30;
                              }
                              else if (bVar2 - 0x61 < 6) {
                                iVar6 = bVar2 - 0x57;
                              }
                              else if (bVar2 - 0x41 < 6) {
                                iVar6 = bVar2 - 0x37;
                              }
                              else {
                                iVar6 = -1;
                              }
                              bVar2 = local_90[3][uVar24 * 2 + 1];
                              if (bVar2 - 0x30 < 10) {
                                iVar18 = bVar2 - 0x30;
                              }
                              else if (bVar2 - 0x61 < 6) {
                                iVar18 = bVar2 - 0x57;
                              }
                              else if (bVar2 - 0x41 < 6) {
                                iVar18 = bVar2 - 0x37;
                              }
                              else {
                                iVar18 = -1;
                              }
                              if ((iVar6 < 0) || (iVar18 < 0)) goto LAB_14000165b;
                              *(byte *)((longlong)local_e8 + uVar24) =
                                   (char)iVar6 << 4 | (byte)iVar18;
                              uVar24 = uVar24 + 1;
                            } while (uVar24 < uVar14);
                          }
                        }
                        if (((((byte)uVar7 < 6) && ((byte)uVar8 < 2)) && ((byte)uVar9 < 2)) &&
                           (uVar14 < 0x10001)) {
                          bVar2 = 0;
                          if (0xff < uVar14) {
                            bVar2 = 0x20;
                          }
                          *_Memory = (((byte)uVar9 & 1) * '\x02' | (byte)uVar8 & 1) << 3 | bVar2 |
                                     (byte)uVar7 & 7;
                          uVar21 = uVar14;
                          uVar23 = 0;
                          do {
                            uVar16 = uVar23;
                            uVar23 = uVar16 + 1;
                            bVar3 = (byte)uVar21 & 0x7f;
                            uVar21 = uVar21 >> 7;
                            bVar2 = bVar3 | 0x80;
                            if (uVar21 == 0) {
                              bVar2 = bVar3;
                            }
                            _Memory[uVar23] = bVar2;
                          } while (uVar21 != 0);
                          uVar16 = uVar16 + 2;
                          uVar24 = 0;
                          if (uVar14 != 0) {
                            uVar24 = uVar14;
                            memcpy(_Memory + uVar16,local_e8,uVar14);
                            uVar16 = uVar16 + uVar14;
                          }
                          uVar4 = FUN_140001000((longlong)_Memory,uVar16);
                          _Memory[uVar16] = (byte)uVar4;
                          _Memory[uVar16 + 1] = (byte)((ushort)uVar4 >> 8);
                          uVar21 = local_e0;
                          if (uVar16 + 2 != 0) {
                            pFVar10 = (FILE *)__acrt_iob_func(1);
                            fwrite(_Memory,1,uVar16 + 2,pFVar10);
                            goto LAB_14000164a;
                          }
                        }
                      }
                    }
                  }
                }
              }
LAB_14000165b:
              FUN_1400010d0("ERR line %lu\n",uVar21 & 0xffffffff,uVar24,uVar23);
              break;
            }
LAB_1400012cb:
            if (uVar16 != uVar14) goto LAB_1400012d1;
LAB_14000164a:
            uVar14 = uVar20;
            uVar21 = local_e0;
          } while (uVar20 < sVar26);
        }
        pvVar11 = local_e8;
        free(pvVar12);
        free(_Memory);
        free(pvVar11);
        goto LAB_140001a39;
      }
    }
    free(pvVar12);
    free(_Memory);
    free(pvVar11);
    puts("ERR mem");
  }
  else {
LAB_140001a27:
    puts("ERR usage");
  }
  goto LAB_140001a39;
  while (lVar25 = lVar15, lVar15 != 4) {
LAB_1400016b0:
    lVar15 = lVar25 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar25) != (&DAT_1400032fc)[lVar25])
    goto LAB_140001a27;
  }
  sVar22 = 0x1000;
  pvVar11 = malloc(0x1000);
  if (pvVar11 == (void *)0x0) {
LAB_140001808:
    pvVar12 = (void *)0x0;
    pvVar11 = malloc(0x10000);
  }
  else {
    sVar26 = 0;
    do {
      pvVar12 = pvVar11;
      if (sVar26 == sVar22) {
        sVar22 = sVar22 * 2;
        pvVar12 = realloc(pvVar11,sVar22);
        if (pvVar12 == (void *)0x0) {
          free(pvVar11);
          goto LAB_140001808;
        }
      }
      pFVar10 = (FILE *)__acrt_iob_func(0);
      sVar13 = fread((void *)((longlong)pvVar12 + sVar26),1,sVar22 - sVar26,pFVar10);
      sVar26 = sVar26 + sVar13;
      pvVar11 = pvVar12;
    } while (sVar13 != 0);
    pvVar11 = malloc(0x10000);
    if ((pvVar12 != (void *)0x0) && (pvVar11 != (void *)0x0)) {
      local_d0 = 0;
      local_d8 = 0;
      if (sVar26 != 0) {
        do {
          uVar21 = sVar26 - local_d0;
          if (uVar21 == 0) {
LAB_1400019c3:
            iVar6 = 3;
LAB_1400019c9:
            pcVar17 = "ERR hdr";
            if (iVar6 == 3) {
              puts("ERR trunc");
            }
            else if (iVar6 == 4) {
              puts("ERR crc");
            }
            else {
              if (iVar6 == 5) {
                pcVar17 = "ERR len";
              }
              puts(pcVar17);
            }
            break;
          }
          pcVar17 = (char *)(local_d0 + (longlong)pvVar12);
          bVar2 = *(byte *)(local_d0 + (longlong)pvVar12);
          local_60 = pcVar17;
          if ((bVar2 & 0xc0) != 0) goto LAB_1400019bb;
          local_e8 = (void *)(CONCAT44(local_e8._4_4_,(uint)bVar2) & 0xffffffff00000007);
          if (5 < (bVar2 & 7)) {
            puts("ERR type");
            break;
          }
          local_e0 = CONCAT44(local_e0._4_4_,(uint)(bVar2 >> 5)) & 0xffffffff00000001;
          if (uVar21 < 2) goto LAB_1400019c3;
          uVar23 = 0;
          bVar3 = 0;
          uVar14 = 0;
          if (uVar21 == 1) {
LAB_1400019bb:
            iVar6 = 1;
            goto LAB_1400019c9;
          }
          while( true ) {
            if (4 < uVar14) goto LAB_1400019bb;
            bVar1 = pcVar17[uVar14 + 1];
            uVar23 = uVar23 | (ulonglong)(bVar1 & 0x7f) << (bVar3 & 0x3f);
            if (-1 < (char)bVar1) break;
            uVar14 = uVar14 + 1;
            if (uVar21 - 1 <= uVar14) goto LAB_1400019bb;
            bVar3 = bVar3 + 7;
          }
          if (((uVar14 != 0) && (bVar1 == 0)) || (uVar14 == 0xffffffffffffffff)) goto LAB_1400019bb;
          if (0x10000 < uVar23) {
            iVar6 = 5;
            goto LAB_1400019c9;
          }
          if ((uint)(0xff < uVar23) != (bVar2 >> 5 & 1)) goto LAB_1400019bb;
          lVar25 = uVar14 + 2;
          if ((uVar21 - lVar25 < uVar23) || ((uVar21 - lVar25) - uVar23 < 2)) goto LAB_1400019c3;
          uVar21 = lVar25 + uVar23;
          sVar5 = FUN_140001000((longlong)pcVar17,uVar21);
          if (sVar5 != CONCAT11(pcVar17[uVar21 + 1],pcVar17[uVar21])) {
            iVar6 = 4;
            goto LAB_1400019c9;
          }
          if (uVar23 != 0) {
            memcpy(pvVar11,local_60 + lVar25,uVar23);
          }
          uVar16 = (ulonglong)(((int)local_e0 * 2 | bVar2 >> 4 & 1) * 2 | bVar2 >> 3 & 1);
          uVar14 = uVar23;
          FUN_1400010d0("type=%u flags=%u len=%zu data=",(ulonglong)local_e8 & 0xffffffff,uVar16,
                        uVar23);
          if (uVar23 == 0) {
            putchar(0x2d);
          }
          else {
            uVar20 = 0;
            if (uVar23 != 0) {
              do {
                FUN_1400010d0(&DAT_1400032f0,(ulonglong)*(byte *)((longlong)pvVar11 + uVar20),uVar16
                              ,uVar14);
                uVar20 = uVar20 + 1;
              } while (uVar20 < uVar23);
            }
          }
          putchar(10);
          local_d0 = local_d0 + uVar21 + 2;
        } while (local_d0 < sVar26);
      }
      free(pvVar12);
      free(pvVar11);
      goto LAB_140001a39;
    }
  }
  free(pvVar12);
  free(pvVar11);
  puts("ERR mem");
LAB_140001a39:
  FUN_140001a70(local_58 ^ (ulonglong)auStack_108);
  return;
}

// ---- 0x140001A70 FUN_140001a70 (size=30) ----

void FUN_140001a70(longlong param_1)

{
  if ((param_1 == DAT_140004000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001d20();
  return;
}

// ---- 0x140001A90 FUN_140001a90 (size=182) ----

void FUN_140001a90(void)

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
  uVar5 = FUN_14000202c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002020();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000216c();
    atexit(FUN_1400021b0);
    uVar7 = FUN_140002024();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002034();
      bVar2 = FUN_140002078();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002020);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002020();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002044();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002020();
      uVar5 = thunk_FUN_140002020();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002094(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001B50 FUN_140001b50 (size=16) ----

undefined8 FUN_140001b50(void)

{
  FUN_14000205c();
  return 0;
}

// ---- 0x140001B60 FUN_140001b60 (size=25) ----

void FUN_140001b60(void)

{
  ulonglong uVar1;
  
  FUN_1400020f8();
  uVar1 = FUN_140002020();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001B7C __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

int __scrt_common_main_seh(void)

{
  longlong lVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint *puVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002094(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_140004080 != 1) {
      if (DAT_140004080 == 0) {
        DAT_140004080 = 1;
        iVar4 = _initterm_e(&DAT_140003200,&DAT_140003218);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e8,&DAT_1400031f8);
        DAT_140004080 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002084();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_14000208c();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_140001130(*puVar8,lVar1);
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_140001ce8;
    }
  }
  FUN_140002094(7);
LAB_140001ce8:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140001D00 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140001D20 FUN_140001d20 (size=8) ----

void FUN_140001d20(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001D28 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001d56:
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
      if (bVar2) goto LAB_140001d56;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001D64 __scrt_initialize_crt (size=58) ----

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
    DAT_140004090 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140002044();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002044();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002044();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001DA0 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002094(5);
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

// ---- 0x140001E2C __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001eb9) */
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
       param_1 - 0x140000000U < uVar1)) goto LAB_140001ea2;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001ea2:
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

// ---- 0x140001EC4 __scrt_release_startup_lock (size=36) ----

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
    DAT_140004088 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140001EE8 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140004090 == '\0') || (param_2 == '\0')) {
    FUN_140002044();
    FUN_140002044();
  }
  return 1;
}

// ---- 0x140001F14 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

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

// ---- 0x140001F50 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140001F68 __security_init_cookie (size=175) ----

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

// ---- 0x140002020 FUN_140002020 (size=3) ----

undefined8 FUN_140002020(void)

{
  return 0;
}

// ---- 0x140002024 FUN_140002024 (size=6) ----

undefined8 FUN_140002024(void)

{
  return 1;
}

// ---- 0x14000202C FUN_14000202c (size=6) ----

undefined8 FUN_14000202c(void)

{
  return 0x4000;
}

// ---- 0x140002034 FUN_140002034 (size=14) ----

void FUN_140002034(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000203b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040d0);
  return;
}

// ---- 0x140002044 FUN_140002044 (size=3) ----

undefined1 FUN_140002044(void)

{
  return 1;
}

// ---- 0x140002050 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002054 FUN_140002054 (size=8) ----

undefined * FUN_140002054(void)

{
  return &DAT_1400040e0;
}

// ---- 0x14000205C FUN_14000205c (size=27) ----

void FUN_14000205c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400010c0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002054();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002078 FUN_140002078 (size=12) ----

bool FUN_140002078(void)

{
  return DAT_14000404c == 0;
}

// ---- 0x140002084 FUN_140002084 (size=8) ----

undefined * FUN_140002084(void)

{
  return &DAT_140004100;
}

// ---- 0x14000208C FUN_14000208c (size=8) ----

undefined * FUN_14000208c(void)

{
  return &DAT_1400040f8;
}

// ---- 0x140002094 FUN_140002094 (size=5) ----

void FUN_140002094(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400020A4 __scrt_is_managed_app (size=82) ----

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

// ---- 0x1400020F8 FUN_1400020f8 (size=14) ----

void FUN_1400020f8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400020ff. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002110);
  return;
}

// ---- 0x140002110 FUN_140002110 (size=90) ----

undefined8 FUN_140002110(undefined8 *param_1)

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

// ---- 0x14000216C FUN_14000216c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000216c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037f8; puVar1 < &DAT_1400037f8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400021B0 FUN_1400021b0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400021b0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003808; puVar1 < &DAT_140003808; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400021EC __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400022d7) */
/* WARNING: Removing unreachable block (ram,0x0001400022c7) */
/* WARNING: Removing unreachable block (ram,0x0001400022a2) */
/* WARNING: Removing unreachable block (ram,0x000140002226) */
/* WARNING: Removing unreachable block (ram,0x000140002204) */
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

// ---- 0x140002488 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004070 != 0;
}

// ---- 0x14000253C FUN_14000253c (size=29) ----

undefined8 FUN_14000253c(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_14000255c(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x14000255C FUN_14000255c (size=99) ----

void FUN_14000255c(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_140001a70(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x1400025E0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400025e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002606 FUN_140002606 (size=29) ----

void FUN_140002606(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002624 FUN_140002624 (size=23) ----

bool FUN_140002624(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
