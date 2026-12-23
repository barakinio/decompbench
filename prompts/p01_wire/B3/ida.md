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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=188) ----
__int16 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2)
{
  unsigned __int64 v2; // r9
  __int16 result; // ax
  bool v4; // sf
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 v7; // ax
  __int16 v8; // ax
  __int16 v9; // ax
  __int16 v10; // ax
  __int16 v11; // ax

  v2 = 0;
  for ( result = -1; v2 < a2; ++v2 )
  {
    v4 = ((result ^ (*(unsigned __int8 *)(a1 + v2) << 8)) & 0x8000u) != 0;
    v5 = 2 * (result ^ (*(unsigned __int8 *)(a1 + v2) << 8));
    if ( v4 )
      v5 ^= 0x8BB7u;
    if ( v5 >= 0 )
      v6 = 2 * v5;
    else
      v6 = (2 * v5) ^ 0x8BB7;
    if ( v6 >= 0 )
      v7 = 2 * v6;
    else
      v7 = (2 * v6) ^ 0x8BB7;
    if ( v7 >= 0 )
      v8 = 2 * v7;
    else
      v8 = (2 * v7) ^ 0x8BB7;
    if ( v8 >= 0 )
      v9 = 2 * v8;
    else
      v9 = (2 * v8) ^ 0x8BB7;
    if ( v9 >= 0 )
      v10 = 2 * v9;
    else
      v10 = (2 * v9) ^ 0x8BB7;
    if ( v10 >= 0 )
      v11 = 2 * v10;
    else
      v11 = (2 * v10) ^ 0x8BB7;
    if ( v11 >= 0 )
      result = 2 * v11;
    else
      result = (2 * v11) ^ 0x8BB7;
  }
  return result;
}

// ---- 0x1400010D0 sub_1400010D0 (size=85) ----
int sub_1400010D0(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001130 main (size=2343) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  size_t v12; // rdi
  char *v13; // rbx
  unsigned __int64 v14; // r15
  char *v15; // rax
  FILE *v16; // rax
  size_t v17; // rax
  _BYTE *v18; // r12
  void *v19; // rax
  void *v20; // rdi
  unsigned __int64 v21; // rcx
  __int64 v22; // rbp
  int v23; // esi
  unsigned __int64 v24; // rax
  unsigned __int64 v25; // r13
  bool v26; // zf
  unsigned __int64 v27; // r8
  __int64 v29; // rdx
  char *v30; // rcx
  __int64 v31; // rdi
  unsigned int v32; // eax
  unsigned __int8 v33; // r14
  char *v34; // rcx
  __int64 v35; // rdi
  unsigned int v36; // eax
  unsigned __int8 v37; // bp
  char *v38; // rcx
  __int64 v39; // rdi
  unsigned int v40; // eax
  char v41; // r9
  _BYTE *v42; // r10
  size_t v43; // rsi
  const void *v44; // r11
  size_t v45; // r8
  int v46; // ecx
  int v47; // ecx
  int v48; // edx
  int v49; // edx
  char v50; // al
  char v51; // r9
  size_t v52; // r8
  __int64 v53; // r9
  char v54; // al
  char v55; // cl
  unsigned __int64 v56; // rdi
  __int16 v57; // ax
  unsigned __int64 v58; // rdi
  size_t v59; // rdi
  FILE *v60; // rax
  int v61; // edx
  __int64 v62; // rcx
  char v63; // al
  size_t v64; // rdi
  char *v65; // rsi
  unsigned __int64 v66; // rbp
  char *v67; // rax
  FILE *v68; // rax
  size_t v69; // rax
  unsigned __int8 *v70; // r12
  unsigned __int64 v71; // rax
  int v72; // ebx
  unsigned __int64 v73; // r8
  char *v74; // r9
  char v75; // al
  char v76; // r13
  size_t v77; // rdi
  char v78; // cl
  unsigned __int64 v79; // rdx
  char v80; // r9
  unsigned __int64 v81; // r11
  size_t v82; // r8
  unsigned __int64 v83; // r14
  __int16 v84; // ax
  __int64 v85; // r11
  __int64 v86; // rcx
  char v87; // bl
  BOOL v88; // r13d
  BOOL v89; // ebx
  unsigned __int64 v90; // r14
  size_t i; // rbx
  int v92; // r14d
  const char *v93; // rcx
  char *EndPtr; // [rsp+20h] [rbp-B8h] BYREF
  unsigned __int64 v95; // [rsp+28h] [rbp-B0h]
  __int64 v96; // [rsp+38h] [rbp-A0h]
  __int64 v97; // [rsp+40h] [rbp-98h]
  __int64 v98; // [rsp+48h] [rbp-90h]
  unsigned __int64 v99; // [rsp+50h] [rbp-88h]
  char *String; // [rsp+68h] [rbp-70h]
  char *v101; // [rsp+70h] [rbp-68h]
  char *v102; // [rsp+78h] [rbp-60h]
  _BYTE *v103; // [rsp+80h] [rbp-58h]
  void *Src; // [rsp+F0h] [rbp+18h]
  BOOL Srca; // [rsp+F0h] [rbp+18h]
  __int64 j; // [rsp+F8h] [rbp+20h]
  unsigned int v107; // [rsp+F8h] [rbp+20h]

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc != 2 )
    goto LABEL_142;
  v9 = argv[1];
  v10 = 0;
  do
  {
    v11 = v9[v10++];
    if ( v11 != aEnc[v10 - 1] )
    {
      v62 = 0;
      while ( 1 )
      {
        v63 = v9[v62++];
        if ( v63 != aDec[v62 - 1] )
          break;
        if ( v62 == 4 )
        {
          v64 = 4096;
          v65 = (char *)malloc(0x1000u);
          if ( v65 != nullptr )
          {
            v66 = 0;
            while ( 1 )
            {
              if ( v66 == v64 )
              {
                v64 *= 2LL;
                v67 = (char *)realloc(v65, v64);
                if ( v67 == nullptr )
                {
                  free(v65);
                  break;
                }
                v65 = v67;
              }
              v68 = _acrt_iob_func(0);
              v69 = fread(&v65[v66], 1u, v64 - v66, v68);
              v66 += v69;
              if ( v69 == 0 )
              {
                v70 = (unsigned __int8 *)malloc(0x10000u);
                if ( v70 != nullptr )
                {
                  v71 = 0;
                  v72 = 0;
                  v95 = 0;
                  if ( v66 != 0 )
                  {
                    while ( 1 )
                    {
                      v73 = v66 - v71;
                      if ( v66 == v71 )
                      {
LABEL_134:
                        v92 = 3;
                        goto LABEL_135;
                      }
                      v74 = &v65[v71];
                      v75 = v65[v71];
                      EndPtr = v74;
                      if ( (v75 & 0xC0) != 0 )
                        goto LABEL_133;
                      v76 = v75;
                      v107 = v75 & 7;
                      if ( v107 >= 6 )
                      {
                        v72 = 2;
                        puts("ERR type");
                        goto LABEL_129;
                      }
                      Srca = (v75 & 0x20) != 0;
                      if ( v73 < 2 )
                        goto LABEL_134;
                      v77 = 0;
                      v78 = 0;
                      v79 = 0;
                      while ( 1 )
                      {
                        if ( v79 >= 5 )
                          goto LABEL_133;
                        v80 = v74[v79 + 1];
                        v77 |= (unsigned __int64)(v80 & 0x7F) << v78;
                        if ( v80 >= 0 )
                          break;
                        if ( ++v79 >= v73 - 1 )
                          goto LABEL_133;
                        v74 = EndPtr;
                        v78 += 7;
                      }
                      if ( v79 != 0 && v80 == 0 )
                      {
LABEL_133:
                        v92 = 1;
                        goto LABEL_135;
                      }
                      if ( v77 > 0x10000 )
                      {
                        v92 = 5;
                        goto LABEL_135;
                      }
                      if ( v77 >= 0x100 != ((v75 & 0x20) != 0) )
                        goto LABEL_133;
                      v81 = v79 + 2;
                      v82 = v73 - (v79 + 2);
                      if ( v82 < v77 || v82 - v77 < 2 )
                        goto LABEL_134;
                      v83 = v81 + v77;
                      v84 = sub_140001000((__int64)EndPtr, v81 + v77);
                      if ( v84 != *(_WORD *)(v83 + v86) )
                        break;
                      v87 = v76;
                      v88 = (v76 & 0x10) != 0;
                      v89 = (v87 & 8) != 0;
                      if ( v77 != 0 )
                        memcpy(v70, &EndPtr[v85], v77);
                      v90 = v83 + 2;
                      sub_1400010D0("type=%u flags=%u len=%zu data=", v107, v89 | (2 * (v88 | (2 * Srca))), v77);
                      if ( v77 != 0 )
                      {
                        for ( i = 0; i < v77; ++i )
                          sub_1400010D0("%02x", v70[i]);
                      }
                      else
                      {
                        putchar(45);
                      }
                      putchar(10);
                      v71 = v90 + v95;
                      v95 = v71;
                      if ( v71 >= v66 )
                      {
                        v72 = 0;
                        goto LABEL_129;
                      }
                    }
                    v92 = 4;
LABEL_135:
                    v93 = "ERR hdr";
                    v72 = 2;
                    if ( v92 == 3 )
                    {
                      v72 = 4;
                      puts("ERR trunc");
                    }
                    else if ( v92 == 4 )
                    {
                      v72 = 3;
                      puts("ERR crc");
                    }
                    else
                    {
                      if ( v92 == 5 )
                      {
                        v93 = "ERR len";
                        v72 = 5;
                      }
                      puts(v93);
                    }
                  }
LABEL_129:
                  free(v65);
                  free(v70);
                  return v72;
                }
LABEL_113:
                free(v65);
                free(v70);
                puts("ERR mem");
                return 3;
              }
            }
          }
          v65 = nullptr;
          v70 = (unsigned __int8 *)malloc(0x10000u);
          goto LABEL_113;
        }
      }
LABEL_142:
      puts("ERR usage");
      return 2;
    }
  }
  while ( v10 != 4 );
  v12 = 4096;
  v13 = (char *)malloc(0x1000u);
  if ( v13 == nullptr )
  {
LABEL_29:
    v13 = nullptr;
    v18 = malloc(0x10008u);
    v20 = malloc(0x10000u);
LABEL_30:
    free(v13);
    free(v18);
    free(v20);
    puts("ERR mem");
    return 3;
  }
  v14 = 0;
  while ( 2 )
  {
    if ( v14 == v12 )
    {
      v12 *= 2LL;
      v15 = (char *)realloc(v13, v12);
      if ( v15 == nullptr )
      {
        free(v13);
        goto LABEL_29;
      }
      v13 = v15;
    }
    v16 = _acrt_iob_func(0);
    v17 = fread(&v13[v14], 1u, v12 - v14, v16);
    v14 += v17;
    if ( v17 != 0 )
      continue;
    break;
  }
  v18 = malloc(0x10008u);
  v19 = malloc(0x10000u);
  Src = v19;
  v20 = v19;
  if ( v18 == nullptr || v19 == nullptr )
    goto LABEL_30;
  v21 = 0;
  v22 = 0;
  v23 = 0;
  if ( v14 == 0 )
    goto LABEL_90;
  while ( 2 )
  {
    ++v22;
    v24 = v21;
    for ( j = v22; v21 < v14; ++v21 )
    {
      if ( v13[v21] == 10 )
        break;
    }
    v25 = v21 + 1;
    if ( v21 >= v14 )
      v25 = v21;
    v26 = v21 == v24;
    if ( v21 <= v24 )
    {
LABEL_22:
      if ( !v26 )
        goto LABEL_23;
    }
    else
    {
      if ( v13[v21 - 1] == 13 )
      {
        v26 = --v21 == v24;
        goto LABEL_22;
      }
LABEL_23:
      v27 = 0;
      if ( v24 >= v21 )
        goto LABEL_87;
      do
      {
        if ( v27 >= 6 )
          break;
        while ( v13[v24] == 32 )
        {
          if ( ++v24 >= v21 )
            goto LABEL_35;
        }
        (&String)[v27] = &v13[v24];
        v29 = 0;
        *(&v96 + v27) = 0;
        do
        {
          if ( v13[v24] == 32 )
            break;
          ++v29;
          ++v24;
          *(&v96 + v27) = v29;
        }
        while ( v24 < v21 );
        ++v27;
      }
      while ( v24 < v21 );
LABEL_35:
      if ( v27 != 4
        || (v30 = String, v31 = v96, String[v96] = 0, v32 = strtoul(v30, &EndPtr, 10), v33 = v32, *EndPtr != 0)
        || v31 == 0
        || v32 > 5 )
      {
LABEL_87:
        v61 = v22;
        goto LABEL_86;
      }
      v34 = v101;
      v35 = v97;
      v101[v97] = 0;
      v36 = strtoul(v34, &EndPtr, 10);
      v37 = v36;
      if ( *EndPtr != 0 )
        goto LABEL_85;
      if ( v35 == 0 )
        goto LABEL_85;
      if ( v36 > 1 )
        goto LABEL_85;
      v38 = v102;
      v39 = v98;
      v102[v98] = 0;
      v40 = strtoul(v38, &EndPtr, 10);
      v41 = v40;
      if ( *EndPtr != 0 || v39 == 0 || v40 > 1 )
        goto LABEL_85;
      v42 = v103;
      if ( v99 == 1 && (v43 = 0, *v103 == 45) )
      {
        v44 = Src;
      }
      else
      {
        if ( (v99 & 1) != 0 )
          goto LABEL_85;
        v43 = v99 >> 1;
        if ( v99 >> 1 > 0x10000 )
          goto LABEL_85;
        v44 = Src;
        if ( v43 != 0 )
        {
          v45 = 0;
          while ( 1 )
          {
            v46 = (unsigned __int8)v42[2 * v45];
            if ( (unsigned int)(v46 - 48) > 9 )
            {
              if ( (unsigned int)(v46 - 97) > 5 )
                v47 = (unsigned int)(v46 - 65) > 5 ? -1 : v46 - 55;
              else
                v47 = v46 - 87;
            }
            else
            {
              v47 = v46 - 48;
            }
            v48 = (unsigned __int8)v42[2 * v45 + 1];
            if ( (unsigned int)(v48 - 48) > 9 )
            {
              if ( (unsigned int)(v48 - 97) > 5 )
                v49 = (unsigned int)(v48 - 65) > 5 ? -1 : v48 - 55;
              else
                v49 = v48 - 87;
            }
            else
            {
              v49 = v48 - 48;
            }
            if ( v47 < 0 || v49 < 0 )
              break;
            *((_BYTE *)Src + v45++) = v49 | (16 * v47);
            if ( v45 >= v43 )
              goto LABEL_70;
          }
LABEL_85:
          v61 = j;
LABEL_86:
          sub_1400010D0("ERR line %lu\n", v61);
          v23 = 2;
          goto LABEL_89;
        }
      }
LABEL_70:
      if ( v33 >= 6u || v37 > 1u || v43 > 0x10000 )
        goto LABEL_85;
      v50 = 0;
      v51 = 8 * (v37 & 1 | (2 * (v41 & 1)));
      v52 = v43;
      if ( v43 >= 0x100 )
        v50 = 32;
      *v18 = v33 & 7 | v50 | v51;
      v53 = 0;
      do
      {
        ++v53;
        v54 = v52 & 0x7F;
        v52 >>= 7;
        v55 = v54 | 0x80;
        if ( v52 == 0 )
          v55 = v54;
        v18[v53] = v55;
      }
      while ( v52 != 0 );
      v56 = v53 + 1;
      if ( v43 != 0 )
      {
        memcpy(&v18[v56], v44, v43);
        v56 += v43;
      }
      v57 = sub_140001000((__int64)v18, v56);
      v18[v56] = v57;
      v58 = v56 + 1;
      v18[v58] = HIBYTE(v57);
      v59 = v58 + 1;
      if ( v59 == 0 )
        goto LABEL_85;
      v60 = _acrt_iob_func(1u);
      fwrite(v18, 1u, v59, v60);
      v22 = j;
    }
    if ( v25 < v14 )
    {
      v21 = v25;
      continue;
    }
    break;
  }
  v23 = 0;
LABEL_89:
  v20 = Src;
LABEL_90:
  free(v13);
  free(v18);
  free(v20);
  return v23;
}

// ---- 0x140001FE4 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x14000202C nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400024E0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002500 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
