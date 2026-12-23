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

- Program: `p05_exc`
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p05_exc / B2

## File
- binary: `p05_exc.exe`
- sha256: `851e6a776c10f18327d55c85ce53cff9adc8ec757748dfef1ecb304bfe689cea`
- size: 11776 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1AC8 (VA 0x140001AC8)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x134C | 0x1400 | 6.091 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xE9C | 0x1000 | 3.978 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x1B0 | 0x200 | 3.286 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x2C | 0x200 | 0.656 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `longjmp`, `__C_specific_handler`, `__intrinsic_setjmp`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `__acrt_iob_func`, `__stdio_common_vfprintf`, `_set_fmode`, `puts`, `fread`, `__p__commode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `malloc`, `free`, `_set_new_mode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_configure_narrow_argv`, `_set_app_type`, `_seh_filter_exe`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `terminate`, `__p___argc`, `_initialize_narrow_environment`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_get_initial_narrow_environment`, `__p___argv`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140004040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

124 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003028 | .rdata | ascii | `&;` |
| 0x140003030 | .rdata | ascii | `D;` |
| 0x140003040 | .rdata | ascii | `f;` |
| 0x140003048 | .rdata | ascii | `p;` |
| 0x140003078 | .rdata | ascii | `2<` |
| 0x140003080 | .rdata | ascii | `(<` |
| 0x140003088 | .rdata | ascii | ` <` |
| 0x140003090 | .rdata | ascii | `\|=` |
| 0x1400030A0 | .rdata | ascii | `f=` |
| 0x1400030B0 | .rdata | ascii | `^<` |
| 0x1400030C0 | .rdata | ascii | `r<` |
| 0x1400030C8 | .rdata | ascii | `N<` |
| 0x1400030D0 | .rdata | ascii | `<<` |
| 0x140003110 | .rdata | ascii | `$=` |
| 0x140003118 | .rdata | ascii | `.=` |
| 0x140003120 | .rdata | ascii | `8=` |
| 0x140003220 | .rdata | ascii | `depth` |
| 0x140003228 | .rdata | ascii | `syntax` |
| 0x140003230 | .rdata | ascii | `range` |
| 0x140003238 | .rdata | ascii | `fault` |
| 0x140003240 | .rdata | ascii | `div0` |
| 0x140003248 | .rdata | ascii | `ERR mem` |
| 0x140003250 | .rdata | ascii | `%ld` |
| 0x140003258 | .rdata | ascii | `ERR %s %ld` |
| 0x1400032D8 | .rdata | ascii | `@@` |
| 0x140003410 | .rdata | ascii | `<4` |
| 0x140003430 | .rdata | ascii | `J!` |
| 0x1400036F5 | .rdata | ascii | `40` |
| 0x14000372C | .rdata | ascii | `!T` |
| 0x140003758 | .rdata | ascii | `!!` |
| 0x14000375C | .rdata | ascii | `!T` |
| 0x140003770 | .rdata | ascii | `H7` |
| 0x140003780 | .rdata | ascii | `H7` |
| 0x14000379C | .rdata | ascii | `H7` |
| 0x1400037B4 | .rdata | ascii | `H7` |
| 0x1400037BC | .rdata | ascii | `6"` |
| 0x1400037EB | .rdata | ascii | `p6"` |
| 0x140003824 | .rdata | ascii | `6"` |
| 0x140003834 | .rdata | ascii | `4#` |
| 0x14000387C | .rdata | ascii | ` 9` |
| 0x140003888 | .rdata | ascii | `X;` |
| 0x140003890 | .rdata | ascii | `\`9` |
| 0x1400038A0 | .rdata | ascii | `@0` |
| 0x1400038A4 | .rdata | ascii | `x:` |
| 0x1400038B4 | .rdata | ascii | `X1` |
| 0x1400038C8 | .rdata | ascii | `x0` |
| 0x1400038D8 | .rdata | ascii | `.>` |
| 0x1400038EC | .rdata | ascii | `P>` |
| 0x140003900 | .rdata | ascii | `p>` |
| 0x140003948 | .rdata | ascii | `&;` |
| 0x140003950 | .rdata | ascii | `D;` |
| 0x140003960 | .rdata | ascii | `f;` |
| 0x140003968 | .rdata | ascii | `p;` |
| 0x140003998 | .rdata | ascii | `2<` |
| 0x1400039A0 | .rdata | ascii | `(<` |
| 0x1400039A8 | .rdata | ascii | ` <` |
| 0x1400039B0 | .rdata | ascii | `\|=` |
| 0x1400039C0 | .rdata | ascii | `f=` |
| 0x1400039D0 | .rdata | ascii | `^<` |
| 0x1400039E0 | .rdata | ascii | `r<` |
| 0x1400039E8 | .rdata | ascii | `N<` |
| 0x1400039F0 | .rdata | ascii | `<<` |
| 0x140003A30 | .rdata | ascii | `$=` |
| 0x140003A38 | .rdata | ascii | `.=` |
| 0x140003A40 | .rdata | ascii | `8=` |
| 0x140003AB2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003ACC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003AE2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003AF8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003B12 | .rdata | ascii | `InitializeSListHead` |
| 0x140003B28 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003B46 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003B58 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003B68 | .rdata | ascii | `longjmp` |
| 0x140003B72 | .rdata | ascii | `__C_specific_handler` |
| 0x140003B8A | .rdata | ascii | `__intrinsic_setjmp` |
| 0x140003BA0 | .rdata | ascii | `__current_exception` |
| 0x140003BB6 | .rdata | ascii | `__current_exception_context` |
| 0x140003BD2 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003BE6 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003BF8 | .rdata | ascii | `fread` |
| 0x140003C00 | .rdata | ascii | `puts` |
| 0x140003C08 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003C22 | .rdata | ascii | `free` |
| 0x140003C2A | .rdata | ascii | `malloc` |
| 0x140003C34 | .rdata | ascii | `realloc` |
| 0x140003C3A | .rdata | utf16 | `c@` |
| 0x140003C3E | .rdata | ascii | `_seh_filter_exe` |
| 0x140003C4C | .rdata | utf16 | `eB` |
| 0x140003C50 | .rdata | ascii | `_set_app_type` |
| 0x140003C60 | .rdata | ascii | `__setusermatherr` |
| 0x140003C74 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003C8E | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003CB0 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003CCE | .rdata | utf16 | `t6` |
| 0x140003CD2 | .rdata | ascii | `_initterm` |
| 0x140003CDA | .rdata | utf16 | `m7` |
| 0x140003CDE | .rdata | ascii | `_initterm_e` |
| 0x140003CE8 | .rdata | utf16 | `eU` |
| 0x140003CEC | .rdata | ascii | `exit` |
| 0x140003CF4 | .rdata | ascii | `_exit` |
| 0x140003CF8 | .rdata | utf16 | `tT` |
| 0x140003CFC | .rdata | ascii | `_set_fmode` |
| 0x140003D0A | .rdata | ascii | `__p___argc` |
| 0x140003D18 | .rdata | ascii | `__p___argv` |
| 0x140003D26 | .rdata | ascii | `_cexit` |
| 0x140003D30 | .rdata | ascii | `_c_exit` |
| 0x140003D36 | .rdata | utf16 | `t=` |
| 0x140003D3A | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003D68 | .rdata | ascii | `_configthreadlocale` |
| 0x140003D7E | .rdata | ascii | `_set_new_mode` |
| 0x140003D8E | .rdata | ascii | `__p__commode` |
| 0x140003D9E | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003DBA | .rdata | ascii | `_register_onexit_function` |
| 0x140003DD6 | .rdata | ascii | `_crt_atexit` |
| 0x140003DE0 | .rdata | utf16 | `tg` |
| 0x140003DE4 | .rdata | ascii | `terminate` |
| 0x140003DEE | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003E0E | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003E2E | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003E50 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003E70 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003E94 | .rdata | ascii | `memcpy` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  b03a0000 00000000 ca3a0000 00000000
140003010  e03a0000 00000000 f63a0000 00000000
140003020  103b0000 00000000 263b0000 00000000
140003030  443b0000 00000000 00000000 00000000
140003040  663b0000 00000000 703b0000 00000000
140003050  883b0000 00000000 9e3b0000 00000000
140003060  b43b0000 00000000 923e0000 00000000
140003070  00000000 00000000 323c0000 00000000
140003080  283c0000 00000000 203c0000 00000000
140003090  7c3d0000 00000000 00000000 00000000
1400030A0  663d0000 00000000 00000000 00000000
1400030B0  5e3c0000 00000000 00000000 00000000
1400030C0  723c0000 00000000 4e3c0000 00000000
1400030D0  3c3c0000 00000000 d03c0000 00000000
1400030E0  dc3c0000 00000000 ea3c0000 00000000
1400030F0  f23c0000 00000000 e23d0000 00000000
140003100  083d0000 00000000 8c3c0000 00000000
140003110  243d0000 00000000 2e3d0000 00000000
140003120  383d0000 00000000 ae3c0000 00000000
140003130  163d0000 00000000 9c3d0000 00000000
140003140  b83d0000 00000000 d43d0000 00000000
140003150  00000000 00000000 e43b0000 00000000
140003160  063c0000 00000000 fa3c0000 00000000
140003170  fe3b0000 00000000 f63b0000 00000000
140003180  8c3d0000 00000000 00000000 00000000
140003190  f41d0040 01000000 f41d0040 01000000
1400031A0  f0220040 01000000 10230040 01000000
1400031B0  10230040 01000000 00000000 00000000
1400031C0  d8220040 01000000 00000000 00000000
1400031D0  30190040 01000000 00000000 00000000
1400031E0  00000000 00000000 68180040 01000000
1400031F0  20190040 01000000 00000000 00000000
140003200  00000000 00000000 00000000 00000000
140003210  00000000 00000000 00000000 00000000
140003220  64657074 68000000 73796e74 61780000
140003230  72616e67 65000000 6661756c 74000000
140003240  64697630 00000000 45525220 6d656d00
140003250  256c640a 00000000 45525220 25732025
140003260  6c640a00 00000000 00000000 00000000
140003270  ffffffff ffffffff ffffffff ffffffff
140003280  40010000 00000000 00000000 00000000
140003290  00000000 00000000 00000000 00000000
1400032A0  00000000 00000000 00000000 00000000
1400032B0  00000000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 40400040 01000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  90310040 01000000 a0310040 01000000
140003300  00000000 00000000 00000000 00000000
140003310  00010000 00000000 00000000 00000000
140003320  00000000 00000000 00000000 00000000
140003330  00000000 00000000 00000000 00000000
140003340  00000000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00340040 01000000 00000000 00000000
140003390  00000000 00000000 98310040 01000000
1400033A0  a8310040 01000000 b0310040 01000000
1400033B0  b8310040 01000000 c0310040 01000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  00000000 00000000 00000000 00000000
140003400  18000000 03800380 18340000 24000000
140003410  3c340000 10000000 5e180000 e91a0000
140003420  ff1a0000 8f1c0000 d9200000 e8200000
140003430  4a210000 9a210000 ef210000 00100000
140003440  30120000 16230000 36000000 00000000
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
1400036F0  011e0700 1e343000 1e012c00 12701160
140003700  10500000 01040100 04420000 01190600
140003710  19740600 0a340700 0a320660 010a0400
140003720  0a340700 0a320670 01210700 21540a00
140003730  0a4206e0 04700360 02300000 011b0400
140003740  1b521770 16601530 010a0500 0a8206c0
140003750  04700360 02300000 21210600 21540800
140003760  0df40600 05e40700 40160000 c1160000
140003770  48370000 21000000 40160000 c1160000
140003780  48370000 21000600 00f40600 00e40700
140003790  00540800 40160000 c1160000 48370000
1400037A0  21000400 00f40600 00e40700 40160000
1400037B0  c1160000 48370000 09000000 36220000
1400037C0  01000000 5c180000 65180000 01000000
1400037D0  65180000 01060200 06320230 090f0600
1400037E0  0f640900 0f340800 0f520b70 36220000
1400037F0  02000000 75190000 7a1a0000 16230000
140003800  7a1a0000 ae1a0000 c01a0000 16230000
140003810  7a1a0000 01060200 06320250 09040100
140003820  04220000 36220000 01000000 e71b0000
140003830  711c0000 34230000 711c0000 01020100
140003840  02500000 010d0400 0d340a00 0d520650
140003850  010a0400 0a340600 0a320670 01140800
140003860  14640700 14540600 14340500 14121070
140003870  01000000 00000000 01000000 20390000
140003880  00000000 00000000 583b0000 00300000
140003890  60390000 00000000 00000000 d23b0000
1400038A0  40300000 783a0000 00000000 00000000
1400038B0  ee3d0000 58310000 98390000 00000000
1400038C0  00000000 0e3e0000 78300000 e0390000
1400038D0  00000000 00000000 2e3e0000 c0300000
1400038E0  d0390000 00000000 00000000 503e0000
1400038F0  b0300000 c0390000 00000000 00000000
140003900  703e0000 a0300000 00000000 00000000
140003910  00000000 00000000 00000000 00000000
140003920  b03a0000 00000000 ca3a0000 00000000
140003930  e03a0000 00000000 f63a0000 00000000
140003940  103b0000 00000000 263b0000 00000000
140003950  443b0000 00000000 00000000 00000000
140003960  663b0000 00000000 703b0000 00000000
140003970  883b0000 00000000 9e3b0000 00000000
140003980  b43b0000 00000000 923e0000 00000000
140003990  00000000 00000000 323c0000 00000000
1400039A0  283c0000 00000000 203c0000 00000000
1400039B0  7c3d0000 00000000 00000000 00000000
1400039C0  663d0000 00000000 00000000 00000000
1400039D0  5e3c0000 00000000 00000000 00000000
1400039E0  723c0000 00000000 4e3c0000 00000000
1400039F0  3c3c0000 00000000 d03c0000 00000000
140003A00  dc3c0000 00000000 ea3c0000 00000000
140003A10  f23c0000 00000000 e23d0000 00000000
140003A20  083d0000 00000000 8c3c0000 00000000
140003A30  243d0000 00000000 2e3d0000 00000000
140003A40  383d0000 00000000 ae3c0000 00000000
140003A50  163d0000 00000000 9c3d0000 00000000
140003A60  b83d0000 00000000 d43d0000 00000000
140003A70  00000000 00000000 e43b0000 00000000
140003A80  063c0000 00000000 fa3c0000 00000000
140003A90  fe3b0000 00000000 f63b0000 00000000
140003AA0  8c3d0000 00000000 00000000 00000000
140003AB0  80045175 65727950 6572666f 726d616e
140003AC0  6365436f 756e7465 72004102 47657443
140003AD0  75727265 6e745072 6f636573 73496400
140003AE0  45024765 74437572 72656e74 54687265
140003AF0  61644964 00001903 47657453 79737465
140003B00  6d54696d 65417346 696c6554 696d6500
140003B10  9903496e 69746961 6c697a65 534c6973
140003B20  74486561 6400b705 53657455 6e68616e
140003B30  646c6564 45786365 7074696f 6e46696c
140003B40  74657200 a4024765 744d6f64 756c6548
140003B50  616e646c 65570000 4b45524e 454c3332
140003B60  2e646c6c 00003900 6c6f6e67 6a6d7000
140003B70  08005f5f 435f7370 65636966 69635f68
140003B80  616e646c 65720000 1d005f5f 696e7472
140003B90  696e7369 635f7365 746a6d70 00001b00
140003BA0  5f5f6375 7272656e 745f6578 63657074
140003BB0  696f6e00 1c005f5f 63757272 656e745f
140003BC0  65786365 7074696f 6e5f636f 6e746578
140003BD0  74005643 52554e54 494d4531 34302e64
140003BE0  6c6c0000 00005f5f 61637274 5f696f62
140003BF0  5f66756e 63008300 66726561 64009300
140003C00  70757473 00000300 5f5f7374 64696f5f
140003C10  636f6d6d 6f6e5f76 66707269 6e746600
140003C20  18006672 65650000 19006d61 6c6c6f63
140003C30  00001a00 7265616c 6c6f6300 40005f73
140003C40  65685f66 696c7465 725f6578 65004200
140003C50  5f736574 5f617070 5f747970 65000900
140003C60  5f5f7365 74757365 726d6174 68657272
140003C70  00001800 5f636f6e 66696775 72655f6e
140003C80  6172726f 775f6172 67760000 33005f69
140003C90  6e697469 616c697a 655f6e61 72726f77
140003CA0  5f656e76 69726f6e 6d656e74 00002800
140003CB0  5f676574 5f696e69 7469616c 5f6e6172
140003CC0  726f775f 656e7669 726f6e6d 656e7400
140003CD0  36005f69 6e697474 65726d00 37005f69
140003CE0  6e697474 65726d5f 65005500 65786974
140003CF0  00002300 5f657869 74005400 5f736574
140003D00  5f666d6f 64650000 04005f5f 705f5f5f
140003D10  61726763 00000500 5f5f705f 5f5f6172
140003D20  67760000 16005f63 65786974 00001500
140003D30  5f635f65 78697400 3d005f72 65676973
140003D40  7465725f 74687265 61645f6c 6f63616c
140003D50  5f657865 5f617465 7869745f 63616c6c
140003D60  6261636b 00000800 5f636f6e 66696774
140003D70  68726561 646c6f63 616c6500 16005f73
140003D80  65745f6e 65775f6d 6f646500 01005f5f
140003D90  705f5f63 6f6d6d6f 64650000 34005f69
140003DA0  6e697469 616c697a 655f6f6e 65786974
140003DB0  5f746162 6c650000 3c005f72 65676973
140003DC0  7465725f 6f6e6578 69745f66 756e6374
140003DD0  696f6e00 1e005f63 72745f61 74657869
140003DE0  74006700 7465726d 696e6174 65006170
140003DF0  692d6d73 2d77696e 2d637274 2d737464
140003E00  696f2d6c 312d312d 302e646c 6c006170
140003E10  692d6d73 2d77696e 2d637274 2d686561
140003E20  702d6c31 2d312d30 2e646c6c 00006170
140003E30  692d6d73 2d77696e 2d637274 2d72756e
140003E40  74696d65 2d6c312d 312d302e 646c6c00
140003E50  6170692d 6d732d77 696e2d63 72742d6d
140003E60  6174682d 6c312d31 2d302e64 6c6c0000
140003E70  6170692d 6d732d77 696e2d63 72742d6c
140003E80  6f63616c 652d6c31 2d312d30 2e646c6c
140003E90  00003c00 6d656d63 70790000
~~~

.data
~~~
140004000  ffffffff 01000000 01000000 02000000
140004010  00000800 00000000 00000002 00000000
140004020  ffffffff ffffffff 00000000 00000000
140004030  00000000 00000000 00000000 00000000
140004040  32a2df2d 992b0000 00000000 00000000
140004050  00000000 00000000 00000000 00000000
140004060  00000000 00000000 00000000 00000000
140004070  00000000 00000000 00000000 00000000
140004080  cd5d20d2 66d4ffff 00000000 00000000
140004090  01000000 00000000 00000000 00000000
1400040A0  00000000 00000000 00000000 00000000
1400040B0  00000000 00000000 00000000 00000000
1400040C0  00000000 00000000 00000000 00000000
1400040D0  00000000 00000000 00000000 00000000
1400040E0  00000000 00000000 00000000 00000000
1400040F0  00000000 00000000 00000000 00000000
140004100  00000000 00000000 00000000 00000000
140004110  00000000 00000000 00000000 00000000
140004120  00000000 00000000 00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001725  dec rdx
140001728  sub rdx,rax
14000172B  lea rcx,[rdi+rax]
14000172F  lea rax,[rsp+0000000000000080h]
140001737  lea r9,[rsp+78h]
14000173C  mov qword ptr [rsp+20h],rax
140001741  lea r8,[rsp+70h]
140001746  call 0000000140001000
14000174B  mov ebp,eax
14000174D  test eax,eax
14000174F  jne 0000000140001788
140001751  mov edx,dword ptr [rsp+70h]
140001755  lea rcx,[0000000140003250h]
14000175C  call 00000001400017E0

140001763  mov rcx,rdi
140001766  call qword ptr [0000000140003088h]
14000176C  lea rcx,[0000000140003248h]
140001773  call qword ptr [0000000140003170h]
140001779  mov eax,3
14000177E  add rsp,48h
140001782  pop r12
140001784  pop rdi
140001785  pop rsi
140001786  pop rbx
140001787  ret
140001788  mov r8d,dword ptr [rsp+78h]
14000178D  lea rcx,[0000000140003258h]
140001794  mov rdx,qword ptr [rsp+0000000000000080h]
14000179C  call 00000001400017E0
~~~

---

## CLI contract

# p05_exc — CLI contract

    p05_exc

Read one expression per line from stdin. Expressions use decimal integers,
parentheses and the operators `+ - * / % @`. For each line, print a signed
decimal result or `ERR <name> <offset>` on stdout. Offsets are zero-based
byte positions within the line.

Exit 0 on success. Error codes are 2 for `syntax`, 3 for `div0` or `ERR mem`,
4 for `depth`, 5 for `fault` and 6 for `range`.

Example: the input line `1+2*3` produces `7`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p05_exc
 * variant: B2
 * binary_sha256: 851e6a776c10f18327d55c85ce53cff9adc8ec757748dfef1ecb304bfe689cea
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=344) ----

ulonglong FUN_140001000(longlong param_1,ulonglong param_2,int *param_3,undefined4 *param_4,
                       undefined8 *param_5)

{
  char cVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  undefined1 auStack_178 [32];
  longlong local_158;
  ulonglong local_150;
  ulonglong local_148;
  undefined4 local_140;
  undefined1 local_138 [256];
  undefined8 local_38;
  ulonglong local_30;
  int local_28;
  
  local_148 = 0;
  local_140 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_158 = param_1;
  local_150 = param_2;
  iVar4 = __intrinsic_setjmp(local_138,auStack_178);
  if (iVar4 == 0) {
    uVar5 = FUN_140001510(&local_158);
    uVar5 = uVar5 & 0xffffffff;
    while (iVar4 = (int)uVar5, local_148 < local_150) {
      do {
        if ((*(char *)(local_148 + local_158) != ' ') && (*(char *)(local_148 + local_158) != '\t'))
        break;
        local_148 = local_148 + 1;
      } while (local_148 < local_150);
      if ((local_150 <= local_148) ||
         (cVar1 = *(char *)(local_148 + local_158), (cVar1 - 0x2bU & 0xfd) != 0)) break;
      local_148 = local_148 + 1;
      uVar5 = FUN_140001510(&local_158);
      iVar3 = (int)uVar5;
      if (cVar1 != '+') {
        iVar3 = -(int)uVar5;
      }
      uVar5 = (ulonglong)(uint)(iVar4 + iVar3);
    }
    for (; (local_148 < local_150 &&
           ((*(char *)(local_148 + local_158) == ' ' || (*(char *)(local_148 + local_158) == '\t')))
           ); local_148 = local_148 + 1) {
    }
    if (local_148 != local_150) {
      local_28 = iVar4;
      FUN_1400014e0((longlong)&local_158,"syntax",2,(int)local_148);
      pcVar2 = (code *)swi(3);
      uVar5 = (*pcVar2)();
      return uVar5;
    }
    *param_3 = iVar4;
    *param_4 = 0;
    *param_5 = 0;
    local_30 = 0;
  }
  else {
    *param_4 = (undefined4)local_30;
    *param_5 = local_38;
    local_30 = local_30 >> 0x20;
  }
  return local_30;
}

// ---- 0x140001160 FUN_140001160 (size=138) ----

int FUN_140001160(longlong *param_1)

{
  char cVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  
  uVar4 = FUN_140001510(param_1);
  uVar4 = uVar4 & 0xffffffff;
  while( true ) {
    uVar5 = param_1[2];
    uVar2 = param_1[1];
    iVar6 = (int)uVar4;
    if (uVar2 <= uVar5) {
      return iVar6;
    }
    while ((cVar1 = *(char *)(*param_1 + uVar5), cVar1 == ' ' || (cVar1 == '\t'))) {
      uVar5 = uVar5 + 1;
      param_1[2] = uVar5;
      if (uVar2 <= uVar5) {
        return iVar6;
      }
    }
    if (uVar2 <= uVar5) break;
    cVar1 = *(char *)(uVar5 + *param_1);
    if ((cVar1 - 0x2bU & 0xfd) != 0) {
      return iVar6;
    }
    param_1[2] = uVar5 + 1;
    uVar4 = FUN_140001510(param_1);
    iVar3 = (int)uVar4;
    if (cVar1 != '+') {
      iVar3 = -(int)uVar4;
    }
    uVar4 = (ulonglong)(uint)(iVar6 + iVar3);
  }
  return iVar6;
}

// ---- 0x1400011F0 FUN_1400011f0 (size=751) ----

ulonglong FUN_1400011f0(longlong *param_1)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  code *pcVar4;
  uint uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined4 uVar9;
  byte local_res8 [8];
  
  iVar2 = (int)param_1[3];
  *(int *)(param_1 + 3) = iVar2 + 1;
  uVar7 = param_1[2];
  if (0x18 < iVar2 + 1) {
    *(int *)(param_1 + 3) = iVar2;
    FUN_1400014e0((longlong)param_1,"depth",4,(int)uVar7);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  uVar3 = param_1[1];
  if (uVar7 < uVar3) {
    do {
      cVar1 = *(char *)(*param_1 + uVar7);
      if ((cVar1 != ' ') && (cVar1 != '\t')) {
        if (uVar7 < uVar3) {
          if (cVar1 == '(') {
            param_1[2] = uVar7 + 1;
            uVar5 = FUN_140001160(param_1);
            uVar7 = param_1[2];
            uVar3 = param_1[1];
            if (uVar3 <= uVar7) goto LAB_1400014c6;
            goto LAB_1400013c0;
          }
          if (cVar1 == '+') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_1400011f0(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return uVar7;
          }
          if (cVar1 == '-') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_1400011f0(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return (ulonglong)(uint)-(int)uVar7;
          }
          if (cVar1 != '@') {
            uVar9 = (undefined4)uVar7;
            if (9 < (byte)(cVar1 - 0x30U)) {
              *(int *)(param_1 + 3) = iVar2;
              FUN_1400014e0((longlong)param_1,"syntax",2,uVar9);
              pcVar4 = (code *)swi(3);
              uVar7 = (*pcVar4)();
              return uVar7;
            }
            uVar5 = 0;
            while (cVar1 = *(char *)(uVar7 + *param_1), (byte)(cVar1 - 0x30U) < 10) {
              uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
              if (0xffff < uVar5) {
                *(int *)(param_1 + 3) = iVar2;
                FUN_1400014e0((longlong)param_1,"range",6,uVar9);
                pcVar4 = (code *)swi(3);
                uVar7 = (*pcVar4)();
                return uVar7;
              }
              uVar7 = uVar7 + 1;
              param_1[2] = uVar7;
              if (uVar3 <= uVar7) {
                *(int *)(param_1 + 3) = (int)param_1[3] + -1;
                return (ulonglong)uVar5;
              }
            }
            goto LAB_1400013fb;
          }
          local_res8[0] = 0;
          param_1[2] = uVar7 + 1;
          plVar8 = param_1;
          FUN_140001600(param_1);
          uVar7 = param_1[2];
          uVar9 = (undefined4)uVar7;
          if (((ulonglong)param_1[1] <= uVar7) || (9 < (byte)(*(char *)(uVar7 + *param_1) - 0x30U)))
          {
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            FUN_1400014e0((longlong)plVar8,"syntax",2,uVar9);
            pcVar4 = (code *)swi(3);
            uVar7 = (*pcVar4)();
            return uVar7;
          }
          uVar5 = 0;
          goto LAB_140001302;
        }
        break;
      }
      uVar7 = uVar7 + 1;
      param_1[2] = uVar7;
    } while (uVar7 < uVar3);
  }
  *(int *)(param_1 + 3) = iVar2;
  FUN_1400014e0((longlong)param_1,"syntax",2,(int)uVar7);
  pcVar4 = (code *)swi(3);
  uVar7 = (*pcVar4)();
  return uVar7;
LAB_1400013c0:
  cVar1 = *(char *)(*param_1 + uVar7);
  if ((cVar1 != ' ') && (cVar1 != '\t')) {
    if ((uVar7 < uVar3) && (*(char *)(uVar7 + *param_1) == ')')) {
      param_1[2] = uVar7 + 1;
LAB_1400013fb:
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      return (ulonglong)uVar5;
    }
    goto LAB_1400014c6;
  }
  uVar7 = uVar7 + 1;
  param_1[2] = uVar7;
  if (uVar3 <= uVar7) {
LAB_1400014c6:
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_1400014e0((longlong)param_1,"syntax",2,(int)uVar7);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  goto LAB_1400013c0;
  while( true ) {
    uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
    if (0xffff < uVar5) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_1400014e0((longlong)param_1,"range",6,uVar9);
      pcVar4 = (code *)swi(3);
      uVar7 = (*pcVar4)();
      return uVar7;
    }
    uVar7 = uVar7 + 1;
    param_1[2] = uVar7;
    if ((ulonglong)param_1[1] <= uVar7) break;
LAB_140001302:
    cVar1 = *(char *)(uVar7 + *param_1);
    if (9 < (byte)(cVar1 - 0x30U)) break;
  }
  uVar6 = FUN_140001840(uVar5,local_res8);
  if ((int)uVar6 == 0) {
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_1400014e0((longlong)param_1,"fault",5,uVar9);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + -1;
  return (ulonglong)local_res8[0];
}

// ---- 0x1400014E0 FUN_1400014e0 (size=39) ----

void FUN_1400014e0(longlong param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined8 *)(param_1 + 0x120) = param_2;
  *(undefined4 *)(param_1 + 300) = param_3;
  *(undefined4 *)(param_1 + 0x128) = param_4;
                    /* WARNING: Subroutine does not return */
  longjmp((_JBTYPE *)(param_1 + 0x20),1);
}

// ---- 0x140001510 FUN_140001510 (size=238) ----

ulonglong FUN_140001510(longlong *param_1)

{
  char cVar1;
  byte bVar2;
  code *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  ulonglong uVar7;
  int iVar8;
  
  uVar4 = FUN_1400011f0(param_1);
  do {
    uVar4 = uVar4 & 0xffffffff;
    do {
      while( true ) {
        while( true ) {
          uVar7 = param_1[2];
          uVar5 = param_1[1];
          iVar8 = (int)uVar4;
          if (uVar5 <= uVar7) {
            return uVar4;
          }
          while ((cVar1 = *(char *)(*param_1 + uVar7), cVar1 == ' ' || (cVar1 == '\t'))) {
            uVar7 = uVar7 + 1;
            param_1[2] = uVar7;
            if (uVar5 <= uVar7) {
              return uVar4;
            }
          }
          if (uVar5 <= uVar7) {
            return uVar4;
          }
          bVar2 = *(byte *)(uVar7 + *param_1);
          if (0x2f < bVar2) {
            return uVar4;
          }
          if ((0x842000000000U >> ((longlong)(char)bVar2 & 0x3fU) & 1) == 0) {
            return uVar4;
          }
          param_1[2] = uVar7 + 1;
          uVar5 = FUN_1400011f0(param_1);
          iVar6 = (int)uVar5;
          if (bVar2 != 0x2a) break;
          uVar4 = (ulonglong)(uint)(iVar8 * iVar6);
        }
        if (iVar6 == 0) {
          FUN_1400014e0((longlong)param_1,&DAT_140003240,3,(int)uVar7);
          pcVar3 = (code *)swi(3);
          uVar4 = (*pcVar3)();
          return uVar4;
        }
        if (bVar2 == 0x2f) break;
        if ((iVar8 == -0x80000000) && (iVar6 == -1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = (longlong)iVar8 % (longlong)iVar6 & 0xffffffff;
        }
      }
    } while ((iVar8 == -0x80000000) && (iVar6 == -1));
    uVar4 = (longlong)iVar8 / (longlong)iVar6 & 0xffffffff;
  } while( true );
}

// ---- 0x140001600 FUN_140001600 (size=44) ----

void FUN_140001600(longlong *param_1)

{
  ulonglong uVar1;
  
  uVar1 = param_1[2];
  if (uVar1 < (ulonglong)param_1[1]) {
    do {
      if ((*(char *)(*param_1 + uVar1) != ' ') && (*(char *)(*param_1 + uVar1) != '\t')) {
        return;
      }
      uVar1 = uVar1 + 1;
      param_1[2] = uVar1;
    } while (uVar1 < (ulonglong)param_1[1]);
  }
  return;
}

// ---- 0x140001630 FUN_140001630 (size=8) ----

undefined * FUN_140001630(void)

{
  return &DAT_140004118;
}

// ---- 0x140001640 FUN_140001640 (size=416) ----

size_t FUN_140001640(void)

{
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  size_t sVar4;
  size_t sVar5;
  ulonglong uVar6;
  uint *puVar7;
  uint *puVar8;
  uint local_res8 [2];
  uint local_res10 [2];
  undefined8 local_res18 [2];
  
  sVar5 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    uVar2 = 0;
    sVar4 = uVar2;
    do {
      _Memory_00 = _Memory;
      if (sVar4 == sVar5) {
        sVar5 = sVar5 * 2;
        _Memory_00 = realloc(_Memory,sVar5);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_14000176c;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar1 = fread((void *)((longlong)_Memory_00 + sVar4),1,sVar5 - sVar4,_File);
      sVar4 = sVar4 + sVar1;
      _Memory = _Memory_00;
    } while (sVar1 != 0);
    if (_Memory_00 != (void *)0x0) {
      sVar5 = uVar2;
      sVar1 = uVar2;
      if (sVar4 != 0) {
        do {
          local_res8[0] = 0;
          local_res10[0] = 0;
          local_res18[0] = 0;
          for (uVar3 = uVar2; (uVar3 < sVar4 && (*(char *)((longlong)_Memory_00 + uVar3) != '\n'));
              uVar3 = uVar3 + 1) {
          }
          uVar6 = uVar3 + 1;
          if (sVar4 <= uVar3) {
            uVar6 = uVar3;
          }
          if ((uVar2 < uVar3) && (*(char *)((longlong)_Memory_00 + (uVar3 - 1)) == '\r')) {
            uVar3 = uVar3 - 1;
          }
          puVar8 = local_res10;
          puVar7 = local_res8;
          uVar2 = FUN_140001000((longlong)_Memory_00 + uVar2,uVar3 - uVar2,(int *)puVar7,puVar8,
                                local_res18);
          if ((int)uVar2 == 0) {
            FUN_1400017e0(&DAT_140003250,(ulonglong)local_res8[0],puVar7,puVar8);
          }
          else {
            FUN_1400017e0("ERR %s %ld\n",local_res18[0],(ulonglong)local_res10[0],puVar8);
            if ((int)sVar5 == 0) {
              sVar5 = 1;
              sVar1 = uVar2 & 0xffffffff;
            }
          }
          uVar2 = uVar6;
        } while (uVar6 < sVar4);
      }
      free(_Memory_00);
      return sVar1;
    }
  }
LAB_14000176c:
  puts("ERR mem");
  return 3;
}

// ---- 0x1400017E0 FUN_1400017e0 (size=85) ----

void FUN_1400017e0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001630();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001840 FUN_140001840 (size=37) ----

undefined8 FUN_140001840(uint param_1,byte *param_2)

{
  if (param_1 < 0x40) {
    *param_2 = (char)param_1 * -0x1b + 0xbU & 0x3f;
  }
  else {
    *param_2 = bRam0000000000000000;
  }
  return 1;
}

// ---- 0x140001868 FUN_140001868 (size=182) ----

void FUN_140001868(void)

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
  uVar5 = FUN_140001dd8();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140001dcc();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140001f08();
    atexit(FUN_140001f44);
    uVar7 = FUN_140001dd0();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140001de0();
      bVar2 = FUN_140001e1c();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140001dcc);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140001dcc();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140001df0();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140001dcc();
      uVar5 = thunk_FUN_140001dcc();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140001e38(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001920 FUN_140001920 (size=16) ----

undefined8 FUN_140001920(void)

{
  FUN_140001e00();
  return 0;
}

// ---- 0x140001930 FUN_140001930 (size=25) ----

void FUN_140001930(void)

{
  ulonglong uVar1;
  
  FUN_140001e9c();
  uVar1 = FUN_140001dcc();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x14000194C FUN_14000194c (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_14000194c(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  size_t sVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140001b18(1);
  if ((char)uVar4 == '\0') {
    FUN_140001e38(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_1400040a0 != 1) {
      if (DAT_1400040a0 == 0) {
        DAT_1400040a0 = 1;
        iVar3 = _initterm_e(&DAT_1400031e0,&DAT_1400031f8);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031c8,&DAT_1400031d8);
        DAT_1400040a0 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_140001e28();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001be0((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_140001e30();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001be0((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      sVar8 = FUN_140001640();
      iVar3 = (int)sVar8;
      bVar2 = FUN_140001e48();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return sVar8 & 0xffffffff;
      }
      goto LAB_140001ab8;
    }
  }
  FUN_140001e38(7);
LAB_140001ab8:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001AC8 entry (size=18) ----

void entry(void)

{
  FUN_140001d1c();
  FUN_14000194c();
  return;
}

// ---- 0x140001ADC __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001b0a:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400040a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400040a8;
        pvVar1 = DAT_1400040a8;
      }
      DAT_1400040a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001b0a;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001B18 FUN_140001b18 (size=58) ----

longlong FUN_140001b18(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400040b0 = 1;
  }
  FUN_140001f80();
  cVar1 = FUN_140001df0();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140001df0();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140001df0();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001B54 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400040b1 == '\0') {
    if (1 < param_1) {
      FUN_140001e38(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400040b8 = 0xffffffffffffffff;
      uRam00000001400040c0 = 0xffffffffffffffff;
      _DAT_1400040c8 = 0xffffffffffffffff;
      _DAT_1400040d0 = 0xffffffffffffffff;
      uRam00000001400040d8 = 0xffffffffffffffff;
      _DAT_1400040e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400040b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400040d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400040b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140001BE0 FUN_140001be0 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001c6d) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140001be0(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000208; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002d0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001c56;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001c56:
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

// ---- 0x140001C78 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400040a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140001C9C __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400040b0 == '\0') || (param_2 == '\0')) {
    FUN_140001df0();
    FUN_140001df0();
  }
  return 1;
}

// ---- 0x140001CC8 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400040b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400040b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140001D04 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140001D1C FUN_140001d1c (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001d1c(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140004040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140004040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140004040 == 0x2b992ddfa232) {
      DAT_140004040 = 0x2b992ddfa233;
    }
  }
  _DAT_140004080 = ~DAT_140004040;
  return;
}

// ---- 0x140001DCC FUN_140001dcc (size=3) ----

undefined8 FUN_140001dcc(void)

{
  return 0;
}

// ---- 0x140001DD0 FUN_140001dd0 (size=6) ----

undefined8 FUN_140001dd0(void)

{
  return 1;
}

// ---- 0x140001DD8 FUN_140001dd8 (size=6) ----

undefined8 FUN_140001dd8(void)

{
  return 0x4000;
}

// ---- 0x140001DE0 FUN_140001de0 (size=14) ----

void FUN_140001de0(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001de7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040f0);
  return;
}

// ---- 0x140001DF0 FUN_140001df0 (size=3) ----

undefined1 FUN_140001df0(void)

{
  return 1;
}

// ---- 0x140001DF4 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001DF8 FUN_140001df8 (size=8) ----

undefined * FUN_140001df8(void)

{
  return &DAT_140004100;
}

// ---- 0x140001E00 FUN_140001e00 (size=27) ----

void FUN_140001e00(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001630();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140001df8();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140001E1C FUN_140001e1c (size=12) ----

bool FUN_140001e1c(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x140001E28 FUN_140001e28 (size=8) ----

undefined * FUN_140001e28(void)

{
  return &DAT_140004128;
}

// ---- 0x140001E30 FUN_140001e30 (size=8) ----

undefined * FUN_140001e30(void)

{
  return &DAT_140004120;
}

// ---- 0x140001E38 FUN_140001e38 (size=5) ----

void FUN_140001e38(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140001E48 FUN_140001e48 (size=82) ----

bool FUN_140001e48(void)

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

// ---- 0x140001E9C FUN_140001e9c (size=14) ----

void FUN_140001e9c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001ea3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140001eac);
  return;
}

// ---- 0x140001EAC FUN_140001eac (size=90) ----

undefined8 FUN_140001eac(undefined8 *param_1)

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

// ---- 0x140001F08 FUN_140001f08 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001f08(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400036d8; puVar1 < &DAT_1400036d8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001F44 FUN_140001f44 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001f44(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400036e8; puVar1 < &DAT_1400036e8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001F80 FUN_140001f80 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x00014000206b) */
/* WARNING: Removing unreachable block (ram,0x00014000205b) */
/* WARNING: Removing unreachable block (ram,0x000140002036) */
/* WARNING: Removing unreachable block (ram,0x000140001fba) */
/* WARNING: Removing unreachable block (ram,0x000140001f98) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001f80(void)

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
    _DAT_140004010 = 0x8000;
    _DAT_140004018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_14000410c = DAT_14000410c | 1;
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
      DAT_14000410c = DAT_14000410c | 2;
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
  _DAT_140004008 = 1;
  DAT_14000400c = 2;
  uVar7 = DAT_140004020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140004008 = 2;
    DAT_14000400c = 6;
    uVar7 = DAT_140004020 & 0xffffffffffffffee;
  }
  DAT_140004020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140004008 = 3;
      uVar5 = DAT_14000400c | 8;
      uVar7 = DAT_140004020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140004008 = 5;
        uVar5 = DAT_14000400c | 0x28;
        uVar7 = DAT_140004020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000400c = DAT_14000400c | 0x68;
          _DAT_140004008 = 6;
          uVar5 = DAT_14000400c;
          uVar7 = DAT_140004020 & 0xffffffffffffffd9;
        }
      }
      DAT_140004020 = uVar7;
      DAT_14000400c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140004020 = DAT_140004020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140004110 = uVar8 & 0x400ff;
        DAT_140004020 = DAT_140004020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140004110) {
          DAT_140004020 = DAT_140004020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140004020 = DAT_140004020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x14000221C __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x1400022F0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400022f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002316 FUN_140002316 (size=29) ----

void FUN_140002316(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002334 FUN_140002334 (size=23) ----

bool FUN_140002334(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
