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
- Variant: `B3`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p01_wire / B3

## File
- binary: `p01_wire.exe`
- sha256: `9cd5a560a56335f5bf17205376a2054a990baf36ab7aeace0ee2f856be17edfc`
- size: 12288 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1CB8 (VA 0x140001CB8)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x153C | 0x1600 | 6.039 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xECA | 0x1000 | 3.960 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x138 | 0x200 | 2.436 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x2C | 0x200 | 0.658 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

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
- Security cookie (/GS): present (VA 0x140004040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

125 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003030 | .rdata | ascii | `<;` |
| 0x140003040 | .rdata | ascii | `^;` |
| 0x140003048 | .rdata | ascii | `v;` |
| 0x140003088 | .rdata | ascii | `><` |
| 0x140003090 | .rdata | ascii | `.<` |
| 0x1400030A0 | .rdata | ascii | `r=` |
| 0x1400030B0 | .rdata | ascii | `j<` |
| 0x1400030C0 | .rdata | ascii | `H<` |
| 0x1400030C8 | .rdata | ascii | `Z<` |
| 0x140003118 | .rdata | ascii | `"=` |
| 0x140003120 | .rdata | ascii | `0=` |
| 0x140003128 | .rdata | ascii | `:=` |
| 0x140003130 | .rdata | ascii | `D=` |
| 0x140003148 | .rdata | ascii | `~<` |
| 0x140003158 | .rdata | ascii | `$<` |
| 0x140003190 | .rdata | ascii | `6<` |
| 0x140003250 | .rdata | ascii | `ERR mem` |
| 0x140003258 | .rdata | ascii | `ERR line %lu` |
| 0x140003268 | .rdata | ascii | `ERR hdr` |
| 0x140003270 | .rdata | ascii | `ERR type` |
| 0x140003280 | .rdata | ascii | `ERR trunc` |
| 0x140003290 | .rdata | ascii | `ERR crc` |
| 0x140003298 | .rdata | ascii | `ERR len` |
| 0x1400032A0 | .rdata | ascii | `type=%u flags=%u len=%zu data=` |
| 0x1400032C0 | .rdata | ascii | `%02x` |
| 0x1400032C8 | .rdata | ascii | `enc` |
| 0x1400032CC | .rdata | ascii | `dec` |
| 0x1400032D0 | .rdata | ascii | `ERR usage` |
| 0x140003338 | .rdata | ascii | `@@` |
| 0x1400034AC | .rdata | ascii | `:#` |
| 0x1400037AF | .rdata | ascii | `p $` |
| 0x1400037E8 | .rdata | ascii | ` $` |
| 0x1400037F8 | .rdata | ascii | `$%` |
| 0x140003850 | .rdata | ascii | `P;` |
| 0x140003858 | .rdata | ascii | `89` |
| 0x140003868 | .rdata | ascii | `@0` |
| 0x14000386C | .rdata | ascii | `P:` |
| 0x14000387C | .rdata | ascii | `X1` |
| 0x140003880 | .rdata | ascii | `p9` |
| 0x140003890 | .rdata | ascii | `x0` |
| 0x140003894 | .rdata | ascii | `\`9` |
| 0x1400038A0 | .rdata | ascii | `:>` |
| 0x1400038A4 | .rdata | ascii | `h0` |
| 0x1400038B4 | .rdata | ascii | `\\>` |
| 0x1400038C8 | .rdata | ascii | `~>` |
| 0x140003928 | .rdata | ascii | `<;` |
| 0x140003938 | .rdata | ascii | `^;` |
| 0x140003940 | .rdata | ascii | `v;` |
| 0x140003980 | .rdata | ascii | `><` |
| 0x140003988 | .rdata | ascii | `.<` |
| 0x140003998 | .rdata | ascii | `r=` |
| 0x1400039A8 | .rdata | ascii | `j<` |
| 0x1400039B8 | .rdata | ascii | `H<` |
| 0x1400039C0 | .rdata | ascii | `Z<` |
| 0x140003A10 | .rdata | ascii | `"=` |
| 0x140003A18 | .rdata | ascii | `0=` |
| 0x140003A20 | .rdata | ascii | `:=` |
| 0x140003A28 | .rdata | ascii | `D=` |
| 0x140003A40 | .rdata | ascii | `~<` |
| 0x140003A50 | .rdata | ascii | `$<` |
| 0x140003A88 | .rdata | ascii | `6<` |
| 0x140003AAA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003AC4 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003ADA | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003AF0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003B0A | .rdata | ascii | `InitializeSListHead` |
| 0x140003B20 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003B3E | .rdata | ascii | `GetModuleHandleW` |
| 0x140003B50 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003B60 | .rdata | ascii | `__C_specific_handler` |
| 0x140003B78 | .rdata | ascii | `__current_exception` |
| 0x140003B8E | .rdata | ascii | `__current_exception_context` |
| 0x140003BAA | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003BBE | .rdata | ascii | `__acrt_iob_func` |
| 0x140003BD0 | .rdata | ascii | `realloc` |
| 0x140003BD6 | .rdata | utf16 | `cd` |
| 0x140003BDA | .rdata | ascii | `strtoul` |
| 0x140003BE4 | .rdata | ascii | `puts` |
| 0x140003BEC | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003C02 | .rdata | utf16 | `fW` |
| 0x140003C06 | .rdata | ascii | `_setmode` |
| 0x140003C12 | .rdata | ascii | `_fileno` |
| 0x140003C1C | .rdata | ascii | `putchar` |
| 0x140003C26 | .rdata | ascii | `fwrite` |
| 0x140003C30 | .rdata | ascii | `free` |
| 0x140003C38 | .rdata | ascii | `fread` |
| 0x140003C40 | .rdata | ascii | `malloc` |
| 0x140003C4A | .rdata | ascii | `_seh_filter_exe` |
| 0x140003C58 | .rdata | utf16 | `eB` |
| 0x140003C5C | .rdata | ascii | `_set_app_type` |
| 0x140003C6C | .rdata | ascii | `__setusermatherr` |
| 0x140003C80 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003C9A | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003CBC | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003CDA | .rdata | utf16 | `t6` |
| 0x140003CDE | .rdata | ascii | `_initterm` |
| 0x140003CE6 | .rdata | utf16 | `m7` |
| 0x140003CEA | .rdata | ascii | `_initterm_e` |
| 0x140003CF4 | .rdata | utf16 | `eU` |
| 0x140003CF8 | .rdata | ascii | `exit` |
| 0x140003D00 | .rdata | ascii | `_exit` |
| 0x140003D04 | .rdata | utf16 | `tT` |
| 0x140003D08 | .rdata | ascii | `_set_fmode` |
| 0x140003D16 | .rdata | ascii | `__p___argc` |
| 0x140003D24 | .rdata | ascii | `__p___argv` |
| 0x140003D32 | .rdata | ascii | `_cexit` |
| 0x140003D3C | .rdata | ascii | `_c_exit` |
| 0x140003D42 | .rdata | utf16 | `t=` |
| 0x140003D46 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003D74 | .rdata | ascii | `_configthreadlocale` |
| 0x140003D8A | .rdata | ascii | `_set_new_mode` |
| 0x140003D9A | .rdata | ascii | `__p__commode` |
| 0x140003DAA | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003DC6 | .rdata | ascii | `_register_onexit_function` |
| 0x140003DE2 | .rdata | ascii | `_crt_atexit` |
| 0x140003DEC | .rdata | utf16 | `tg` |
| 0x140003DF0 | .rdata | ascii | `terminate` |
| 0x140003DFA | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003E1A | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003E3A | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003E5C | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003E7E | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003E9E | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003EC2 | .rdata | ascii | `memcpy` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  a83a0000 00000000 c23a0000 00000000
140003010  d83a0000 00000000 ee3a0000 00000000
140003020  083b0000 00000000 1e3b0000 00000000
140003030  3c3b0000 00000000 00000000 00000000
140003040  5e3b0000 00000000 763b0000 00000000
140003050  8c3b0000 00000000 c03e0000 00000000
140003060  00000000 00000000 d83b0000 00000000
140003070  00000000 00000000 ce3b0000 00000000
140003080  883d0000 00000000 3e3c0000 00000000
140003090  2e3c0000 00000000 00000000 00000000
1400030A0  723d0000 00000000 00000000 00000000
1400030B0  6a3c0000 00000000 00000000 00000000
1400030C0  483c0000 00000000 5a3c0000 00000000
1400030D0  ee3d0000 00000000 983c0000 00000000
1400030E0  ba3c0000 00000000 e03d0000 00000000
1400030F0  e83c0000 00000000 f63c0000 00000000
140003100  fe3c0000 00000000 c43d0000 00000000
140003110  143d0000 00000000 223d0000 00000000
140003120  303d0000 00000000 3a3d0000 00000000
140003130  443d0000 00000000 dc3c0000 00000000
140003140  a83d0000 00000000 7e3c0000 00000000
140003150  00000000 00000000 243c0000 00000000
140003160  1a3c0000 00000000 063d0000 00000000
140003170  043c0000 00000000 ea3b0000 00000000
140003180  e23b0000 00000000 103c0000 00000000
140003190  363c0000 00000000 983d0000 00000000
1400031A0  bc3b0000 00000000 00000000 00000000
1400031B0  e41f0040 01000000 e41f0040 01000000
1400031C0  e0240040 01000000 00250040 01000000
1400031D0  00250040 01000000 00000000 00000000
1400031E0  bc240040 01000000 00000000 00000000
1400031F0  201b0040 01000000 00000000 00000000
140003200  00000000 00000000 581a0040 01000000
140003210  101b0040 01000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  ffffffff ffffffff ffffffff ffffffff
140003250  45525220 6d656d00 45525220 6c696e65
140003260  20256c75 0a000000 45525220 68647200
140003270  45525220 74797065 00000000 00000000
140003280  45525220 7472756e 63000000 00000000
140003290  45525220 63726300 45525220 6c656e00
1400032A0  74797065 3d257520 666c6167 733d2575
1400032B0  206c656e 3d257a75 20646174 613d0000
1400032C0  25303278 00000000 656e6300 64656300
1400032D0  45525220 75736167 65000000 00000000
1400032E0  40010000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 00000000 00000000
140003310  00000000 00000000 00000000 00000000
140003320  00000000 00000000 00000000 00000000
140003330  00000000 00000000 40400040 01000000
140003340  00000000 00000000 00000000 00000000
140003350  b0310040 01000000 c0310040 01000000
140003360  00000000 00000000 00000000 00000000
140003370  00010000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  80340040 01000000 00000000 00000000
1400033F0  00000000 00000000 b8310040 01000000
140003400  c8310040 01000000 d0310040 01000000
140003410  d8310040 01000000 e0310040 01000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  18000000 03800380 98340000 20000000
140003490  b8340000 10000000 d91c0000 ef1c0000
1400034A0  7f1e0000 c9220000 d8220000 3a230000
1400034B0  8a230000 df230000 00100000 20140000
1400034C0  06250000 36000000 00000000 00000000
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
140003760  00000000 00000000 011b0400 1b521770
140003770  16601530 01170b00 17341d00 17011400
140003780  10f00ee0 0cd00ac0 08700760 06500000
140003790  01060200 06320230 01040100 04420000
1400037A0  090f0600 0f640900 0f340800 0f520b70
1400037B0  20240000 02000000 651b0000 6a1c0000
1400037C0  06250000 6a1c0000 9e1c0000 b01c0000
1400037D0  06250000 6a1c0000 01060200 06320250
1400037E0  09040100 04220000 20240000 01000000
1400037F0  d71d0000 611e0000 24250000 611e0000
140003800  01020100 02500000 010d0400 0d340a00
140003810  0d520650 010a0400 0a340600 0a320670
140003820  01140800 14640700 14540600 14340500
140003830  14121070 00000000 01000000 00000000
140003840  01000000 f8380000 00000000 00000000
140003850  503b0000 00300000 38390000 00000000
140003860  00000000 aa3b0000 40300000 503a0000
140003870  00000000 00000000 fa3d0000 58310000
140003880  70390000 00000000 00000000 1a3e0000
140003890  78300000 60390000 00000000 00000000
1400038A0  3a3e0000 68300000 b8390000 00000000
1400038B0  00000000 5c3e0000 c0300000 a8390000
1400038C0  00000000 00000000 7e3e0000 b0300000
1400038D0  98390000 00000000 00000000 9e3e0000
1400038E0  a0300000 00000000 00000000 00000000
1400038F0  00000000 00000000 a83a0000 00000000
140003900  c23a0000 00000000 d83a0000 00000000
140003910  ee3a0000 00000000 083b0000 00000000
140003920  1e3b0000 00000000 3c3b0000 00000000
140003930  00000000 00000000 5e3b0000 00000000
140003940  763b0000 00000000 8c3b0000 00000000
140003950  c03e0000 00000000 00000000 00000000
140003960  d83b0000 00000000 00000000 00000000
140003970  ce3b0000 00000000 883d0000 00000000
140003980  3e3c0000 00000000 2e3c0000 00000000
140003990  00000000 00000000 723d0000 00000000
1400039A0  00000000 00000000 6a3c0000 00000000
1400039B0  00000000 00000000 483c0000 00000000
1400039C0  5a3c0000 00000000 ee3d0000 00000000
1400039D0  983c0000 00000000 ba3c0000 00000000
1400039E0  e03d0000 00000000 e83c0000 00000000
1400039F0  f63c0000 00000000 fe3c0000 00000000
140003A00  c43d0000 00000000 143d0000 00000000
140003A10  223d0000 00000000 303d0000 00000000
140003A20  3a3d0000 00000000 443d0000 00000000
140003A30  dc3c0000 00000000 a83d0000 00000000
140003A40  7e3c0000 00000000 00000000 00000000
140003A50  243c0000 00000000 1a3c0000 00000000
140003A60  063d0000 00000000 043c0000 00000000
140003A70  ea3b0000 00000000 e23b0000 00000000
140003A80  103c0000 00000000 363c0000 00000000
140003A90  983d0000 00000000 bc3b0000 00000000
140003AA0  00000000 00000000 80045175 65727950
140003AB0  6572666f 726d616e 6365436f 756e7465
140003AC0  72004102 47657443 75727265 6e745072
140003AD0  6f636573 73496400 45024765 74437572
140003AE0  72656e74 54687265 61644964 00001903
140003AF0  47657453 79737465 6d54696d 65417346
140003B00  696c6554 696d6500 9903496e 69746961
140003B10  6c697a65 534c6973 74486561 6400b705
140003B20  53657455 6e68616e 646c6564 45786365
140003B30  7074696f 6e46696c 74657200 a4024765
140003B40  744d6f64 756c6548 616e646c 65570000
140003B50  4b45524e 454c3332 2e646c6c 00000800
140003B60  5f5f435f 73706563 69666963 5f68616e
140003B70  646c6572 00001b00 5f5f6375 7272656e
140003B80  745f6578 63657074 696f6e00 1c005f5f
140003B90  63757272 656e745f 65786365 7074696f
140003BA0  6e5f636f 6e746578 74005643 52554e54
140003BB0  494d4531 34302e64 6c6c0000 00005f5f
140003BC0  61637274 5f696f62 5f66756e 63001a00
140003BD0  7265616c 6c6f6300 64007374 72746f75
140003BE0  6c009300 70757473 00000300 5f5f7374
140003BF0  64696f5f 636f6d6d 6f6e5f76 66707269
140003C00  6e746600 57005f73 65746d6f 64650000
140003C10  26005f66 696c656e 6f009200 70757463
140003C20  68617200 8a006677 72697465 00001800
140003C30  66726565 00008300 66726561 64001900
140003C40  6d616c6c 6f630000 40005f73 65685f66
140003C50  696c7465 725f6578 65004200 5f736574
140003C60  5f617070 5f747970 65000900 5f5f7365
140003C70  74757365 726d6174 68657272 00001800
140003C80  5f636f6e 66696775 72655f6e 6172726f
140003C90  775f6172 67760000 33005f69 6e697469
140003CA0  616c697a 655f6e61 72726f77 5f656e76
140003CB0  69726f6e 6d656e74 00002800 5f676574
140003CC0  5f696e69 7469616c 5f6e6172 726f775f
140003CD0  656e7669 726f6e6d 656e7400 36005f69
140003CE0  6e697474 65726d00 37005f69 6e697474
140003CF0  65726d5f 65005500 65786974 00002300
140003D00  5f657869 74005400 5f736574 5f666d6f
140003D10  64650000 04005f5f 705f5f5f 61726763
140003D20  00000500 5f5f705f 5f5f6172 67760000
140003D30  16005f63 65786974 00001500 5f635f65
140003D40  78697400 3d005f72 65676973 7465725f
140003D50  74687265 61645f6c 6f63616c 5f657865
140003D60  5f617465 7869745f 63616c6c 6261636b
140003D70  00000800 5f636f6e 66696774 68726561
140003D80  646c6f63 616c6500 16005f73 65745f6e
140003D90  65775f6d 6f646500 01005f5f 705f5f63
140003DA0  6f6d6d6f 64650000 34005f69 6e697469
140003DB0  616c697a 655f6f6e 65786974 5f746162
140003DC0  6c650000 3c005f72 65676973 7465725f
140003DD0  6f6e6578 69745f66 756e6374 696f6e00
140003DE0  1e005f63 72745f61 74657869 74006700
140003DF0  7465726d 696e6174 65006170 692d6d73
140003E00  2d77696e 2d637274 2d737464 696f2d6c
140003E10  312d312d 302e646c 6c006170 692d6d73
140003E20  2d77696e 2d637274 2d686561 702d6c31
140003E30  2d312d30 2e646c6c 00006170 692d6d73
140003E40  2d77696e 2d637274 2d636f6e 76657274
140003E50  2d6c312d 312d302e 646c6c00 6170692d
140003E60  6d732d77 696e2d63 72742d72 756e7469
140003E70  6d652d6c 312d312d 302e646c 6c006170
140003E80  692d6d73 2d77696e 2d637274 2d6d6174
140003E90  682d6c31 2d312d30 2e646c6c 00006170
140003EA0  692d6d73 2d77696e 2d637274 2d6c6f63
140003EB0  616c652d 6c312d31 2d302e64 6c6c0000
140003EC0  3c00 6d656d63 70790000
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

14000161F  mov r8,rdi
140001622  mov edx,r14d
140001625  mov r9,rax
140001628  mov rcx,r12
14000162B  call qword ptr [0000000140003158h]
140001631  mov rbp,qword ptr [rsp+00000000000000F8h]
140001639  xor r9d,r9d
14000163C  cmp r13,r15
14000163F  jae 0000000140001667
140001641  mov rcx,r13
140001644  jmp 0000000140001290
140001649  mov edx,dword ptr [rsp+00000000000000F8h]
140001650  lea rcx,[0000000140003258h]
140001657  call 00000001400010D0

1400018D2  shr r13d,4
1400018D6  shr ebx,3
1400018D9  and r13d,1
1400018DD  and ebx,1
1400018E0  test rdi,rdi
1400018E3  je 00000001400018F8
1400018E5  mov rdx,qword ptr [rsp+20h]
1400018EA  mov r8,rdi
1400018ED  add rdx,r11
1400018F0  mov rcx,r12
1400018F3  call 00000001400024BC
1400018F8  mov r8d,dword ptr [rsp+00000000000000F0h]
140001900  lea rcx,[00000001400032A0h]
140001907  mov edx,dword ptr [rsp+00000000000000F8h]
14000190E  add r8d,r8d
140001911  or r8d,r13d
140001914  mov r9,rdi
140001917  add r8d,r8d
14000191A  add r14,2
14000191E  or r8d,ebx
140001921  call 00000001400010D0
140001926  test rdi,rdi
140001929  jne 0000000140001938
14000192B  mov ecx,2Dh
140001930  call qword ptr [0000000140003160h]
140001936  jmp 0000000140001959
140001938  xor ebx,ebx
14000193A  test rdi,rdi
14000193D  je 0000000140001959
14000193F  nop
140001940  movzx edx,byte ptr [r12+rbx]
140001945  lea rcx,[00000001400032C0h]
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
 * variant: B3
 * binary_sha256: 9cd5a560a56335f5bf17205376a2054a990baf36ab7aeace0ee2f856be17edfc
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
  return &DAT_140004128;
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

// ---- 0x140001130 FUN_140001130 (size=2343) ----

ulonglong FUN_140001130(int param_1,longlong param_2)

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
  uint uVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  size_t sVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  longlong lVar26;
  size_t sVar27;
  uint local_res8;
  char *local_b8;
  ulonglong local_b0;
  ulonglong local_a0 [6];
  char *local_70 [7];
  
  pFVar10 = (FILE *)__acrt_iob_func(0);
  iVar6 = _fileno(pFVar10);
  _setmode(iVar6,0x8000);
  pFVar10 = (FILE *)__acrt_iob_func(1);
  iVar6 = _fileno(pFVar10);
  _setmode(iVar6,0x8000);
  if (param_1 != 2) {
LAB_140001a2a:
    puts("ERR usage");
    return 2;
  }
  lVar26 = 0;
  do {
    lVar15 = lVar26 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar26) != (&DAT_1400032c8)[lVar26]) {
      lVar26 = 0;
      goto LAB_1400016a1;
    }
    lVar26 = lVar15;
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
    sVar27 = 0;
    do {
      pvVar12 = pvVar11;
      if (sVar27 == sVar22) {
        sVar22 = sVar22 * 2;
        pvVar12 = realloc(pvVar11,sVar22);
        if (pvVar12 == (void *)0x0) {
          free(pvVar11);
          goto LAB_140001310;
        }
      }
      pFVar10 = (FILE *)__acrt_iob_func(0);
      sVar13 = fread((void *)((longlong)pvVar12 + sVar27),1,sVar22 - sVar27,pFVar10);
      sVar27 = sVar27 + sVar13;
      pvVar11 = pvVar12;
    } while (sVar13 != 0);
    _Memory = (byte *)malloc(0x10008);
    pvVar11 = malloc(0x10000);
    if (((pvVar12 != (void *)0x0) && (_Memory != (byte *)0x0)) && (pvVar11 != (void *)0x0)) {
      uVar21 = 0;
      uVar14 = uVar21;
      if (sVar27 != 0) {
        do {
          uVar24 = 0;
          uVar21 = uVar21 + 1;
          for (uVar16 = uVar14; (uVar16 < sVar27 && (*(char *)((longlong)pvVar12 + uVar16) != '\n'))
              ; uVar16 = uVar16 + 1) {
          }
          uVar20 = uVar16 + 1;
          if (sVar27 <= uVar16) {
            uVar20 = uVar16;
          }
          if (uVar14 < uVar16) {
            if (*(char *)((longlong)pvVar12 + (uVar16 - 1)) == '\r') {
              uVar16 = uVar16 - 1;
              goto LAB_1400012ce;
            }
LAB_1400012d4:
            uVar25 = uVar24;
            if (uVar14 < uVar16) {
              while (uVar25 < 6) {
                while (*(char *)((longlong)pvVar12 + uVar14) == ' ') {
                  uVar14 = uVar14 + 1;
                  if (uVar16 <= uVar14) goto LAB_140001392;
                }
                local_70[uVar25] = (char *)((longlong)pvVar12 + uVar14);
                local_a0[uVar25] = 0;
                uVar23 = uVar24;
                do {
                  if (*(char *)((longlong)pvVar12 + uVar14) == ' ') break;
                  uVar23 = uVar23 + 1;
                  uVar14 = uVar14 + 1;
                  local_a0[uVar25] = uVar23;
                } while (uVar14 < uVar16);
                uVar25 = uVar25 + 1;
                if (uVar16 <= uVar14) break;
              }
LAB_140001392:
              uVar14 = local_a0[0];
              if (uVar25 == 4) {
                uVar25 = 10;
                local_70[0][local_a0[0]] = '\0';
                uVar7 = strtoul(local_70[0],&local_b8,10);
                uVar16 = local_a0[1];
                if (((*local_b8 == '\0') && (uVar14 != 0)) && (uVar7 < 6)) {
                  uVar25 = 10;
                  local_70[1][local_a0[1]] = '\0';
                  uVar8 = strtoul(local_70[1],&local_b8,10);
                  uVar14 = local_a0[2];
                  if (((*local_b8 == '\0') && (uVar16 != 0)) && (uVar8 < 2)) {
                    uVar25 = 10;
                    local_70[2][local_a0[2]] = '\0';
                    uVar9 = strtoul(local_70[2],&local_b8,10);
                    uVar24 = (ulonglong)uVar9;
                    if (((*local_b8 == '\0') && (uVar14 != 0)) && (uVar9 < 2)) {
                      if ((local_a0[3] != 1) || (uVar14 = 0, *local_70[3] != '-')) {
                        if (((local_a0[3] & 1) != 0) ||
                           (uVar14 = local_a0[3] >> 1, 0x10000 < uVar14)) goto LAB_140001650;
                        if (uVar14 != 0) {
                          uVar25 = 0;
                          do {
                            bVar2 = local_70[3][uVar25 * 2];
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
                            bVar2 = local_70[3][uVar25 * 2 + 1];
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
                            if ((iVar6 < 0) || (iVar18 < 0)) goto LAB_140001650;
                            *(byte *)((longlong)pvVar11 + uVar25) = (char)iVar6 << 4 | (byte)iVar18;
                            uVar25 = uVar25 + 1;
                          } while (uVar25 < uVar14);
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
                        uVar16 = uVar14;
                        uVar24 = 0;
                        do {
                          uVar23 = uVar24;
                          uVar24 = uVar23 + 1;
                          bVar3 = (byte)uVar16 & 0x7f;
                          uVar16 = uVar16 >> 7;
                          bVar2 = bVar3 | 0x80;
                          if (uVar16 == 0) {
                            bVar2 = bVar3;
                          }
                          _Memory[uVar24] = bVar2;
                        } while (uVar16 != 0);
                        uVar23 = uVar23 + 2;
                        uVar25 = 0;
                        if (uVar14 != 0) {
                          uVar25 = uVar14;
                          memcpy(_Memory + uVar23,pvVar11,uVar14);
                          uVar23 = uVar23 + uVar14;
                        }
                        uVar4 = FUN_140001000((longlong)_Memory,uVar23);
                        _Memory[uVar23] = (byte)uVar4;
                        _Memory[uVar23 + 1] = (byte)((ushort)uVar4 >> 8);
                        if (uVar23 + 2 != 0) {
                          pFVar10 = (FILE *)__acrt_iob_func(1);
                          fwrite(_Memory,1,uVar23 + 2,pFVar10);
                          goto LAB_14000163c;
                        }
                      }
                    }
                  }
                }
              }
            }
LAB_140001650:
            FUN_1400010d0("ERR line %lu\n",uVar21 & 0xffffffff,uVar25,uVar24);
            uVar21 = 2;
            goto LAB_140001676;
          }
LAB_1400012ce:
          if (uVar16 != uVar14) goto LAB_1400012d4;
LAB_14000163c:
          uVar14 = uVar20;
        } while (uVar20 < sVar27);
        uVar21 = 0;
      }
LAB_140001676:
      free(pvVar12);
      free(_Memory);
      free(pvVar11);
      return uVar21;
    }
  }
  free(pvVar12);
  free(_Memory);
  free(pvVar11);
  puts("ERR mem");
  return 3;
  while (lVar26 = lVar15, lVar15 != 4) {
LAB_1400016a1:
    lVar15 = lVar26 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar26) != (&DAT_1400032cc)[lVar26])
    goto LAB_140001a2a;
  }
  sVar22 = 0x1000;
  pvVar11 = malloc(0x1000);
  if (pvVar11 == (void *)0x0) {
LAB_140001810:
    pvVar12 = (void *)0x0;
    pvVar11 = malloc(0x10000);
  }
  else {
    sVar27 = 0;
    do {
      pvVar12 = pvVar11;
      if (sVar27 == sVar22) {
        sVar22 = sVar22 * 2;
        pvVar12 = realloc(pvVar11,sVar22);
        if (pvVar12 == (void *)0x0) {
          free(pvVar11);
          goto LAB_140001810;
        }
      }
      pFVar10 = (FILE *)__acrt_iob_func(0);
      sVar13 = fread((void *)((longlong)pvVar12 + sVar27),1,sVar22 - sVar27,pFVar10);
      sVar27 = sVar27 + sVar13;
      pvVar11 = pvVar12;
    } while (sVar13 != 0);
    pvVar11 = malloc(0x10000);
    if ((pvVar12 != (void *)0x0) && (pvVar11 != (void *)0x0)) {
      local_b0 = 0;
      local_res8 = 0;
      uVar19 = 0;
      if (sVar27 != 0) {
        do {
          uVar14 = sVar27 - local_b0;
          if (uVar14 == 0) {
LAB_1400019c6:
            iVar6 = 3;
LAB_1400019cc:
            pcVar17 = "ERR hdr";
            uVar19 = 2;
            if (iVar6 == 3) {
              puts("ERR trunc");
              uVar19 = 4;
            }
            else if (iVar6 == 4) {
              puts("ERR crc");
              uVar19 = 3;
            }
            else {
              if (iVar6 == 5) {
                pcVar17 = "ERR len";
                uVar19 = 5;
              }
              puts(pcVar17);
            }
            break;
          }
          pcVar17 = (char *)((longlong)pvVar12 + local_b0);
          bVar2 = *(byte *)((longlong)pvVar12 + local_b0);
          local_b8 = pcVar17;
          if ((bVar2 & 0xc0) != 0) goto LAB_1400019be;
          if (5 < (bVar2 & 7)) {
            puts("ERR type");
            uVar19 = 2;
            break;
          }
          if (uVar14 < 2) goto LAB_1400019c6;
          uVar24 = 0;
          bVar3 = 0;
          uVar21 = 0;
          if (uVar14 == 1) {
LAB_1400019be:
            iVar6 = 1;
            goto LAB_1400019cc;
          }
          while( true ) {
            if (4 < uVar21) goto LAB_1400019be;
            bVar1 = pcVar17[uVar21 + 1];
            uVar24 = uVar24 | (ulonglong)(bVar1 & 0x7f) << (bVar3 & 0x3f);
            if (-1 < (char)bVar1) break;
            uVar21 = uVar21 + 1;
            if (uVar14 - 1 <= uVar21) goto LAB_1400019be;
            bVar3 = bVar3 + 7;
          }
          if (((uVar21 != 0) && (bVar1 == 0)) || (uVar21 == 0xffffffffffffffff)) goto LAB_1400019be;
          if (0x10000 < uVar24) {
            iVar6 = 5;
            goto LAB_1400019cc;
          }
          if ((uint)(0xff < uVar24) != (bVar2 >> 5 & 1)) goto LAB_1400019be;
          lVar26 = uVar21 + 2;
          if ((uVar14 - lVar26 < uVar24) || ((uVar14 - lVar26) - uVar24 < 2)) goto LAB_1400019c6;
          uVar14 = lVar26 + uVar24;
          sVar5 = FUN_140001000((longlong)pcVar17,uVar14);
          if (sVar5 != CONCAT11(pcVar17[uVar14 + 1],pcVar17[uVar14])) {
            iVar6 = 4;
            goto LAB_1400019cc;
          }
          if (uVar24 != 0) {
            memcpy(pvVar11,local_b8 + lVar26,uVar24);
          }
          uVar16 = (ulonglong)(((bVar2 >> 5 & 1) * 2 | bVar2 >> 4 & 1) * 2 | bVar2 >> 3 & 1);
          uVar21 = uVar24;
          FUN_1400010d0("type=%u flags=%u len=%zu data=",(ulonglong)(uint)bVar2 & 7,uVar16,uVar24);
          if (uVar24 == 0) {
            putchar(0x2d);
          }
          else {
            uVar20 = 0;
            if (uVar24 != 0) {
              do {
                FUN_1400010d0(&DAT_1400032c0,(ulonglong)*(byte *)((longlong)pvVar11 + uVar20),uVar16
                              ,uVar21);
                uVar20 = uVar20 + 1;
              } while (uVar20 < uVar24);
            }
          }
          putchar(10);
          local_b0 = local_b0 + uVar14 + 2;
          uVar19 = local_res8;
        } while (local_b0 < sVar27);
      }
      free(pvVar12);
      free(pvVar11);
      return (ulonglong)uVar19;
    }
  }
  free(pvVar12);
  free(pvVar11);
  puts("ERR mem");
  return 3;
}

// ---- 0x140001A58 FUN_140001a58 (size=182) ----

void FUN_140001a58(void)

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
  uVar5 = FUN_140001fc8();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140001fbc();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400020f8();
    atexit(FUN_140002134);
    uVar7 = FUN_140001fc0();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140001fd0();
      bVar2 = FUN_14000200c();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140001fbc);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140001fbc();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140001fe0();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140001fbc();
      uVar5 = thunk_FUN_140001fbc();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002028(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001B10 FUN_140001b10 (size=16) ----

undefined8 FUN_140001b10(void)

{
  FUN_140001ff0();
  return 0;
}

// ---- 0x140001B20 FUN_140001b20 (size=25) ----

void FUN_140001b20(void)

{
  ulonglong uVar1;
  
  FUN_14000208c();
  uVar1 = FUN_140001fbc();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001B3C __scrt_common_main_seh (size=346) ----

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
  undefined1 uVar10;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002028(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400040a0 != 1) {
      if (DAT_1400040a0 == 0) {
        DAT_1400040a0 = 1;
        iVar4 = _initterm_e(&DAT_140003200,&DAT_140003218);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e8,&DAT_1400031f8);
        DAT_1400040a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002018();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002020();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001130(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140001ca8;
    }
  }
  FUN_140002028(7);
LAB_140001ca8:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140001CB8 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140001CCC __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001cfa:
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
      if (bVar2) goto LAB_140001cfa;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001D08 __scrt_initialize_crt (size=58) ----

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
    DAT_1400040b0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140001fe0();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140001fe0();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140001fe0();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001D44 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002028(5);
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

// ---- 0x140001DD0 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001e5d) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f8; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001e46;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001e46:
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

// ---- 0x140001E68 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400040a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140001E8C __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400040b0 == '\0') || (param_2 == '\0')) {
    FUN_140001fe0();
    FUN_140001fe0();
  }
  return 1;
}

// ---- 0x140001EB8 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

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

// ---- 0x140001EF4 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140001F0C __security_init_cookie (size=175) ----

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

// ---- 0x140001FBC FUN_140001fbc (size=3) ----

undefined8 FUN_140001fbc(void)

{
  return 0;
}

// ---- 0x140001FC0 FUN_140001fc0 (size=6) ----

undefined8 FUN_140001fc0(void)

{
  return 1;
}

// ---- 0x140001FC8 FUN_140001fc8 (size=6) ----

undefined8 FUN_140001fc8(void)

{
  return 0x4000;
}

// ---- 0x140001FD0 FUN_140001fd0 (size=14) ----

void FUN_140001fd0(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001fd7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040f0);
  return;
}

// ---- 0x140001FE0 FUN_140001fe0 (size=3) ----

undefined1 FUN_140001fe0(void)

{
  return 1;
}

// ---- 0x140001FE4 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001FE8 FUN_140001fe8 (size=8) ----

undefined * FUN_140001fe8(void)

{
  return &DAT_140004100;
}

// ---- 0x140001FF0 FUN_140001ff0 (size=27) ----

void FUN_140001ff0(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400010c0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140001fe8();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x14000200C FUN_14000200c (size=12) ----

bool FUN_14000200c(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x140002018 FUN_140002018 (size=8) ----

undefined * FUN_140002018(void)

{
  return &DAT_140004120;
}

// ---- 0x140002020 FUN_140002020 (size=8) ----

undefined * FUN_140002020(void)

{
  return &DAT_140004118;
}

// ---- 0x140002028 FUN_140002028 (size=5) ----

void FUN_140002028(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002038 __scrt_is_managed_app (size=82) ----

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

// ---- 0x14000208C FUN_14000208c (size=14) ----

void FUN_14000208c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002093. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_14000209c);
  return;
}

// ---- 0x14000209C FUN_14000209c (size=90) ----

undefined8 FUN_14000209c(undefined8 *param_1)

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

// ---- 0x1400020F8 FUN_1400020f8 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400020f8(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003750; puVar1 < &DAT_140003750; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002134 FUN_140002134 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002134(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003760; puVar1 < &DAT_140003760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002170 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x00014000225b) */
/* WARNING: Removing unreachable block (ram,0x00014000224b) */
/* WARNING: Removing unreachable block (ram,0x000140002226) */
/* WARNING: Removing unreachable block (ram,0x0001400021aa) */
/* WARNING: Removing unreachable block (ram,0x000140002188) */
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

// ---- 0x14000240C __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x1400024E0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400024e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002506 FUN_140002506 (size=29) ----

void FUN_140002506(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002524 FUN_140002524 (size=23) ----

bool FUN_140002524(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
