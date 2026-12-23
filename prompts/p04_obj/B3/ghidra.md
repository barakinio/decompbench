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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001010 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001020 FUN_140001020 (size=42) ----

void FUN_140001020(void *param_1)

{
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
                    /* WARNING: Could not recover jumptable at 0x000140001043. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001080 FUN_140001080 (size=67) ----

longlong FUN_140001080(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  lVar3 = (**(code **)(*(longlong *)*puVar1 + 8))();
  plVar2 = (longlong *)puVar1[1];
  lVar4 = (**(code **)(*plVar2 + 8))(plVar2,param_2);
  return lVar4 + lVar3;
}

// ---- 0x1400010D0 FUN_1400010d0 (size=35) ----

void FUN_1400010d0(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))();
                    /* WARNING: Could not recover jumptable at 0x0001400010ef. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)puVar1[1] + 0x10))();
  return;
}

// ---- 0x140001100 FUN_140001100 (size=176) ----

void FUN_140001100(void *param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  int iVar3;
  
  plVar1 = *(longlong **)((longlong)param_1 + 0x10);
  plVar2 = (longlong *)*plVar1;
  if (((plVar2 != (longlong *)0x0) && ((int)plVar2[1] != 0)) &&
     (iVar3 = (int)plVar2[1] + -1, *(int *)(plVar2 + 1) = iVar3, iVar3 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*plVar2 + 0x18))();
  }
  plVar1 = (longlong *)plVar1[1];
  if (((plVar1 != (longlong *)0x0) && ((int)plVar1[1] != 0)) &&
     (iVar3 = (int)plVar1[1] + -1, *(int *)(plVar1 + 1) = iVar3, iVar3 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*plVar1 + 0x18))(plVar1,param_2);
  }
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
                    /* WARNING: Could not recover jumptable at 0x0001400011a9. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x1400011B0 FUN_1400011b0 (size=8) ----

undefined * FUN_1400011b0(void)

{
  return &DAT_1400041a8;
}

// ---- 0x1400011C0 FUN_1400011c0 (size=85) ----

void FUN_1400011c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_1400011b0();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001220 FUN_140001220 (size=3711) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001220(void)

{
  char *pcVar1;
  longlong *plVar2;
  char cVar3;
  int iVar4;
  void *pvVar5;
  void *pvVar6;
  FILE *_File;
  size_t sVar7;
  longlong *plVar8;
  int *piVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  longlong *_Memory;
  longlong lVar13;
  longlong lVar14;
  size_t sVar15;
  char *pcVar16;
  ulonglong uVar17;
  size_t sVar18;
  ulonglong uVar19;
  undefined8 uVar20;
  char *local_res8;
  void *local_res10;
  ulonglong local_res18;
  longlong local_288;
  char *local_280;
  char *local_278;
  char *local_270;
  longlong local_248 [64];
  uint local_48;
  
  sVar15 = 0x1000;
  pvVar5 = malloc(0x1000);
  if (pvVar5 != (void *)0x0) {
    sVar18 = 0;
    do {
      pvVar6 = pvVar5;
      if (sVar18 == sVar15) {
        sVar15 = sVar15 * 2;
        pvVar6 = realloc(pvVar5,sVar15);
        if (pvVar6 == (void *)0x0) {
          free(pvVar5);
          goto LAB_140001353;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)(sVar18 + (longlong)pvVar6),1,sVar15 - sVar18,_File);
      sVar18 = sVar18 + sVar7;
      pvVar5 = pvVar6;
    } while (sVar7 != 0);
    if (pvVar6 != (void *)0x0) {
      plVar8 = local_248;
      uVar19 = 0;
      local_res18 = 0;
      uVar20 = 0;
      lVar13 = 4;
      do {
        *plVar8 = 0;
        plVar8[1] = 0;
        plVar8[2] = 0;
        plVar8[3] = 0;
        plVar8[4] = 0;
        plVar8[5] = 0;
        plVar8[6] = 0;
        plVar8[7] = 0;
        plVar8[8] = 0;
        plVar8[9] = 0;
        plVar8[10] = 0;
        plVar8[0xb] = 0;
        plVar8[0xc] = 0;
        plVar8[0xd] = 0;
        plVar8[0xe] = 0;
        plVar8[0xf] = 0;
        plVar8 = plVar8 + 0x10;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      local_48 = 0;
      local_res10 = pvVar6;
      if (sVar18 == 0) {
LAB_140002070:
        free(local_res10);
        return uVar20;
      }
LAB_140001324:
      uVar17 = 0;
      pcVar16 = (char *)((longlong)pvVar5 + uVar19);
      do {
        if (sVar18 <= uVar19) goto LAB_140001385;
        pcVar1 = (char *)(uVar19 + (longlong)pvVar6);
        uVar19 = uVar19 + 1;
        local_res18 = uVar19;
      } while (*pcVar1 != '\n');
      *pcVar1 = '\0';
      local_res10 = pvVar5;
LAB_140001385:
      sVar15 = strlen(pcVar16);
      if ((sVar15 != 0) && (pcVar16[sVar15 - 1] == '\r')) {
        pcVar16[sVar15 - 1] = '\0';
      }
      lVar13 = 0;
      cVar3 = *pcVar16;
      while (cVar3 != '\0') {
        if (pcVar16[lVar13] == '\r') {
          pcVar16[lVar13] = '\0';
        }
        lVar13 = lVar13 + 1;
        cVar3 = pcVar16[lVar13];
      }
      if (*pcVar16 != '\0') {
        do {
          if (7 < uVar17) break;
          for (; (cVar3 = *pcVar16, cVar3 == ' ' || (cVar3 == '\t')); pcVar16 = pcVar16 + 1) {
          }
          if (cVar3 == '\0') break;
          (&local_288)[uVar17] = (longlong)pcVar16;
          uVar17 = uVar17 + 1;
          do {
            if ((cVar3 == ' ') || (cVar3 == '\t')) break;
            cVar3 = pcVar16[1];
            pcVar16 = pcVar16 + 1;
          } while (cVar3 != '\0');
          if (*pcVar16 == '\0') break;
          *pcVar16 = '\0';
          pcVar16 = pcVar16 + 1;
        } while (*pcVar16 != '\0');
        pcVar1 = local_278;
        pcVar16 = local_280;
        if (uVar17 == 0) goto LAB_140002041;
        lVar13 = 0;
        do {
          lVar14 = lVar13 + 1;
          if (*(char *)(local_288 + lVar13) != (&DAT_140003278)[lVar13]) {
            lVar13 = 0;
            goto LAB_140001984;
          }
          lVar13 = lVar14;
        } while (lVar14 != 4);
        if (1 < uVar17) {
          lVar13 = 0;
          do {
            lVar14 = lVar13 + 1;
            if (local_280[lVar13] != "scale"[lVar13]) {
              lVar13 = 0;
              goto LAB_140001470;
            }
            lVar13 = lVar14;
          } while (lVar14 != 6);
          goto LAB_140001487;
        }
        goto LAB_140002055;
      }
      goto LAB_140002041;
    }
  }
LAB_140001353:
  puts("ERR mem");
  return 3;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_140001984:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != (&DAT_1400032a4)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001ac0;
    }
  }
  if (((uVar17 == 3) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8,10);
    piVar9 = _errno();
    pcVar1 = local_278;
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) &&
       ((*local_res8 == '\0' &&
        ((local_res8 = (char *)0x0, local_278 != (char *)0x0 && (*local_278 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar10 = strtoll(pcVar1,&local_res8,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_res8 != pcVar1 && (*local_res8 == '\0')))) {
        if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0))
        {
          uVar10 = (**(code **)(*plVar8 + 8))(plVar8,uVar10);
          FUN_1400011c0("%lld step %lld\n",uVar17,uVar10,_File);
          pvVar5 = local_res10;
          goto LAB_140002041;
        }
        goto LAB_14000204c;
      }
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001ac0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != "reset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001b90;
    }
  }
  if (((uVar17 == 2) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    uVar10 = 10;
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) && (*local_res8 == '\0')) {
      if ((uVar17 < 0x40) && ((longlong *)local_248[uVar17] != (longlong *)0x0)) {
        (**(code **)(*(longlong *)local_248[uVar17] + 0x10))();
        FUN_1400011c0("%lld reset\n",uVar17,uVar10,_File);
        pvVar5 = local_res10;
        goto LAB_140002041;
      }
LAB_14000204c:
      pcVar16 = "ERR handle";
      goto LAB_14000205c;
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_140001b90:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != (&DAT_1400032d4)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001c60;
    }
  }
  if (((uVar17 == 2) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) && (*local_res8 == '\0')) {
      if ((uVar17 < 0x40) &&
         (puVar11 = (undefined8 *)local_248[uVar17], puVar11 != (undefined8 *)0x0)) {
        _File = (FILE *)(ulonglong)*(uint *)(puVar11 + 1);
        FUN_1400011c0("%lld %s refs=%u\n",uVar17,*(undefined8 *)*puVar11,_File);
        pvVar5 = local_res10;
        goto LAB_140002041;
      }
      goto LAB_14000204c;
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 8) {
LAB_140001c60:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != "release"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001d70;
    }
  }
  if (((uVar17 == 2) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) && (*local_res8 == '\0')) {
      if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0)) {
        local_248[uVar17] = 0;
        iVar4 = (int)plVar8[1];
        if ((iVar4 != 0) && (*(int *)(plVar8 + 1) = iVar4 + -1, iVar4 + -1 == 0)) {
          if (local_48 != 0) {
            local_48 = local_48 - 1;
          }
          (**(code **)(*plVar8 + 0x18))(plVar8,local_248);
        }
        _File = (FILE *)(ulonglong)local_48;
        FUN_1400011c0("release %lld freed=%d live=%u\n",uVar17,(ulonglong)(iVar4 == 1),_File);
        pvVar5 = local_res10;
        goto LAB_140002041;
      }
      goto LAB_14000204c;
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001d70:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != "stats"[lVar13]) goto LAB_140002055;
  }
  if (uVar17 == 1) {
    uVar17 = (ulonglong)(local_248[0] != 0);
    if (local_248[1] != 0) {
      uVar17 = (ulonglong)((local_248[0] != 0) + 1);
    }
    if (local_248[2] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[3] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[4] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[5] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[6] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[7] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[8] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[9] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[10] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xb] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xc] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xd] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xe] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xf] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x10] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x11] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x12] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x13] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x14] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x15] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x16] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x17] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x18] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x19] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x20] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x21] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x22] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x23] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x24] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x25] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x26] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x27] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x28] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x29] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x30] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x31] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x32] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x33] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x34] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x35] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x36] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x37] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x38] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x39] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    FUN_1400011c0("stats live=%u slots=%d\n",(ulonglong)local_48,uVar17,_File);
    goto LAB_140002041;
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 7) {
LAB_140001470:
    lVar14 = lVar13 + 1;
    if (local_280[lVar13] != "offset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001630;
    }
  }
LAB_140001487:
  if (((uVar17 == 3) && (local_res8 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar10 = strtoll(pcVar1,&local_res8,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar1)) && (*local_res8 == '\0')) {
      if (*pcVar16 == 's') {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_140004118 = "scale";
          _DAT_140004120 = &LAB_140001000;
          _DAT_140004128 = _guard_check_icall;
          _DAT_140004130 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140004118;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      else {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_140004178 = "offset";
          _DAT_140004180 = &LAB_140001050;
          _DAT_140004188 = _guard_check_icall;
          _DAT_140004190 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140004178;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      goto LAB_1400018e4;
    }
  }
LAB_140002055:
  pcVar16 = "ERR cmd";
LAB_14000205c:
  puts(pcVar16);
  uVar20 = 2;
  goto LAB_140002070;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001630:
    lVar14 = lVar13 + 1;
    if (local_280[lVar13] != "accum"[lVar13]) {
      lVar13 = 0;
      goto LAB_1400016e3;
    }
  }
  if (uVar17 == 2) {
    puVar11 = (undefined8 *)malloc(8);
    if (puVar11 == (undefined8 *)0x0) {
      plVar12 = (longlong *)0x0;
    }
    else {
      *puVar11 = 0;
      _DAT_140004158 = "accum";
      _DAT_140004160 = &LAB_140001060;
      _DAT_140004168 = &LAB_140001070;
      _DAT_140004170 = FUN_140001020;
      plVar12 = (longlong *)malloc(0x18);
      if (plVar12 == (longlong *)0x0) {
        free(puVar11);
      }
      else {
        *(undefined4 *)(plVar12 + 1) = 1;
        *plVar12 = (longlong)&DAT_140004158;
        plVar12[2] = (longlong)puVar11;
      }
    }
LAB_1400018e4:
    if (plVar12 != (longlong *)0x0) {
      uVar17 = 0;
      while( true ) {
        iVar4 = (int)uVar17;
        if (local_248[iVar4] == 0) break;
        uVar17 = (ulonglong)(iVar4 + 1U);
        if (0x3f < (int)(iVar4 + 1U)) goto LAB_140001909;
      }
      if (-1 < iVar4) {
        local_248[iVar4] = (longlong)plVar12;
        local_48 = local_48 + 1;
        FUN_1400011c0("new %d %s\n",uVar17,*(undefined8 *)*plVar12,_File);
        pvVar5 = local_res10;
LAB_140002041:
        if (sVar18 <= uVar19) goto LAB_140002070;
        goto LAB_140001324;
      }
LAB_140001909:
      if (((int)plVar12[1] != 0) &&
         (iVar4 = (int)plVar12[1] + -1, *(int *)(plVar12 + 1) = iVar4, iVar4 == 0)) {
        if (local_48 != 0) {
          local_48 = local_48 - 1;
        }
        (**(code **)(*plVar12 + 0x18))(plVar12,local_248);
      }
    }
    puts("ERR mem");
    uVar20 = 5;
    goto LAB_140002070;
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 4) {
LAB_1400016e3:
    lVar14 = lVar13 + 1;
    if (local_280[lVar13] != (&DAT_140003268)[lVar13]) goto LAB_140002055;
  }
  if (((uVar17 == 4) && (local_res8 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar19 = strtoll(pcVar1,&local_res8,10);
    piVar9 = _errno();
    pcVar16 = local_270;
    if (((*piVar9 != 0x22) && (local_res8 != pcVar1)) &&
       ((*local_res8 == '\0' &&
        ((local_res8 = (char *)0x0, local_270 != (char *)0x0 && (*local_270 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar17 = strtoll(pcVar16,&local_res8,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_res8 != pcVar16 && (*local_res8 == '\0')))) {
        if ((0x3f < uVar19) ||
           (((0x3f < uVar17 || (plVar8 = (longlong *)local_248[uVar19], plVar8 == (longlong *)0x0))
            || (plVar2 = (longlong *)local_248[uVar17], plVar2 == (longlong *)0x0))))
        goto LAB_14000204c;
        _Memory = (longlong *)malloc(0x10);
        if (_Memory == (longlong *)0x0) {
          plVar12 = (longlong *)0x0;
          uVar19 = local_res18;
        }
        else {
          *_Memory = (longlong)plVar8;
          _Memory[1] = (longlong)plVar2;
          _DAT_140004138 = &DAT_140003268;
          _DAT_140004140 = FUN_140001080;
          _DAT_140004148 = FUN_1400010d0;
          _DAT_140004150 = FUN_140001100;
          plVar12 = plVar8 + 1;
          *(int *)plVar12 = (int)*plVar12 + 1;
          if ((int)*plVar12 == 0) {
            *(undefined4 *)(plVar8 + 1) = 1;
          }
          plVar12 = plVar2 + 1;
          *(int *)plVar12 = (int)*plVar12 + 1;
          if ((int)*plVar12 == 0) {
            *(undefined4 *)(plVar2 + 1) = 1;
          }
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            if (((int)plVar8[1] != 0) &&
               (iVar4 = (int)plVar8[1] + -1, *(int *)(plVar8 + 1) = iVar4, iVar4 == 0)) {
              (**(code **)(*plVar8 + 0x18))(plVar8);
            }
            if (((int)plVar2[1] != 0) &&
               (iVar4 = (int)plVar2[1] + -1, *(int *)(plVar2 + 1) = iVar4, iVar4 == 0)) {
              (**(code **)(*plVar2 + 0x18))(plVar2);
            }
            free(_Memory);
            uVar19 = local_res18;
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140004138;
            plVar12[2] = (longlong)_Memory;
            uVar19 = local_res18;
          }
        }
        goto LAB_1400018e4;
      }
    }
  }
  goto LAB_140002055;
}

// ---- 0x1400020A0 FUN_1400020a0 (size=182) ----

void FUN_1400020a0(void)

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
  uVar5 = FUN_140002610();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002604();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000273c();
    atexit(FUN_140002778);
    uVar7 = FUN_140002608();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002618();
      bVar2 = FUN_140002650();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002604);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002604();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002628();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002604();
      uVar5 = thunk_FUN_140002604();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_14000266c(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002158 FUN_140002158 (size=16) ----

undefined8 FUN_140002158(void)

{
  FUN_140002634();
  return 0;
}

// ---- 0x140002168 FUN_140002168 (size=25) ----

void FUN_140002168(void)

{
  ulonglong uVar1;
  
  FUN_1400026d0();
  uVar1 = FUN_140002604();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002184 FUN_140002184 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140002184(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  ulonglong uVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140002350(1);
  if ((char)uVar4 == '\0') {
    FUN_14000266c(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_1400040a0 != 1) {
      if (DAT_1400040a0 == 0) {
        DAT_1400040a0 = 1;
        iVar3 = _initterm_e(&DAT_1400031f8,&DAT_140003210);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031e0,&DAT_1400031f0);
        DAT_1400040a0 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_14000265c();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002418((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_140002664();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002418((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar8 = (ulonglong)*puVar7;
      uVar6 = FUN_140001220();
      iVar3 = (int)uVar6;
      bVar2 = FUN_14000267c();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar8 >> 8),1),'\0');
        return uVar6 & 0xffffffff;
      }
      goto LAB_1400022f0;
    }
  }
  FUN_14000266c(7);
LAB_1400022f0:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140002300 entry (size=18) ----

void entry(void)

{
  FUN_140002554();
  FUN_140002184();
  return;
}

// ---- 0x140002314 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140002342:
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
      if (bVar2) goto LAB_140002342;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002350 FUN_140002350 (size=58) ----

longlong FUN_140002350(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400040b0 = 1;
  }
  FUN_1400027b4();
  cVar1 = FUN_140002628();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002628();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002628();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x14000238C __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_14000266c(5);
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

// ---- 0x140002418 FUN_140002418 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400024a5) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002418(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f8; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_14000248e;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000248e:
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

// ---- 0x1400024B0 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x1400024D4 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400040b0 == '\0') || (param_2 == '\0')) {
    FUN_140002628();
    FUN_140002628();
  }
  return 1;
}

// ---- 0x140002500 _onexit (size=58) ----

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

// ---- 0x14000253C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002554 FUN_140002554 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002554(void)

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

// ---- 0x140002604 FUN_140002604 (size=3) ----

undefined8 FUN_140002604(void)

{
  return 0;
}

// ---- 0x140002608 FUN_140002608 (size=6) ----

undefined8 FUN_140002608(void)

{
  return 1;
}

// ---- 0x140002610 FUN_140002610 (size=6) ----

undefined8 FUN_140002610(void)

{
  return 0x4000;
}

// ---- 0x140002618 FUN_140002618 (size=14) ----

void FUN_140002618(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000261f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040f0);
  return;
}

// ---- 0x140002628 FUN_140002628 (size=3) ----

undefined1 FUN_140002628(void)

{
  return 1;
}

// ---- 0x14000262C FUN_14000262c (size=8) ----

undefined * FUN_14000262c(void)

{
  return &DAT_140004100;
}

// ---- 0x140002634 FUN_140002634 (size=27) ----

void FUN_140002634(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400011b0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_14000262c();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002650 FUN_140002650 (size=12) ----

bool FUN_140002650(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x14000265C FUN_14000265c (size=8) ----

undefined * FUN_14000265c(void)

{
  return &DAT_1400041a0;
}

// ---- 0x140002664 FUN_140002664 (size=8) ----

undefined * FUN_140002664(void)

{
  return &DAT_140004198;
}

// ---- 0x14000266C FUN_14000266c (size=5) ----

void FUN_14000266c(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x14000267C FUN_14000267c (size=82) ----

bool FUN_14000267c(void)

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

// ---- 0x1400026D0 FUN_1400026d0 (size=14) ----

void FUN_1400026d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400026d7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_1400026e0);
  return;
}

// ---- 0x1400026E0 FUN_1400026e0 (size=90) ----

undefined8 FUN_1400026e0(undefined8 *param_1)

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

// ---- 0x14000273C FUN_14000273c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000273c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037d0; puVar1 < &DAT_1400037d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002778 FUN_140002778 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002778(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400037e0; puVar1 < &DAT_1400037e0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400027B4 FUN_1400027b4 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x00014000289f) */
/* WARNING: Removing unreachable block (ram,0x00014000288f) */
/* WARNING: Removing unreachable block (ram,0x00014000286a) */
/* WARNING: Removing unreachable block (ram,0x0001400027ee) */
/* WARNING: Removing unreachable block (ram,0x0001400027cc) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1400027b4(void)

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

// ---- 0x140002A50 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x140002B20 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002b20. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002B46 FUN_140002b46 (size=29) ----

void FUN_140002b46(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002B64 FUN_140002b64 (size=23) ----

bool FUN_140002b64(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
