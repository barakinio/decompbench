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
- Decompiler track: `ghidra`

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
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=104) ----

void FUN_140001000(longlong param_1,int param_2,uint param_3,undefined8 *param_4)

{
  uint *puVar1;
  uint uVar2;
  ulonglong uVar3;
  uint uVar4;
  
  uVar3 = 0;
  param_4[1] = 0;
  *param_4 = 0;
  if (param_3 != 0) {
    do {
      uVar4 = (int)uVar3 + param_2;
      puVar1 = (uint *)((longlong)param_4 + (uVar3 >> 5) * 4);
      uVar2 = (int)uVar3 + 1;
      *puVar1 = *puVar1 | (*(uint *)(param_1 + (ulonglong)(uVar4 >> 5) * 4) >> ((byte)uVar4 & 0x1f)
                          & 1) << ((byte)uVar3 & 0x1f);
      uVar3 = (ulonglong)uVar2;
    } while (uVar2 < param_3);
  }
  return;
}

// ---- 0x140001070 FUN_140001070 (size=766) ----

undefined8 FUN_140001070(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  FUN_140001740(param_1,&local_48);
  uVar3 = (uint)((ulonglong)param_2 >> 0x20);
  local_c = uVar3 ^ local_c;
  uVar1 = ((local_c >> 0x19 | local_c << 7) ^ local_c) * -0x7a143595;
  uVar1 = (uVar1 >> 0xd ^ uVar1) * -0x3d4d51cb;
  uVar1 = uVar1 >> 0x10 ^ (uint)param_2 ^ uVar1;
  local_10 = uVar1 ^ local_10;
  uVar2 = ((local_10 >> 0x19 | local_10 << 7) ^ local_10) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_14 = uVar3 ^ local_14;
  uVar2 = ((local_14 >> 0x19 | local_14 << 7) ^ local_14) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_18 = uVar1 ^ local_18;
  uVar2 = ((local_18 >> 0x19 | local_18 << 7) ^ local_18) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_1c = uVar3 ^ local_1c;
  uVar2 = ((local_1c >> 0x19 | local_1c << 7) ^ local_1c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_20 = uVar1 ^ local_20;
  uVar2 = ((local_20 >> 0x19 | local_20 << 7) ^ local_20) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_24 = uVar3 ^ local_24;
  uVar2 = ((local_24 >> 0x19 | local_24 << 7) ^ local_24) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_28 = uVar1 ^ local_28;
  uVar2 = ((local_28 >> 0x19 | local_28 << 7) ^ local_28) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_2c = uVar3 ^ local_2c;
  uVar2 = ((local_2c >> 0x19 | local_2c << 7) ^ local_2c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_30 = uVar1 ^ local_30;
  uVar2 = ((local_30 >> 0x19 | local_30 << 7) ^ local_30) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_34 = uVar3 ^ local_34;
  uVar2 = ((local_34 >> 0x19 | local_34 << 7) ^ local_34) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_38 = uVar1 ^ local_38;
  uVar2 = ((local_38 >> 0x19 | local_38 << 7) ^ local_38) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_3c = uVar3 ^ local_3c;
  uVar2 = ((local_3c >> 0x19 | local_3c << 7) ^ local_3c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_40 = uVar1 ^ local_40;
  uVar2 = ((local_40 >> 0x19 | local_40 << 7) ^ local_40) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_44 = uVar3 ^ local_44;
  uVar2 = ((local_44 >> 0x19 | local_44 << 7) ^ local_44) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_48 = uVar1 ^ local_48;
  uVar2 = ((local_48 >> 0x19 | local_48 << 7) ^ local_48) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  return CONCAT44(uVar2 >> 0x10 ^ uVar2 ^ uVar3,uVar1);
}

// ---- 0x140001370 FUN_140001370 (size=755) ----

undefined8 FUN_140001370(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  FUN_140001740(param_1,&local_48);
  local_48 = (uint)param_2 ^ local_48;
  uVar1 = ((local_48 >> 0x19 | local_48 << 7) ^ local_48) * -0x7a143595;
  uVar1 = (uVar1 >> 0xd ^ uVar1) * -0x3d4d51cb;
  uVar1 = (uint)((ulonglong)param_2 >> 0x20) ^ uVar1 >> 0x10 ^ uVar1;
  local_44 = uVar1 ^ local_44;
  uVar2 = ((local_44 >> 0x19 | local_44 << 7) ^ local_44) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ (uint)param_2;
  local_40 = uVar3 ^ local_40;
  uVar2 = ((local_40 >> 0x19 | local_40 << 7) ^ local_40) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_3c = uVar1 ^ local_3c;
  uVar2 = ((local_3c >> 0x19 | local_3c << 7) ^ local_3c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_38 = uVar3 ^ local_38;
  uVar2 = ((local_38 >> 0x19 | local_38 << 7) ^ local_38) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_34 = uVar1 ^ local_34;
  uVar2 = ((local_34 >> 0x19 | local_34 << 7) ^ local_34) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_30 = uVar3 ^ local_30;
  uVar2 = ((local_30 >> 0x19 | local_30 << 7) ^ local_30) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_2c = uVar1 ^ local_2c;
  uVar2 = ((local_2c >> 0x19 | local_2c << 7) ^ local_2c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_28 = uVar3 ^ local_28;
  uVar2 = ((local_28 >> 0x19 | local_28 << 7) ^ local_28) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_24 = uVar1 ^ local_24;
  uVar2 = ((local_24 >> 0x19 | local_24 << 7) ^ local_24) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_20 = uVar3 ^ local_20;
  uVar2 = ((local_20 >> 0x19 | local_20 << 7) ^ local_20) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_1c = uVar1 ^ local_1c;
  uVar2 = ((local_1c >> 0x19 | local_1c << 7) ^ local_1c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_18 = uVar3 ^ local_18;
  uVar2 = ((local_18 >> 0x19 | local_18 << 7) ^ local_18) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_14 = uVar1 ^ local_14;
  uVar2 = ((local_14 >> 0x19 | local_14 << 7) ^ local_14) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_10 = uVar3 ^ local_10;
  uVar2 = ((local_10 >> 0x19 | local_10 << 7) ^ local_10) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_c = uVar1 ^ local_c;
  uVar2 = ((local_c >> 0x19 | local_c << 7) ^ local_c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  return CONCAT44(uVar1,uVar2 >> 0x10 ^ uVar2 ^ uVar3);
}

// ---- 0x1400016A0 FUN_1400016a0 (size=151) ----

void FUN_1400016a0(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_18 = *param_1;
  uStack_10 = param_1[1];
  local_28 = 1;
  uStack_20 = 0;
  uVar2 = 0x7e;
  do {
    FUN_140002170((uint *)&local_28,(uint *)&local_28,(uint *)&local_28);
    if ((*(uint *)(param_2 + (uVar2 >> 5) * 4) >> ((byte)uVar2 & 0x1f) & 1) != 0) {
      FUN_140002170((uint *)&local_28,(uint *)&local_28,(uint *)&local_18);
    }
    uVar1 = (int)uVar2 - 1;
    uVar2 = (ulonglong)uVar1;
  } while (-1 < (int)uVar1);
  *param_3 = local_28;
  param_3[1] = uStack_20;
  return;
}

// ---- 0x140001740 FUN_140001740 (size=823) ----

void FUN_140001740(longlong param_1,uint *param_2)

{
  uint uVar1;
  ulonglong uVar2;
  
  uVar2 = (param_1 + 0x9e3779b97f4a7c15U >> 0x1e ^ param_1 + 0x9e3779b97f4a7c15U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  *param_2 = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x3c6ef372fe94f82aU >> 0x1e ^ param_1 + 0x3c6ef372fe94f82aU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[1] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xdaa66d2c7ddf743fU >> 0x1e ^ param_1 + 0xdaa66d2c7ddf743fU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[2] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x78dde6e5fd29f054U >> 0x1e ^ param_1 + 0x78dde6e5fd29f054U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[3] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x1715609f7c746c69U >> 0x1e ^ param_1 + 0x1715609f7c746c69U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[4] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xb54cda58fbbee87eU >> 0x1e ^ param_1 + 0xb54cda58fbbee87eU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[5] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x538454127b096493U >> 0x1e ^ param_1 + 0x538454127b096493U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[6] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xf1bbcdcbfa53e0a8U >> 0x1e ^ param_1 + 0xf1bbcdcbfa53e0a8U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[7] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x8ff34785799e5cbdU >> 0x1e ^ param_1 + 0x8ff34785799e5cbdU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[8] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x2e2ac13ef8e8d8d2U >> 0x1e ^ param_1 + 0x2e2ac13ef8e8d8d2U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[9] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xcc623af8783354e7U >> 0x1e ^ param_1 + 0xcc623af8783354e7U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[10] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x6a99b4b1f77dd0fcU >> 0x1e ^ param_1 + 0x6a99b4b1f77dd0fcU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xb] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x8d12e6b76c84d11U >> 0x1e ^ param_1 + 0x8d12e6b76c84d11U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xc] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xa708a824f612c926U >> 0x1e ^ param_1 + 0xa708a824f612c926U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xd] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x454021de755d453bU >> 0x1e ^ param_1 + 0x454021de755d453bU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xe] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xe3779b97f4a7c150U >> 0x1e ^ param_1 + 0xe3779b97f4a7c150U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xf] = uVar1 >> 0x1f ^ uVar1;
  return;
}

// ---- 0x140001A80 FUN_140001a80 (size=250) ----

undefined8 FUN_140001a80(char *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  size_t sVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  uint uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  
  sVar4 = strlen(param_1);
  if (0x1f < sVar4 - 1) {
    return 0;
  }
  uVar5 = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[0] = 0;
  param_2[1] = 0;
  uVar6 = uVar5;
  uVar8 = uVar5;
  uVar9 = uVar5;
  uVar10 = uVar5;
  if (sVar4 != 0) {
    while( true ) {
      bVar1 = param_1[uVar5];
      if (bVar1 - 0x30 < 10) {
        uVar2 = bVar1 - 0x30;
      }
      else if (bVar1 - 0x61 < 6) {
        uVar2 = bVar1 - 0x57;
      }
      else {
        if (5 < bVar1 - 0x41) {
          return 0;
        }
        uVar2 = bVar1 - 0x37;
      }
      if ((int)uVar2 < 0) {
        return 0;
      }
      uVar2 = (uint)uVar8 << 4 | uVar2;
      uVar11 = (uint)uVar9 << 4 | (uint)uVar8 >> 0x1c;
      uVar7 = (uint)uVar10 << 4 | (uint)uVar9 >> 0x1c;
      uVar3 = (uint)uVar6 << 4 | (uint)uVar10 >> 0x1c;
      *param_2 = uVar2;
      param_2[1] = uVar11;
      param_2[2] = uVar7;
      param_2[3] = uVar3;
      if (0xfffffff < (uint)uVar6) {
        return 0;
      }
      uVar5 = uVar5 + 1;
      if (sVar4 <= uVar5) break;
      uVar6 = (ulonglong)uVar3;
      uVar8 = (ulonglong)uVar2;
      uVar9 = (ulonglong)uVar11;
      uVar10 = (ulonglong)uVar7;
    }
    if ((int)uVar3 < 0) {
      return 0;
    }
  }
  return 1;
}

// ---- 0x140001B80 FUN_140001b80 (size=1064) ----

void FUN_140001b80(longlong param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  sbyte sVar3;
  sbyte sVar4;
  sbyte sVar5;
  sbyte sVar6;
  sbyte sVar7;
  sbyte sVar8;
  sbyte sVar9;
  sbyte sVar10;
  uint uVar11;
  longlong lVar12;
  uint uVar13;
  ulonglong uVar14;
  
  iVar2 = 0;
  bVar1 = false;
  uVar14 = 0x1f;
  do {
    uVar13 = (uint)uVar14;
    sVar3 = (sbyte)((uVar13 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (uVar14 >> 3) * 4) >> sVar3 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar4 = (sbyte)((uVar13 - 1 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 1 >> 3) * 4) >> sVar4 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 1)) {
      lVar12 = (longlong)iVar2;
      bVar1 = true;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar5 = (sbyte)((uVar13 - 2 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 2 >> 3) * 4) >> sVar5 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 2)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar6 = (sbyte)((uVar13 - 3 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 3 >> 3) * 4) >> sVar6 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 3)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar7 = (sbyte)((uVar13 - 4 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 4 >> 3) * 4) >> sVar7 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 4)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar8 = (sbyte)((uVar13 + 3 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 5 >> 3) * 4) >> sVar8 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 5)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar9 = (sbyte)((uVar13 + 2 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 6 >> 3) * 4) >> sVar9 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 6)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar10 = (sbyte)((uVar13 + 1 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 7 >> 3) * 4) >> sVar10 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 7)) {
      lVar12 = (longlong)iVar2;
      bVar1 = true;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 8 >> 3) * 4) >> sVar3 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 8)) {
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      bVar1 = true;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 9 >> 3) * 4) >> sVar4 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 9)) {
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      bVar1 = true;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 10 >> 3) * 4) >> sVar5 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 10)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xb >> 3) * 4) >> sVar6 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xb)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xc >> 3) * 4) >> sVar7 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xc)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xd >> 3) * 4) >> sVar8 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xd)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xe >> 3) * 4) >> sVar9 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xe)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xf >> 3) * 4) >> sVar10 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xf)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar14 = (ulonglong)(uVar13 - 0x10);
  } while (-1 < (int)(uVar13 - 0x10));
  *(undefined1 *)(iVar2 + param_2) = 0;
  return;
}

// ---- 0x140002040 FUN_140002040 (size=222) ----

void FUN_140002040(int *param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  int iVar5;
  ulonglong uVar6;
  int iVar7;
  ulonglong uVar8;
  
  uVar8 = (ulonglong)*param_2 + (ulonglong)*param_3;
  uVar6 = (ulonglong)param_2[1] + (ulonglong)param_3[1] + (uVar8 >> 0x20);
  uVar2 = (ulonglong)param_2[2] + (ulonglong)param_3[2] + (uVar6 >> 0x20);
  uVar1 = (int)(uVar2 >> 0x20) + param_2[3] + param_3[3];
  while (iVar3 = (int)uVar1 >> 0x1f, -iVar3 != 0) {
    uVar1 = uVar1 & 0x7fffffff;
    uVar4 = (uVar8 & 0xffffffff) + (ulonglong)(uint)-iVar3;
    uVar8 = uVar4 & 0xffffffff;
    if ((int)(uVar4 >> 0x20) != 0) {
      uVar4 = (uVar4 >> 0x20) + (uVar6 & 0xffffffff);
      uVar6 = uVar4 & 0xffffffff;
      if ((int)(uVar4 >> 0x20) != 0) {
        uVar4 = (uVar4 >> 0x20) + (uVar2 & 0xffffffff);
        uVar2 = uVar4 & 0xffffffff;
        iVar3 = (int)(uVar4 >> 0x20);
        if (iVar3 != 0) {
          uVar1 = uVar1 + iVar3;
        }
      }
    }
  }
  iVar5 = (int)uVar6;
  iVar3 = (int)uVar2;
  iVar7 = (int)uVar8;
  if ((((iVar7 == -1) && (iVar5 == -1)) && (iVar3 == -1)) && (uVar1 == 0x7fffffff)) {
    uVar1 = 0;
    iVar3 = 0;
    iVar5 = 0;
    iVar7 = 0;
  }
  param_1[2] = iVar3;
  *param_1 = iVar7;
  param_1[1] = iVar5;
  param_1[3] = uVar1;
  return;
}

// ---- 0x140002170 FUN_140002170 (size=1338) ----

void FUN_140002170(uint *param_1,uint *param_2,uint *param_3)

{
  uint *puVar1;
  ulonglong uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint uVar14;
  uint uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong local_88;
  undefined8 local_80;
  ulonglong local_78;
  undefined8 local_70;
  uint local_68 [4];
  undefined8 local_58;
  undefined8 local_50;
  
  uVar12 = (ulonglong)*param_2;
  uVar7 = (ulonglong)*param_3;
  uVar17 = (ulonglong)param_3[1];
  uVar13 = (ulonglong)param_3[2];
  uVar18 = (ulonglong)param_3[3];
  uVar9 = *param_3 * uVar12;
  local_58._0_4_ = 0;
  local_58 = 0;
  local_68[0] = (uint)uVar9;
  uVar5 = 4;
  local_50 = 0;
  uVar16 = uVar17 * uVar12 + (uVar9 >> 0x20);
  local_68[1] = (uint)uVar16;
  uVar10 = param_3[2] * uVar12 + (uVar16 >> 0x20);
  local_68[2] = (uint)uVar10;
  uVar12 = uVar12 * uVar18 + (uVar10 >> 0x20);
  local_68[3] = (uint)uVar12;
  uVar9 = uVar12 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar10 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar10];
      local_68[uVar10] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar12 = (ulonglong)local_68[3];
    uVar10 = (ulonglong)local_68[2];
    uVar16 = (ulonglong)local_68[1];
  }
  uVar2 = (ulonglong)param_2[1];
  uVar9 = uVar7 * uVar2 + (uVar16 & 0xffffffff);
  local_68[1] = (int)uVar9;
  uVar10 = (uVar10 & 0xffffffff) + uVar17 * uVar2 + (uVar9 >> 0x20);
  local_68[2] = (int)uVar10;
  uVar12 = (uVar12 & 0xffffffff) + uVar13 * uVar2 + (uVar10 >> 0x20);
  local_68[3] = (int)uVar12;
  uVar5 = 5;
  uVar16 = (ulonglong)(uint)local_58 + uVar18 * uVar2 + (uVar12 >> 0x20);
  local_58 = CONCAT44(local_58._4_4_,(int)uVar16);
  uVar9 = uVar16 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar2];
      local_68[uVar2] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar16 = uVar16 & 0xffffffff;
    uVar12 = uVar12 & 0xffffffff;
    uVar10 = uVar10 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[2];
  uVar9 = uVar7 * uVar2 + (uVar10 & 0xffffffff);
  local_68[2] = (int)uVar9;
  uVar12 = (uVar12 & 0xffffffff) + uVar17 * uVar2 + (uVar9 >> 0x20);
  local_68[3] = (int)uVar12;
  uVar16 = (uVar16 & 0xffffffff) + uVar13 * uVar2 + (uVar12 >> 0x20);
  uVar5 = 6;
  uVar10 = (ulonglong)local_58._4_4_ + uVar18 * uVar2 + (uVar16 >> 0x20);
  local_58 = CONCAT44((int)uVar10,(int)uVar16);
  uVar9 = uVar10 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar2];
      local_68[uVar2] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar10 = uVar10 & 0xffffffff;
    uVar16 = uVar16 & 0xffffffff;
    uVar12 = uVar12 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[3];
  uVar9 = (uVar12 & 0xffffffff) + uVar7 * uVar2;
  local_68[3] = (int)uVar9;
  uVar7 = uVar2 * uVar17 + (uVar9 >> 0x20) + (uVar16 & 0xffffffff);
  uVar9 = (uVar10 & 0xffffffff) + (uVar7 >> 0x20) + uVar13 * uVar2;
  local_58 = CONCAT44((int)uVar9,(int)uVar7);
  uVar9 = (uVar9 >> 0x20) + uVar18 * uVar2 + (local_50 & 0xffffffff);
  local_50 = CONCAT44(local_50._4_4_,(int)uVar9);
  for (uVar5 = 7; (uVar9 >> 0x20 != 0 && (uVar5 < 8)); uVar5 = uVar5 + 1) {
    uVar9 = (uVar9 >> 0x20) + (ulonglong)local_68[uVar5];
    local_68[uVar5] = (uint)uVar9;
  }
  uVar13 = 0;
  local_80 = 0;
  uVar5 = 0;
  local_88 = 0;
  uVar9 = uVar13;
  do {
    uVar7 = uVar9 >> 5;
    bVar3 = (byte)uVar9 & 0x1f;
    uVar6 = (int)uVar9 + 1;
    uVar9 = (ulonglong)uVar6;
    puVar1 = (uint *)((longlong)&local_88 + uVar7 * 4);
    *puVar1 = *puVar1 | (local_68[uVar7] >> bVar3 & 1) << bVar3;
  } while (uVar6 < 0x7f);
  local_70 = 0;
  local_78 = 0;
  uVar9 = uVar13;
  do {
    uVar6 = (int)uVar9 + 0x7f;
    puVar1 = (uint *)((longlong)&local_78 + (uVar9 >> 5) * 4);
    uVar8 = (int)uVar9 + 1;
    *puVar1 = *puVar1 | (local_68[uVar6 >> 5] >> ((byte)uVar6 & 0x1f) & 1) << ((byte)uVar9 & 0x1f);
    uVar9 = (ulonglong)uVar8;
  } while (uVar8 < 0x7f);
  uVar9 = (local_78 & 0xffffffff) + (local_88 & 0xffffffff);
  local_50._4_4_ = local_50._4_4_ >> 0x1e;
  uVar7 = (uVar9 >> 0x20) + (local_78 >> 0x20) + (local_88 >> 0x20);
  uVar10 = (uVar7 >> 0x20) + (local_70 & 0xffffffff) + (local_80 & 0xffffffff);
  uVar6 = (int)(uVar10 >> 0x20) + local_70._4_4_ + local_80._4_4_;
  while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
    uVar6 = uVar6 & 0x7fffffff;
    uVar12 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
    uVar9 = uVar12 & 0xffffffff;
    if ((int)(uVar12 >> 0x20) != 0) {
      uVar12 = (uVar12 >> 0x20) + (uVar7 & 0xffffffff);
      uVar7 = uVar12 & 0xffffffff;
      if ((int)(uVar12 >> 0x20) != 0) {
        uVar12 = (uVar12 >> 0x20) + (uVar10 & 0xffffffff);
        uVar10 = uVar12 & 0xffffffff;
        iVar4 = (int)(uVar12 >> 0x20);
        if (iVar4 != 0) {
          uVar6 = uVar6 + iVar4;
        }
      }
    }
  }
  if (((((int)uVar9 == -1) && ((int)uVar7 == -1)) && ((int)uVar10 == -1)) && (uVar6 == 0x7fffffff))
  {
    uVar9 = uVar13;
    uVar7 = uVar13;
    uVar10 = uVar13;
    uVar6 = uVar5;
  }
  uVar8 = (uint)uVar9;
  uVar11 = (uint)uVar7;
  uVar14 = (uint)uVar10;
  if (local_50._4_4_ != 0) {
    uVar9 = (uVar9 & 0xffffffff) + (ulonglong)local_50._4_4_;
    uVar13 = (uVar7 & 0xffffffff) + (uVar9 >> 0x20);
    uVar7 = (uVar10 & 0xffffffff) + (uVar13 >> 0x20);
    uVar6 = (int)(uVar7 >> 0x20) + uVar6;
    while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
      uVar6 = uVar6 & 0x7fffffff;
      uVar10 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar9 = uVar10 & 0xffffffff;
      if ((int)(uVar10 >> 0x20) != 0) {
        uVar10 = (uVar10 >> 0x20) + (uVar13 & 0xffffffff);
        uVar13 = uVar10 & 0xffffffff;
        if ((int)(uVar10 >> 0x20) != 0) {
          uVar10 = (uVar10 >> 0x20) + (uVar7 & 0xffffffff);
          uVar7 = uVar10 & 0xffffffff;
          iVar4 = (int)(uVar10 >> 0x20);
          if (iVar4 != 0) {
            uVar6 = uVar6 + iVar4;
          }
        }
      }
    }
    uVar14 = (uint)uVar7;
    uVar11 = (uint)uVar13;
    uVar8 = (uint)uVar9;
    uVar15 = 0;
    if (((uVar8 == 0xffffffff) && (uVar11 == 0xffffffff)) &&
       ((uVar14 == 0xffffffff && (uVar6 == 0x7fffffff)))) {
      uVar6 = uVar5;
      uVar8 = 0;
      uVar11 = uVar15;
      uVar14 = uVar15;
    }
    uVar9 = (ulonglong)uVar8 + (ulonglong)local_50._4_4_;
    uVar13 = (ulonglong)uVar11 + (uVar9 >> 0x20);
    uVar7 = (ulonglong)uVar14 + (uVar13 >> 0x20);
    uVar6 = (int)(uVar7 >> 0x20) + uVar6;
    while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
      uVar6 = uVar6 & 0x7fffffff;
      uVar10 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar9 = uVar10 & 0xffffffff;
      if ((int)(uVar10 >> 0x20) != 0) {
        uVar10 = (uVar10 >> 0x20) + (uVar13 & 0xffffffff);
        uVar13 = uVar10 & 0xffffffff;
        if ((int)(uVar10 >> 0x20) != 0) {
          uVar10 = (uVar10 >> 0x20) + (uVar7 & 0xffffffff);
          uVar7 = uVar10 & 0xffffffff;
          iVar4 = (int)(uVar10 >> 0x20);
          if (iVar4 != 0) {
            uVar6 = uVar6 + iVar4;
          }
        }
      }
    }
    uVar14 = (uint)uVar7;
    uVar11 = (uint)uVar13;
    uVar8 = (uint)uVar9;
    if (((uVar8 == 0xffffffff) && (uVar11 == 0xffffffff)) &&
       ((uVar14 == 0xffffffff && (uVar6 == 0x7fffffff)))) {
      uVar6 = uVar5;
      uVar8 = uVar15;
      uVar11 = uVar15;
      uVar14 = 0;
    }
  }
  *param_1 = uVar8;
  param_1[1] = uVar11;
  param_1[2] = uVar14;
  param_1[3] = uVar6;
  return;
}

// ---- 0x1400026C0 FUN_1400026c0 (size=854) ----

undefined8 FUN_1400026c0(int param_1,char *param_2)

{
  byte *pbVar1;
  byte bVar2;
  size_t sVar3;
  void *pvVar4;
  void *_Memory;
  FILE *pFVar5;
  size_t sVar6;
  undefined8 uVar7;
  int iVar8;
  ulonglong uVar9;
  size_t sVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong _Count;
  byte bVar18;
  
  sVar3 = strlen(param_2);
  if (0xf < sVar3 - 1) {
LAB_1400029fc:
    puts("ERR key");
    return 2;
  }
  uVar12 = 0;
  uVar13 = 0;
  if (sVar3 != 0) {
    do {
      bVar18 = param_2[uVar13];
      if (bVar18 - 0x30 < 10) {
        iVar8 = bVar18 - 0x30;
      }
      else if (bVar18 - 0x61 < 6) {
        iVar8 = bVar18 - 0x57;
      }
      else {
        if (5 < bVar18 - 0x41) goto LAB_1400029fc;
        iVar8 = bVar18 - 0x37;
      }
      if (iVar8 < 0) goto LAB_1400029fc;
      uVar13 = uVar13 + 1;
      uVar12 = uVar12 << 4 | (longlong)iVar8;
    } while (uVar13 < sVar3);
  }
  sVar3 = 0x1000;
  pvVar4 = malloc(0x1000);
  if (pvVar4 != (void *)0x0) {
    sVar10 = 0;
    do {
      _Memory = pvVar4;
      if (sVar10 == sVar3) {
        sVar3 = sVar3 * 2;
        _Memory = realloc(pvVar4,sVar3);
        if (_Memory == (void *)0x0) {
          free(pvVar4);
          goto LAB_1400027e6;
        }
      }
      pFVar5 = (FILE *)__acrt_iob_func(0);
      sVar6 = fread((void *)((longlong)_Memory + sVar10),1,sVar3 - sVar10,pFVar5);
      sVar10 = sVar10 + sVar6;
      pvVar4 = _Memory;
    } while (sVar6 != 0);
    if (_Memory != (void *)0x0) {
      if ((param_1 != 0) && ((sVar10 & 7) != 0)) {
        free(_Memory);
        puts("ERR len");
        return 3;
      }
      _Count = sVar10 + 7 & 0xfffffffffffffff8;
      uVar13 = _Count;
      if (_Count == 0) {
        uVar13 = 1;
      }
      pvVar4 = malloc(uVar13);
      if (pvVar4 == (void *)0x0) {
        free(_Memory);
        puts("ERR mem");
        return 3;
      }
      uVar13 = 0;
      if (_Count != 0) {
        do {
          pbVar1 = (byte *)((longlong)_Memory + uVar13);
          if (uVar13 < sVar10) {
            uVar9 = (ulonglong)*pbVar1;
          }
          else {
            uVar9 = 0;
          }
          if (uVar13 + 1 < sVar10) {
            bVar18 = pbVar1[1];
          }
          else {
            bVar18 = 0;
          }
          if (uVar13 + 2 < sVar10) {
            uVar11 = (ulonglong)pbVar1[2];
          }
          else {
            uVar11 = 0;
          }
          if (uVar13 + 3 < sVar10) {
            uVar17 = (ulonglong)pbVar1[3];
          }
          else {
            uVar17 = 0;
          }
          if (uVar13 + 4 < sVar10) {
            uVar16 = (ulonglong)pbVar1[4];
          }
          else {
            uVar16 = 0;
          }
          if (uVar13 + 5 < sVar10) {
            uVar15 = (ulonglong)pbVar1[5];
          }
          else {
            uVar15 = 0;
          }
          if (uVar13 + 6 < sVar10) {
            uVar14 = (ulonglong)pbVar1[6];
          }
          else {
            uVar14 = 0;
          }
          if (uVar13 + 7 < sVar10) {
            bVar2 = pbVar1[7];
          }
          else {
            bVar2 = 0;
          }
          uVar9 = (((((((ulonglong)bVar2 << 8 | uVar14) << 8 | uVar15) << 8 | uVar16) << 8 | uVar17)
                    << 8 | uVar11) << 8 | (ulonglong)bVar18) << 8 | uVar9;
          if (param_1 == 0) {
            uVar7 = FUN_140001370(uVar12,uVar9);
          }
          else {
            uVar7 = FUN_140001070(uVar12,uVar9);
          }
          *(char *)((longlong)pvVar4 + uVar13) = (char)uVar7;
          *(char *)((longlong)pvVar4 + uVar13 + 1) = (char)((ulonglong)uVar7 >> 8);
          *(char *)((longlong)pvVar4 + uVar13 + 2) = (char)((ulonglong)uVar7 >> 0x10);
          *(char *)((longlong)pvVar4 + uVar13 + 3) = (char)((ulonglong)uVar7 >> 0x18);
          *(char *)((longlong)pvVar4 + uVar13 + 4) = (char)((ulonglong)uVar7 >> 0x20);
          *(char *)((longlong)pvVar4 + uVar13 + 5) = (char)((ulonglong)uVar7 >> 0x28);
          *(char *)((longlong)pvVar4 + uVar13 + 6) = (char)((ulonglong)uVar7 >> 0x30);
          *(char *)((longlong)pvVar4 + uVar13 + 7) = (char)((ulonglong)uVar7 >> 0x38);
          uVar13 = uVar13 + 8;
        } while (uVar13 < _Count);
        pFVar5 = (FILE *)__acrt_iob_func(1);
        fwrite(pvVar4,1,_Count,pFVar5);
      }
      free(_Memory);
      free(pvVar4);
      return 0;
    }
  }
LAB_1400027e6:
  puts("ERR mem");
  return 3;
}

// ---- 0x140002AB0 FUN_140002ab0 (size=421) ----

undefined8 FUN_140002ab0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong lVar5;
  char *_Str;
  longlong lVar6;
  uint local_68 [4];
  uint local_58 [4];
  undefined8 local_48 [2];
  char local_38 [48];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if (param_1 == 3) {
    lVar3 = 0;
    lVar5 = lVar3;
    while (lVar6 = lVar5 + 1,
          *(char *)(*(longlong *)(param_2 + 8) + lVar5) == (&DAT_140004290)[lVar5]) {
      lVar5 = lVar6;
      if (lVar6 == 4) {
        uVar4 = FUN_1400026c0(0,*(char **)(param_2 + 0x10));
        return uVar4;
      }
    }
    while (lVar5 = lVar3 + 1,
          *(char *)(*(longlong *)(param_2 + 8) + lVar3) == (&DAT_140004294)[lVar3]) {
      lVar3 = lVar5;
      if (lVar5 == 4) {
        uVar4 = FUN_1400026c0(1,*(char **)(param_2 + 0x10));
        return uVar4;
      }
    }
  }
  else if (param_1 == 4) {
    lVar3 = 0;
    do {
      lVar5 = lVar3 + 1;
      if (*(char *)(*(longlong *)(param_2 + 8) + lVar3) != (&DAT_140004298)[lVar3])
      goto LAB_140002c32;
      lVar3 = lVar5;
    } while (lVar5 != 4);
    uVar4 = FUN_140001a80(*(char **)(param_2 + 0x10),local_58);
    if (((int)uVar4 != 0) &&
       (uVar4 = FUN_140001a80(*(char **)(param_2 + 0x18),local_68), (int)uVar4 != 0)) {
      FUN_1400016a0((undefined8 *)local_58,(longlong)local_68,local_48);
      FUN_140001b80((longlong)local_48,(longlong)local_38);
      puts(local_38);
      return 0;
    }
    _Str = "ERR hex";
    goto LAB_140002c39;
  }
LAB_140002c32:
  _Str = "ERR usage";
LAB_140002c39:
  puts(_Str);
  return 2;
}

// ---- 0x140002C60 FUN_140002c60 (size=165) ----

undefined8 FUN_140002c60(char *param_1,ulonglong *param_2)

{
  byte bVar1;
  size_t sVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  
  sVar2 = strlen(param_1);
  if (0xf < sVar2 - 1) {
    return 0;
  }
  uVar5 = 0;
  uVar4 = 0;
  if (sVar2 != 0) {
    do {
      bVar1 = param_1[uVar4];
      if (bVar1 - 0x30 < 10) {
        iVar3 = -0x30;
      }
      else if (bVar1 - 0x61 < 6) {
        iVar3 = -0x57;
      }
      else {
        if (5 < bVar1 - 0x41) {
          return 0;
        }
        iVar3 = -0x37;
      }
      if ((int)((uint)bVar1 + iVar3) < 0) {
        return 0;
      }
      uVar4 = uVar4 + 1;
      uVar5 = (ulonglong)bVar1 + (longlong)iVar3 | uVar5 << 4;
    } while (uVar4 < sVar2);
  }
  *param_2 = uVar5;
  return 1;
}

// ---- 0x140002D10 FUN_140002d10 (size=173) ----

void * FUN_140002d10(size_t *param_1)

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

// ---- 0x140002DF4 FUN_140002df4 (size=182) ----

void FUN_140002df4(void)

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
  uVar5 = FUN_140003654();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140003650();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400037f4();
    atexit(FUN_140003830);
    uVar7 = FUN_140003648();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140003664();
      bVar2 = FUN_1400036b8();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(&LAB_140003644);
      }
      FUN_140003684();
      FUN_140003688();
      uVar5 = FUN_140003660();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140003680();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_14000372c();
      uVar5 = thunk_FUN_140003794();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400036e0(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002EAC FUN_140002eac (size=16) ----

undefined8 FUN_140002eac(void)

{
  FUN_14000369c();
  return 0;
}

// ---- 0x140002EBC FUN_140002ebc (size=25) ----

void FUN_140002ebc(void)

{
  ulonglong uVar1;
  
  FUN_140003784();
  uVar1 = FUN_14000365c();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002ED8 mainCRTStartup (size=18) ----

/* Library Function - Single Match
    mainCRTStartup
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void mainCRTStartup(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002EEC __scrt_common_main_seh (size=346) ----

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
    FUN_1400036e0(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400060a0 != 1) {
      if (DAT_1400060a0 == 0) {
        DAT_1400060a0 = 1;
        iVar4 = _initterm_e(&DAT_140004220,&DAT_140004238);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_140004208,&DAT_140004218);
        DAT_1400060a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_1400036c4();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_1400036cc();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140002ab0(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140003058;
    }
  }
  FUN_1400036e0(7);
LAB_140003058:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140003084 FUN_140003084 (size=54) ----

void FUN_140003084(void)

{
  longlong lVar1;
  longlong *plVar2;
  int *piVar3;
  
  _get_initial_narrow_environment();
  plVar2 = (longlong *)__p___argv();
  lVar1 = *plVar2;
  piVar3 = (int *)__p___argc();
  FUN_140002ab0(*piVar3,lVar1);
  return;
}

// ---- 0x1400030C8 FUN_1400030c8 (size=26) ----

void FUN_1400030c8(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140003650();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x1400030E4 FUN_1400030e4 (size=20) ----

void FUN_1400030e4(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140003654();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x1400030F8 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140003194 __scrt_acquire_startup_lock (size=57) ----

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
LAB_1400031c2:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400060a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400060a8;
        pvVar1 = DAT_1400060a8;
      }
      DAT_1400060a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_1400031c2;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x1400031D0 __scrt_dllmain_after_initialize_c (size=52) ----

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
    uVar3 = FUN_140003648();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = __isa_available_init();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

// ---- 0x140003204 __scrt_dllmain_before_initialize_c (size=21) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Release */

bool __scrt_dllmain_before_initialize_c(void)

{
  undefined8 uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (char)uVar1 != '\0';
}

// ---- 0x14000321C FUN_14000321c (size=40) ----

undefined1 FUN_14000321c(void)

{
  char cVar1;
  
  cVar1 = FUN_140003eac();
  if (cVar1 != '\0') {
    cVar1 = FUN_140003eac();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_140003eb0();
  }
  return 0;
}

// ---- 0x140003244 FUN_140003244 (size=21) ----

undefined1 FUN_140003244(void)

{
  FUN_140003eb0();
  FUN_140003eb0();
  return 1;
}

// ---- 0x14000325C __scrt_dllmain_exception_filter (size=96) ----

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

// ---- 0x1400032BC __scrt_dllmain_uninitialize_c (size=48) ----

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
    _execute_onexit_table(&DAT_1400060b8);
    return;
  }
  uVar2 = FUN_140003ebc();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}

// ---- 0x1400032EC FUN_1400032ec (size=20) ----

void FUN_1400032ec(void)

{
  FUN_140003eb8();
  FUN_140003eb8();
  return;
}

// ---- 0x140003300 __scrt_initialize_crt (size=58) ----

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
    DAT_1400060b0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140003ea8();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140003ea8();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140003eb4();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x14000333C __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400060b1 == '\0') {
    if (1 < param_1) {
      FUN_1400036e0(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400060b8 = 0xffffffffffffffff;
      uRam00000001400060c0 = 0xffffffffffffffff;
      _DAT_1400060c8 = 0xffffffffffffffff;
      _DAT_1400060d0 = 0xffffffffffffffff;
      uRam00000001400060d8 = 0xffffffffffffffff;
      _DAT_1400060e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400060b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400060d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400060b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x1400033C8 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140003455) */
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
       param_1 - 0x140000000U < uVar1)) goto LAB_14000343e;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000343e:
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

// ---- 0x140003460 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400060a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140003484 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400060b0 == '\0') || (param_2 == '\0')) {
    FUN_140003eb4();
    FUN_140003eb4();
  }
  return 1;
}

// ---- 0x1400034B0 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400060b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400060b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x14000350C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140003524 FUN_140003524 (size=110) ----

ulonglong FUN_140003524(void)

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

// ---- 0x140003594 __security_init_cookie (size=175) ----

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
  
  if (DAT_140006040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140006040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140006040 == 0x2b992ddfa232) {
      DAT_140006040 = 0x2b992ddfa233;
    }
  }
  _DAT_140006080 = ~DAT_140006040;
  return;
}

// ---- 0x140003648 FUN_140003648 (size=6) ----

undefined8 FUN_140003648(void)

{
  return 1;
}

// ---- 0x140003650 FUN_140003650 (size=3) ----

undefined8 FUN_140003650(void)

{
  return 0;
}

// ---- 0x140003654 FUN_140003654 (size=6) ----

undefined8 FUN_140003654(void)

{
  return 0x4000;
}

// ---- 0x14000365C FUN_14000365c (size=3) ----

undefined8 FUN_14000365c(void)

{
  return 0;
}

// ---- 0x140003660 FUN_140003660 (size=3) ----

undefined8 FUN_140003660(void)

{
  return 0;
}

// ---- 0x140003664 FUN_140003664 (size=14) ----

void FUN_140003664(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000366b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400060f0);
  return;
}

// ---- 0x140003680 FUN_140003680 (size=3) ----

undefined1 FUN_140003680(void)

{
  return 1;
}

// ---- 0x140003684 FUN_140003684 (size=3) ----

void FUN_140003684(void)

{
  return;
}

// ---- 0x140003688 FUN_140003688 (size=3) ----

void FUN_140003688(void)

{
  return;
}

// ---- 0x14000368C FUN_14000368c (size=8) ----

undefined * FUN_14000368c(void)

{
  return &DAT_140006100;
}

// ---- 0x140003694 FUN_140003694 (size=8) ----

undefined * FUN_140003694(void)

{
  return &DAT_140006108;
}

// ---- 0x14000369C FUN_14000369c (size=27) ----

void FUN_14000369c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_14000368c();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140003694();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400036B8 FUN_1400036b8 (size=12) ----

bool FUN_1400036b8(void)

{
  return DAT_140006004 == 0;
}

// ---- 0x1400036C4 FUN_1400036c4 (size=8) ----

undefined * FUN_1400036c4(void)

{
  return &DAT_140006130;
}

// ---- 0x1400036CC FUN_1400036cc (size=8) ----

undefined * FUN_1400036cc(void)

{
  return &DAT_140006128;
}

// ---- 0x1400036E0 FUN_1400036e0 (size=5) ----

void FUN_1400036e0(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400036E8 __scrt_get_show_window_mode (size=58) ----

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

// ---- 0x14000372C FUN_14000372c (size=3) ----

undefined8 FUN_14000372c(void)

{
  return 0;
}

// ---- 0x140003730 __scrt_is_managed_app (size=82) ----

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

// ---- 0x140003784 FUN_140003784 (size=14) ----

void FUN_140003784(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000378b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140003798);
  return;
}

// ---- 0x140003794 FUN_140003794 (size=3) ----

undefined8 FUN_140003794(void)

{
  return 0;
}

// ---- 0x140003798 FUN_140003798 (size=90) ----

undefined8 FUN_140003798(undefined8 *param_1)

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

// ---- 0x1400037F4 FUN_1400037f4 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400037f4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004940; puVar1 < &DAT_140004940; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140003830 FUN_140003830 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003830(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004950; puVar1 < &DAT_140004950; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000386C _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400038BC FUN_1400038bc (size=51) ----

/* WARNING: Removing unreachable block (ram,0x0001400038e8) */

void FUN_1400038bc(undefined *param_1)

{
  return;
}

// ---- 0x1400038F0 FUN_1400038f0 (size=23) ----

/* WARNING: Removing unreachable block (ram,0x000140003900) */

void FUN_1400038f0(void)

{
  return;
}

// ---- 0x140003908 FUN_140003908 (size=55) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003908(undefined *param_1)

{
  if ((param_1 == &DAT_140004500) && (DAT_140006118 != 0)) {
    (*(code *)DAT_140006118)();
  }
  return;
}

// ---- 0x140003940 FUN_140003940 (size=27) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003940(void)

{
  if (DAT_140006118 != 0) {
    (*(code *)DAT_140006118)();
  }
  return;
}

// ---- 0x1400039FC FUN_1400039fc (size=76) ----

/* WARNING: Removing unreachable block (ram,0x000140003a41) */

void FUN_1400039fc(undefined *param_1,longlong param_2,undefined *param_3)

{
  return;
}

// ---- 0x140003A48 FUN_140003a48 (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003a48(undefined *param_1,longlong param_2,undefined *param_3)

{
  if (((param_3 < param_1 + (-0x140004500 - param_2)) && (param_1 == &DAT_140004500)) &&
     (DAT_140006118 != 0)) {
    (*(code *)DAT_140006118)();
  }
  return;
}

// ---- 0x140003AD0 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140003bbb) */
/* WARNING: Removing unreachable block (ram,0x000140003bab) */
/* WARNING: Removing unreachable block (ram,0x000140003b86) */
/* WARNING: Removing unreachable block (ram,0x000140003b0a) */
/* WARNING: Removing unreachable block (ram,0x000140003ae8) */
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
    _DAT_140006010 = 0x8000;
    _DAT_140006018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_140006120 = DAT_140006120 | 1;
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
      DAT_140006120 = DAT_140006120 | 2;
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
  _DAT_140006008 = 1;
  DAT_14000600c = 2;
  uVar7 = DAT_140006020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140006008 = 2;
    DAT_14000600c = 6;
    uVar7 = DAT_140006020 & 0xffffffffffffffee;
  }
  DAT_140006020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140006008 = 3;
      uVar5 = DAT_14000600c | 8;
      uVar7 = DAT_140006020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140006008 = 5;
        uVar5 = DAT_14000600c | 0x28;
        uVar7 = DAT_140006020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000600c = DAT_14000600c | 0x68;
          _DAT_140006008 = 6;
          uVar5 = DAT_14000600c;
          uVar7 = DAT_140006020 & 0xffffffffffffffd9;
        }
      }
      DAT_140006020 = uVar7;
      DAT_14000600c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140006020 = DAT_140006020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140006124 = uVar8 & 0x400ff;
        DAT_140006020 = DAT_140006020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140006124) {
          DAT_140006020 = DAT_140006020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140006020 = DAT_140006020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140003D6C __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140006090 != 0;
}

// ---- 0x140003EA8 FUN_140003ea8 (size=3) ----

undefined1 FUN_140003ea8(void)

{
  return 1;
}

// ---- 0x140003EAC FUN_140003eac (size=3) ----

undefined1 FUN_140003eac(void)

{
  return 1;
}

// ---- 0x140003EB0 FUN_140003eb0 (size=3) ----

undefined1 FUN_140003eb0(void)

{
  return 1;
}

// ---- 0x140003EB4 FUN_140003eb4 (size=3) ----

undefined1 FUN_140003eb4(void)

{
  return 1;
}

// ---- 0x140003EB8 FUN_140003eb8 (size=3) ----

undefined1 FUN_140003eb8(void)

{
  return 1;
}

// ---- 0x140003EBC FUN_140003ebc (size=3) ----

undefined8 FUN_140003ebc(void)

{
  return 0;
}

// ---- 0x140003EE0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003ee0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003F06 FUN_140003f06 (size=29) ----

void FUN_140003f06(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140003F24 FUN_140003f24 (size=23) ----

bool FUN_140003f24(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
