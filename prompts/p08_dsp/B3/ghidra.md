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

- Program: `p08_dsp`
- Variant: `B3`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p08_dsp / B3

## File
- binary: `p08_dsp.exe`
- sha256: `d63a454e44b7c2cf9e641e1136f13f393cb955ccd598ace5593aa777e42dc164`
- size: 87040 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1F48 (VA 0x140001F48)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x260C | 0x2800 | 6.235 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x1046 | 0x1200 | 4.039 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x140 | 0x200 | 0.573 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x1E0 | 0x200 | 3.601 | CNT_INITIALIZED_DATA, MEM_READ |
| _RDATA | 0x140008000 | 0x10F10 | 0x11000 | 5.365 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140019000 | 0x2C | 0x200 | 0.666 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-math-l1-1-0.dll** (2): `__setusermatherr`, `llround`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `__acrt_iob_func`, `fread`, `__stdio_common_vfprintf`, `__p__commode`, `puts`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `free`, `realloc`, `malloc`, `_set_new_mode`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtol`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_get_initial_narrow_environment`, `_configure_narrow_argv`, `_seh_filter_exe`, `exit`, `_exit`, `_initterm`, `_initialize_narrow_environment`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_set_app_type`, `_initterm_e`, `terminate`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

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

136 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004008 | .rdata | ascii | `2L` |
| 0x140004010 | .rdata | ascii | `HL` |
| 0x140004018 | .rdata | ascii | `^L` |
| 0x140004020 | .rdata | ascii | `xL` |
| 0x140004068 | .rdata | ascii | `tM` |
| 0x140004078 | .rdata | ascii | `~M` |
| 0x140004080 | .rdata | ascii | `HM` |
| 0x1400040B8 | .rdata | ascii | `,M` |
| 0x1400040E0 | .rdata | ascii | `FN` |
| 0x1400040E8 | .rdata | ascii | `NN` |
| 0x1400040F0 | .rdata | ascii | `,N` |
| 0x140004100 | .rdata | ascii | `dN` |
| 0x140004108 | .rdata | ascii | `rN` |
| 0x140004130 | .rdata | ascii | `8N` |
| 0x140004138 | .rdata | ascii | `>O` |
| 0x140004150 | .rdata | ascii | `0O` |
| 0x140004160 | .rdata | ascii | `VN` |
| 0x140004168 | .rdata | ascii | `6M` |
| 0x140004178 | .rdata | ascii | `ZM` |
| 0x140004188 | .rdata | ascii | `RM` |
| 0x1400041A8 | .rdata | ascii | `t"` |
| 0x1400041B0 | .rdata | ascii | `t"` |
| 0x140004250 | .rdata | ascii | `ERR usage` |
| 0x140004260 | .rdata | ascii | `ERR mem` |
| 0x140004268 | .rdata | ascii | `fir` |
| 0x140004270 | .rdata | ascii | `ERR input` |
| 0x14000427C | .rdata | ascii | `%d` |
| 0x140004280 | .rdata | ascii | `iir` |
| 0x140004284 | .rdata | ascii | `fft` |
| 0x140004288 | .rdata | ascii | `%d %d` |
| 0x140004299 | .rdata | ascii | `-DT` |
| 0x1400042D6 | .rdata | ascii | `@>` |
| 0x1400042E1 | .rdata | ascii | `-DT` |
| 0x140004348 | .rdata | ascii | `@\`` |
| 0x1400044A4 | .rdata | ascii | `Y%` |
| 0x1400044A8 | .rdata | ascii | `h%` |
| 0x1400044B4 | .rdata | ascii | `o&` |
| 0x1400047B3 | .rdata | ascii | `p!` |
| 0x140004818 | .rdata | ascii | `!/` |
| 0x1400048D0 | .rdata | ascii | `g ` |
| 0x140004938 | .rdata | ascii | `fh` |
| 0x14000493C | .rdata | ascii | `^x` |
| 0x140004970 | .rdata | ascii | `ih` |
| 0x140004974 | .rdata | ascii | `ax` |
| 0x1400049A8 | .rdata | ascii | `pJ` |
| 0x1400049CC | .rdata | ascii | `@@` |
| 0x1400049D0 | .rdata | ascii | ` K` |
| 0x1400049DC | .rdata | ascii | `JO` |
| 0x1400049F0 | .rdata | ascii | `jO` |
| 0x1400049F4 | .rdata | ascii | `\`A` |
| 0x140004A08 | .rdata | ascii | `x@` |
| 0x140004A1C | .rdata | ascii | `h@` |
| 0x140004A20 | .rdata | ascii | `8K` |
| 0x140004A54 | .rdata | ascii | `$P` |
| 0x140004A78 | .rdata | ascii | `2L` |
| 0x140004A80 | .rdata | ascii | `HL` |
| 0x140004A88 | .rdata | ascii | `^L` |
| 0x140004A90 | .rdata | ascii | `xL` |
| 0x140004AD8 | .rdata | ascii | `tM` |
| 0x140004AE8 | .rdata | ascii | `~M` |
| 0x140004AF0 | .rdata | ascii | `HM` |
| 0x140004B28 | .rdata | ascii | `,M` |
| 0x140004B50 | .rdata | ascii | `FN` |
| 0x140004B58 | .rdata | ascii | `NN` |
| 0x140004B60 | .rdata | ascii | `,N` |
| 0x140004B70 | .rdata | ascii | `dN` |
| 0x140004B78 | .rdata | ascii | `rN` |
| 0x140004BA0 | .rdata | ascii | `8N` |
| 0x140004BA8 | .rdata | ascii | `>O` |
| 0x140004BC0 | .rdata | ascii | `0O` |
| 0x140004BD0 | .rdata | ascii | `VN` |
| 0x140004BD8 | .rdata | ascii | `6M` |
| 0x140004BE8 | .rdata | ascii | `ZM` |
| 0x140004BF8 | .rdata | ascii | `RM` |
| 0x140004C1A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004C34 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004C4A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004C60 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004C7A | .rdata | ascii | `InitializeSListHead` |
| 0x140004C90 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004CAE | .rdata | ascii | `GetModuleHandleW` |
| 0x140004CC0 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004CD0 | .rdata | ascii | `__C_specific_handler` |
| 0x140004CE8 | .rdata | ascii | `__current_exception` |
| 0x140004CFE | .rdata | ascii | `__current_exception_context` |
| 0x140004D1A | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004D2E | .rdata | ascii | `llround` |
| 0x140004D38 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004D4A | .rdata | ascii | `realloc` |
| 0x140004D54 | .rdata | ascii | `puts` |
| 0x140004D5C | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140004D72 | .rdata | utf16 | `fa` |
| 0x140004D76 | .rdata | ascii | `strtol` |
| 0x140004D80 | .rdata | ascii | `free` |
| 0x140004D88 | .rdata | ascii | `fread` |
| 0x140004D90 | .rdata | ascii | `malloc` |
| 0x140004D9A | .rdata | ascii | `_seh_filter_exe` |
| 0x140004DA8 | .rdata | utf16 | `eB` |
| 0x140004DAC | .rdata | ascii | `_set_app_type` |
| 0x140004DBC | .rdata | ascii | `__setusermatherr` |
| 0x140004DD0 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004DEA | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004E0C | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004E2A | .rdata | utf16 | `t6` |
| 0x140004E2E | .rdata | ascii | `_initterm` |
| 0x140004E36 | .rdata | utf16 | `m7` |
| 0x140004E3A | .rdata | ascii | `_initterm_e` |
| 0x140004E44 | .rdata | utf16 | `eU` |
| 0x140004E48 | .rdata | ascii | `exit` |
| 0x140004E50 | .rdata | ascii | `_exit` |
| 0x140004E54 | .rdata | utf16 | `tT` |
| 0x140004E58 | .rdata | ascii | `_set_fmode` |
| 0x140004E66 | .rdata | ascii | `__p___argc` |
| 0x140004E74 | .rdata | ascii | `__p___argv` |
| 0x140004E82 | .rdata | ascii | `_cexit` |
| 0x140004E8C | .rdata | ascii | `_c_exit` |
| 0x140004E92 | .rdata | utf16 | `t=` |
| 0x140004E96 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004EC4 | .rdata | ascii | `_configthreadlocale` |
| 0x140004EDA | .rdata | ascii | `_set_new_mode` |
| 0x140004EEA | .rdata | ascii | `__p__commode` |
| 0x140004EFA | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004F16 | .rdata | ascii | `_register_onexit_function` |
| 0x140004F32 | .rdata | ascii | `_crt_atexit` |
| 0x140004F3C | .rdata | utf16 | `tg` |
| 0x140004F40 | .rdata | ascii | `terminate` |
| 0x140004F4A | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004F6A | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004F8A | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004FAA | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140004FCC | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004FEE | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140005012 | .rdata | ascii | `memcpy` |
| 0x14000501C | .rdata | ascii | `strlen` |
| 0x140005024 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140006081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  184c0000 00000000 324c0000 00000000
140004010  484c0000 00000000 5e4c0000 00000000
140004020  784c0000 00000000 8e4c0000 00000000
140004030  ac4c0000 00000000 00000000 00000000
140004040  ce4c0000 00000000 e64c0000 00000000
140004050  fc4c0000 00000000 10500000 00000000
140004060  00000000 00000000 744d0000 00000000
140004070  00000000 00000000 7e4d0000 00000000
140004080  484d0000 00000000 8e4d0000 00000000
140004090  d84e0000 00000000 00000000 00000000
1400040A0  c24e0000 00000000 00000000 00000000
1400040B0  ba4d0000 00000000 2c4d0000 00000000
1400040C0  00000000 00000000 0a4e0000 00000000
1400040D0  ce4d0000 00000000 984d0000 00000000
1400040E0  464e0000 00000000 4e4e0000 00000000
1400040F0  2c4e0000 00000000 e84d0000 00000000
140004100  644e0000 00000000 724e0000 00000000
140004110  804e0000 00000000 8a4e0000 00000000
140004120  944e0000 00000000 aa4d0000 00000000
140004130  384e0000 00000000 3e4f0000 00000000
140004140  f84e0000 00000000 144f0000 00000000
140004150  304f0000 00000000 00000000 00000000
140004160  564e0000 00000000 364d0000 00000000
140004170  864d0000 00000000 5a4d0000 00000000
140004180  e84e0000 00000000 524d0000 00000000
140004190  00000000 00000000 1a500000 00000000
1400041A0  00000000 00000000 74220040 01000000
1400041B0  74220040 01000000 b0350040 01000000
1400041C0  d0350040 01000000 d0350040 01000000
1400041D0  00000000 00000000 90350040 01000000
1400041E0  00000000 00000000 b01d0040 01000000
1400041F0  00000000 00000000 00000000 00000000
140004200  e81c0040 01000000 a01d0040 01000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  00000000 00000000 00000000 00000000
140004240  ffffffff ffffffff ffffffff ffffffff
140004250  45525220 75736167 65000000 00000000
140004260  45525220 6d656d00 66697200 00000000
140004270  45525220 696e7075 74000000 25640a00
140004280  69697200 66667400 25642025 640a0000
140004290  00000000 0000e040 182d4454 fb2119c0
1400042A0  ffffffff ffffff7f 00000000 00000000
1400042B0  00000000 0000f03f 00000000 00000000
1400042C0  00000000 0000e03f 00000000 00000000
1400042D0  00000000 0000403e 00000000 00000000
1400042E0  182d4454 fb21f93f 00000000 00000000
1400042F0  40010000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00000000 00000000
140004330  00000000 00000000 00000000 00000000
140004340  00000000 00000000 40600040 01000000
140004350  00000000 00000000 00000000 00000000
140004360  a8410040 01000000 b8410040 01000000
140004370  00000000 00000000 00000000 00000000
140004380  00010000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  00000000 00000000 00000000 00000000
1400043E0  00000000 00000000 00000000 00000000
1400043F0  80440040 01000000 00000000 00000000
140004400  00000000 00000000 b0410040 01000000
140004410  c0410040 01000000 c8410040 01000000
140004420  d0410040 01000000 d8410040 01000000
140004430  00000000 00000000 00000000 00000000
140004440  00000000 00000000 00000000 00000000
140004450  00000000 00000000 00000000 00000000
140004460  00000000 00000000 00000000 00000000
140004470  00000000 00000000 00000000 00000000
140004480  18000000 03800380 98440000 20000000
140004490  b8440000 10000000 691f0000 7f1f0000
1400044A0  0f210000 59250000 68250000 ca250000
1400044B0  1a260000 6f260000 00100000 b0160000
1400044C0  d6350000 36000000 00000000 00000000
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
140004580  00000000 00000000 00000000 00000000
140004590  00000000 00000000 00000000 00000000
1400045A0  00000000 00000000 00000000 00000000
1400045B0  00000000 00000000 00000000 00000000
1400045C0  00000000 00000000 00000000 00000000
1400045D0  00000000 00000000 00000000 00000000
1400045E0  00000000 00000000 00000000 00000000
1400045F0  00000000 00000000 00000000 00000000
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
140004770  00000000 00000000 011b0400 1b521770
140004780  16601530 010a0400 0a340a00 0a720670
140004790  01110900 11820df0 0be009d0 07c00570
1400047A0  04600350 02300000 01110400 11011502
1400047B0  04f00270 211f0600 1fd41102 17541402
1400047C0  08341902 30120000 68120000 a8470000
1400047D0  211a0600 1ae41002 12c41202 08641302
1400047E0  68120000 03130000 b4470000 21000000
1400047F0  68120000 03130000 b4470000 21000600
140004800  00e41002 00c41202 00641302 68120000
140004810  03130000 b4470000 212f0800 2f980401
140004820  21880501 10780601 08680701 58140000
140004830  f7170000 fc470000 21000000 58140000
140004840  f7170000 fc470000 21000c00 00e41002
140004850  00d41102 00c41202 00641302 00541402
140004860  00341902 30120000 68120000 a8470000
140004870  01060200 06320230 01040100 04420000
140004880  090f0600 0f640900 0f340800 0f520b70
140004890  b0260000 02000000 f51d0000 fa1e0000
1400048A0  d6350000 fa1e0000 2e1f0000 401f0000
1400048B0  d6350000 fa1e0000 01060200 06320250
1400048C0  09040100 04220000 b0260000 01000000
1400048D0  67200000 f1200000 f4350000 f1200000
1400048E0  01020100 02500000 010d0400 0d340a00
1400048F0  0d520650 010a0400 0a340600 0a320670
140004900  01140800 14640700 14540600 14340500
140004910  14121070 00000000 01000000 00000000
140004920  01000000 00000000 01040100 04120000
140004930  016e1800 6ed43000 66681500 5e781400
140004940  56881300 4d981200 40a81100 37b81000
140004950  2ec80f00 25d81700 1ce81600 13f80e00
140004960  07013300 00000000 01711800 71d43000
140004970  69681600 61781500 59881400 50981300
140004980  43a81200 3ab81100 31c81000 28d80f00
140004990  1fe81700 13f80e00 07013300 00000000
1400049A0  01040100 04420000 704a0000 00000000
1400049B0  00000000 c04c0000 00400000 b04a0000
1400049C0  00000000 00000000 1a4d0000 40400000
1400049D0  204b0000 00000000 00000000 4a4f0000
1400049E0  b0400000 d04b0000 00000000 00000000
1400049F0  6a4f0000 60410000 e84a0000 00000000
140004A00  00000000 8a4f0000 78400000 d84a0000
140004A10  00000000 00000000 aa4f0000 68400000
140004A20  384b0000 00000000 00000000 cc4f0000
140004A30  c8400000 104b0000 00000000 00000000
140004A40  ee4f0000 a0400000 084c0000 00000000
140004A50  00000000 24500000 98410000 00000000
140004A60  00000000 00000000 00000000 00000000
140004A70  184c0000 00000000 324c0000 00000000
140004A80  484c0000 00000000 5e4c0000 00000000
140004A90  784c0000 00000000 8e4c0000 00000000
140004AA0  ac4c0000 00000000 00000000 00000000
140004AB0  ce4c0000 00000000 e64c0000 00000000
140004AC0  fc4c0000 00000000 10500000 00000000
140004AD0  00000000 00000000 744d0000 00000000
140004AE0  00000000 00000000 7e4d0000 00000000
140004AF0  484d0000 00000000 8e4d0000 00000000
140004B00  d84e0000 00000000 00000000 00000000
140004B10  c24e0000 00000000 00000000 00000000
140004B20  ba4d0000 00000000 2c4d0000 00000000
140004B30  00000000 00000000 0a4e0000 00000000
140004B40  ce4d0000 00000000 984d0000 00000000
140004B50  464e0000 00000000 4e4e0000 00000000
140004B60  2c4e0000 00000000 e84d0000 00000000
140004B70  644e0000 00000000 724e0000 00000000
140004B80  804e0000 00000000 8a4e0000 00000000
140004B90  944e0000 00000000 aa4d0000 00000000
140004BA0  384e0000 00000000 3e4f0000 00000000
140004BB0  f84e0000 00000000 144f0000 00000000
140004BC0  304f0000 00000000 00000000 00000000
140004BD0  564e0000 00000000 364d0000 00000000
140004BE0  864d0000 00000000 5a4d0000 00000000
140004BF0  e84e0000 00000000 524d0000 00000000
140004C00  00000000 00000000 1a500000 00000000
140004C10  00000000 00000000 80045175 65727950
140004C20  6572666f 726d616e 6365436f 756e7465
140004C30  72004102 47657443 75727265 6e745072
140004C40  6f636573 73496400 45024765 74437572
140004C50  72656e74 54687265 61644964 00001903
140004C60  47657453 79737465 6d54696d 65417346
140004C70  696c6554 696d6500 9903496e 69746961
140004C80  6c697a65 534c6973 74486561 6400b705
140004C90  53657455 6e68616e 646c6564 45786365
140004CA0  7074696f 6e46696c 74657200 a4024765
140004CB0  744d6f64 756c6548 616e646c 65570000
140004CC0  4b45524e 454c3332 2e646c6c 00000800
140004CD0  5f5f435f 73706563 69666963 5f68616e
140004CE0  646c6572 00001b00 5f5f6375 7272656e
140004CF0  745f6578 63657074 696f6e00 1c005f5f
140004D00  63757272 656e745f 65786365 7074696f
140004D10  6e5f636f 6e746578 74005643 52554e54
140004D20  494d4531 34302e64 6c6c0000 d7006c6c
140004D30  726f756e 64000000 5f5f6163 72745f69
140004D40  6f625f66 756e6300 1a007265 616c6c6f
140004D50  63009300 70757473 00000300 5f5f7374
140004D60  64696f5f 636f6d6d 6f6e5f76 66707269
140004D70  6e746600 61007374 72746f6c 00001800
140004D80  66726565 00008300 66726561 64001900
140004D90  6d616c6c 6f630000 40005f73 65685f66
140004DA0  696c7465 725f6578 65004200 5f736574
140004DB0  5f617070 5f747970 65000900 5f5f7365
140004DC0  74757365 726d6174 68657272 00001800
140004DD0  5f636f6e 66696775 72655f6e 6172726f
140004DE0  775f6172 67760000 33005f69 6e697469
140004DF0  616c697a 655f6e61 72726f77 5f656e76
140004E00  69726f6e 6d656e74 00002800 5f676574
140004E10  5f696e69 7469616c 5f6e6172 726f775f
140004E20  656e7669 726f6e6d 656e7400 36005f69
140004E30  6e697474 65726d00 37005f69 6e697474
140004E40  65726d5f 65005500 65786974 00002300
140004E50  5f657869 74005400 5f736574 5f666d6f
140004E60  64650000 04005f5f 705f5f5f 61726763
140004E70  00000500 5f5f705f 5f5f6172 67760000
140004E80  16005f63 65786974 00001500 5f635f65
140004E90  78697400 3d005f72 65676973 7465725f
140004EA0  74687265 61645f6c 6f63616c 5f657865
140004EB0  5f617465 7869745f 63616c6c 6261636b
140004EC0  00000800 5f636f6e 66696774 68726561
140004ED0  646c6f63 616c6500 16005f73 65745f6e
140004EE0  65775f6d 6f646500 01005f5f 705f5f63
140004EF0  6f6d6d6f 64650000 34005f69 6e697469
140004F00  616c697a 655f6f6e 65786974 5f746162
140004F10  6c650000 3c005f72 65676973 7465725f
140004F20  6f6e6578 69745f66 756e6374 696f6e00
140004F30  1e005f63 72745f61 74657869 74006700
140004F40  7465726d 696e6174 65006170 692d6d73
140004F50  2d77696e 2d637274 2d6d6174 682d6c31
140004F60  2d312d30 2e646c6c 00006170 692d6d73
140004F70  2d77696e 2d637274 2d737464 696f2d6c
140004F80  312d312d 302e646c 6c006170 692d6d73
140004F90  2d77696e 2d637274 2d686561 702d6c31
140004FA0  2d312d30 2e646c6c 00006170 692d6d73
140004FB0  2d77696e 2d637274 2d636f6e 76657274
140004FC0  2d6c312d 312d302e 646c6c00 6170692d
140004FD0  6d732d77 696e2d63 72742d72 756e7469
140004FE0  6d652d6c 312d312d 302e646c 6c006170
140004FF0  692d6d73 2d77696e 2d637274 2d6c6f63
140005000  616c652d 6c312d31 2d302e64 6c6c0000
140005010  3c006d65 6d637079 00008b00 7374726c
140005020  656e0000 6170692d 6d732d77 696e2d63
140005030  72742d73 7472696e 672d6c31 2d312d30
140005040  2e64 6c6c0000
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
1400060A0  75980000 00000000 00000000 00000000
1400060B0  00000000 00000000 00000000 00000000
1400060C0  00000000 00000000 00000000 00000000
1400060D0  00000000 00000000 00000000 00000000
1400060E0  00000000 00000000 00000000 00000000
1400060F0  00000000 00000000 00000000 00000000
140006100  00000000 00000000 00000000 00000000
140006110  00000000 00000000 00000000 00000000
140006120  00000000 00000000 00000000 00000000
140006130  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004360 -> 1400041A8 "t\""  b8410040 01000000
140004408 -> 1400041B0 "t\""  c0410040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000146D  movzx ecx,r15w
140001471  jmp 000000014000147B
140001473  cmp rcx,r11
140001476  cmovl cx,r11w
14000147B  mov word ptr [r14+r9*2],cx
140001480  inc r9
140001483  cmp r9,rbp
140001486  jb 00000001400013F0
14000148C  xor edi,edi
14000148E  test ebp,ebp
140001490  jle 00000001400014A9
140001492  movsx edx,word ptr [r14+rdi*2]
140001497  lea rcx,[000000014000427Ch]
14000149E  call 0000000140001010

140001686  movzx r10d,dx
14000168A  mov rdx,qword ptr [rsp+00000000000010D0h]
140001692  movzx r9d,bx
140001696  cmp r8,r12
140001699  jb 0000000140001600
14000169F  mov r13,qword ptr [rsp+30h]
1400016A4  mov r14d,r12d
1400016A7  xor ebx,ebx
1400016A9  test r14d,r14d
1400016AC  jle 00000001400016C7
1400016AE  nop
1400016B0  movsx edx,word ptr [rdi+rbx*2]
1400016B4  lea rcx,[000000014000427Ch]
1400016BB  call 0000000140001010

140001BB4  mov dword ptr [rsp+00000000000010D8h],ecx
140001BBB  cmp ecx,r12d
140001BBE  jle 0000000140001A32
140001BC4  mov r13,qword ptr [rsp+30h]
140001BC9  xor ebx,ebx
140001BCB  jmp 0000000140001BE0
140001BCD  xor ebx,ebx
140001BCF  test r12d,r12d
140001BD2  jle 0000000140001BFD
140001BD4  nop dword ptr [rax]
140001BD8  nop dword ptr [rax+rax+0000000000000000h]
140001BE0  movsxd rdx,ebx
140001BE3  lea rcx,[0000000140004288h]
140001BEA  mov r8d,dword ptr [rdi+rdx*4]
140001BEE  mov edx,dword ptr [rsi+rdx*4]
140001BF1  call 0000000140001010
~~~

---

## CLI contract

# p08_dsp — CLI contract

    p08_dsp fir <t0> [t1 ... t7]
    p08_dsp iir <a1> <a2> <b0> <b1> <b2>
    p08_dsp fft <N>

Coefficients and samples are signed decimal integers. Read whitespace-separated
samples from stdin. `fir` and `iir` print one integer per line. `fft` reads N
samples and prints N lines of the form `<re> <im>`.

Exit 0 on success, 2 for `ERR usage` or `ERR input` and 3 for `ERR mem`.
Errors go to stdout.

Example: `p08_dsp fft 2` with stdin `1000 -1000` prints these two lines.

    0 0
    1000 0

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p08_dsp
 * variant: B3
 * binary_sha256: d63a454e44b7c2cf9e641e1136f13f393cb955ccd598ace5593aa777e42dc164
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140006138;
}

// ---- 0x140001010 FUN_140001010 (size=85) ----

void FUN_140001010(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001000();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001070 FUN_140001070 (size=144) ----

undefined8 FUN_140001070(void *param_1,size_t param_2,undefined2 *param_3)

{
  long lVar1;
  char *local_res10 [3];
  char local_28 [32];
  
  local_res10[0] = (char *)0x0;
  if (param_2 - 1 < 0x17) {
    memcpy(local_28,param_1,param_2);
    local_28[param_2] = '\0';
    lVar1 = strtol(local_28,local_res10,10);
    if (((local_res10[0] != local_28) && (*local_res10[0] == '\0')) && (lVar1 + 0x8000U < 0x10000))
    {
      *param_3 = (short)lVar1;
      return 1;
    }
  }
  return 0;
}

// ---- 0x140001100 FUN_140001100 (size=289) ----

int FUN_140001100(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  char cVar1;
  long lVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  size_t _Size;
  int iVar6;
  char *local_res10 [3];
  char local_68 [40];
  
  uVar4 = 0;
  iVar6 = 0;
  if (param_2 != 0) {
    do {
      cVar1 = *(char *)(param_1 + uVar4);
      if (((cVar1 == ' ') || ((byte)(cVar1 - 9U) < 2)) || (uVar5 = uVar4, cVar1 == '\r')) {
        uVar5 = uVar4 + 1;
      }
      else {
        do {
          if ((*(byte *)(param_1 + uVar5) < 0x21) &&
             ((0x100002600U >> ((longlong)(char)*(byte *)(param_1 + uVar5) & 0x3fU) & 1) != 0))
          break;
          uVar5 = uVar5 + 1;
        } while (uVar5 < param_2);
        if (param_4 <= iVar6) {
          return -2;
        }
        local_res10[0] = (char *)0x0;
        _Size = uVar5 - uVar4;
        if (0x16 < _Size - 1) {
          return -1;
        }
        memcpy(local_68,(void *)(param_1 + uVar4),_Size);
        local_68[_Size] = '\0';
        lVar2 = strtol(local_68,local_res10,10);
        if (local_res10[0] == local_68) {
          return -1;
        }
        if (*local_res10[0] != '\0') {
          return -1;
        }
        if (0xffff < lVar2 + 0x8000U) {
          return -1;
        }
        lVar3 = (longlong)iVar6;
        iVar6 = iVar6 + 1;
        *(short *)(param_3 + lVar3 * 2) = (short)lVar2;
      }
      uVar4 = uVar5;
    } while (uVar5 < param_2);
  }
  return iVar6;
}

// ---- 0x140001230 FUN_140001230 (size=2741) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

undefined8 FUN_140001230(int param_1,longlong param_2)

{
  void *pvVar1;
  void *pvVar2;
  int *piVar3;
  undefined8 *puVar4;
  ushort uVar5;
  undefined4 uVar6;
  undefined1 auVar7 [12];
  undefined1 auVar8 [12];
  undefined1 auVar9 [12];
  undefined1 auVar10 [12];
  short sVar11;
  uint uVar12;
  void *_Memory;
  FILE *_File;
  size_t sVar13;
  undefined8 uVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  longlong lVar18;
  char *_Str;
  uint uVar19;
  int iVar20;
  int iVar21;
  size_t sVar22;
  longlong lVar23;
  ulonglong uVar24;
  short sVar25;
  size_t sVar26;
  ulonglong uVar27;
  int iVar28;
  int iVar29;
  ulonglong uVar30;
  longlong lVar31;
  short sVar32;
  uint uVar33;
  int iVar34;
  void *pvVar35;
  short sVar36;
  longlong lVar37;
  longlong lVar38;
  int iVar39;
  double extraout_XMM0_Qb;
  undefined1 auVar40 [16];
  undefined1 auVar43 [16];
  undefined1 auVar46 [16];
  undefined1 auVar49 [16];
  int local_res20;
  undefined8 local_1098;
  short local_1090;
  void *local_1088;
  void *local_1080;
  int aiStack_1078 [512];
  int aiStack_878 [528];
  undefined1 auVar41 [16];
  undefined1 auVar42 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 auVar50 [16];
  undefined1 auVar51 [16];
  undefined2 uVar52;
  
  if (param_1 < 2) {
    puts("ERR usage");
    return 2;
  }
  sVar22 = 0x1000;
  local_1088 = malloc(0x1000);
  if (local_1088 == (void *)0x0) {
LAB_140001441:
    puts("ERR mem");
    return 3;
  }
  sVar26 = 0;
  pvVar15 = local_1088;
  do {
    _Memory = pvVar15;
    pvVar16 = local_1088;
    if (sVar26 == sVar22) {
      sVar22 = sVar22 * 2;
      _Memory = realloc(pvVar15,sVar22);
      pvVar16 = _Memory;
      if (_Memory == (void *)0x0) {
        free(pvVar15);
        goto LAB_140001441;
      }
    }
    local_1088 = pvVar16;
    _File = (FILE *)__acrt_iob_func(0);
    sVar13 = fread((void *)(sVar26 + (longlong)_Memory),1,sVar22 - sVar26,_File);
    sVar26 = sVar26 + sVar13;
    pvVar15 = _Memory;
  } while (sVar13 != 0);
  if (_Memory == (void *)0x0) goto LAB_140001441;
  lVar23 = *(longlong *)(param_2 + 8);
  lVar31 = 0;
  do {
    lVar18 = lVar31 + 1;
    if (*(char *)(lVar23 + lVar31) != (&DAT_140004268)[lVar31]) {
      lVar31 = 0;
      goto LAB_140001510;
    }
    lVar31 = lVar18;
  } while (lVar18 != 4);
  iVar28 = param_1 + -2;
  if (param_1 - 3U < 8) {
    iVar39 = 0;
    if (0 < iVar28) {
      do {
        lVar23 = (longlong)iVar39;
        sVar22 = strlen(*(char **)(param_2 + 0x10 + lVar23 * 8));
        uVar14 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar23 * 8),sVar22,
                               (undefined2 *)((longlong)&local_1098 + lVar23 * 2));
        if ((int)uVar14 == 0) goto LAB_140001c45;
        iVar39 = iVar39 + 1;
      } while (iVar39 < iVar28);
    }
    pvVar15 = malloc(200000);
    pvVar16 = malloc(200000);
    if ((pvVar15 == (void *)0x0) || (pvVar16 == (void *)0x0)) {
      free(_Memory);
      free(pvVar15);
      goto LAB_140001cb6;
    }
    pvVar17 = pvVar15;
    iVar39 = FUN_140001100((longlong)_Memory,sVar26,(longlong)pvVar15,100000);
    if (-1 < iVar39) {
      pvVar35 = (void *)0x0;
      if (iVar39 != 0) {
        do {
          lVar23 = 0;
          pvVar1 = (void *)0x0;
          if (0 < iVar28) {
            do {
              pvVar17 = pvVar1;
              if (pvVar17 <= pvVar35) {
                lVar23 = lVar23 + (longlong)
                                  *(short *)((longlong)pvVar15 +
                                            ((longlong)pvVar35 - (longlong)pvVar17) * 2) *
                                  (longlong)
                                  *(short *)((longlong)&local_1098 + (longlong)pvVar17 * 2);
              }
              uVar19 = (int)pvVar17 + 1;
              pvVar1 = (void *)(ulonglong)uVar19;
            } while ((int)uVar19 < iVar28);
          }
          lVar23 = lVar23 + 0x4000;
          if (lVar23 < 0) {
            lVar23 = -(0x7fff - lVar23 >> 0xf);
          }
          else {
            lVar23 = lVar23 >> 0xf;
          }
          if (lVar23 < 0x8000) {
            if (lVar23 < -0x8000) {
              lVar23 = 0x8000;
            }
          }
          else {
            lVar23 = 0x7fff;
          }
          *(short *)((longlong)pvVar16 + (longlong)pvVar35 * 2) = (short)lVar23;
          pvVar35 = (void *)((longlong)pvVar35 + 1);
        } while (pvVar35 < (void *)(longlong)iVar39);
      }
      uVar19 = 0;
      if (0 < iVar39) {
        do {
          FUN_140001010(&DAT_14000427c,
                        (ulonglong)(uint)(int)*(short *)((longlong)pvVar16 + (ulonglong)uVar19 * 2),
                        pvVar17,pvVar35);
          uVar19 = uVar19 + 1;
        } while ((int)uVar19 < iVar39);
      }
      free(_Memory);
      free(pvVar15);
      free(pvVar16);
      return 0;
    }
    free(_Memory);
    free(pvVar15);
    _Memory = pvVar16;
    goto LAB_140001c45;
  }
  goto LAB_140001cd0;
  while (lVar31 = lVar18, lVar18 != 4) {
LAB_140001510:
    lVar18 = lVar31 + 1;
    if (*(char *)(lVar23 + lVar31) != (&DAT_140004280)[lVar31]) {
      lVar31 = 0;
      goto LAB_1400016f0;
    }
  }
  if (param_1 == 7) {
    iVar28 = 0;
    do {
      lVar23 = (longlong)iVar28;
      sVar22 = strlen(*(char **)(param_2 + 0x10 + lVar23 * 8));
      uVar14 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar23 * 8),sVar22,
                             (undefined2 *)((longlong)&local_1098 + lVar23 * 2));
      if ((int)uVar14 == 0) goto LAB_140001c45;
      iVar28 = iVar28 + 1;
    } while (iVar28 < 5);
    pvVar17 = malloc(200000);
    pvVar16 = malloc(200000);
    if ((pvVar17 == (void *)0x0) || (pvVar16 == (void *)0x0)) {
LAB_140001ca4:
      free(_Memory);
      free(pvVar17);
LAB_140001cb6:
      free(pvVar16);
      puts("ERR mem");
      return 3;
    }
    iVar28 = FUN_140001100((longlong)_Memory,sVar26,(longlong)pvVar17,100000);
    if (-1 < iVar28) {
      uVar27 = 0;
      sVar32 = 0;
      uVar30 = 0;
      if (iVar28 != 0) {
        sVar11 = 0;
        sVar25 = 0;
        do {
          sVar36 = sVar11;
          uVar5 = *(ushort *)((longlong)pvVar17 + uVar30 * 2);
          lVar23 = (longlong)sVar32;
          sVar32 = (short)uVar27;
          lVar23 = (longlong)local_1098._6_2_ * (longlong)sVar32 + 0x4000 +
                   ((lVar23 * local_1090 - (longlong)sVar36 * (longlong)(short)local_1098) -
                   (longlong)sVar25 * (longlong)local_1098._2_2_) +
                   (longlong)(short)uVar5 * (longlong)local_1098._4_2_;
          if (lVar23 < 0) {
            lVar23 = -(0x7fff - lVar23 >> 0xf);
          }
          else {
            lVar23 = lVar23 >> 0xf;
          }
          if (lVar23 < 0x8000) {
            if (lVar23 < -0x8000) {
              lVar23 = 0x8000;
            }
          }
          else {
            lVar23 = 0x7fff;
          }
          *(short *)((longlong)pvVar16 + uVar30 * 2) = (short)lVar23;
          uVar30 = uVar30 + 1;
          uVar27 = (ulonglong)uVar5;
          _Memory = local_1088;
          sVar11 = (short)lVar23;
          sVar25 = sVar36;
        } while (uVar30 < (ulonglong)(longlong)iVar28);
      }
      uVar24 = 0;
      if (0 < iVar28) {
        do {
          FUN_140001010(&DAT_14000427c,
                        (ulonglong)(uint)(int)*(short *)((longlong)pvVar16 + uVar24 * 2),uVar30,
                        uVar27);
          uVar19 = (int)uVar24 + 1;
          uVar24 = (ulonglong)uVar19;
        } while ((int)uVar19 < iVar28);
      }
      goto LAB_140001c0b;
    }
LAB_140001c33:
    free(_Memory);
    free(pvVar17);
    _Memory = pvVar16;
LAB_140001c45:
    free(_Memory);
    _Str = "ERR input";
    goto LAB_140001c52;
  }
  goto LAB_140001cd0;
  while (lVar31 = lVar18, lVar18 != 4) {
LAB_1400016f0:
    lVar18 = lVar31 + 1;
    if (*(char *)(lVar23 + lVar31) != (&DAT_140004284)[lVar31]) goto LAB_140001cd0;
  }
  local_1098 = (char *)0x0;
  if (param_1 == 3) {
    uVar19 = strtol(*(char **)(param_2 + 0x10),(char **)&local_1098,10);
    uVar30 = (ulonglong)(int)uVar19;
    if ((((local_1098 != *(char **)(param_2 + 0x10)) && (*local_1098 == '\0')) &&
        (uVar19 - 2 < 0x3ff)) && ((uVar19 & uVar19 - 1) == 0)) {
      local_1080 = malloc(uVar30 * 2);
      pvVar17 = malloc(uVar30 * 4);
      pvVar16 = malloc(uVar30 * 4);
      pvVar15 = local_1080;
      if (((local_1080 == (void *)0x0) || (pvVar17 == (void *)0x0)) || (pvVar16 == (void *)0x0)) {
        free(_Memory);
        _Memory = pvVar15;
        goto LAB_140001ca4;
      }
      uVar12 = FUN_140001100((longlong)_Memory,sVar26,(longlong)local_1080,uVar19);
      if (((int)uVar12 < 0) || (uVar12 != uVar19)) {
        free(_Memory);
        _Memory = pvVar15;
        goto LAB_140001c33;
      }
      uVar27 = 0;
      if (0 < (int)uVar19 / 2) {
        do {
          FUN_1400027d0((ulonglong)
                        (((double)(int)uVar27 * -6.283185307179586) / (double)(int)uVar19));
          iVar28 = llround(extraout_XMM0_Qb * 32768.0);
          aiStack_878[uVar27] = iVar28;
          iVar28 = llround();
          aiStack_1078[uVar27] = iVar28;
          uVar12 = (int)uVar27 + 1;
          uVar27 = (ulonglong)uVar12;
        } while ((int)uVar12 < (int)uVar19 / 2);
      }
      if ((int)uVar19 < 1) {
LAB_1400019c0:
        uVar27 = 0;
        if (0 < (int)uVar19) goto LAB_1400019cb;
      }
      else {
        iVar20 = 0;
        iVar39 = 0;
        iVar28 = iVar20;
        if (0xf < uVar19) {
          lVar23 = (longlong)(int)(uVar19 - 1);
          pvVar35 = (void *)((longlong)pvVar15 + lVar23 * 2);
          pvVar1 = (void *)((longlong)pvVar16 + lVar23 * 4);
          iVar28 = iVar39;
          if (((pvVar35 < pvVar16) || (pvVar1 < pvVar15)) &&
             (((pvVar2 = (void *)((longlong)pvVar17 + lVar23 * 4), pvVar2 < pvVar16 ||
               (pvVar1 < pvVar17)) && ((pvVar35 < pvVar17 || (pvVar2 < pvVar15)))))) {
            uVar12 = uVar19 & 0x8000000f;
            if ((int)uVar12 < 0) {
              uVar12 = (uVar12 - 1 | 0xfffffff0) + 1;
            }
            do {
              lVar23 = (longlong)iVar20;
              iVar20 = iVar20 + 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar42._8_4_ = 0;
              auVar42._0_8_ = uVar27;
              auVar42._12_2_ = uVar52;
              auVar42._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar41._12_4_ = auVar42._12_4_;
              auVar41._8_2_ = 0;
              auVar41._0_8_ = uVar27;
              auVar41._10_2_ = uVar52;
              auVar40._10_6_ = auVar41._10_6_;
              auVar40._8_2_ = uVar52;
              auVar40._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar7._4_8_ = auVar40._8_8_;
              auVar7._2_2_ = uVar52;
              auVar7._0_2_ = uVar52;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar7._0_4_ >> 0x10;
              piVar3[2] = auVar40._8_4_ >> 0x10;
              piVar3[3] = auVar41._12_4_ >> 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2 + 8);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar45._8_4_ = 0;
              auVar45._0_8_ = uVar27;
              auVar45._12_2_ = uVar52;
              auVar45._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar44._12_4_ = auVar45._12_4_;
              auVar44._8_2_ = 0;
              auVar44._0_8_ = uVar27;
              auVar44._10_2_ = uVar52;
              auVar43._10_6_ = auVar44._10_6_;
              auVar43._8_2_ = uVar52;
              auVar43._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar8._4_8_ = auVar43._8_8_;
              auVar8._2_2_ = uVar52;
              auVar8._0_2_ = uVar52;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4 + 0x10);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar8._0_4_ >> 0x10;
              piVar3[2] = auVar43._8_4_ >> 0x10;
              piVar3[3] = auVar44._12_4_ >> 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2 + 0x10);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar48._8_4_ = 0;
              auVar48._0_8_ = uVar27;
              auVar48._12_2_ = uVar52;
              auVar48._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar47._12_4_ = auVar48._12_4_;
              auVar47._8_2_ = 0;
              auVar47._0_8_ = uVar27;
              auVar47._10_2_ = uVar52;
              auVar46._10_6_ = auVar47._10_6_;
              auVar46._8_2_ = uVar52;
              auVar46._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar9._4_8_ = auVar46._8_8_;
              auVar9._2_2_ = uVar52;
              auVar9._0_2_ = uVar52;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4 + 0x20);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar9._0_4_ >> 0x10;
              piVar3[2] = auVar46._8_4_ >> 0x10;
              piVar3[3] = auVar47._12_4_ >> 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2 + 0x18);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar51._8_4_ = 0;
              auVar51._0_8_ = uVar27;
              auVar51._12_2_ = uVar52;
              auVar51._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar50._12_4_ = auVar51._12_4_;
              auVar50._8_2_ = 0;
              auVar50._0_8_ = uVar27;
              auVar50._10_2_ = uVar52;
              auVar49._10_6_ = auVar50._10_6_;
              auVar49._8_2_ = uVar52;
              auVar49._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar10._4_8_ = auVar49._8_8_;
              auVar10._2_2_ = uVar52;
              auVar10._0_2_ = uVar52;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4 + 0x10);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4 + 0x20);
              *puVar4 = 0;
              puVar4[1] = 0;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4 + 0x30);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar10._0_4_ >> 0x10;
              piVar3[2] = auVar49._8_4_ >> 0x10;
              piVar3[3] = auVar50._12_4_ >> 0x10;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4 + 0x30);
              *puVar4 = 0;
              puVar4[1] = 0;
            } while (iVar20 < (int)(uVar19 - uVar12));
            iVar28 = iVar20;
            if ((int)uVar19 <= iVar20) goto LAB_1400019c0;
          }
        }
        do {
          lVar23 = (longlong)iVar28;
          iVar28 = iVar28 + 1;
          *(int *)((longlong)pvVar17 + lVar23 * 4) = (int)*(short *)((longlong)pvVar15 + lVar23 * 2)
          ;
          *(undefined4 *)((longlong)pvVar16 + lVar23 * 4) = 0;
        } while (iVar28 < (int)uVar19);
LAB_1400019cb:
        uVar27 = 0;
        iVar28 = 0;
        do {
          uVar33 = (uint)uVar27;
          uVar12 = uVar19;
          if (iVar28 < (int)uVar33) {
            lVar31 = (longlong)iVar28;
            lVar23 = (longlong)(int)uVar33;
            uVar6 = *(undefined4 *)((longlong)pvVar17 + lVar31 * 4);
            *(undefined4 *)((longlong)pvVar17 + lVar31 * 4) =
                 *(undefined4 *)((longlong)pvVar17 + lVar23 * 4);
            *(undefined4 *)((longlong)pvVar17 + lVar23 * 4) = uVar6;
            uVar6 = *(undefined4 *)((longlong)pvVar16 + lVar31 * 4);
            *(undefined4 *)((longlong)pvVar16 + lVar31 * 4) =
                 *(undefined4 *)((longlong)pvVar16 + lVar23 * 4);
            *(undefined4 *)((longlong)pvVar16 + lVar23 * 4) = uVar6;
          }
          while ((uVar12 = (int)uVar12 >> 1, uVar12 != 0 &&
                 (uVar33 = (uint)uVar27, (uVar33 & uVar12) != 0))) {
            uVar33 = uVar33 ^ uVar12;
            uVar27 = (ulonglong)uVar33;
          }
          uVar27 = (ulonglong)(uVar33 ^ uVar12);
          iVar28 = iVar28 + 1;
        } while (iVar28 < (int)uVar19);
      }
      local_res20 = 2;
      if ((int)uVar19 < 2) {
        iVar28 = 0;
        if (0 < (int)uVar19) goto LAB_140001be0;
      }
      else {
        do {
          iVar39 = local_res20 >> 1;
          iVar28 = 0;
          do {
            uVar27 = 0;
            if (0 < iVar39) {
              do {
                iVar34 = (int)uVar27;
                iVar20 = (int)((longlong)
                               ((ulonglong)(uint)((int)uVar30 >> 0x1f) << 0x20 | uVar30 & 0xffffffff
                               ) / (longlong)local_res20) * iVar34;
                lVar38 = (longlong)(iVar28 + iVar39 + iVar34);
                lVar31 = (longlong)*(int *)((longlong)pvVar16 + lVar38 * 4);
                lVar18 = (longlong)*(int *)((longlong)pvVar17 + lVar38 * 4);
                lVar23 = (aiStack_878[iVar20] * lVar18 - aiStack_1078[iVar20] * lVar31) + 0x4000;
                if (lVar23 < 0) {
                  iVar21 = -(int)(0x7fff - lVar23 >> 0xf);
                }
                else {
                  iVar21 = (int)(lVar23 >> 0xf);
                }
                lVar23 = aiStack_878[iVar20] * lVar31 + 0x4000 + aiStack_1078[iVar20] * lVar18;
                if (lVar23 < 0) {
                  iVar20 = -(int)(0x7fff - lVar23 >> 0xf);
                }
                else {
                  iVar20 = (int)(lVar23 >> 0xf);
                }
                lVar37 = (longlong)(iVar34 + iVar28);
                lVar18 = (longlong)*(int *)((longlong)pvVar17 + lVar37 * 4);
                lVar31 = (longlong)*(int *)((longlong)pvVar16 + lVar37 * 4);
                lVar23 = iVar21 + lVar18;
                if (lVar23 < 0) {
                  iVar29 = -(int)(1 - lVar23 >> 1);
                }
                else {
                  iVar29 = (int)(lVar23 >> 1);
                }
                *(int *)((longlong)pvVar17 + lVar37 * 4) = iVar29;
                lVar23 = iVar20 + lVar31;
                if (lVar23 < 0) {
                  iVar29 = -(int)(1 - lVar23 >> 1);
                }
                else {
                  iVar29 = (int)(lVar23 >> 1);
                }
                lVar18 = lVar18 - iVar21;
                *(int *)((longlong)pvVar16 + lVar37 * 4) = iVar29;
                if (lVar18 < 0) {
                  iVar21 = -(int)(1 - lVar18 >> 1);
                }
                else {
                  iVar21 = (int)(lVar18 >> 1);
                }
                lVar31 = lVar31 - iVar20;
                *(int *)((longlong)pvVar17 + lVar38 * 4) = iVar21;
                if (lVar31 < 0) {
                  iVar20 = -(int)(1 - lVar31 >> 1);
                }
                else {
                  iVar20 = (int)(lVar31 >> 1);
                }
                uVar27 = (ulonglong)(iVar34 + 1U);
                *(int *)((longlong)pvVar16 + lVar38 * 4) = iVar20;
              } while ((int)(iVar34 + 1U) < iVar39);
            }
            iVar28 = iVar28 + local_res20;
          } while (iVar28 < (int)uVar19);
          uVar30 = (ulonglong)uVar19;
          local_res20 = local_res20 * 2;
        } while (local_res20 <= (int)uVar19);
        iVar28 = 0;
        _Memory = local_1088;
LAB_140001be0:
        do {
          FUN_140001010("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar17 + (longlong)iVar28 * 4),
                        (ulonglong)*(uint *)((longlong)pvVar16 + (longlong)iVar28 * 4),uVar27);
          iVar28 = iVar28 + 1;
        } while (iVar28 < (int)uVar30);
      }
      free(_Memory);
      _Memory = local_1080;
LAB_140001c0b:
      free(_Memory);
      free(pvVar17);
      free(pvVar16);
      return 0;
    }
  }
LAB_140001cd0:
  free(_Memory);
  _Str = "ERR usage";
LAB_140001c52:
  puts(_Str);
  return 2;
}

// ---- 0x140001CE8 FUN_140001ce8 (size=182) ----

void FUN_140001ce8(void)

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
  uVar5 = FUN_140002258();
  _set_fmode((int)uVar5);
  uVar5 = FUN_14000224c();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002388();
    atexit(FUN_1400023c4);
    uVar7 = FUN_140002250();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002260();
      bVar2 = FUN_14000229c();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_14000224c);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_14000224c();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002270();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_14000224c();
      uVar5 = thunk_FUN_14000224c();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400022b8(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001DA0 FUN_140001da0 (size=16) ----

undefined8 FUN_140001da0(void)

{
  FUN_140002280();
  return 0;
}

// ---- 0x140001DB0 FUN_140001db0 (size=25) ----

void FUN_140001db0(void)

{
  ulonglong uVar1;
  
  FUN_14000231c();
  uVar1 = FUN_14000224c();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001DCC FUN_140001dcc (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001dcc(void)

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
  uVar5 = FUN_140001f98(1);
  if ((char)uVar5 == '\0') {
    FUN_1400022b8(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400060b0 != 1) {
      if (DAT_1400060b0 == 0) {
        DAT_1400060b0 = 1;
        iVar4 = _initterm_e(&DAT_1400041f8,&DAT_140004210);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041e0,&DAT_1400041f0);
        DAT_1400060b0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_1400022a8();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002060((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_1400022b0();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002060((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140001230(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = FUN_1400022c8();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140001f38;
    }
  }
  FUN_1400022b8(7);
LAB_140001f38:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140001F48 entry (size=18) ----

void entry(void)

{
  FUN_14000219c();
  FUN_140001dcc();
  return;
}

// ---- 0x140001F5C __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001f8a:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400060b8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400060b8;
        pvVar1 = DAT_1400060b8;
      }
      DAT_1400060b8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001f8a;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001F98 FUN_140001f98 (size=58) ----

longlong FUN_140001f98(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400060c0 = 1;
  }
  FUN_140002400();
  cVar1 = FUN_140002270();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002270();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002270();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001FD4 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400060c1 == '\0') {
    if (1 < param_1) {
      FUN_1400022b8(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400060c8 = 0xffffffffffffffff;
      uRam00000001400060d0 = 0xffffffffffffffff;
      _DAT_1400060d8 = 0xffffffffffffffff;
      _DAT_1400060e0 = 0xffffffffffffffff;
      uRam00000001400060e8 = 0xffffffffffffffff;
      _DAT_1400060f0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400060c8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400060e0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400060c1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002060 FUN_140002060 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400020ed) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002060(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002e0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400020d6;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400020d6:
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

// ---- 0x1400020F8 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400060b8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x14000211C __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400060c0 == '\0') || (param_2 == '\0')) {
    FUN_140002270();
    FUN_140002270();
  }
  return 1;
}

// ---- 0x140002148 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400060c8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400060c8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002184 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x14000219C FUN_14000219c (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14000219c(void)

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

// ---- 0x14000224C FUN_14000224c (size=3) ----

undefined8 FUN_14000224c(void)

{
  return 0;
}

// ---- 0x140002250 FUN_140002250 (size=6) ----

undefined8 FUN_140002250(void)

{
  return 1;
}

// ---- 0x140002258 FUN_140002258 (size=6) ----

undefined8 FUN_140002258(void)

{
  return 0x4000;
}

// ---- 0x140002260 FUN_140002260 (size=14) ----

void FUN_140002260(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002267. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_140006100);
  return;
}

// ---- 0x140002270 FUN_140002270 (size=3) ----

undefined1 FUN_140002270(void)

{
  return 1;
}

// ---- 0x140002274 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002278 FUN_140002278 (size=8) ----

undefined * FUN_140002278(void)

{
  return &DAT_140006110;
}

// ---- 0x140002280 FUN_140002280 (size=27) ----

void FUN_140002280(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002278();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x14000229C FUN_14000229c (size=12) ----

bool FUN_14000229c(void)

{
  return DAT_140006004 == 0;
}

// ---- 0x1400022A8 FUN_1400022a8 (size=8) ----

undefined * FUN_1400022a8(void)

{
  return &DAT_140006130;
}

// ---- 0x1400022B0 FUN_1400022b0 (size=8) ----

undefined * FUN_1400022b0(void)

{
  return &DAT_140006128;
}

// ---- 0x1400022B8 FUN_1400022b8 (size=5) ----

void FUN_1400022b8(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400022C8 FUN_1400022c8 (size=82) ----

bool FUN_1400022c8(void)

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

// ---- 0x14000231C FUN_14000231c (size=14) ----

void FUN_14000231c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002323. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_14000232c);
  return;
}

// ---- 0x14000232C FUN_14000232c (size=90) ----

undefined8 FUN_14000232c(undefined8 *param_1)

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

// ---- 0x140002388 FUN_140002388 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002388(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004760; puVar1 < &DAT_140004760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400023C4 FUN_1400023c4 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400023c4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004770; puVar1 < &DAT_140004770; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002400 FUN_140002400 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400024eb) */
/* WARNING: Removing unreachable block (ram,0x0001400024db) */
/* WARNING: Removing unreachable block (ram,0x0001400024b6) */
/* WARNING: Removing unreachable block (ram,0x00014000243a) */
/* WARNING: Removing unreachable block (ram,0x000140002418) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002400(void)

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
      DAT_14000611c = DAT_14000611c | 1;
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
      DAT_14000611c = DAT_14000611c | 2;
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
  DAT_140006008 = 1;
  DAT_14000600c = 2;
  uVar7 = DAT_140006020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    DAT_140006008 = 2;
    DAT_14000600c = 6;
    uVar7 = DAT_140006020 & 0xffffffffffffffee;
  }
  DAT_140006020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      DAT_140006008 = 3;
      uVar5 = DAT_14000600c | 8;
      uVar7 = DAT_140006020;
      if ((uVar11 & 0x20) != 0) {
        DAT_140006008 = 5;
        uVar5 = DAT_14000600c | 0x28;
        uVar7 = DAT_140006020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000600c = DAT_14000600c | 0x68;
          DAT_140006008 = 6;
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
        _DAT_140006120 = uVar8 & 0x400ff;
        DAT_140006020 = DAT_140006020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140006120) {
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

// ---- 0x14000269C __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140006090 != 0;
}

// ---- 0x140002760 __chkstk (size=78) ----

/* WARNING: This is an inlined function */
/* Library Function - Single Match
    __chkstk
   
   Libraries: Visual Studio 2005, Visual Studio 2008, Visual Studio 2010, Visual Studio 2012 */

void __chkstk(void)

{
  undefined1 *in_RAX;
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 local_res8 [32];
  
  puVar1 = local_res8 + -(longlong)in_RAX;
  if (local_res8 < in_RAX) {
    puVar1 = (undefined1 *)0x0;
  }
  if (puVar1 < StackLimit) {
    puVar2 = (undefined1 *)StackLimit;
    do {
      puVar2 = puVar2 + -0x1000;
      *puVar2 = 0;
    } while ((undefined1 *)((ulonglong)puVar1 & 0xfffffffffffff000) != puVar2);
  }
  return;
}

// ---- 0x1400027B0 FUN_1400027b0 (size=18) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400027b0(void)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  ushort uVar4;
  undefined1 auVar5 [12];
  undefined1 auVar6 [12];
  undefined4 in_EAX;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  double dVar12;
  ulonglong uVar13;
  undefined1 in_XMM0 [16];
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  longlong lVar19;
  undefined1 auVar16 [16];
  ulonglong uVar20;
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  undefined4 uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  ulonglong uVar26;
  undefined1 auVar27 [16];
  ulonglong uVar32;
  ulonglong uVar33;
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  undefined1 auVar31 [16];
  uint uVar34;
  uint uVar37;
  undefined1 auVar35 [16];
  double dVar38;
  undefined1 auVar36 [16];
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  double dVar41;
  double dVar42;
  double dVar44;
  double dVar45;
  undefined1 auVar43 [16];
  double dVar46;
  double dVar47;
  double dVar48;
  double dVar49;
  double dVar51;
  ulonglong uVar52;
  undefined1 auVar50 [16];
  double dVar53;
  ulonglong uVar55;
  ulonglong uVar56;
  ulonglong uVar57;
  undefined1 auVar58 [16];
  ulonglong uVar61;
  undefined1 auVar59 [16];
  undefined1 auVar60 [16];
  double dVar62;
  uint uVar68;
  ulonglong uVar63;
  double dVar64;
  undefined1 auVar65 [16];
  undefined1 auVar66 [16];
  uint uVar71;
  ulonglong uVar69;
  undefined1 auVar67 [16];
  double dVar70;
  ulonglong uVar72;
  ulonglong uVar74;
  undefined1 auVar73 [16];
  undefined1 auVar75 [16];
  ulonglong uVar76;
  ulonglong uVar78;
  undefined1 auVar77 [16];
  ulonglong uVar79;
  ulonglong uVar80;
  double adStack_140 [8];
  undefined1 aauStack_100 [14] [16];
  double dVar54;
  
  dVar12 = in_XMM0._0_8_;
  if (1 < DAT_140006008) {
    uVar9 = in_XMM0._8_4_;
    uVar11 = 0;
    uVar22 = in_XMM0._4_4_ & 0x7fffffff;
    uVar23 = in_XMM0._12_4_ & 0x7fffffff;
    auVar65._0_8_ = ABS(dVar12);
    auVar65._8_4_ = uVar9;
    auVar65._12_4_ = uVar23;
    dVar47 = ABS(dVar12) * 0.3183098861837907 + 6755399441055744.0;
    dVar51 = ABS(in_XMM0._8_8_) * 0.3183098861837907 + 6755399441055744.0;
    auVar75._8_4_ = SUB84(dVar51,0);
    auVar75._0_8_ = dVar47;
    auVar75._12_4_ = (int)((ulonglong)dVar51 >> 0x20);
    dVar41 = dVar47 - 6755399441055744.0;
    dVar44 = auVar75._8_8_ - 6755399441055744.0;
    uVar24 = in_XMM0._4_4_ & 0x80000000;
    uVar25 = in_XMM0._12_4_ & 0x80000000;
    dVar62 = (((auVar65._0_8_ - dVar41 * 3.141592502593994) - dVar41 * 1.5099578831723193e-07) -
             dVar41 * 1.078060505991553e-14) - dVar41 * 6.564007085747001e-22;
    dVar44 = (((auVar65._8_8_ - dVar44 * 3.141592502593994) - dVar44 * 1.5099578831723193e-07) -
             dVar44 * 1.078060505991553e-14) - dVar44 * 6.564007085747001e-22;
    auVar66._8_4_ = SUB84(dVar44,0);
    auVar58._8_4_ = auVar66._8_4_;
    auVar58._0_8_ = dVar62;
    uVar8 = (uint)((ulonglong)dVar44 >> 0x20);
    auVar58._12_4_ = uVar8;
    auVar29._0_8_ = ABS(dVar12);
    auVar29._8_4_ = uVar9;
    auVar29._12_4_ = uVar23;
    dVar41 = dVar62 * dVar62;
    dVar44 = auVar58._8_8_ * dVar44;
    auVar27._8_8_ = -(ulonglong)(16777216.0 < auVar29._8_8_);
    auVar27._0_8_ = -(ulonglong)(16777216.0 < auVar29._0_8_);
    auVar66._0_8_ =
         (double)CONCAT44((uint)((ulonglong)dVar62 >> 0x20) ^
                          (uint)((ulonglong)((longlong)dVar47 << 0x3f) >> 0x20),SUB84(dVar62,0));
    auVar66._12_4_ = uVar8 ^ (uint)((ulonglong)((longlong)dVar51 << 0x3f) >> 0x20);
    iVar7 = movmskpd(in_EAX,auVar27);
    dVar41 = auVar66._0_8_ +
             dVar41 * ((((((dVar41 * -7.373344533110665e-13 + 1.6048095404959637e-10) * dVar41 +
                          -2.505188027386288e-08) * dVar41 + 2.7557316600552628e-06) * dVar41 +
                        -0.00019841269825056256) * dVar41 + 0.008333333333285542) * dVar41 +
                      -0.16666666666666186) * auVar66._0_8_;
    dVar44 = auVar66._8_8_ +
             dVar44 * ((((((dVar44 * -7.373344533110665e-13 + 1.6048095404959637e-10) * dVar44 +
                          -2.505188027386288e-08) * dVar44 + 2.7557316600552628e-06) * dVar44 +
                        -0.00019841269825056256) * dVar44 + 0.008333333333285542) * dVar44 +
                      -0.16666666666666186) * auVar66._8_8_;
    aauStack_100[0]._0_4_ = SUB84(dVar41,0);
    aauStack_100[0]._4_4_ = (uint)((ulonglong)dVar41 >> 0x20) ^ uVar24;
    aauStack_100[0]._8_4_ = SUB84(dVar44,0);
    aauStack_100[0]._12_4_ = (uint)((ulonglong)dVar44 >> 0x20) ^ uVar25;
    if (iVar7 != 0) {
      auVar1._8_4_ = uVar9;
      auVar1._0_8_ = ABS(dVar12);
      auVar1._12_4_ = uVar23;
      uVar4 = SUB162(_DAT_140008200 & auVar1,0xe) >> 4;
      auVar14._0_8_ =
           (double)CONCAT44(uVar22 & DAT_140018680._4_4_,in_XMM0._0_4_ & (uint)DAT_140018680);
      auVar14._8_4_ = uVar9 & DAT_140018680._8_4_;
      auVar14._12_4_ = uVar23 & DAT_140018680._12_4_;
      uVar10 = (SUB164(_DAT_140008200 & auVar1,4) >> 0x14) * 0x18;
      auVar2._8_4_ = uVar9;
      auVar2._0_8_ = ABS(dVar12);
      auVar2._12_4_ = uVar23;
      uVar26 = SUB168(_DAT_140008210 & auVar2,0) + 0x10000000000000;
      uVar32 = SUB168(_DAT_140008210 & auVar2,8) + 0x10000000000000;
      auVar15._8_8_ = -(ulonglong)(auVar14._8_8_ == DAT_140018680._8_8_);
      auVar15._0_8_ = -(ulonglong)(auVar14._0_8_ == (double)DAT_140018680);
      uVar8 = ((uint)uVar4 + (uint)uVar4 * 2) * 8;
      uVar13 = *(ulonglong *)(&DAT_140008410 + uVar8);
      auVar5._4_8_ = DAT_140018680._8_8_;
      auVar5._0_4_ = (int)(*(ulonglong *)(&DAT_140008410 + uVar10) >> 0x20);
      uVar20 = auVar5._0_8_;
      auVar39._0_8_ = uVar20 << 0x20;
      auVar39._8_4_ = (int)uVar13;
      auVar39._12_4_ = (int)(uVar13 >> 0x20);
      uVar11 = movmskpd(0,auVar15);
      uVar52 = uVar26 & 0xffffffff;
      uVar33 = uVar32 & 0xffffffff;
      uVar68 = (uint)(*(ulonglong *)(&DAT_140008408 + uVar10) >> 0x20);
      uVar71 = (uint)(*(ulonglong *)(&DAT_140008408 + uVar8) >> 0x20);
      uVar63 = *(ulonglong *)(&DAT_140008408 + uVar10) & 0xffffffff;
      uVar69 = *(ulonglong *)(&DAT_140008408 + uVar8) & 0xffffffff;
      uVar55 = uVar52 * uVar63;
      uVar56 = uVar33 * uVar69;
      uVar34 = (uint)(uVar26 >> 0x20);
      uVar37 = (uint)(uVar32 >> 0x20);
      lVar19 = (uVar32 >> 0x20) * (auVar39._8_8_ >> 0x20) +
               ((auVar39._8_8_ >> 0x20) * uVar33 >> 0x20);
      uVar57 = uVar52 * uVar68;
      uVar61 = uVar33 * uVar71;
      uVar76 = *(ulonglong *)(&DAT_140008400 + uVar10) & 0xffffffff;
      uVar78 = *(ulonglong *)(&DAT_140008400 + uVar8) & 0xffffffff;
      uVar72 = ((*(ulonglong *)(&DAT_140008410 + uVar10) & 0xffffffff) * (ulonglong)uVar34 >> 0x20)
               + (uVar55 & 0xffffffff) +
                 (uVar26 >> 0x20) * (uVar20 & 0xffffffff) + ((uVar20 & 0xffffffff) * uVar52 >> 0x20)
      ;
      uVar74 = ((uVar13 & 0xffffffff) * (ulonglong)uVar37 >> 0x20) + (uVar56 & 0xffffffff) + lVar19;
      uVar79 = uVar52 * uVar76;
      uVar80 = uVar33 * uVar78;
      auVar6._4_8_ = lVar19;
      auVar6._0_4_ = (int)(uVar72 >> 0x20);
      auVar16._0_8_ = auVar6._0_8_ << 0x20;
      auVar16._8_4_ = (int)uVar74;
      auVar16._12_4_ = (int)(uVar74 >> 0x20);
      uVar13 = (auVar6._0_8_ & 0xffffffff) +
               (uVar57 & 0xffffffff) + uVar63 * uVar34 + (uVar55 >> 0x20);
      uVar20 = (auVar16._8_8_ >> 0x20) + (uVar61 & 0xffffffff) + uVar69 * uVar37 + (uVar56 >> 0x20);
      uVar26 = (uVar13 >> 0x20) +
               (uVar79 & 0xffffffff) + (ulonglong)uVar68 * (ulonglong)uVar34 + (uVar57 >> 0x20);
      uVar55 = (uVar20 >> 0x20) +
               (uVar80 & 0xffffffff) + (ulonglong)uVar71 * (ulonglong)uVar37 + (uVar61 >> 0x20);
      uVar26 = ((uVar26 >> 0x20) +
                (uVar52 * (*(ulonglong *)(&DAT_140008400 + uVar10) >> 0x20) & 0xffffffff) +
                uVar34 * uVar76 + (uVar79 >> 0x20) << 0x20) + (uVar26 & 0xffffffff);
      uVar52 = ((uVar55 >> 0x20) +
                (uVar33 * (*(ulonglong *)(&DAT_140008400 + uVar8) >> 0x20) & 0xffffffff) +
                (uVar32 >> 0x20) * uVar78 + (uVar80 >> 0x20) << 0x20) + (uVar55 & 0xffffffff);
      auVar77._8_4_ = uVar9;
      auVar77._0_8_ = ABS(dVar12);
      auVar77._12_4_ = uVar23;
      auVar77 = _DAT_140008240 & auVar77;
      auVar35._0_8_ = uVar26 >> 0xc;
      auVar35._8_8_ = uVar52 >> 0xc;
      auVar35 = auVar35 | _DAT_140008250 ^ auVar77;
      dVar62 = auVar35._0_8_;
      dVar42 = dVar62 + 13194139533312.0;
      dVar38 = auVar35._8_8_;
      dVar45 = dVar38 + 13194139533312.0;
      uVar13 = (uVar13 << 0x20) + (uVar72 & 0xffffffff);
      uVar20 = (uVar20 << 0x20) + (uVar74 & 0xffffffff);
      auVar73._8_4_ = SUB84(dVar45,0);
      auVar73._0_8_ = dVar42;
      auVar73._12_4_ = (int)((ulonglong)dVar45 >> 0x20);
      auVar28._0_8_ = (uVar26 & 0xfff) << 0x28;
      auVar28._8_8_ = (uVar52 & 0xfff) << 0x28;
      auVar17._0_8_ = uVar13 >> 0x18;
      auVar17._8_8_ = uVar20 >> 0x18;
      auVar75 = _DAT_140008280 ^ auVar77;
      auVar77 = auVar77 ^ _DAT_1400082a0;
      auVar40._0_8_ = (uVar13 & 0xffffff) << 0x1c;
      auVar40._8_8_ = (uVar20 & 0xffffff) << 0x1c;
      dVar62 = dVar62 - (dVar42 - 13194139533312.0);
      dVar38 = dVar38 - (auVar73._8_8_ - 13194139533312.0);
      auVar29 = auVar28 | auVar17 | auVar77;
      auVar18._8_4_ = SUB84(dVar38,0);
      auVar18._0_8_ = dVar62;
      auVar18._12_4_ = (int)((ulonglong)dVar38 >> 0x20);
      dVar47 = auVar29._0_8_ - auVar77._0_8_;
      dVar51 = auVar29._8_8_ - auVar77._8_8_;
      dVar41 = dVar62 + dVar47;
      dVar44 = auVar18._8_8_ + dVar51;
      auVar50._0_8_ = (double)((ulonglong)dVar41 & 0xfffffffff8000000);
      auVar50._8_4_ = SUB84(dVar44,0) & 0xf8000000;
      auVar50._12_4_ = (int)((ulonglong)dVar44 >> 0x20);
      dVar46 = auVar50._8_8_;
      dVar47 = (dVar41 - auVar50._0_8_) * 6.283185303211212 + auVar50._0_8_ * 3.968374318722162e-09
               + ((SUB168(auVar40 | auVar75,0) - auVar75._0_8_) + dVar47 + (dVar62 - dVar41)) *
                 6.283185307179586 + (dVar41 - auVar50._0_8_) * 3.968374318722162e-09;
      dVar51 = (dVar44 - dVar46) * 6.283185303211212 + dVar46 * 3.968374318722162e-09 +
               ((SUB168(auVar40 | auVar75,8) - auVar75._8_8_) + dVar51 + (dVar38 - dVar44)) *
               6.283185307179586 + (dVar44 - dVar46) * 3.968374318722162e-09;
      auVar59._8_4_ = SUB84(dVar51,0);
      auVar59._0_8_ = dVar47;
      auVar59._12_4_ = (int)((ulonglong)dVar51 >> 0x20);
      auVar30._0_8_ = ABS(dVar12);
      auVar30._8_4_ = uVar9;
      auVar30._12_4_ = uVar23;
      dVar41 = dVar47 + auVar50._0_8_ * 6.283185303211212;
      dVar44 = auVar59._8_8_ + dVar46 * 6.283185303211212;
      uVar20 = -(ulonglong)(9.5367431640625e-07 < auVar30._8_8_);
      lVar19 = -(ulonglong)(auVar30._8_8_ <= 9.5367431640625e-07);
      uVar8 = (SUB84(dVar42,0) & 0x1ff) << 5;
      auVar31._0_4_ = (uint)-(ulonglong)(auVar30._0_8_ <= 9.5367431640625e-07) & in_XMM0._0_4_;
      auVar31._4_4_ = (uint)(-(ulonglong)(auVar30._0_8_ <= 9.5367431640625e-07) >> 0x20) & uVar22;
      auVar31._8_4_ = (uint)lVar19 & uVar9;
      auVar31._12_4_ = (uint)((ulonglong)lVar19 >> 0x20) & uVar23;
      auVar60._0_8_ = -(ulonglong)(9.5367431640625e-07 < auVar30._0_8_) & (ulonglong)dVar41;
      uVar13 = uVar20 & (ulonglong)dVar44;
      auVar60._8_4_ = (undefined4)uVar13;
      auVar60._12_4_ = (undefined4)(uVar13 >> 0x20);
      lVar19 = (ulonglong)(SUB82(dVar45,0) & 0x1ff) * 0x20;
      dVar48 = SUB168(auVar31 | auVar60,0);
      dVar54 = SUB168(auVar31 | auVar60,8);
      dVar49 = dVar48 * *(double *)(&DAT_140014608 + uVar8);
      dVar53 = dVar54 * *(double *)(&DAT_140014608 + lVar19);
      dVar12 = *(double *)(&DAT_140014610 + uVar8);
      auVar36._0_8_ =
           (double)((ulonglong)(dVar47 + (auVar50._0_8_ * 6.283185303211212 - dVar41)) &
                   -(ulonglong)(9.5367431640625e-07 < auVar30._0_8_));
      uVar20 = (ulonglong)(dVar51 + (dVar46 * 6.283185303211212 - dVar44)) & uVar20;
      auVar36._8_4_ = (undefined4)uVar20;
      auVar36._12_4_ = (undefined4)(uVar20 >> 0x20);
      dVar41 = *(double *)(&DAT_140014610 + lVar19);
      auVar67._8_4_ = SUB84(dVar41,0);
      auVar67._0_8_ = dVar12;
      uVar21 = (undefined4)((ulonglong)dVar41 >> 0x20);
      auVar67._12_4_ = uVar21;
      auVar43._8_4_ = SUB84(dVar41,0);
      auVar43._0_8_ = dVar12;
      auVar43._12_4_ = uVar21;
      dVar64 = dVar12 + dVar49;
      dVar70 = auVar67._8_8_ + dVar53;
      dVar45 = dVar48 * dVar48;
      dVar46 = dVar54 * dVar54;
      dVar51 = dVar48 * *(double *)(&DAT_140014600 + uVar8);
      dVar62 = dVar54 * *(double *)(&DAT_140014600 + lVar19);
      dVar38 = *(double *)(&DAT_140014600 + uVar8) + *(double *)(&DAT_140014608 + uVar8);
      dVar42 = *(double *)(&DAT_140014600 + lVar19) + *(double *)(&DAT_140014608 + lVar19);
      dVar44 = dVar64 + dVar51;
      dVar47 = dVar70 + dVar62;
      dVar44 = dVar44 + dVar49 + (dVar12 - dVar64) + dVar51 + (dVar64 - dVar44) +
                        (dVar45 * 0.008333322932609515 + -0.1666666666665455) * dVar45 * dVar48 *
                        dVar38 + dVar45 * ((dVar45 * -0.0013888875887985619 + 0.041666666666651524)
                                           * dVar45 + -0.5) * dVar12 +
                        *(double *)(&DAT_140014618 + uVar8) +
                        auVar36._0_8_ * (dVar38 - dVar48 * dVar12);
      dVar47 = dVar47 + dVar53 + (auVar43._8_8_ - dVar70) + dVar62 + (dVar70 - dVar47) +
                        (dVar46 * 0.008333322932609515 + -0.1666666666665455) * dVar46 * dVar54 *
                        dVar42 + dVar46 * ((dVar46 * -0.0013888875887985619 + 0.041666666666651524)
                                           * dVar46 + -0.5) * dVar41 +
                        *(double *)(&DAT_140014618 + lVar19) +
                        auVar36._8_8_ * (dVar42 - dVar54 * dVar41);
      auVar3._4_4_ = (uint)((ulonglong)dVar44 >> 0x20) ^ uVar24;
      auVar3._0_4_ = SUB84(dVar44,0);
      auVar3._8_4_ = SUB84(dVar47,0);
      auVar3._12_4_ = (uint)((ulonglong)dVar47 >> 0x20) ^ uVar25;
      aauStack_100[0] = blendvpd(aauStack_100[0],auVar3,auVar27);
    }
    if ((uVar11 != 0) && (uVar11 != 0)) {
      uVar13 = 0;
      do {
        if ((uVar11 >> ((uint)uVar13 & 0x1f) & 1) != 0) {
          FUN_140003520(adStack_140 + uVar13,(double *)(aauStack_100[0] + uVar13 * 8));
        }
        uVar9 = (uint)uVar13 + 1;
        uVar13 = (ulonglong)uVar9;
      } while ((int)uVar9 < 2);
    }
    return;
  }
  FUN_140002820(dVar12);
  return;
}

// ---- 0x1400027D0 FUN_1400027d0 (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400027d0(ulonglong param_1)

{
  if (7.450580596923828e-09 <= (double)(param_1 & (ulonglong)DAT_1400042a0)) {
    FUN_1400027b0();
    return;
  }
  return;
}

// ---- 0x140002820 FUN_140002820 (size=1659) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002820(double param_1)

{
  undefined1 auVar1 [16];
  ushort uVar2;
  undefined1 auVar3 [12];
  undefined1 auVar4 [12];
  undefined1 auVar5 [12];
  undefined1 auVar6 [12];
  undefined4 in_EAX;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  undefined8 in_XMM0_Qb;
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auVar17 [16];
  longlong lVar22;
  undefined1 auVar18 [16];
  ulonglong uVar14;
  ulonglong uVar23;
  undefined1 auVar19 [16];
  undefined1 auVar20 [16];
  undefined4 uVar24;
  undefined1 auVar21 [16];
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  uint uVar30;
  ulonglong uVar31;
  ulonglong uVar36;
  ulonglong uVar37;
  undefined1 auVar32 [16];
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  uint uVar38;
  uint uVar41;
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar42 [16];
  undefined1 auVar43 [16];
  double dVar44;
  double dVar45;
  double dVar46;
  undefined1 auVar47 [16];
  double dVar49;
  double dVar50;
  undefined1 auVar48 [16];
  double dVar51;
  double dVar52;
  double dVar53;
  double dVar54;
  double dVar56;
  ulonglong uVar57;
  undefined1 auVar55 [16];
  double dVar58;
  ulonglong uVar60;
  ulonglong uVar61;
  double dVar62;
  ulonglong uVar63;
  undefined1 auVar64 [16];
  double dVar67;
  ulonglong uVar68;
  undefined1 auVar65 [16];
  undefined1 auVar66 [16];
  uint uVar72;
  ulonglong uVar69;
  double dVar70;
  uint uVar75;
  ulonglong uVar73;
  undefined1 auVar71 [16];
  double dVar74;
  ulonglong uVar76;
  ulonglong uVar78;
  undefined1 auVar77 [16];
  undefined1 auVar79 [16];
  ulonglong uVar80;
  ulonglong uVar82;
  undefined1 auVar81 [16];
  ulonglong uVar83;
  ulonglong uVar84;
  uint local_168;
  uint uStack_164;
  uint uStack_160;
  uint uStack_15c;
  undefined1 local_140 [4] [16];
  undefined1 local_100 [14] [16];
  uint uVar29;
  double dVar59;
  
  uVar11 = 0;
  auVar15._8_4_ = (uint)in_XMM0_Qb;
  local_140[0]._8_4_ = auVar15._8_4_;
  local_140[0]._0_8_ = param_1;
  uVar9 = (uint)((ulonglong)in_XMM0_Qb >> 0x20);
  local_140[0]._12_4_ = uVar9;
  uVar30 = (uint)((ulonglong)param_1 >> 0x20) & 0x80000000;
  uVar29 = (uint)(((ulonglong)param_1 & 0x7fffffff00000000) >> 0x20);
  auVar25._0_8_ = ABS(param_1);
  auVar25._8_4_ = auVar15._8_4_;
  auVar25._12_4_ = uVar9 & 0x7fffffff;
  auVar15._0_8_ = auVar25._0_8_;
  auVar15._12_4_ = auVar25._12_4_;
  dVar52 = auVar25._0_8_ * 0.3183098861837907 + 6755399441055744.0;
  dVar56 = auVar25._8_8_ * 0.3183098861837907 + 6755399441055744.0;
  auVar47._8_4_ = SUB84(dVar56,0);
  auVar47._0_8_ = dVar52;
  auVar47._12_4_ = (int)((ulonglong)dVar56 >> 0x20);
  dVar44 = dVar52 - 6755399441055744.0;
  dVar49 = auVar47._8_8_ - 6755399441055744.0;
  dVar44 = (((auVar25._0_8_ - dVar44 * 3.141592502593994) - dVar44 * 1.5099578831723193e-07) -
           dVar44 * 1.078060505991553e-14) - dVar44 * 6.564007085747001e-22;
  dVar49 = (((auVar15._8_8_ - dVar49 * 3.141592502593994) - dVar49 * 1.5099578831723193e-07) -
           dVar49 * 1.078060505991553e-14) - dVar49 * 6.564007085747001e-22;
  auVar64._8_4_ = SUB84(dVar49,0);
  auVar64._0_8_ = dVar44;
  auVar64._12_4_ = (int)((ulonglong)dVar49 >> 0x20);
  auVar79._8_4_ = auVar15._8_4_;
  auVar79._0_8_ = auVar25._0_8_;
  auVar79._12_4_ = auVar25._12_4_;
  dVar62 = dVar44 * dVar44;
  dVar67 = auVar64._8_8_ * dVar49;
  lVar12 = -(ulonglong)(16777216.0 < auVar25._0_8_);
  lVar13 = -(ulonglong)(16777216.0 < auVar79._8_8_);
  auVar81._8_8_ = lVar13;
  auVar81._0_8_ = lVar12;
  dVar44 = (double)((ulonglong)dVar44 ^ (longlong)dVar52 << 0x3f);
  dVar49 = (double)((ulonglong)dVar49 ^ (longlong)dVar56 << 0x3f);
  iVar7 = movmskpd(in_EAX,auVar81);
  local_100[0]._0_8_ =
       dVar44 + dVar62 * ((((((dVar62 * -7.373344533110665e-13 + 1.6048095404959637e-10) * dVar62 +
                             -2.505188027386288e-08) * dVar62 + 2.7557316600552628e-06) * dVar62 +
                           -0.00019841269825056256) * dVar62 + 0.008333333333285542) * dVar62 +
                         -0.16666666666666186) * dVar44;
  local_100[0]._8_8_ =
       dVar49 + dVar67 * ((((((dVar67 * -7.373344533110665e-13 + 1.6048095404959637e-10) * dVar67 +
                             -2.505188027386288e-08) * dVar67 + 2.7557316600552628e-06) * dVar67 +
                           -0.00019841269825056256) * dVar67 + 0.008333333333285542) * dVar67 +
                         -0.16666666666666186) * dVar49;
  auVar5._4_8_ = 0;
  auVar5._0_4_ = uVar30;
  auVar33._12_4_ = uVar9 & 0x80000000;
  auVar33._0_12_ = auVar5 << 0x20;
  local_100[0] = local_100[0] ^ auVar33;
  if (iVar7 != 0) {
    uVar2 = SUB162(_DAT_140008000 & auVar25,0xe) >> 4;
    auVar16._0_8_ =
         (double)CONCAT44(DAT_140018680._4_4_ & uVar29,(uint)DAT_140018680 & SUB84(param_1,0));
    auVar16._8_4_ = DAT_140018680._8_4_ & auVar15._8_4_;
    auVar16._12_4_ = DAT_140018680._12_4_ & auVar25._12_4_;
    uVar10 = (SUB164(_DAT_140008000 & auVar25,4) >> 0x14) * 0x18;
    uVar31 = SUB168(_DAT_140008010 & auVar25,0) + 0x10000000000000;
    uVar36 = SUB168(_DAT_140008010 & auVar25,8) + 0x10000000000000;
    auVar17._8_8_ = -(ulonglong)(auVar16._8_8_ == DAT_140018680._8_8_);
    auVar17._0_8_ = -(ulonglong)(auVar16._0_8_ == (double)DAT_140018680);
    uVar8 = ((uint)uVar2 + (uint)uVar2 * 2) * 8;
    uVar14 = *(ulonglong *)(&DAT_140008410 + uVar8);
    auVar3._4_8_ = DAT_140018680._8_8_;
    auVar3._0_4_ = (int)(*(ulonglong *)(&DAT_140008410 + uVar10) >> 0x20);
    uVar23 = auVar3._0_8_;
    auVar42._0_8_ = uVar23 << 0x20;
    auVar42._8_4_ = (int)uVar14;
    auVar42._12_4_ = (int)(uVar14 >> 0x20);
    uVar11 = movmskpd(0,auVar17);
    uVar57 = uVar31 & 0xffffffff;
    uVar37 = uVar36 & 0xffffffff;
    uVar72 = (uint)(*(ulonglong *)(&DAT_140008408 + uVar10) >> 0x20);
    uVar75 = (uint)(*(ulonglong *)(&DAT_140008408 + uVar8) >> 0x20);
    uVar69 = *(ulonglong *)(&DAT_140008408 + uVar10) & 0xffffffff;
    uVar73 = *(ulonglong *)(&DAT_140008408 + uVar8) & 0xffffffff;
    uVar60 = uVar57 * uVar69;
    uVar61 = uVar37 * uVar73;
    uVar38 = (uint)(uVar31 >> 0x20);
    uVar41 = (uint)(uVar36 >> 0x20);
    lVar22 = (uVar36 >> 0x20) * (auVar42._8_8_ >> 0x20) + ((auVar42._8_8_ >> 0x20) * uVar37 >> 0x20)
    ;
    uVar63 = uVar57 * uVar72;
    uVar68 = uVar37 * uVar75;
    uVar80 = *(ulonglong *)(&DAT_140008400 + uVar10) & 0xffffffff;
    uVar82 = *(ulonglong *)(&DAT_140008400 + uVar8) & 0xffffffff;
    uVar76 = ((*(ulonglong *)(&DAT_140008410 + uVar10) & 0xffffffff) * (ulonglong)uVar38 >> 0x20) +
             (uVar60 & 0xffffffff) +
             (uVar31 >> 0x20) * (uVar23 & 0xffffffff) + ((uVar23 & 0xffffffff) * uVar57 >> 0x20);
    uVar78 = ((uVar14 & 0xffffffff) * (ulonglong)uVar41 >> 0x20) + (uVar61 & 0xffffffff) + lVar22;
    uVar83 = uVar57 * uVar80;
    uVar84 = uVar37 * uVar82;
    auVar4._4_8_ = lVar22;
    auVar4._0_4_ = (int)(uVar76 >> 0x20);
    auVar18._0_8_ = auVar4._0_8_ << 0x20;
    auVar18._8_4_ = (int)uVar78;
    auVar18._12_4_ = (int)(uVar78 >> 0x20);
    uVar14 = (auVar4._0_8_ & 0xffffffff) +
             (uVar63 & 0xffffffff) + uVar69 * uVar38 + (uVar60 >> 0x20);
    uVar23 = (auVar18._8_8_ >> 0x20) + (uVar68 & 0xffffffff) + uVar73 * uVar41 + (uVar61 >> 0x20);
    uVar31 = (uVar14 >> 0x20) +
             (uVar83 & 0xffffffff) + (ulonglong)uVar72 * (ulonglong)uVar38 + (uVar63 >> 0x20);
    uVar60 = (uVar23 >> 0x20) +
             (uVar84 & 0xffffffff) + (ulonglong)uVar75 * (ulonglong)uVar41 + (uVar68 >> 0x20);
    uVar31 = ((uVar31 >> 0x20) +
              (uVar57 * (*(ulonglong *)(&DAT_140008400 + uVar10) >> 0x20) & 0xffffffff) +
              uVar38 * uVar80 + (uVar83 >> 0x20) << 0x20) + (uVar31 & 0xffffffff);
    uVar57 = ((uVar60 >> 0x20) +
              (uVar37 * (*(ulonglong *)(&DAT_140008400 + uVar8) >> 0x20) & 0xffffffff) +
              (uVar36 >> 0x20) * uVar82 + (uVar84 >> 0x20) << 0x20) + (uVar60 & 0xffffffff);
    auVar81 = _DAT_140008040 & auVar25;
    auVar39._0_8_ = uVar31 >> 0xc;
    auVar39._8_8_ = uVar57 >> 0xc;
    auVar39 = auVar39 | _DAT_140008050 ^ auVar81;
    dVar62 = auVar39._0_8_;
    dVar45 = dVar62 + 13194139533312.0;
    dVar67 = auVar39._8_8_;
    dVar50 = dVar67 + 13194139533312.0;
    uVar14 = (uVar14 << 0x20) + (uVar76 & 0xffffffff);
    uVar23 = (uVar23 << 0x20) + (uVar78 & 0xffffffff);
    auVar77._8_4_ = SUB84(dVar50,0);
    auVar77._0_8_ = dVar45;
    auVar77._12_4_ = (int)((ulonglong)dVar50 >> 0x20);
    auVar32._0_8_ = (uVar31 & 0xfff) << 0x28;
    auVar32._8_8_ = (uVar57 & 0xfff) << 0x28;
    auVar19._0_8_ = uVar14 >> 0x18;
    auVar19._8_8_ = uVar23 >> 0x18;
    auVar79 = _DAT_140008080 ^ auVar81;
    auVar81 = auVar81 ^ _DAT_1400080a0;
    auVar43._0_8_ = (uVar14 & 0xffffff) << 0x1c;
    auVar43._8_8_ = (uVar23 & 0xffffff) << 0x1c;
    dVar62 = dVar62 - (dVar45 - 13194139533312.0);
    dVar67 = dVar67 - (auVar77._8_8_ - 13194139533312.0);
    auVar33 = auVar32 | auVar19 | auVar81;
    auVar20._8_4_ = SUB84(dVar67,0);
    auVar20._0_8_ = dVar62;
    auVar20._12_4_ = (int)((ulonglong)dVar67 >> 0x20);
    dVar52 = auVar33._0_8_ - auVar81._0_8_;
    dVar56 = auVar33._8_8_ - auVar81._8_8_;
    dVar44 = dVar62 + dVar52;
    dVar49 = auVar20._8_8_ + dVar56;
    auVar55._0_8_ = (double)((ulonglong)dVar44 & 0xfffffffff8000000);
    auVar55._8_4_ = SUB84(dVar49,0) & 0xf8000000;
    auVar55._12_4_ = (int)((ulonglong)dVar49 >> 0x20);
    dVar46 = auVar55._8_8_;
    dVar62 = (dVar44 - auVar55._0_8_) * 6.283185303211212 + auVar55._0_8_ * 3.968374318722162e-09 +
             ((SUB168(auVar43 | auVar79,0) - auVar79._0_8_) + dVar52 + (dVar62 - dVar44)) *
             6.283185307179586 + (dVar44 - auVar55._0_8_) * 3.968374318722162e-09;
    dVar56 = (dVar49 - dVar46) * 6.283185303211212 + dVar46 * 3.968374318722162e-09 +
             ((SUB168(auVar43 | auVar79,8) - auVar79._8_8_) + dVar56 + (dVar67 - dVar49)) *
             6.283185307179586 + (dVar49 - dVar46) * 3.968374318722162e-09;
    auVar65._8_4_ = SUB84(dVar56,0);
    auVar65._0_8_ = dVar62;
    auVar65._12_4_ = (int)((ulonglong)dVar56 >> 0x20);
    auVar34._0_8_ = ABS(param_1);
    auVar34._8_4_ = auVar15._8_4_;
    auVar34._12_4_ = auVar25._12_4_;
    dVar49 = dVar62 + auVar55._0_8_ * 6.283185303211212;
    dVar52 = auVar65._8_8_ + dVar46 * 6.283185303211212;
    uVar23 = -(ulonglong)(9.5367431640625e-07 < auVar34._8_8_);
    lVar22 = -(ulonglong)(auVar34._8_8_ <= 9.5367431640625e-07);
    uVar8 = (SUB84(dVar45,0) & 0x1ff) << 5;
    auVar35._0_4_ = (uint)-(ulonglong)(auVar34._0_8_ <= 9.5367431640625e-07) & SUB84(param_1,0);
    auVar35._4_4_ = (uint)(-(ulonglong)(auVar34._0_8_ <= 9.5367431640625e-07) >> 0x20) & uVar29;
    auVar35._8_4_ = (uint)lVar22 & auVar15._8_4_;
    auVar35._12_4_ = (uint)((ulonglong)lVar22 >> 0x20) & auVar25._12_4_;
    auVar66._0_8_ = -(ulonglong)(9.5367431640625e-07 < auVar34._0_8_) & (ulonglong)dVar49;
    uVar14 = uVar23 & (ulonglong)dVar52;
    auVar66._8_4_ = (undefined4)uVar14;
    auVar66._12_4_ = (undefined4)(uVar14 >> 0x20);
    lVar22 = (ulonglong)(SUB82(dVar50,0) & 0x1ff) * 0x20;
    dVar53 = SUB168(auVar35 | auVar66,0);
    dVar59 = SUB168(auVar35 | auVar66,8);
    dVar54 = dVar53 * *(double *)(&DAT_140014608 + uVar8);
    dVar58 = dVar59 * *(double *)(&DAT_140014608 + lVar22);
    dVar44 = *(double *)(&DAT_140014610 + uVar8);
    auVar40._0_8_ =
         (double)((ulonglong)(dVar62 + (auVar55._0_8_ * 6.283185303211212 - dVar49)) &
                 -(ulonglong)(9.5367431640625e-07 < auVar34._0_8_));
    uVar23 = (ulonglong)(dVar56 + (dVar46 * 6.283185303211212 - dVar52)) & uVar23;
    auVar40._8_4_ = (undefined4)uVar23;
    auVar40._12_4_ = (undefined4)(uVar23 >> 0x20);
    dVar49 = *(double *)(&DAT_140014610 + lVar22);
    auVar71._8_4_ = SUB84(dVar49,0);
    auVar71._0_8_ = dVar44;
    uVar24 = (undefined4)((ulonglong)dVar49 >> 0x20);
    auVar71._12_4_ = uVar24;
    auVar48._8_4_ = SUB84(dVar49,0);
    auVar48._0_8_ = dVar44;
    auVar48._12_4_ = uVar24;
    dVar70 = dVar44 + dVar54;
    dVar74 = auVar71._8_8_ + dVar58;
    auVar26._8_4_ = SUB84(dVar74,0);
    auVar26._0_8_ = dVar70;
    auVar26._12_4_ = (int)((ulonglong)dVar74 >> 0x20);
    dVar46 = dVar53 * dVar53;
    dVar51 = dVar59 * dVar59;
    dVar52 = dVar53 * *(double *)(&DAT_140014600 + uVar8);
    dVar56 = dVar59 * *(double *)(&DAT_140014600 + lVar22);
    dVar45 = *(double *)(&DAT_140014600 + uVar8) + *(double *)(&DAT_140014608 + uVar8);
    dVar50 = *(double *)(&DAT_140014600 + lVar22) + *(double *)(&DAT_140014608 + lVar22);
    dVar62 = dVar70 + dVar52;
    dVar67 = auVar26._8_8_ + dVar56;
    auVar27._0_8_ =
         dVar62 + dVar54 + (dVar44 - dVar70) + dVar52 + (dVar70 - dVar62) +
                  (dVar46 * 0.008333322932609515 + -0.1666666666665455) * dVar46 * dVar53 * dVar45 +
                  dVar46 * ((dVar46 * -0.0013888875887985619 + 0.041666666666651524) * dVar46 + -0.5
                           ) * dVar44 +
                  *(double *)(&DAT_140014618 + uVar8) + auVar40._0_8_ * (dVar45 - dVar53 * dVar44);
    auVar27._8_8_ =
         dVar67 + dVar58 + (auVar48._8_8_ - dVar74) + dVar56 + (dVar74 - dVar67) +
                  (dVar51 * 0.008333322932609515 + -0.1666666666665455) * dVar51 * dVar59 * dVar50 +
                  dVar51 * ((dVar51 * -0.0013888875887985619 + 0.041666666666651524) * dVar51 + -0.5
                           ) * dVar49 +
                  *(double *)(&DAT_140014618 + lVar22) + auVar40._8_8_ * (dVar50 - dVar59 * dVar49);
    auVar6._4_8_ = 0;
    auVar6._0_4_ = uVar30;
    auVar1._12_4_ = uVar9 & 0x80000000;
    auVar1._0_12_ = auVar6 << 0x20;
    auVar27 = auVar27 ^ auVar1;
    uVar9 = (uint)((ulonglong)lVar12 >> 0x20);
    uVar29 = (uint)((ulonglong)lVar13 >> 0x20);
    auVar28._0_4_ = auVar27._0_4_ & (uint)lVar12;
    auVar28._4_4_ = auVar27._4_4_ & uVar9;
    auVar28._8_4_ = auVar27._8_4_ & (uint)lVar13;
    auVar28._12_4_ = auVar27._12_4_ & uVar29;
    local_168 = local_100[0]._0_4_;
    uStack_164 = local_100[0]._4_4_;
    uStack_160 = local_100[0]._8_4_;
    uStack_15c = local_100[0]._12_4_;
    auVar21._0_4_ = ~(uint)lVar12 & local_168;
    auVar21._4_4_ = ~uVar9 & uStack_164;
    auVar21._8_4_ = ~(uint)lVar13 & uStack_160;
    auVar21._12_4_ = ~uVar29 & uStack_15c;
    local_100[0] = auVar21 | auVar28;
  }
  if ((uVar11 != 0) && (uVar11 != 0)) {
    uVar14 = 0;
    do {
      if ((uVar11 >> ((uint)uVar14 & 0x1f) & 1) != 0) {
        FUN_140003520((double *)(local_140[0] + uVar14 * 8),(double *)(local_100[0] + uVar14 * 8));
      }
      uVar9 = (uint)uVar14 + 1;
      uVar14 = (ulonglong)uVar9;
    } while ((int)uVar9 < 2);
  }
  return;
}

// ---- 0x140002EA0 FUN_140002ea0 (size=1662) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002ea0(double param_1)

{
  double dVar1;
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  ushort uVar5;
  undefined1 auVar6 [12];
  undefined1 auVar7 [12];
  undefined4 in_EAX;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  ulonglong uVar13;
  double in_XMM0_Qb;
  undefined1 auVar14 [16];
  undefined1 auVar15 [16];
  longlong lVar19;
  undefined1 auVar16 [16];
  ulonglong uVar20;
  undefined1 auVar17 [16];
  undefined1 auVar18 [16];
  undefined4 uVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  ulonglong uVar25;
  undefined1 auVar26 [16];
  ulonglong uVar31;
  ulonglong uVar32;
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar30 [16];
  uint uVar33;
  uint uVar36;
  undefined1 auVar34 [16];
  double dVar37;
  undefined1 auVar35 [16];
  undefined1 auVar38 [16];
  undefined1 auVar39 [16];
  double dVar40;
  double dVar41;
  double dVar43;
  double dVar44;
  undefined1 auVar42 [16];
  double dVar45;
  double dVar46;
  double dVar47;
  double dVar48;
  double dVar50;
  ulonglong uVar51;
  undefined1 auVar49 [16];
  double dVar52;
  ulonglong uVar54;
  ulonglong uVar55;
  ulonglong uVar56;
  undefined1 auVar57 [16];
  ulonglong uVar60;
  undefined1 auVar58 [16];
  undefined1 auVar59 [16];
  double dVar61;
  uint uVar67;
  ulonglong uVar62;
  double dVar63;
  undefined1 auVar64 [16];
  undefined1 auVar65 [16];
  uint uVar70;
  ulonglong uVar68;
  undefined1 auVar66 [16];
  double dVar69;
  ulonglong uVar71;
  ulonglong uVar73;
  undefined1 auVar72 [16];
  undefined1 auVar74 [16];
  ulonglong uVar75;
  ulonglong uVar77;
  undefined1 auVar76 [16];
  ulonglong uVar78;
  ulonglong uVar79;
  double local_140 [8];
  undefined1 local_100 [14] [16];
  double dVar53;
  
  uVar10 = SUB84(in_XMM0_Qb,0);
  uVar24 = (uint)((ulonglong)in_XMM0_Qb >> 0x20);
  uVar12 = 0;
  dVar1 = ABS(param_1);
  uVar22 = uVar24 & 0x7fffffff;
  auVar64._0_8_ = ABS(param_1);
  auVar64._8_4_ = uVar10;
  auVar64._12_4_ = uVar22;
  dVar46 = ABS(param_1) * 0.3183098861837907 + 6755399441055744.0;
  dVar50 = ABS(in_XMM0_Qb) * 0.3183098861837907 + 6755399441055744.0;
  auVar74._8_4_ = SUB84(dVar50,0);
  auVar74._0_8_ = dVar46;
  auVar74._12_4_ = (int)((ulonglong)dVar50 >> 0x20);
  dVar40 = dVar46 - 6755399441055744.0;
  dVar43 = auVar74._8_8_ - 6755399441055744.0;
  uVar23 = (uint)((ulonglong)param_1 >> 0x20) & 0x80000000;
  uVar24 = uVar24 & 0x80000000;
  dVar61 = (((auVar64._0_8_ - dVar40 * 3.141592502593994) - dVar40 * 1.5099578831723193e-07) -
           dVar40 * 1.078060505991553e-14) - dVar40 * 6.564007085747001e-22;
  dVar43 = (((auVar64._8_8_ - dVar43 * 3.141592502593994) - dVar43 * 1.5099578831723193e-07) -
           dVar43 * 1.078060505991553e-14) - dVar43 * 6.564007085747001e-22;
  auVar65._8_4_ = SUB84(dVar43,0);
  auVar57._8_4_ = auVar65._8_4_;
  auVar57._0_8_ = dVar61;
  uVar9 = (uint)((ulonglong)dVar43 >> 0x20);
  auVar57._12_4_ = uVar9;
  auVar28._0_8_ = ABS(param_1);
  auVar28._8_4_ = uVar10;
  auVar28._12_4_ = uVar22;
  dVar40 = dVar61 * dVar61;
  dVar43 = auVar57._8_8_ * dVar43;
  auVar26._8_8_ = -(ulonglong)(16777216.0 < auVar28._8_8_);
  auVar26._0_8_ = -(ulonglong)(16777216.0 < auVar28._0_8_);
  auVar65._0_8_ =
       (double)CONCAT44((uint)((ulonglong)dVar61 >> 0x20) ^
                        (uint)((ulonglong)((longlong)dVar46 << 0x3f) >> 0x20),SUB84(dVar61,0));
  auVar65._12_4_ = uVar9 ^ (uint)((ulonglong)((longlong)dVar50 << 0x3f) >> 0x20);
  iVar8 = movmskpd(in_EAX,auVar26);
  dVar40 = auVar65._0_8_ +
           dVar40 * ((((((dVar40 * -7.373344533110665e-13 + 1.6048095404959637e-10) * dVar40 +
                        -2.505188027386288e-08) * dVar40 + 2.7557316600552628e-06) * dVar40 +
                      -0.00019841269825056256) * dVar40 + 0.008333333333285542) * dVar40 +
                    -0.16666666666666186) * auVar65._0_8_;
  dVar43 = auVar65._8_8_ +
           dVar43 * ((((((dVar43 * -7.373344533110665e-13 + 1.6048095404959637e-10) * dVar43 +
                        -2.505188027386288e-08) * dVar43 + 2.7557316600552628e-06) * dVar43 +
                      -0.00019841269825056256) * dVar43 + 0.008333333333285542) * dVar43 +
                    -0.16666666666666186) * auVar65._8_8_;
  local_100[0]._0_4_ = SUB84(dVar40,0);
  local_100[0]._4_4_ = (uint)((ulonglong)dVar40 >> 0x20) ^ uVar23;
  local_100[0]._8_4_ = SUB84(dVar43,0);
  local_100[0]._12_4_ = (uint)((ulonglong)dVar43 >> 0x20) ^ uVar24;
  if (iVar8 != 0) {
    auVar2._8_4_ = uVar10;
    auVar2._0_8_ = ABS(param_1);
    auVar2._12_4_ = uVar22;
    uVar5 = SUB162(_DAT_140008200 & auVar2,0xe) >> 4;
    auVar14._0_8_ =
         (double)CONCAT44((uint)((ulonglong)dVar1 >> 0x20) & DAT_140018680._4_4_,
                          SUB84(dVar1,0) & (uint)DAT_140018680);
    auVar14._8_4_ = uVar10 & DAT_140018680._8_4_;
    auVar14._12_4_ = uVar22 & DAT_140018680._12_4_;
    uVar11 = (SUB164(_DAT_140008200 & auVar2,4) >> 0x14) * 0x18;
    auVar3._8_4_ = uVar10;
    auVar3._0_8_ = ABS(param_1);
    auVar3._12_4_ = uVar22;
    uVar25 = SUB168(_DAT_140008210 & auVar3,0) + 0x10000000000000;
    uVar31 = SUB168(_DAT_140008210 & auVar3,8) + 0x10000000000000;
    auVar15._8_8_ = -(ulonglong)(auVar14._8_8_ == DAT_140018680._8_8_);
    auVar15._0_8_ = -(ulonglong)(auVar14._0_8_ == (double)DAT_140018680);
    uVar9 = ((uint)uVar5 + (uint)uVar5 * 2) * 8;
    uVar13 = *(ulonglong *)(&DAT_140008410 + uVar9);
    auVar6._4_8_ = DAT_140018680._8_8_;
    auVar6._0_4_ = (int)(*(ulonglong *)(&DAT_140008410 + uVar11) >> 0x20);
    uVar20 = auVar6._0_8_;
    auVar38._0_8_ = uVar20 << 0x20;
    auVar38._8_4_ = (int)uVar13;
    auVar38._12_4_ = (int)(uVar13 >> 0x20);
    uVar12 = movmskpd(0,auVar15);
    uVar51 = uVar25 & 0xffffffff;
    uVar32 = uVar31 & 0xffffffff;
    uVar67 = (uint)(*(ulonglong *)(&DAT_140008408 + uVar11) >> 0x20);
    uVar70 = (uint)(*(ulonglong *)(&DAT_140008408 + uVar9) >> 0x20);
    uVar62 = *(ulonglong *)(&DAT_140008408 + uVar11) & 0xffffffff;
    uVar68 = *(ulonglong *)(&DAT_140008408 + uVar9) & 0xffffffff;
    uVar54 = uVar51 * uVar62;
    uVar55 = uVar32 * uVar68;
    uVar33 = (uint)(uVar25 >> 0x20);
    uVar36 = (uint)(uVar31 >> 0x20);
    lVar19 = (uVar31 >> 0x20) * (auVar38._8_8_ >> 0x20) + ((auVar38._8_8_ >> 0x20) * uVar32 >> 0x20)
    ;
    uVar56 = uVar51 * uVar67;
    uVar60 = uVar32 * uVar70;
    uVar75 = *(ulonglong *)(&DAT_140008400 + uVar11) & 0xffffffff;
    uVar77 = *(ulonglong *)(&DAT_140008400 + uVar9) & 0xffffffff;
    uVar71 = ((*(ulonglong *)(&DAT_140008410 + uVar11) & 0xffffffff) * (ulonglong)uVar33 >> 0x20) +
             (uVar54 & 0xffffffff) +
             (uVar25 >> 0x20) * (uVar20 & 0xffffffff) + ((uVar20 & 0xffffffff) * uVar51 >> 0x20);
    uVar73 = ((uVar13 & 0xffffffff) * (ulonglong)uVar36 >> 0x20) + (uVar55 & 0xffffffff) + lVar19;
    uVar78 = uVar51 * uVar75;
    uVar79 = uVar32 * uVar77;
    auVar7._4_8_ = lVar19;
    auVar7._0_4_ = (int)(uVar71 >> 0x20);
    auVar16._0_8_ = auVar7._0_8_ << 0x20;
    auVar16._8_4_ = (int)uVar73;
    auVar16._12_4_ = (int)(uVar73 >> 0x20);
    uVar13 = (auVar7._0_8_ & 0xffffffff) +
             (uVar56 & 0xffffffff) + uVar62 * uVar33 + (uVar54 >> 0x20);
    uVar20 = (auVar16._8_8_ >> 0x20) + (uVar60 & 0xffffffff) + uVar68 * uVar36 + (uVar55 >> 0x20);
    uVar25 = (uVar13 >> 0x20) +
             (uVar78 & 0xffffffff) + (ulonglong)uVar67 * (ulonglong)uVar33 + (uVar56 >> 0x20);
    uVar54 = (uVar20 >> 0x20) +
             (uVar79 & 0xffffffff) + (ulonglong)uVar70 * (ulonglong)uVar36 + (uVar60 >> 0x20);
    uVar25 = ((uVar25 >> 0x20) +
              (uVar51 * (*(ulonglong *)(&DAT_140008400 + uVar11) >> 0x20) & 0xffffffff) +
              uVar33 * uVar75 + (uVar78 >> 0x20) << 0x20) + (uVar25 & 0xffffffff);
    uVar51 = ((uVar54 >> 0x20) +
              (uVar32 * (*(ulonglong *)(&DAT_140008400 + uVar9) >> 0x20) & 0xffffffff) +
              (uVar31 >> 0x20) * uVar77 + (uVar79 >> 0x20) << 0x20) + (uVar54 & 0xffffffff);
    auVar76._8_4_ = uVar10;
    auVar76._0_8_ = ABS(param_1);
    auVar76._12_4_ = uVar22;
    auVar76 = _DAT_140008240 & auVar76;
    auVar34._0_8_ = uVar25 >> 0xc;
    auVar34._8_8_ = uVar51 >> 0xc;
    auVar34 = auVar34 | _DAT_140008250 ^ auVar76;
    dVar61 = auVar34._0_8_;
    dVar41 = dVar61 + 13194139533312.0;
    dVar37 = auVar34._8_8_;
    dVar44 = dVar37 + 13194139533312.0;
    uVar13 = (uVar13 << 0x20) + (uVar71 & 0xffffffff);
    uVar20 = (uVar20 << 0x20) + (uVar73 & 0xffffffff);
    auVar72._8_4_ = SUB84(dVar44,0);
    auVar72._0_8_ = dVar41;
    auVar72._12_4_ = (int)((ulonglong)dVar44 >> 0x20);
    auVar27._0_8_ = (uVar25 & 0xfff) << 0x28;
    auVar27._8_8_ = (uVar51 & 0xfff) << 0x28;
    auVar17._0_8_ = uVar13 >> 0x18;
    auVar17._8_8_ = uVar20 >> 0x18;
    auVar74 = _DAT_140008280 ^ auVar76;
    auVar76 = auVar76 ^ _DAT_1400082a0;
    auVar39._0_8_ = (uVar13 & 0xffffff) << 0x1c;
    auVar39._8_8_ = (uVar20 & 0xffffff) << 0x1c;
    dVar61 = dVar61 - (dVar41 - 13194139533312.0);
    dVar37 = dVar37 - (auVar72._8_8_ - 13194139533312.0);
    auVar28 = auVar27 | auVar17 | auVar76;
    auVar18._8_4_ = SUB84(dVar37,0);
    auVar18._0_8_ = dVar61;
    auVar18._12_4_ = (int)((ulonglong)dVar37 >> 0x20);
    dVar46 = auVar28._0_8_ - auVar76._0_8_;
    dVar50 = auVar28._8_8_ - auVar76._8_8_;
    dVar40 = dVar61 + dVar46;
    dVar43 = auVar18._8_8_ + dVar50;
    auVar49._0_8_ = (double)((ulonglong)dVar40 & 0xfffffffff8000000);
    auVar49._8_4_ = SUB84(dVar43,0) & 0xf8000000;
    auVar49._12_4_ = (int)((ulonglong)dVar43 >> 0x20);
    dVar45 = auVar49._8_8_;
    dVar61 = (dVar40 - auVar49._0_8_) * 6.283185303211212 + auVar49._0_8_ * 3.968374318722162e-09 +
             ((SUB168(auVar39 | auVar74,0) - auVar74._0_8_) + dVar46 + (dVar61 - dVar40)) *
             6.283185307179586 + (dVar40 - auVar49._0_8_) * 3.968374318722162e-09;
    dVar50 = (dVar43 - dVar45) * 6.283185303211212 + dVar45 * 3.968374318722162e-09 +
             ((SUB168(auVar39 | auVar74,8) - auVar74._8_8_) + dVar50 + (dVar37 - dVar43)) *
             6.283185307179586 + (dVar43 - dVar45) * 3.968374318722162e-09;
    auVar58._8_4_ = SUB84(dVar50,0);
    auVar58._0_8_ = dVar61;
    auVar58._12_4_ = (int)((ulonglong)dVar50 >> 0x20);
    auVar29._8_4_ = uVar10;
    auVar29._0_8_ = dVar1;
    auVar29._12_4_ = uVar22;
    dVar43 = dVar61 + auVar49._0_8_ * 6.283185303211212;
    dVar46 = auVar58._8_8_ + dVar45 * 6.283185303211212;
    uVar20 = -(ulonglong)(9.5367431640625e-07 < auVar29._8_8_);
    lVar19 = -(ulonglong)(auVar29._8_8_ <= 9.5367431640625e-07);
    uVar9 = (SUB84(dVar41,0) & 0x1ff) << 5;
    auVar30._0_8_ = (ulonglong)dVar1 & -(ulonglong)(dVar1 <= 9.5367431640625e-07);
    auVar30._8_4_ = (uint)lVar19 & uVar10;
    auVar30._12_4_ = (uint)((ulonglong)lVar19 >> 0x20) & uVar22;
    auVar59._0_8_ = -(ulonglong)(9.5367431640625e-07 < dVar1) & (ulonglong)dVar43;
    uVar13 = uVar20 & (ulonglong)dVar46;
    auVar59._8_4_ = (undefined4)uVar13;
    auVar59._12_4_ = (undefined4)(uVar13 >> 0x20);
    lVar19 = (ulonglong)(SUB82(dVar44,0) & 0x1ff) * 0x20;
    dVar47 = SUB168(auVar30 | auVar59,0);
    dVar53 = SUB168(auVar30 | auVar59,8);
    dVar48 = dVar47 * *(double *)(&DAT_140014608 + uVar9);
    dVar52 = dVar53 * *(double *)(&DAT_140014608 + lVar19);
    dVar40 = *(double *)(&DAT_140014610 + uVar9);
    auVar35._0_8_ =
         (double)((ulonglong)(dVar61 + (auVar49._0_8_ * 6.283185303211212 - dVar43)) &
                 -(ulonglong)(9.5367431640625e-07 < dVar1));
    uVar20 = (ulonglong)(dVar50 + (dVar45 * 6.283185303211212 - dVar46)) & uVar20;
    auVar35._8_4_ = (undefined4)uVar20;
    auVar35._12_4_ = (undefined4)(uVar20 >> 0x20);
    dVar1 = *(double *)(&DAT_140014610 + lVar19);
    auVar66._8_4_ = SUB84(dVar1,0);
    auVar66._0_8_ = dVar40;
    uVar21 = (undefined4)((ulonglong)dVar1 >> 0x20);
    auVar66._12_4_ = uVar21;
    auVar42._8_4_ = SUB84(dVar1,0);
    auVar42._0_8_ = dVar40;
    auVar42._12_4_ = uVar21;
    dVar63 = dVar40 + dVar48;
    dVar69 = auVar66._8_8_ + dVar52;
    dVar44 = dVar47 * dVar47;
    dVar45 = dVar53 * dVar53;
    dVar50 = dVar47 * *(double *)(&DAT_140014600 + uVar9);
    dVar61 = dVar53 * *(double *)(&DAT_140014600 + lVar19);
    dVar37 = *(double *)(&DAT_140014600 + uVar9) + *(double *)(&DAT_140014608 + uVar9);
    dVar41 = *(double *)(&DAT_140014600 + lVar19) + *(double *)(&DAT_140014608 + lVar19);
    dVar43 = dVar63 + dVar50;
    dVar46 = dVar69 + dVar61;
    dVar43 = dVar43 + dVar48 + (dVar40 - dVar63) + dVar50 + (dVar63 - dVar43) +
                      (dVar44 * 0.008333322932609515 + -0.1666666666665455) * dVar44 * dVar47 *
                      dVar37 + dVar44 * ((dVar44 * -0.0013888875887985619 + 0.041666666666651524) *
                                         dVar44 + -0.5) * dVar40 +
                      *(double *)(&DAT_140014618 + uVar9) +
                      auVar35._0_8_ * (dVar37 - dVar47 * dVar40);
    dVar46 = dVar46 + dVar52 + (auVar42._8_8_ - dVar69) + dVar61 + (dVar69 - dVar46) +
                      (dVar45 * 0.008333322932609515 + -0.1666666666665455) * dVar45 * dVar53 *
                      dVar41 + dVar45 * ((dVar45 * -0.0013888875887985619 + 0.041666666666651524) *
                                         dVar45 + -0.5) * dVar1 +
                      *(double *)(&DAT_140014618 + lVar19) +
                      auVar35._8_8_ * (dVar41 - dVar53 * dVar1);
    auVar4._4_4_ = (uint)((ulonglong)dVar43 >> 0x20) ^ uVar23;
    auVar4._0_4_ = SUB84(dVar43,0);
    auVar4._8_4_ = SUB84(dVar46,0);
    auVar4._12_4_ = (uint)((ulonglong)dVar46 >> 0x20) ^ uVar24;
    local_100[0] = blendvpd(local_100[0],auVar4,auVar26);
  }
  if ((uVar12 != 0) && (uVar12 != 0)) {
    uVar13 = 0;
    local_140[0] = param_1;
    do {
      if ((uVar12 >> ((uint)uVar13 & 0x1f) & 1) != 0) {
        FUN_140003520(local_140 + uVar13,(double *)(local_100[0] + uVar13 * 8));
      }
      uVar10 = (uint)uVar13 + 1;
      uVar13 = (ulonglong)uVar10;
    } while ((int)uVar10 < 2);
  }
  return;
}

// ---- 0x140003520 FUN_140003520 (size=110) ----

undefined8 FUN_140003520(double *param_1,double *param_2)

{
  double dVar1;
  undefined8 local_8;
  
  dVar1 = *param_1;
  if (((ulonglong)*param_1 & 0x7ff0000000000000) != 0x7ff0000000000000) {
    return 0;
  }
  local_8._0_4_ = SUB84(dVar1,0);
  if (((int)local_8 == 0) &&
     (local_8._0_7_ = SUB87(dVar1,0),
     local_8._4_4_ =
          (uint)(CONCAT17(*(undefined1 *)((longlong)param_1 + 7),(undefined7)local_8) >> 0x20) &
          0x7fffffff, local_8._4_4_ == 0x7ff00000)) {
    *param_2 = dVar1 * 0.0;
    return 1;
  }
  *param_2 = dVar1 * dVar1;
  return 0;
}

// ---- 0x1400035B0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400035b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400035D6 FUN_1400035d6 (size=29) ----

void FUN_1400035d6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400035F4 FUN_1400035f4 (size=23) ----

bool FUN_1400035f4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
