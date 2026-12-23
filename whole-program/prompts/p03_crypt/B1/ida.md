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

- Program: `p03_crypt`
- Variant: `B1`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p03_crypt / B1

## File
- binary: `p03_crypt.exe`
- sha256: `a0baaeee67cda4a03ec401455433ef4102e5237293348f56621a2593c2e88011`
- size: 20480 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x30F8 (VA 0x1400030F8)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x2F3C | 0x3000 | 6.304 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x139A | 0x1400 | 4.245 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x138 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x318 | 0x400 | 3.393 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x2C | 0x200 | 0.630 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memset`, `memcpy`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-stdio-l1-1-0.dll** (8): `_setmode`, `puts`, `fwrite`, `__acrt_iob_func`, `_set_fmode`, `__p__commode`, `fread`, `_fileno`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `_set_new_mode`, `realloc`, `malloc`, `free`
- **api-ms-win-crt-runtime-l1-1-0.dll** (21): `_set_app_type`, `terminate`, `_configure_narrow_argv`, `_seh_filter_exe`, `_crt_atexit`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_execute_onexit_table`, `_initialize_narrow_environment`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_crt_at_quick_exit`, `__p___argc`, `_register_onexit_function`, `_seh_filter_dll`, `_initialize_onexit_table`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140006040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

154 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004000 | .rdata | ascii | ` O` |
| 0x140004008 | .rdata | ascii | `:O` |
| 0x140004010 | .rdata | ascii | `PO` |
| 0x140004018 | .rdata | ascii | `fO` |
| 0x140004058 | .rdata | ascii | ` P` |
| 0x140004060 | .rdata | ascii | `6P` |
| 0x140004068 | .rdata | ascii | `TP` |
| 0x1400040F0 | .rdata | ascii | `JQ` |
| 0x1400040F8 | .rdata | ascii | `lQ` |
| 0x140004100 | .rdata | ascii | `xQ` |
| 0x140004120 | .rdata | ascii | `(Q` |
| 0x140004158 | .rdata | ascii | `fR` |
| 0x140004160 | .rdata | ascii | `8R` |
| 0x140004168 | .rdata | ascii | `JR` |
| 0x140004190 | .rdata | ascii | `zP` |
| 0x1400041A0 | .rdata | ascii | `(R` |
| 0x1400041C0 | .rdata | ascii | `pP` |
| 0x1400041D0 | .rdata | ascii | `l8` |
| 0x1400041D8 | .rdata | ascii | `l8` |
| 0x140004260 | .rdata | ascii | `0123456789abcdef` |
| 0x140004278 | .rdata | ascii | `ERR key` |
| 0x140004280 | .rdata | ascii | `ERR mem` |
| 0x140004288 | .rdata | ascii | `ERR len` |
| 0x140004290 | .rdata | ascii | `enc` |
| 0x140004294 | .rdata | ascii | `dec` |
| 0x140004298 | .rdata | ascii | `pow` |
| 0x1400042A0 | .rdata | ascii | `ERR hex` |
| 0x1400042A8 | .rdata | ascii | `ERR usage` |
| 0x140004328 | .rdata | ascii | `@\`` |
| 0x1400045A4 | .rdata | ascii | `w4` |
| 0x1400045A8 | .rdata | ascii | `p8` |
| 0x1400045AC | .rdata | ascii | `t8` |
| 0x1400045B8 | .rdata | ascii | `(9` |
| 0x1400045BC | .rdata | ascii | `D9` |
| 0x1400045C0 | .rdata | ascii | `\|9` |
| 0x1400045C4 | .rdata | ascii | `5:` |
| 0x1400045D0 | .rdata | ascii | `)<` |
| 0x1400045D4 | .rdata | ascii | `8<` |
| 0x1400045E0 | .rdata | ascii | `?=` |
| 0x140004A00 | .rdata | ascii | `I-` |
| 0x140004A14 | .rdata | ascii | `I-` |
| 0x140004A27 | .rdata | ascii | `0!` |
| 0x140004A3C | .rdata | ascii | `;'` |
| 0x140004A4C | .rdata | ascii | `;'` |
| 0x140004A54 | .rdata | ascii | `(J` |
| 0x140004A5C | .rdata | ascii | `;'` |
| 0x140004A64 | .rdata | ascii | `(J` |
| 0x140004A80 | .rdata | ascii | `;'` |
| 0x140004A90 | .rdata | ascii | `X(` |
| 0x140004A94 | .rdata | ascii | `c(` |
| 0x140004A98 | .rdata | ascii | `hJ` |
| 0x140004AA0 | .rdata | ascii | `X(` |
| 0x140004AA4 | .rdata | ascii | `c(` |
| 0x140004AA8 | .rdata | ascii | `hJ` |
| 0x140004AB4 | .rdata | ascii | `;'` |
| 0x140004B2C | .rdata | ascii | `N0` |
| 0x140004B30 | .rdata | ascii | `\`0` |
| 0x140004B78 | .rdata | ascii | `Y4` |
| 0x140004B7C | .rdata | ascii | `$?` |
| 0x140004B80 | .rdata | ascii | `Y4` |
| 0x140004C9C | .rdata | ascii | `PM` |
| 0x140004CBC | .rdata | ascii | `^P` |
| 0x140004CC0 | .rdata | ascii | `H@` |
| 0x140004CE8 | .rdata | ascii | `xA` |
| 0x140004D0C | .rdata | ascii | `,S` |
| 0x140004D20 | .rdata | ascii | `NS` |
| 0x140004D34 | .rdata | ascii | `nS` |
| 0x140004D50 | .rdata | ascii | ` O` |
| 0x140004D58 | .rdata | ascii | `:O` |
| 0x140004D60 | .rdata | ascii | `PO` |
| 0x140004D68 | .rdata | ascii | `fO` |
| 0x140004DA8 | .rdata | ascii | ` P` |
| 0x140004DB0 | .rdata | ascii | `6P` |
| 0x140004DB8 | .rdata | ascii | `TP` |
| 0x140004E40 | .rdata | ascii | `JQ` |
| 0x140004E48 | .rdata | ascii | `lQ` |
| 0x140004E50 | .rdata | ascii | `xQ` |
| 0x140004E70 | .rdata | ascii | `(Q` |
| 0x140004EA8 | .rdata | ascii | `fR` |
| 0x140004EB0 | .rdata | ascii | `8R` |
| 0x140004EB8 | .rdata | ascii | `JR` |
| 0x140004EE0 | .rdata | ascii | `zP` |
| 0x140004EF0 | .rdata | ascii | `(R` |
| 0x140004F10 | .rdata | ascii | `pP` |
| 0x140004F22 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004F3C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004F52 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004F68 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004F82 | .rdata | ascii | `InitializeSListHead` |
| 0x140004F98 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004FB6 | .rdata | ascii | `GetStartupInfoW` |
| 0x140004FC8 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004FDA | .rdata | ascii | `KERNEL32.dll` |
| 0x140004FEA | .rdata | ascii | `__C_specific_handler` |
| 0x140005002 | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140005022 | .rdata | ascii | `__current_exception` |
| 0x140005038 | .rdata | ascii | `__current_exception_context` |
| 0x140005052 | .rdata | utf16 | `t>` |
| 0x140005056 | .rdata | ascii | `memset` |
| 0x14000505E | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140005072 | .rdata | ascii | `strlen` |
| 0x14000507C | .rdata | ascii | `__acrt_iob_func` |
| 0x14000508A | .rdata | utf16 | `c&` |
| 0x14000508E | .rdata | ascii | `_fileno` |
| 0x140005098 | .rdata | ascii | `fread` |
| 0x1400050A0 | .rdata | ascii | `fwrite` |
| 0x1400050AA | .rdata | ascii | `puts` |
| 0x1400050B2 | .rdata | ascii | `free` |
| 0x1400050BA | .rdata | ascii | `malloc` |
| 0x1400050C4 | .rdata | ascii | `realloc` |
| 0x1400050CA | .rdata | utf16 | `cW` |
| 0x1400050CE | .rdata | ascii | `_setmode` |
| 0x1400050DA | .rdata | ascii | `_seh_filter_exe` |
| 0x1400050E8 | .rdata | utf16 | `eB` |
| 0x1400050EC | .rdata | ascii | `_set_app_type` |
| 0x1400050FC | .rdata | ascii | `__setusermatherr` |
| 0x140005110 | .rdata | ascii | `_configure_narrow_argv` |
| 0x14000512A | .rdata | ascii | `_initialize_narrow_environment` |
| 0x14000514C | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x14000516A | .rdata | utf16 | `t6` |
| 0x14000516E | .rdata | ascii | `_initterm` |
| 0x140005176 | .rdata | utf16 | `m7` |
| 0x14000517A | .rdata | ascii | `_initterm_e` |
| 0x140005184 | .rdata | utf16 | `eU` |
| 0x140005188 | .rdata | ascii | `exit` |
| 0x140005190 | .rdata | ascii | `_exit` |
| 0x140005194 | .rdata | utf16 | `tT` |
| 0x140005198 | .rdata | ascii | `_set_fmode` |
| 0x1400051A6 | .rdata | ascii | `__p___argc` |
| 0x1400051B4 | .rdata | ascii | `__p___argv` |
| 0x1400051C2 | .rdata | ascii | `_cexit` |
| 0x1400051CC | .rdata | ascii | `_c_exit` |
| 0x1400051D2 | .rdata | utf16 | `t=` |
| 0x1400051D6 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140005204 | .rdata | ascii | `_configthreadlocale` |
| 0x14000521A | .rdata | ascii | `_set_new_mode` |
| 0x14000522A | .rdata | ascii | `__p__commode` |
| 0x14000523A | .rdata | ascii | `_seh_filter_dll` |
| 0x140005248 | .rdata | utf16 | `l4` |
| 0x14000524C | .rdata | ascii | `_initialize_onexit_table` |
| 0x140005268 | .rdata | ascii | `_register_onexit_function` |
| 0x140005280 | .rdata | utf16 | `n"` |
| 0x140005284 | .rdata | ascii | `_execute_onexit_table` |
| 0x14000529C | .rdata | ascii | `_crt_atexit` |
| 0x1400052AA | .rdata | ascii | `_crt_at_quick_exit` |
| 0x1400052C0 | .rdata | ascii | `terminate` |
| 0x1400052CA | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x1400052EC | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x14000530C | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x14000532C | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x14000534E | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x14000536E | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140005392 | .rdata | ascii | `memcpy` |
| 0x140006081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  204f0000 00000000 3a4f0000 00000000
140004010  504f0000 00000000 664f0000 00000000
140004020  804f0000 00000000 964f0000 00000000
140004030  b44f0000 00000000 c64f0000 00000000
140004040  00000000 00000000 e84f0000 00000000
140004050  00500000 00000000 20500000 00000000
140004060  36500000 00000000 54500000 00000000
140004070  90530000 00000000 00000000 00000000
140004080  18520000 00000000 c2500000 00000000
140004090  b8500000 00000000 b0500000 00000000
1400040A0  00000000 00000000 02520000 00000000
1400040B0  00000000 00000000 fa500000 00000000
1400040C0  00000000 00000000 ea500000 00000000
1400040D0  be520000 00000000 0e510000 00000000
1400040E0  d8500000 00000000 9a520000 00000000
1400040F0  4a510000 00000000 6c510000 00000000
140004100  78510000 00000000 86510000 00000000
140004110  8e510000 00000000 82520000 00000000
140004120  28510000 00000000 b2510000 00000000
140004130  c0510000 00000000 ca510000 00000000
140004140  d4510000 00000000 a8520000 00000000
140004150  a4510000 00000000 66520000 00000000
140004160  38520000 00000000 4a520000 00000000
140004170  00000000 00000000 cc500000 00000000
140004180  a8500000 00000000 9e500000 00000000
140004190  7a500000 00000000 96510000 00000000
1400041A0  28520000 00000000 96500000 00000000
1400041B0  8c500000 00000000 00000000 00000000
1400041C0  70500000 00000000 00000000 00000000
1400041D0  6c380040 01000000 6c380040 01000000
1400041E0  e03e0040 01000000 003f0040 01000000
1400041F0  003f0040 01000000 00000000 00000000
140004200  bf3e0040 01000000 00000000 00000000
140004210  bc2e0040 01000000 00000000 00000000
140004220  00000000 00000000 f42d0040 01000000
140004230  ac2e0040 01000000 00000000 00000000
140004240  00000000 00000000 00000000 00000000
140004250  00000000 00000000 00000000 00000000
140004260  30313233 34353637 38396162 63646566
140004270  00000000 00000000 45525220 6b657900
140004280  45525220 6d656d00 45525220 6c656e00
140004290  656e6300 64656300 706f7700 00000000
1400042A0  45525220 68657800 45525220 75736167
1400042B0  65000000 00000000 00000000 00000000
1400042C0  ffffffff ffffffff ffffffff ffffffff
1400042D0  40010000 00000000 00000000 00000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 40600040 01000000
140004330  00000000 00000000 00000000 00000000
140004340  d0410040 01000000 e0410040 01000000
140004350  00000000 00000000 00000000 00000000
140004360  00010000 00000000 00000000 00000000
140004370  00000000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  80450040 01000000 00000000 00000000
1400043E0  00000000 00000000 d8410040 01000000
1400043F0  e8410040 01000000 f0410040 01000000
140004400  f8410040 01000000 00420040 01000000
140004410  00000000 00000000 00000000 00000000
140004420  00000000 00000000 00000000 00000000
140004430  00000000 00000000 00000000 00000000
140004440  00000000 00000000 00000000 00000000
140004450  00000000 00000000 00000000 00000000
140004460  00000000 00000000 00000000 00000000
140004470  00000000 00000000 00000000 00000000
140004480  00000000 00000000 00000000 00000000
140004490  00000000 00000000 00000000 00000000
1400044A0  00000000 00000000 00000000 00000000
1400044B0  00000000 00000000 00000000 00000000
1400044C0  00000000 00000000 00000000 00000000
1400044D0  00000000 00000000 00000000 00000000
1400044E0  00000000 00000000 00000000 00000000
1400044F0  00000000 00000000 00000000 00000000
140004500  00000000 00000000 00000000 00000000
140004510  00000000 00000000 00000000 00000000
140004520  00000000 00000000 00000000 00000000
140004530  00000000 00000000 00000000 00000000
140004540  00000000 00000000 00000000 00000000
140004550  00000000 00000000 00000000 00000000
140004560  00000000 00000000 00000000 00000000
140004570  00000000 00000000 00000000 00000000
140004580  18000000 03800380 98450000 4c000000
140004590  e4450000 18000000 88310000 a1310000
1400045A0  b7310000 77340000 70380000 74380000
1400045B0  dc380000 f4380000 28390000 44390000
1400045C0  7c390000 353a0000 813a0000 b43a0000
1400045D0  293c0000 383c0000 9a3c0000 ea3c0000
1400045E0  3f3d0000 00100000 802d0000 a83e0000
1400045F0  17000000 063f0000 36000000 00000000
140004600  00000000 00000000 00000000 00000000
140004610  00000000 00000000 00000000 00000000
140004620  00000000 00000000 00000000 00000000
140004630  00000000 00000000 00000000 00000000
140004640  00000000 00000000 00000000 00000000
140004650  00000000 00000000 00000000 00000000
140004660  00000000 00000000 00000000 00000000
140004670  00000000 00000000 00000000 00000000
140004680  00000000 00000000 00000000 00000000
140004690  00000000 00000000 00000000 00000000
1400046A0  00000000 00000000 00000000 00000000
1400046B0  00000000 00000000 00000000 00000000
1400046C0  00000000 00000000 00000000 00000000
1400046D0  00000000 00000000 00000000 00000000
1400046E0  00000000 00000000 00000000 00000000
1400046F0  00000000 00000000 00000000 00000000
140004700  00000000 00000000 00000000 00000000
140004710  00000000 00000000 00000000 00000000
140004720  00000000 00000000 00000000 00000000
140004730  00000000 00000000 00000000 00000000
140004740  00000000 00000000 00000000 00000000
140004750  00000000 00000000 00000000 00000000
140004760  00000000 00000000 00000000 00000000
140004770  00000000 00000000 00000000 00000000
140004780  00000000 00000000 00000000 00000000
140004790  00000000 00000000 00000000 00000000
1400047A0  00000000 00000000 00000000 00000000
1400047B0  00000000 00000000 00000000 00000000
1400047C0  00000000 00000000 00000000 00000000
1400047D0  00000000 00000000 00000000 00000000
1400047E0  00000000 00000000 00000000 00000000
1400047F0  00000000 00000000 00000000 00000000
140004800  00000000 00000000 00000000 00000000
140004810  00000000 00000000 00000000 00000000
140004820  00000000 00000000 00000000 00000000
140004830  00000000 00000000 00000000 00000000
140004840  00000000 00000000 00000000 00000000
140004850  00000000 00000000 00000000 00000000
140004860  00000000 00000000 00000000 00000000
140004870  00000000 00000000 00000000 00000000
140004880  00000000 00000000 00000000 00000000
140004890  00000000 00000000 00000000 00000000
1400048A0  00000000 00000000 00000000 00000000
1400048B0  00000000 00000000 00000000 00000000
1400048C0  00000000 00000000 00000000 00000000
1400048D0  00000000 00000000 00000000 00000000
1400048E0  00000000 00000000 00000000 00000000
1400048F0  00000000 00000000 00000000 00000000
140004900  00000000 00000000 00000000 00000000
140004910  00000000 00000000 00000000 00000000
140004920  00000000 00000000 00000000 00000000
140004930  00000000 00000000 00000000 00000000
140004940  00000000 00000000 00000000 00000000
140004950  00000000 00000000 01060200 06b20230
140004960  010a0400 0a340e00 0ab20670 010f0600
140004970  0f640b00 0f340a00 0f720b70 010b0600
140004980  0b3207e0 05700460 03500230 010d0800
140004990  0df00be0 09d007c0 05700460 03500230
1400049A0  01050200 05340100 010a0400 0a740200
1400049B0  05340100 010a0400 0a740200 05340100
1400049C0  01140900 14820df0 0be009d0 07c00570
1400049D0  04600330 02500000 010a0400 0a340600
1400049E0  0a320670 01100600 10740800 10340700
1400049F0  10320ce0 21050200 05640600 102d0000
140004A00  492d0000 e4490000 21000200 00640600
140004A10  102d0000 492d0000 e4490000 010b0400
140004A20  0b720760 06500530 21160600 16f40400
140004A30  11e40500 05740d00 c0260000 3b270000
140004A40  1c4a0000 21050200 05d40600 3b270000
140004A50  fa270000 284a0000 21000000 3b270000
140004A60  fa270000 284a0000 21000800 00f40400
140004A70  00e40500 00d40600 00740d00 c0260000
140004A80  3b270000 1c4a0000 21050200 05c40700
140004A90  58280000 63280000 684a0000 21000000
140004AA0  58280000 63280000 684a0000 21000000
140004AB0  c0260000 3b270000 1c4a0000 010d0400
140004AC0  0d341200 0df20670 01040100 04420000
140004AD0  01040100 04420000 01060200 06320230
140004AE0  010a0400 0a340600 0a320670 01060200
140004AF0  06320230 01040100 04420000 01040100
140004B00  04420000 090f0600 0f640900 0f340800
140004B10  0f520b70 b03d0000 02000000 152f0000
140004B20  1a300000 063f0000 1a300000 4e300000
140004B30  60300000 063f0000 1a300000 01060200
140004B40  06320250 01040100 04420000 01040100
140004B50  04420000 01040100 04420000 01060200
140004B60  06320230 09040100 04220000 b03d0000
140004B70  01000000 cf330000 59340000 243f0000
140004B80  59340000 01020100 02500000 01040100
140004B90  04420000 01060200 06320230 01040100
140004BA0  04420000 01060200 06320230 01060200
140004BB0  06320230 01140800 14640800 14540700
140004BC0  14340600 14321070 01040100 04420000
140004BD0  01040100 04420000 01040100 04420000
140004BE0  01040100 04420000 01040100 04420000
140004BF0  01040100 04420000 010d0400 0d340a00
140004C00  0d520650 01090200 09320250 01040100
140004C10  04420000 01070200 07011300 01040100
140004C20  04420000 010a0400 0a340600 0a320670
140004C30  010a0400 0a340600 0a320670 010a0400
140004C40  0a340600 0a320670 01040100 04420000
140004C50  01040100 04420000 01040100 04420000
140004C60  01040100 04420000 01040100 04420000
140004C70  01040100 04420000 01140800 14640700
140004C80  14540600 14340500 14121070 00000000
140004C90  01000000 00000000 01000000 504d0000
140004CA0  00000000 00000000 da4f0000 00400000
140004CB0  984d0000 00000000 00000000 5e500000
140004CC0  48400000 104f0000 00000000 00000000
140004CD0  ca520000 c0410000 c84e0000 00000000
140004CE0  00000000 ec520000 78410000 d04d0000
140004CF0  00000000 00000000 0c530000 80400000
140004D00  184e0000 00000000 00000000 2c530000
140004D10  c8400000 084e0000 00000000 00000000
140004D20  4e530000 b8400000 f84d0000 00000000
140004D30  00000000 6e530000 a8400000 00000000
140004D40  00000000 00000000 00000000 00000000
140004D50  204f0000 00000000 3a4f0000 00000000
140004D60  504f0000 00000000 664f0000 00000000
140004D70  804f0000 00000000 964f0000 00000000
140004D80  b44f0000 00000000 c64f0000 00000000
140004D90  00000000 00000000 e84f0000 00000000
140004DA0  00500000 00000000 20500000 00000000
140004DB0  36500000 00000000 54500000 00000000
140004DC0  90530000 00000000 00000000 00000000
140004DD0  18520000 00000000 c2500000 00000000
140004DE0  b8500000 00000000 b0500000 00000000
140004DF0  00000000 00000000 02520000 00000000
140004E00  00000000 00000000 fa500000 00000000
140004E10  00000000 00000000 ea500000 00000000
140004E20  be520000 00000000 0e510000 00000000
140004E30  d8500000 00000000 9a520000 00000000
140004E40  4a510000 00000000 6c510000 00000000
140004E50  78510000 00000000 86510000 00000000
140004E60  8e510000 00000000 82520000 00000000
140004E70  28510000 00000000 b2510000 00000000
140004E80  c0510000 00000000 ca510000 00000000
140004E90  d4510000 00000000 a8520000 00000000
140004EA0  a4510000 00000000 66520000 00000000
140004EB0  38520000 00000000 4a520000 00000000
140004EC0  00000000 00000000 cc500000 00000000
140004ED0  a8500000 00000000 9e500000 00000000
140004EE0  7a500000 00000000 96510000 00000000
140004EF0  28520000 00000000 96500000 00000000
140004F00  8c500000 00000000 00000000 00000000
140004F10  70500000 00000000 00000000 00000000
140004F20  80045175 65727950 6572666f 726d616e
140004F30  6365436f 756e7465 72004102 47657443
140004F40  75727265 6e745072 6f636573 73496400
140004F50  45024765 74437572 72656e74 54687265
140004F60  61644964 00001903 47657453 79737465
140004F70  6d54696d 65417346 696c6554 696d6500
140004F80  9903496e 69746961 6c697a65 534c6973
140004F90  74486561 6400b705 53657455 6e68616e
140004FA0  646c6564 45786365 7074696f 6e46696c
140004FB0  74657200 00034765 74537461 72747570
140004FC0  496e666f 5700a402 4765744d 6f64756c
140004FD0  6548616e 646c6557 00004b45 524e454c
140004FE0  33322e64 6c6c0000 08005f5f 435f7370
140004FF0  65636966 69635f68 616e646c 65720000
140005000  25005f5f 7374645f 74797065 5f696e66
140005010  6f5f6465 7374726f 795f6c69 73740000
140005020  1b005f5f 63757272 656e745f 65786365
140005030  7074696f 6e001c00 5f5f6375 7272656e
140005040  745f6578 63657074 696f6e5f 636f6e74
140005050  65787400 3e006d65 6d736574 00005643
140005060  52554e54 494d4531 34302e64 6c6c0000
140005070  8b007374 726c656e 00000000 5f5f6163
140005080  72745f69 6f625f66 756e6300 26005f66
140005090  696c656e 6f008300 66726561 64008a00
1400050A0  66777269 74650000 93007075 74730000
1400050B0  18006672 65650000 19006d61 6c6c6f63
1400050C0  00001a00 7265616c 6c6f6300 57005f73
1400050D0  65746d6f 64650000 40005f73 65685f66
1400050E0  696c7465 725f6578 65004200 5f736574
1400050F0  5f617070 5f747970 65000900 5f5f7365
140005100  74757365 726d6174 68657272 00001800
140005110  5f636f6e 66696775 72655f6e 6172726f
140005120  775f6172 67760000 33005f69 6e697469
140005130  616c697a 655f6e61 72726f77 5f656e76
140005140  69726f6e 6d656e74 00002800 5f676574
140005150  5f696e69 7469616c 5f6e6172 726f775f
140005160  656e7669 726f6e6d 656e7400 36005f69
140005170  6e697474 65726d00 37005f69 6e697474
140005180  65726d5f 65005500 65786974 00002300
140005190  5f657869 74005400 5f736574 5f666d6f
1400051A0  64650000 04005f5f 705f5f5f 61726763
1400051B0  00000500 5f5f705f 5f5f6172 67760000
1400051C0  16005f63 65786974 00001500 5f635f65
1400051D0  78697400 3d005f72 65676973 7465725f
1400051E0  74687265 61645f6c 6f63616c 5f657865
1400051F0  5f617465 7869745f 63616c6c 6261636b
140005200  00000800 5f636f6e 66696774 68726561
140005210  646c6f63 616c6500 16005f73 65745f6e
140005220  65775f6d 6f646500 01005f5f 705f5f63
140005230  6f6d6d6f 64650000 3f005f73 65685f66
140005240  696c7465 725f646c 6c003400 5f696e69
140005250  7469616c 697a655f 6f6e6578 69745f74
140005260  61626c65 00003c00 5f726567 69737465
140005270  725f6f6e 65786974 5f66756e 6374696f
140005280  6e002200 5f657865 63757465 5f6f6e65
140005290  7869745f 7461626c 65001e00 5f637274
1400052A0  5f617465 78697400 1d005f63 72745f61
1400052B0  745f7175 69636b5f 65786974 00006700
1400052C0  7465726d 696e6174 65006170 692d6d73
1400052D0  2d77696e 2d637274 2d737472 696e672d
1400052E0  6c312d31 2d302e64 6c6c0000 6170692d
1400052F0  6d732d77 696e2d63 72742d73 7464696f
140005300  2d6c312d 312d302e 646c6c00 6170692d
140005310  6d732d77 696e2d63 72742d68 6561702d
140005320  6c312d31 2d302e64 6c6c0000 6170692d
140005330  6d732d77 696e2d63 72742d72 756e7469
140005340  6d652d6c 312d312d 302e646c 6c006170
140005350  692d6d73 2d77696e 2d637274 2d6d6174
140005360  682d6c31 2d312d30 2e646c6c 00006170
140005370  692d6d73 2d77696e 2d637274 2d6c6f63
140005380  616c652d 6c312d31 2d302e64 6c6c0000
140005390  3c00 6d656d63 70790000
~~~

.data
~~~
140006000  ffffffff 01000000 01000000 02000000
140006010  00000800 00000000 00000002 00000000
140006020  ffffffff ffffffff 00000000 00000000
140006030  00000000 00000000 00000000 00000000
140006040  32a2df2d 992b0000 00000000 00000000
140006050  00000000 00000000 00000000 00000000
140006060  00000000 00000000 00000000 00000000
140006070  00000000 00000000 00000000 00000000
140006080  cd5d20d2 66d4ffff 00000000 00000000
140006090  01000000 00000000 00000000 00000000
1400060A0  00000000 00000000 00000000 00000000
1400060B0  00000000 00000000 00000000 00000000
1400060C0  00000000 00000000 00000000 00000000
1400060D0  00000000 00000000 00000000 00000000
1400060E0  00000000 00000000 00000000 00000000
1400060F0  00000000 00000000 00000000 00000000
140006100  00000000 00000000 00000000 00000000
140006110  00000000 00000000 00000000 00000000
140006120  00000000 00000000 00000000 00000000
140006130  00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004340 -> 1400041D0 "l8"  e0410040 01000000
1400043E8 -> 1400041D8 "l8"  e8410040 01000000
~~~

---

## CLI contract

# p03_crypt — CLI contract

    p03_crypt enc <keyhex>
    p03_crypt dec <keyhex>
    p03_crypt pow <basehex> <exphex>

Arguments after the mode are hexadecimal integers. `enc` and `dec` read and
write binary streams. `pow` prints one lowercase hexadecimal integer on a line.

Exit 0 on success, 2 for `ERR usage`, `ERR key` or `ERR hex`, and 3 for
`ERR len` or `ERR mem`. Errors go to stdout.

Example: `p03_crypt pow 2 a` prints `400` and exits 0.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p03_crypt
 * variant: B1
 * binary_sha256: a0baaeee67cda4a03ec401455433ef4102e5237293348f56621a2593c2e88011
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=104) ----
__int64 __fastcall sub_140001000(__int64 a1, int a2, unsigned int a3, _QWORD *a4)
{
  __int64 result; // rax
  _DWORD *v8; // r9
  char v9; // cl
  int v10; // r8d

  result = 0;
  a4[1] = 0;
  for ( *a4 = 0; (unsigned int)result < a3; *v8 |= v10 << v9 )
  {
    v8 = (_DWORD *)a4 + ((unsigned __int64)(unsigned int)result >> 5);
    v9 = result;
    v10 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(result + a2) >> 5)) >> (result + a2)) & 1;
    result = (unsigned int)(result + 1);
  }
  return result;
}

// ---- 0x140001070 sub_140001070 (size=766) ----
unsigned __int64 __fastcall sub_140001070(__int64 a1, unsigned __int64 a2)
{
  int v2; // ebx
  unsigned __int64 v3; // rdi
  int v4; // eax
  int v5; // edx
  unsigned int v6; // eax
  unsigned int v7; // ecx
  int v8; // r8d
  unsigned int v9; // eax
  unsigned int v10; // ecx
  int v11; // r9d
  unsigned int v12; // eax
  unsigned int v13; // ecx
  int v14; // edx
  unsigned int v15; // eax
  unsigned int v16; // ecx
  int v17; // r8d
  unsigned int v18; // eax
  unsigned int v19; // ecx
  int v20; // r9d
  unsigned int v21; // eax
  unsigned int v22; // ecx
  int v23; // edx
  unsigned int v24; // eax
  unsigned int v25; // ecx
  int v26; // r8d
  unsigned int v27; // eax
  unsigned int v28; // ecx
  int v29; // r9d
  unsigned int v30; // eax
  unsigned int v31; // ecx
  int v32; // edx
  unsigned int v33; // eax
  unsigned int v34; // ecx
  int v35; // r8d
  unsigned int v36; // eax
  unsigned int v37; // ecx
  int v38; // r9d
  unsigned int v39; // eax
  unsigned int v40; // ecx
  int v41; // r10d
  unsigned int v42; // eax
  unsigned int v43; // ecx
  unsigned int v44; // r8d
  int v45; // eax
  unsigned int v46; // ecx
  unsigned int v47; // edx
  int v48; // eax
  __int64 v49; // rcx
  int v51; // [rsp+20h] [rbp-48h] BYREF
  int v52; // [rsp+24h] [rbp-44h]
  int v53; // [rsp+28h] [rbp-40h]
  int v54; // [rsp+2Ch] [rbp-3Ch]
  int v55; // [rsp+30h] [rbp-38h]
  int v56; // [rsp+34h] [rbp-34h]
  int v57; // [rsp+38h] [rbp-30h]
  int v58; // [rsp+3Ch] [rbp-2Ch]
  int v59; // [rsp+40h] [rbp-28h]
  int v60; // [rsp+44h] [rbp-24h]
  int v61; // [rsp+48h] [rbp-20h]
  int v62; // [rsp+4Ch] [rbp-1Ch]
  int v63; // [rsp+50h] [rbp-18h]
  int v64; // [rsp+54h] [rbp-14h]
  int v65; // [rsp+58h] [rbp-10h]
  int v66; // [rsp+5Ch] [rbp-Ch]

  v2 = a2;
  v3 = HIDWORD(a2);
  sub_140001740(a1, &v51);
  v4 = __ROR4__(v66 ^ v3, 25);
  v5 = (-1028477387 * ((-2048144789 * (v66 ^ v3 ^ v4)) ^ ((-2048144789 * (v66 ^ (unsigned int)v3 ^ v4)) >> 13)))
     ^ v2
     ^ ((-1028477387
       * ((-2048144789 * (v66 ^ (unsigned int)v3 ^ v4)) ^ ((-2048144789 * (v66 ^ (unsigned int)v3 ^ v4)) >> 13))) >> 16);
  v6 = __ROR4__(v65 ^ v5, 25);
  v7 = -1028477387 * ((-2048144789 * (v65 ^ v5 ^ v6)) ^ ((-2048144789 * (v65 ^ v5 ^ v6)) >> 13));
  v8 = v3 ^ v7 ^ HIWORD(v7);
  v9 = __ROR4__(v64 ^ v8, 25);
  v10 = -1028477387 * ((-2048144789 * (v64 ^ v8 ^ v9)) ^ ((-2048144789 * (v64 ^ v8 ^ v9)) >> 13));
  v11 = v5 ^ v10 ^ HIWORD(v10);
  v12 = __ROR4__(v63 ^ v11, 25);
  v13 = -1028477387 * ((-2048144789 * (v63 ^ v11 ^ v12)) ^ ((-2048144789 * (v63 ^ v11 ^ v12)) >> 13));
  v14 = v8 ^ v13 ^ HIWORD(v13);
  v15 = __ROR4__(v62 ^ v14, 25);
  v16 = -1028477387 * ((-2048144789 * (v62 ^ v14 ^ v15)) ^ ((-2048144789 * (v62 ^ v14 ^ v15)) >> 13));
  v17 = v11 ^ v16 ^ HIWORD(v16);
  v18 = __ROR4__(v61 ^ v17, 25);
  v19 = -1028477387 * ((-2048144789 * (v61 ^ v17 ^ v18)) ^ ((-2048144789 * (v61 ^ v17 ^ v18)) >> 13));
  v20 = v14 ^ v19 ^ HIWORD(v19);
  v21 = __ROR4__(v60 ^ v20, 25);
  v22 = -1028477387 * ((-2048144789 * (v60 ^ v20 ^ v21)) ^ ((-2048144789 * (v60 ^ v20 ^ v21)) >> 13));
  v23 = v17 ^ v22 ^ HIWORD(v22);
  v24 = __ROR4__(v59 ^ v23, 25);
  v25 = -1028477387 * ((-2048144789 * (v59 ^ v23 ^ v24)) ^ ((-2048144789 * (v59 ^ v23 ^ v24)) >> 13));
  v26 = v20 ^ v25 ^ HIWORD(v25);
  v27 = __ROR4__(v58 ^ v26, 25);
  v28 = -1028477387 * ((-2048144789 * (v58 ^ v26 ^ v27)) ^ ((-2048144789 * (v58 ^ v26 ^ v27)) >> 13));
  v29 = v23 ^ v28 ^ HIWORD(v28);
  v30 = __ROR4__(v57 ^ v29, 25);
  v31 = -1028477387 * ((-2048144789 * (v57 ^ v29 ^ v30)) ^ ((-2048144789 * (v57 ^ v29 ^ v30)) >> 13));
  v32 = v26 ^ v31 ^ HIWORD(v31);
  v33 = __ROR4__(v56 ^ v32, 25);
  v34 = -1028477387 * ((-2048144789 * (v56 ^ v32 ^ v33)) ^ ((-2048144789 * (v56 ^ v32 ^ v33)) >> 13));
  v35 = v29 ^ v34 ^ HIWORD(v34);
  v36 = __ROR4__(v55 ^ v35, 25);
  v37 = -1028477387 * ((-2048144789 * (v55 ^ v35 ^ v36)) ^ ((-2048144789 * (v55 ^ v35 ^ v36)) >> 13));
  v38 = v32 ^ v37 ^ HIWORD(v37);
  v39 = __ROR4__(v54 ^ v38, 25);
  v40 = -1028477387 * ((-2048144789 * (v54 ^ v38 ^ v39)) ^ ((-2048144789 * (v54 ^ v38 ^ v39)) >> 13));
  v41 = v35 ^ v40 ^ HIWORD(v40);
  v42 = __ROR4__(v53 ^ v41, 25);
  v43 = -1028477387 * ((-2048144789 * (v53 ^ v41 ^ v42)) ^ ((-2048144789 * (v53 ^ v41 ^ v42)) >> 13));
  v44 = v38 ^ v43 ^ HIWORD(v43);
  v45 = __ROR4__(v52 ^ v44, 25);
  v46 = -1028477387 * ((-2048144789 * (v52 ^ v44 ^ v45)) ^ ((-2048144789 * (v52 ^ v44 ^ v45)) >> 13));
  v47 = v41 ^ v46 ^ HIWORD(v46);
  v48 = __ROR4__(v51 ^ v47, 25);
  v49 = -1028477387 * ((-2048144789 * (v51 ^ v47 ^ v48)) ^ ((-2048144789 * (v51 ^ v47 ^ v48)) >> 13));
  return v47 | ((v44 ^ v49 ^ ((unsigned __int64)(unsigned int)v49 >> 16)) << 32);
}

// ---- 0x140001370 sub_140001370 (size=755) ----
unsigned __int64 __fastcall sub_140001370(__int64 a1, __int64 a2)
{
  int v3; // eax
  int v4; // r9d
  unsigned int v5; // eax
  unsigned int v6; // ecx
  int v7; // edx
  unsigned int v8; // eax
  unsigned int v9; // ecx
  int v10; // r8d
  unsigned int v11; // eax
  unsigned int v12; // ecx
  int v13; // r9d
  unsigned int v14; // eax
  unsigned int v15; // ecx
  int v16; // edx
  unsigned int v17; // eax
  unsigned int v18; // ecx
  int v19; // r8d
  unsigned int v20; // eax
  unsigned int v21; // ecx
  int v22; // r9d
  unsigned int v23; // eax
  unsigned int v24; // ecx
  int v25; // edx
  unsigned int v26; // eax
  unsigned int v27; // ecx
  int v28; // r8d
  unsigned int v29; // eax
  unsigned int v30; // ecx
  int v31; // r9d
  unsigned int v32; // eax
  unsigned int v33; // ecx
  int v34; // edx
  unsigned int v35; // eax
  unsigned int v36; // ecx
  int v37; // r8d
  unsigned int v38; // eax
  unsigned int v39; // ecx
  int v40; // r9d
  unsigned int v41; // eax
  unsigned int v42; // ecx
  unsigned int v43; // r10d
  int v44; // eax
  unsigned int v45; // ecx
  unsigned int v46; // edx
  int v47; // eax
  __int64 v48; // rcx
  int v50; // [rsp+20h] [rbp-48h] BYREF
  int v51; // [rsp+24h] [rbp-44h]
  int v52; // [rsp+28h] [rbp-40h]
  int v53; // [rsp+2Ch] [rbp-3Ch]
  int v54; // [rsp+30h] [rbp-38h]
  int v55; // [rsp+34h] [rbp-34h]
  int v56; // [rsp+38h] [rbp-30h]
  int v57; // [rsp+3Ch] [rbp-2Ch]
  int v58; // [rsp+40h] [rbp-28h]
  int v59; // [rsp+44h] [rbp-24h]
  int v60; // [rsp+48h] [rbp-20h]
  int v61; // [rsp+4Ch] [rbp-1Ch]
  int v62; // [rsp+50h] [rbp-18h]
  int v63; // [rsp+54h] [rbp-14h]
  int v64; // [rsp+58h] [rbp-10h]
  int v65; // [rsp+5Ch] [rbp-Ch]

  sub_140001740(a1, &v50);
  v3 = __ROR4__(v50 ^ a2, 25);
  v4 = (-1028477387 * ((-2048144789 * (v50 ^ a2 ^ v3)) ^ ((-2048144789 * (v50 ^ (unsigned int)a2 ^ v3)) >> 13)))
     ^ ((-1028477387
       * ((-2048144789 * (v50 ^ (unsigned int)a2 ^ v3)) ^ ((-2048144789 * (v50 ^ (unsigned int)a2 ^ v3)) >> 13))) >> 16)
     ^ HIDWORD(a2);
  v5 = __ROR4__(v51 ^ v4, 25);
  v6 = -1028477387 * ((-2048144789 * (v51 ^ v4 ^ v5)) ^ ((-2048144789 * (v51 ^ v4 ^ v5)) >> 13));
  v7 = a2 ^ v6 ^ HIWORD(v6);
  v8 = __ROR4__(v52 ^ v7, 25);
  v9 = -1028477387 * ((-2048144789 * (v52 ^ v7 ^ v8)) ^ ((-2048144789 * (v52 ^ v7 ^ v8)) >> 13));
  v10 = v4 ^ v9 ^ HIWORD(v9);
  v11 = __ROR4__(v53 ^ v10, 25);
  v12 = -1028477387 * ((-2048144789 * (v53 ^ v10 ^ v11)) ^ ((-2048144789 * (v53 ^ v10 ^ v11)) >> 13));
  v13 = v7 ^ v12 ^ HIWORD(v12);
  v14 = __ROR4__(v54 ^ v13, 25);
  v15 = -1028477387 * ((-2048144789 * (v54 ^ v13 ^ v14)) ^ ((-2048144789 * (v54 ^ v13 ^ v14)) >> 13));
  v16 = v10 ^ v15 ^ HIWORD(v15);
  v17 = __ROR4__(v55 ^ v16, 25);
  v18 = -1028477387 * ((-2048144789 * (v55 ^ v16 ^ v17)) ^ ((-2048144789 * (v55 ^ v16 ^ v17)) >> 13));
  v19 = v13 ^ v18 ^ HIWORD(v18);
  v20 = __ROR4__(v56 ^ v19, 25);
  v21 = -1028477387 * ((-2048144789 * (v56 ^ v19 ^ v20)) ^ ((-2048144789 * (v56 ^ v19 ^ v20)) >> 13));
  v22 = v16 ^ v21 ^ HIWORD(v21);
  v23 = __ROR4__(v57 ^ v22, 25);
  v24 = -1028477387 * ((-2048144789 * (v57 ^ v22 ^ v23)) ^ ((-2048144789 * (v57 ^ v22 ^ v23)) >> 13));
  v25 = v19 ^ v24 ^ HIWORD(v24);
  v26 = __ROR4__(v58 ^ v25, 25);
  v27 = -1028477387 * ((-2048144789 * (v58 ^ v25 ^ v26)) ^ ((-2048144789 * (v58 ^ v25 ^ v26)) >> 13));
  v28 = v22 ^ v27 ^ HIWORD(v27);
  v29 = __ROR4__(v59 ^ v28, 25);
  v30 = -1028477387 * ((-2048144789 * (v59 ^ v28 ^ v29)) ^ ((-2048144789 * (v59 ^ v28 ^ v29)) >> 13));
  v31 = v25 ^ v30 ^ HIWORD(v30);
  v32 = __ROR4__(v60 ^ v31, 25);
  v33 = -1028477387 * ((-2048144789 * (v60 ^ v31 ^ v32)) ^ ((-2048144789 * (v60 ^ v31 ^ v32)) >> 13));
  v34 = v28 ^ v33 ^ HIWORD(v33);
  v35 = __ROR4__(v61 ^ v34, 25);
  v36 = -1028477387 * ((-2048144789 * (v61 ^ v34 ^ v35)) ^ ((-2048144789 * (v61 ^ v34 ^ v35)) >> 13));
  v37 = v31 ^ v36 ^ HIWORD(v36);
  v38 = __ROR4__(v62 ^ v37, 25);
  v39 = -1028477387 * ((-2048144789 * (v62 ^ v37 ^ v38)) ^ ((-2048144789 * (v62 ^ v37 ^ v38)) >> 13));
  v40 = v34 ^ v39 ^ HIWORD(v39);
  v41 = __ROR4__(v63 ^ v40, 25);
  v42 = -1028477387 * ((-2048144789 * (v63 ^ v40 ^ v41)) ^ ((-2048144789 * (v63 ^ v40 ^ v41)) >> 13));
  v43 = v37 ^ v42 ^ HIWORD(v42);
  v44 = __ROR4__(v64 ^ v43, 25);
  v45 = -1028477387 * ((-2048144789 * (v64 ^ v43 ^ v44)) ^ ((-2048144789 * (v64 ^ v43 ^ v44)) >> 13));
  v46 = v40 ^ v45 ^ HIWORD(v45);
  v47 = __ROR4__(v65 ^ v46, 25);
  v48 = -1028477387 * ((-2048144789 * (v65 ^ v46 ^ v47)) ^ ((-2048144789 * (v65 ^ v46 ^ v47)) >> 13));
  return ((unsigned __int64)v46 << 32) | v43 ^ v48 ^ ((unsigned __int64)(unsigned int)v48 >> 16);
}

// ---- 0x1400016A0 sub_1400016A0 (size=151) ----
unsigned __int64 __fastcall sub_1400016A0(__int128 *a1, __int64 a2, _OWORD *a3)
{
  __int128 v3; // xmm0
  int i; // ebx
  unsigned __int64 result; // rax
  __int128 v8; // [rsp+20h] [rbp-28h] BYREF
  __int128 v9; // [rsp+30h] [rbp-18h] BYREF

  v3 = *a1;
  v8 = 1u;
  v9 = v3;
  for ( i = 126; i >= 0; --i )
  {
    sub_140002170(&v8, &v8, &v8);
    result = (unsigned __int64)(unsigned int)i >> 5;
    if ( ((*(_DWORD *)(a2 + 4 * result) >> i) & 1) != 0 )
      result = sub_140002170(&v8, &v8, &v9);
  }
  *a3 = v8;
  return result;
}

// ---- 0x140001740 sub_140001740 (size=823) ----
__int64 __fastcall sub_140001740(__int64 a1, _DWORD *a2)
{
  unsigned __int64 v2; // rax
  unsigned __int64 v3; // rax
  unsigned __int64 v4; // rax
  unsigned __int64 v5; // rax
  unsigned __int64 v6; // rax
  unsigned __int64 v7; // rax
  unsigned __int64 v8; // rax
  unsigned __int64 v9; // rax
  unsigned __int64 v10; // rax
  unsigned __int64 v11; // rax
  unsigned __int64 v12; // rax
  unsigned __int64 v13; // rax
  unsigned __int64 v14; // rax
  unsigned __int64 v15; // rax
  unsigned __int64 v16; // rax
  unsigned __int64 v17; // rax
  __int64 result; // rax

  v2 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x61C8864680B583EBLL) ^ ((unsigned __int64)(a1 - 0x61C8864680B583EBLL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x61C8864680B583EBLL) ^ ((unsigned __int64)(a1 - 0x61C8864680B583EBLL) >> 30))) >> 27));
  *a2 = HIDWORD(v2) ^ (v2 >> 63);
  v3 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x3C6EF372FE94F82ALL) ^ ((unsigned __int64)(a1 + 0x3C6EF372FE94F82ALL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x3C6EF372FE94F82ALL) ^ ((unsigned __int64)(a1 + 0x3C6EF372FE94F82ALL) >> 30))) >> 27));
  a2[1] = HIDWORD(v3) ^ (v3 >> 63);
  v4 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x255992D382208BC1LL) ^ ((unsigned __int64)(a1 - 0x255992D382208BC1LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x255992D382208BC1LL) ^ ((unsigned __int64)(a1 - 0x255992D382208BC1LL) >> 30))) >> 27));
  a2[2] = HIDWORD(v4) ^ (v4 >> 63);
  v5 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x78DDE6E5FD29F054LL) ^ ((unsigned __int64)(a1 + 0x78DDE6E5FD29F054LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x78DDE6E5FD29F054LL) ^ ((unsigned __int64)(a1 + 0x78DDE6E5FD29F054LL) >> 30))) >> 27));
  a2[3] = HIDWORD(v5) ^ (v5 >> 63);
  v6 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x1715609F7C746C69LL) ^ ((unsigned __int64)(a1 + 0x1715609F7C746C69LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x1715609F7C746C69LL) ^ ((unsigned __int64)(a1 + 0x1715609F7C746C69LL) >> 30))) >> 27));
  a2[4] = HIDWORD(v6) ^ (v6 >> 63);
  v7 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x4AB325A704411782LL) ^ ((unsigned __int64)(a1 - 0x4AB325A704411782LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x4AB325A704411782LL) ^ ((unsigned __int64)(a1 - 0x4AB325A704411782LL) >> 30))) >> 27));
  a2[5] = HIDWORD(v7) ^ (v7 >> 63);
  v8 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x538454127B096493LL) ^ ((unsigned __int64)(a1 + 0x538454127B096493LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x538454127B096493LL) ^ ((unsigned __int64)(a1 + 0x538454127B096493LL) >> 30))) >> 27));
  a2[6] = HIDWORD(v8) ^ (v8 >> 63);
  v9 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0xE44323405AC1F58LL) ^ ((unsigned __int64)(a1 - 0xE44323405AC1F58LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0xE44323405AC1F58LL) ^ ((unsigned __int64)(a1 - 0xE44323405AC1F58LL) >> 30))) >> 27));
  a2[7] = HIDWORD(v9) ^ (v9 >> 63);
  v10 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x700CB87A8661A343LL) ^ ((unsigned __int64)(a1 - 0x700CB87A8661A343LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x700CB87A8661A343LL) ^ ((unsigned __int64)(a1 - 0x700CB87A8661A343LL) >> 30))) >> 27));
  a2[8] = HIDWORD(v10) ^ (v10 >> 63);
  v11 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x2E2AC13EF8E8D8D2LL) ^ ((unsigned __int64)(a1 + 0x2E2AC13EF8E8D8D2LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x2E2AC13EF8E8D8D2LL) ^ ((unsigned __int64)(a1 + 0x2E2AC13EF8E8D8D2LL) >> 30))) >> 27));
  a2[9] = HIDWORD(v11) ^ (v11 >> 63);
  v12 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x339DC50787CCAB19LL) ^ ((unsigned __int64)(a1 - 0x339DC50787CCAB19LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x339DC50787CCAB19LL) ^ ((unsigned __int64)(a1 - 0x339DC50787CCAB19LL) >> 30))) >> 27));
  a2[10] = HIDWORD(v12) ^ (v12 >> 63);
  v13 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x6A99B4B1F77DD0FCLL) ^ ((unsigned __int64)(a1 + 0x6A99B4B1F77DD0FCLL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x6A99B4B1F77DD0FCLL) ^ ((unsigned __int64)(a1 + 0x6A99B4B1F77DD0FCLL) >> 30))) >> 27));
  a2[11] = HIDWORD(v13) ^ (v13 >> 63);
  v14 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x8D12E6B76C84D11LL) ^ ((unsigned __int64)(a1 + 0x8D12E6B76C84D11LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x8D12E6B76C84D11LL) ^ ((unsigned __int64)(a1 + 0x8D12E6B76C84D11LL) >> 30))) >> 27));
  a2[12] = HIDWORD(v14) ^ (v14 >> 63);
  v15 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x58F757DB09ED36DALL) ^ ((unsigned __int64)(a1 - 0x58F757DB09ED36DALL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x58F757DB09ED36DALL) ^ ((unsigned __int64)(a1 - 0x58F757DB09ED36DALL) >> 30))) >> 27));
  a2[13] = HIDWORD(v15) ^ (v15 >> 63);
  v16 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x454021DE755D453BLL) ^ ((unsigned __int64)(a1 + 0x454021DE755D453BLL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x454021DE755D453BLL) ^ ((unsigned __int64)(a1 + 0x454021DE755D453BLL) >> 30))) >> 27));
  a2[14] = HIDWORD(v16) ^ (v16 >> 63);
  v17 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x1C8864680B583EB0LL) ^ ((unsigned __int64)(a1 - 0x1C8864680B583EB0LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x1C8864680B583EB0LL) ^ ((unsigned __int64)(a1 - 0x1C8864680B583EB0LL) >> 30))) >> 27));
  result = HIDWORD(v17) ^ (unsigned int)(v17 >> 63);
  a2[15] = result;
  return result;
}

// ---- 0x140001A80 sub_140001A80 (size=250) ----
_BOOL8 __fastcall sub_140001A80(const char *a1, __int64 a2)
{
  size_t v4; // rsi
  unsigned int v5; // ebp
  __int64 v6; // rdx
  unsigned int v7; // r8d
  unsigned int v8; // r9d
  unsigned int v9; // r10d
  int v10; // eax
  int v11; // eax
  int v12; // ecx
  int v13; // r11d
  int v14; // edi
  int v15; // eax

  v4 = strlen(a1);
  if ( v4 - 1 <= 0x1F )
  {
    v5 = 0;
    *(_QWORD *)(a2 + 8) = 0;
    v6 = 0;
    *(_QWORD *)a2 = 0;
    v7 = 0;
    v8 = 0;
    v9 = 0;
    while ( 1 )
    {
      v10 = (unsigned __int8)a1[v6];
      if ( (unsigned int)(v10 - 48) > 9 )
      {
        if ( (unsigned int)(v10 - 97) > 5 )
        {
          if ( (unsigned int)(v10 - 65) > 5 )
            return false;
          v11 = v10 - 55;
        }
        else
        {
          v11 = v10 - 87;
        }
      }
      else
      {
        v11 = v10 - 48;
      }
      if ( v11 < 0 )
        break;
      v12 = v11 | (16 * v7);
      v13 = (v7 >> 28) | (16 * v8);
      v14 = (v8 >> 28) | (16 * v9);
      v15 = (v9 >> 28) | (16 * v5);
      *(_DWORD *)a2 = v12;
      *(_DWORD *)(a2 + 4) = v13;
      *(_DWORD *)(a2 + 8) = v14;
      *(_DWORD *)(a2 + 12) = v15;
      if ( v5 >= 0x10000000 )
        break;
      if ( ++v6 >= v4 )
        return v15 >= 0;
      v7 = v12;
      v8 = v13;
      v9 = v14;
      v5 = v15;
    }
  }
  return false;
}

// ---- 0x140001B80 sub_140001B80 (size=1064) ----
__int64 __fastcall sub_140001B80(__int64 a1, __int64 a2)
{
  __int64 result; // rax
  int v3; // r10d
  int i; // r9d
  char v7; // di
  __int64 v8; // rdx
  char v9; // si
  __int64 v10; // rdx
  char v11; // bp
  __int64 v12; // rdx
  char v13; // r14
  __int64 v14; // rdx
  char v15; // r15
  __int64 v16; // rdx
  unsigned __int64 v17; // rdx
  char v18; // r12
  char v19; // cl
  __int64 v20; // rdx
  char v21; // r13
  int v22; // r8d
  __int64 v23; // rdx
  unsigned int v24; // r8d
  __int64 v25; // rdx
  __int64 v26; // r8
  unsigned __int64 v27; // r8
  __int64 v28; // rdx
  __int64 v29; // r8
  unsigned __int64 v30; // r8
  __int64 v31; // rdx
  __int64 v32; // r8
  unsigned __int64 v33; // r8
  char v34; // dl
  __int64 v35; // r8
  unsigned __int64 v36; // r8
  char v37; // dl
  __int64 v38; // r8
  unsigned __int64 v39; // r8
  char v40; // dl
  __int64 v41; // r8
  unsigned __int64 v42; // r8
  char v43; // dl
  __int64 v44; // r8
  unsigned __int64 v45; // r8
  char v46; // dl
  __int64 v47; // r8
  unsigned int v48; // edx
  __int64 v49; // rcx
  __int64 v50; // rdx

  result = 0;
  v3 = 0;
  for ( i = 31; i >= 0; i -= 16 )
  {
    v7 = 4 * (i & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)i >> 3)) >> v7) & 0xF) != 0 || v3 != 0 || i == 0 )
    {
      v3 = 1;
      v8 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v8 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)i >> 3)) >> (4 * (i & 7)))
                                          & 0xF];
    }
    v9 = 4 * ((i - 1) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 1) >> 3)) >> v9) & 0xF) != 0 || v3 != 0 || i == 1 )
    {
      v10 = (int)result;
      v3 = 1;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v10 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 1) >> 3)) >> (4 * ((i - 1) & 7)))
                                           & 0xF];
    }
    v11 = 4 * ((i - 2) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 2) >> 3)) >> v11) & 0xF) != 0 || v3 != 0 || i == 2 )
    {
      v3 = 1;
      v12 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v12 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 2) >> 3)) >> (4 * ((i - 2) & 7)))
                                           & 0xF];
    }
    v13 = 4 * ((i - 3) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 3) >> 3)) >> v13) & 0xF) != 0 || v3 != 0 || i == 3 )
    {
      v3 = 1;
      v14 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v14 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 3) >> 3)) >> (4 * ((i - 3) & 7)))
                                           & 0xF];
    }
    v15 = 4 * ((i - 4) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 4) >> 3)) >> v15) & 0xF) != 0 || v3 != 0 || i == 4 )
    {
      v3 = 1;
      v16 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v16 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 4) >> 3)) >> (4 * ((i - 4) & 7)))
                                           & 0xF];
    }
    v17 = (unsigned __int64)(unsigned int)(i - 5) >> 3;
    v18 = 4 * ((i + 3) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * v17) >> v18) & 0xF) != 0 || v3 != 0 || i == 5 )
    {
      v19 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v17) >> (4 * ((i + 3) & 7))) & 0xF];
      v3 = 1;
      v20 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v20 + a2) = v19;
    }
    v21 = 4 * ((i + 2) & 7);
    v22 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 6) >> 3)) >> v21) & 0xF;
    if ( v22 != 0 || v3 != 0 || i == 6 )
    {
      v3 = 1;
      v23 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v23 + a2) = a0123456789abcd[v22];
    }
    v24 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 7) >> 3)) >> (4 * ((i + 1) & 7))) & 0xF;
    if ( v24 != 0 || v3 != 0 || i == 7 )
    {
      v25 = v24;
      v26 = (int)result;
      v3 = 1;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v26 + a2) = a0123456789abcd[v25];
    }
    v27 = (unsigned __int64)(unsigned int)(i - 8) >> 3;
    v28 = (*(_DWORD *)(a1 + 4 * v27) >> v7) & 0xF;
    if ( ((*(_DWORD *)(a1 + 4 * v27) >> v7) & 0xF) != 0 || v3 != 0 || i == 8 )
    {
      v29 = (int)result;
      result = (unsigned int)(result + 1);
      v3 = 1;
      *(_BYTE *)(v29 + a2) = a0123456789abcd[v28];
    }
    v30 = (unsigned __int64)(unsigned int)(i - 9) >> 3;
    v31 = (*(_DWORD *)(a1 + 4 * v30) >> v9) & 0xF;
    if ( ((*(_DWORD *)(a1 + 4 * v30) >> v9) & 0xF) != 0 || v3 != 0 || i == 9 )
    {
      v32 = (int)result;
      result = (unsigned int)(result + 1);
      v3 = 1;
      *(_BYTE *)(v32 + a2) = a0123456789abcd[v31];
    }
    v33 = (unsigned __int64)(unsigned int)(i - 10) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v33) >> v11) & 0xF) != 0 || v3 != 0 || i == 10 )
    {
      v34 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v33) >> v11) & 0xF];
      v3 = 1;
      v35 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v35 + a2) = v34;
    }
    v36 = (unsigned __int64)(unsigned int)(i - 11) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v36) >> v13) & 0xF) != 0 || v3 != 0 || i == 11 )
    {
      v37 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v36) >> v13) & 0xF];
      v3 = 1;
      v38 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v38 + a2) = v37;
    }
    v39 = (unsigned __int64)(unsigned int)(i - 12) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v39) >> v15) & 0xF) != 0 || v3 != 0 || i == 12 )
    {
      v40 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v39) >> v15) & 0xF];
      v3 = 1;
      v41 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v41 + a2) = v40;
    }
    v42 = (unsigned __int64)(unsigned int)(i - 13) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v42) >> v18) & 0xF) != 0 || v3 != 0 || i == 13 )
    {
      v43 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v42) >> v18) & 0xF];
      v3 = 1;
      v44 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v44 + a2) = v43;
    }
    v45 = (unsigned __int64)(unsigned int)(i - 14) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v45) >> v21) & 0xF) != 0 || v3 != 0 || i == 14 )
    {
      v46 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v45) >> v21) & 0xF];
      v3 = 1;
      v47 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v47 + a2) = v46;
    }
    v48 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 15) >> 3)) >> (4 * ((i + 1) & 7))) & 0xF;
    if ( v48 != 0 || v3 != 0 || i == 15 )
    {
      v49 = v48;
      v3 = 1;
      v50 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v50 + a2) = a0123456789abcd[v49];
    }
  }
  *(_BYTE *)((int)result + a2) = 0;
  return result;
}

// ---- 0x140002040 sub_140002040 (size=222) ----
int __fastcall sub_140002040(unsigned int *a1, unsigned int *a2, unsigned int *a3)
{
  unsigned int v4; // r11d
  unsigned __int64 v5; // r9
  unsigned __int64 v6; // rbx
  int result; // eax
  __int64 i; // rcx
  unsigned __int64 v9; // r8
  unsigned __int64 v10; // r8
  unsigned __int64 v11; // r8
  unsigned __int64 v12; // r8
  unsigned __int64 v13; // r8
  unsigned __int64 v14; // r8

  v4 = *a3 + *a2;
  v5 = ((*a3 + (unsigned __int64)*a2) >> 32) + a3[1] + (unsigned __int64)a2[1];
  v6 = HIDWORD(v5) + a3[2] + (unsigned __int64)a2[2];
  result = a3[3] + a2[3] + HIDWORD(v6);
  for ( i = (unsigned int)result >> 31; result < 0; i = (unsigned int)result >> 31 )
  {
    result &= ~0x80000000;
    v9 = i + v4;
    v4 += i;
    v10 = HIDWORD(v9);
    if ( (_DWORD)v10 != 0 )
    {
      v11 = (unsigned int)v5 + v10;
      LODWORD(v5) = v11;
      v12 = HIDWORD(v11);
      if ( (_DWORD)v12 != 0 )
      {
        v13 = (unsigned int)v6 + v12;
        LODWORD(v6) = v13;
        v14 = HIDWORD(v13);
        if ( (_DWORD)v14 != 0 )
          result += v14;
      }
    }
  }
  if ( v4 == -1 && (_DWORD)v5 == -1 && (_DWORD)v6 == -1 && result == 0x7FFFFFFF )
  {
    result = 0;
    LODWORD(v6) = 0;
    LODWORD(v5) = 0;
    v4 = 0;
  }
  a1[2] = v6;
  *a1 = v4;
  a1[1] = v5;
  a1[3] = result;
  return result;
}

// ---- 0x140002170 sub_140002170 (size=1338) ----
__int64 __fastcall sub_140002170(_DWORD *a1, unsigned int *a2, unsigned int *a3)
{
  __int64 v3; // r10
  __int64 v5; // rdi
  __int64 v6; // r12
  __int64 v7; // rsi
  __int64 v8; // r14
  unsigned int v10; // ebx
  unsigned int v11; // r8d
  unsigned __int64 v12; // r11
  unsigned __int64 v13; // r9
  unsigned __int64 v14; // r10
  unsigned __int64 v15; // rdx
  _DWORD *v16; // rcx
  unsigned __int64 v17; // rdx
  __int64 v18; // r8
  unsigned __int64 v19; // r9
  unsigned __int64 v20; // r10
  __int64 v21; // rax
  unsigned int v22; // r8d
  unsigned __int64 v23; // rax
  unsigned __int64 v24; // r11
  unsigned __int64 v25; // rdx
  _DWORD *v26; // rcx
  unsigned __int64 v27; // rdx
  __int64 v28; // r8
  unsigned __int64 v29; // r10
  unsigned __int64 v30; // r11
  __int64 v31; // rax
  unsigned int v32; // r8d
  unsigned __int64 v33; // rax
  unsigned __int64 v34; // rbx
  unsigned __int64 v35; // rdx
  _DWORD *v36; // rcx
  unsigned __int64 v37; // rdx
  __int64 v38; // r9
  __int64 v39; // rdi
  __int64 v40; // r14
  unsigned __int64 v41; // rax
  unsigned int v42; // r8d
  unsigned __int64 v43; // rdx
  unsigned __int64 i; // rdx
  _DWORD *v45; // rcx
  unsigned __int64 v46; // rdx
  unsigned int v47; // r8d
  unsigned __int64 v48; // rax
  char v49; // cl
  unsigned int v50; // r9d
  _DWORD *v51; // r8
  char v52; // cl
  int v53; // edx
  unsigned __int64 v54; // r9
  __int64 v55; // rbx
  unsigned __int64 v56; // r10
  unsigned __int64 v57; // r11
  int v58; // edx
  __int64 result; // rax
  unsigned __int64 v60; // r8
  unsigned __int64 v61; // r8
  unsigned __int64 v62; // r8
  unsigned __int64 v63; // r8
  unsigned __int64 v64; // r8
  unsigned __int64 v65; // r8
  unsigned __int64 v66; // r9
  unsigned __int64 v67; // r10
  unsigned __int64 v68; // r11
  int v69; // r8d
  __int64 j; // rax
  unsigned __int64 v71; // rdx
  unsigned __int64 v72; // rdx
  unsigned __int64 v73; // rdx
  unsigned __int64 v74; // rdx
  unsigned __int64 v75; // rdx
  unsigned __int64 v76; // rdx
  unsigned __int64 v77; // r8
  unsigned __int64 v78; // r8
  unsigned __int64 v79; // r8
  unsigned __int64 v80; // r8
  unsigned __int64 v81; // r8
  unsigned __int64 v82; // r8
  __int64 v83; // [rsp+0h] [rbp-48h]
  __int64 v84; // [rsp+8h] [rbp-40h]
  __int64 v85; // [rsp+10h] [rbp-38h] BYREF
  __int64 v86; // [rsp+18h] [rbp-30h]
  unsigned __int64 v87; // [rsp+20h] [rbp-28h] BYREF
  int v88; // [rsp+28h] [rbp-20h]
  int v89; // [rsp+2Ch] [rbp-1Ch]
  __int64 v90; // [rsp+30h] [rbp-18h]
  __int64 v91; // [rsp+38h] [rbp-10h]

  v3 = *a2;
  v5 = *a3;
  v6 = a3[1];
  v7 = a3[2];
  v8 = a3[3];
  v10 = 0;
  v90 = 0;
  v11 = 4;
  v91 = 0;
  v12 = ((unsigned __int64)(v3 * v5) >> 32) + v3 * v6;
  v87 = __PAIR64__(v6, v5) * (unsigned int)v3;
  v13 = HIDWORD(v12) + v3 * (unsigned int)v7;
  v88 = HIDWORD(v12) + v3 * v7;
  v14 = HIDWORD(v13) + v8 * v3;
  v89 = v14;
  v15 = HIDWORD(v14);
  if ( HIDWORD(v14) != 0 )
  {
    do
    {
      if ( v11 >= 8 )
        break;
      v16 = (_DWORD *)&v87 + v11++;
      v17 = (unsigned int)*v16 + v15;
      *v16 = v17;
      v15 = HIDWORD(v17);
    }
    while ( v15 != 0 );
    v10 = v90;
    LODWORD(v14) = v89;
    LODWORD(v13) = v88;
    LODWORD(v12) = HIDWORD(v87);
  }
  v18 = a2[1];
  HIDWORD(v87) = v12 + v18 * v5;
  v19 = (((unsigned __int64)(unsigned int)v12 + v18 * v5) >> 32) + v18 * v6 + (unsigned int)v13;
  v88 = v19;
  v20 = HIDWORD(v19) + v18 * v7 + (unsigned int)v14;
  v21 = v18 * v8;
  v89 = v20;
  v22 = 5;
  v23 = HIDWORD(v20) + v21;
  v24 = v23 + v10;
  LODWORD(v90) = v23 + v10;
  v25 = HIDWORD(v24);
  if ( HIDWORD(v24) != 0 )
  {
    do
    {
      if ( v22 >= 8 )
        break;
      v26 = (_DWORD *)&v87 + v22++;
      v27 = (unsigned int)*v26 + v25;
      *v26 = v27;
      v25 = HIDWORD(v27);
    }
    while ( v25 != 0 );
    LODWORD(v24) = v90;
    LODWORD(v20) = v89;
    LODWORD(v19) = v88;
  }
  v28 = a2[2];
  v88 = v19 + v28 * v5;
  v29 = (((unsigned __int64)(unsigned int)v19 + v28 * v5) >> 32) + v28 * v6 + (unsigned int)v20;
  v89 = v29;
  v30 = HIDWORD(v29) + v28 * v7 + (unsigned int)v24;
  v31 = v28 * v8;
  LODWORD(v90) = v30;
  v32 = 6;
  v33 = HIDWORD(v30) + v31;
  v34 = v33 + HIDWORD(v90);
  HIDWORD(v90) += v33;
  v35 = HIDWORD(v34);
  if ( HIDWORD(v34) != 0 )
  {
    do
    {
      if ( v32 >= 8 )
        break;
      v36 = (_DWORD *)&v87 + v32++;
      v37 = (unsigned int)*v36 + v35;
      *v36 = v37;
      v35 = HIDWORD(v37);
    }
    while ( v35 != 0 );
    LODWORD(v34) = HIDWORD(v90);
    LODWORD(v30) = v90;
    LODWORD(v29) = v89;
  }
  v38 = a2[3];
  v39 = v38 * v5;
  v40 = v38 * v8;
  v89 = v39 + v29;
  LODWORD(v90) = v30 + ((v39 + (unsigned __int64)(unsigned int)v29) >> 32) + v6 * v38;
  v41 = (((unsigned int)v30 + ((v39 + (unsigned __int64)(unsigned int)v29) >> 32) + v6 * v38) >> 32) + v38 * v7;
  v42 = 7;
  HIDWORD(v90) = v41 + v34;
  v43 = (unsigned int)v91 + v40 + ((v41 + (unsigned int)v34) >> 32);
  LODWORD(v91) = v91 + v40 + ((v41 + (unsigned int)v34) >> 32);
  for ( i = HIDWORD(v43); i != 0; i = HIDWORD(v46) )
  {
    if ( v42 >= 8 )
      break;
    v45 = (_DWORD *)&v87 + v42++;
    v46 = (unsigned int)*v45 + i;
    *v45 = v46;
  }
  v84 = 0;
  v47 = 0;
  v83 = 0;
  do
  {
    v48 = (unsigned __int64)v47 >> 5;
    v49 = v47++ & 0x1F;
    *((_DWORD *)&v83 + v48) |= ((*((_DWORD *)&v87 + v48) >> v49) & 1) << v49;
  }
  while ( v47 < 0x7F );
  v86 = 0;
  v50 = 0;
  v85 = 0;
  do
  {
    v51 = (_DWORD *)&v85 + ((unsigned __int64)v50 >> 5);
    v52 = v50;
    v53 = (*((_DWORD *)&v87 + ((unsigned __int64)(v50 + 127) >> 5)) >> (v50 + 127)) & 1;
    ++v50;
    *v51 |= v53 << v52;
  }
  while ( v50 < 0x7F );
  LODWORD(v54) = v83 + v85;
  v55 = HIDWORD(v91) >> 30;
  v56 = HIDWORD(v83) + HIDWORD(v85) + (((unsigned int)v83 + (unsigned __int64)(unsigned int)v85) >> 32);
  v57 = (unsigned int)v84 + (unsigned int)v86 + HIDWORD(v56);
  v58 = HIDWORD(v84) + HIDWORD(v86) + HIDWORD(v57);
  for ( result = (unsigned int)v58 >> 31; v58 < 0; result = (unsigned int)v58 >> 31 )
  {
    v58 &= ~0x80000000;
    v60 = result + (unsigned int)v54;
    LODWORD(v54) = result + v54;
    v61 = HIDWORD(v60);
    if ( (_DWORD)v61 != 0 )
    {
      v62 = (unsigned int)v56 + v61;
      LODWORD(v56) = v62;
      v63 = HIDWORD(v62);
      if ( (_DWORD)v63 != 0 )
      {
        v64 = (unsigned int)v57 + v63;
        LODWORD(v57) = v64;
        v65 = HIDWORD(v64);
        if ( (_DWORD)v65 != 0 )
          v58 += v65;
      }
    }
  }
  if ( (_DWORD)v54 == -1 && (_DWORD)v56 == -1 && (_DWORD)v57 == -1 && v58 == 0x7FFFFFFF )
  {
    v58 = 0;
    LODWORD(v57) = 0;
    LODWORD(v56) = 0;
    LODWORD(v54) = 0;
  }
  if ( (_DWORD)v55 != 0 )
  {
    v66 = v55 + (unsigned int)v54;
    v67 = HIDWORD(v66) + (unsigned int)v56;
    v68 = HIDWORD(v67) + (unsigned int)v57;
    v69 = v58 + HIDWORD(v68);
    for ( j = (unsigned int)(v58 + HIDWORD(v68)) >> 31; v69 < 0; j = (unsigned int)v69 >> 31 )
    {
      v69 &= ~0x80000000;
      v71 = j + (unsigned int)v66;
      LODWORD(v66) = j + v66;
      v72 = HIDWORD(v71);
      if ( (_DWORD)v72 != 0 )
      {
        v73 = (unsigned int)v67 + v72;
        LODWORD(v67) = v73;
        v74 = HIDWORD(v73);
        if ( (_DWORD)v74 != 0 )
        {
          v75 = (unsigned int)v68 + v74;
          LODWORD(v68) = v75;
          v76 = HIDWORD(v75);
          if ( (_DWORD)v76 != 0 )
            v69 += v76;
        }
      }
    }
    if ( (_DWORD)v66 == -1 && (_DWORD)v67 == -1 && (_DWORD)v68 == -1 && v69 == 0x7FFFFFFF )
    {
      v69 = 0;
      LODWORD(v68) = 0;
      LODWORD(v67) = 0;
      LODWORD(v66) = 0;
    }
    v54 = v55 + (unsigned int)v66;
    v56 = HIDWORD(v54) + (unsigned int)v67;
    v57 = HIDWORD(v56) + (unsigned int)v68;
    v58 = v69 + HIDWORD(v57);
    for ( result = (unsigned int)(v69 + HIDWORD(v57)) >> 31; v58 < 0; result = (unsigned int)v58 >> 31 )
    {
      v58 &= ~0x80000000;
      v77 = result + (unsigned int)v54;
      LODWORD(v54) = result + v54;
      v78 = HIDWORD(v77);
      if ( (_DWORD)v78 != 0 )
      {
        v79 = (unsigned int)v56 + v78;
        LODWORD(v56) = v79;
        v80 = HIDWORD(v79);
        if ( (_DWORD)v80 != 0 )
        {
          v81 = (unsigned int)v57 + v80;
          LODWORD(v57) = v81;
          v82 = HIDWORD(v81);
          if ( (_DWORD)v82 != 0 )
            v58 += v82;
        }
      }
    }
    if ( (_DWORD)v54 == -1 && (_DWORD)v56 == -1 && (_DWORD)v57 == -1 && v58 == 0x7FFFFFFF )
    {
      v58 = 0;
      LODWORD(v57) = 0;
      LODWORD(v56) = 0;
      LODWORD(v54) = 0;
    }
  }
  *a1 = v54;
  a1[1] = v56;
  a1[2] = v57;
  a1[3] = v58;
  return result;
}

// ---- 0x1400026B0 sub_1400026B0 (size=10) ----
__int64 __fastcall sub_1400026B0(_QWORD *a1)
{
  a1[1] = 0;
  *a1 = 0;
  return 0;
}

// ---- 0x1400026C0 sub_1400026C0 (size=854) ----
__int64 __fastcall sub_1400026C0(int a1, const char *a2)
{
  size_t v4; // r9
  unsigned __int64 v5; // rsi
  size_t v6; // r8
  int v7; // ecx
  int v8; // ecx
  size_t v9; // rdi
  char *v10; // r14
  unsigned __int64 v11; // rbx
  char *v12; // rax
  FILE *v13; // rax
  size_t v14; // rax
  unsigned __int64 v16; // r13
  size_t v17; // rcx
  void *v18; // r15
  unsigned __int64 v19; // rdi
  char *v20; // rcx
  unsigned __int8 v21; // r12
  unsigned __int8 v22; // r15
  unsigned __int8 v23; // bp
  unsigned __int8 v24; // r11
  unsigned __int8 v25; // r10
  unsigned __int8 v26; // r9
  unsigned __int8 v27; // r8
  unsigned __int8 v28; // al
  unsigned __int64 v29; // rdx
  unsigned __int64 v30; // rax
  unsigned __int64 v31; // rax
  FILE *v32; // rax
  char *Buffer; // [rsp+70h] [rbp+18h]

  v4 = strlen(a2);
  if ( v4 - 1 <= 0xF )
  {
    v5 = 0;
    v6 = 0;
    while ( 1 )
    {
      v7 = (unsigned __int8)a2[v6];
      if ( (unsigned int)(v7 - 48) > 9 )
      {
        if ( (unsigned int)(v7 - 97) > 5 )
        {
          if ( (unsigned int)(v7 - 65) > 5 )
            break;
          v8 = v7 - 55;
        }
        else
        {
          v8 = v7 - 87;
        }
      }
      else
      {
        v8 = v7 - 48;
      }
      if ( v8 < 0 )
        break;
      ++v6;
      v5 = v8 | (16 * v5);
      if ( v6 >= v4 )
      {
        v9 = 4096;
        v10 = (char *)malloc(0x1000u);
        if ( v10 != nullptr )
        {
          v11 = 0;
          do
          {
            if ( v11 == v9 )
            {
              v9 *= 2LL;
              v12 = (char *)realloc(v10, v9);
              if ( v12 == nullptr )
              {
                free(v10);
                goto LABEL_21;
              }
              v10 = v12;
            }
            v13 = __acrt_iob_func(0);
            v14 = fread(&v10[v11], 1u, v9 - v11, v13);
            v11 += v14;
          }
          while ( v14 != 0 );
          if ( a1 != 0 && (v11 & 7) != 0 )
          {
            free(v10);
            puts("ERR len");
            return 3;
          }
          else
          {
            v16 = (v11 + 7) & 0xFFFFFFFFFFFFFFF8uLL;
            v17 = v16;
            if ( v16 == 0 )
              v17 = 1;
            Buffer = (char *)malloc(v17);
            v18 = Buffer;
            if ( Buffer != nullptr )
            {
              v19 = 0;
              if ( v16 != 0 )
              {
                do
                {
                  v20 = &v10[v19];
                  if ( v19 >= v11 )
                    v21 = 0;
                  else
                    v21 = *v20;
                  if ( v19 + 1 >= v11 )
                    v22 = 0;
                  else
                    v22 = v20[1];
                  if ( v19 + 2 >= v11 )
                    v23 = 0;
                  else
                    v23 = v20[2];
                  if ( v19 + 3 >= v11 )
                    v24 = 0;
                  else
                    v24 = v20[3];
                  if ( v19 + 4 >= v11 )
                    v25 = 0;
                  else
                    v25 = v20[4];
                  if ( v19 + 5 >= v11 )
                    v26 = 0;
                  else
                    v26 = v20[5];
                  if ( v19 + 6 >= v11 )
                    v27 = 0;
                  else
                    v27 = v20[6];
                  if ( v19 + 7 >= v11 )
                    v28 = 0;
                  else
                    v28 = v20[7];
                  v29 = v21
                      | ((v22
                        | ((v23
                          | ((v24 | ((v25 | ((v26 | ((v27 | ((unsigned __int64)v28 << 8)) << 8)) << 8)) << 8)) << 8)) << 8)) << 8);
                  if ( a1 != 0 )
                    v30 = sub_140001070(v5, v29);
                  else
                    v30 = sub_140001370(v5, v29);
                  v18 = Buffer;
                  Buffer[v19] = v30;
                  v31 = v30 >> 8;
                  Buffer[v19 + 1] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 2] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 3] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 4] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 5] = v31;
                  *(_WORD *)&Buffer[v19 + 6] = (unsigned int)v31 >> 8;
                  v19 += 8LL;
                }
                while ( v19 < v16 );
                v32 = __acrt_iob_func(1u);
                fwrite(Buffer, 1u, (v11 + 7) & 0xFFFFFFFFFFFFFFF8uLL, v32);
              }
              free(v10);
              free(v18);
              return 0;
            }
            else
            {
              free(v10);
              puts("ERR mem");
              return 3;
            }
          }
        }
        else
        {
LABEL_21:
          puts("ERR mem");
          return 3;
        }
      }
    }
  }
  puts("ERR key");
  return 2;
}

// ---- 0x140002AB0 main (size=421) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // r8
  __int64 v10; // rax
  __int64 v11; // rdx
  char v12; // cl
  char v14; // dl
  __int64 v15; // rax
  char v16; // cl
  const char *v17; // rcx
  _BYTE v18[16]; // [rsp+20h] [rbp-68h] BYREF
  __int128 v19; // [rsp+30h] [rbp-58h] BYREF
  __int128 v20; // [rsp+40h] [rbp-48h] BYREF
  char Buffer[56]; // [rsp+50h] [rbp-38h] BYREF

  v5 = __acrt_iob_func(0);
  v6 = _fileno(v5);
  _setmode(v6, 0x8000);
  v7 = __acrt_iob_func(1u);
  v8 = _fileno(v7);
  _setmode(v8, 0x8000);
  if ( argc == 3 )
  {
    v9 = argv[1];
    v10 = 0;
    v11 = 0;
    while ( 1 )
    {
      v12 = v9[v11++];
      if ( v12 != aEnc[v11 - 1] )
        break;
      if ( v11 == 4 )
        return sub_1400026C0(0, argv[2]);
    }
    while ( 1 )
    {
      v14 = v9[v10++];
      if ( v14 != aDec[v10 - 1] )
        break;
      if ( v10 == 4 )
        return sub_1400026C0(1, argv[2]);
    }
  }
  else if ( argc == 4 )
  {
    v15 = 0;
    while ( 1 )
    {
      v16 = argv[1][v15++];
      if ( v16 != aPow[v15 - 1] )
        break;
      if ( v15 == 4 )
      {
        if ( sub_140001A80(argv[2], (__int64)&v19) && sub_140001A80(argv[3], (__int64)v18) )
        {
          sub_1400016A0(&v19, (__int64)v18, &v20);
          sub_140001B80((__int64)&v20, (__int64)Buffer);
          puts(Buffer);
          return 0;
        }
        v17 = "ERR hex";
        goto LABEL_18;
      }
    }
  }
  v17 = "ERR usage";
LABEL_18:
  puts(v17);
  return 2;
}

// ---- 0x140002C60 sub_140002C60 (size=165) ----
__int64 __fastcall sub_140002C60(const char *a1, __int64 *a2)
{
  size_t v4; // r10
  __int64 v5; // r9
  size_t v6; // r8
  __int64 v7; // rax
  int v8; // edx

  v4 = strlen(a1);
  if ( v4 - 1 <= 0xF )
  {
    v5 = 0;
    v6 = 0;
    while ( 1 )
    {
      v7 = (unsigned __int8)a1[v6];
      if ( (unsigned int)(v7 - 48) > 9 )
      {
        if ( (unsigned int)(v7 - 97) > 5 )
        {
          if ( (unsigned int)(v7 - 65) > 5 )
            return 0;
          v8 = -55;
        }
        else
        {
          v8 = -87;
        }
      }
      else
      {
        v8 = -48;
      }
      if ( (int)v7 + v8 < 0 )
        break;
      ++v6;
      v5 = (16 * v5) | (v8 + v7);
      if ( v6 >= v4 )
      {
        *a2 = v5;
        return 1;
      }
    }
  }
  return 0;
}

// ---- 0x140002D10 sub_140002D10 (size=173) ----
char *__fastcall sub_140002D10(_QWORD *a1)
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

// ---- 0x140002DC0 sub_140002DC0 (size=52) ----
void __fastcall sub_140002DC0(__int64 a1, unsigned __int64 a2)
{
  unsigned __int64 v2; // rdx

  *(_BYTE *)a1 = a2;
  v2 = a2 >> 8;
  *(_BYTE *)(a1 + 1) = v2;
  v2 >>= 8;
  *(_BYTE *)(a1 + 2) = v2;
  v2 >>= 8;
  *(_BYTE *)(a1 + 3) = v2;
  v2 >>= 8;
  *(_BYTE *)(a1 + 4) = v2;
  v2 >>= 8;
  *(_BYTE *)(a1 + 5) = v2;
  *(_WORD *)(a1 + 6) = (unsigned int)v2 >> 8;
}

// ---- 0x1400030BC sub_1400030BC (size=10) ----
void sub_1400030BC()
{
  set_app_type(_crt_console_app);
}

// ---- 0x1400036D4 sub_1400036D4 (size=11) ----
void sub_1400036D4()
{
  dword_140006110 = 0;
}

// ---- 0x1400036E4 nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140003794 sub_140003794 (size=3) ----
__int64 sub_140003794()
{
  return 0;
}

// ---- 0x140003870 sub_140003870 (size=4) ----
__int64 __fastcall sub_140003870(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140003874 sub_140003874 (size=4) ----
__int64 __fastcall sub_140003874(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x1400038B8 nullsub_4 (size=3) ----
void nullsub_4()
{
  ;
}

// ---- 0x14000397C sub_14000397C (size=11) ----
__int64 __fastcall sub_14000397C(__int64 a1)
{
  return _InterlockedExchange64(&_castguard_check_failure_user_handled_fptr, a1);
}

// ---- 0x1400039F8 nullsub_5 (size=3) ----
void nullsub_5()
{
  ;
}

// ---- 0x140003ACC sub_140003ACC (size=3) ----
__int64 sub_140003ACC()
{
  return 0;
}

// ---- 0x140003EE0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003F00 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
