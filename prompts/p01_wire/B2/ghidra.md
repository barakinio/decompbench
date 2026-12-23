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
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p01_wire / B2

## File
- binary: `p01_wire.exe`
- sha256: `8a1bc61200e599cc065ad58e79666d6e1178cf7a1e1fa8c90e4f95b601d7a837`
- size: 12800 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1DE0 (VA 0x140001DE0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x165C | 0x1800 | 5.964 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xFF2 | 0x1000 | 4.305 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x1F8 | 0x200 | 3.813 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x2C | 0x200 | 0.658 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `memcpy`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`
- **api-ms-win-crt-stdio-l1-1-0.dll** (10): `fread`, `fwrite`, `_set_fmode`, `putchar`, `_setmode`, `__stdio_common_vfprintf`, `_fileno`, `__acrt_iob_func`, `__p__commode`, `puts`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `malloc`, `_set_new_mode`, `free`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoul`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `terminate`, `_seh_filter_exe`, `_set_app_type`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_crt_atexit`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_register_onexit_function`, `_initialize_onexit_table`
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

150 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003020 | .rdata | ascii | `0<` |
| 0x140003028 | .rdata | ascii | `F<` |
| 0x140003030 | .rdata | ascii | `d<` |
| 0x140003068 | .rdata | ascii | `d=` |
| 0x140003078 | .rdata | ascii | `Z=` |
| 0x140003080 | .rdata | ascii | `P=` |
| 0x140003090 | .rdata | ascii | `H=` |
| 0x1400030C0 | .rdata | ascii | ` ?` |
| 0x1400030C8 | .rdata | ascii | `z=` |
| 0x140003100 | .rdata | ascii | `(>` |
| 0x140003108 | .rdata | ascii | `0>` |
| 0x140003118 | .rdata | ascii | `F>` |
| 0x140003120 | .rdata | ascii | `T>` |
| 0x140003128 | .rdata | ascii | `b>` |
| 0x140003130 | .rdata | ascii | `l>` |
| 0x140003138 | .rdata | ascii | `v>` |
| 0x140003168 | .rdata | ascii | `8>` |
| 0x140003178 | .rdata | ascii | `n=` |
| 0x140003180 | .rdata | ascii | `.=` |
| 0x1400031A0 | .rdata | ascii | `&=` |
| 0x1400031C8 | .rdata | ascii | ` &` |
| 0x1400031D0 | .rdata | ascii | ` &` |
| 0x1400031E0 | .rdata | ascii | `@%` |
| 0x140003240 | .rdata | ascii | `ERR mem` |
| 0x140003248 | .rdata | ascii | `ERR line %lu` |
| 0x140003258 | .rdata | ascii | `ERR hdr` |
| 0x140003260 | .rdata | ascii | `ERR type` |
| 0x140003270 | .rdata | ascii | `ERR trunc` |
| 0x140003280 | .rdata | ascii | `ERR crc` |
| 0x140003288 | .rdata | ascii | `ERR len` |
| 0x140003290 | .rdata | ascii | `type=%u flags=%u len=%zu data=` |
| 0x1400032B0 | .rdata | ascii | `%02x` |
| 0x1400032B8 | .rdata | ascii | `enc` |
| 0x1400032BC | .rdata | ascii | `dec` |
| 0x1400032C0 | .rdata | ascii | `ERR usage` |
| 0x140003338 | .rdata | ascii | `@@` |
| 0x1400034AC | .rdata | ascii | `b$` |
| 0x1400034C0 | .rdata | ascii | `&&` |
| 0x14000376F | .rdata | ascii | `\`!` |
| 0x140003784 | .rdata | ascii | `h7` |
| 0x140003794 | .rdata | ascii | `h7` |
| 0x14000383B | .rdata | ascii | `0!)` |
| 0x140003858 | .rdata | ascii | `,8` |
| 0x140003868 | .rdata | ascii | `,8` |
| 0x14000387C | .rdata | ascii | `!B` |
| 0x140003884 | .rdata | ascii | `:T` |
| 0x140003894 | .rdata | ascii | `l8` |
| 0x1400038A8 | .rdata | ascii | `l8` |
| 0x1400038B8 | .rdata | ascii | `l8` |
| 0x1400038DB | .rdata | ascii | `pF%` |
| 0x1400038EC | .rdata | ascii | `&&` |
| 0x1400038FC | .rdata | ascii | `&&` |
| 0x140003914 | .rdata | ascii | `F%` |
| 0x140003924 | .rdata | ascii | `D&` |
| 0x14000396C | .rdata | ascii | ` :` |
| 0x140003978 | .rdata | ascii | `x<` |
| 0x140003980 | .rdata | ascii | `\`:` |
| 0x140003990 | .rdata | ascii | `@0` |
| 0x140003994 | .rdata | ascii | `x;` |
| 0x1400039A0 | .rdata | ascii | `,?` |
| 0x1400039A4 | .rdata | ascii | `X1` |
| 0x1400039B4 | .rdata | ascii | `L?` |
| 0x1400039B8 | .rdata | ascii | `x0` |
| 0x1400039C8 | .rdata | ascii | `l?` |
| 0x1400039CC | .rdata | ascii | `h0` |
| 0x140003A40 | .rdata | ascii | `0<` |
| 0x140003A48 | .rdata | ascii | `F<` |
| 0x140003A50 | .rdata | ascii | `d<` |
| 0x140003A88 | .rdata | ascii | `d=` |
| 0x140003A98 | .rdata | ascii | `Z=` |
| 0x140003AA0 | .rdata | ascii | `P=` |
| 0x140003AB0 | .rdata | ascii | `H=` |
| 0x140003AE0 | .rdata | ascii | ` ?` |
| 0x140003AE8 | .rdata | ascii | `z=` |
| 0x140003B20 | .rdata | ascii | `(>` |
| 0x140003B28 | .rdata | ascii | `0>` |
| 0x140003B38 | .rdata | ascii | `F>` |
| 0x140003B40 | .rdata | ascii | `T>` |
| 0x140003B48 | .rdata | ascii | `b>` |
| 0x140003B50 | .rdata | ascii | `l>` |
| 0x140003B58 | .rdata | ascii | `v>` |
| 0x140003B88 | .rdata | ascii | `8>` |
| 0x140003B98 | .rdata | ascii | `n=` |
| 0x140003BA0 | .rdata | ascii | `.=` |
| 0x140003BC0 | .rdata | ascii | `&=` |
| 0x140003BD2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003BEC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003C02 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003C18 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003C32 | .rdata | ascii | `InitializeSListHead` |
| 0x140003C48 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C66 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C78 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C88 | .rdata | ascii | `memcpy` |
| 0x140003C92 | .rdata | ascii | `__C_specific_handler` |
| 0x140003CAA | .rdata | ascii | `__current_exception` |
| 0x140003CC0 | .rdata | ascii | `__current_exception_context` |
| 0x140003CDC | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003CF0 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003CFE | .rdata | utf16 | `c&` |
| 0x140003D02 | .rdata | ascii | `_fileno` |
| 0x140003D0C | .rdata | ascii | `fread` |
| 0x140003D14 | .rdata | ascii | `fwrite` |
| 0x140003D1E | .rdata | ascii | `putchar` |
| 0x140003D28 | .rdata | ascii | `puts` |
| 0x140003D30 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003D4A | .rdata | ascii | `free` |
| 0x140003D52 | .rdata | ascii | `malloc` |
| 0x140003D5C | .rdata | ascii | `realloc` |
| 0x140003D62 | .rdata | utf16 | `cd` |
| 0x140003D66 | .rdata | ascii | `strtoul` |
| 0x140003D6C | .rdata | utf16 | `lW` |
| 0x140003D70 | .rdata | ascii | `_setmode` |
| 0x140003D7C | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D8A | .rdata | utf16 | `eB` |
| 0x140003D8E | .rdata | ascii | `_set_app_type` |
| 0x140003D9E | .rdata | ascii | `__setusermatherr` |
| 0x140003DB2 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003DCC | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003DEE | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003E0C | .rdata | utf16 | `t6` |
| 0x140003E10 | .rdata | ascii | `_initterm` |
| 0x140003E18 | .rdata | utf16 | `m7` |
| 0x140003E1C | .rdata | ascii | `_initterm_e` |
| 0x140003E26 | .rdata | utf16 | `eU` |
| 0x140003E2A | .rdata | ascii | `exit` |
| 0x140003E32 | .rdata | ascii | `_exit` |
| 0x140003E36 | .rdata | utf16 | `tT` |
| 0x140003E3A | .rdata | ascii | `_set_fmode` |
| 0x140003E48 | .rdata | ascii | `__p___argc` |
| 0x140003E56 | .rdata | ascii | `__p___argv` |
| 0x140003E64 | .rdata | ascii | `_cexit` |
| 0x140003E6E | .rdata | ascii | `_c_exit` |
| 0x140003E74 | .rdata | utf16 | `t=` |
| 0x140003E78 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003EA6 | .rdata | ascii | `_configthreadlocale` |
| 0x140003EBC | .rdata | ascii | `_set_new_mode` |
| 0x140003ECC | .rdata | ascii | `__p__commode` |
| 0x140003EDC | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003EF8 | .rdata | ascii | `_register_onexit_function` |
| 0x140003F14 | .rdata | ascii | `_crt_atexit` |
| 0x140003F1E | .rdata | utf16 | `tg` |
| 0x140003F22 | .rdata | ascii | `terminate` |
| 0x140003F2C | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003F4C | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003F6C | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F8E | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003FB0 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003FD0 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  d03b0000 00000000 ea3b0000 00000000
140003010  003c0000 00000000 163c0000 00000000
140003020  303c0000 00000000 463c0000 00000000
140003030  643c0000 00000000 00000000 00000000
140003040  863c0000 00000000 903c0000 00000000
140003050  a83c0000 00000000 be3c0000 00000000
140003060  00000000 00000000 643d0000 00000000
140003070  00000000 00000000 5a3d0000 00000000
140003080  503d0000 00000000 ba3e0000 00000000
140003090  483d0000 00000000 00000000 00000000
1400030A0  a43e0000 00000000 00000000 00000000
1400030B0  9c3d0000 00000000 00000000 00000000
1400030C0  203f0000 00000000 7a3d0000 00000000
1400030D0  8c3d0000 00000000 b03d0000 00000000
1400030E0  ca3d0000 00000000 ec3d0000 00000000
1400030F0  0e3e0000 00000000 1a3e0000 00000000
140003100  283e0000 00000000 303e0000 00000000
140003110  123f0000 00000000 463e0000 00000000
140003120  543e0000 00000000 623e0000 00000000
140003130  6c3e0000 00000000 763e0000 00000000
140003140  f63e0000 00000000 da3e0000 00000000
140003150  00000000 00000000 0a3d0000 00000000
140003160  123d0000 00000000 383e0000 00000000
140003170  1c3d0000 00000000 6e3d0000 00000000
140003180  2e3d0000 00000000 003d0000 00000000
140003190  ee3c0000 00000000 ca3e0000 00000000
1400031A0  263d0000 00000000 00000000 00000000
1400031B0  0c210040 01000000 0c210040 01000000
1400031C0  00260040 01000000 20260040 01000000
1400031D0  20260040 01000000 00000000 00000000
1400031E0  40250040 01000000 00000000 00000000
1400031F0  481c0040 01000000 00000000 00000000
140003200  00000000 00000000 801b0040 01000000
140003210  381c0040 01000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  45525220 6d656d00 45525220 6c696e65
140003250  20256c75 0a000000 45525220 68647200
140003260  45525220 74797065 00000000 00000000
140003270  45525220 7472756e 63000000 00000000
140003280  45525220 63726300 45525220 6c656e00
140003290  74797065 3d257520 666c6167 733d2575
1400032A0  206c656e 3d257a75 20646174 613d0000
1400032B0  25303278 00000000 656e6300 64656300
1400032C0  45525220 75736167 65000000 00000000
1400032D0  ffffffff ffffffff ffffffff ffffffff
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
140003490  b8340000 10000000 011e0000 171e0000
1400034A0  a71f0000 f1230000 00240000 62240000
1400034B0  b2240000 07250000 00100000 40150000
1400034C0  26260000 36000000 00000000 00000000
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
140003760  00000000 00000000 01060200 06320260
140003770  210d0400 0d740700 05340600 90120000
140003780  cb120000 68370000 21000000 90120000
140003790  cb120000 68370000 01160700 164212f0
1400037A0  10c00e70 0d600c50 0b300000 21050200
1400037B0  05d40c00 c0100000 c1110000 98370000
1400037C0  21050400 05e40400 00d40c00 c0100000
1400037D0  c1110000 98370000 21000000 c0100000
1400037E0  c1110000 98370000 011b0400 1b521770
1400037F0  16601530 01100600 10740800 10340700
140003800  10320ce0 21050200 05640600 d01a0000
140003810  091b0000 f4370000 21000200 00640600
140003820  d01a0000 091b0000 f4370000 010f0600
140003830  0f011500 08e00670 05500430 21290800
140003840  29f41200 1ed41300 13c41400 08641d00
140003850  a0130000 09140000 2c380000 21000000
140003860  a0130000 09140000 2c380000 010a0500
140003870  0ac206c0 04700360 02300000 21420600
140003880  42e40b00 3a540c00 05f40a00 90170000
140003890  50180000 6c380000 21000200 00f40a00
1400038A0  90170000 50180000 6c380000 21000000
1400038B0  90170000 50180000 6c380000 01060200
1400038C0  06320230 01040100 04420000 090f0600
1400038D0  0f640900 0f340800 0f520b70 46250000
1400038E0  02000000 8d1c0000 921d0000 26260000
1400038F0  921d0000 c61d0000 d81d0000 26260000
140003900  921d0000 01060200 06320250 09040100
140003910  04220000 46250000 01000000 ff1e0000
140003920  891f0000 44260000 891f0000 01020100
140003930  02500000 010d0400 0d340a00 0d520650
140003940  010a0400 0a340600 0a320670 01140800
140003950  14640700 14540600 14340500 14121070
140003960  01000000 00000000 01000000 203a0000
140003970  00000000 00000000 783c0000 00300000
140003980  603a0000 00000000 00000000 dc3c0000
140003990  40300000 783b0000 00000000 00000000
1400039A0  2c3f0000 58310000 983a0000 00000000
1400039B0  00000000 4c3f0000 78300000 883a0000
1400039C0  00000000 00000000 6c3f0000 68300000
1400039D0  e03a0000 00000000 00000000 8e3f0000
1400039E0  c0300000 d03a0000 00000000 00000000
1400039F0  b03f0000 b0300000 c03a0000 00000000
140003A00  00000000 d03f0000 a0300000 00000000
140003A10  00000000 00000000 00000000 00000000
140003A20  d03b0000 00000000 ea3b0000 00000000
140003A30  003c0000 00000000 163c0000 00000000
140003A40  303c0000 00000000 463c0000 00000000
140003A50  643c0000 00000000 00000000 00000000
140003A60  863c0000 00000000 903c0000 00000000
140003A70  a83c0000 00000000 be3c0000 00000000
140003A80  00000000 00000000 643d0000 00000000
140003A90  00000000 00000000 5a3d0000 00000000
140003AA0  503d0000 00000000 ba3e0000 00000000
140003AB0  483d0000 00000000 00000000 00000000
140003AC0  a43e0000 00000000 00000000 00000000
140003AD0  9c3d0000 00000000 00000000 00000000
140003AE0  203f0000 00000000 7a3d0000 00000000
140003AF0  8c3d0000 00000000 b03d0000 00000000
140003B00  ca3d0000 00000000 ec3d0000 00000000
140003B10  0e3e0000 00000000 1a3e0000 00000000
140003B20  283e0000 00000000 303e0000 00000000
140003B30  123f0000 00000000 463e0000 00000000
140003B40  543e0000 00000000 623e0000 00000000
140003B50  6c3e0000 00000000 763e0000 00000000
140003B60  f63e0000 00000000 da3e0000 00000000
140003B70  00000000 00000000 0a3d0000 00000000
140003B80  123d0000 00000000 383e0000 00000000
140003B90  1c3d0000 00000000 6e3d0000 00000000
140003BA0  2e3d0000 00000000 003d0000 00000000
140003BB0  ee3c0000 00000000 ca3e0000 00000000
140003BC0  263d0000 00000000 00000000 00000000
140003BD0  80045175 65727950 6572666f 726d616e
140003BE0  6365436f 756e7465 72004102 47657443
140003BF0  75727265 6e745072 6f636573 73496400
140003C00  45024765 74437572 72656e74 54687265
140003C10  61644964 00001903 47657453 79737465
140003C20  6d54696d 65417346 696c6554 696d6500
140003C30  9903496e 69746961 6c697a65 534c6973
140003C40  74486561 6400b705 53657455 6e68616e
140003C50  646c6564 45786365 7074696f 6e46696c
140003C60  74657200 a4024765 744d6f64 756c6548
140003C70  616e646c 65570000 4b45524e 454c3332
140003C80  2e646c6c 00003c00 6d656d63 70790000
140003C90  08005f5f 435f7370 65636966 69635f68
140003CA0  616e646c 65720000 1b005f5f 63757272
140003CB0  656e745f 65786365 7074696f 6e001c00
140003CC0  5f5f6375 7272656e 745f6578 63657074
140003CD0  696f6e5f 636f6e74 65787400 56435255
140003CE0  4e54494d 45313430 2e646c6c 00000000
140003CF0  5f5f6163 72745f69 6f625f66 756e6300
140003D00  26005f66 696c656e 6f008300 66726561
140003D10  64008a00 66777269 74650000 92007075
140003D20  74636861 72009300 70757473 00000300
140003D30  5f5f7374 64696f5f 636f6d6d 6f6e5f76
140003D40  66707269 6e746600 18006672 65650000
140003D50  19006d61 6c6c6f63 00001a00 7265616c
140003D60  6c6f6300 64007374 72746f75 6c005700
140003D70  5f736574 6d6f6465 00004000 5f736568
140003D80  5f66696c 7465725f 65786500 42005f73
140003D90  65745f61 70705f74 79706500 09005f5f
140003DA0  73657475 7365726d 61746865 72720000
140003DB0  18005f63 6f6e6669 67757265 5f6e6172
140003DC0  726f775f 61726776 00003300 5f696e69
140003DD0  7469616c 697a655f 6e617272 6f775f65
140003DE0  6e766972 6f6e6d65 6e740000 28005f67
140003DF0  65745f69 6e697469 616c5f6e 6172726f
140003E00  775f656e 7669726f 6e6d656e 74003600
140003E10  5f696e69 74746572 6d003700 5f696e69
140003E20  74746572 6d5f6500 55006578 69740000
140003E30  23005f65 78697400 54005f73 65745f66
140003E40  6d6f6465 00000400 5f5f705f 5f5f6172
140003E50  67630000 05005f5f 705f5f5f 61726776
140003E60  00001600 5f636578 69740000 15005f63
140003E70  5f657869 74003d00 5f726567 69737465
140003E80  725f7468 72656164 5f6c6f63 616c5f65
140003E90  78655f61 74657869 745f6361 6c6c6261
140003EA0  636b0000 08005f63 6f6e6669 67746872
140003EB0  6561646c 6f63616c 65001600 5f736574
140003EC0  5f6e6577 5f6d6f64 65000100 5f5f705f
140003ED0  5f636f6d 6d6f6465 00003400 5f696e69
140003EE0  7469616c 697a655f 6f6e6578 69745f74
140003EF0  61626c65 00003c00 5f726567 69737465
140003F00  725f6f6e 65786974 5f66756e 6374696f
140003F10  6e001e00 5f637274 5f617465 78697400
140003F20  67007465 726d696e 61746500 6170692d
140003F30  6d732d77 696e2d63 72742d73 7464696f
140003F40  2d6c312d 312d302e 646c6c00 6170692d
140003F50  6d732d77 696e2d63 72742d68 6561702d
140003F60  6c312d31 2d302e64 6c6c0000 6170692d
140003F70  6d732d77 696e2d63 72742d63 6f6e7665
140003F80  72742d6c 312d312d 302e646c 6c006170
140003F90  692d6d73 2d77696e 2d637274 2d72756e
140003FA0  74696d65 2d6c312d 312d302e 646c6c00
140003FB0  6170692d 6d732d77 696e2d63 72742d6d
140003FC0  6174682d 6c312d31 2d302e64 6c6c0000
140003FD0  6170692d 6d732d77 696e2d63 72742d6c
140003FE0  6f63616c 652d6c31 2d312d30 2e646c6c
140003FF0  0000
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

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140003400 -> 1400031C8 " &"  d0310040 01000000
140003408 -> 1400031D0 " &"  d8310040 01000000
140003418 -> 1400031E0 "@%"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400016BD  mov ecx,1
1400016C2  call qword ptr [0000000140003190h]
1400016C8  mov r8,rbx
1400016CB  mov edx,1
1400016D0  mov r9,rax
1400016D3  mov rcx,rbp
1400016D6  call qword ptr [0000000140003160h]
1400016DC  xor r14d,r14d
1400016DF  cmp rsi,r15
1400016E2  jb 0000000140001443
1400016E8  jmp 00000001400016FF
1400016EA  mov edx,r13d
1400016ED  lea rcx,[0000000140003248h]
1400016F4  call 0000000140001A70

1400018D3  mov rdx,r14
1400018D6  mov qword ptr [rsp+20h],rax
1400018DB  sub rdx,rbp
1400018DE  mov qword ptr [rsp+00000000000000A8h],r12
1400018E6  lea r9,[rsp+00000000000000A0h]
1400018EE  mov byte ptr [rsp+00000000000000A0h],sil
1400018F6  lea r8,[rsp+40h]
1400018FB  mov byte ptr [rsp+0000000000000090h],sil
140001903  call 00000001400010C0
140001908  test eax,eax
14000190A  jne 0000000140001998
140001910  movzx r8d,byte ptr [rsp+0000000000000090h]
140001919  lea rcx,[0000000140003290h]
140001920  movzx edx,byte ptr [rsp+00000000000000A0h]
140001928  mov r9,qword ptr [rsp+00000000000000A8h]
140001930  call 0000000140001A70
140001935  mov rax,qword ptr [rsp+00000000000000A8h]
14000193D  test rax,rax
140001940  jne 000000014000194F
140001942  mov ecx,2Dh
140001947  call qword ptr [0000000140003170h]
14000194D  jmp 000000014000197D
14000194F  mov rbx,r12
140001952  test rax,rax
140001955  je 000000014000197D
140001957  nop word ptr [rax+rax+0000000000000000h]
140001960  movzx edx,byte ptr [rdi+rbx]
140001964  lea rcx,[00000001400032B0h]
14000196B  call 0000000140001A70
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
 * variant: B2
 * binary_sha256: 8a1bc61200e599cc065ad58e79666d6e1178cf7a1e1fa8c90e4f95b601d7a837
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

// ---- 0x1400010C0 FUN_1400010c0 (size=451) ----

undefined8
FUN_1400010c0(byte *param_1,ulonglong param_2,longlong *param_3,byte *param_4,byte *param_5,
             void *param_6,ulonglong *param_7)

{
  longlong lVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  undefined8 uVar5;
  byte bVar6;
  ulonglong uVar7;
  ulonglong _Size;
  bool bVar8;
  
  if (param_2 == 0) {
    return 3;
  }
  bVar2 = *param_1;
  if ((bVar2 & 0xc0) == 0) {
    if (5 < (bVar2 & 7)) {
      return 2;
    }
    if (param_2 < 2) {
      return 3;
    }
    _Size = 0;
    bVar6 = 0;
    uVar7 = 0;
    if (param_2 != 1) {
      while (uVar7 < 5) {
        bVar3 = param_1[uVar7 + 1];
        _Size = _Size | (ulonglong)(bVar3 & 0x7f) << (bVar6 & 0x3f);
        if (-1 < (char)bVar3) {
          if ((uVar7 != 0) && (bVar3 == 0)) {
            return 1;
          }
          if (uVar7 == 0xffffffffffffffff) {
            return 1;
          }
          if (_Size < 0x10001) {
            bVar8 = (bool)(bVar2 >> 5 & 1);
            if (0xff < _Size != bVar8) {
              return 1;
            }
            lVar1 = uVar7 + 2;
            if (param_2 - lVar1 < _Size) {
              return 3;
            }
            if ((param_2 - lVar1) - _Size < 2) {
              return 3;
            }
            uVar7 = lVar1 + _Size;
            sVar4 = FUN_140001000((longlong)param_1,uVar7);
            if (sVar4 == CONCAT11(param_1[uVar7 + 1],param_1[uVar7])) {
              if (_Size != 0) {
                memcpy(param_6,param_1 + lVar1,_Size);
              }
              *param_4 = bVar2 & 7;
              *param_5 = (bVar8 * '\x02' | bVar2 >> 4 & 1) * '\x02' | bVar2 >> 3 & 1;
              *param_7 = _Size;
              *param_3 = uVar7 + 2;
              uVar5 = 0;
            }
            else {
              uVar5 = 4;
            }
            return uVar5;
          }
          return 5;
        }
        bVar6 = bVar6 + 7;
        uVar7 = uVar7 + 1;
        if (param_2 - 1 <= uVar7) {
          return 1;
        }
      }
    }
  }
  return 1;
}

// ---- 0x140001290 FUN_140001290 (size=246) ----

longlong FUN_140001290(byte param_1,byte param_2,byte param_3,void *param_4,ulonglong param_5,
                      byte *param_6)

{
  longlong lVar1;
  byte bVar2;
  undefined2 uVar3;
  ulonglong uVar4;
  byte bVar5;
  longlong lVar6;
  
  if ((((param_1 < 6) && (param_2 < 2)) && (param_3 < 2)) && (param_5 < 0x10001)) {
    bVar2 = 0;
    if (0xff < param_5) {
      bVar2 = 0x20;
    }
    *param_6 = ((param_3 & 1) * '\x02' | param_2 & 1) << 3 | bVar2 | param_1 & 7;
    uVar4 = param_5;
    lVar1 = 0;
    do {
      lVar6 = lVar1;
      lVar1 = lVar6 + 1;
      bVar5 = (byte)uVar4 & 0x7f;
      uVar4 = uVar4 >> 7;
      bVar2 = bVar5 | 0x80;
      if (uVar4 == 0) {
        bVar2 = bVar5;
      }
      param_6[lVar1] = bVar2;
    } while (uVar4 != 0);
    uVar4 = lVar6 + 2;
    if (param_5 != 0) {
      memcpy(param_6 + uVar4,param_4,param_5);
      uVar4 = uVar4 + param_5;
    }
    uVar3 = FUN_140001000((longlong)param_6,uVar4);
    param_6[uVar4] = (byte)uVar3;
    param_6[uVar4 + 1] = (byte)((ushort)uVar3 >> 8);
    return uVar4 + 2;
  }
  return 0;
}

// ---- 0x140001390 FUN_140001390 (size=8) ----

undefined * FUN_140001390(void)

{
  return &DAT_140004118;
}

// ---- 0x1400013A0 FUN_1400013a0 (size=1006) ----

char * FUN_1400013a0(void)

{
  byte bVar1;
  char *pcVar2;
  longlong lVar3;
  longlong lVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  void *_Memory;
  byte *pbVar8;
  FILE *pFVar9;
  char *pcVar10;
  size_t _Count;
  int iVar11;
  FILE *pFVar12;
  int iVar13;
  char *pcVar14;
  char *pcVar15;
  FILE *pFVar16;
  FILE *in_R9;
  char *pcVar17;
  char *local_res8;
  FILE *local_res10;
  byte *local_res18;
  longlong local_98 [6];
  char *local_68 [6];
  
  pcVar17 = (char *)0x0;
  local_res8 = (char *)0x0;
  _Memory = FUN_140001ad0((size_t *)&local_res8);
  pbVar8 = (byte *)malloc(0x10008);
  local_res18 = pbVar8;
  pFVar9 = (FILE *)malloc(0x10000);
  pcVar2 = local_res8;
  local_res10 = pFVar9;
  if (((_Memory == (void *)0x0) || (pbVar8 == (byte *)0x0)) || (pFVar9 == (FILE *)0x0)) {
    free(_Memory);
    free(pbVar8);
    free(pFVar9);
    puts("ERR mem");
    return (char *)0x3;
  }
  pcVar10 = pcVar17;
  pcVar14 = pcVar17;
  if (local_res8 != (char *)0x0) {
    do {
      pFVar9 = (FILE *)0x0;
      pcVar17 = pcVar17 + 1;
      for (pcVar14 = pcVar10;
          (pcVar14 < pcVar2 && (*(char *)((longlong)_Memory + (longlong)pcVar14) != '\n'));
          pcVar14 = pcVar14 + 1) {
      }
      pcVar15 = pcVar14;
      if (pcVar14 < pcVar2) {
        pcVar15 = pcVar14 + 1;
      }
      if (pcVar10 < pcVar14) {
        if ((pcVar14 + -1)[(longlong)_Memory] == '\r') {
          pcVar14 = pcVar14 + -1;
          goto LAB_14000147b;
        }
LAB_140001481:
        pFVar16 = pFVar9;
        if (pcVar10 < pcVar14) {
          while (pFVar16 < (FILE *)0x6) {
            while (*(char *)((longlong)_Memory + (longlong)pcVar10) == ' ') {
              pcVar10 = pcVar10 + 1;
              if (pcVar14 <= pcVar10) goto LAB_1400014d5;
            }
            local_68[(longlong)pFVar16] = (char *)((longlong)_Memory + (longlong)pcVar10);
            local_98[(longlong)pFVar16] = 0;
            pFVar12 = pFVar9;
            do {
              if (*(char *)((longlong)_Memory + (longlong)pcVar10) == ' ') break;
              pFVar12 = (FILE *)((longlong)&pFVar12->_ptr + 1);
              pcVar10 = pcVar10 + 1;
              local_98[(longlong)pFVar16] = (longlong)pFVar12;
            } while (pcVar10 < pcVar14);
            pFVar16 = (FILE *)((longlong)&pFVar16->_ptr + 1);
            if (pcVar14 <= pcVar10) break;
          }
LAB_1400014d5:
          pFVar9 = pFVar16;
          lVar3 = local_98[0];
          if (pFVar9 == (FILE *)0x4) {
            pFVar9 = (FILE *)0xa;
            local_68[0][local_98[0]] = '\0';
            uVar5 = strtoul(local_68[0],&local_res8,10);
            lVar4 = local_98[1];
            if (((*local_res8 == '\0') && (lVar3 != 0)) && (uVar5 < 6)) {
              pFVar9 = (FILE *)0xa;
              local_68[1][local_98[1]] = '\0';
              uVar6 = strtoul(local_68[1],&local_res8,10);
              lVar3 = local_98[2];
              if (((*local_res8 == '\0') && (lVar4 != 0)) && (uVar6 < 2)) {
                pFVar9 = (FILE *)0xa;
                local_68[2][local_98[2]] = '\0';
                uVar7 = strtoul(local_68[2],&local_res8,10);
                pbVar8 = local_res18;
                if (((*local_res8 == '\0') && (lVar3 != 0)) && (uVar7 < 2)) {
                  if ((local_98[3] != 1) ||
                     (in_R9 = (FILE *)0x0, pFVar16 = in_R9, *local_68[3] != '-')) {
                    if (((local_98[3] & 1U) != 0) ||
                       (in_R9 = (FILE *)((ulonglong)local_98[3] >> 1), (FILE *)0x10000 < in_R9))
                    goto LAB_1400016ea;
                    pFVar16 = in_R9;
                    if (in_R9 != (FILE *)0x0) {
                      pFVar9 = (FILE *)0x0;
                      do {
                        bVar1 = local_68[3][(longlong)pFVar9 * 2];
                        if (bVar1 - 0x30 < 10) {
                          iVar13 = bVar1 - 0x30;
                        }
                        else if (bVar1 - 0x61 < 6) {
                          iVar13 = bVar1 - 0x57;
                        }
                        else {
                          iVar13 = bVar1 - 0x37;
                          if (5 < bVar1 - 0x41) {
                            iVar13 = -1;
                          }
                        }
                        bVar1 = local_68[3][(longlong)pFVar9 * 2 + 1];
                        if (bVar1 - 0x30 < 10) {
                          iVar11 = bVar1 - 0x30;
                        }
                        else if (bVar1 - 0x61 < 6) {
                          iVar11 = bVar1 - 0x57;
                        }
                        else if (bVar1 - 0x41 < 6) {
                          iVar11 = bVar1 - 0x37;
                        }
                        else {
                          iVar11 = -1;
                        }
                        if ((iVar13 < 0) || (iVar11 < 0)) goto LAB_1400016ea;
                        *(byte *)((longlong)&pFVar9->_ptr + (longlong)&local_res10->_ptr) =
                             (char)iVar13 << 4 | (byte)iVar11;
                        pFVar9 = (FILE *)((longlong)&pFVar9->_ptr + 1);
                      } while (pFVar9 < in_R9);
                    }
                  }
                  pFVar9 = (FILE *)((ulonglong)uVar7 & 0xff);
                  in_R9 = local_res10;
                  _Count = FUN_140001290((byte)uVar5,(byte)uVar6,(byte)uVar7,local_res10,
                                         (ulonglong)pFVar16,local_res18);
                  if (_Count != 0) {
                    in_R9 = (FILE *)__acrt_iob_func(1);
                    fwrite(pbVar8,1,_Count,in_R9);
                    goto LAB_1400016df;
                  }
                }
              }
            }
          }
        }
LAB_1400016ea:
        FUN_140001a70("ERR line %lu\n",(ulonglong)pcVar17 & 0xffffffff,pFVar9,in_R9);
        pcVar14 = (char *)0x2;
        break;
      }
LAB_14000147b:
      if (pcVar14 != pcVar10) goto LAB_140001481;
LAB_1400016df:
      pcVar10 = pcVar15;
      pcVar14 = (char *)0x0;
    } while (pcVar15 < pcVar2);
  }
  free(_Memory);
  free(local_res18);
  free(local_res10);
  return pcVar14;
}

// ---- 0x140001790 FUN_140001790 (size=732) ----

char * FUN_140001790(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  char *pcVar3;
  void *_Memory;
  void *_Memory_00;
  ulonglong uVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  byte local_res8 [16];
  char *local_res18;
  char *local_res20;
  longlong local_48 [2];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if (param_1 != 2) {
LAB_140001a50:
    puts("ERR usage");
    return (char *)0x2;
  }
  pcVar8 = (char *)0x0;
  pcVar3 = pcVar8;
  while (pcVar5 = pcVar3 + 1, pcVar7 = pcVar8,
        pcVar3[*(longlong *)(param_2 + 8)] == pcVar3[0x1400032b8]) {
    pcVar3 = pcVar5;
    if (pcVar5 == (char *)0x4) {
      pcVar3 = FUN_1400013a0();
      return pcVar3;
    }
  }
  do {
    pcVar3 = pcVar7 + 1;
    if (pcVar7[*(longlong *)(param_2 + 8)] != pcVar7[0x1400032bc]) goto LAB_140001a50;
    pcVar7 = pcVar3;
  } while (pcVar3 != (char *)0x4);
  local_res18 = (char *)0x0;
  _Memory = FUN_140001ad0((size_t *)&local_res18);
  _Memory_00 = malloc(0x10000);
  pcVar3 = local_res18;
  if ((_Memory == (void *)0x0) || (_Memory_00 == (void *)0x0)) {
    free(_Memory);
    free(_Memory_00);
    puts("ERR mem");
    return (char *)0x3;
  }
  pcVar7 = pcVar8;
  pcVar5 = pcVar8;
  if (local_res18 != (char *)0x0) {
    do {
      local_48[0] = 0;
      local_res20 = (char *)0x0;
      local_res18 = (char *)((ulonglong)local_res18 & 0xffffffffffffff00);
      local_res8[0] = 0;
      uVar4 = FUN_1400010c0((byte *)((longlong)_Memory + (longlong)pcVar7),
                            (longlong)pcVar3 - (longlong)pcVar7,local_48,(byte *)&local_res18,
                            local_res8,_Memory_00,(ulonglong *)&local_res20);
      iVar1 = (int)uVar4;
      if (iVar1 != 0) {
        pcVar3 = "ERR type";
        if (iVar1 != 2) {
          pcVar3 = "ERR hdr";
        }
        if (iVar1 == 3) {
          pcVar3 = "ERR trunc";
          pcVar5 = (char *)0x4;
        }
        else if (iVar1 == 4) {
          pcVar3 = "ERR crc";
          pcVar5 = (char *)0x3;
        }
        else if (iVar1 == 5) {
          pcVar3 = "ERR len";
          pcVar5 = (char *)(uVar4 & 0xffffffff);
        }
        else {
          pcVar5 = (char *)0x2;
        }
        puts(pcVar3);
        break;
      }
      uVar4 = (ulonglong)local_res8[0];
      pcVar5 = local_res20;
      FUN_140001a70("type=%u flags=%u len=%zu data=",(ulonglong)local_res18 & 0xff,uVar4,local_res20
                   );
      if (local_res20 == (char *)0x0) {
        putchar(0x2d);
      }
      else {
        pcVar6 = pcVar8;
        if (local_res20 != (char *)0x0) {
          do {
            FUN_140001a70(&DAT_1400032b0,
                          (ulonglong)*(byte *)((longlong)_Memory_00 + (longlong)pcVar6),uVar4,pcVar5
                         );
            pcVar6 = pcVar6 + 1;
          } while (pcVar6 < local_res20);
        }
      }
      putchar(10);
      pcVar7 = pcVar7 + local_48[0];
      pcVar5 = (char *)0x0;
    } while (pcVar7 < pcVar3);
  }
  free(_Memory);
  free(_Memory_00);
  return pcVar5;
}

// ---- 0x140001A70 FUN_140001a70 (size=85) ----

void FUN_140001a70(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001390();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001AD0 FUN_140001ad0 (size=173) ----

void * FUN_140001ad0(size_t *param_1)

{
  void *_Memory;
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t _NewSize;
  size_t sVar3;
  
  _NewSize = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory == (void *)0x0) {
    return (void *)0x0;
  }
  sVar3 = 0;
  do {
    pvVar1 = _Memory;
    if (sVar3 == _NewSize) {
      _NewSize = _NewSize * 2;
      pvVar1 = realloc(_Memory,_NewSize);
      if (pvVar1 == (void *)0x0) {
        free(_Memory);
        return (void *)0x0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar2 = fread((void *)((longlong)pvVar1 + sVar3),1,_NewSize - sVar3,_File);
    sVar3 = sVar3 + sVar2;
    _Memory = pvVar1;
  } while (sVar2 != 0);
  *param_1 = sVar3;
  return pvVar1;
}

// ---- 0x140001B80 FUN_140001b80 (size=182) ----

void FUN_140001b80(void)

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
  uVar5 = FUN_1400020f0();
  _set_fmode((int)uVar5);
  uVar5 = FUN_1400020e4();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002220();
    atexit(FUN_14000225c);
    uVar7 = FUN_1400020e8();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400020f8();
      bVar2 = FUN_140002134();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_1400020e4);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_1400020e4();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002108();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400020e4();
      uVar5 = thunk_FUN_1400020e4();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002150(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001C38 FUN_140001c38 (size=16) ----

undefined8 FUN_140001c38(void)

{
  FUN_140002118();
  return 0;
}

// ---- 0x140001C48 FUN_140001c48 (size=25) ----

void FUN_140001c48(void)

{
  ulonglong uVar1;
  
  FUN_1400021b4();
  uVar1 = FUN_1400020e4();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001C64 __scrt_common_main_seh (size=346) ----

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
  char *pcVar9;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar10;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002150(7);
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
      plVar6 = (longlong *)FUN_140002140();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002148();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      pcVar9 = FUN_140001790(*puVar8,lVar1);
      iVar4 = (int)pcVar9;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return (ulonglong)pcVar9 & 0xffffffff;
      }
      goto LAB_140001dd0;
    }
  }
  FUN_140002150(7);
LAB_140001dd0:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140001DE0 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140001DF4 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001e22:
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
      if (bVar2) goto LAB_140001e22;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001E30 __scrt_initialize_crt (size=58) ----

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
  cVar1 = FUN_140002108();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002108();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002108();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001E6C __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002150(5);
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

// ---- 0x140001EF8 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001f85) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001f6e;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001f6e:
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

// ---- 0x140001F90 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140001FB4 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400040b0 == '\0') || (param_2 == '\0')) {
    FUN_140002108();
    FUN_140002108();
  }
  return 1;
}

// ---- 0x140001FE0 _onexit (size=58) ----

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

// ---- 0x14000201C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002034 __security_init_cookie (size=175) ----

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

// ---- 0x1400020E4 FUN_1400020e4 (size=3) ----

undefined8 FUN_1400020e4(void)

{
  return 0;
}

// ---- 0x1400020E8 FUN_1400020e8 (size=6) ----

undefined8 FUN_1400020e8(void)

{
  return 1;
}

// ---- 0x1400020F0 FUN_1400020f0 (size=6) ----

undefined8 FUN_1400020f0(void)

{
  return 0x4000;
}

// ---- 0x1400020F8 FUN_1400020f8 (size=14) ----

void FUN_1400020f8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400020ff. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040f0);
  return;
}

// ---- 0x140002108 FUN_140002108 (size=3) ----

undefined1 FUN_140002108(void)

{
  return 1;
}

// ---- 0x14000210C _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002110 FUN_140002110 (size=8) ----

undefined * FUN_140002110(void)

{
  return &DAT_140004100;
}

// ---- 0x140002118 FUN_140002118 (size=27) ----

void FUN_140002118(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001390();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002110();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002134 FUN_140002134 (size=12) ----

bool FUN_140002134(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x140002140 FUN_140002140 (size=8) ----

undefined * FUN_140002140(void)

{
  return &DAT_140004128;
}

// ---- 0x140002148 FUN_140002148 (size=8) ----

undefined * FUN_140002148(void)

{
  return &DAT_140004120;
}

// ---- 0x140002150 FUN_140002150 (size=5) ----

void FUN_140002150(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002160 __scrt_is_managed_app (size=82) ----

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

// ---- 0x1400021B4 FUN_1400021b4 (size=14) ----

void FUN_1400021b4(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400021bb. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400021c4);
  return;
}

// ---- 0x1400021C4 FUN_1400021c4 (size=90) ----

undefined8 FUN_1400021c4(undefined8 *param_1)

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

// ---- 0x140002220 FUN_140002220 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002220(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003750; puVar1 < &DAT_140003750; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000225C FUN_14000225c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000225c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003760; puVar1 < &DAT_140003760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002298 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002383) */
/* WARNING: Removing unreachable block (ram,0x000140002373) */
/* WARNING: Removing unreachable block (ram,0x00014000234e) */
/* WARNING: Removing unreachable block (ram,0x0001400022d2) */
/* WARNING: Removing unreachable block (ram,0x0001400022b0) */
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

// ---- 0x140002534 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x140002600 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002600. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002626 FUN_140002626 (size=29) ----

void FUN_140002626(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002644 FUN_140002644 (size=23) ----

bool FUN_140002644(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
