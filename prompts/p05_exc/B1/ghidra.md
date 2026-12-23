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
- Variant: `B1`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p05_exc / B1

## File
- binary: `p05_exc.exe`
- sha256: `21fbbd105b36ab23bff747b14d7df10007454fa99db0957ba22b1215e5323bcd`
- size: 15360 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1C5C (VA 0x140001C5C)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1A8C | 0x1C00 | 5.997 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x1320 | 0x1400 | 4.094 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x140 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x2D0 | 0x400 | 3.049 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.636 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (8): `longjmp`, `__C_specific_handler`, `__intrinsic_setjmp`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memset`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `__acrt_iob_func`, `__stdio_common_vfprintf`, `_set_fmode`, `puts`, `fread`, `__p__commode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `malloc`, `free`, `_set_new_mode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (21): `_configure_narrow_argv`, `_set_app_type`, `_seh_filter_exe`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `terminate`, `__p___argc`, `_initialize_narrow_environment`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_get_initial_narrow_environment`, `__p___argv`, `_crt_at_quick_exit`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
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

140 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003028 | .rdata | ascii | `.?` |
| 0x140003030 | .rdata | ascii | `L?` |
| 0x140003038 | .rdata | ascii | `^?` |
| 0x140003090 | .rdata | ascii | `v@` |
| 0x140003098 | .rdata | ascii | `l@` |
| 0x1400030A0 | .rdata | ascii | `d@` |
| 0x1400030F8 | .rdata | ascii | ` A` |
| 0x140003100 | .rdata | ascii | `.A` |
| 0x140003108 | .rdata | ascii | `6A` |
| 0x140003110 | .rdata | ascii | `fB` |
| 0x140003118 | .rdata | ascii | `LA` |
| 0x140003128 | .rdata | ascii | `hA` |
| 0x140003130 | .rdata | ascii | `rA` |
| 0x140003138 | .rdata | ascii | `\|A` |
| 0x140003148 | .rdata | ascii | `ZA` |
| 0x140003150 | .rdata | ascii | `PB` |
| 0x140003170 | .rdata | ascii | `*B` |
| 0x140003178 | .rdata | ascii | `BB` |
| 0x140003188 | .rdata | ascii | `(@` |
| 0x140003190 | .rdata | ascii | `J@` |
| 0x140003198 | .rdata | ascii | `>A` |
| 0x1400031A0 | .rdata | ascii | `B@` |
| 0x1400031A8 | .rdata | ascii | `:@` |
| 0x1400031D0 | .rdata | ascii | `0*` |
| 0x1400031D8 | .rdata | ascii | `P*` |
| 0x1400031E0 | .rdata | ascii | `P*` |
| 0x140003250 | .rdata | ascii | `depth` |
| 0x140003258 | .rdata | ascii | `syntax` |
| 0x140003260 | .rdata | ascii | `range` |
| 0x140003268 | .rdata | ascii | `fault` |
| 0x140003270 | .rdata | ascii | `div0` |
| 0x140003278 | .rdata | ascii | `ERR mem` |
| 0x140003280 | .rdata | ascii | `%ld` |
| 0x140003288 | .rdata | ascii | `ERR %s %ld` |
| 0x140003308 | .rdata | ascii | `@P` |
| 0x1400035B4 | .rdata | ascii | `8$` |
| 0x1400035B8 | .rdata | ascii | `P$` |
| 0x1400035E0 | .rdata | ascii | `F(` |
| 0x1400035F8 | .rdata | ascii | `V*` |
| 0x14000395D | .rdata | ascii | `40` |
| 0x140003994 | .rdata | ascii | `!T` |
| 0x140003A08 | .rdata | ascii | `!!` |
| 0x140003A0C | .rdata | ascii | `!T` |
| 0x140003AE0 | .rdata | ascii | `V*` |
| 0x140003AF0 | .rdata | ascii | `V*` |
| 0x140003B38 | .rdata | ascii | `t*` |
| 0x140003C60 | .rdata | ascii | `r?` |
| 0x140003C68 | .rdata | ascii | `@=` |
| 0x140003C78 | .rdata | ascii | `H0` |
| 0x140003C88 | .rdata | ascii | `rB` |
| 0x140003D20 | .rdata | ascii | `.?` |
| 0x140003D28 | .rdata | ascii | `L?` |
| 0x140003D30 | .rdata | ascii | `^?` |
| 0x140003D88 | .rdata | ascii | `v@` |
| 0x140003D90 | .rdata | ascii | `l@` |
| 0x140003D98 | .rdata | ascii | `d@` |
| 0x140003DF0 | .rdata | ascii | ` A` |
| 0x140003DF8 | .rdata | ascii | `.A` |
| 0x140003E00 | .rdata | ascii | `6A` |
| 0x140003E08 | .rdata | ascii | `fB` |
| 0x140003E10 | .rdata | ascii | `LA` |
| 0x140003E20 | .rdata | ascii | `hA` |
| 0x140003E28 | .rdata | ascii | `rA` |
| 0x140003E30 | .rdata | ascii | `\|A` |
| 0x140003E40 | .rdata | ascii | `ZA` |
| 0x140003E48 | .rdata | ascii | `PB` |
| 0x140003E68 | .rdata | ascii | `*B` |
| 0x140003E70 | .rdata | ascii | `BB` |
| 0x140003E80 | .rdata | ascii | `(@` |
| 0x140003E88 | .rdata | ascii | `J@` |
| 0x140003E90 | .rdata | ascii | `>A` |
| 0x140003E98 | .rdata | ascii | `B@` |
| 0x140003EA0 | .rdata | ascii | `:@` |
| 0x140003EBA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003ED4 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003EEA | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003F00 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003F1A | .rdata | ascii | `InitializeSListHead` |
| 0x140003F30 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003F4E | .rdata | ascii | `GetStartupInfoW` |
| 0x140003F60 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003F72 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003F82 | .rdata | ascii | `longjmp` |
| 0x140003F8C | .rdata | ascii | `__C_specific_handler` |
| 0x140003FA4 | .rdata | ascii | `__intrinsic_setjmp` |
| 0x140003FBA | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140003FDA | .rdata | ascii | `__current_exception` |
| 0x140003FF0 | .rdata | ascii | `__current_exception_context` |
| 0x14000400A | .rdata | utf16 | `t>` |
| 0x14000400E | .rdata | ascii | `memset` |
| 0x140004016 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x14000402A | .rdata | ascii | `__acrt_iob_func` |
| 0x14000403C | .rdata | ascii | `fread` |
| 0x140004044 | .rdata | ascii | `puts` |
| 0x14000404C | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140004066 | .rdata | ascii | `free` |
| 0x14000406E | .rdata | ascii | `malloc` |
| 0x140004078 | .rdata | ascii | `realloc` |
| 0x14000407E | .rdata | utf16 | `c@` |
| 0x140004082 | .rdata | ascii | `_seh_filter_exe` |
| 0x140004090 | .rdata | utf16 | `eB` |
| 0x140004094 | .rdata | ascii | `_set_app_type` |
| 0x1400040A4 | .rdata | ascii | `__setusermatherr` |
| 0x1400040B8 | .rdata | ascii | `_configure_narrow_argv` |
| 0x1400040D2 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x1400040F4 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004112 | .rdata | utf16 | `t6` |
| 0x140004116 | .rdata | ascii | `_initterm` |
| 0x14000411E | .rdata | utf16 | `m7` |
| 0x140004122 | .rdata | ascii | `_initterm_e` |
| 0x14000412C | .rdata | utf16 | `eU` |
| 0x140004130 | .rdata | ascii | `exit` |
| 0x140004138 | .rdata | ascii | `_exit` |
| 0x14000413C | .rdata | utf16 | `tT` |
| 0x140004140 | .rdata | ascii | `_set_fmode` |
| 0x14000414E | .rdata | ascii | `__p___argc` |
| 0x14000415C | .rdata | ascii | `__p___argv` |
| 0x14000416A | .rdata | ascii | `_cexit` |
| 0x140004174 | .rdata | ascii | `_c_exit` |
| 0x14000417A | .rdata | utf16 | `t=` |
| 0x14000417E | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x1400041AC | .rdata | ascii | `_configthreadlocale` |
| 0x1400041C2 | .rdata | ascii | `_set_new_mode` |
| 0x1400041D2 | .rdata | ascii | `__p__commode` |
| 0x1400041E2 | .rdata | ascii | `_seh_filter_dll` |
| 0x1400041F0 | .rdata | utf16 | `l4` |
| 0x1400041F4 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004210 | .rdata | ascii | `_register_onexit_function` |
| 0x140004228 | .rdata | utf16 | `n"` |
| 0x14000422C | .rdata | ascii | `_execute_onexit_table` |
| 0x140004244 | .rdata | ascii | `_crt_atexit` |
| 0x140004252 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x140004268 | .rdata | ascii | `terminate` |
| 0x140004272 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004292 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x1400042B2 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x1400042D4 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x1400042F4 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004318 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  b83e0000 00000000 d23e0000 00000000
140003010  e83e0000 00000000 fe3e0000 00000000
140003020  183f0000 00000000 2e3f0000 00000000
140003030  4c3f0000 00000000 5e3f0000 00000000
140003040  00000000 00000000 803f0000 00000000
140003050  8a3f0000 00000000 a23f0000 00000000
140003060  b83f0000 00000000 d83f0000 00000000
140003070  ee3f0000 00000000 0c400000 00000000
140003080  16430000 00000000 00000000 00000000
140003090  76400000 00000000 6c400000 00000000
1400030A0  64400000 00000000 c0410000 00000000
1400030B0  00000000 00000000 aa410000 00000000
1400030C0  00000000 00000000 a2400000 00000000
1400030D0  00000000 00000000 b6400000 00000000
1400030E0  92400000 00000000 80400000 00000000
1400030F0  14410000 00000000 20410000 00000000
140003100  2e410000 00000000 36410000 00000000
140003110  66420000 00000000 4c410000 00000000
140003120  d0400000 00000000 68410000 00000000
140003130  72410000 00000000 7c410000 00000000
140003140  f2400000 00000000 5a410000 00000000
140003150  50420000 00000000 e0410000 00000000
140003160  f2410000 00000000 0e420000 00000000
140003170  2a420000 00000000 42420000 00000000
140003180  00000000 00000000 28400000 00000000
140003190  4a400000 00000000 3e410000 00000000
1400031A0  42400000 00000000 3a400000 00000000
1400031B0  d0410000 00000000 00000000 00000000
1400031C0  c8230040 01000000 c8230040 01000000
1400031D0  302a0040 01000000 502a0040 01000000
1400031E0  502a0040 01000000 00000000 00000000
1400031F0  172a0040 01000000 00000000 00000000
140003200  201a0040 01000000 00000000 00000000
140003210  00000000 00000000 58190040 01000000
140003220  101a0040 01000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  00000000 00000000 00000000 00000000
140003250  64657074 68000000 73796e74 61780000
140003260  72616e67 65000000 6661756c 74000000
140003270  64697630 00000000 45525220 6d656d00
140003280  256c640a 00000000 45525220 25732025
140003290  6c640a00 00000000 00000000 00000000
1400032A0  ffffffff ffffffff ffffffff ffffffff
1400032B0  40010000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 00000000 00000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 40500040 01000000
140003310  00000000 00000000 00000000 00000000
140003320  c0310040 01000000 d0310040 01000000
140003330  00000000 00000000 00000000 00000000
140003340  00010000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  80350040 01000000 00000000 00000000
1400033C0  00000000 00000000 c8310040 01000000
1400033D0  d8310040 01000000 e0310040 01000000
1400033E0  e8310040 01000000 f0310040 01000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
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
140003580  18000000 03800380 98350000 50000000
140003590  e8350000 18000000 4e190000 ec1c0000
1400035A0  051d0000 1b1d0000 db1f0000 cc230000
1400035B0  d0230000 38240000 50240000 84240000
1400035C0  a0240000 d8240000 91250000 dd250000
1400035D0  10260000 85270000 94270000 f6270000
1400035E0  46280000 9b280000 00100000 e0180000
1400035F0  002a0000 17000000 562a0000 36000000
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
140003810  00000000 00000000 00000000 00000000
140003820  00000000 00000000 00000000 00000000
140003830  00000000 00000000 00000000 00000000
140003840  00000000 00000000 00000000 00000000
140003850  00000000 00000000 00000000 00000000
140003860  00000000 00000000 00000000 00000000
140003870  00000000 00000000 00000000 00000000
140003880  00000000 00000000 00000000 00000000
140003890  00000000 00000000 00000000 00000000
1400038A0  00000000 00000000 00000000 00000000
1400038B0  00000000 00000000 00000000 00000000
1400038C0  00000000 00000000 00000000 00000000
1400038D0  00000000 00000000 00000000 00000000
1400038E0  00000000 00000000 00000000 00000000
1400038F0  00000000 00000000 00000000 00000000
140003900  00000000 00000000 00000000 00000000
140003910  00000000 00000000 00000000 00000000
140003920  00000000 00000000 00000000 00000000
140003930  00000000 00000000 00000000 00000000
140003940  00000000 00000000 00000000 00000000
140003950  00000000 00000000 011e0700 1e343000
140003960  1e012c00 12701160 10500000 01040100
140003970  04420000 01190600 19740600 0a340700
140003980  0a320660 010a0400 0a340700 0a320670
140003990  01210700 21540a00 0a4206e0 04700360
1400039A0  02300000 01090500 09620570 04600350
1400039B0  02300000 011b0400 1b521770 16601530
1400039C0  01100600 10740800 10340700 10320ce0
1400039D0  21050200 05640600 80180000 b9180000
1400039E0  c0390000 21000200 00640600 80180000
1400039F0  b9180000 c0390000 010a0500 0a8206c0
140003A00  04700360 02300000 21210600 21540800
140003A10  0df40600 05e40700 80160000 01170000
140003A20  f8390000 21000000 80160000 01170000
140003A30  f8390000 21000600 00f40600 00e40700
140003A40  00540800 80160000 01170000 f8390000
140003A50  21000400 00f40600 00e40700 80160000
140003A60  01170000 f8390000 09000000 16290000
140003A70  01000000 4c190000 55190000 01000000
140003A80  55190000 01040100 04420000 01040100
140003A90  04420000 01060200 06320230 010a0400
140003AA0  0a340600 0a320670 01060200 06320230
140003AB0  01040100 04420000 01040100 04420000
140003AC0  090f0600 0f640900 0f340800 0f520b70
140003AD0  16290000 02000000 791a0000 7e1b0000
140003AE0  562a0000 7e1b0000 b21b0000 c41b0000
140003AF0  562a0000 7e1b0000 01060200 06320250
140003B00  01040100 04420000 01040100 04420000
140003B10  01040100 04420000 01060200 06320230
140003B20  09040100 04220000 16290000 01000000
140003B30  331f0000 bd1f0000 742a0000 bd1f0000
140003B40  01020100 02500000 01040100 04420000
140003B50  01060200 06320230 01040100 04420000
140003B60  01060200 06320230 01060200 06320230
140003B70  01140800 14640800 14540700 14340600
140003B80  14321070 01040100 04420000 01040100
140003B90  04420000 01040100 04420000 01040100
140003BA0  04420000 01040100 04420000 01040100
140003BB0  04420000 010d0400 0d340a00 0d520650
140003BC0  01090200 09320250 01040100 04420000
140003BD0  01070200 07011300 01040100 04420000
140003BE0  010a0400 0a340600 0a320670 010a0400
140003BF0  0a340600 0a320670 010a0400 0a340600
140003C00  0a320670 01040100 04420000 01040100
140003C10  04420000 01040100 04420000 01040100
140003C20  04420000 01040100 04420000 01040100
140003C30  04420000 01140800 14640700 14540600
140003C40  14340500 14121070 01000000 00000000
140003C50  01000000 f83c0000 00000000 00000000
140003C60  723f0000 00300000 403d0000 00000000
140003C70  00000000 16400000 48300000 803e0000
140003C80  00000000 00000000 72420000 88310000
140003C90  883d0000 00000000 00000000 92420000
140003CA0  90300000 d03d0000 00000000 00000000
140003CB0  b2420000 d8300000 c03d0000 00000000
140003CC0  00000000 d4420000 c8300000 b03d0000
140003CD0  00000000 00000000 f4420000 b8300000
140003CE0  00000000 00000000 00000000 00000000
140003CF0  00000000 00000000 b83e0000 00000000
140003D00  d23e0000 00000000 e83e0000 00000000
140003D10  fe3e0000 00000000 183f0000 00000000
140003D20  2e3f0000 00000000 4c3f0000 00000000
140003D30  5e3f0000 00000000 00000000 00000000
140003D40  803f0000 00000000 8a3f0000 00000000
140003D50  a23f0000 00000000 b83f0000 00000000
140003D60  d83f0000 00000000 ee3f0000 00000000
140003D70  0c400000 00000000 16430000 00000000
140003D80  00000000 00000000 76400000 00000000
140003D90  6c400000 00000000 64400000 00000000
140003DA0  c0410000 00000000 00000000 00000000
140003DB0  aa410000 00000000 00000000 00000000
140003DC0  a2400000 00000000 00000000 00000000
140003DD0  b6400000 00000000 92400000 00000000
140003DE0  80400000 00000000 14410000 00000000
140003DF0  20410000 00000000 2e410000 00000000
140003E00  36410000 00000000 66420000 00000000
140003E10  4c410000 00000000 d0400000 00000000
140003E20  68410000 00000000 72410000 00000000
140003E30  7c410000 00000000 f2400000 00000000
140003E40  5a410000 00000000 50420000 00000000
140003E50  e0410000 00000000 f2410000 00000000
140003E60  0e420000 00000000 2a420000 00000000
140003E70  42420000 00000000 00000000 00000000
140003E80  28400000 00000000 4a400000 00000000
140003E90  3e410000 00000000 42400000 00000000
140003EA0  3a400000 00000000 d0410000 00000000
140003EB0  00000000 00000000 80045175 65727950
140003EC0  6572666f 726d616e 6365436f 756e7465
140003ED0  72004102 47657443 75727265 6e745072
140003EE0  6f636573 73496400 45024765 74437572
140003EF0  72656e74 54687265 61644964 00001903
140003F00  47657453 79737465 6d54696d 65417346
140003F10  696c6554 696d6500 9903496e 69746961
140003F20  6c697a65 534c6973 74486561 6400b705
140003F30  53657455 6e68616e 646c6564 45786365
140003F40  7074696f 6e46696c 74657200 00034765
140003F50  74537461 72747570 496e666f 5700a402
140003F60  4765744d 6f64756c 6548616e 646c6557
140003F70  00004b45 524e454c 33322e64 6c6c0000
140003F80  39006c6f 6e676a6d 70000800 5f5f435f
140003F90  73706563 69666963 5f68616e 646c6572
140003FA0  00001d00 5f5f696e 7472696e 7369635f
140003FB0  7365746a 6d700000 25005f5f 7374645f
140003FC0  74797065 5f696e66 6f5f6465 7374726f
140003FD0  795f6c69 73740000 1b005f5f 63757272
140003FE0  656e745f 65786365 7074696f 6e001c00
140003FF0  5f5f6375 7272656e 745f6578 63657074
140004000  696f6e5f 636f6e74 65787400 3e006d65
140004010  6d736574 00005643 52554e54 494d4531
140004020  34302e64 6c6c0000 00005f5f 61637274
140004030  5f696f62 5f66756e 63008300 66726561
140004040  64009300 70757473 00000300 5f5f7374
140004050  64696f5f 636f6d6d 6f6e5f76 66707269
140004060  6e746600 18006672 65650000 19006d61
140004070  6c6c6f63 00001a00 7265616c 6c6f6300
140004080  40005f73 65685f66 696c7465 725f6578
140004090  65004200 5f736574 5f617070 5f747970
1400040A0  65000900 5f5f7365 74757365 726d6174
1400040B0  68657272 00001800 5f636f6e 66696775
1400040C0  72655f6e 6172726f 775f6172 67760000
1400040D0  33005f69 6e697469 616c697a 655f6e61
1400040E0  72726f77 5f656e76 69726f6e 6d656e74
1400040F0  00002800 5f676574 5f696e69 7469616c
140004100  5f6e6172 726f775f 656e7669 726f6e6d
140004110  656e7400 36005f69 6e697474 65726d00
140004120  37005f69 6e697474 65726d5f 65005500
140004130  65786974 00002300 5f657869 74005400
140004140  5f736574 5f666d6f 64650000 04005f5f
140004150  705f5f5f 61726763 00000500 5f5f705f
140004160  5f5f6172 67760000 16005f63 65786974
140004170  00001500 5f635f65 78697400 3d005f72
140004180  65676973 7465725f 74687265 61645f6c
140004190  6f63616c 5f657865 5f617465 7869745f
1400041A0  63616c6c 6261636b 00000800 5f636f6e
1400041B0  66696774 68726561 646c6f63 616c6500
1400041C0  16005f73 65745f6e 65775f6d 6f646500
1400041D0  01005f5f 705f5f63 6f6d6d6f 64650000
1400041E0  3f005f73 65685f66 696c7465 725f646c
1400041F0  6c003400 5f696e69 7469616c 697a655f
140004200  6f6e6578 69745f74 61626c65 00003c00
140004210  5f726567 69737465 725f6f6e 65786974
140004220  5f66756e 6374696f 6e002200 5f657865
140004230  63757465 5f6f6e65 7869745f 7461626c
140004240  65001e00 5f637274 5f617465 78697400
140004250  1d005f63 72745f61 745f7175 69636b5f
140004260  65786974 00006700 7465726d 696e6174
140004270  65006170 692d6d73 2d77696e 2d637274
140004280  2d737464 696f2d6c 312d312d 302e646c
140004290  6c006170 692d6d73 2d77696e 2d637274
1400042A0  2d686561 702d6c31 2d312d30 2e646c6c
1400042B0  00006170 692d6d73 2d77696e 2d637274
1400042C0  2d72756e 74696d65 2d6c312d 312d302e
1400042D0  646c6c00 6170692d 6d732d77 696e2d63
1400042E0  72742d6d 6174682d 6c312d31 2d302e64
1400042F0  6c6c0000 6170692d 6d732d77 696e2d63
140004300  72742d6c 6f63616c 652d6c31 2d312d30
140004310  2e646c6c 00003c00 6d656d63 70790000
~~~

.data
~~~
140005000  ffffffff 01000000 01000000 02000000
140005010  00000800 00000000 00000002 00000000
140005020  ffffffff ffffffff 00000000 00000000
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
140005130  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140003328 -> 1400031D0 "0*"  00000000 00000000
1400033D0 -> 1400031D8 "P*"  e0310040 01000000
1400033D8 -> 1400031E0 "P*"  e8310040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001765  dec rdx
140001768  sub rdx,rax
14000176B  lea rcx,[rdi+rax]
14000176F  lea rax,[rsp+0000000000000080h]
140001777  lea r9,[rsp+78h]
14000177C  mov qword ptr [rsp+20h],rax
140001781  lea r8,[rsp+70h]
140001786  call 0000000140001000
14000178B  mov ebp,eax
14000178D  test eax,eax
14000178F  jne 00000001400017C8
140001791  mov edx,dword ptr [rsp+70h]
140001795  lea rcx,[0000000140003280h]
14000179C  call 0000000140001820

1400017A3  mov rcx,rdi
1400017A6  call qword ptr [00000001400030A0h]
1400017AC  lea rcx,[0000000140003278h]
1400017B3  call qword ptr [00000001400031A0h]
1400017B9  mov eax,3
1400017BE  add rsp,48h
1400017C2  pop r12
1400017C4  pop rdi
1400017C5  pop rsi
1400017C6  pop rbx
1400017C7  ret
1400017C8  mov r8d,dword ptr [rsp+78h]
1400017CD  lea rcx,[0000000140003288h]
1400017D4  mov rdx,qword ptr [rsp+0000000000000080h]
1400017DC  call 0000000140001820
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
 * variant: B1
 * binary_sha256: 21fbbd105b36ab23bff747b14d7df10007454fa99db0957ba22b1215e5323bcd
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
  uVar6 = FUN_140001930(uVar5,local_res8);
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
          FUN_1400014e0((longlong)param_1,&DAT_140003270,3,(int)uVar7);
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
  return &DAT_140005128;
}

// ---- 0x140001640 FUN_140001640 (size=58) ----

void FUN_140001640(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140001630();
  __stdio_common_vfprintf(*puVar1,param_1,param_2,param_3,param_4);
  return;
}

// ---- 0x140001680 FUN_140001680 (size=416) ----

size_t FUN_140001680(void)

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
          goto LAB_1400017ac;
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
            FUN_140001820(&DAT_140003280,(ulonglong)local_res8[0],puVar7,puVar8);
          }
          else {
            FUN_140001820("ERR %s %ld\n",local_res18[0],(ulonglong)local_res10[0],puVar8);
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
LAB_1400017ac:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001820 FUN_140001820 (size=85) ----

void FUN_140001820(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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

// ---- 0x140001880 FUN_140001880 (size=173) ----

void * FUN_140001880(size_t *param_1)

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

// ---- 0x140001930 FUN_140001930 (size=37) ----

undefined8 FUN_140001930(uint param_1,byte *param_2)

{
  if (param_1 < 0x40) {
    *param_2 = (char)param_1 * -0x1b + 0xbU & 0x3f;
  }
  else {
    *param_2 = bRam0000000000000000;
  }
  return 1;
}

// ---- 0x140001958 FUN_140001958 (size=182) ----

void FUN_140001958(void)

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
  uVar5 = FUN_1400021b8();
  _set_fmode((int)uVar5);
  uVar5 = FUN_1400021b4();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002350();
    atexit(FUN_14000238c);
    uVar7 = FUN_1400021ac();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_1400021c8();
      bVar2 = FUN_140002214();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(&LAB_1400021a8);
      }
      FUN_1400021e8();
      FUN_1400021ec();
      uVar5 = FUN_1400021c4();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_1400021e4();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002288();
      uVar5 = thunk_FUN_1400022f0();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_14000223c(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001A10 FUN_140001a10 (size=16) ----

undefined8 FUN_140001a10(void)

{
  FUN_1400021f8();
  return 0;
}

// ---- 0x140001A20 FUN_140001a20 (size=25) ----

void FUN_140001a20(void)

{
  ulonglong uVar1;
  
  FUN_1400022e0();
  uVar1 = FUN_1400021c0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001A3C FUN_140001a3c (size=18) ----

void FUN_140001a3c(void)

{
  FUN_1400020f8();
  FUN_140001a50();
  return;
}

// ---- 0x140001A50 FUN_140001a50 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001a50(void)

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
  uVar4 = FUN_140001e64(1);
  if ((char)uVar4 == '\0') {
    FUN_14000223c(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar3 = _initterm_e(&DAT_140003210,&DAT_140003228);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031f8,&DAT_140003208);
        DAT_1400050a0 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_140002220();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001f2c((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_140002228();
      if ((*plVar5 != 0) && (uVar6 = FUN_140001f2c((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar6 = (ulonglong)*puVar7;
      sVar8 = FUN_140001680();
      iVar3 = (int)sVar8;
      bVar2 = FUN_14000228c();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar6 >> 8),1),'\0');
        return sVar8 & 0xffffffff;
      }
      goto LAB_140001bbc;
    }
  }
  FUN_14000223c(7);
LAB_140001bbc:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001BE8 FUN_140001be8 (size=54) ----

void FUN_140001be8(void)

{
  _get_initial_narrow_environment();
  __p___argv();
  __p___argc();
  FUN_140001680();
  return;
}

// ---- 0x140001C2C FUN_140001c2c (size=26) ----

void FUN_140001c2c(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_1400021b4();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140001C48 FUN_140001c48 (size=20) ----

void FUN_140001c48(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_1400021b8();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140001C5C entry (size=18) ----

void entry(void)

{
  FUN_1400020f8();
  FUN_140001a50();
  return;
}

// ---- 0x140001CF8 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001d26:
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
      if (bVar2) goto LAB_140001d26;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001D34 __scrt_dllmain_after_initialize_c (size=52) ----

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  ulonglong uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar3 = FUN_1400021ac();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = FUN_14000262c();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

// ---- 0x140001D68 __scrt_dllmain_before_initialize_c (size=21) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Release */

bool __scrt_dllmain_before_initialize_c(void)

{
  undefined8 uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (char)uVar1 != '\0';
}

// ---- 0x140001D80 FUN_140001d80 (size=40) ----

undefined1 FUN_140001d80(void)

{
  char cVar1;
  
  cVar1 = FUN_140002a04();
  if (cVar1 != '\0') {
    cVar1 = FUN_140002a04();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_140002a08();
  }
  return 0;
}

// ---- 0x140001DA8 FUN_140001da8 (size=21) ----

undefined1 FUN_140001da8(void)

{
  FUN_140002a08();
  FUN_140002a08();
  return 1;
}

// ---- 0x140001DC0 __scrt_dllmain_exception_filter (size=96) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_exception_filter
               (undefined8 param_1,int param_2,undefined8 param_3,undefined *param_4,
               undefined4 param_5,undefined8 param_6)

{
  bool bVar1;
  undefined7 extraout_var;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (((int)CONCAT71(extraout_var,bVar1) == 0) && (param_2 == 1)) {
    (*(code *)param_4)(param_1,0,param_3);
  }
  _seh_filter_dll(param_5,param_6);
  return;
}

// ---- 0x140001E20 __scrt_dllmain_uninitialize_c (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    _execute_onexit_table(&DAT_1400050b8);
    return;
  }
  uVar2 = FUN_140002a14();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}

// ---- 0x140001E50 FUN_140001e50 (size=20) ----

void FUN_140001e50(void)

{
  FUN_140002a10();
  FUN_140002a10();
  return;
}

// ---- 0x140001E64 FUN_140001e64 (size=58) ----

longlong FUN_140001e64(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400050b0 = 1;
  }
  FUN_14000262c();
  cVar1 = FUN_140002a00();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002a00();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002a0c();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001EA0 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_14000223c(5);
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

// ---- 0x140001F2C FUN_140001f2c (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140001fb9) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140001f2c(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000208; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002d0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140001fa2;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140001fa2:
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

// ---- 0x140001FC4 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140001FE8 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_140002a0c();
    FUN_140002a0c();
  }
  return 1;
}

// ---- 0x140002014 _onexit (size=58) ----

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

// ---- 0x140002070 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002088 FUN_140002088 (size=110) ----

ulonglong FUN_140002088(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  _FILETIME local_res10;
  LARGE_INTEGER local_res18 [2];
  
  local_res10.dwLowDateTime = 0;
  local_res10.dwHighDateTime = 0;
  GetSystemTimeAsFileTime(&local_res10);
  local_res8 = local_res10;
  DVar1 = GetCurrentThreadId();
  local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
  DVar1 = GetCurrentProcessId();
  local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
  QueryPerformanceCounter(local_res18);
  return ((ulonglong)(uint)local_res18[0]._0_4_ << 0x20 ^
          CONCAT44(local_res18[0].s.HighPart,local_res18[0].s.LowPart) ^ (ulonglong)local_res8 ^
         (ulonglong)&local_res8) & 0xffffffffffff;
}

// ---- 0x1400020F8 FUN_1400020f8 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400020f8(void)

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

// ---- 0x1400021AC FUN_1400021ac (size=6) ----

undefined8 FUN_1400021ac(void)

{
  return 1;
}

// ---- 0x1400021B4 FUN_1400021b4 (size=3) ----

undefined8 FUN_1400021b4(void)

{
  return 0;
}

// ---- 0x1400021B8 FUN_1400021b8 (size=6) ----

undefined8 FUN_1400021b8(void)

{
  return 0x4000;
}

// ---- 0x1400021C0 FUN_1400021c0 (size=3) ----

undefined8 FUN_1400021c0(void)

{
  return 0;
}

// ---- 0x1400021C4 FUN_1400021c4 (size=3) ----

undefined8 FUN_1400021c4(void)

{
  return 0;
}

// ---- 0x1400021C8 FUN_1400021c8 (size=14) ----

void FUN_1400021c8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400021cf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x1400021E4 FUN_1400021e4 (size=3) ----

undefined1 FUN_1400021e4(void)

{
  return 1;
}

// ---- 0x1400021E8 FUN_1400021e8 (size=3) ----

void FUN_1400021e8(void)

{
  return;
}

// ---- 0x1400021EC FUN_1400021ec (size=3) ----

void FUN_1400021ec(void)

{
  return;
}

// ---- 0x1400021F0 FUN_1400021f0 (size=8) ----

undefined * FUN_1400021f0(void)

{
  return &DAT_140005108;
}

// ---- 0x1400021F8 FUN_1400021f8 (size=27) ----

void FUN_1400021f8(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001630();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400021f0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002214 FUN_140002214 (size=12) ----

bool FUN_140002214(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x140002220 FUN_140002220 (size=8) ----

undefined * FUN_140002220(void)

{
  return &DAT_140005138;
}

// ---- 0x140002228 FUN_140002228 (size=8) ----

undefined * FUN_140002228(void)

{
  return &DAT_140005130;
}

// ---- 0x14000223C FUN_14000223c (size=5) ----

void FUN_14000223c(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002244 __scrt_get_show_window_mode (size=58) ----

/* Library Function - Single Match
    __scrt_get_show_window_mode
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

WORD __scrt_get_show_window_mode(void)

{
  WORD WVar1;
  _STARTUPINFOW local_78;
  
  memset(&local_78,0,0x68);
  GetStartupInfoW(&local_78);
  WVar1 = 10;
  if (((byte)local_78.dwFlags & 1) != 0) {
    WVar1 = local_78.wShowWindow;
  }
  return WVar1;
}

// ---- 0x140002288 FUN_140002288 (size=3) ----

undefined8 FUN_140002288(void)

{
  return 0;
}

// ---- 0x14000228C FUN_14000228c (size=82) ----

bool FUN_14000228c(void)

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

// ---- 0x1400022E0 FUN_1400022e0 (size=14) ----

void FUN_1400022e0(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400022e7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400022f4);
  return;
}

// ---- 0x1400022F0 FUN_1400022f0 (size=3) ----

undefined8 FUN_1400022f0(void)

{
  return 0;
}

// ---- 0x1400022F4 FUN_1400022f4 (size=90) ----

undefined8 FUN_1400022f4(undefined8 *param_1)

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

// ---- 0x140002350 FUN_140002350 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002350(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003940; puVar1 < &DAT_140003940; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000238C FUN_14000238c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000238c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003950; puVar1 < &DAT_140003950; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400023C8 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002418 FUN_140002418 (size=51) ----

/* WARNING: Removing unreachable block (ram,0x000140002444) */

void FUN_140002418(undefined *param_1)

{
  return;
}

// ---- 0x14000244C FUN_14000244c (size=23) ----

/* WARNING: Removing unreachable block (ram,0x00014000245c) */

void FUN_14000244c(void)

{
  return;
}

// ---- 0x140002464 FUN_140002464 (size=55) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002464(undefined *param_1)

{
  if ((param_1 == &DAT_140003500) && (DAT_140005118 != 0)) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x14000249C FUN_14000249c (size=27) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000249c(void)

{
  if (DAT_140005118 != 0) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x140002558 FUN_140002558 (size=76) ----

/* WARNING: Removing unreachable block (ram,0x00014000259d) */

void FUN_140002558(undefined *param_1,longlong param_2,undefined *param_3)

{
  return;
}

// ---- 0x1400025A4 FUN_1400025a4 (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400025a4(undefined *param_1,longlong param_2,undefined *param_3)

{
  if (((param_3 < param_1 + (-0x140003500 - param_2)) && (param_1 == &DAT_140003500)) &&
     (DAT_140005118 != 0)) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x14000262C FUN_14000262c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002717) */
/* WARNING: Removing unreachable block (ram,0x000140002707) */
/* WARNING: Removing unreachable block (ram,0x0001400026e2) */
/* WARNING: Removing unreachable block (ram,0x000140002666) */
/* WARNING: Removing unreachable block (ram,0x000140002644) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000262c(void)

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
    _DAT_140005010 = 0x8000;
    _DAT_140005018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_140005120 = DAT_140005120 | 1;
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
      DAT_140005120 = DAT_140005120 | 2;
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
  _DAT_140005008 = 1;
  DAT_14000500c = 2;
  uVar7 = DAT_140005020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005008 = 2;
    DAT_14000500c = 6;
    uVar7 = DAT_140005020 & 0xffffffffffffffee;
  }
  DAT_140005020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005008 = 3;
      uVar5 = DAT_14000500c | 8;
      uVar7 = DAT_140005020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005008 = 5;
        uVar5 = DAT_14000500c | 0x28;
        uVar7 = DAT_140005020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000500c = DAT_14000500c | 0x68;
          _DAT_140005008 = 6;
          uVar5 = DAT_14000500c;
          uVar7 = DAT_140005020 & 0xffffffffffffffd9;
        }
      }
      DAT_140005020 = uVar7;
      DAT_14000500c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005020 = DAT_140005020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140005124 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140005124) {
          DAT_140005020 = DAT_140005020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005020 = DAT_140005020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400028C8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140002A00 FUN_140002a00 (size=3) ----

undefined1 FUN_140002a00(void)

{
  return 1;
}

// ---- 0x140002A04 FUN_140002a04 (size=3) ----

undefined1 FUN_140002a04(void)

{
  return 1;
}

// ---- 0x140002A08 FUN_140002a08 (size=3) ----

undefined1 FUN_140002a08(void)

{
  return 1;
}

// ---- 0x140002A0C FUN_140002a0c (size=3) ----

undefined1 FUN_140002a0c(void)

{
  return 1;
}

// ---- 0x140002A10 FUN_140002a10 (size=3) ----

undefined1 FUN_140002a10(void)

{
  return 1;
}

// ---- 0x140002A14 FUN_140002a14 (size=3) ----

undefined8 FUN_140002a14(void)

{
  return 0;
}

// ---- 0x140002A30 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002a30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002A56 FUN_140002a56 (size=29) ----

void FUN_140002a56(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002A74 FUN_140002a74 (size=23) ----

bool FUN_140002a74(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
