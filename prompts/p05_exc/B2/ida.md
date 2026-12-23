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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=344) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, _DWORD *a3, _DWORD *a4, _QWORD *a5)
{
  int v6; // edi
  unsigned __int64 v7; // r9
  char v8; // cl
  char v9; // bl
  int v10; // eax
  int v11; // ecx
  int v12; // ecx
  bool v13; // zf
  char v14; // al
  __int64 v15; // [rsp+0h] [rbp-100h] BYREF
  __int64 v16; // [rsp+20h] [rbp-E0h] BYREF
  unsigned __int64 v17; // [rsp+28h] [rbp-D8h]
  unsigned __int64 v18; // [rsp+30h] [rbp-D0h]
  int v19; // [rsp+38h] [rbp-C8h]
  _BYTE v20[256]; // [rsp+40h] [rbp-C0h] BYREF
  __int64 v21; // [rsp+140h] [rbp+40h]
  __int64 v22; // [rsp+148h] [rbp+48h]
  int v23; // [rsp+150h] [rbp+50h]

  v16 = a1;
  v17 = a2;
  v18 = 0;
  v19 = 0;
  v21 = 0;
  v22 = 0;
  v23 = 0;
  if ( (unsigned int)_intrinsic_setjmp(v20, &v15) != 0 )
  {
    *a4 = v22;
    *a5 = v21;
    return HIDWORD(v22);
  }
  else
  {
    v6 = sub_140001510(&v16);
    while ( 1 )
    {
      v7 = v18;
      if ( v18 >= v17 )
        break;
      do
      {
        v8 = *(_BYTE *)(v7 + v16);
        if ( v8 != 32 && v8 != 9 )
          break;
        v18 = ++v7;
      }
      while ( v7 < v17 );
      if ( v7 >= v17 )
        break;
      v9 = *(_BYTE *)(v7 + v16);
      if ( ((v9 - 43) & 0xFD) != 0 )
        break;
      v18 = v7 + 1;
      v10 = sub_140001510(&v16);
      v11 = v6;
      v6 += v10;
      v12 = v11 - v10;
      if ( v9 != 43 )
        v6 = v12;
    }
    v23 = v6;
    v13 = v7 == v17;
    if ( v7 < v17 )
    {
      do
      {
        v14 = *(_BYTE *)(v7 + v16);
        if ( v14 != 32 && v14 != 9 )
          break;
        v18 = ++v7;
      }
      while ( v7 < v17 );
      v13 = v7 == v17;
    }
    if ( !v13 )
      sub_1400014E0(&v16, "syntax", 2);
    *a3 = v6;
    *a4 = 0;
    *a5 = 0;
    return 0;
  }
}

// ---- 0x140001160 sub_140001160 (size=138) ----
__int64 __fastcall sub_140001160(__int64 *a1)
{
  unsigned int v2; // esi
  unsigned __int64 v3; // rdx
  unsigned __int64 v4; // rcx
  __int64 v5; // r8
  char v6; // al
  char v8; // di
  int v9; // eax
  unsigned int v10; // ecx
  unsigned int v11; // ecx

  v2 = sub_140001510(a1);
  while ( 1 )
  {
    v3 = a1[2];
    v4 = a1[1];
    if ( v3 >= v4 )
      break;
    v5 = *a1;
    while ( 1 )
    {
      v6 = *(_BYTE *)(v5 + v3);
      if ( v6 != 32 && v6 != 9 )
        break;
      a1[2] = ++v3;
      if ( v3 >= v4 )
        return v2;
    }
    if ( v3 >= v4 )
      break;
    v8 = *(_BYTE *)(v3 + v5);
    if ( ((v8 - 43) & 0xFD) != 0 )
      break;
    a1[2] = v3 + 1;
    v9 = sub_140001510(a1);
    v10 = v2;
    v2 += v9;
    v11 = v10 - v9;
    if ( v8 != 43 )
      v2 = v11;
  }
  return v2;
}

// ---- 0x1400011F0 sub_1400011F0 (size=751) ----
__int64 __fastcall sub_1400011F0(__int64 a1)
{
  int v1; // edi
  unsigned __int64 v3; // rcx
  unsigned __int64 v4; // r10
  __int64 v5; // rdx
  char v6; // al
  unsigned __int64 v7; // r9
  __int64 v8; // r11
  unsigned int v9; // ecx
  unsigned __int64 v10; // rdx
  __int64 result; // rax
  __int64 v12; // rcx
  unsigned __int64 v13; // rdi
  unsigned __int64 v14; // r10
  __int64 v15; // r9
  __int64 v16; // rcx
  unsigned __int64 v17; // rdx
  unsigned int v18; // ecx
  int v19; // eax
  unsigned int v20; // eax
  unsigned __int64 v21; // r9
  unsigned __int64 v22; // rdx
  __int64 v23; // r8
  char v24; // al
  unsigned __int8 v25; // [rsp+30h] [rbp+8h] BYREF

  v1 = *(_DWORD *)(a1 + 24);
  *(_DWORD *)(a1 + 24) = v1 + 1;
  v3 = *(_QWORD *)(a1 + 16);
  if ( v1 + 1 > 24 )
  {
    *(_DWORD *)(a1 + 24) = v1;
    sub_1400014E0(a1, "depth", 4);
  }
  v4 = *(_QWORD *)(a1 + 8);
  if ( v3 >= v4 )
    goto LABEL_39;
  v5 = *(_QWORD *)a1;
  while ( 1 )
  {
    v6 = *(_BYTE *)(v5 + v3);
    if ( v6 != 32 )
    {
      v7 = v3;
      if ( v6 != 9 )
        break;
    }
    *(_QWORD *)(a1 + 16) = ++v3;
    if ( v3 >= v4 )
      goto LABEL_39;
  }
  if ( v3 >= v4 )
  {
LABEL_39:
    *(_DWORD *)(a1 + 24) = v1;
    sub_1400014E0(a1, "syntax", 2);
  }
  v8 = v5;
  switch ( v6 )
  {
    case '(':
      *(_QWORD *)(a1 + 16) = v3 + 1;
      v20 = sub_140001160((__int64 *)a1);
      v21 = *(_QWORD *)(a1 + 16);
      v9 = v20;
      v22 = *(_QWORD *)(a1 + 8);
      if ( v21 >= v22 )
        goto LABEL_46;
      v23 = *(_QWORD *)a1;
      while ( 1 )
      {
        v24 = *(_BYTE *)(v23 + v21);
        if ( v24 != 32 && v24 != 9 )
          break;
        *(_QWORD *)(a1 + 16) = ++v21;
        if ( v21 >= v22 )
          goto LABEL_46;
      }
      if ( v21 >= v22 || *(_BYTE *)(v21 + v23) != 41 )
      {
LABEL_46:
        --*(_DWORD *)(a1 + 24);
        sub_1400014E0(a1, "syntax", 2);
      }
      *(_QWORD *)(a1 + 16) = v21 + 1;
      goto LABEL_38;
    case '+':
      *(_QWORD *)(a1 + 16) = v3 + 1;
      result = sub_1400011F0(a1);
      --*(_DWORD *)(a1 + 24);
      return result;
    case '-':
      *(_QWORD *)(a1 + 16) = v3 + 1;
      v19 = sub_1400011F0(a1);
      --*(_DWORD *)(a1 + 24);
      return (unsigned int)-v19;
    default:
      break;
  }
  if ( v6 != 64 )
  {
    if ( (unsigned __int8)(v6 - 48) > 9u )
    {
      *(_DWORD *)(a1 + 24) = v1;
      sub_1400014E0(a1, "syntax", 2);
    }
    v9 = 0;
    v10 = v7;
    while ( (unsigned __int8)(*(_BYTE *)(v10 + v8) - 48) <= 9u )
    {
      v9 = *(char *)(v10 + v8) + 2 * (5 * v9 - 24);
      if ( v9 > 0xFFFF )
      {
        *(_DWORD *)(a1 + 24) = v1;
        sub_1400014E0(a1, "range", 6);
      }
      *(_QWORD *)(a1 + 16) = ++v10;
      if ( v10 >= v4 )
      {
        --*(_DWORD *)(a1 + 24);
        return v9;
      }
    }
LABEL_38:
    --*(_DWORD *)(a1 + 24);
    return v9;
  }
  v25 = 0;
  *(_QWORD *)(a1 + 16) = v3 + 1;
  sub_140001600(a1);
  v13 = *(_QWORD *)(a1 + 16);
  v14 = *(_QWORD *)(a1 + 8);
  if ( v13 >= v14 || (v15 = *(_QWORD *)a1, (unsigned __int8)(*(_BYTE *)(v13 + *(_QWORD *)a1) - 48) > 9u) )
  {
    --*(_DWORD *)(a1 + 24);
    sub_1400014E0(v12, "syntax", 2);
  }
  v16 = 0;
  v17 = *(_QWORD *)(a1 + 16);
  do
  {
    if ( (unsigned __int8)(*(_BYTE *)(v17 + v15) - 48) > 9u )
      break;
    v16 = (unsigned int)(*(char *)(v17 + v15) + 2 * (5 * v16 - 24));
    if ( (unsigned int)v16 > 0xFFFF )
    {
      --*(_DWORD *)(a1 + 24);
      sub_1400014E0(a1, "range", 6);
    }
    *(_QWORD *)(a1 + 16) = ++v17;
  }
  while ( v17 < v14 );
  if ( (unsigned int)sub_140001840(v16, &v25) == 0 )
  {
    --*(_DWORD *)(a1 + 24);
    sub_1400014E0(a1, "fault", 5);
  }
  v18 = v25;
  --*(_DWORD *)(a1 + 24);
  return v18;
}

// ---- 0x1400014E0 sub_1400014E0 (size=40) ----
void __fastcall __noreturn sub_1400014E0(__int64 a1, __int64 a2, int a3, int a4)
{
  *(_QWORD *)(a1 + 288) = a2;
  *(_DWORD *)(a1 + 300) = a3;
  *(_DWORD *)(a1 + 296) = a4;
  longjmp((_JBTYPE *)(a1 + 32), 1);
}

// ---- 0x140001510 sub_140001510 (size=238) ----
__int64 __fastcall sub_140001510(__int64 *a1)
{
  unsigned int v2; // eax
  __int64 v3; // r14
  unsigned int v4; // edi
  unsigned __int64 v5; // rbx
  unsigned __int64 v6; // rcx
  __int64 v7; // rdx
  char v8; // al
  unsigned __int8 v10; // bp
  int v11; // ecx

  v2 = sub_1400011F0((__int64)a1);
  v3 = 0x842000000000LL;
LABEL_2:
  v4 = v2;
  while ( 1 )
  {
    v5 = a1[2];
    v6 = a1[1];
    if ( v5 >= v6 )
      return v4;
    v7 = *a1;
    while ( 1 )
    {
      v8 = *(_BYTE *)(v7 + v5);
      if ( v8 != 32 && v8 != 9 )
        break;
      a1[2] = ++v5;
      if ( v5 >= v6 )
        return v4;
    }
    if ( v5 >= v6 )
      return v4;
    v10 = *(_BYTE *)(v5 + v7);
    if ( v10 > 0x2Fu || !_bittest64(&v3, v10) )
      return v4;
    a1[2] = v5 + 1;
    v11 = sub_1400011F0((__int64)a1);
    if ( v10 == 42 )
    {
      v4 *= v11;
    }
    else
    {
      if ( v11 == 0 )
        sub_1400014E0((__int64)a1, (__int64)"div0", 3, v5);
      if ( v10 == 47 )
      {
        if ( v4 != 0x80000000 || v11 != -1 )
        {
          v2 = (int)v4 / v11;
          goto LABEL_2;
        }
      }
      else if ( v4 == 0x80000000 && v11 == -1 )
      {
        v4 = 0;
      }
      else
      {
        v4 = (int)v4 % v11;
      }
    }
  }
}

// ---- 0x140001600 sub_140001600 (size=44) ----
unsigned __int64 __fastcall sub_140001600(__int64 *a1)
{
  unsigned __int64 result; // rax
  unsigned __int64 v2; // r8
  __int64 v3; // r9
  char v4; // dl

  result = a1[2];
  v2 = a1[1];
  if ( result < v2 )
  {
    v3 = *a1;
    do
    {
      v4 = *(_BYTE *)(v3 + result);
      if ( v4 != 32 && v4 != 9 )
        break;
      a1[2] = ++result;
    }
    while ( result < v2 );
  }
  return result;
}

// ---- 0x140001640 main (size=416) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rsi
  char *v4; // rdi
  unsigned __int64 v5; // rbx
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // rdx
  int v10; // r15d
  int v11; // r14d
  unsigned __int64 v12; // rax
  unsigned __int64 v13; // rsi
  int v14; // ebp
  int v16; // [rsp+70h] [rbp+8h] BYREF
  int v17; // [rsp+78h] [rbp+10h] BYREF
  __int64 i; // [rsp+80h] [rbp+18h] BYREF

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
          goto LABEL_20;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    if ( v4 == nullptr )
      goto LABEL_20;
    v9 = 0;
    v10 = 0;
    v11 = 0;
    if ( v5 != 0 )
    {
      do
      {
        v16 = 0;
        v12 = v9;
        v17 = 0;
        for ( i = 0; v9 < v5; ++v9 )
        {
          if ( v4[v9] == 10 )
            break;
        }
        v13 = v9 + 1;
        if ( v9 >= v5 )
          v13 = v9;
        if ( v9 > v12 && v4[v9 - 1] == 13 )
          --v9;
        v14 = sub_140001000((__int64)&v4[v12], v9 - v12, &v16, &v17, &i);
        if ( v14 != 0 )
        {
          sub_1400017E0("ERR %s %ld\n");
          if ( v11 == 0 )
          {
            v11 = 1;
            v10 = v14;
          }
        }
        else
        {
          sub_1400017E0("%ld\n");
        }
        v9 = v13;
      }
      while ( v13 < v5 );
    }
    free(v4);
    return v10;
  }
  else
  {
LABEL_20:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x1400017E0 sub_1400017E0 (size=85) ----
int sub_1400017E0(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001840 sub_140001840 (size=40) ----
__int64 __fastcall sub_140001840(unsigned int a1, _BYTE *a2)
{
  if ( a1 >= 0x40 )
    *a2 = MEMORY[0];
  else
    *a2 = (11 - 27 * a1) & 0x3F;
  return 1;
}

// ---- 0x140001DF4 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140001E3C nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400022F0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002310 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
