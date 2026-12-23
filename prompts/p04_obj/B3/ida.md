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

- Program: `p04_obj`
- Variant: `B3`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p04_obj / B3

## File
- binary: `p04_obj.exe`
- sha256: `3765fbae32cb954a18f2ce7eeb2f09f278bc22f61eec52e77d6700b12dc82c15`
- size: 13824 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2300 (VA 0x140002300)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1B7C | 0x1C00 | 6.017 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xFCE | 0x1000 | 4.203 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x1B0 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140005000 | 0x198 | 0x200 | 3.095 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140006000 | 0x2C | 0x200 | 0.661 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `_set_new_mode`, `malloc`, `free`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `fread`, `__acrt_iob_func`, `__stdio_common_vfprintf`, `_set_fmode`, `puts`, `__p__commode`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoll`
- **api-ms-win-crt-runtime-l1-1-0.dll** (19): `_configure_narrow_argv`, `_set_app_type`, `_seh_filter_exe`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_errno`, `_initialize_narrow_environment`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`, `_get_initial_narrow_environment`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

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

137 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003030 | .rdata | ascii | `4<` |
| 0x140003040 | .rdata | ascii | `V<` |
| 0x140003048 | .rdata | ascii | `n<` |
| 0x140003080 | .rdata | ascii | `\`>` |
| 0x1400030A0 | .rdata | ascii | `J>` |
| 0x1400030B0 | .rdata | ascii | `B=` |
| 0x1400030C0 | .rdata | ascii | `V=` |
| 0x1400030C8 | .rdata | ascii | `2=` |
| 0x1400030D0 | .rdata | ascii | ` =` |
| 0x140003130 | .rdata | ascii | `p=` |
| 0x140003188 | .rdata | ascii | `p>` |
| 0x1400031B8 | .rdata | ascii | ` +` |
| 0x1400031C0 | .rdata | ascii | `@+` |
| 0x1400031C8 | .rdata | ascii | `@+` |
| 0x1400031E8 | .rdata | ascii | `h!` |
| 0x140003208 | .rdata | ascii | `X!` |
| 0x140003250 | .rdata | ascii | `scale` |
| 0x140003258 | .rdata | ascii | `offset` |
| 0x140003260 | .rdata | ascii | `accum` |
| 0x140003268 | .rdata | ascii | `mix` |
| 0x140003270 | .rdata | ascii | `ERR mem` |
| 0x140003278 | .rdata | ascii | `new` |
| 0x140003280 | .rdata | ascii | `ERR cmd` |
| 0x140003288 | .rdata | ascii | `ERR handle` |
| 0x140003298 | .rdata | ascii | `new %d %s` |
| 0x1400032A4 | .rdata | ascii | `step` |
| 0x1400032B0 | .rdata | ascii | `%lld step %lld` |
| 0x1400032C0 | .rdata | ascii | `reset` |
| 0x1400032C8 | .rdata | ascii | `%lld reset` |
| 0x1400032D4 | .rdata | ascii | `info` |
| 0x1400032E0 | .rdata | ascii | `%lld %s refs=%u` |
| 0x1400032F8 | .rdata | ascii | `release` |
| 0x140003300 | .rdata | ascii | `release %lld freed=%d live=%u` |
| 0x140003320 | .rdata | ascii | `stats` |
| 0x140003328 | .rdata | ascii | `stats live=%u slots=%d` |
| 0x140003398 | .rdata | ascii | `@@` |
| 0x140003510 | .rdata | ascii | `85` |
| 0x140003518 | .rdata | ascii | `!#` |
| 0x14000351C | .rdata | ascii | `7#` |
| 0x14000352C | .rdata | ascii | `~)` |
| 0x140003534 | .rdata | ascii | `#*` |
| 0x140003540 | .rdata | ascii | `F+` |
| 0x140003820 | .rdata | ascii | `!}` |
| 0x140003824 | .rdata | ascii | `}dY` |
| 0x140003859 | .rdata | ascii | `dY` |
| 0x140003897 | .rdata | ascii | `p\`*` |
| 0x1400038A8 | .rdata | ascii | `F+` |
| 0x1400038B8 | .rdata | ascii | `F+` |
| 0x1400038D0 | .rdata | ascii | `\`*` |
| 0x1400038E0 | .rdata | ascii | `d+` |
| 0x140003938 | .rdata | ascii | `H<` |
| 0x140003940 | .rdata | ascii | `8:` |
| 0x140003950 | .rdata | ascii | `@0` |
| 0x140003954 | .rdata | ascii | `p:` |
| 0x140003964 | .rdata | ascii | `x0` |
| 0x140003968 | .rdata | ascii | `X;` |
| 0x140003978 | .rdata | ascii | `\`1` |
| 0x14000397C | .rdata | ascii | `\`:` |
| 0x14000398C | .rdata | ascii | `h0` |
| 0x14000399C | .rdata | ascii | `4?` |
| 0x1400039B0 | .rdata | ascii | `V?` |
| 0x1400039C4 | .rdata | ascii | `v?` |
| 0x140003A28 | .rdata | ascii | `4<` |
| 0x140003A38 | .rdata | ascii | `V<` |
| 0x140003A40 | .rdata | ascii | `n<` |
| 0x140003A78 | .rdata | ascii | `\`>` |
| 0x140003A98 | .rdata | ascii | `J>` |
| 0x140003AA8 | .rdata | ascii | `B=` |
| 0x140003AB8 | .rdata | ascii | `V=` |
| 0x140003AC0 | .rdata | ascii | `2=` |
| 0x140003AC8 | .rdata | ascii | ` =` |
| 0x140003B28 | .rdata | ascii | `p=` |
| 0x140003B80 | .rdata | ascii | `p>` |
| 0x140003BA2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003BBC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003BD2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003BE8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003C02 | .rdata | ascii | `InitializeSListHead` |
| 0x140003C18 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003C36 | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C48 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C58 | .rdata | ascii | `__C_specific_handler` |
| 0x140003C70 | .rdata | ascii | `__current_exception` |
| 0x140003C86 | .rdata | ascii | `__current_exception_context` |
| 0x140003CA2 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003CB6 | .rdata | ascii | `free` |
| 0x140003CBE | .rdata | ascii | `malloc` |
| 0x140003CC8 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003CDA | .rdata | ascii | `realloc` |
| 0x140003CE0 | .rdata | utf16 | `cc` |
| 0x140003CE4 | .rdata | ascii | `strtoll` |
| 0x140003CEE | .rdata | ascii | `puts` |
| 0x140003CF6 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003D0C | .rdata | utf16 | `f!` |
| 0x140003D10 | .rdata | ascii | `_errno` |
| 0x140003D1A | .rdata | ascii | `fread` |
| 0x140003D1E | .rdata | utf16 | `d@` |
| 0x140003D22 | .rdata | ascii | `_seh_filter_exe` |
| 0x140003D30 | .rdata | utf16 | `eB` |
| 0x140003D34 | .rdata | ascii | `_set_app_type` |
| 0x140003D44 | .rdata | ascii | `__setusermatherr` |
| 0x140003D58 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D72 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003D94 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003DB2 | .rdata | utf16 | `t6` |
| 0x140003DB6 | .rdata | ascii | `_initterm` |
| 0x140003DBE | .rdata | utf16 | `m7` |
| 0x140003DC2 | .rdata | ascii | `_initterm_e` |
| 0x140003DCC | .rdata | utf16 | `eU` |
| 0x140003DD0 | .rdata | ascii | `exit` |
| 0x140003DD8 | .rdata | ascii | `_exit` |
| 0x140003DDC | .rdata | utf16 | `tT` |
| 0x140003DE0 | .rdata | ascii | `_set_fmode` |
| 0x140003DEE | .rdata | ascii | `__p___argc` |
| 0x140003DFC | .rdata | ascii | `__p___argv` |
| 0x140003E0A | .rdata | ascii | `_cexit` |
| 0x140003E14 | .rdata | ascii | `_c_exit` |
| 0x140003E1A | .rdata | utf16 | `t=` |
| 0x140003E1E | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E4C | .rdata | ascii | `_configthreadlocale` |
| 0x140003E62 | .rdata | ascii | `_set_new_mode` |
| 0x140003E72 | .rdata | ascii | `__p__commode` |
| 0x140003E82 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003E9E | .rdata | ascii | `_register_onexit_function` |
| 0x140003EBA | .rdata | ascii | `_crt_atexit` |
| 0x140003EC4 | .rdata | utf16 | `tg` |
| 0x140003EC8 | .rdata | ascii | `terminate` |
| 0x140003ED2 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003EF2 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003F12 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003F34 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003F56 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003F76 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003F9A | .rdata | ascii | `strlen` |
| 0x140003FA2 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140003FC6 | .rdata | ascii | `memcpy` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  a03b0000 00000000 ba3b0000 00000000
140003010  d03b0000 00000000 e63b0000 00000000
140003020  003c0000 00000000 163c0000 00000000
140003030  343c0000 00000000 00000000 00000000
140003040  563c0000 00000000 6e3c0000 00000000
140003050  843c0000 00000000 c43f0000 00000000
140003060  00000000 00000000 e23c0000 00000000
140003070  00000000 00000000 d83c0000 00000000
140003080  603e0000 00000000 bc3c0000 00000000
140003090  b43c0000 00000000 00000000 00000000
1400030A0  4a3e0000 00000000 00000000 00000000
1400030B0  423d0000 00000000 00000000 00000000
1400030C0  563d0000 00000000 323d0000 00000000
1400030D0  203d0000 00000000 b43d0000 00000000
1400030E0  c03d0000 00000000 ce3d0000 00000000
1400030F0  d63d0000 00000000 c63e0000 00000000
140003100  ec3d0000 00000000 fa3d0000 00000000
140003110  083e0000 00000000 123e0000 00000000
140003120  1c3e0000 00000000 0e3d0000 00000000
140003130  703d0000 00000000 803e0000 00000000
140003140  9c3e0000 00000000 b83e0000 00000000
140003150  923d0000 00000000 00000000 00000000
140003160  183d0000 00000000 c63c0000 00000000
140003170  f43c0000 00000000 de3d0000 00000000
140003180  ec3c0000 00000000 703e0000 00000000
140003190  00000000 00000000 983f0000 00000000
1400031A0  00000000 00000000 10100040 01000000
1400031B0  10100040 01000000 202b0040 01000000
1400031C0  402b0040 01000000 402b0040 01000000
1400031D0  00000000 00000000 022b0040 01000000
1400031E0  00000000 00000000 68210040 01000000
1400031F0  00000000 00000000 00000000 00000000
140003200  a0200040 01000000 58210040 01000000
140003210  00000000 00000000 00000000 00000000
140003220  00000000 00000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  ffffffff ffffffff ffffffff ffffffff
140003250  7363616c 65000000 6f666673 65740000
140003260  61636375 6d000000 6d697800 00000000
140003270  45525220 6d656d00 6e657700 00000000
140003280  45525220 636d6400 45525220 68616e64
140003290  6c650000 00000000 6e657720 25642025
1400032A0  730a0000 73746570 00000000 00000000
1400032B0  256c6c64 20737465 7020256c 6c640a00
1400032C0  72657365 74000000 256c6c64 20726573
1400032D0  65740a00 696e666f 00000000 00000000
1400032E0  256c6c64 20257320 72656673 3d25750a
1400032F0  00000000 00000000 72656c65 61736500
140003300  72656c65 61736520 256c6c64 20667265
140003310  65643d25 64206c69 76653d25 750a0000
140003320  73746174 73000000 73746174 73206c69
140003330  76653d25 7520736c 6f74733d 25640a00
140003340  40010000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 40400040 01000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  a8310040 01000000 b8310040 01000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00010000 00000000 00000000 00000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00350040 01000000 00000000 00000000
140003450  00000000 00000000 b0310040 01000000
140003460  c0310040 01000000 c8310040 01000000
140003470  d0310040 01000000 d8310040 01000000
140003480  00000000 00000000 00000000 00000000
140003490  00000000 00000000 00000000 00000000
1400034A0  00000000 00000000 00000000 00000000
1400034B0  00000000 00000000 00000000 00000000
1400034C0  00000000 00000000 00000000 00000000
1400034D0  00000000 00000000 00000000 00000000
1400034E0  00000000 00000000 00000000 00000000
1400034F0  00000000 00000000 00000000 00000000
140003500  18000000 03800380 18350000 20000000
140003510  38350000 10000000 21230000 37230000
140003520  c7240000 0d290000 1c290000 7e290000
140003530  ce290000 232a0000 00100000 601a0000
140003540  462b0000 36000000 00000000 00000000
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
1400037A0  00000000 00000000 00000000 00000000
1400037B0  00000000 00000000 00000000 00000000
1400037C0  00000000 00000000 00000000 00000000
1400037D0  00000000 00000000 00000000 00000000
1400037E0  00000000 00000000 01060200 06320230
1400037F0  010f0600 0f640700 0f340600 0f320b70
140003800  011b0400 1b521770 16601530 01170700
140003810  17015000 08d006c0 04700330 02500000
140003820  217d0600 7d645900 18f44e00 08e44f00
140003830  20120000 a7120000 0c380000 21000000
140003840  20120000 a7120000 0c380000 21000600
140003850  00f44e00 00e44f00 00645900 20120000
140003860  a7120000 0c380000 21000400 00f44e00
140003870  00e44f00 20120000 a7120000 0c380000
140003880  01040100 04420000 090f0600 0f640900
140003890  0f340800 0f520b70 602a0000 02000000
1400038A0  ad210000 b2220000 462b0000 b2220000
1400038B0  e6220000 f8220000 462b0000 b2220000
1400038C0  01060200 06320250 09040100 04220000
1400038D0  602a0000 01000000 1f240000 a9240000
1400038E0  642b0000 a9240000 01020100 02500000
1400038F0  010d0400 0d340a00 0d520650 010a0400
140003900  0a340600 0a320670 01140800 14640700
140003910  14540600 14340500 14121070 00000000
140003920  01000000 00000000 01000000 f8390000
140003930  00000000 00000000 483c0000 00300000
140003940  383a0000 00000000 00000000 a23c0000
140003950  40300000 703a0000 00000000 00000000
140003960  d23e0000 78300000 583b0000 00000000
140003970  00000000 f23e0000 60310000 603a0000
140003980  00000000 00000000 123f0000 68300000
140003990  b83a0000 00000000 00000000 343f0000
1400039A0  c0300000 a83a0000 00000000 00000000
1400039B0  563f0000 b0300000 983a0000 00000000
1400039C0  00000000 763f0000 a0300000 903b0000
1400039D0  00000000 00000000 a23f0000 98310000
1400039E0  00000000 00000000 00000000 00000000
1400039F0  00000000 00000000 a03b0000 00000000
140003A00  ba3b0000 00000000 d03b0000 00000000
140003A10  e63b0000 00000000 003c0000 00000000
140003A20  163c0000 00000000 343c0000 00000000
140003A30  00000000 00000000 563c0000 00000000
140003A40  6e3c0000 00000000 843c0000 00000000
140003A50  c43f0000 00000000 00000000 00000000
140003A60  e23c0000 00000000 00000000 00000000
140003A70  d83c0000 00000000 603e0000 00000000
140003A80  bc3c0000 00000000 b43c0000 00000000
140003A90  00000000 00000000 4a3e0000 00000000
140003AA0  00000000 00000000 423d0000 00000000
140003AB0  00000000 00000000 563d0000 00000000
140003AC0  323d0000 00000000 203d0000 00000000
140003AD0  b43d0000 00000000 c03d0000 00000000
140003AE0  ce3d0000 00000000 d63d0000 00000000
140003AF0  c63e0000 00000000 ec3d0000 00000000
140003B00  fa3d0000 00000000 083e0000 00000000
140003B10  123e0000 00000000 1c3e0000 00000000
140003B20  0e3d0000 00000000 703d0000 00000000
140003B30  803e0000 00000000 9c3e0000 00000000
140003B40  b83e0000 00000000 923d0000 00000000
140003B50  00000000 00000000 183d0000 00000000
140003B60  c63c0000 00000000 f43c0000 00000000
140003B70  de3d0000 00000000 ec3c0000 00000000
140003B80  703e0000 00000000 00000000 00000000
140003B90  983f0000 00000000 00000000 00000000
140003BA0  80045175 65727950 6572666f 726d616e
140003BB0  6365436f 756e7465 72004102 47657443
140003BC0  75727265 6e745072 6f636573 73496400
140003BD0  45024765 74437572 72656e74 54687265
140003BE0  61644964 00001903 47657453 79737465
140003BF0  6d54696d 65417346 696c6554 696d6500
140003C00  9903496e 69746961 6c697a65 534c6973
140003C10  74486561 6400b705 53657455 6e68616e
140003C20  646c6564 45786365 7074696f 6e46696c
140003C30  74657200 a4024765 744d6f64 756c6548
140003C40  616e646c 65570000 4b45524e 454c3332
140003C50  2e646c6c 00000800 5f5f435f 73706563
140003C60  69666963 5f68616e 646c6572 00001b00
140003C70  5f5f6375 7272656e 745f6578 63657074
140003C80  696f6e00 1c005f5f 63757272 656e745f
140003C90  65786365 7074696f 6e5f636f 6e746578
140003CA0  74005643 52554e54 494d4531 34302e64
140003CB0  6c6c0000 18006672 65650000 19006d61
140003CC0  6c6c6f63 00000000 5f5f6163 72745f69
140003CD0  6f625f66 756e6300 1a007265 616c6c6f
140003CE0  63006300 73747274 6f6c6c00 93007075
140003CF0  74730000 03005f5f 73746469 6f5f636f
140003D00  6d6d6f6e 5f766670 72696e74 66002100
140003D10  5f657272 6e6f0000 83006672 65616400
140003D20  40005f73 65685f66 696c7465 725f6578
140003D30  65004200 5f736574 5f617070 5f747970
140003D40  65000900 5f5f7365 74757365 726d6174
140003D50  68657272 00001800 5f636f6e 66696775
140003D60  72655f6e 6172726f 775f6172 67760000
140003D70  33005f69 6e697469 616c697a 655f6e61
140003D80  72726f77 5f656e76 69726f6e 6d656e74
140003D90  00002800 5f676574 5f696e69 7469616c
140003DA0  5f6e6172 726f775f 656e7669 726f6e6d
140003DB0  656e7400 36005f69 6e697474 65726d00
140003DC0  37005f69 6e697474 65726d5f 65005500
140003DD0  65786974 00002300 5f657869 74005400
140003DE0  5f736574 5f666d6f 64650000 04005f5f
140003DF0  705f5f5f 61726763 00000500 5f5f705f
140003E00  5f5f6172 67760000 16005f63 65786974
140003E10  00001500 5f635f65 78697400 3d005f72
140003E20  65676973 7465725f 74687265 61645f6c
140003E30  6f63616c 5f657865 5f617465 7869745f
140003E40  63616c6c 6261636b 00000800 5f636f6e
140003E50  66696774 68726561 646c6f63 616c6500
140003E60  16005f73 65745f6e 65775f6d 6f646500
140003E70  01005f5f 705f5f63 6f6d6d6f 64650000
140003E80  34005f69 6e697469 616c697a 655f6f6e
140003E90  65786974 5f746162 6c650000 3c005f72
140003EA0  65676973 7465725f 6f6e6578 69745f66
140003EB0  756e6374 696f6e00 1e005f63 72745f61
140003EC0  74657869 74006700 7465726d 696e6174
140003ED0  65006170 692d6d73 2d77696e 2d637274
140003EE0  2d686561 702d6c31 2d312d30 2e646c6c
140003EF0  00006170 692d6d73 2d77696e 2d637274
140003F00  2d737464 696f2d6c 312d312d 302e646c
140003F10  6c006170 692d6d73 2d77696e 2d637274
140003F20  2d636f6e 76657274 2d6c312d 312d302e
140003F30  646c6c00 6170692d 6d732d77 696e2d63
140003F40  72742d72 756e7469 6d652d6c 312d312d
140003F50  302e646c 6c006170 692d6d73 2d77696e
140003F60  2d637274 2d6d6174 682d6c31 2d312d30
140003F70  2e646c6c 00006170 692d6d73 2d77696e
140003F80  2d637274 2d6c6f63 616c652d 6c312d31
140003F90  2d302e64 6c6c0000 8b007374 726c656e
140003FA0  00006170 692d6d73 2d77696e 2d637274
140003FB0  2d737472 696e672d 6c312d31 2d302e64
140003FC0  6c6c 00003c00 6d656d63 70790000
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
140004130  00000000 00000000 00000000 00000000
140004140  00000000 00000000 00000000 00000000
140004150  00000000 00000000 00000000 00000000
140004160  00000000 00000000 00000000 00000000
140004170  00000000 00000000 00000000 00000000
140004180  00000000 00000000 00000000 00000000
140004190  00000000 00000000 00000000 00000000
1400041A0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400033B8 -> 1400031B8 " +"  00000000 00000000
140003460 -> 1400031C0 "@+"  c8310040 01000000
140003468 -> 1400031C8 "@+"  d0310040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001924  mov dword ptr [rbp+0000000000000160h],eax
14000192A  mov rax,qword ptr [rbx]
14000192D  lea rdx,[rsp+60h]
140001932  mov rcx,rbx
140001935  call qword ptr [rax+18h]
140001938  lea rcx,[0000000140003270h]
14000193F  call qword ptr [0000000140003180h]
140001945  mov r15d,5
14000194B  jmp 0000000140002068
140001950  test edx,edx
140001952  js 0000000140001909
140001954  mov qword ptr [rcx],rbx
140001957  lea rcx,[0000000140003298h]
14000195E  inc dword ptr [rbp+0000000000000160h]
140001964  mov r8,qword ptr [rbx]
140001967  mov r8,qword ptr [r8]
14000196A  call 00000001400011C0

140001A67  je 0000000140002055
140001A6D  cmp byte ptr [rcx],r15b
140001A70  jne 0000000140002055
140001A76  cmp rdi,3Fh
140001A7A  ja 000000014000204C
140001A80  mov rcx,qword ptr [rsp+rdi*8+60h]
140001A85  test rcx,rcx
140001A88  je 000000014000204C
140001A8E  mov rax,qword ptr [rcx]
140001A91  mov rdx,rsi
140001A94  call qword ptr [rax+8]
140001A97  mov rdx,rdi
140001A9A  lea rcx,[00000001400032B0h]
140001AA1  mov r8,rax
140001AA4  call 00000001400011C0

140001B38  cmp rcx,rbx
140001B3B  je 0000000140002055
140001B41  cmp byte ptr [rcx],r15b
140001B44  jne 0000000140002055
140001B4A  cmp rdi,3Fh
140001B4E  ja 000000014000204C
140001B54  mov rcx,qword ptr [rsp+rdi*8+60h]
140001B59  test rcx,rcx
140001B5C  je 000000014000204C
140001B62  mov rax,qword ptr [rcx]
140001B65  call qword ptr [rax+10h]
140001B68  mov rdx,rdi
140001B6B  lea rcx,[00000001400032C8h]
140001B72  call 00000001400011C0

140001BFB  je 0000000140002055
140001C01  mov rcx,qword ptr [rbp+00000000000001B0h]
140001C08  cmp rcx,rbx
140001C0B  je 0000000140002055
140001C11  cmp byte ptr [rcx],r15b
140001C14  jne 0000000140002055
140001C1A  cmp rdi,3Fh
140001C1E  ja 000000014000204C
140001C24  mov r9,qword ptr [rsp+rdi*8+60h]
140001C29  test r9,r9
140001C2C  je 000000014000204C
140001C32  mov r8,qword ptr [r9]
140001C35  lea rcx,[00000001400032E0h]
140001C3C  mov r9d,dword ptr [r9+8]
140001C40  mov rdx,rdi
140001C43  mov r8,qword ptr [r8]
140001C46  call 00000001400011C0

140001D17  sub eax,1
140001D1A  mov dword ptr [rcx+8],eax
140001D1D  jne 0000000140001D3C
140001D1F  mov eax,dword ptr [rbp+0000000000000160h]
140001D25  test eax,eax
140001D27  je 0000000140001D31
140001D29  dec eax
140001D2B  mov dword ptr [rbp+0000000000000160h],eax
140001D31  mov rax,qword ptr [rcx]
140001D34  lea rdx,[rsp+60h]
140001D39  call qword ptr [rax+18h]
140001D3C  mov r9d,dword ptr [rbp+0000000000000160h]
140001D43  lea rcx,[0000000140003300h]
140001D4A  mov r8d,ebx
140001D4D  mov rdx,rdi
140001D50  call 00000001400011C0

140002006  je 000000014000200B
140002008  inc r8d
14000200B  cmp qword ptr [rbp+0000000000000148h],r15
140002012  je 0000000140002017
140002014  inc r8d
140002017  cmp qword ptr [rbp+0000000000000150h],r15
14000201E  je 0000000140002023
140002020  inc r8d
140002023  cmp qword ptr [rbp+0000000000000158h],r15
14000202A  je 000000014000202F
14000202C  inc r8d
14000202F  mov edx,dword ptr [rbp+0000000000000160h]
140002035  lea rcx,[0000000140003328h]
14000203C  call 00000001400011C0
~~~

---

## CLI contract

# p04_obj — CLI contract

    p04_obj

Read a text script from stdin, one command per line. Arguments are decimal
integers. Write the corresponding lines to stdout.

| command | output |
|---|---|
| `new scale <k>` / `new offset <k>` / `new accum` / `new mix <i> <j>` | `new <slot> <kind>` |
| `step <slot> <v>` | `<slot> step <result>` |
| `reset <slot>` | `<slot> reset` |
| `info <slot>` | `<slot> <kind> refs=<n>` |
| `release <slot>` | `release <slot> freed=<0\|1> live=<n>` |
| `stats` | `stats live=<n> slots=<n>` |

Exit 0 on success, 2 for `ERR cmd` or `ERR handle`, 3 for an input buffer
error and 5 for a device allocation or capacity error. Both allocation
errors print `ERR mem` on stdout.

Example: the line `new scale 3` in an empty script prints `new 0 scale`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p04_obj
 * variant: B3
 * binary_sha256: 3765fbae32cb954a18f2ce7eeb2f09f278bc22f61eec52e77d6700b12dc82c15
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001010 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140001020 sub_140001020 (size=42) ----
void __fastcall sub_140001020(void **a1)
{
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001050 sub_140001050 (size=11) ----
__int64 __fastcall sub_140001050(__int64 a1, __int64 a2)
{
  return a2 + **(_QWORD **)(a1 + 16);
}

// ---- 0x140001060 sub_140001060 (size=11) ----
__int64 __fastcall sub_140001060(__int64 a1, __int64 a2)
{
  __int64 v2; // rax

  v2 = *(_QWORD *)(a1 + 16);
  *(_QWORD *)v2 += a2;
  return *(_QWORD *)v2;
}

// ---- 0x140001070 sub_140001070 (size=12) ----
_QWORD *__fastcall sub_140001070(__int64 a1)
{
  _QWORD *result; // rax

  result = *(_QWORD **)(a1 + 16);
  *result = 0;
  return result;
}

// ---- 0x140001080 sub_140001080 (size=67) ----
__int64 __fastcall sub_140001080(__int64 a1, __int64 a2)
{
  _QWORD *v2; // rbx
  __int64 v4; // rdi

  v2 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 8LL))(*v2);
  return v4 + (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v2[1] + 8LL))(v2[1], a2);
}

// ---- 0x1400010D0 sub_1400010D0 (size=35) ----
__int64 __fastcall sub_1400010D0(__int64 a1)
{
  _QWORD *v1; // rbx

  v1 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v1 + 16LL))(*v1);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v1[1] + 16LL))(v1[1]);
}

// ---- 0x140001100 sub_140001100 (size=176) ----
void __fastcall sub_140001100(void **a1, __int64 a2)
{
  _QWORD *v2; // rsi
  _DWORD *v5; // rcx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _DWORD *v9; // rcx
  int v10; // eax
  int v11; // eax
  int v12; // eax

  v2 = a1[2];
  v5 = (_DWORD *)*v2;
  if ( *v2 != 0 )
  {
    v6 = v5[2];
    if ( v6 != 0 )
    {
      v7 = v6 - 1;
      v5[2] = v7;
      if ( v7 == 0 )
      {
        if ( a2 != 0 )
        {
          v8 = *(_DWORD *)(a2 + 512);
          if ( v8 != 0 )
            *(_DWORD *)(a2 + 512) = v8 - 1;
        }
        (*(void (__fastcall **)(_DWORD *))(*(_QWORD *)v5 + 24LL))(v5);
      }
    }
  }
  v9 = (_DWORD *)v2[1];
  if ( v9 != nullptr )
  {
    v10 = v9[2];
    if ( v10 != 0 )
    {
      v11 = v10 - 1;
      v9[2] = v11;
      if ( v11 == 0 )
      {
        if ( a2 != 0 )
        {
          v12 = *(_DWORD *)(a2 + 512);
          if ( v12 != 0 )
            *(_DWORD *)(a2 + 512) = v12 - 1;
        }
        (*(void (__fastcall **)(_DWORD *, __int64))(*(_QWORD *)v9 + 24LL))(v9, a2);
      }
    }
  }
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x1400011C0 sub_1400011C0 (size=85) ----
int sub_1400011C0(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001220 main (size=3711) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r13
  unsigned __int64 v5; // r12
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  _OWORD *v9; // rax
  unsigned __int64 v10; // r14
  int v11; // r15d
  char *v12; // rdi
  __int64 i; // rcx
  unsigned __int64 v14; // rsi
  const char *v15; // rbx
  char *v16; // rax
  bool v17; // zf
  size_t v19; // rax
  __int64 v20; // rax
  char v21; // al
  __int64 v22; // rcx
  char v23; // al
  char *v24; // rdi
  __int64 v25; // rcx
  char v26; // al
  __int64 v27; // rcx
  char v28; // al
  char *v29; // rbx
  __int64 v30; // rsi
  const char **v31; // rax
  const char **v32; // rdi
  const char ***v33; // rbx
  const char **v34; // rax
  __int64 v35; // rcx
  char v36; // al
  const char **v37; // rax
  __int64 v38; // rcx
  char v39; // al
  char *v40; // rbx
  unsigned __int64 v41; // rdi
  char *v42; // rbx
  unsigned __int64 v43; // rsi
  char *v44; // rdi
  char *v45; // rsi
  const char **v46; // rax
  const char **v47; // r14
  int v48; // eax
  int v49; // eax
  int v50; // eax
  int v51; // eax
  int v52; // edx
  int v53; // eax
  int v54; // eax
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  unsigned __int64 v58; // rdi
  char *v59; // rbx
  __int64 v60; // rsi
  __int64 v61; // rcx
  __int64 v62; // rax
  __int64 v63; // rcx
  char v64; // al
  char *v65; // rbx
  unsigned __int64 v66; // rdi
  __int64 v67; // rcx
  __int64 v68; // rcx
  char v69; // al
  char *v70; // rbx
  unsigned __int64 v71; // rdi
  __int64 v72; // r9
  __int64 v73; // rcx
  char v74; // al
  char *v75; // rbx
  unsigned __int64 v76; // rdi
  _DWORD *v77; // rcx
  int v78; // eax
  _BOOL8 v79; // rbx
  int v80; // eax
  __int64 v81; // rcx
  char v82; // al
  int v83; // r8d
  const char *v84; // rcx
  __int64 v85; // [rsp+20h] [rbp-E0h]
  char *v86; // [rsp+28h] [rbp-D8h]
  char *String; // [rsp+30h] [rbp-D0h]
  char *v88; // [rsp+38h] [rbp-C8h]
  _QWORD v89[64]; // [rsp+60h] [rbp-A0h] BYREF
  int v90; // [rsp+260h] [rbp+160h]
  char *EndPtr; // [rsp+2B0h] [rbp+1B0h] BYREF
  void *Block; // [rsp+2B8h] [rbp+1B8h]
  unsigned __int64 v93; // [rsp+2C0h] [rbp+1C0h]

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
          goto LABEL_15;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = v89;
    v10 = 0;
    v93 = 0;
    v11 = 0;
    v12 = v4;
    Block = v4;
    for ( i = 4; i != 0; --i )
    {
      *v9 = 0;
      v9[1] = 0;
      v9[2] = 0;
      v9[3] = 0;
      v9[4] = 0;
      v9[5] = 0;
      v9[6] = 0;
      v9[7] = 0;
      v9 += 8;
    }
    v90 = 0;
    if ( v5 != 0 )
    {
      while ( 1 )
      {
        v14 = 0;
        v15 = &v12[v10];
        if ( v10 < v5 )
        {
          while ( 1 )
          {
            v16 = &v4[v10++];
            v17 = *v16 == 10;
            v93 = v10;
            if ( v17 )
              break;
            if ( v10 >= v5 )
              goto LABEL_17;
          }
          *v16 = 0;
          v93 = v10;
          Block = v12;
        }
LABEL_17:
        v19 = strlen(v15);
        if ( v19 != 0 && v15[v19 - 1] == 13 )
          v15[v19 - 1] = 0;
        v20 = 0;
        if ( *v15 != 0 )
        {
          do
          {
            if ( v15[v20] == 13 )
              v15[v20] = 0;
            ++v20;
          }
          while ( v15[v20] != 0 );
        }
        if ( *v15 != 0 )
        {
          do
          {
            if ( v14 >= 8 )
              break;
            while ( 1 )
            {
              v21 = *v15;
              if ( *v15 != 32 && v21 != 9 )
                break;
              ++v15;
            }
            if ( v21 == 0 )
              break;
            *(&v85 + v14++) = (__int64)v15;
            do
            {
              if ( v21 == 32 )
                break;
              if ( v21 == 9 )
                break;
              v21 = *++v15;
            }
            while ( v21 != 0 );
            if ( *v15 == 0 )
              break;
            *v15++ = 0;
          }
          while ( *v15 != 0 );
          if ( v14 != 0 )
            break;
        }
LABEL_308:
        if ( v10 >= v5 )
          goto LABEL_313;
      }
      v22 = 0;
      do
      {
        v23 = *(_BYTE *)(v85 + v22++);
        if ( v23 != aNew[v22 - 1] )
        {
          v55 = 0;
          do
          {
            v56 = *(_BYTE *)(v85 + v55++);
            if ( v56 != aStep[v55 - 1] )
            {
              v63 = 0;
              do
              {
                v64 = *(_BYTE *)(v85 + v63++);
                if ( v64 != aReset[v63 - 1] )
                {
                  v68 = 0;
                  do
                  {
                    v69 = *(_BYTE *)(v85 + v68++);
                    if ( v69 != aInfo[v68 - 1] )
                    {
                      v73 = 0;
                      do
                      {
                        v74 = *(_BYTE *)(v85 + v73++);
                        if ( v74 != aRelease[v73 - 1] )
                        {
                          v81 = 0;
                          while ( 1 )
                          {
                            v82 = *(_BYTE *)(v85 + v81++);
                            if ( v82 != aStats[v81 - 1] )
                              goto LABEL_311;
                            if ( v81 == 6 )
                            {
                              if ( v14 != 1 )
                                goto LABEL_311;
                              v83 = v89[0] != 0;
                              if ( v89[1] != 0 )
                                ++v83;
                              if ( v89[2] != 0 )
                                ++v83;
                              if ( v89[3] != 0 )
                                ++v83;
                              if ( v89[4] != 0 )
                                ++v83;
                              if ( v89[5] != 0 )
                                ++v83;
                              if ( v89[6] != 0 )
                                ++v83;
                              if ( v89[7] != 0 )
                                ++v83;
                              if ( v89[8] != 0 )
                                ++v83;
                              if ( v89[9] != 0 )
                                ++v83;
                              if ( v89[10] != 0 )
                                ++v83;
                              if ( v89[11] != 0 )
                                ++v83;
                              if ( v89[12] != 0 )
                                ++v83;
                              if ( v89[13] != 0 )
                                ++v83;
                              if ( v89[14] != 0 )
                                ++v83;
                              if ( v89[15] != 0 )
                                ++v83;
                              if ( v89[16] != 0 )
                                ++v83;
                              if ( v89[17] != 0 )
                                ++v83;
                              if ( v89[18] != 0 )
                                ++v83;
                              if ( v89[19] != 0 )
                                ++v83;
                              if ( v89[20] != 0 )
                                ++v83;
                              if ( v89[21] != 0 )
                                ++v83;
                              if ( v89[22] != 0 )
                                ++v83;
                              if ( v89[23] != 0 )
                                ++v83;
                              if ( v89[24] != 0 )
                                ++v83;
                              if ( v89[25] != 0 )
                                ++v83;
                              if ( v89[26] != 0 )
                                ++v83;
                              if ( v89[27] != 0 )
                                ++v83;
                              if ( v89[28] != 0 )
                                ++v83;
                              if ( v89[29] != 0 )
                                ++v83;
                              if ( v89[30] != 0 )
                                ++v83;
                              if ( v89[31] != 0 )
                                ++v83;
                              if ( v89[32] != 0 )
                                ++v83;
                              if ( v89[33] != 0 )
                                ++v83;
                              if ( v89[34] != 0 )
                                ++v83;
                              if ( v89[35] != 0 )
                                ++v83;
                              if ( v89[36] != 0 )
                                ++v83;
                              if ( v89[37] != 0 )
                                ++v83;
                              if ( v89[38] != 0 )
                                ++v83;
                              if ( v89[39] != 0 )
                                ++v83;
                              if ( v89[40] != 0 )
                                ++v83;
                              if ( v89[41] != 0 )
                                ++v83;
                              if ( v89[42] != 0 )
                                ++v83;
                              if ( v89[43] != 0 )
                                ++v83;
                              if ( v89[44] != 0 )
                                ++v83;
                              if ( v89[45] != 0 )
                                ++v83;
                              if ( v89[46] != 0 )
                                ++v83;
                              if ( v89[47] != 0 )
                                ++v83;
                              if ( v89[48] != 0 )
                                ++v83;
                              if ( v89[49] != 0 )
                                ++v83;
                              if ( v89[50] != 0 )
                                ++v83;
                              if ( v89[51] != 0 )
                                ++v83;
                              if ( v89[52] != 0 )
                                ++v83;
                              if ( v89[53] != 0 )
                                ++v83;
                              if ( v89[54] != 0 )
                                ++v83;
                              if ( v89[55] != 0 )
                                ++v83;
                              if ( v89[56] != 0 )
                                ++v83;
                              if ( v89[57] != 0 )
                                ++v83;
                              if ( v89[58] != 0 )
                                ++v83;
                              if ( v89[59] != 0 )
                                ++v83;
                              if ( v89[60] != 0 )
                                ++v83;
                              if ( v89[61] != 0 )
                                ++v83;
                              if ( v89[62] != 0 )
                                ++v83;
                              if ( v89[63] != 0 )
                                ++v83;
                              sub_1400011C0("stats live=%u slots=%d\n", v90, v83);
                              goto LABEL_308;
                            }
                          }
                        }
                      }
                      while ( v73 != 8 );
                      if ( v14 != 2 )
                        goto LABEL_311;
                      v75 = v86;
                      EndPtr = nullptr;
                      if ( v86 == nullptr )
                        goto LABEL_311;
                      if ( *v86 == 0 )
                        goto LABEL_311;
                      *errno() = 0;
                      v76 = strtoll(v75, &EndPtr, 10);
                      if ( *errno() == 34 || EndPtr == v75 || *EndPtr != 0 )
                        goto LABEL_311;
                      if ( v76 > 0x3F )
                        goto LABEL_310;
                      v77 = (_DWORD *)v89[v76];
                      if ( v77 == nullptr )
                        goto LABEL_310;
                      v89[v76] = 0;
                      v78 = v77[2];
                      v79 = v78 == 1;
                      if ( v78 != 0 )
                      {
                        v80 = v78 - 1;
                        v77[2] = v80;
                        if ( v80 == 0 )
                        {
                          if ( v90 != 0 )
                            --v90;
                          (*(void (__fastcall **)(_DWORD *, _QWORD *))(*(_QWORD *)v77 + 24LL))(v77, v89);
                        }
                      }
                      sub_1400011C0("release %lld freed=%d live=%u\n", v76, v79, v90);
                      v12 = (char *)Block;
                      goto LABEL_308;
                    }
                  }
                  while ( v68 != 5 );
                  if ( v14 != 2 )
                    goto LABEL_311;
                  v70 = v86;
                  EndPtr = nullptr;
                  if ( v86 == nullptr )
                    goto LABEL_311;
                  if ( *v86 == 0 )
                    goto LABEL_311;
                  *errno() = 0;
                  v71 = strtoll(v70, &EndPtr, 10);
                  if ( *errno() == 34 || EndPtr == v70 || *EndPtr != 0 )
                    goto LABEL_311;
                  if ( v71 <= 0x3F )
                  {
                    v72 = v89[v71];
                    if ( v72 != 0 )
                    {
                      sub_1400011C0("%lld %s refs=%u\n", v71, **(const char ***)v72, *(_DWORD *)(v72 + 8));
                      v12 = (char *)Block;
                      goto LABEL_308;
                    }
                  }
                  goto LABEL_310;
                }
              }
              while ( v63 != 6 );
              if ( v14 != 2 )
                goto LABEL_311;
              v65 = v86;
              EndPtr = nullptr;
              if ( v86 == nullptr )
                goto LABEL_311;
              if ( *v86 == 0 )
                goto LABEL_311;
              *errno() = 0;
              v66 = strtoll(v65, &EndPtr, 10);
              if ( *errno() == 34 || EndPtr == v65 || *EndPtr != 0 )
                goto LABEL_311;
              if ( v66 <= 0x3F )
              {
                v67 = v89[v66];
                if ( v67 != 0 )
                {
                  (*(void (__fastcall **)(__int64))(*(_QWORD *)v67 + 16LL))(v67);
                  sub_1400011C0("%lld reset\n", v66);
                  v12 = (char *)Block;
                  goto LABEL_308;
                }
              }
LABEL_310:
              v84 = "ERR handle";
              goto LABEL_312;
            }
          }
          while ( v55 != 5 );
          if ( v14 == 3 )
          {
            v57 = v86;
            EndPtr = nullptr;
            if ( v86 != nullptr && *v86 != 0 )
            {
              *errno() = 0;
              v58 = strtoll(v57, &EndPtr, 10);
              if ( *errno() != 34 && EndPtr != v57 && *EndPtr == 0 )
              {
                v59 = String;
                EndPtr = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *errno() = 0;
                  v60 = strtoll(v59, &EndPtr, 10);
                  if ( *errno() != 34 && EndPtr != v59 && *EndPtr == 0 )
                  {
                    if ( v58 <= 0x3F )
                    {
                      v61 = v89[v58];
                      if ( v61 != 0 )
                      {
                        v62 = (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v61 + 8LL))(v61, v60);
                        sub_1400011C0("%lld step %lld\n", v58, v62);
                        v12 = (char *)Block;
                        goto LABEL_308;
                      }
                    }
                    goto LABEL_310;
                  }
                }
              }
            }
          }
          goto LABEL_311;
        }
      }
      while ( v22 != 4 );
      if ( v14 >= 2 )
      {
        v24 = v86;
        v25 = 0;
        do
        {
          v26 = v86[v25++];
          if ( v26 != aScale[v25 - 1] )
          {
            v27 = 0;
            while ( 1 )
            {
              v28 = v86[v27++];
              if ( v28 != aOffset[v27 - 1] )
                break;
              if ( v27 == 7 )
                goto LABEL_48;
            }
            v35 = 0;
            do
            {
              v36 = v86[v35++];
              if ( v36 != aAccum[v35 - 1] )
              {
                v38 = 0;
                while ( 1 )
                {
                  v39 = v86[v38++];
                  if ( v39 != aMix[v38 - 1] )
                    goto LABEL_311;
                  if ( v38 == 4 )
                  {
                    if ( v14 != 4 )
                      goto LABEL_311;
                    v40 = String;
                    EndPtr = nullptr;
                    if ( String == nullptr )
                      goto LABEL_311;
                    if ( *String == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v41 = strtoll(v40, &EndPtr, 10);
                    if ( *errno() == 34 )
                      goto LABEL_311;
                    if ( EndPtr == v40 )
                      goto LABEL_311;
                    if ( *EndPtr != 0 )
                      goto LABEL_311;
                    v42 = v88;
                    EndPtr = nullptr;
                    if ( v88 == nullptr )
                      goto LABEL_311;
                    if ( *v88 == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v43 = strtoll(v42, &EndPtr, 10);
                    if ( *errno() == 34 || EndPtr == v42 || *EndPtr != 0 )
                      goto LABEL_311;
                    if ( v41 > 0x3F )
                      goto LABEL_310;
                    if ( v43 > 0x3F )
                      goto LABEL_310;
                    v44 = (char *)v89[v41];
                    if ( v44 == nullptr )
                      goto LABEL_310;
                    v45 = (char *)v89[v43];
                    if ( v45 == nullptr )
                      goto LABEL_310;
                    v46 = (const char **)malloc(0x10u);
                    v47 = v46;
                    if ( v46 != nullptr )
                    {
                      *v46 = v44;
                      v46[1] = v45;
                      qword_140004138 = (__int64)"mix";
                      qword_140004140 = (__int64)sub_140001080;
                      qword_140004148 = (__int64)sub_1400010D0;
                      qword_140004150 = (__int64)sub_140001100;
                      v17 = (*((_DWORD *)v44 + 2))++ == -1;
                      if ( v17 )
                        *((_DWORD *)v44 + 2) = 1;
                      v17 = (*((_DWORD *)v45 + 2))++ == -1;
                      if ( v17 )
                        *((_DWORD *)v45 + 2) = 1;
                      v33 = (const char ***)malloc(0x18u);
                      if ( v33 != nullptr )
                      {
                        *((_DWORD *)v33 + 2) = 1;
                        *v33 = (const char **)&qword_140004138;
                        v33[2] = v47;
                      }
                      else
                      {
                        v48 = *((_DWORD *)v44 + 2);
                        if ( v48 != 0 )
                        {
                          v49 = v48 - 1;
                          *((_DWORD *)v44 + 2) = v49;
                          if ( v49 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v44 + 24LL))(v44, 0);
                        }
                        v50 = *((_DWORD *)v45 + 2);
                        if ( v50 != 0 )
                        {
                          v51 = v50 - 1;
                          *((_DWORD *)v45 + 2) = v51;
                          if ( v51 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v45 + 24LL))(v45, 0);
                        }
                        free(v47);
                      }
                    }
                    else
                    {
                      v33 = nullptr;
                    }
                    v10 = v93;
                    goto LABEL_107;
                  }
                }
              }
            }
            while ( v35 != 6 );
            if ( v14 != 2 )
              goto LABEL_311;
            v37 = (const char **)malloc(8u);
            v32 = v37;
            if ( v37 == nullptr )
            {
              v33 = nullptr;
              goto LABEL_107;
            }
            *v37 = nullptr;
            qword_140004158 = (__int64)"accum";
            qword_140004160 = (__int64)sub_140001060;
            qword_140004168 = (__int64)sub_140001070;
            qword_140004170 = (__int64)sub_140001020;
            v33 = (const char ***)malloc(0x18u);
            if ( v33 != nullptr )
            {
              *((_DWORD *)v33 + 2) = 1;
              *v33 = (const char **)&qword_140004158;
              v33[2] = v32;
              goto LABEL_107;
            }
            goto LABEL_71;
          }
        }
        while ( v25 != 6 );
LABEL_48:
        if ( v14 != 3 )
          goto LABEL_311;
        v29 = String;
        EndPtr = nullptr;
        if ( String == nullptr )
          goto LABEL_311;
        if ( *String == 0 )
          goto LABEL_311;
        *errno() = 0;
        v30 = strtoll(v29, &EndPtr, 10);
        if ( *errno() == 34 || EndPtr == v29 || *EndPtr != 0 )
          goto LABEL_311;
        if ( *v24 == 115 )
        {
          v31 = (const char **)malloc(8u);
          v32 = v31;
          if ( v31 == nullptr )
          {
            v33 = nullptr;
            goto LABEL_107;
          }
          *v31 = (const char *)v30;
          qword_140004118 = (__int64)"scale";
          qword_140004120 = (__int64)sub_140001000;
          qword_140004128 = (__int64)guard_check_icall_nop;
          qword_140004130 = (__int64)sub_140001020;
          v33 = (const char ***)malloc(0x18u);
          if ( v33 != nullptr )
          {
            *((_DWORD *)v33 + 2) = 1;
            *v33 = (const char **)&qword_140004118;
            v33[2] = v32;
            goto LABEL_107;
          }
        }
        else
        {
          v34 = (const char **)malloc(8u);
          v32 = v34;
          if ( v34 == nullptr )
          {
            v33 = nullptr;
            goto LABEL_107;
          }
          *v34 = (const char *)v30;
          qword_140004178 = (__int64)"offset";
          qword_140004180 = (__int64)sub_140001050;
          qword_140004188 = (__int64)guard_check_icall_nop;
          qword_140004190 = (__int64)sub_140001020;
          v33 = (const char ***)malloc(0x18u);
          if ( v33 != nullptr )
          {
            *((_DWORD *)v33 + 2) = 1;
            *v33 = (const char **)&qword_140004178;
            v33[2] = v32;
            goto LABEL_107;
          }
        }
LABEL_71:
        free(v32);
LABEL_107:
        if ( v33 != nullptr )
        {
          v52 = 0;
          while ( v89[v52] != 0 )
          {
            if ( ++v52 >= 64 )
              goto LABEL_111;
          }
          if ( v52 >= 0 )
          {
            v89[v52] = v33;
            ++v90;
            sub_1400011C0("new %d %s\n", v52, **v33);
            v12 = (char *)Block;
            goto LABEL_308;
          }
LABEL_111:
          v53 = *((_DWORD *)v33 + 2);
          if ( v53 != 0 )
          {
            v54 = v53 - 1;
            *((_DWORD *)v33 + 2) = v54;
            if ( v54 == 0 )
            {
              if ( v90 != 0 )
                --v90;
              ((void (__fastcall *)(const char ***, _QWORD *))(*v33)[3])(v33, v89);
            }
          }
        }
        puts("ERR mem");
        v11 = 5;
        goto LABEL_313;
      }
LABEL_311:
      v84 = "ERR cmd";
LABEL_312:
      puts(v84);
      v11 = 2;
    }
LABEL_313:
    free(Block);
    return v11;
  }
  else
  {
LABEL_15:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140001220 main (size=3711) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r13
  unsigned __int64 v5; // r12
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  _OWORD *v9; // rax
  unsigned __int64 v10; // r14
  int v11; // r15d
  char *v12; // rdi
  __int64 i; // rcx
  unsigned __int64 v14; // rsi
  const char *v15; // rbx
  char *v16; // rax
  bool v17; // zf
  size_t v19; // rax
  __int64 v20; // rax
  char v21; // al
  __int64 v22; // rcx
  char v23; // al
  char *v24; // rdi
  __int64 v25; // rcx
  char v26; // al
  __int64 v27; // rcx
  char v28; // al
  char *v29; // rbx
  __int64 v30; // rsi
  const char **v31; // rax
  const char **v32; // rdi
  const char ***v33; // rbx
  const char **v34; // rax
  __int64 v35; // rcx
  char v36; // al
  const char **v37; // rax
  __int64 v38; // rcx
  char v39; // al
  char *v40; // rbx
  unsigned __int64 v41; // rdi
  char *v42; // rbx
  unsigned __int64 v43; // rsi
  char *v44; // rdi
  char *v45; // rsi
  const char **v46; // rax
  const char **v47; // r14
  int v48; // eax
  int v49; // eax
  int v50; // eax
  int v51; // eax
  int v52; // edx
  int v53; // eax
  int v54; // eax
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  unsigned __int64 v58; // rdi
  char *v59; // rbx
  __int64 v60; // rsi
  __int64 v61; // rcx
  __int64 v62; // rax
  __int64 v63; // rcx
  char v64; // al
  char *v65; // rbx
  unsigned __int64 v66; // rdi
  __int64 v67; // rcx
  __int64 v68; // rcx
  char v69; // al
  char *v70; // rbx
  unsigned __int64 v71; // rdi
  __int64 v72; // r9
  __int64 v73; // rcx
  char v74; // al
  char *v75; // rbx
  unsigned __int64 v76; // rdi
  _DWORD *v77; // rcx
  int v78; // eax
  _BOOL8 v79; // rbx
  int v80; // eax
  __int64 v81; // rcx
  char v82; // al
  int v83; // r8d
  const char *v84; // rcx
  __int64 v85; // [rsp+20h] [rbp-E0h]
  char *v86; // [rsp+28h] [rbp-D8h]
  char *String; // [rsp+30h] [rbp-D0h]
  char *v88; // [rsp+38h] [rbp-C8h]
  _QWORD v89[64]; // [rsp+60h] [rbp-A0h] BYREF
  int v90; // [rsp+260h] [rbp+160h]
  char *EndPtr; // [rsp+2B0h] [rbp+1B0h] BYREF
  void *Block; // [rsp+2B8h] [rbp+1B8h]
  unsigned __int64 v93; // [rsp+2C0h] [rbp+1C0h]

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
          goto LABEL_15;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = v89;
    v10 = 0;
    v93 = 0;
    v11 = 0;
    v12 = v4;
    Block = v4;
    for ( i = 4; i != 0; --i )
    {
      *v9 = 0;
      v9[1] = 0;
      v9[2] = 0;
      v9[3] = 0;
      v9[4] = 0;
      v9[5] = 0;
      v9[6] = 0;
      v9[7] = 0;
      v9 += 8;
    }
    v90 = 0;
    if ( v5 != 0 )
    {
      while ( 1 )
      {
        v14 = 0;
        v15 = &v12[v10];
        if ( v10 < v5 )
        {
          while ( 1 )
          {
            v16 = &v4[v10++];
            v17 = *v16 == 10;
            v93 = v10;
            if ( v17 )
              break;
            if ( v10 >= v5 )
              goto LABEL_17;
          }
          *v16 = 0;
          v93 = v10;
          Block = v12;
        }
LABEL_17:
        v19 = strlen(v15);
        if ( v19 != 0 && v15[v19 - 1] == 13 )
          v15[v19 - 1] = 0;
        v20 = 0;
        if ( *v15 != 0 )
        {
          do
          {
            if ( v15[v20] == 13 )
              v15[v20] = 0;
            ++v20;
          }
          while ( v15[v20] != 0 );
        }
        if ( *v15 != 0 )
        {
          do
          {
            if ( v14 >= 8 )
              break;
            while ( 1 )
            {
              v21 = *v15;
              if ( *v15 != 32 && v21 != 9 )
                break;
              ++v15;
            }
            if ( v21 == 0 )
              break;
            *(&v85 + v14++) = (__int64)v15;
            do
            {
              if ( v21 == 32 )
                break;
              if ( v21 == 9 )
                break;
              v21 = *++v15;
            }
            while ( v21 != 0 );
            if ( *v15 == 0 )
              break;
            *v15++ = 0;
          }
          while ( *v15 != 0 );
          if ( v14 != 0 )
            break;
        }
LABEL_308:
        if ( v10 >= v5 )
          goto LABEL_313;
      }
      v22 = 0;
      do
      {
        v23 = *(_BYTE *)(v85 + v22++);
        if ( v23 != aNew[v22 - 1] )
        {
          v55 = 0;
          do
          {
            v56 = *(_BYTE *)(v85 + v55++);
            if ( v56 != aStep[v55 - 1] )
            {
              v63 = 0;
              do
              {
                v64 = *(_BYTE *)(v85 + v63++);
                if ( v64 != aReset[v63 - 1] )
                {
                  v68 = 0;
                  do
                  {
                    v69 = *(_BYTE *)(v85 + v68++);
                    if ( v69 != aInfo[v68 - 1] )
                    {
                      v73 = 0;
                      do
                      {
                        v74 = *(_BYTE *)(v85 + v73++);
                        if ( v74 != aRelease[v73 - 1] )
                        {
                          v81 = 0;
                          while ( 1 )
                          {
                            v82 = *(_BYTE *)(v85 + v81++);
                            if ( v82 != aStats[v81 - 1] )
                              goto LABEL_311;
                            if ( v81 == 6 )
                            {
                              if ( v14 != 1 )
                                goto LABEL_311;
                              v83 = v89[0] != 0;
                              if ( v89[1] != 0 )
                                ++v83;
                              if ( v89[2] != 0 )
                                ++v83;
                              if ( v89[3] != 0 )
                                ++v83;
                              if ( v89[4] != 0 )
                                ++v83;
                              if ( v89[5] != 0 )
                                ++v83;
                              if ( v89[6] != 0 )
                                ++v83;
                              if ( v89[7] != 0 )
                                ++v83;
                              if ( v89[8] != 0 )
                                ++v83;
                              if ( v89[9] != 0 )
                                ++v83;
                              if ( v89[10] != 0 )
                                ++v83;
                              if ( v89[11] != 0 )
                                ++v83;
                              if ( v89[12] != 0 )
                                ++v83;
                              if ( v89[13] != 0 )
                                ++v83;
                              if ( v89[14] != 0 )
                                ++v83;
                              if ( v89[15] != 0 )
                                ++v83;
                              if ( v89[16] != 0 )
                                ++v83;
                              if ( v89[17] != 0 )
                                ++v83;
                              if ( v89[18] != 0 )
                                ++v83;
                              if ( v89[19] != 0 )
                                ++v83;
                              if ( v89[20] != 0 )
                                ++v83;
                              if ( v89[21] != 0 )
                                ++v83;
                              if ( v89[22] != 0 )
                                ++v83;
                              if ( v89[23] != 0 )
                                ++v83;
                              if ( v89[24] != 0 )
                                ++v83;
                              if ( v89[25] != 0 )
                                ++v83;
                              if ( v89[26] != 0 )
                                ++v83;
                              if ( v89[27] != 0 )
                                ++v83;
                              if ( v89[28] != 0 )
                                ++v83;
                              if ( v89[29] != 0 )
                                ++v83;
                              if ( v89[30] != 0 )
                                ++v83;
                              if ( v89[31] != 0 )
                                ++v83;
                              if ( v89[32] != 0 )
                                ++v83;
                              if ( v89[33] != 0 )
                                ++v83;
                              if ( v89[34] != 0 )
                                ++v83;
                              if ( v89[35] != 0 )
                                ++v83;
                              if ( v89[36] != 0 )
                                ++v83;
                              if ( v89[37] != 0 )
                                ++v83;
                              if ( v89[38] != 0 )
                                ++v83;
                              if ( v89[39] != 0 )
                                ++v83;
                              if ( v89[40] != 0 )
                                ++v83;
                              if ( v89[41] != 0 )
                                ++v83;
                              if ( v89[42] != 0 )
                                ++v83;
                              if ( v89[43] != 0 )
                                ++v83;
                              if ( v89[44] != 0 )
                                ++v83;
                              if ( v89[45] != 0 )
                                ++v83;
                              if ( v89[46] != 0 )
                                ++v83;
                              if ( v89[47] != 0 )
                                ++v83;
                              if ( v89[48] != 0 )
                                ++v83;
                              if ( v89[49] != 0 )
                                ++v83;
                              if ( v89[50] != 0 )
                                ++v83;
                              if ( v89[51] != 0 )
                                ++v83;
                              if ( v89[52] != 0 )
                                ++v83;
                              if ( v89[53] != 0 )
                                ++v83;
                              if ( v89[54] != 0 )
                                ++v83;
                              if ( v89[55] != 0 )
                                ++v83;
                              if ( v89[56] != 0 )
                                ++v83;
                              if ( v89[57] != 0 )
                                ++v83;
                              if ( v89[58] != 0 )
                                ++v83;
                              if ( v89[59] != 0 )
                                ++v83;
                              if ( v89[60] != 0 )
                                ++v83;
                              if ( v89[61] != 0 )
                                ++v83;
                              if ( v89[62] != 0 )
                                ++v83;
                              if ( v89[63] != 0 )
                                ++v83;
                              sub_1400011C0("stats live=%u slots=%d\n", v90, v83);
                              goto LABEL_308;
                            }
                          }
                        }
                      }
                      while ( v73 != 8 );
                      if ( v14 != 2 )
                        goto LABEL_311;
                      v75 = v86;
                      EndPtr = nullptr;
                      if ( v86 == nullptr )
                        goto LABEL_311;
                      if ( *v86 == 0 )
                        goto LABEL_311;
                      *errno() = 0;
                      v76 = strtoll(v75, &EndPtr, 10);
                      if ( *errno() == 34 || EndPtr == v75 || *EndPtr != 0 )
                        goto LABEL_311;
                      if ( v76 > 0x3F )
                        goto LABEL_310;
                      v77 = (_DWORD *)v89[v76];
                      if ( v77 == nullptr )
                        goto LABEL_310;
                      v89[v76] = 0;
                      v78 = v77[2];
                      v79 = v78 == 1;
                      if ( v78 != 0 )
                      {
                        v80 = v78 - 1;
                        v77[2] = v80;
                        if ( v80 == 0 )
                        {
                          if ( v90 != 0 )
                            --v90;
                          (*(void (__fastcall **)(_DWORD *, _QWORD *))(*(_QWORD *)v77 + 24LL))(v77, v89);
                        }
                      }
                      sub_1400011C0("release %lld freed=%d live=%u\n", v76, v79, v90);
                      v12 = (char *)Block;
                      goto LABEL_308;
                    }
                  }
                  while ( v68 != 5 );
                  if ( v14 != 2 )
                    goto LABEL_311;
                  v70 = v86;
                  EndPtr = nullptr;
                  if ( v86 == nullptr )
                    goto LABEL_311;
                  if ( *v86 == 0 )
                    goto LABEL_311;
                  *errno() = 0;
                  v71 = strtoll(v70, &EndPtr, 10);
                  if ( *errno() == 34 || EndPtr == v70 || *EndPtr != 0 )
                    goto LABEL_311;
                  if ( v71 <= 0x3F )
                  {
                    v72 = v89[v71];
                    if ( v72 != 0 )
                    {
                      sub_1400011C0("%lld %s refs=%u\n", v71, **(const char ***)v72, *(_DWORD *)(v72 + 8));
                      v12 = (char *)Block;
                      goto LABEL_308;
                    }
                  }
                  goto LABEL_310;
                }
              }
              while ( v63 != 6 );
              if ( v14 != 2 )
                goto LABEL_311;
              v65 = v86;
              EndPtr = nullptr;
              if ( v86 == nullptr )
                goto LABEL_311;
              if ( *v86 == 0 )
                goto LABEL_311;
              *errno() = 0;
              v66 = strtoll(v65, &EndPtr, 10);
              if ( *errno() == 34 || EndPtr == v65 || *EndPtr != 0 )
                goto LABEL_311;
              if ( v66 <= 0x3F )
              {
                v67 = v89[v66];
                if ( v67 != 0 )
                {
                  (*(void (__fastcall **)(__int64))(*(_QWORD *)v67 + 16LL))(v67);
                  sub_1400011C0("%lld reset\n", v66);
                  v12 = (char *)Block;
                  goto LABEL_308;
                }
              }
LABEL_310:
              v84 = "ERR handle";
              goto LABEL_312;
            }
          }
          while ( v55 != 5 );
          if ( v14 == 3 )
          {
            v57 = v86;
            EndPtr = nullptr;
            if ( v86 != nullptr && *v86 != 0 )
            {
              *errno() = 0;
              v58 = strtoll(v57, &EndPtr, 10);
              if ( *errno() != 34 && EndPtr != v57 && *EndPtr == 0 )
              {
                v59 = String;
                EndPtr = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *errno() = 0;
                  v60 = strtoll(v59, &EndPtr, 10);
                  if ( *errno() != 34 && EndPtr != v59 && *EndPtr == 0 )
                  {
                    if ( v58 <= 0x3F )
                    {
                      v61 = v89[v58];
                      if ( v61 != 0 )
                      {
                        v62 = (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v61 + 8LL))(v61, v60);
                        sub_1400011C0("%lld step %lld\n", v58, v62);
                        v12 = (char *)Block;
                        goto LABEL_308;
                      }
                    }
                    goto LABEL_310;
                  }
                }
              }
            }
          }
          goto LABEL_311;
        }
      }
      while ( v22 != 4 );
      if ( v14 >= 2 )
      {
        v24 = v86;
        v25 = 0;
        do
        {
          v26 = v86[v25++];
          if ( v26 != aScale[v25 - 1] )
          {
            v27 = 0;
            while ( 1 )
            {
              v28 = v86[v27++];
              if ( v28 != aOffset[v27 - 1] )
                break;
              if ( v27 == 7 )
                goto LABEL_48;
            }
            v35 = 0;
            do
            {
              v36 = v86[v35++];
              if ( v36 != aAccum[v35 - 1] )
              {
                v38 = 0;
                while ( 1 )
                {
                  v39 = v86[v38++];
                  if ( v39 != aMix[v38 - 1] )
                    goto LABEL_311;
                  if ( v38 == 4 )
                  {
                    if ( v14 != 4 )
                      goto LABEL_311;
                    v40 = String;
                    EndPtr = nullptr;
                    if ( String == nullptr )
                      goto LABEL_311;
                    if ( *String == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v41 = strtoll(v40, &EndPtr, 10);
                    if ( *errno() == 34 )
                      goto LABEL_311;
                    if ( EndPtr == v40 )
                      goto LABEL_311;
                    if ( *EndPtr != 0 )
                      goto LABEL_311;
                    v42 = v88;
                    EndPtr = nullptr;
                    if ( v88 == nullptr )
                      goto LABEL_311;
                    if ( *v88 == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v43 = strtoll(v42, &EndPtr, 10);
                    if ( *errno() == 34 || EndPtr == v42 || *EndPtr != 0 )
                      goto LABEL_311;
                    if ( v41 > 0x3F )
                      goto LABEL_310;
                    if ( v43 > 0x3F )
                      goto LABEL_310;
                    v44 = (char *)v89[v41];
                    if ( v44 == nullptr )
                      goto LABEL_310;
                    v45 = (char *)v89[v43];
                    if ( v45 == nullptr )
                      goto LABEL_310;
                    v46 = (const char **)malloc(0x10u);
                    v47 = v46;
                    if ( v46 != nullptr )
                    {
                      *v46 = v44;
                      v46[1] = v45;
                      qword_140004138 = (__int64)"mix";
                      qword_140004140 = (__int64)sub_140001080;
                      qword_140004148 = (__int64)sub_1400010D0;
                      qword_140004150 = (__int64)sub_140001100;
                      v17 = (*((_DWORD *)v44 + 2))++ == -1;
                      if ( v17 )
                        *((_DWORD *)v44 + 2) = 1;
                      v17 = (*((_DWORD *)v45 + 2))++ == -1;
                      if ( v17 )
                        *((_DWORD *)v45 + 2) = 1;
                      v33 = (const char ***)malloc(0x18u);
                      if ( v33 != nullptr )
                      {
                        *((_DWORD *)v33 + 2) = 1;
                        *v33 = (const char **)&qword_140004138;
                        v33[2] = v47;
                      }
                      else
                      {
                        v48 = *((_DWORD *)v44 + 2);
                        if ( v48 != 0 )
                        {
                          v49 = v48 - 1;
                          *((_DWORD *)v44 + 2) = v49;
                          if ( v49 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v44 + 24LL))(v44, 0);
                        }
                        v50 = *((_DWORD *)v45 + 2);
                        if ( v50 != 0 )
                        {
                          v51 = v50 - 1;
                          *((_DWORD *)v45 + 2) = v51;
                          if ( v51 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v45 + 24LL))(v45, 0);
                        }
                        free(v47);
                      }
                    }
                    else
                    {
                      v33 = nullptr;
                    }
                    v10 = v93;
                    goto LABEL_107;
                  }
                }
              }
            }
            while ( v35 != 6 );
            if ( v14 != 2 )
              goto LABEL_311;
            v37 = (const char **)malloc(8u);
            v32 = v37;
            if ( v37 == nullptr )
            {
              v33 = nullptr;
              goto LABEL_107;
            }
            *v37 = nullptr;
            qword_140004158 = (__int64)"accum";
            qword_140004160 = (__int64)sub_140001060;
            qword_140004168 = (__int64)sub_140001070;
            qword_140004170 = (__int64)sub_140001020;
            v33 = (const char ***)malloc(0x18u);
            if ( v33 != nullptr )
            {
              *((_DWORD *)v33 + 2) = 1;
              *v33 = (const char **)&qword_140004158;
              v33[2] = v32;
              goto LABEL_107;
            }
            goto LABEL_71;
          }
        }
        while ( v25 != 6 );
LABEL_48:
        if ( v14 != 3 )
          goto LABEL_311;
        v29 = String;
        EndPtr = nullptr;
        if ( String == nullptr )
          goto LABEL_311;
        if ( *String == 0 )
          goto LABEL_311;
        *errno() = 0;
        v30 = strtoll(v29, &EndPtr, 10);
        if ( *errno() == 34 || EndPtr == v29 || *EndPtr != 0 )
          goto LABEL_311;
        if ( *v24 == 115 )
        {
          v31 = (const char **)malloc(8u);
          v32 = v31;
          if ( v31 == nullptr )
          {
            v33 = nullptr;
            goto LABEL_107;
          }
          *v31 = (const char *)v30;
          qword_140004118 = (__int64)"scale";
          qword_140004120 = (__int64)sub_140001000;
          qword_140004128 = (__int64)guard_check_icall_nop;
          qword_140004130 = (__int64)sub_140001020;
          v33 = (const char ***)malloc(0x18u);
          if ( v33 != nullptr )
          {
            *((_DWORD *)v33 + 2) = 1;
            *v33 = (const char **)&qword_140004118;
            v33[2] = v32;
            goto LABEL_107;
          }
        }
        else
        {
          v34 = (const char **)malloc(8u);
          v32 = v34;
          if ( v34 == nullptr )
          {
            v33 = nullptr;
            goto LABEL_107;
          }
          *v34 = (const char *)v30;
          qword_140004178 = (__int64)"offset";
          qword_140004180 = (__int64)sub_140001050;
          qword_140004188 = (__int64)guard_check_icall_nop;
          qword_140004190 = (__int64)sub_140001020;
          v33 = (const char ***)malloc(0x18u);
          if ( v33 != nullptr )
          {
            *((_DWORD *)v33 + 2) = 1;
            *v33 = (const char **)&qword_140004178;
            v33[2] = v32;
            goto LABEL_107;
          }
        }
LABEL_71:
        free(v32);
LABEL_107:
        if ( v33 != nullptr )
        {
          v52 = 0;
          while ( v89[v52] != 0 )
          {
            if ( ++v52 >= 64 )
              goto LABEL_111;
          }
          if ( v52 >= 0 )
          {
            v89[v52] = v33;
            ++v90;
            sub_1400011C0("new %d %s\n", v52, **v33);
            v12 = (char *)Block;
            goto LABEL_308;
          }
LABEL_111:
          v53 = *((_DWORD *)v33 + 2);
          if ( v53 != 0 )
          {
            v54 = v53 - 1;
            *((_DWORD *)v33 + 2) = v54;
            if ( v54 == 0 )
            {
              if ( v90 != 0 )
                --v90;
              ((void (__fastcall *)(const char ***, _QWORD *))(*v33)[3])(v33, v89);
            }
          }
        }
        puts("ERR mem");
        v11 = 5;
        goto LABEL_313;
      }
LABEL_311:
      v84 = "ERR cmd";
LABEL_312:
      puts(v84);
      v11 = 2;
    }
LABEL_313:
    free(Block);
    return v11;
  }
  else
  {
LABEL_15:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140002670 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002B20 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002B40 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
