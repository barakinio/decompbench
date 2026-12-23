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
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p05_exc / B4

## File
- binary: `p05_exc.exe`
- sha256: `2f7c7df7fe48cbc31c5f70c6a6284cee82dd044cb1a92901bf1ae25d5bd75027`
- size: 12288 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1B30 (VA 0x140001B30)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x147C | 0x1600 | 5.986 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xF54 | 0x1000 | 4.110 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x110 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x1C8 | 0x200 | 3.506 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x30 | 0x200 | 0.701 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `longjmp`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `__intrinsic_setjmp`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `__acrt_iob_func`, `_set_fmode`, `fread`, `__stdio_common_vfprintf`, `puts`, `__p__commode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `_set_new_mode`, `free`, `malloc`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_initialize_narrow_environment`, `_configure_narrow_argv`, `_set_app_type`, `_initterm_e`, `_seh_filter_exe`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `exit`, `_initterm`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`, `_get_initial_narrow_environment`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140004000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140003220, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

117 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `h;` |
| 0x140003048 | .rdata | ascii | `(<` |
| 0x140003050 | .rdata | ascii | `@<` |
| 0x140003058 | .rdata | ascii | `V<` |
| 0x140003060 | .rdata | ascii | `4?` |
| 0x140003068 | .rdata | ascii | `J?` |
| 0x1400030C0 | .rdata | ascii | `.=` |
| 0x1400030D8 | .rdata | ascii | `~=` |
| 0x140003128 | .rdata | ascii | `r=` |
| 0x140003130 | .rdata | ascii | `>>` |
| 0x140003138 | .rdata | ascii | `Z>` |
| 0x140003140 | .rdata | ascii | `v>` |
| 0x140003148 | .rdata | ascii | `P=` |
| 0x140003180 | .rdata | ascii | `.>` |
| 0x1400031A0 | .rdata | ascii | ` $` |
| 0x1400031A8 | .rdata | ascii | `@$` |
| 0x1400031B0 | .rdata | ascii | `@$` |
| 0x140003260 | .rdata | ascii | `depth` |
| 0x140003268 | .rdata | ascii | `syntax` |
| 0x140003270 | .rdata | ascii | `range` |
| 0x140003278 | .rdata | ascii | `fault` |
| 0x140003280 | .rdata | ascii | `div0` |
| 0x140003288 | .rdata | ascii | `ERR mem` |
| 0x140003290 | .rdata | ascii | `%ld` |
| 0x140003298 | .rdata | ascii | `ERR %s %ld` |
| 0x140003330 | .rdata | ascii | ` 2` |
| 0x140003360 | .rdata | ascii | `H2` |
| 0x1400034A8 | .rdata | ascii | `u!` |
| 0x1400034B4 | .rdata | ascii | `6"` |
| 0x1400034CC | .rdata | ascii | `l#` |
| 0x1400034D4 | .rdata | ascii | `F$` |
| 0x1400037B8 | .rdata | ascii | `!T` |
| 0x1400037E7 | .rdata | ascii | `Pl#` |
| 0x14000380C | .rdata | ascii | `!!` |
| 0x140003810 | .rdata | ascii | `!T` |
| 0x1400038B4 | .rdata | ascii | `F$` |
| 0x1400038C4 | .rdata | ascii | `F$` |
| 0x1400038EC | .rdata | ascii | `d$` |
| 0x140003954 | .rdata | ascii | `t<` |
| 0x140003958 | .rdata | ascii | `@0` |
| 0x14000395C | .rdata | ascii | `0;` |
| 0x14000396C | .rdata | ascii | `X1` |
| 0x140003970 | .rdata | ascii | `P:` |
| 0x140003980 | .rdata | ascii | `x0` |
| 0x1400039AC | .rdata | ascii | `x:` |
| 0x1400039D8 | .rdata | ascii | `h;` |
| 0x140003A20 | .rdata | ascii | `(<` |
| 0x140003A28 | .rdata | ascii | `@<` |
| 0x140003A30 | .rdata | ascii | `V<` |
| 0x140003A38 | .rdata | ascii | `4?` |
| 0x140003A40 | .rdata | ascii | `J?` |
| 0x140003A98 | .rdata | ascii | `.=` |
| 0x140003AB0 | .rdata | ascii | `~=` |
| 0x140003B00 | .rdata | ascii | `r=` |
| 0x140003B08 | .rdata | ascii | `>>` |
| 0x140003B10 | .rdata | ascii | `Z>` |
| 0x140003B18 | .rdata | ascii | `v>` |
| 0x140003B20 | .rdata | ascii | `P=` |
| 0x140003B58 | .rdata | ascii | `.>` |
| 0x140003B6A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003B84 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003B9A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003BB0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003BCA | .rdata | ascii | `InitializeSListHead` |
| 0x140003BE0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003BFE | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C10 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C20 | .rdata | ascii | `longjmp` |
| 0x140003C2A | .rdata | ascii | `__C_specific_handler` |
| 0x140003C42 | .rdata | ascii | `__current_exception` |
| 0x140003C58 | .rdata | ascii | `__current_exception_context` |
| 0x140003C74 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003C88 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003C9A | .rdata | ascii | `realloc` |
| 0x140003CA4 | .rdata | ascii | `puts` |
| 0x140003CAC | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003CC6 | .rdata | ascii | `free` |
| 0x140003CCE | .rdata | ascii | `fread` |
| 0x140003CD6 | .rdata | ascii | `malloc` |
| 0x140003CE0 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003CEE | .rdata | utf16 | `eB` |
| 0x140003CF2 | .rdata | ascii | `_set_app_type` |
| 0x140003D02 | .rdata | ascii | `__setusermatherr` |
| 0x140003D16 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D30 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003D52 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003D70 | .rdata | utf16 | `t6` |
| 0x140003D74 | .rdata | ascii | `_initterm` |
| 0x140003D7C | .rdata | utf16 | `m7` |
| 0x140003D80 | .rdata | ascii | `_initterm_e` |
| 0x140003D8A | .rdata | utf16 | `eU` |
| 0x140003D8E | .rdata | ascii | `exit` |
| 0x140003D96 | .rdata | ascii | `_exit` |
| 0x140003D9A | .rdata | utf16 | `tT` |
| 0x140003D9E | .rdata | ascii | `_set_fmode` |
| 0x140003DAC | .rdata | ascii | `__p___argc` |
| 0x140003DBA | .rdata | ascii | `__p___argv` |
| 0x140003DC8 | .rdata | ascii | `_cexit` |
| 0x140003DD2 | .rdata | ascii | `_c_exit` |
| 0x140003DD8 | .rdata | utf16 | `t=` |
| 0x140003DDC | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E0A | .rdata | ascii | `_configthreadlocale` |
| 0x140003E20 | .rdata | ascii | `_set_new_mode` |
| 0x140003E30 | .rdata | ascii | `__p__commode` |
| 0x140003E40 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003E5C | .rdata | ascii | `_register_onexit_function` |
| 0x140003E78 | .rdata | ascii | `_crt_atexit` |
| 0x140003E82 | .rdata | utf16 | `tg` |
| 0x140003E86 | .rdata | ascii | `terminate` |
| 0x140003E90 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003EB0 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003ED0 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003EF2 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003F12 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003F36 | .rdata | ascii | `__intrinsic_setjmp` |
| 0x140003F4C | .rdata | ascii | `memcpy` |
| 0x140004041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  683b0000 00000000 823b0000 00000000
140003010  983b0000 00000000 ae3b0000 00000000
140003020  c83b0000 00000000 de3b0000 00000000
140003030  fc3b0000 00000000 00000000 00000000
140003040  1e3c0000 00000000 283c0000 00000000
140003050  403c0000 00000000 563c0000 00000000
140003060  343f0000 00000000 4a3f0000 00000000
140003070  00000000 00000000 983c0000 00000000
140003080  1e3e0000 00000000 c43c0000 00000000
140003090  d43c0000 00000000 00000000 00000000
1400030A0  083e0000 00000000 00000000 00000000
1400030B0  003d0000 00000000 00000000 00000000
1400030C0  2e3d0000 00000000 143d0000 00000000
1400030D0  f03c0000 00000000 7e3d0000 00000000
1400030E0  de3c0000 00000000 943d0000 00000000
1400030F0  843e0000 00000000 aa3d0000 00000000
140003100  b83d0000 00000000 c63d0000 00000000
140003110  d03d0000 00000000 da3d0000 00000000
140003120  8c3d0000 00000000 723d0000 00000000
140003130  3e3e0000 00000000 5a3e0000 00000000
140003140  763e0000 00000000 503d0000 00000000
140003150  00000000 00000000 863c0000 00000000
140003160  9c3d0000 00000000 cc3c0000 00000000
140003170  aa3c0000 00000000 a23c0000 00000000
140003180  2e3e0000 00000000 00000000 00000000
140003190  801e0040 01000000 801e0040 01000000
1400031A0  20240040 01000000 40240040 01000000
1400031B0  40240040 01000000 00000000 00000000
1400031C0  00240040 01000000 00000000 00000000
1400031D0  90190040 01000000 00000000 00000000
1400031E0  00000000 00000000 c0180040 01000000
1400031F0  80190040 01000000 00000000 00000000
140003200  00000000 00000000 00000000 00000000
140003210  00000000 00000000 00000000 00000000
140003220  c0180000 80190000 90190000 301b0000
140003230  501b0000 501e0000 801e0000 401f0000
140003240  e01f0000 00240000 38150000 00000000
140003250  ffffffff ffffffff ffffffff ffffffff
140003260  64657074 68000000 73796e74 61780000
140003270  72616e67 65000000 6661756c 74000000
140003280  64697630 00000000 45525220 6d656d00
140003290  256c640a 00000000 45525220 25732025
1400032A0  6c640a00 00000000 00000000 00000000
1400032B0  40010000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 00000000 00000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 00400040 01000000
140003310  00000000 00000000 00000000 00000000
140003320  90310040 01000000 a0310040 01000000
140003330  20320040 01000000 0a000000 00000000
140003340  00750100 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  48320040 01000000 01000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  80340040 01000000 00000000 00000000
1400033C0  00000000 00000000 98310040 01000000
1400033D0  a8310040 01000000 b0310040 01000000
1400033E0  b8310040 01000000 c0310040 01000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  18000000 03800380 98340000 24000000
140003490  bc340000 20000000 7e180000 651b0000
1400034A0  7b1b0000 0b1d0000 75210000 84210000
1400034B0  e6210000 36220000 8b220000 00100000
1400034C0  90080000 c0180000 100a0000 6c230000
1400034D0  83000000 46240000 36000000 00000000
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
140003790  00000000 00000000 00000000 00000000
1400037A0  01040100 04420000 010a0400 0a340700
1400037B0  0a320670 01210700 21540a00 0a4206e0
1400037C0  04700360 02300000 01190600 19740600
1400037D0  0a340700 0a320660 19250600 14013300
1400037E0  05700460 03300250 6c230000 80010000
1400037F0  011b0400 1b521770 16601530 010a0500
140003800  0a8206c0 04700360 02300000 21210600
140003810  21540800 0df40600 05e40700 c0160000
140003820  41170000 fc370000 21000000 c0160000
140003830  41170000 fc370000 21000600 00f40600
140003840  00e40700 00540800 c0160000 41170000
140003850  fc370000 21000400 00f40600 00e40700
140003860  c0160000 41170000 fc370000 09000000
140003870  d0220000 01000000 7c180000 85180000
140003880  01000000 85180000 01000000 01060200
140003890  06320230 090f0600 0f640900 0f340800
1400038A0  0f520b70 d0220000 02000000 d5190000
1400038B0  da1a0000 46240000 da1a0000 0e1b0000
1400038C0  201b0000 46240000 da1a0000 01060200
1400038D0  06320250 09040100 04220000 d0220000
1400038E0  01000000 631c0000 ed1c0000 64240000
1400038F0  ed1c0000 01020100 02500000 010d0400
140003900  0d340a00 0d520650 010a0400 0a340600
140003910  0a320670 01140800 14640700 14540600
140003920  14340500 14121070 01000000 00000000
140003930  01000000 d8390000 00000000 00000000
140003940  103c0000 00300000 183a0000 00000000
140003950  00000000 743c0000 40300000 303b0000
140003960  00000000 00000000 903e0000 58310000
140003970  503a0000 00000000 00000000 b03e0000
140003980  78300000 983a0000 00000000 00000000
140003990  d03e0000 c0300000 883a0000 00000000
1400039A0  00000000 f23e0000 b0300000 783a0000
1400039B0  00000000 00000000 123f0000 a0300000
1400039C0  00000000 00000000 00000000 00000000
1400039D0  00000000 00000000 683b0000 00000000
1400039E0  823b0000 00000000 983b0000 00000000
1400039F0  ae3b0000 00000000 c83b0000 00000000
140003A00  de3b0000 00000000 fc3b0000 00000000
140003A10  00000000 00000000 1e3c0000 00000000
140003A20  283c0000 00000000 403c0000 00000000
140003A30  563c0000 00000000 343f0000 00000000
140003A40  4a3f0000 00000000 00000000 00000000
140003A50  983c0000 00000000 1e3e0000 00000000
140003A60  c43c0000 00000000 d43c0000 00000000
140003A70  00000000 00000000 083e0000 00000000
140003A80  00000000 00000000 003d0000 00000000
140003A90  00000000 00000000 2e3d0000 00000000
140003AA0  143d0000 00000000 f03c0000 00000000
140003AB0  7e3d0000 00000000 de3c0000 00000000
140003AC0  943d0000 00000000 843e0000 00000000
140003AD0  aa3d0000 00000000 b83d0000 00000000
140003AE0  c63d0000 00000000 d03d0000 00000000
140003AF0  da3d0000 00000000 8c3d0000 00000000
140003B00  723d0000 00000000 3e3e0000 00000000
140003B10  5a3e0000 00000000 763e0000 00000000
140003B20  503d0000 00000000 00000000 00000000
140003B30  863c0000 00000000 9c3d0000 00000000
140003B40  cc3c0000 00000000 aa3c0000 00000000
140003B50  a23c0000 00000000 2e3e0000 00000000
140003B60  00000000 00000000 80045175 65727950
140003B70  6572666f 726d616e 6365436f 756e7465
140003B80  72004102 47657443 75727265 6e745072
140003B90  6f636573 73496400 45024765 74437572
140003BA0  72656e74 54687265 61644964 00001903
140003BB0  47657453 79737465 6d54696d 65417346
140003BC0  696c6554 696d6500 9903496e 69746961
140003BD0  6c697a65 534c6973 74486561 6400b705
140003BE0  53657455 6e68616e 646c6564 45786365
140003BF0  7074696f 6e46696c 74657200 a4024765
140003C00  744d6f64 756c6548 616e646c 65570000
140003C10  4b45524e 454c3332 2e646c6c 00003900
140003C20  6c6f6e67 6a6d7000 08005f5f 435f7370
140003C30  65636966 69635f68 616e646c 65720000
140003C40  1b005f5f 63757272 656e745f 65786365
140003C50  7074696f 6e001c00 5f5f6375 7272656e
140003C60  745f6578 63657074 696f6e5f 636f6e74
140003C70  65787400 56435255 4e54494d 45313430
140003C80  2e646c6c 00000000 5f5f6163 72745f69
140003C90  6f625f66 756e6300 1a007265 616c6c6f
140003CA0  63009300 70757473 00000300 5f5f7374
140003CB0  64696f5f 636f6d6d 6f6e5f76 66707269
140003CC0  6e746600 18006672 65650000 83006672
140003CD0  65616400 19006d61 6c6c6f63 00004000
140003CE0  5f736568 5f66696c 7465725f 65786500
140003CF0  42005f73 65745f61 70705f74 79706500
140003D00  09005f5f 73657475 7365726d 61746865
140003D10  72720000 18005f63 6f6e6669 67757265
140003D20  5f6e6172 726f775f 61726776 00003300
140003D30  5f696e69 7469616c 697a655f 6e617272
140003D40  6f775f65 6e766972 6f6e6d65 6e740000
140003D50  28005f67 65745f69 6e697469 616c5f6e
140003D60  6172726f 775f656e 7669726f 6e6d656e
140003D70  74003600 5f696e69 74746572 6d003700
140003D80  5f696e69 74746572 6d5f6500 55006578
140003D90  69740000 23005f65 78697400 54005f73
140003DA0  65745f66 6d6f6465 00000400 5f5f705f
140003DB0  5f5f6172 67630000 05005f5f 705f5f5f
140003DC0  61726776 00001600 5f636578 69740000
140003DD0  15005f63 5f657869 74003d00 5f726567
140003DE0  69737465 725f7468 72656164 5f6c6f63
140003DF0  616c5f65 78655f61 74657869 745f6361
140003E00  6c6c6261 636b0000 08005f63 6f6e6669
140003E10  67746872 6561646c 6f63616c 65001600
140003E20  5f736574 5f6e6577 5f6d6f64 65000100
140003E30  5f5f705f 5f636f6d 6d6f6465 00003400
140003E40  5f696e69 7469616c 697a655f 6f6e6578
140003E50  69745f74 61626c65 00003c00 5f726567
140003E60  69737465 725f6f6e 65786974 5f66756e
140003E70  6374696f 6e001e00 5f637274 5f617465
140003E80  78697400 67007465 726d696e 61746500
140003E90  6170692d 6d732d77 696e2d63 72742d73
140003EA0  7464696f 2d6c312d 312d302e 646c6c00
140003EB0  6170692d 6d732d77 696e2d63 72742d68
140003EC0  6561702d 6c312d31 2d302e64 6c6c0000
140003ED0  6170692d 6d732d77 696e2d63 72742d72
140003EE0  756e7469 6d652d6c 312d312d 302e646c
140003EF0  6c006170 692d6d73 2d77696e 2d637274
140003F00  2d6d6174 682d6c31 2d312d30 2e646c6c
140003F10  00006170 692d6d73 2d77696e 2d637274
140003F20  2d6c6f63 616c652d 6c312d31 2d302e64
140003F30  6c6c0000 1d005f5f 696e7472 696e7369
140003F40  635f7365 746a6d70 00003c00 6d656d63
140003F50  70790000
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
140003328 -> 1400031A0 " $"  20320040 01000000
1400033D0 -> 1400031A8 "@$"  b0310040 01000000
1400033D8 -> 1400031B0 "@$"  b8310040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400017A5  dec rdx
1400017A8  sub rdx,rax
1400017AB  lea rcx,[rdi+rax]
1400017AF  lea rax,[rsp+0000000000000080h]
1400017B7  lea r9,[rsp+78h]
1400017BC  mov qword ptr [rsp+20h],rax
1400017C1  lea r8,[rsp+70h]
1400017C6  call 00000001400014D0
1400017CB  mov ebp,eax
1400017CD  test eax,eax
1400017CF  jne 0000000140001808
1400017D1  mov edx,dword ptr [rsp+70h]
1400017D5  lea rcx,[0000000140003290h]
1400017DC  call 0000000140001660

1400017E3  mov rcx,rdi
1400017E6  call qword ptr [0000000140003088h]
1400017EC  lea rcx,[0000000140003288h]
1400017F3  call qword ptr [0000000140003178h]
1400017F9  mov eax,3
1400017FE  add rsp,48h
140001802  pop r12
140001804  pop rdi
140001805  pop rsi
140001806  pop rbx
140001807  ret
140001808  mov r8d,dword ptr [rsp+78h]
14000180D  lea rcx,[0000000140003298h]
140001814  mov rdx,qword ptr [rsp+0000000000000080h]
14000181C  call 0000000140001660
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
 * variant: B4
 * binary_sha256: 2f7c7df7fe48cbc31c5f70c6a6284cee82dd044cb1a92901bf1ae25d5bd75027
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=40) ----

void FUN_140001000(longlong param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined8 *)(param_1 + 0x120) = param_2;
  *(undefined4 *)(param_1 + 300) = param_3;
  *(undefined4 *)(param_1 + 0x128) = param_4;
                    /* WARNING: Subroutine does not return */
  longjmp((_JBTYPE *)(param_1 + 0x20),1);
}

// ---- 0x140001030 FUN_140001030 (size=44) ----

void FUN_140001030(longlong *param_1)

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

// ---- 0x140001060 FUN_140001060 (size=751) ----

ulonglong FUN_140001060(longlong *param_1)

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
    FUN_140001000((longlong)param_1,"depth",4,(int)uVar7);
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
            uVar5 = FUN_140001440(param_1);
            uVar7 = param_1[2];
            uVar3 = param_1[1];
            if (uVar3 <= uVar7) goto LAB_140001336;
            goto LAB_140001230;
          }
          if (cVar1 == '+') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_140001060(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return uVar7;
          }
          if (cVar1 == '-') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_140001060(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return (ulonglong)(uint)-(int)uVar7;
          }
          if (cVar1 != '@') {
            uVar9 = (undefined4)uVar7;
            if (9 < (byte)(cVar1 - 0x30U)) {
              *(int *)(param_1 + 3) = iVar2;
              FUN_140001000((longlong)param_1,"syntax",2,uVar9);
              pcVar4 = (code *)swi(3);
              uVar7 = (*pcVar4)();
              return uVar7;
            }
            uVar5 = 0;
            while (cVar1 = *(char *)(uVar7 + *param_1), (byte)(cVar1 - 0x30U) < 10) {
              uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
              if (0xffff < uVar5) {
                *(int *)(param_1 + 3) = iVar2;
                FUN_140001000((longlong)param_1,"range",6,uVar9);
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
            goto LAB_14000126b;
          }
          local_res8[0] = 0;
          param_1[2] = uVar7 + 1;
          plVar8 = param_1;
          FUN_140001030(param_1);
          uVar7 = param_1[2];
          uVar9 = (undefined4)uVar7;
          if (((ulonglong)param_1[1] <= uVar7) || (9 < (byte)(*(char *)(uVar7 + *param_1) - 0x30U)))
          {
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            FUN_140001000((longlong)plVar8,"syntax",2,uVar9);
            pcVar4 = (code *)swi(3);
            uVar7 = (*pcVar4)();
            return uVar7;
          }
          uVar5 = 0;
          goto LAB_140001172;
        }
        break;
      }
      uVar7 = uVar7 + 1;
      param_1[2] = uVar7;
    } while (uVar7 < uVar3);
  }
  *(int *)(param_1 + 3) = iVar2;
  FUN_140001000((longlong)param_1,"syntax",2,(int)uVar7);
  pcVar4 = (code *)swi(3);
  uVar7 = (*pcVar4)();
  return uVar7;
LAB_140001230:
  cVar1 = *(char *)(*param_1 + uVar7);
  if ((cVar1 != ' ') && (cVar1 != '\t')) {
    if ((uVar7 < uVar3) && (*(char *)(uVar7 + *param_1) == ')')) {
      param_1[2] = uVar7 + 1;
LAB_14000126b:
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      return (ulonglong)uVar5;
    }
    goto LAB_140001336;
  }
  uVar7 = uVar7 + 1;
  param_1[2] = uVar7;
  if (uVar3 <= uVar7) {
LAB_140001336:
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_140001000((longlong)param_1,"syntax",2,(int)uVar7);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  goto LAB_140001230;
  while( true ) {
    uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
    if (0xffff < uVar5) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_140001000((longlong)param_1,"range",6,uVar9);
      pcVar4 = (code *)swi(3);
      uVar7 = (*pcVar4)();
      return uVar7;
    }
    uVar7 = uVar7 + 1;
    param_1[2] = uVar7;
    if ((ulonglong)param_1[1] <= uVar7) break;
LAB_140001172:
    cVar1 = *(char *)(uVar7 + *param_1);
    if (9 < (byte)(cVar1 - 0x30U)) break;
  }
  uVar6 = FUN_140001860(uVar5,local_res8);
  if ((int)uVar6 == 0) {
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_140001000((longlong)param_1,"fault",5,uVar9);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + -1;
  return (ulonglong)local_res8[0];
}

// ---- 0x140001350 FUN_140001350 (size=238) ----

ulonglong FUN_140001350(longlong *param_1)

{
  char cVar1;
  byte bVar2;
  code *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  ulonglong uVar7;
  int iVar8;
  
  uVar4 = FUN_140001060(param_1);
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
          uVar5 = FUN_140001060(param_1);
          iVar6 = (int)uVar5;
          if (bVar2 != 0x2a) break;
          uVar4 = (ulonglong)(uint)(iVar8 * iVar6);
        }
        if (iVar6 == 0) {
          FUN_140001000((longlong)param_1,&DAT_140003280,3,(int)uVar7);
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

// ---- 0x140001440 FUN_140001440 (size=138) ----

int FUN_140001440(longlong *param_1)

{
  char cVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  
  uVar4 = FUN_140001350(param_1);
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
    uVar4 = FUN_140001350(param_1);
    iVar3 = (int)uVar4;
    if (cVar1 != '+') {
      iVar3 = -(int)uVar4;
    }
    uVar4 = (ulonglong)(uint)(iVar6 + iVar3);
  }
  return iVar6;
}

// ---- 0x1400014D0 FUN_1400014d0 (size=378) ----

void FUN_1400014d0(longlong param_1,ulonglong param_2,int *param_3,undefined4 *param_4,
                  undefined8 *param_5)

{
  char cVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  undefined1 auStack_1b8 [32];
  undefined4 *local_198;
  undefined8 *local_190;
  int *local_188;
  longlong local_178;
  ulonglong local_170;
  ulonglong local_168;
  undefined4 local_160;
  undefined1 local_158 [256];
  undefined8 local_58;
  undefined8 local_50;
  int local_48;
  ulonglong local_38;
  
  local_38 = DAT_140004000 ^ (ulonglong)auStack_1b8;
  local_190 = param_5;
  local_168 = 0;
  local_160 = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_198 = param_4;
  local_188 = param_3;
  local_178 = param_1;
  local_170 = param_2;
  iVar4 = __intrinsic_setjmp(local_158,auStack_1b8);
  if (iVar4 == 0) {
    uVar5 = FUN_140001350(&local_178);
    uVar5 = uVar5 & 0xffffffff;
    while (iVar4 = (int)uVar5, local_168 < local_170) {
      do {
        if ((*(char *)(local_168 + local_178) != ' ') && (*(char *)(local_168 + local_178) != '\t'))
        break;
        local_168 = local_168 + 1;
      } while (local_168 < local_170);
      if ((local_170 <= local_168) ||
         (cVar1 = *(char *)(local_168 + local_178), (cVar1 - 0x2bU & 0xfd) != 0)) break;
      local_168 = local_168 + 1;
      uVar5 = FUN_140001350(&local_178);
      iVar3 = (int)uVar5;
      if (cVar1 != '+') {
        iVar3 = -(int)uVar5;
      }
      uVar5 = (ulonglong)(uint)(iVar4 + iVar3);
    }
    for (; (local_168 < local_170 &&
           ((*(char *)(local_168 + local_178) == ' ' || (*(char *)(local_168 + local_178) == '\t')))
           ); local_168 = local_168 + 1) {
    }
    local_48 = iVar4;
    if (local_168 != local_170) {
      FUN_140001000((longlong)&local_178,"syntax",2,(int)local_168);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    *local_188 = iVar4;
    *local_198 = 0;
    *local_190 = 0;
  }
  else {
    *local_198 = (undefined4)local_50;
    *local_190 = local_58;
  }
  FUN_1400018a0(local_38 ^ (ulonglong)auStack_1b8);
  return;
}

// ---- 0x140001650 FUN_140001650 (size=8) ----

undefined * FUN_140001650(void)

{
  return &DAT_140004108;
}

// ---- 0x140001660 FUN_140001660 (size=85) ----

void FUN_140001660(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001650();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x1400016C0 FUN_1400016c0 (size=416) ----

size_t FUN_1400016c0(void)

{
  uint uVar1;
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  size_t sVar5;
  size_t sVar6;
  ulonglong uVar7;
  uint *puVar8;
  uint *puVar9;
  uint local_res8 [2];
  uint local_res10 [2];
  undefined8 local_res18 [2];
  
  sVar6 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    uVar3 = 0;
    sVar5 = uVar3;
    do {
      _Memory_00 = _Memory;
      if (sVar5 == sVar6) {
        sVar6 = sVar6 * 2;
        _Memory_00 = realloc(_Memory,sVar6);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_1400017ec;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar2 = fread((void *)((longlong)_Memory_00 + sVar5),1,sVar6 - sVar5,_File);
      sVar5 = sVar5 + sVar2;
      _Memory = _Memory_00;
    } while (sVar2 != 0);
    if (_Memory_00 != (void *)0x0) {
      sVar6 = uVar3;
      sVar2 = uVar3;
      if (sVar5 != 0) {
        do {
          local_res8[0] = 0;
          local_res10[0] = 0;
          local_res18[0] = 0;
          for (uVar4 = uVar3; (uVar4 < sVar5 && (*(char *)((longlong)_Memory_00 + uVar4) != '\n'));
              uVar4 = uVar4 + 1) {
          }
          uVar7 = uVar4 + 1;
          if (sVar5 <= uVar4) {
            uVar7 = uVar4;
          }
          if ((uVar3 < uVar4) && (*(char *)((longlong)_Memory_00 + (uVar4 - 1)) == '\r')) {
            uVar4 = uVar4 - 1;
          }
          puVar9 = local_res10;
          puVar8 = local_res8;
          uVar1 = FUN_1400014d0((longlong)_Memory_00 + uVar3,uVar4 - uVar3,(int *)puVar8,puVar9,
                                local_res18);
          if (uVar1 == 0) {
            FUN_140001660(&DAT_140003290,(ulonglong)local_res8[0],puVar8,puVar9);
          }
          else {
            FUN_140001660("ERR %s %ld\n",local_res18[0],(ulonglong)local_res10[0],puVar9);
            if ((int)sVar6 == 0) {
              sVar6 = 1;
              sVar2 = (size_t)uVar1;
            }
          }
          uVar3 = uVar7;
        } while (uVar7 < sVar5);
      }
      free(_Memory_00);
      return sVar2;
    }
  }
LAB_1400017ec:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001860 FUN_140001860 (size=37) ----

undefined8 FUN_140001860(uint param_1,byte *param_2)

{
  if (param_1 < 0x40) {
    *param_2 = (char)param_1 * -0x1b + 0xbU & 0x3f;
  }
  else {
    *param_2 = bRam0000000000000000;
  }
  return 1;
}

// ---- 0x1400018A0 FUN_1400018a0 (size=30) ----

void FUN_1400018a0(longlong param_1)

{
  if ((param_1 == DAT_140004000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001b50();
  return;
}

// ---- 0x1400018C0 FUN_1400018c0 (size=182) ----

void FUN_1400018c0(void)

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
  uVar5 = FUN_140001e5c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140001e50();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140001f9c();
    atexit(FUN_140001fe0);
    uVar7 = FUN_140001e54();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140001e64();
      bVar2 = FUN_140001ea8();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140001e50);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140001e50();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140001e74();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140001e50();
      uVar5 = thunk_FUN_140001e50();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140001ec4(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001980 FUN_140001980 (size=16) ----

undefined8 FUN_140001980(void)

{
  FUN_140001e8c();
  return 0;
}

// ---- 0x140001990 FUN_140001990 (size=25) ----

void FUN_140001990(void)

{
  ulonglong uVar1;
  
  FUN_140001f28();
  uVar1 = FUN_140001e50();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400019AC FUN_1400019ac (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_1400019ac(void)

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
  uVar4 = FUN_140001b94(1);
  if ((char)uVar4 == '\0') {
    FUN_140001ec4(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_140004080 != 1) {
      if (DAT_140004080 == 0) {
        DAT_140004080 = 1;
        iVar3 = _initterm_e(&DAT_1400031e0,&DAT_1400031f8);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031c8,&DAT_1400031d8);
        DAT_140004080 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_140001eb4();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001c5c((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_140001ebc();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001c5c((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      sVar8 = FUN_1400016c0();
      iVar3 = (int)sVar8;
      bVar2 = FUN_140001ed4();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return sVar8 & 0xffffffff;
      }
      goto LAB_140001b18;
    }
  }
  FUN_140001ec4(7);
LAB_140001b18:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001B30 entry (size=18) ----

void entry(void)

{
  FUN_140001d98();
  FUN_1400019ac();
  return;
}

// ---- 0x140001B50 FUN_140001b50 (size=8) ----

void FUN_140001b50(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001B58 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001b86:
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
      if (bVar2) goto LAB_140001b86;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001B94 FUN_140001b94 (size=58) ----

longlong FUN_140001b94(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140004090 = 1;
  }
  FUN_14000201c();
  cVar1 = FUN_140001e74();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140001e74();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140001e74();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001BD0 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140001ec4(5);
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

// ---- 0x140001C5C FUN_140001c5c (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001ce9) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140001c5c(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000208; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002d0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001cd2;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001cd2:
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

// ---- 0x140001CF4 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140001D18 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140004090 == '\0') || (param_2 == '\0')) {
    FUN_140001e74();
    FUN_140001e74();
  }
  return 1;
}

// ---- 0x140001D44 _onexit (size=58) ----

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

// ---- 0x140001D80 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140001D98 FUN_140001d98 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001d98(void)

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

// ---- 0x140001E50 FUN_140001e50 (size=3) ----

undefined8 FUN_140001e50(void)

{
  return 0;
}

// ---- 0x140001E54 FUN_140001e54 (size=6) ----

undefined8 FUN_140001e54(void)

{
  return 1;
}

// ---- 0x140001E5C FUN_140001e5c (size=6) ----

undefined8 FUN_140001e5c(void)

{
  return 0x4000;
}

// ---- 0x140001E64 FUN_140001e64 (size=14) ----

void FUN_140001e64(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001e6b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040d0);
  return;
}

// ---- 0x140001E74 FUN_140001e74 (size=3) ----

undefined1 FUN_140001e74(void)

{
  return 1;
}

// ---- 0x140001E80 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001E84 FUN_140001e84 (size=8) ----

undefined * FUN_140001e84(void)

{
  return &DAT_1400040e0;
}

// ---- 0x140001E8C FUN_140001e8c (size=27) ----

void FUN_140001e8c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001650();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140001e84();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140001EA8 FUN_140001ea8 (size=12) ----

bool FUN_140001ea8(void)

{
  return DAT_14000404c == 0;
}

// ---- 0x140001EB4 FUN_140001eb4 (size=8) ----

undefined * FUN_140001eb4(void)

{
  return &DAT_140004100;
}

// ---- 0x140001EBC FUN_140001ebc (size=8) ----

undefined * FUN_140001ebc(void)

{
  return &DAT_1400040f8;
}

// ---- 0x140001EC4 FUN_140001ec4 (size=5) ----

void FUN_140001ec4(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140001ED4 FUN_140001ed4 (size=82) ----

bool FUN_140001ed4(void)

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

// ---- 0x140001F28 FUN_140001f28 (size=14) ----

void FUN_140001f28(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140001f2f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140001f40);
  return;
}

// ---- 0x140001F40 FUN_140001f40 (size=90) ----

undefined8 FUN_140001f40(undefined8 *param_1)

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

// ---- 0x140001F9C FUN_140001f9c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001f9c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003788; puVar1 < &DAT_140003788; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140001FE0 FUN_140001fe0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001fe0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003798; puVar1 < &DAT_140003798; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000201C FUN_14000201c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002107) */
/* WARNING: Removing unreachable block (ram,0x0001400020f7) */
/* WARNING: Removing unreachable block (ram,0x0001400020d2) */
/* WARNING: Removing unreachable block (ram,0x000140002056) */
/* WARNING: Removing unreachable block (ram,0x000140002034) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000201c(void)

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

// ---- 0x1400022B8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004070 != 0;
}

// ---- 0x14000236C FUN_14000236c (size=29) ----

undefined8 FUN_14000236c(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_14000238c(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x14000238C FUN_14000238c (size=99) ----

void FUN_14000238c(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_1400018a0(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140002420 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002420. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002446 FUN_140002446 (size=29) ----

void FUN_140002446(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002464 FUN_140002464 (size=23) ----

bool FUN_140002464(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
