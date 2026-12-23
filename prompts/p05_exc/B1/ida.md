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
- Decompiler track: `ida`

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
  if ( (unsigned int)sub_140001930(v16, &v25) == 0 )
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

// ---- 0x140001640 sub_140001640 (size=58) ----
int __fastcall sub_140001640(FILE *Stream, char *Format, _locale_t Locale, va_list ArgList)
{
  unsigned __int64 *v8; // rax

  v8 = _local_stdio_printf_options();
  return __stdio_common_vfprintf(*v8, Stream, Format, Locale, ArgList);
}

// ---- 0x140001680 main (size=416) ----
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
      v7 = __acrt_iob_func(0);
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
          sub_140001820("ERR %s %ld\n");
          if ( v11 == 0 )
          {
            v11 = 1;
            v10 = v14;
          }
        }
        else
        {
          sub_140001820("%ld\n");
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

// ---- 0x140001820 sub_140001820 (size=85) ----
int sub_140001820(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = __acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return __stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001880 sub_140001880 (size=173) ----
char *__fastcall sub_140001880(_QWORD *a1)
{
  size_t v2; // rbx
  char *result; // rax
  char *v4; // rdi
  __int64 v5; // rsi
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax

  v2 = 4096;
  result = (char *)malloc(0x1000u);
  v4 = result;
  if ( result != nullptr )
  {
    v5 = 0;
    while ( 1 )
    {
      if ( v5 == v2 )
      {
        v2 *= 2LL;
        v6 = (char *)realloc(v4, v2);
        if ( v6 == nullptr )
        {
          free(v4);
          return nullptr;
        }
        v4 = v6;
      }
      v7 = __acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v2 - v5, v7);
      v5 += v8;
      if ( v8 == 0 )
      {
        *a1 = v5;
        return v4;
      }
    }
  }
  return result;
}

// ---- 0x140001930 sub_140001930 (size=40) ----
__int64 __fastcall sub_140001930(unsigned int a1, _BYTE *a2)
{
  if ( a1 >= 0x40 )
    *a2 = MEMORY[0];
  else
    *a2 = (11 - 27 * a1) & 0x3F;
  return 1;
}

// ---- 0x140001C20 sub_140001C20 (size=10) ----
void sub_140001C20()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002230 sub_140002230 (size=11) ----
void sub_140002230()
{
  dword_140005110 = 0;
}

// ---- 0x140002240 nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x1400022F0 sub_1400022F0 (size=3) ----
__int64 sub_1400022F0()
{
  return 0;
}

// ---- 0x1400023CC sub_1400023CC (size=4) ----
__int64 __fastcall sub_1400023CC(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x1400023D0 sub_1400023D0 (size=4) ----
__int64 __fastcall sub_1400023D0(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140002414 nullsub_4 (size=3) ----
void nullsub_4()
{
  ;
}

// ---- 0x1400024D8 sub_1400024D8 (size=11) ----
__int64 __fastcall sub_1400024D8(__int64 a1)
{
  return _InterlockedExchange64(&_castguard_check_failure_user_handled_fptr, a1);
}

// ---- 0x140002554 nullsub_5 (size=3) ----
void nullsub_5()
{
  ;
}

// ---- 0x140002628 sub_140002628 (size=3) ----
__int64 sub_140002628()
{
  return 0;
}

// ---- 0x140002A30 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002A50 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
