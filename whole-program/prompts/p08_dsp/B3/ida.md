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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001010 sub_140001010 (size=85) ----
int sub_140001010(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001070 sub_140001070 (size=144) ----
__int64 __fastcall sub_140001070(void *Src, size_t Size, _WORD *a3)
{
  int v5; // eax
  char String[40]; // [rsp+20h] [rbp-28h] BYREF
  char *EndPtr; // [rsp+58h] [rbp+10h] BYREF

  EndPtr = nullptr;
  if ( Size - 1 > 0x16 )
    return 0;
  memcpy(String, Src, Size);
  String[Size] = 0;
  v5 = strtol(String, &EndPtr, 10);
  if ( EndPtr == String || *EndPtr != 0 || (unsigned int)(v5 + 0x8000) > 0xFFFF )
    return 0;
  *a3 = v5;
  return 1;
}

// ---- 0x140001100 sub_140001100 (size=289) ----
__int64 __fastcall sub_140001100(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
{
  unsigned __int64 v4; // rbx
  unsigned int v5; // r14d
  __int64 v10; // r13
  char v11; // cl
  const void *v12; // rdx
  unsigned __int64 v14; // rcx
  unsigned __int8 v15; // al
  unsigned __int64 v16; // rbp
  int v17; // ecx
  __int64 v18; // rax
  char String[104]; // [rsp+20h] [rbp-68h] BYREF
  char *EndPtr; // [rsp+98h] [rbp+10h] BYREF

  v4 = 0;
  v5 = 0;
  if ( a2 == 0 )
    return v5;
  v10 = 0x100002600LL;
  while ( 1 )
  {
    v11 = *(_BYTE *)(a1 + v4);
    v12 = (const void *)(a1 + v4);
    if ( v11 == 32 || (unsigned __int8)(v11 - 9) <= 1u || v11 == 13 )
    {
      ++v4;
      goto LABEL_7;
    }
    v14 = v4;
    do
    {
      v15 = *(_BYTE *)(a1 + v4);
      if ( v15 <= 0x20u && _bittest64(&v10, v15) )
        break;
      ++v4;
    }
    while ( v4 < a2 );
    if ( (int)v5 >= a4 )
      return 4294967294LL;
    EndPtr = nullptr;
    v16 = v4 - v14;
    if ( v4 - v14 - 1 > 0x16 )
      return 0xFFFFFFFFLL;
    memcpy(String, v12, v4 - v14);
    String[v16] = 0;
    v17 = strtol(String, &EndPtr, 10);
    if ( EndPtr == String || *EndPtr != 0 || (unsigned int)(v17 + 0x8000) > 0xFFFF )
      return 0xFFFFFFFFLL;
    v18 = (int)v5++;
    *(_WORD *)(a3 + 2 * v18) = v17;
LABEL_7:
    if ( v4 >= a2 )
      return v5;
  }
}

// ---- 0x140001230 main (size=2741) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v6; // rbx
  char *v7; // r13
  unsigned __int64 v8; // rbp
  char *v9; // rax
  FILE *v10; // rax
  size_t v11; // rax
  const char *v12; // rdx
  __int64 v13; // rcx
  char v14; // al
  int v15; // esi
  int v16; // r14d
  size_t v17; // rax
  __int16 *v18; // rbx
  __int16 *v19; // rax
  __int16 *v20; // r14
  int v21; // eax
  int v22; // ebp
  unsigned __int64 m; // r9
  __int64 v24; // r10
  __int64 v25; // rdx
  __int64 v26; // rcx
  __int64 v27; // rcx
  __int64 v28; // rdi
  void *v29; // rcx
  void *v30; // rcx
  __int64 v31; // rcx
  char v32; // al
  int v33; // esi
  size_t v34; // rax
  char *v35; // rsi
  char *v36; // rax
  char *v37; // rdi
  int v38; // eax
  unsigned __int64 v39; // r14
  void *v40; // rcx
  __int16 v41; // r9
  __int16 v42; // ax
  __int16 v43; // r10
  __int16 v44; // bp
  unsigned __int64 v45; // r8
  unsigned __int64 v46; // r12
  __int64 v47; // rdx
  __int64 v48; // r13
  __int64 v49; // r14
  __int16 v50; // bx
  __int64 v51; // rdx
  __int64 v52; // rdx
  __int64 k; // rbx
  void *v54; // rcx
  void *v55; // rcx
  __int64 v56; // rcx
  char v57; // al
  int v58; // eax
  __int64 v59; // r12
  int v60; // r15d
  char *v61; // rax
  char *v62; // rbx
  int v63; // eax
  __int64 i; // rbp
  __m128d v65; // xmm0
  double v66; // xmm6_8
  int v67; // edx
  char *v68; // r9
  char *v69; // r8
  char *v70; // rcx
  __int64 v71; // rax
  __m128i v72; // xmm0
  __m128i v73; // xmm0
  __m128i v74; // xmm0
  __m128i v75; // xmm0
  __int64 v76; // rcx
  int v77; // r9d
  int v78; // r10d
  int v79; // ecx
  int v80; // ecx
  int j; // eax
  int v82; // ecx
  int v83; // r13d
  int v84; // eax
  int v85; // r12d
  int v86; // edx
  int v87; // eax
  int v88; // r9d
  int v89; // eax
  __int64 v90; // r11
  __int64 v91; // rcx
  __int64 v92; // rbx
  __int64 v93; // rbp
  __int64 v94; // rdx
  __int64 v95; // rdx
  __int64 v96; // rcx
  __int64 v97; // rcx
  __int64 v98; // r10
  __int64 v99; // r14
  __int64 v100; // rdx
  __int64 v101; // rbp
  __int64 v102; // r8
  __int64 v103; // r8
  __int64 v104; // rbx
  __int64 v105; // r8
  __int64 v106; // r8
  __int64 v107; // rdx
  __int64 v108; // rdx
  __int64 v109; // rcx
  __int64 v110; // rcx
  char *v111; // r13
  int v112; // ebx
  const char *v113; // rcx
  char *EndPtr; // [rsp+20h] [rbp-1098h] BYREF
  __int16 v115; // [rsp+28h] [rbp-1090h]
  char *v116; // [rsp+30h] [rbp-1088h]
  void *Block; // [rsp+38h] [rbp-1080h]
  _DWORD v118[1024]; // [rsp+40h] [rbp-1078h]
  int v119; // [rsp+10C0h] [rbp+8h]
  __int64 v120; // [rsp+10D0h] [rbp+18h]
  int v121; // [rsp+10D0h] [rbp+18h]
  int v122; // [rsp+10D8h] [rbp+20h]

  if ( argc >= 2 )
  {
    v6 = 4096;
    v116 = (char *)malloc(0x1000u);
    v7 = v116;
    if ( v116 != nullptr )
    {
      v8 = 0;
      do
      {
        if ( v8 == v6 )
        {
          v6 *= 2LL;
          v9 = (char *)realloc(v7, v6);
          if ( v9 == nullptr )
          {
            free(v7);
            goto LABEL_28;
          }
          v7 = v9;
          v116 = v9;
        }
        v10 = _acrt_iob_func(0);
        v11 = fread(&v7[v8], 1u, v6 - v8, v10);
        v8 += v11;
      }
      while ( v11 != 0 );
      if ( v7 == nullptr )
        goto LABEL_28;
      v12 = argv[1];
      v13 = 0;
      do
      {
        v14 = v12[v13++];
        if ( v14 != aFir[v13 - 1] )
        {
          v31 = 0;
          do
          {
            v32 = v12[v31++];
            if ( v32 != aIir[v31 - 1] )
            {
              v56 = 0;
              while ( 1 )
              {
                v57 = v12[v56++];
                if ( v57 != aFft[v56 - 1] )
                  goto LABEL_137;
                if ( v56 == 4 )
                {
                  EndPtr = nullptr;
                  if ( argc != 3 )
                    goto LABEL_137;
                  v58 = strtol(argv[2], &EndPtr, 10);
                  v59 = v58;
                  v119 = v58;
                  if ( EndPtr == argv[2] )
                    goto LABEL_137;
                  if ( *EndPtr != 0 )
                    goto LABEL_137;
                  if ( (unsigned int)(v58 - 2) > 0x3FE )
                    goto LABEL_137;
                  v60 = v58 - 1;
                  if ( ((v58 - 1) & v58) != 0 )
                    goto LABEL_137;
                  Block = malloc(2LL * v58);
                  v35 = (char *)malloc(4 * v59);
                  v61 = (char *)malloc(4 * v59);
                  v62 = (char *)Block;
                  v37 = v61;
                  if ( Block != nullptr && v35 != nullptr && v61 != nullptr )
                  {
                    v63 = sub_140001100((__int64)v7, v8, (__int64)Block, v59);
                    if ( v63 < 0 || v63 != (_DWORD)v59 )
                    {
                      free(v7);
                      v40 = v62;
LABEL_131:
                      free(v40);
                      free(v35);
                      v29 = v37;
                      goto LABEL_132;
                    }
                    for ( i = 0; (int)i < (int)v59 / 2; i = (unsigned int)(i + 1) )
                    {
                      v65.m128d_f64[0] = _libm_sse2_sincos_();
                      v66 = v65.m128d_f64[0];
                      v118[i + 512] = llround(_mm_shuffle_pd(v65, v65, 1).m128d_f64[0] * 32768.0);
                      v118[i] = llround(v66 * 32768.0);
                    }
                    v67 = 0;
                    if ( (unsigned int)v59 < 0x10 )
                      goto LABEL_140;
                    v68 = &v62[2 * v60];
                    v69 = &v37[4 * v60];
                    if ( v37 <= v68 && v69 >= v62 )
                      goto LABEL_140;
                    v70 = &v35[4 * v60];
                    if ( v37 <= v70 && v69 >= v35 )
                      goto LABEL_140;
                    if ( v35 <= v68 && v70 >= v62 )
                      goto LABEL_140;
                    do
                    {
                      v71 = v67;
                      v67 += 16;
                      v72 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71]);
                      *(__m128i *)&v35[4 * v71] = _mm_srai_epi32(_mm_unpacklo_epi16(v72, v72), 0x10u);
                      v73 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 8]);
                      *(__m128i *)&v35[4 * v71 + 16] = _mm_srai_epi32(_mm_unpacklo_epi16(v73, v73), 0x10u);
                      v74 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 16]);
                      *(__m128i *)&v35[4 * v71 + 32] = _mm_srai_epi32(_mm_unpacklo_epi16(v74, v74), 0x10u);
                      v75 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 24]);
                      *(__m128i *)&v37[4 * v71] = (__m128i)0LL;
                      *(__m128i *)&v37[4 * v71 + 16] = (__m128i)0LL;
                      *(__m128i *)&v37[4 * v71 + 32] = (__m128i)0LL;
                      *(__m128i *)&v35[4 * v71 + 48] = _mm_srai_epi32(_mm_unpacklo_epi16(v75, v75), 0x10u);
                      *(__m128i *)&v37[4 * v71 + 48] = (__m128i)0LL;
                    }
                    while ( v67 < (int)(v59 - (v59 & 0xF)) );
                    if ( v67 >= (int)v59 )
                    {
                      v77 = 0;
                      v78 = 0;
                    }
                    else
                    {
LABEL_140:
                      do
                      {
                        v76 = v67++;
                        *(_DWORD *)&v35[4 * v76] = *(__int16 *)&v62[2 * v76];
                        *(_DWORD *)&v37[4 * v76] = 0;
                      }
                      while ( v67 < (int)v59 );
                      v77 = 0;
                      v78 = 0;
                    }
                    do
                    {
                      if ( v78 < v77 )
                      {
                        v79 = *(_DWORD *)&v35[4 * v78];
                        *(_DWORD *)&v35[4 * v78] = *(_DWORD *)&v35[4 * v77];
                        *(_DWORD *)&v35[4 * v77] = v79;
                        v80 = *(_DWORD *)&v37[4 * v78];
                        *(_DWORD *)&v37[4 * v78] = *(_DWORD *)&v37[4 * v77];
                        *(_DWORD *)&v37[4 * v77] = v80;
                      }
                      for ( j = (int)v59 >> 1; j != 0; j >>= 1 )
                      {
                        if ( (j & v77) == 0 )
                          break;
                        v77 ^= j;
                      }
                      v77 ^= j;
                      ++v78;
                    }
                    while ( v78 < (int)v59 );
                    v82 = 2;
                    v122 = 2;
                    do
                    {
                      v83 = v82 >> 1;
                      v84 = (int)v59 / v82;
                      v85 = 0;
                      v86 = v84;
                      v121 = v84;
                      v87 = v119;
                      do
                      {
                        v88 = 0;
                        if ( v83 > 0 )
                        {
                          v89 = v85 + v83;
                          do
                          {
                            v90 = v88 + v89;
                            v91 = v88 * v86;
                            v92 = *(int *)&v37[4 * v90];
                            v93 = *(int *)&v35[4 * v90];
                            v94 = v93 * (int)v118[v91 + 512] - v92 * (int)v118[v91] + 0x4000;
                            if ( v94 < 0 )
                              v95 = -((0x7FFF - v94) >> 15);
                            else
                              v95 = v94 >> 15;
                            v96 = v93 * (int)v118[v91] + v92 * (int)v118[v91 + 512] + 0x4000;
                            if ( v96 < 0 )
                              v97 = -((0x7FFF - v96) >> 15);
                            else
                              v97 = v96 >> 15;
                            v98 = v88 + v85;
                            v99 = (int)v95;
                            v100 = *(int *)&v35[4 * v98];
                            v101 = *(int *)&v37[4 * v98];
                            v102 = v99 + v100;
                            if ( v99 + v100 < 0 )
                              v103 = -((1 - v102) >> 1);
                            else
                              v103 = v102 >> 1;
                            v104 = (int)v97;
                            *(_DWORD *)&v35[4 * v98] = v103;
                            v105 = (int)v97 + v101;
                            if ( v105 < 0 )
                              v106 = -((1 - v105) >> 1);
                            else
                              v106 = v105 >> 1;
                            v107 = v100 - v99;
                            *(_DWORD *)&v37[4 * v98] = v106;
                            if ( v107 < 0 )
                              v108 = -((1 - v107) >> 1);
                            else
                              v108 = v107 >> 1;
                            v109 = v101 - (int)v97;
                            *(_DWORD *)&v35[4 * v90] = v108;
                            if ( v101 - v104 < 0 )
                              v110 = -((1 - v109) >> 1);
                            else
                              v110 = v109 >> 1;
                            v86 = v121;
                            v89 = v85 + v83;
                            ++v88;
                            *(_DWORD *)&v37[4 * v90] = v110;
                          }
                          while ( v88 < v83 );
                          v82 = v122;
                          v87 = v119;
                        }
                        v85 += v82;
                      }
                      while ( v85 < v87 );
                      LODWORD(v59) = v119;
                      v82 *= 2;
                      v122 = v82;
                    }
                    while ( v82 <= v119 );
                    v111 = v116;
                    v112 = 0;
                    do
                    {
                      sub_140001010("%d %d\n", *(_DWORD *)&v35[4 * v112], *(_DWORD *)&v37[4 * v112]);
                      ++v112;
                    }
                    while ( v112 < v119 );
                    free(v111);
                    v54 = Block;
LABEL_129:
                    free(v54);
                    free(v35);
                    free(v37);
                    return 0;
                  }
                  else
                  {
                    free(v7);
                    v55 = v62;
LABEL_135:
                    free(v55);
                    free(v35);
                    v30 = v37;
LABEL_136:
                    free(v30);
                    puts("ERR mem");
                    return 3;
                  }
                }
              }
            }
          }
          while ( v31 != 4 );
          if ( argc != 7 )
            goto LABEL_137;
          v33 = 0;
          while ( 1 )
          {
            v34 = strlen(argv[v33 + 2]);
            if ( (unsigned int)sub_140001070((void *)argv[v33 + 2], v34, (_WORD *)&EndPtr + v33) == 0 )
              goto LABEL_66;
            if ( ++v33 >= 5 )
            {
              v35 = (char *)malloc(0x30D40u);
              v36 = (char *)malloc(0x30D40u);
              v37 = v36;
              if ( v35 == nullptr || v36 == nullptr )
              {
                v55 = v7;
                goto LABEL_135;
              }
              v38 = sub_140001100((__int64)v7, v8, (__int64)v35, 100000);
              v39 = v38;
              if ( v38 < 0 )
              {
                v40 = v7;
                goto LABEL_131;
              }
              v41 = 0;
              v42 = 0;
              v43 = 0;
              v44 = 0;
              v45 = 0;
              v46 = v39;
              if ( (_DWORD)v39 != 0 )
              {
                v47 = SWORD1(EndPtr);
                v48 = (__int16)EndPtr;
                v49 = SWORD2(EndPtr);
                v120 = SWORD1(EndPtr);
                do
                {
                  v50 = *(_WORD *)&v35[2 * v45];
                  v51 = v49 * v50
                      + v115 * (__int64)v42
                      - v48 * v43
                      - v47 * v44
                      + v41 * (__int64)SHIWORD(EndPtr)
                      + 0x4000;
                  if ( v51 < 0 )
                    v52 = -((0x7FFF - v51) >> 15);
                  else
                    v52 = v51 >> 15;
                  if ( v52 <= 0x7FFF )
                  {
                    if ( v52 < -32768 )
                      LOWORD(v52) = 0x8000;
                  }
                  else
                  {
                    LOWORD(v52) = 0x7FFF;
                  }
                  *(_WORD *)&v37[2 * v45] = v52;
                  v44 = v43;
                  ++v45;
                  v42 = v41;
                  v43 = v52;
                  v47 = v120;
                  v41 = v50;
                }
                while ( v45 < v46 );
                v7 = v116;
                LODWORD(v39) = v46;
              }
              for ( k = 0; (int)k < (int)v39; k = (unsigned int)(k + 1) )
                sub_140001010("%d\n", *(__int16 *)&v37[2 * k]);
              v54 = v7;
              goto LABEL_129;
            }
          }
        }
      }
      while ( v13 != 4 );
      v15 = argc - 2;
      if ( (unsigned int)(argc - 3) > 7 )
      {
LABEL_137:
        free(v7);
        v113 = "ERR usage";
        goto LABEL_133;
      }
      v16 = 0;
      while ( 1 )
      {
        v17 = strlen(argv[v16 + 2]);
        if ( (unsigned int)sub_140001070((void *)argv[v16 + 2], v17, (_WORD *)&EndPtr + v16) == 0 )
          break;
        if ( ++v16 >= v15 )
        {
          v18 = (__int16 *)malloc(0x30D40u);
          v19 = (__int16 *)malloc(0x30D40u);
          v20 = v19;
          if ( v18 == nullptr || v19 == nullptr )
          {
            free(v7);
            free(v18);
            v30 = v20;
            goto LABEL_136;
          }
          v21 = sub_140001100((__int64)v7, v8, (__int64)v18, 100000);
          v22 = v21;
          if ( v21 < 0 )
          {
            free(v7);
            free(v18);
            v29 = v20;
            goto LABEL_132;
          }
          for ( m = 0; m < v21; v20[m++] = v27 )
          {
            v24 = 0;
            v25 = 0;
            do
            {
              if ( (unsigned int)v25 <= m )
                v24 += *((__int16 *)&EndPtr + v25) * (__int64)v18[m - (unsigned int)v25];
              v25 = (unsigned int)(v25 + 1);
            }
            while ( (int)v25 < v15 );
            v26 = v24 + 0x4000;
            if ( v24 + 0x4000 < 0 )
              v27 = -((0x7FFF - v26) >> 15);
            else
              v27 = v26 >> 15;
            if ( v27 <= 0x7FFF )
            {
              if ( v27 < -32768 )
                LOWORD(v27) = 0x8000;
            }
            else
            {
              LOWORD(v27) = 0x7FFF;
            }
          }
          v28 = 0;
          if ( v21 > 0 )
          {
            do
            {
              sub_140001010("%d\n", v20[v28]);
              v28 = (unsigned int)(v28 + 1);
            }
            while ( (int)v28 < v22 );
          }
          free(v7);
          free(v18);
          free(v20);
          return 0;
        }
      }
LABEL_66:
      v29 = v7;
LABEL_132:
      free(v29);
      v113 = "ERR input";
LABEL_133:
      puts(v113);
      return 2;
    }
    else
    {
LABEL_28:
      puts("ERR mem");
      return 3;
    }
  }
  else
  {
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140002274 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400022BC nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400035B0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400035D0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
