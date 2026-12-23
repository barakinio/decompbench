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
- Decompiler track: `ida`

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

// ---- 0x140001070 sub_140001070 (size=163) ----
__int64 __fastcall sub_140001070(void *Src, size_t Size, _WORD *a3)
{
  int v5; // eax
  char *EndPtr; // [rsp+20h] [rbp-38h] BYREF
  char String[24]; // [rsp+28h] [rbp-30h] BYREF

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

// ---- 0x140001120 sub_140001120 (size=308) ----
__int64 __fastcall sub_140001120(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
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
  char *EndPtr; // [rsp+20h] [rbp-68h] BYREF
  char String[24]; // [rsp+28h] [rbp-60h] BYREF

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

// ---- 0x140001260 main (size=2891) ----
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
  char *v29; // rcx
  const char *v30; // rcx
  char *v31; // rcx
  __int64 v32; // rcx
  char v33; // al
  int v34; // esi
  size_t v35; // rax
  char *v36; // rsi
  char *v37; // rax
  char *v38; // rdi
  int v39; // eax
  int v40; // r12d
  __int16 v41; // r9
  __int16 v42; // bp
  __int16 v43; // r10
  __int16 v44; // r14
  unsigned __int64 v45; // r8
  unsigned __int64 v46; // r13
  __int64 v47; // rax
  char *v48; // rdx
  __int64 v49; // r12
  __int16 v50; // bx
  __int64 v51; // rdx
  __int64 v52; // rdx
  __int64 k; // rbx
  void *v54; // rcx
  void *v55; // rcx
  __int64 v56; // rcx
  char v57; // al
  int v58; // eax
  unsigned __int64 v59; // r12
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
  __int64 v82; // r8
  int v83; // r13d
  int v84; // eax
  int v85; // r12d
  int v86; // ecx
  int v87; // eax
  int v88; // r9d
  int v89; // eax
  __int64 v90; // r11
  __int64 v91; // rbx
  __int64 v92; // rbp
  __int64 v93; // rcx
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
  int v111; // ebx
  int v112; // [rsp+20h] [rbp-10A8h]
  int v113; // [rsp+24h] [rbp-10A4h]
  void *Block; // [rsp+28h] [rbp-10A0h] BYREF
  __int16 v115; // [rsp+30h] [rbp-1098h]
  char *v116; // [rsp+38h] [rbp-1090h]
  _DWORD v117[1024]; // [rsp+40h] [rbp-1088h]
  char *EndPtr; // [rsp+1040h] [rbp-88h] BYREF
  _QWORD v119[2]; // [rsp+1048h] [rbp-80h] BYREF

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
          v32 = 0;
          do
          {
            v33 = v12[v32++];
            if ( v33 != aIir[v32 - 1] )
            {
              v56 = 0;
              while ( 1 )
              {
                v57 = v12[v56++];
                if ( v57 != aFft[v56 - 1] )
                  goto LABEL_135;
                if ( v56 == 4 )
                {
                  EndPtr = nullptr;
                  if ( argc != 3 )
                    goto LABEL_135;
                  v58 = strtol(argv[2], &EndPtr, 10);
                  v59 = v58;
                  v113 = v58;
                  if ( EndPtr == argv[2] )
                    goto LABEL_135;
                  if ( *EndPtr != 0 )
                    goto LABEL_135;
                  if ( (unsigned int)(v58 - 2) > 0x3FE )
                    goto LABEL_135;
                  v60 = v58 - 1;
                  if ( ((v58 - 1) & v58) != 0 )
                    goto LABEL_135;
                  v119[0] = 2;
                  Block = malloc(saturated_mul(v58, 2u));
                  v36 = (char *)malloc(saturated_mul(v59, 4u));
                  v61 = (char *)malloc(saturated_mul(v59, 4u));
                  v62 = (char *)Block;
                  v38 = v61;
                  if ( Block != nullptr && v36 != nullptr && v61 != nullptr )
                  {
                    v63 = sub_140001120((__int64)v7, v8, (__int64)Block, v59);
                    if ( v63 >= 0 && v63 == (_DWORD)v59 )
                    {
                      for ( i = 0; (int)i < (int)v59 / 2; i = (unsigned int)(i + 1) )
                      {
                        v65.m128d_f64[0] = _libm_sse2_sincos_();
                        v66 = v65.m128d_f64[0];
                        v117[i + 512] = llround(_mm_shuffle_pd(v65, v65, 1).m128d_f64[0] * 32768.0);
                        v117[i] = llround(v66 * 32768.0);
                      }
                      v67 = 0;
                      if ( (unsigned int)v59 < 0x10 )
                        goto LABEL_139;
                      v68 = &v62[2 * v60];
                      v69 = &v38[4 * v60];
                      if ( v38 <= v68 && v69 >= v62 )
                        goto LABEL_139;
                      v70 = &v36[4 * v60];
                      if ( v38 <= v70 && v69 >= v36 )
                        goto LABEL_139;
                      if ( v36 <= v68 && v70 >= v62 )
                        goto LABEL_139;
                      do
                      {
                        v71 = v67;
                        v67 += 16;
                        v72 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71]);
                        *(__m128i *)&v36[4 * v71] = _mm_srai_epi32(_mm_unpacklo_epi16(v72, v72), 0x10u);
                        v73 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 8]);
                        *(__m128i *)&v36[4 * v71 + 16] = _mm_srai_epi32(_mm_unpacklo_epi16(v73, v73), 0x10u);
                        v74 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 16]);
                        *(__m128i *)&v36[4 * v71 + 32] = _mm_srai_epi32(_mm_unpacklo_epi16(v74, v74), 0x10u);
                        v75 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 24]);
                        *(__m128i *)&v38[4 * v71] = (__m128i)0LL;
                        *(__m128i *)&v38[4 * v71 + 16] = (__m128i)0LL;
                        *(__m128i *)&v38[4 * v71 + 32] = (__m128i)0LL;
                        *(__m128i *)&v36[4 * v71 + 48] = _mm_srai_epi32(_mm_unpacklo_epi16(v75, v75), 0x10u);
                        *(__m128i *)&v38[4 * v71 + 48] = (__m128i)0LL;
                      }
                      while ( v67 < (int)(v59 - (v59 & 0xF)) );
                      if ( v67 >= (int)v59 )
                      {
                        v77 = 0;
                        v78 = 0;
                      }
                      else
                      {
LABEL_139:
                        do
                        {
                          v76 = v67++;
                          *(_DWORD *)&v36[4 * v76] = *(__int16 *)&v62[2 * v76];
                          *(_DWORD *)&v38[4 * v76] = 0;
                        }
                        while ( v67 < (int)v59 );
                        v77 = 0;
                        v78 = 0;
                      }
                      do
                      {
                        if ( v78 < v77 )
                        {
                          v79 = *(_DWORD *)&v36[4 * v78];
                          *(_DWORD *)&v36[4 * v78] = *(_DWORD *)&v36[4 * v77];
                          *(_DWORD *)&v36[4 * v77] = v79;
                          v80 = *(_DWORD *)&v38[4 * v78];
                          *(_DWORD *)&v38[4 * v78] = *(_DWORD *)&v38[4 * v77];
                          *(_DWORD *)&v38[4 * v77] = v80;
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
                      LODWORD(v82) = 2;
                      do
                      {
                        v83 = (int)v82 >> 1;
                        v84 = (int)v59 / (int)v82;
                        v85 = 0;
                        v86 = v84;
                        v112 = v84;
                        v87 = v113;
                        do
                        {
                          v88 = 0;
                          if ( v83 > 0 )
                          {
                            v89 = v85 + v83;
                            do
                            {
                              v90 = v88 + v89;
                              v91 = *(int *)&v38[4 * v90];
                              v92 = *(int *)&v36[4 * v90];
                              v93 = v88 * v86;
                              v94 = v92 * (int)v117[v93 + 512] - v91 * (int)v117[v93] + 0x4000;
                              if ( v94 < 0 )
                                v95 = -((0x7FFF - v94) >> 15);
                              else
                                v95 = v94 >> 15;
                              v96 = v92 * (int)v117[v93] + v91 * (int)v117[v93 + 512] + 0x4000;
                              if ( v96 < 0 )
                                v97 = -((0x7FFF - v96) >> 15);
                              else
                                v97 = v96 >> 15;
                              v98 = v88 + v85;
                              v99 = (int)v95;
                              v100 = *(int *)&v36[4 * v98];
                              v101 = *(int *)&v38[4 * v98];
                              v102 = v99 + v100;
                              if ( v99 + v100 < 0 )
                                v103 = -((1 - v102) >> 1);
                              else
                                v103 = v102 >> 1;
                              v104 = (int)v97;
                              *(_DWORD *)&v36[4 * v98] = v103;
                              v105 = (int)v97 + v101;
                              if ( v105 < 0 )
                                v106 = -((1 - v105) >> 1);
                              else
                                v106 = v105 >> 1;
                              v107 = v100 - v99;
                              *(_DWORD *)&v38[4 * v98] = v106;
                              if ( v107 < 0 )
                                v108 = -((1 - v107) >> 1);
                              else
                                v108 = v107 >> 1;
                              v109 = v101 - (int)v97;
                              *(_DWORD *)&v36[4 * v90] = v108;
                              if ( v101 - v104 < 0 )
                                v110 = -((1 - v109) >> 1);
                              else
                                v110 = v109 >> 1;
                              ++v88;
                              *(_DWORD *)&v38[4 * v90] = v110;
                              v86 = v112;
                              v89 = v85 + v83;
                            }
                            while ( v88 < v83 );
                            v87 = v113;
                            LODWORD(v82) = v119[0];
                          }
                          v85 += v82;
                        }
                        while ( v85 < v87 );
                        LODWORD(v59) = v113;
                        v82 = (unsigned int)(2 * v82);
                        v119[0] = v82;
                      }
                      while ( (int)v82 <= v113 );
                      v111 = 0;
                      do
                      {
                        sub_140001010("%d %d\n", *(_DWORD *)&v36[4 * v111], *(_DWORD *)&v38[4 * v111]);
                        ++v111;
                      }
                      while ( v111 < v113 );
                      free(v116);
                      v54 = Block;
LABEL_129:
                      free(v54);
                      free(v36);
                      v29 = v38;
LABEL_130:
                      free(v29);
                      return 0;
                    }
                    else
                    {
                      free(v7);
                      free(Block);
                      free(v36);
                      free(v38);
                      puts("ERR input");
                      return 2;
                    }
                  }
                  else
                  {
                    free(v7);
                    v55 = Block;
LABEL_133:
                    free(v55);
                    free(v36);
                    v31 = v38;
LABEL_134:
                    free(v31);
                    puts("ERR mem");
                    return 3;
                  }
                }
              }
            }
          }
          while ( v32 != 4 );
          if ( argc != 7 )
            goto LABEL_135;
          v34 = 0;
          while ( 1 )
          {
            v35 = strlen(argv[v34 + 2]);
            if ( (unsigned int)sub_140001070((void *)argv[v34 + 2], v35, (_WORD *)&Block + v34) == 0 )
              goto LABEL_66;
            if ( ++v34 >= 5 )
            {
              v36 = (char *)malloc(0x30D40u);
              v37 = (char *)malloc(0x30D40u);
              v38 = v37;
              if ( v36 == nullptr || v37 == nullptr )
              {
                v55 = v7;
                goto LABEL_133;
              }
              v39 = sub_140001120((__int64)v7, v8, (__int64)v36, 100000);
              v40 = v39;
              if ( v39 < 0 )
              {
                free(v7);
                free(v36);
                free(v38);
                v30 = "ERR input";
                goto LABEL_136;
              }
              v41 = 0;
              v42 = 0;
              v43 = 0;
              v44 = 0;
              v45 = 0;
              v46 = v39;
              if ( v39 != 0 )
              {
                v47 = SWORD2(Block);
                v48 = (char *)SWORD1(Block);
                v49 = (__int16)Block;
                v119[0] = SWORD2(Block);
                EndPtr = (char *)SWORD1(Block);
                do
                {
                  v50 = *(_WORD *)&v36[2 * v45];
                  v51 = SHIWORD(Block) * (__int64)v41
                      + v47 * v50
                      - v49 * v43
                      - (_QWORD)v48 * v44
                      + 0x4000
                      + v42 * (__int64)v115;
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
                  v47 = v119[0];
                  v44 = v43;
                  *(_WORD *)&v38[2 * v45] = v52;
                  v42 = v41;
                  ++v45;
                  v43 = v52;
                  v48 = EndPtr;
                  v41 = v50;
                }
                while ( v45 < v46 );
                v40 = v46;
              }
              for ( k = 0; (int)k < v40; k = (unsigned int)(k + 1) )
                sub_140001010("%d\n", *(__int16 *)&v38[2 * k]);
              v54 = v116;
              goto LABEL_129;
            }
          }
        }
      }
      while ( v13 != 4 );
      v15 = argc - 2;
      if ( (unsigned int)(argc - 3) <= 7 )
      {
        v16 = 0;
        while ( 1 )
        {
          v17 = strlen(argv[v16 + 2]);
          if ( (unsigned int)sub_140001070((void *)argv[v16 + 2], v17, (_WORD *)v119 + v16) == 0 )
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
              v31 = (char *)v20;
              goto LABEL_134;
            }
            v21 = sub_140001120((__int64)v7, v8, (__int64)v18, 100000);
            v22 = v21;
            if ( v21 < 0 )
            {
              free(v7);
              free(v18);
              free(v20);
              v30 = "ERR input";
              goto LABEL_136;
            }
            for ( m = 0; m < v21; v20[m++] = v27 )
            {
              v24 = 0;
              v25 = 0;
              do
              {
                if ( (unsigned int)v25 <= m )
                  v24 += *((__int16 *)v119 + v25) * (__int64)v18[m - (unsigned int)v25];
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
            v29 = (char *)v20;
            goto LABEL_130;
          }
        }
LABEL_66:
        free(v7);
        v30 = "ERR input";
        goto LABEL_136;
      }
LABEL_135:
      free(v7);
      v30 = "ERR usage";
LABEL_136:
      puts(v30);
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

// ---- 0x140001DE7 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400023A0 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400023E8 nullsub_2 (size=1) ----
void nullsub_2()
{
  ;
}

// ---- 0x140003770 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003790 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
