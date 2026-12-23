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
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p08_dsp / B4

## File
- binary: `p08_dsp.exe`
- sha256: `de2bd03ef092f63e7316c2528a71a47dbefb2a79b6d37af8f64324e79c6c2d44`
- size: 87552 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2060 (VA 0x140002060)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x27CC | 0x2800 | 6.383 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x110E | 0x1200 | 4.151 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x120 | 0x200 | 0.573 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x204 | 0x400 | 2.274 | CNT_INITIALIZED_DATA, MEM_READ |
| _RDATA | 0x140008000 | 0x10F10 | 0x11000 | 5.365 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140019000 | 0x30 | 0x200 | 0.699 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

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
- Security cookie (/GS): present (VA 0x140006000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140004238, count 13)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

138 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004018 | .rdata | ascii | `&M` |
| 0x140004020 | .rdata | ascii | `@M` |
| 0x140004028 | .rdata | ascii | `VM` |
| 0x140004030 | .rdata | ascii | `tM` |
| 0x140004068 | .rdata | ascii | `<N` |
| 0x140004078 | .rdata | ascii | `FN` |
| 0x140004088 | .rdata | ascii | `VN` |
| 0x1400040D8 | .rdata | ascii | `\`N` |
| 0x140004100 | .rdata | ascii | `,O` |
| 0x140004108 | .rdata | ascii | `:O` |
| 0x140004110 | .rdata | ascii | `HO` |
| 0x140004118 | .rdata | ascii | `RO` |
| 0x140004120 | .rdata | ascii | `\\O` |
| 0x140004128 | .rdata | ascii | `rN` |
| 0x140004170 | .rdata | ascii | `NN` |
| 0x140004178 | .rdata | ascii | `"N` |
| 0x1400041B8 | .rdata | ascii | `p7` |
| 0x1400041D8 | .rdata | ascii | `P7` |
| 0x140004248 | .rdata | ascii | `\` ` |
| 0x14000424C | .rdata | ascii | `p#` |
| 0x140004254 | .rdata | ascii | `\`$` |
| 0x140004260 | .rdata | ascii | `\`0` |
| 0x140004268 | .rdata | ascii | `P7` |
| 0x140004280 | .rdata | ascii | `ERR usage` |
| 0x140004290 | .rdata | ascii | `ERR mem` |
| 0x140004298 | .rdata | ascii | `fir` |
| 0x1400042A0 | .rdata | ascii | `ERR input` |
| 0x1400042AC | .rdata | ascii | `%d` |
| 0x1400042B0 | .rdata | ascii | `iir` |
| 0x1400042B4 | .rdata | ascii | `fft` |
| 0x1400042B8 | .rdata | ascii | `%d %d` |
| 0x1400042C9 | .rdata | ascii | `-DT` |
| 0x140004306 | .rdata | ascii | `@>` |
| 0x140004311 | .rdata | ascii | `-DT` |
| 0x1400043A0 | .rdata | ascii | `8B` |
| 0x140004510 | .rdata | ascii | `8E` |
| 0x140004520 | .rdata | ascii | `'"` |
| 0x140004530 | .rdata | ascii | `V'` |
| 0x140004890 | .rdata | ascii | `\`H` |
| 0x1400048A8 | .rdata | ascii | `xH` |
| 0x1400048B8 | .rdata | ascii | `xH` |
| 0x1400048D0 | .rdata | ascii | `xH` |
| 0x1400048D4 | .rdata | ascii | `!/` |
| 0x140004910 | .rdata | ascii | `\`H` |
| 0x140004934 | .rdata | ascii | `\`H` |
| 0x140004974 | .rdata | ascii | `> ` |
| 0x140004978 | .rdata | ascii | `P ` |
| 0x140004A00 | .rdata | ascii | `fh` |
| 0x140004A04 | .rdata | ascii | `^x` |
| 0x140004A38 | .rdata | ascii | `ih` |
| 0x140004A3C | .rdata | ascii | `ax` |
| 0x140004A70 | .rdata | ascii | `8K` |
| 0x140004A84 | .rdata | ascii | `xK` |
| 0x140004A94 | .rdata | ascii | `@@` |
| 0x140004AB8 | .rdata | ascii | `2P` |
| 0x140004ABC | .rdata | ascii | `\`A` |
| 0x140004ACC | .rdata | ascii | `RP` |
| 0x140004AD0 | .rdata | ascii | `x@` |
| 0x140004AE0 | .rdata | ascii | `rP` |
| 0x140004AE4 | .rdata | ascii | `h@` |
| 0x140004B50 | .rdata | ascii | `&M` |
| 0x140004B58 | .rdata | ascii | `@M` |
| 0x140004B60 | .rdata | ascii | `VM` |
| 0x140004B68 | .rdata | ascii | `tM` |
| 0x140004BA0 | .rdata | ascii | `<N` |
| 0x140004BB0 | .rdata | ascii | `FN` |
| 0x140004BC0 | .rdata | ascii | `VN` |
| 0x140004C10 | .rdata | ascii | `\`N` |
| 0x140004C38 | .rdata | ascii | `,O` |
| 0x140004C40 | .rdata | ascii | `:O` |
| 0x140004C48 | .rdata | ascii | `HO` |
| 0x140004C50 | .rdata | ascii | `RO` |
| 0x140004C58 | .rdata | ascii | `\\O` |
| 0x140004C60 | .rdata | ascii | `rN` |
| 0x140004CA8 | .rdata | ascii | `NN` |
| 0x140004CB0 | .rdata | ascii | `"N` |
| 0x140004CE2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004CFC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004D12 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004D28 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004D42 | .rdata | ascii | `InitializeSListHead` |
| 0x140004D58 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004D76 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004D88 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004D98 | .rdata | ascii | `__C_specific_handler` |
| 0x140004DB0 | .rdata | ascii | `__current_exception` |
| 0x140004DC6 | .rdata | ascii | `__current_exception_context` |
| 0x140004DE2 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004DF6 | .rdata | ascii | `llround` |
| 0x140004E00 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004E12 | .rdata | ascii | `realloc` |
| 0x140004E1C | .rdata | ascii | `puts` |
| 0x140004E24 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140004E3A | .rdata | utf16 | `fa` |
| 0x140004E3E | .rdata | ascii | `strtol` |
| 0x140004E48 | .rdata | ascii | `free` |
| 0x140004E50 | .rdata | ascii | `fread` |
| 0x140004E58 | .rdata | ascii | `malloc` |
| 0x140004E62 | .rdata | ascii | `_seh_filter_exe` |
| 0x140004E70 | .rdata | utf16 | `eB` |
| 0x140004E74 | .rdata | ascii | `_set_app_type` |
| 0x140004E84 | .rdata | ascii | `__setusermatherr` |
| 0x140004E98 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004EB2 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004ED4 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004EF2 | .rdata | utf16 | `t6` |
| 0x140004EF6 | .rdata | ascii | `_initterm` |
| 0x140004EFE | .rdata | utf16 | `m7` |
| 0x140004F02 | .rdata | ascii | `_initterm_e` |
| 0x140004F0C | .rdata | utf16 | `eU` |
| 0x140004F10 | .rdata | ascii | `exit` |
| 0x140004F18 | .rdata | ascii | `_exit` |
| 0x140004F1C | .rdata | utf16 | `tT` |
| 0x140004F20 | .rdata | ascii | `_set_fmode` |
| 0x140004F2E | .rdata | ascii | `__p___argc` |
| 0x140004F3C | .rdata | ascii | `__p___argv` |
| 0x140004F4A | .rdata | ascii | `_cexit` |
| 0x140004F54 | .rdata | ascii | `_c_exit` |
| 0x140004F5A | .rdata | utf16 | `t=` |
| 0x140004F5E | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004F8C | .rdata | ascii | `_configthreadlocale` |
| 0x140004FA2 | .rdata | ascii | `_set_new_mode` |
| 0x140004FB2 | .rdata | ascii | `__p__commode` |
| 0x140004FC2 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004FDE | .rdata | ascii | `_register_onexit_function` |
| 0x140004FFA | .rdata | ascii | `_crt_atexit` |
| 0x140005004 | .rdata | utf16 | `tg` |
| 0x140005008 | .rdata | ascii | `terminate` |
| 0x140005012 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140005032 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140005052 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140005072 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140005094 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x1400050B6 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x1400050DA | .rdata | ascii | `memcpy` |
| 0x1400050E4 | .rdata | ascii | `strlen` |
| 0x1400050EC | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140006041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  e04c0000 00000000 fa4c0000 00000000
140004010  104d0000 00000000 264d0000 00000000
140004020  404d0000 00000000 564d0000 00000000
140004030  744d0000 00000000 00000000 00000000
140004040  964d0000 00000000 ae4d0000 00000000
140004050  c44d0000 00000000 d8500000 00000000
140004060  00000000 00000000 3c4e0000 00000000
140004070  00000000 00000000 464e0000 00000000
140004080  104e0000 00000000 564e0000 00000000
140004090  a04f0000 00000000 00000000 00000000
1400040A0  8a4f0000 00000000 00000000 00000000
1400040B0  824e0000 00000000 f44d0000 00000000
1400040C0  00000000 00000000 d24e0000 00000000
1400040D0  964e0000 00000000 604e0000 00000000
1400040E0  0e4f0000 00000000 164f0000 00000000
1400040F0  f44e0000 00000000 b04e0000 00000000
140004100  2c4f0000 00000000 3a4f0000 00000000
140004110  484f0000 00000000 524f0000 00000000
140004120  5c4f0000 00000000 724e0000 00000000
140004130  004f0000 00000000 06500000 00000000
140004140  c04f0000 00000000 dc4f0000 00000000
140004150  f84f0000 00000000 00000000 00000000
140004160  1e4f0000 00000000 fe4d0000 00000000
140004170  4e4e0000 00000000 224e0000 00000000
140004180  b04f0000 00000000 1a4e0000 00000000
140004190  00000000 00000000 e2500000 00000000
1400041A0  00000000 00000000 a0230040 01000000
1400041B0  a0230040 01000000 70370040 01000000
1400041C0  90370040 01000000 90370040 01000000
1400041D0  00000000 00000000 50370040 01000000
1400041E0  00000000 00000000 c01e0040 01000000
1400041F0  00000000 00000000 00000000 00000000
140004200  f01d0040 01000000 b01e0040 01000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  00000000 00000000 e01d0000 f01d0000
140004240  b01e0000 c01e0000 60200000 70230000
140004250  a0230000 60240000 00250000 e0290000
140004260  60300000 e0360000 50370000 00000000
140004270  ffffffff ffffffff ffffffff ffffffff
140004280  45525220 75736167 65000000 00000000
140004290  45525220 6d656d00 66697200 00000000
1400042A0  45525220 696e7075 74000000 25640a00
1400042B0  69697200 66667400 25642025 640a0000
1400042C0  00000000 0000e040 182d4454 fb2119c0
1400042D0  ffffffff ffffff7f 00000000 00000000
1400042E0  00000000 0000f03f 00000000 00000000
1400042F0  00000000 0000e03f 00000000 00000000
140004300  00000000 0000403e 00000000 00000000
140004310  182d4454 fb21f93f 00000000 00000000
140004320  40010000 00000000 00000000 00000000
140004330  00000000 00000000 00000000 00000000
140004340  00000000 00000000 00000000 00000000
140004350  00000000 00000000 00000000 00000000
140004360  00000000 00000000 00000000 00000000
140004370  00000000 00000000 00600040 01000000
140004380  00000000 00000000 00000000 00000000
140004390  a8410040 01000000 b8410040 01000000
1400043A0  38420040 01000000 0d000000 00000000
1400043B0  00750100 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  00000000 00000000 00000000 00000000
1400043E0  00000000 00000000 00000000 00000000
1400043F0  00000000 00000000 00000000 00000000
140004400  00000000 00000000 00000000 00000000
140004410  00000000 00000000 00000000 00000000
140004420  00450040 01000000 00000000 00000000
140004430  00000000 00000000 b0410040 01000000
140004440  c0410040 01000000 c8410040 01000000
140004450  d0410040 01000000 d8410040 01000000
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
140004500  18000000 03800380 18450000 20000000
140004510  38450000 20000000 81200000 97200000
140004520  27220000 95260000 a4260000 06270000
140004530  56270000 ab270000 00100000 b00d0000
140004540  e01d0000 100a0000 8c280000 84000000
140004550  96370000 36000000 00000000 00000000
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
140004820  011b0400 1b521770 16601530 19190400
140004830  0a340f00 0a920670 8c280000 40000000
140004840  19230a00 14341300 149210f0 0ee00cd0
140004850  0ac00870 07600650 8c280000 40000000
140004860  19250500 13011602 06f004e0 02700000
140004870  8c280000 58100000 211f0600 1fd41402
140004880  17541c02 08341a02 60120000 a6120000
140004890  60480000 21120400 12c41502 08641d02
1400048A0  a6120000 43130000 78480000 21000000
1400048B0  a6120000 43130000 78480000 21000400
1400048C0  00c41502 00641d02 a6120000 43130000
1400048D0  78480000 212f0800 2f980601 21880701
1400048E0  10780801 08680901 9b140000 bb180000
1400048F0  bc480000 21000000 9b140000 bb180000
140004900  bc480000 21000000 60120000 a6120000
140004910  60480000 21000a00 00d41402 00c41502
140004920  00641d02 00541c02 00341a02 60120000
140004930  a6120000 60480000 01000000 01060200
140004940  06320230 01040100 04420000 090f0600
140004950  0f640900 0f340800 0f520b70 f0270000
140004960  02000000 051f0000 0a200000 96370000
140004970  0a200000 3e200000 50200000 96370000
140004980  0a200000 01060200 06320250 09040100
140004990  04220000 f0270000 01000000 7f210000
1400049A0  09220000 b4370000 09220000 01020100
1400049B0  02500000 010d0400 0d340a00 0d520650
1400049C0  010a0400 0a340600 0a320670 01140800
1400049D0  14640700 14540600 14340500 14121070
1400049E0  01000000 00000000 01000000 00000000
1400049F0  01040100 04120000 016e1800 6ed43000
140004A00  66681500 5e781400 56881300 4d981200
140004A10  40a81100 37b81000 2ec80f00 25d81700
140004A20  1ce81600 13f80e00 07013300 00000000
140004A30  01711800 71d43000 69681600 61781500
140004A40  59881400 50981300 43a81200 3ab81100
140004A50  31c81000 28d80f00 1fe81700 13f80e00
140004A60  07013300 00000000 01040100 04420000
140004A70  384b0000 00000000 00000000 884d0000
140004A80  00400000 784b0000 00000000 00000000
140004A90  e24d0000 40400000 e84b0000 00000000
140004AA0  00000000 12500000 b0400000 984c0000
140004AB0  00000000 00000000 32500000 60410000
140004AC0  b04b0000 00000000 00000000 52500000
140004AD0  78400000 a04b0000 00000000 00000000
140004AE0  72500000 68400000 004c0000 00000000
140004AF0  00000000 94500000 c8400000 d84b0000
140004B00  00000000 00000000 b6500000 a0400000
140004B10  d04c0000 00000000 00000000 ec500000
140004B20  98410000 00000000 00000000 00000000
140004B30  00000000 00000000 e04c0000 00000000
140004B40  fa4c0000 00000000 104d0000 00000000
140004B50  264d0000 00000000 404d0000 00000000
140004B60  564d0000 00000000 744d0000 00000000
140004B70  00000000 00000000 964d0000 00000000
140004B80  ae4d0000 00000000 c44d0000 00000000
140004B90  d8500000 00000000 00000000 00000000
140004BA0  3c4e0000 00000000 00000000 00000000
140004BB0  464e0000 00000000 104e0000 00000000
140004BC0  564e0000 00000000 a04f0000 00000000
140004BD0  00000000 00000000 8a4f0000 00000000
140004BE0  00000000 00000000 824e0000 00000000
140004BF0  f44d0000 00000000 00000000 00000000
140004C00  d24e0000 00000000 964e0000 00000000
140004C10  604e0000 00000000 0e4f0000 00000000
140004C20  164f0000 00000000 f44e0000 00000000
140004C30  b04e0000 00000000 2c4f0000 00000000
140004C40  3a4f0000 00000000 484f0000 00000000
140004C50  524f0000 00000000 5c4f0000 00000000
140004C60  724e0000 00000000 004f0000 00000000
140004C70  06500000 00000000 c04f0000 00000000
140004C80  dc4f0000 00000000 f84f0000 00000000
140004C90  00000000 00000000 1e4f0000 00000000
140004CA0  fe4d0000 00000000 4e4e0000 00000000
140004CB0  224e0000 00000000 b04f0000 00000000
140004CC0  1a4e0000 00000000 00000000 00000000
140004CD0  e2500000 00000000 00000000 00000000
140004CE0  80045175 65727950 6572666f 726d616e
140004CF0  6365436f 756e7465 72004102 47657443
140004D00  75727265 6e745072 6f636573 73496400
140004D10  45024765 74437572 72656e74 54687265
140004D20  61644964 00001903 47657453 79737465
140004D30  6d54696d 65417346 696c6554 696d6500
140004D40  9903496e 69746961 6c697a65 534c6973
140004D50  74486561 6400b705 53657455 6e68616e
140004D60  646c6564 45786365 7074696f 6e46696c
140004D70  74657200 a4024765 744d6f64 756c6548
140004D80  616e646c 65570000 4b45524e 454c3332
140004D90  2e646c6c 00000800 5f5f435f 73706563
140004DA0  69666963 5f68616e 646c6572 00001b00
140004DB0  5f5f6375 7272656e 745f6578 63657074
140004DC0  696f6e00 1c005f5f 63757272 656e745f
140004DD0  65786365 7074696f 6e5f636f 6e746578
140004DE0  74005643 52554e54 494d4531 34302e64
140004DF0  6c6c0000 d7006c6c 726f756e 64000000
140004E00  5f5f6163 72745f69 6f625f66 756e6300
140004E10  1a007265 616c6c6f 63009300 70757473
140004E20  00000300 5f5f7374 64696f5f 636f6d6d
140004E30  6f6e5f76 66707269 6e746600 61007374
140004E40  72746f6c 00001800 66726565 00008300
140004E50  66726561 64001900 6d616c6c 6f630000
140004E60  40005f73 65685f66 696c7465 725f6578
140004E70  65004200 5f736574 5f617070 5f747970
140004E80  65000900 5f5f7365 74757365 726d6174
140004E90  68657272 00001800 5f636f6e 66696775
140004EA0  72655f6e 6172726f 775f6172 67760000
140004EB0  33005f69 6e697469 616c697a 655f6e61
140004EC0  72726f77 5f656e76 69726f6e 6d656e74
140004ED0  00002800 5f676574 5f696e69 7469616c
140004EE0  5f6e6172 726f775f 656e7669 726f6e6d
140004EF0  656e7400 36005f69 6e697474 65726d00
140004F00  37005f69 6e697474 65726d5f 65005500
140004F10  65786974 00002300 5f657869 74005400
140004F20  5f736574 5f666d6f 64650000 04005f5f
140004F30  705f5f5f 61726763 00000500 5f5f705f
140004F40  5f5f6172 67760000 16005f63 65786974
140004F50  00001500 5f635f65 78697400 3d005f72
140004F60  65676973 7465725f 74687265 61645f6c
140004F70  6f63616c 5f657865 5f617465 7869745f
140004F80  63616c6c 6261636b 00000800 5f636f6e
140004F90  66696774 68726561 646c6f63 616c6500
140004FA0  16005f73 65745f6e 65775f6d 6f646500
140004FB0  01005f5f 705f5f63 6f6d6d6f 64650000
140004FC0  34005f69 6e697469 616c697a 655f6f6e
140004FD0  65786974 5f746162 6c650000 3c005f72
140004FE0  65676973 7465725f 6f6e6578 69745f66
140004FF0  756e6374 696f6e00 1e005f63 72745f61
140005000  74657869 74006700 7465726d 696e6174
140005010  65006170 692d6d73 2d77696e 2d637274
140005020  2d6d6174 682d6c31 2d312d30 2e646c6c
140005030  00006170 692d6d73 2d77696e 2d637274
140005040  2d737464 696f2d6c 312d312d 302e646c
140005050  6c006170 692d6d73 2d77696e 2d637274
140005060  2d686561 702d6c31 2d312d30 2e646c6c
140005070  00006170 692d6d73 2d77696e 2d637274
140005080  2d636f6e 76657274 2d6c312d 312d302e
140005090  646c6c00 6170692d 6d732d77 696e2d63
1400050A0  72742d72 756e7469 6d652d6c 312d312d
1400050B0  302e646c 6c006170 692d6d73 2d77696e
1400050C0  2d637274 2d6c6f63 616c652d 6c312d31
1400050D0  2d302e64 6c6c0000 3c006d65 6d637079
1400050E0  00008b00 7374726c 656e0000 6170692d
1400050F0  6d732d77 696e2d63 72742d73 7472696e
140005100  672d 6c312d31 2d302e64 6c6c0000
~~~

.data
~~~
140006000  32a2df2d 992b0000 00000000 00000000
140006010  00000000 00000000 00000000 00000000
140006020  00000000 00000000 00000000 00000000
140006030  00000000 00000000 00000000 00000000
140006040  cd5d20d2 66d4ffff ffffffff 01000000
140006050  01000000 02000000 00000800 00000000
140006060  00000002 00000000 ffffffff ffffffff
140006070  01000000 00000000 00000000 00000000
140006080  75980000 00000000 00000000 00000000
140006090  00000000 00000000 00000000 00000000
1400060A0  00000000 00000000 00000000 00000000
1400060B0  00000000 00000000 00000000 00000000
1400060C0  00000000 00000000 00000000 00000000
1400060D0  00000000 00000000 00000000 00000000
1400060E0  00000000 00000000 00000000 00000000
1400060F0  00000000 00000000 00000000 00000000
140006100  00000000 00000000 00000000 00000000
140006110  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004398 -> 1400041B8 "p7"  38420040 01000000
140004458 -> 1400041D8 "P7"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

1400014B4  jmp 00000001400014BE
1400014B6  cmp rcx,r11
1400014B9  cmovl cx,r11w
1400014BE  mov word ptr [r14+r9*2],cx
1400014C3  inc r9
1400014C6  cmp r9,rbp
1400014C9  jb 0000000140001430
1400014CF  xor edi,edi
1400014D1  test ebp,ebp
1400014D3  jle 00000001400014F7
1400014D5  nop word ptr [rax+rax+0000000000000000h]
1400014E0  movsx edx,word ptr [r14+rdi*2]
1400014E5  lea rcx,[00000001400042ACh]
1400014EC  call 0000000140001010

1400016FE  movzx r10d,dx
140001702  mov rdx,qword ptr [rsp+0000000000001040h]
14000170A  movzx r9d,bx
14000170E  cmp r8,r13
140001711  jb 0000000140001670
140001717  mov r12d,r13d
14000171A  xor ebx,ebx
14000171C  test r12d,r12d
14000171F  jle 0000000140001747
140001721  nop dword ptr [rax]
140001725  nop word ptr [rax+rax+0000000000000000h]
140001730  movsx edx,word ptr [rdi+rbx*2]
140001734  lea rcx,[00000001400042ACh]
14000173B  call 0000000140001010

140001C69  add r8d,r8d
140001C6C  mov qword ptr [rsp+0000000000001048h],r8
140001C74  cmp r8d,r12d
140001C77  jle 0000000140001AF0
140001C7D  mov r13,qword ptr [rsp+38h]
140001C82  xor ebx,ebx
140001C84  jmp 0000000140001C90
140001C86  xor ebx,ebx
140001C88  test r12d,r12d
140001C8B  jle 0000000140001CAD
140001C8D  nop dword ptr [rax]
140001C90  movsxd rdx,ebx
140001C93  lea rcx,[00000001400042B8h]
140001C9A  mov r8d,dword ptr [rdi+rdx*4]
140001C9E  mov edx,dword ptr [rsi+rdx*4]
140001CA1  call 0000000140001010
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
 * variant: B4
 * binary_sha256: de2bd03ef092f63e7316c2528a71a47dbefb2a79b6d37af8f64324e79c6c2d44
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140006118;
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

// ---- 0x140001070 FUN_140001070 (size=163) ----

void FUN_140001070(void *param_1,size_t param_2,undefined2 *param_3)

{
  long lVar1;
  undefined1 auStack_58 [32];
  char *local_38;
  char local_30 [24];
  ulonglong local_18;
  
  local_18 = DAT_140006000 ^ (ulonglong)auStack_58;
  local_38 = (char *)0x0;
  if (param_2 - 1 < 0x17) {
    memcpy(local_30,param_1,param_2);
    local_30[param_2] = '\0';
    lVar1 = strtol(local_30,&local_38,10);
    if (((local_38 != local_30) && (*local_38 == '\0')) && (lVar1 + 0x8000U < 0x10000)) {
      *param_3 = (short)lVar1;
    }
  }
  FUN_140001dc0(local_18 ^ (ulonglong)auStack_58);
  return;
}

// ---- 0x140001120 FUN_140001120 (size=308) ----

void FUN_140001120(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  char cVar1;
  long lVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  size_t _Size;
  int iVar6;
  undefined1 auStack_88 [32];
  char *local_68;
  char local_60 [24];
  ulonglong local_48;
  
  local_48 = DAT_140006000 ^ (ulonglong)auStack_88;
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
        if (param_4 <= iVar6) break;
        local_68 = (char *)0x0;
        _Size = uVar5 - uVar4;
        if (0x16 < _Size - 1) break;
        memcpy(local_60,(void *)(param_1 + uVar4),_Size);
        local_60[_Size] = '\0';
        lVar2 = strtol(local_60,&local_68,10);
        if (((local_68 == local_60) || (*local_68 != '\0')) || (0xffff < lVar2 + 0x8000U)) break;
        lVar3 = (longlong)iVar6;
        iVar6 = iVar6 + 1;
        *(short *)(param_3 + lVar3 * 2) = (short)lVar2;
      }
      uVar4 = uVar5;
    } while (uVar5 < param_2);
  }
  FUN_140001dc0(local_48 ^ (ulonglong)auStack_88);
  return;
}

// ---- 0x140001260 FUN_140001260 (size=2891) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001260(int param_1,longlong param_2)

{
  void *pvVar1;
  void *pvVar2;
  int *piVar3;
  undefined8 *puVar4;
  ushort uVar5;
  undefined4 uVar6;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [12];
  undefined1 auVar11 [12];
  undefined1 auVar12 [12];
  undefined1 auVar13 [12];
  short sVar14;
  int iVar15;
  uint uVar16;
  void *pvVar17;
  FILE *_File;
  size_t sVar18;
  void *pvVar19;
  void *_Memory;
  int iVar20;
  int iVar21;
  longlong lVar22;
  char *_Str;
  uint uVar23;
  size_t sVar24;
  longlong lVar25;
  short sVar26;
  size_t sVar27;
  ulonglong uVar28;
  int iVar29;
  int iVar30;
  void *pvVar31;
  ulonglong uVar32;
  longlong lVar33;
  ulonglong uVar34;
  short sVar35;
  uint uVar36;
  void *pvVar37;
  short sVar38;
  longlong lVar39;
  longlong lVar40;
  short sVar41;
  int iVar42;
  double extraout_XMM0_Qb;
  undefined1 auVar43 [16];
  undefined1 auVar46 [16];
  undefined1 auVar49 [16];
  undefined1 auVar52 [16];
  undefined1 auStack_10c8 [32];
  int local_10a8;
  uint local_10a4;
  undefined8 local_10a0;
  short local_1098;
  void *local_1090;
  int aiStack_1088 [512];
  int aiStack_888 [512];
  char *local_88;
  ulonglong local_80 [2];
  ulonglong local_70;
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 auVar50 [16];
  undefined1 auVar51 [16];
  undefined1 auVar53 [16];
  undefined1 auVar54 [16];
  undefined2 uVar55;
  
  local_70 = DAT_140006000 ^ (ulonglong)auStack_10c8;
  if (param_1 < 2) {
    puts("ERR usage");
    goto LAB_140001cfd;
  }
  sVar24 = 0x1000;
  local_1090 = malloc(0x1000);
  if (local_1090 != (void *)0x0) {
    sVar27 = 0;
    pvVar19 = local_1090;
    do {
      pvVar17 = pvVar19;
      pvVar31 = local_1090;
      if (sVar27 == sVar24) {
        sVar24 = sVar24 * 2;
        pvVar17 = realloc(pvVar19,sVar24);
        pvVar31 = pvVar17;
        if (pvVar17 == (void *)0x0) {
          free(pvVar19);
          goto LAB_140001484;
        }
      }
      local_1090 = pvVar31;
      _File = (FILE *)__acrt_iob_func(0);
      sVar18 = fread((void *)(sVar27 + (longlong)pvVar17),1,sVar24 - sVar27,_File);
      sVar27 = sVar27 + sVar18;
      pvVar19 = pvVar17;
    } while (sVar18 != 0);
    if (pvVar17 != (void *)0x0) {
      lVar25 = *(longlong *)(param_2 + 8);
      lVar33 = 0;
      do {
        lVar22 = lVar33 + 1;
        if (*(char *)(lVar25 + lVar33) != (&DAT_140004298)[lVar33]) {
          lVar33 = 0;
          goto LAB_140001560;
        }
        lVar33 = lVar22;
      } while (lVar22 != 4);
      iVar29 = param_1 + -2;
      if (7 < param_1 - 3U) goto LAB_140001d8b;
      iVar42 = 0;
      if (0 < iVar29) {
        do {
          lVar25 = (longlong)iVar42;
          sVar24 = strlen(*(char **)(param_2 + 0x10 + lVar25 * 8));
          iVar15 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar25 * 8),sVar24,
                                 (undefined2 *)((longlong)local_80 + lVar25 * 2));
          if (iVar15 == 0) goto LAB_140001759;
          iVar42 = iVar42 + 1;
        } while (iVar42 < iVar29);
      }
      pvVar19 = malloc(200000);
      _Memory = malloc(200000);
      if ((pvVar19 == (void *)0x0) || (_Memory == (void *)0x0)) {
        free(pvVar17);
        free(pvVar19);
        goto LAB_140001d6e;
      }
      pvVar31 = pvVar19;
      iVar42 = FUN_140001120((longlong)pvVar17,sVar27,(longlong)pvVar19,100000);
      if (iVar42 < 0) {
        free(pvVar17);
        free(pvVar19);
        free(_Memory);
        _Str = "ERR input";
        goto LAB_140001d9b;
      }
      pvVar37 = (void *)0x0;
      if (iVar42 != 0) {
        do {
          lVar25 = 0;
          pvVar1 = (void *)0x0;
          if (0 < iVar29) {
            do {
              pvVar31 = pvVar1;
              if (pvVar31 <= pvVar37) {
                lVar25 = lVar25 + (longlong)
                                  *(short *)((longlong)pvVar19 +
                                            ((longlong)pvVar37 - (longlong)pvVar31) * 2) *
                                  (longlong)*(short *)((longlong)local_80 + (longlong)pvVar31 * 2);
              }
              uVar23 = (int)pvVar31 + 1;
              pvVar1 = (void *)(ulonglong)uVar23;
            } while ((int)uVar23 < iVar29);
          }
          lVar25 = lVar25 + 0x4000;
          if (lVar25 < 0) {
            lVar25 = -(0x7fff - lVar25 >> 0xf);
          }
          else {
            lVar25 = lVar25 >> 0xf;
          }
          if (lVar25 < 0x8000) {
            if (lVar25 < -0x8000) {
              lVar25 = 0x8000;
            }
          }
          else {
            lVar25 = 0x7fff;
          }
          *(short *)((longlong)_Memory + (longlong)pvVar37 * 2) = (short)lVar25;
          pvVar37 = (void *)((longlong)pvVar37 + 1);
        } while (pvVar37 < (void *)(longlong)iVar42);
      }
      uVar23 = 0;
      if (0 < iVar42) {
        do {
          FUN_140001010(&DAT_1400042ac,
                        (ulonglong)(uint)(int)*(short *)((longlong)_Memory + (ulonglong)uVar23 * 2),
                        pvVar31,pvVar37);
          uVar23 = uVar23 + 1;
        } while ((int)uVar23 < iVar42);
      }
      free(pvVar17);
      free(pvVar19);
      goto LAB_140001ccd;
    }
  }
LAB_140001484:
  puts("ERR mem");
  goto LAB_140001cfd;
  while (lVar33 = lVar22, lVar22 != 4) {
LAB_140001560:
    lVar22 = lVar33 + 1;
    if (*(char *)(lVar25 + lVar33) != (&DAT_1400042b0)[lVar33]) {
      lVar33 = 0;
      goto LAB_140001780;
    }
  }
  if (param_1 != 7) goto LAB_140001d8b;
  iVar29 = 0;
  do {
    lVar25 = (longlong)iVar29;
    sVar24 = strlen(*(char **)(param_2 + 0x10 + lVar25 * 8));
    iVar42 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar25 * 8),sVar24,
                           (undefined2 *)((longlong)&local_10a0 + lVar25 * 2));
    if (iVar42 == 0) goto LAB_140001759;
    iVar29 = iVar29 + 1;
  } while (iVar29 < 5);
  pvVar19 = malloc(200000);
  _Memory = malloc(200000);
  if ((pvVar19 == (void *)0x0) || (_Memory == (void *)0x0)) {
LAB_140001d5c:
    free(pvVar17);
    free(pvVar19);
LAB_140001d6e:
    free(_Memory);
    puts("ERR mem");
    goto LAB_140001cfd;
  }
  iVar29 = FUN_140001120((longlong)pvVar17,sVar27,(longlong)pvVar19,100000);
  if (iVar29 < 0) {
    free(pvVar17);
    free(pvVar19);
    free(_Memory);
    _Str = "ERR input";
    goto LAB_140001d9b;
  }
  uVar28 = 0;
  uVar32 = 0;
  if (iVar29 != 0) {
    local_80[0] = (ulonglong)local_10a0._4_2_;
    local_88 = (char *)(longlong)local_10a0._2_2_;
    sVar14 = 0;
    sVar41 = 0;
    sVar26 = 0;
    do {
      sVar38 = sVar14;
      uVar5 = *(ushort *)((longlong)pvVar19 + uVar32 * 2);
      sVar35 = (short)uVar28;
      lVar25 = (longlong)local_1098 * (longlong)sVar26 +
               (((longlong)(short)uVar5 * local_80[0] -
                (longlong)sVar38 * (longlong)(short)local_10a0) -
               (longlong)sVar41 * (longlong)local_88) +
               (longlong)sVar35 * (longlong)local_10a0._6_2_ + 0x4000;
      if (lVar25 < 0) {
        lVar25 = -(0x7fff - lVar25 >> 0xf);
      }
      else {
        lVar25 = lVar25 >> 0xf;
      }
      if (lVar25 < 0x8000) {
        if (lVar25 < -0x8000) {
          lVar25 = 0x8000;
        }
      }
      else {
        lVar25 = 0x7fff;
      }
      *(short *)((longlong)_Memory + uVar32 * 2) = (short)lVar25;
      uVar32 = uVar32 + 1;
      uVar28 = (ulonglong)uVar5;
      sVar14 = (short)lVar25;
      sVar41 = sVar38;
      sVar26 = sVar35;
    } while (uVar32 < (ulonglong)(longlong)iVar29);
  }
  uVar34 = 0;
  pvVar17 = local_1090;
  if (0 < iVar29) {
    do {
      FUN_140001010(&DAT_1400042ac,(ulonglong)(uint)(int)*(short *)((longlong)_Memory + uVar34 * 2),
                    uVar32,uVar28);
      uVar23 = (int)uVar34 + 1;
      uVar34 = (ulonglong)uVar23;
      pvVar17 = local_1090;
    } while ((int)uVar23 < iVar29);
  }
LAB_140001cbb:
  free(pvVar17);
  free(pvVar19);
LAB_140001ccd:
  free(_Memory);
  goto LAB_140001cfd;
LAB_140001759:
  free(pvVar17);
  _Str = "ERR input";
  goto LAB_140001d9b;
  while (lVar33 = lVar22, lVar22 != 4) {
LAB_140001780:
    lVar22 = lVar33 + 1;
    if (*(char *)(lVar25 + lVar33) != (&DAT_1400042b4)[lVar33]) goto LAB_140001d8b;
  }
  local_88 = (char *)0x0;
  if (param_1 == 3) {
    uVar23 = strtol(*(char **)(param_2 + 0x10),&local_88,10);
    uVar32 = (ulonglong)(int)uVar23;
    local_10a4 = uVar23;
    if ((((local_88 != *(char **)(param_2 + 0x10)) && (*local_88 == '\0')) && (uVar23 - 2 < 0x3ff))
       && ((uVar23 & uVar23 - 1) == 0)) {
      local_80[0] = 2;
      auVar7._8_8_ = 0;
      auVar7._0_8_ = uVar32;
      sVar24 = SUB168(ZEXT816(2) * auVar7,0);
      if (SUB168(ZEXT816(2) * auVar7,8) != 0) {
        sVar24 = 0xffffffffffffffff;
      }
      local_10a0 = malloc(sVar24);
      auVar8._8_8_ = 0;
      auVar8._0_8_ = uVar32;
      sVar24 = SUB168(ZEXT816(4) * auVar8,0);
      if (SUB168(ZEXT816(4) * auVar8,8) != 0) {
        sVar24 = 0xffffffffffffffff;
      }
      pvVar19 = malloc(sVar24);
      auVar9._8_8_ = 0;
      auVar9._0_8_ = uVar32;
      sVar24 = SUB168(ZEXT816(4) * auVar9,0);
      if (SUB168(ZEXT816(4) * auVar9,8) != 0) {
        sVar24 = 0xffffffffffffffff;
      }
      _Memory = malloc(sVar24);
      pvVar31 = local_10a0;
      if (((local_10a0 == (void *)0x0) || (pvVar19 == (void *)0x0)) || (_Memory == (void *)0x0)) {
        free(pvVar17);
        pvVar17 = pvVar31;
        goto LAB_140001d5c;
      }
      uVar16 = FUN_140001120((longlong)pvVar17,sVar27,(longlong)local_10a0,uVar23);
      if (((int)uVar16 < 0) || (uVar16 != uVar23)) {
        free(pvVar17);
        free(pvVar31);
        free(pvVar19);
        free(_Memory);
        puts("ERR input");
        goto LAB_140001cfd;
      }
      uVar28 = 0;
      if (0 < (int)uVar23 / 2) {
        do {
          FUN_140002990((ulonglong)
                        (((double)(int)uVar28 * -6.283185307179586) / (double)(int)uVar23));
          iVar29 = llround(extraout_XMM0_Qb * 32768.0);
          aiStack_888[uVar28] = iVar29;
          iVar29 = llround();
          aiStack_1088[uVar28] = iVar29;
          uVar16 = (int)uVar28 + 1;
          uVar28 = (ulonglong)uVar16;
        } while ((int)uVar16 < (int)uVar23 / 2);
      }
      if ((int)uVar23 < 1) {
LAB_140001a80:
        uVar28 = 0;
        if (0 < (int)uVar23) goto LAB_140001a8b;
      }
      else {
        iVar15 = 0;
        iVar42 = 0;
        iVar29 = iVar15;
        if (0xf < uVar23) {
          lVar25 = (longlong)(int)(uVar23 - 1);
          pvVar37 = (void *)((longlong)pvVar31 + lVar25 * 2);
          pvVar1 = (void *)((longlong)_Memory + lVar25 * 4);
          iVar29 = iVar42;
          if (((pvVar37 < _Memory) || (pvVar1 < pvVar31)) &&
             (((pvVar2 = (void *)((longlong)pvVar19 + lVar25 * 4), pvVar2 < _Memory ||
               (pvVar1 < pvVar19)) && ((pvVar37 < pvVar19 || (pvVar2 < pvVar31)))))) {
            uVar16 = uVar23 & 0x8000000f;
            if ((int)uVar16 < 0) {
              uVar16 = (uVar16 - 1 | 0xfffffff0) + 1;
            }
            do {
              lVar25 = (longlong)iVar15;
              iVar15 = iVar15 + 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar45._8_4_ = 0;
              auVar45._0_8_ = uVar28;
              auVar45._12_2_ = uVar55;
              auVar45._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar44._12_4_ = auVar45._12_4_;
              auVar44._8_2_ = 0;
              auVar44._0_8_ = uVar28;
              auVar44._10_2_ = uVar55;
              auVar43._10_6_ = auVar44._10_6_;
              auVar43._8_2_ = uVar55;
              auVar43._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar10._4_8_ = auVar43._8_8_;
              auVar10._2_2_ = uVar55;
              auVar10._0_2_ = uVar55;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar10._0_4_ >> 0x10;
              piVar3[2] = auVar43._8_4_ >> 0x10;
              piVar3[3] = auVar44._12_4_ >> 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2 + 8);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar48._8_4_ = 0;
              auVar48._0_8_ = uVar28;
              auVar48._12_2_ = uVar55;
              auVar48._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar47._12_4_ = auVar48._12_4_;
              auVar47._8_2_ = 0;
              auVar47._0_8_ = uVar28;
              auVar47._10_2_ = uVar55;
              auVar46._10_6_ = auVar47._10_6_;
              auVar46._8_2_ = uVar55;
              auVar46._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar11._4_8_ = auVar46._8_8_;
              auVar11._2_2_ = uVar55;
              auVar11._0_2_ = uVar55;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4 + 0x10);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar11._0_4_ >> 0x10;
              piVar3[2] = auVar46._8_4_ >> 0x10;
              piVar3[3] = auVar47._12_4_ >> 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2 + 0x10);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar51._8_4_ = 0;
              auVar51._0_8_ = uVar28;
              auVar51._12_2_ = uVar55;
              auVar51._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar50._12_4_ = auVar51._12_4_;
              auVar50._8_2_ = 0;
              auVar50._0_8_ = uVar28;
              auVar50._10_2_ = uVar55;
              auVar49._10_6_ = auVar50._10_6_;
              auVar49._8_2_ = uVar55;
              auVar49._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar12._4_8_ = auVar49._8_8_;
              auVar12._2_2_ = uVar55;
              auVar12._0_2_ = uVar55;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4 + 0x20);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar12._0_4_ >> 0x10;
              piVar3[2] = auVar49._8_4_ >> 0x10;
              piVar3[3] = auVar50._12_4_ >> 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2 + 0x18);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar54._8_4_ = 0;
              auVar54._0_8_ = uVar28;
              auVar54._12_2_ = uVar55;
              auVar54._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar53._12_4_ = auVar54._12_4_;
              auVar53._8_2_ = 0;
              auVar53._0_8_ = uVar28;
              auVar53._10_2_ = uVar55;
              auVar52._10_6_ = auVar53._10_6_;
              auVar52._8_2_ = uVar55;
              auVar52._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar13._4_8_ = auVar52._8_8_;
              auVar13._2_2_ = uVar55;
              auVar13._0_2_ = uVar55;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4 + 0x10);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4 + 0x20);
              *puVar4 = 0;
              puVar4[1] = 0;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4 + 0x30);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar13._0_4_ >> 0x10;
              piVar3[2] = auVar52._8_4_ >> 0x10;
              piVar3[3] = auVar53._12_4_ >> 0x10;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4 + 0x30);
              *puVar4 = 0;
              puVar4[1] = 0;
            } while (iVar15 < (int)(uVar23 - uVar16));
            iVar29 = iVar15;
            if ((int)uVar23 <= iVar15) goto LAB_140001a80;
          }
        }
        do {
          lVar25 = (longlong)iVar29;
          iVar29 = iVar29 + 1;
          *(int *)((longlong)pvVar19 + lVar25 * 4) = (int)*(short *)((longlong)pvVar31 + lVar25 * 2)
          ;
          *(undefined4 *)((longlong)_Memory + lVar25 * 4) = 0;
        } while (iVar29 < (int)uVar23);
LAB_140001a8b:
        uVar28 = 0;
        iVar29 = 0;
        do {
          uVar36 = (uint)uVar28;
          uVar16 = uVar23;
          if (iVar29 < (int)uVar36) {
            lVar33 = (longlong)iVar29;
            lVar25 = (longlong)(int)uVar36;
            uVar6 = *(undefined4 *)((longlong)pvVar19 + lVar33 * 4);
            *(undefined4 *)((longlong)pvVar19 + lVar33 * 4) =
                 *(undefined4 *)((longlong)pvVar19 + lVar25 * 4);
            *(undefined4 *)((longlong)pvVar19 + lVar25 * 4) = uVar6;
            uVar6 = *(undefined4 *)((longlong)_Memory + lVar33 * 4);
            *(undefined4 *)((longlong)_Memory + lVar33 * 4) =
                 *(undefined4 *)((longlong)_Memory + lVar25 * 4);
            *(undefined4 *)((longlong)_Memory + lVar25 * 4) = uVar6;
          }
          while ((uVar16 = (int)uVar16 >> 1, uVar16 != 0 &&
                 (uVar36 = (uint)uVar28, (uVar36 & uVar16) != 0))) {
            uVar36 = uVar36 ^ uVar16;
            uVar28 = (ulonglong)uVar36;
          }
          uVar28 = (ulonglong)(uVar36 ^ uVar16);
          iVar29 = iVar29 + 1;
        } while (iVar29 < (int)uVar23);
      }
      if ((int)uVar23 < 2) {
        iVar29 = 0;
        if (0 < (int)uVar23) goto LAB_140001c90;
      }
      else {
        uVar34 = 2;
        do {
          iVar42 = (int)uVar34 >> 1;
          iVar29 = 0;
          local_10a8 = (int)((longlong)
                             ((ulonglong)(uint)((int)uVar32 >> 0x1f) << 0x20 | uVar32 & 0xffffffff)
                            / (longlong)(int)uVar34);
          do {
            uVar28 = 0;
            if (0 < iVar42) {
              do {
                iVar15 = (int)uVar28;
                lVar40 = (longlong)(iVar29 + iVar42 + iVar15);
                lVar33 = (longlong)*(int *)((longlong)_Memory + lVar40 * 4);
                lVar22 = (longlong)*(int *)((longlong)pvVar19 + lVar40 * 4);
                lVar25 = (aiStack_888[local_10a8 * iVar15] * lVar22 -
                         aiStack_1088[local_10a8 * iVar15] * lVar33) + 0x4000;
                if (lVar25 < 0) {
                  iVar21 = -(int)(0x7fff - lVar25 >> 0xf);
                }
                else {
                  iVar21 = (int)(lVar25 >> 0xf);
                }
                lVar25 = aiStack_888[local_10a8 * iVar15] * lVar33 + 0x4000 +
                         aiStack_1088[local_10a8 * iVar15] * lVar22;
                if (lVar25 < 0) {
                  iVar20 = -(int)(0x7fff - lVar25 >> 0xf);
                }
                else {
                  iVar20 = (int)(lVar25 >> 0xf);
                }
                lVar39 = (longlong)(iVar15 + iVar29);
                lVar22 = (longlong)*(int *)((longlong)pvVar19 + lVar39 * 4);
                lVar33 = (longlong)*(int *)((longlong)_Memory + lVar39 * 4);
                lVar25 = iVar21 + lVar22;
                if (lVar25 < 0) {
                  iVar30 = -(int)(1 - lVar25 >> 1);
                }
                else {
                  iVar30 = (int)(lVar25 >> 1);
                }
                *(int *)((longlong)pvVar19 + lVar39 * 4) = iVar30;
                lVar25 = iVar20 + lVar33;
                if (lVar25 < 0) {
                  iVar30 = -(int)(1 - lVar25 >> 1);
                }
                else {
                  iVar30 = (int)(lVar25 >> 1);
                }
                lVar22 = lVar22 - iVar21;
                *(int *)((longlong)_Memory + lVar39 * 4) = iVar30;
                if (lVar22 < 0) {
                  iVar21 = -(int)(1 - lVar22 >> 1);
                }
                else {
                  iVar21 = (int)(lVar22 >> 1);
                }
                lVar33 = lVar33 - iVar20;
                *(int *)((longlong)pvVar19 + lVar40 * 4) = iVar21;
                if (lVar33 < 0) {
                  iVar21 = -(int)(1 - lVar33 >> 1);
                }
                else {
                  iVar21 = (int)(lVar33 >> 1);
                }
                uVar28 = (ulonglong)(iVar15 + 1U);
                *(int *)((longlong)_Memory + lVar40 * 4) = iVar21;
                uVar34 = local_80[0];
              } while ((int)(iVar15 + 1U) < iVar42);
            }
            iVar29 = iVar29 + (int)uVar34;
          } while (iVar29 < (int)local_10a4);
          uVar32 = (ulonglong)local_10a4;
          uVar23 = (int)uVar34 * 2;
          uVar34 = (ulonglong)uVar23;
          local_80[0] = uVar34;
        } while ((int)uVar23 <= (int)local_10a4);
        iVar29 = 0;
        pvVar17 = local_1090;
LAB_140001c90:
        do {
          FUN_140001010("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar19 + (longlong)iVar29 * 4),
                        (ulonglong)*(uint *)((longlong)_Memory + (longlong)iVar29 * 4),uVar28);
          iVar29 = iVar29 + 1;
        } while (iVar29 < (int)uVar32);
      }
      free(pvVar17);
      pvVar17 = local_10a0;
      goto LAB_140001cbb;
    }
  }
LAB_140001d8b:
  free(pvVar17);
  _Str = "ERR usage";
LAB_140001d9b:
  puts(_Str);
LAB_140001cfd:
  FUN_140001dc0(local_70 ^ (ulonglong)auStack_10c8);
  return;
}

// ---- 0x140001DC0 FUN_140001dc0 (size=30) ----

void FUN_140001dc0(longlong param_1)

{
  if ((param_1 == DAT_140006000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001de0();
  return;
}

// ---- 0x140001DE0 FUN_140001de0 (size=8) ----

void FUN_140001de0(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001DF0 FUN_140001df0 (size=182) ----

void FUN_140001df0(void)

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
  uVar5 = FUN_14000237c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002370();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400024bc();
    atexit(FUN_140002500);
    uVar7 = FUN_140002374();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002384();
      bVar2 = FUN_1400023c8();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002370);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002370();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002394();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002370();
      uVar5 = thunk_FUN_140002370();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400023e4(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001EB0 FUN_140001eb0 (size=16) ----

undefined8 FUN_140001eb0(void)

{
  FUN_1400023ac();
  return 0;
}

// ---- 0x140001EC0 FUN_140001ec0 (size=25) ----

void FUN_140001ec0(void)

{
  ulonglong uVar1;
  
  FUN_140002448();
  uVar1 = FUN_140002370();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001EDC FUN_140001edc (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_140001edc(void)

{
  longlong lVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  uint *puVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = FUN_1400020b0(1);
  if ((char)uVar5 == '\0') {
    FUN_1400023e4(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_140006090 != 1) {
      if (DAT_140006090 == 0) {
        DAT_140006090 = 1;
        iVar4 = _initterm_e(&DAT_1400041f8,&DAT_140004210);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041e0,&DAT_1400041f0);
        DAT_140006090 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_1400023d4();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002178((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_1400023dc();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002178((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_140001260(*puVar8,lVar1);
      bVar3 = FUN_1400023f4();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_140002048;
    }
  }
  FUN_1400023e4(7);
LAB_140002048:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002060 entry (size=18) ----

void entry(void)

{
  FUN_1400022b4();
  FUN_140001edc();
  return;
}

// ---- 0x140002074 __scrt_acquire_startup_lock (size=57) ----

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
LAB_1400020a2:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140006098 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140006098;
        pvVar1 = DAT_140006098;
      }
      DAT_140006098 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_1400020a2;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x1400020B0 FUN_1400020b0 (size=58) ----

longlong FUN_1400020b0(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400060a0 = 1;
  }
  FUN_14000253c();
  cVar1 = FUN_140002394();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002394();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002394();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400020EC __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400060a1 == '\0') {
    if (1 < param_1) {
      FUN_1400023e4(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400060a8 = 0xffffffffffffffff;
      uRam00000001400060b0 = 0xffffffffffffffff;
      _DAT_1400060b8 = 0xffffffffffffffff;
      _DAT_1400060c0 = 0xffffffffffffffff;
      uRam00000001400060c8 = 0xffffffffffffffff;
      _DAT_1400060d0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400060a8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400060c0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400060a1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002178 FUN_140002178 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002205) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002178(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002e0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400021ee;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400021ee:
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

// ---- 0x140002210 __scrt_release_startup_lock (size=36) ----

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
    DAT_140006098 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002234 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400060a0 == '\0') || (param_2 == '\0')) {
    FUN_140002394();
    FUN_140002394();
  }
  return 1;
}

// ---- 0x140002260 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400060a8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400060a8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x14000229C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400022B4 FUN_1400022b4 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400022b4(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140006000 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140006000 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140006000 == 0x2b992ddfa232) {
      DAT_140006000 = 0x2b992ddfa233;
    }
  }
  _DAT_140006040 = ~DAT_140006000;
  return;
}

// ---- 0x140002370 FUN_140002370 (size=3) ----

undefined8 FUN_140002370(void)

{
  return 0;
}

// ---- 0x140002374 FUN_140002374 (size=6) ----

undefined8 FUN_140002374(void)

{
  return 1;
}

// ---- 0x14000237C FUN_14000237c (size=6) ----

undefined8 FUN_14000237c(void)

{
  return 0x4000;
}

// ---- 0x140002384 FUN_140002384 (size=14) ----

void FUN_140002384(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000238b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400060e0);
  return;
}

// ---- 0x140002394 FUN_140002394 (size=3) ----

undefined1 FUN_140002394(void)

{
  return 1;
}

// ---- 0x1400023A0 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400023A4 FUN_1400023a4 (size=8) ----

undefined * FUN_1400023a4(void)

{
  return &DAT_1400060f0;
}

// ---- 0x1400023AC FUN_1400023ac (size=27) ----

void FUN_1400023ac(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400023a4();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400023C8 FUN_1400023c8 (size=12) ----

bool FUN_1400023c8(void)

{
  return DAT_14000604c == 0;
}

// ---- 0x1400023D4 FUN_1400023d4 (size=8) ----

undefined * FUN_1400023d4(void)

{
  return &DAT_140006110;
}

// ---- 0x1400023DC FUN_1400023dc (size=8) ----

undefined * FUN_1400023dc(void)

{
  return &DAT_140006108;
}

// ---- 0x1400023E4 FUN_1400023e4 (size=5) ----

void FUN_1400023e4(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400023F4 FUN_1400023f4 (size=82) ----

bool FUN_1400023f4(void)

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

// ---- 0x140002448 FUN_140002448 (size=14) ----

void FUN_140002448(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000244f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002460);
  return;
}

// ---- 0x140002460 FUN_140002460 (size=90) ----

undefined8 FUN_140002460(undefined8 *param_1)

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

// ---- 0x1400024BC FUN_1400024bc (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400024bc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004808; puVar1 < &DAT_140004808; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002500 FUN_140002500 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002500(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004818; puVar1 < &DAT_140004818; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000253C FUN_14000253c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002627) */
/* WARNING: Removing unreachable block (ram,0x000140002617) */
/* WARNING: Removing unreachable block (ram,0x0001400025f2) */
/* WARNING: Removing unreachable block (ram,0x000140002576) */
/* WARNING: Removing unreachable block (ram,0x000140002554) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14000253c(void)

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
    _DAT_140006058 = 0x8000;
    _DAT_140006060 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400060fc = DAT_1400060fc | 1;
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
      DAT_1400060fc = DAT_1400060fc | 2;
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
  DAT_140006050 = 1;
  DAT_140006054 = 2;
  uVar7 = DAT_140006068 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    DAT_140006050 = 2;
    DAT_140006054 = 6;
    uVar7 = DAT_140006068 & 0xffffffffffffffee;
  }
  DAT_140006068 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      DAT_140006050 = 3;
      uVar5 = DAT_140006054 | 8;
      uVar7 = DAT_140006068;
      if ((uVar11 & 0x20) != 0) {
        DAT_140006050 = 5;
        uVar5 = DAT_140006054 | 0x28;
        uVar7 = DAT_140006068 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140006054 = DAT_140006054 | 0x68;
          DAT_140006050 = 6;
          uVar5 = DAT_140006054;
          uVar7 = DAT_140006068 & 0xffffffffffffffd9;
        }
      }
      DAT_140006068 = uVar7;
      DAT_140006054 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140006068 = DAT_140006068 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140006100 = uVar8 & 0x400ff;
        DAT_140006068 = DAT_140006068 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140006100) {
          DAT_140006068 = DAT_140006068 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140006068 = DAT_140006068 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400027D8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140006070 != 0;
}

// ---- 0x14000288C FUN_14000288c (size=29) ----

undefined8 FUN_14000288c(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_1400028ac(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x1400028AC FUN_1400028ac (size=99) ----

void FUN_1400028ac(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_140001dc0(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140002920 __chkstk (size=78) ----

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

// ---- 0x140002970 FUN_140002970 (size=18) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002970(void)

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
  if (1 < DAT_140006050) {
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
          FUN_1400036e0(adStack_140 + uVar13,(double *)(aauStack_100[0] + uVar13 * 8));
        }
        uVar9 = (uint)uVar13 + 1;
        uVar13 = (ulonglong)uVar9;
      } while ((int)uVar9 < 2);
    }
    return;
  }
  FUN_1400029e0(dVar12);
  return;
}

// ---- 0x140002990 FUN_140002990 (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002990(ulonglong param_1)

{
  if (7.450580596923828e-09 <= (double)(param_1 & (ulonglong)DAT_1400042d0)) {
    FUN_140002970();
    return;
  }
  return;
}

// ---- 0x1400029E0 FUN_1400029e0 (size=1659) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400029e0(double param_1)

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
        FUN_1400036e0((double *)(local_140[0] + uVar14 * 8),(double *)(local_100[0] + uVar14 * 8));
      }
      uVar9 = (uint)uVar14 + 1;
      uVar14 = (ulonglong)uVar9;
    } while ((int)uVar9 < 2);
  }
  return;
}

// ---- 0x140003060 FUN_140003060 (size=1662) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140003060(double param_1)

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
        FUN_1400036e0(local_140 + uVar13,(double *)(local_100[0] + uVar13 * 8));
      }
      uVar10 = (uint)uVar13 + 1;
      uVar13 = (ulonglong)uVar10;
    } while ((int)uVar10 < 2);
  }
  return;
}

// ---- 0x1400036E0 FUN_1400036e0 (size=110) ----

undefined8 FUN_1400036e0(double *param_1,double *param_2)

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

// ---- 0x140003770 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003770. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003796 FUN_140003796 (size=29) ----

void FUN_140003796(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400037B4 FUN_1400037b4 (size=23) ----

bool FUN_1400037b4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
