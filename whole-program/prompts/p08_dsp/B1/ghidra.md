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
- Variant: `B1`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p08_dsp / B1

## File
- binary: `p08_dsp.exe`
- sha256: `a0f6849b31249cc3cc19c169dc6c49f719f7cc2d1f22289db842f5e6fd9f164f`
- size: 17408 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x22C4 (VA 0x1400022C4)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x20FC | 0x2200 | 6.199 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x1526 | 0x1600 | 4.146 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x140 | 0x200 | 0.573 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x354 | 0x400 | 3.569 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x2C | 0x200 | 0.637 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `memcpy`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memset`
- **api-ms-win-crt-math-l1-1-0.dll** (4): `__setusermatherr`, `llround`, `cos`, `sin`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `fread`, `__acrt_iob_func`, `__p__commode`, `__stdio_common_vfprintf`, `puts`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `malloc`, `_set_new_mode`, `free`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtol`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-runtime-l1-1-0.dll** (21): `_set_app_type`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_seh_filter_exe`, `exit`, `_exit`, `terminate`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_crt_at_quick_exit`, `_initterm_e`, `_crt_atexit`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`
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

161 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004000 | .rdata | ascii | `pP` |
| 0x140004048 | .rdata | ascii | `8Q` |
| 0x140004050 | .rdata | ascii | `BQ` |
| 0x140004058 | .rdata | ascii | `ZQ` |
| 0x140004060 | .rdata | ascii | `zQ` |
| 0x140004080 | .rdata | ascii | `8R` |
| 0x140004090 | .rdata | ascii | `.R` |
| 0x140004098 | .rdata | ascii | `$R` |
| 0x1400040B8 | .rdata | ascii | `vS` |
| 0x1400040C8 | .rdata | ascii | `nR` |
| 0x1400040F0 | .rdata | ascii | `^R` |
| 0x140004118 | .rdata | ascii | `LR` |
| 0x140004130 | .rdata | ascii | `2T` |
| 0x140004140 | .rdata | ascii | `&S` |
| 0x140004148 | .rdata | ascii | `4S` |
| 0x140004150 | .rdata | ascii | `>S` |
| 0x140004158 | .rdata | ascii | `HS` |
| 0x1400041D8 | .rdata | ascii | `BR` |
| 0x1400041E8 | .rdata | ascii | `0*` |
| 0x1400041F0 | .rdata | ascii | `0*` |
| 0x140004218 | .rdata | ascii | `p/` |
| 0x140004248 | .rdata | ascii | `x ` |
| 0x140004289 | .rdata | ascii | `-DT` |
| 0x140004290 | .rdata | ascii | `ERR usage` |
| 0x1400042A0 | .rdata | ascii | `ERR mem` |
| 0x1400042A8 | .rdata | ascii | `fir` |
| 0x1400042B0 | .rdata | ascii | `ERR input` |
| 0x1400042BC | .rdata | ascii | `%d` |
| 0x1400042C0 | .rdata | ascii | `iir` |
| 0x1400042C4 | .rdata | ascii | `fft` |
| 0x1400042C8 | .rdata | ascii | `%d %d` |
| 0x140004338 | .rdata | ascii | `@\`` |
| 0x140004610 | .rdata | ascii | `dF` |
| 0x140004618 | .rdata | ascii | `T#` |
| 0x14000461C | .rdata | ascii | `m#` |
| 0x140004624 | .rdata | ascii | `C&` |
| 0x140004628 | .rdata | ascii | `4*` |
| 0x14000462C | .rdata | ascii | `8*` |
| 0x140004640 | .rdata | ascii | `@+` |
| 0x140004648 | .rdata | ascii | `E,` |
| 0x14000464C | .rdata | ascii | `x,` |
| 0x140004658 | .rdata | ascii | `^.` |
| 0x140004674 | .rdata | ascii | `x0` |
| 0x1400049E7 | .rdata | ascii | `p!` |
| 0x140004A1B | .rdata | ascii | `0!` |
| 0x140004A50 | .rdata | ascii | `#T` |
| 0x140004A54 | .rdata | ascii | `#4` |
| 0x140004A68 | .rdata | ascii | `!/` |
| 0x140004A84 | .rdata | ascii | `LJ` |
| 0x140004A94 | .rdata | ascii | `LJ` |
| 0x140004B64 | .rdata | ascii | `@K` |
| 0x140004B7C | .rdata | ascii | `LK` |
| 0x140004B8C | .rdata | ascii | `LK` |
| 0x140004BA4 | .rdata | ascii | `LK` |
| 0x140004BB4 | .rdata | ascii | `LK` |
| 0x140004BD8 | .rdata | ascii | `@K` |
| 0x140004C33 | .rdata | ascii | `pv/` |
| 0x140004C50 | .rdata | ascii | `,"` |
| 0x140004C8C | .rdata | ascii | `v/` |
| 0x140004C98 | .rdata | ascii | `%&` |
| 0x140004CA0 | .rdata | ascii | `%&` |
| 0x140004DC8 | .rdata | ascii | `*Q` |
| 0x140004DE0 | .rdata | ascii | `H@` |
| 0x140004DE4 | .rdata | ascii | `PO` |
| 0x140004DF0 | .rdata | ascii | `>T` |
| 0x140004DF8 | .rdata | ascii | `(P` |
| 0x140004E04 | .rdata | ascii | `^T` |
| 0x140004E18 | .rdata | ascii | `~T` |
| 0x140004E34 | .rdata | ascii | `\`P` |
| 0x140004E48 | .rdata | ascii | `xO` |
| 0x140004E5C | .rdata | ascii | `@O` |
| 0x140004E88 | .rdata | ascii | `pP` |
| 0x140004ED0 | .rdata | ascii | `8Q` |
| 0x140004ED8 | .rdata | ascii | `BQ` |
| 0x140004EE0 | .rdata | ascii | `ZQ` |
| 0x140004EE8 | .rdata | ascii | `zQ` |
| 0x140004F08 | .rdata | ascii | `8R` |
| 0x140004F18 | .rdata | ascii | `.R` |
| 0x140004F20 | .rdata | ascii | `$R` |
| 0x140004F40 | .rdata | ascii | `vS` |
| 0x140004F50 | .rdata | ascii | `nR` |
| 0x140004F78 | .rdata | ascii | `^R` |
| 0x140004FA0 | .rdata | ascii | `LR` |
| 0x140004FB8 | .rdata | ascii | `2T` |
| 0x140004FC8 | .rdata | ascii | `&S` |
| 0x140004FD0 | .rdata | ascii | `4S` |
| 0x140004FD8 | .rdata | ascii | `>S` |
| 0x140004FE0 | .rdata | ascii | `HS` |
| 0x140005060 | .rdata | ascii | `BR` |
| 0x140005072 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x14000508C | .rdata | ascii | `GetCurrentProcessId` |
| 0x1400050A2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x1400050B8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x1400050D2 | .rdata | ascii | `InitializeSListHead` |
| 0x1400050E8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140005106 | .rdata | ascii | `GetStartupInfoW` |
| 0x140005118 | .rdata | ascii | `GetModuleHandleW` |
| 0x14000512A | .rdata | ascii | `KERNEL32.dll` |
| 0x14000513A | .rdata | ascii | `memcpy` |
| 0x140005144 | .rdata | ascii | `__C_specific_handler` |
| 0x14000515C | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x14000517C | .rdata | ascii | `__current_exception` |
| 0x140005192 | .rdata | ascii | `__current_exception_context` |
| 0x1400051AC | .rdata | utf16 | `t>` |
| 0x1400051B0 | .rdata | ascii | `memset` |
| 0x1400051B8 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x1400051CC | .rdata | ascii | `llround` |
| 0x1400051D6 | .rdata | ascii | `cos` |
| 0x1400051DC | .rdata | ascii | `sin` |
| 0x1400051E2 | .rdata | ascii | `__acrt_iob_func` |
| 0x1400051F4 | .rdata | ascii | `fread` |
| 0x1400051FC | .rdata | ascii | `puts` |
| 0x140005204 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x14000521E | .rdata | ascii | `free` |
| 0x140005226 | .rdata | ascii | `malloc` |
| 0x140005230 | .rdata | ascii | `realloc` |
| 0x140005236 | .rdata | utf16 | `ca` |
| 0x14000523A | .rdata | ascii | `strtol` |
| 0x140005244 | .rdata | ascii | `strlen` |
| 0x14000524E | .rdata | ascii | `_seh_filter_exe` |
| 0x14000525C | .rdata | utf16 | `eB` |
| 0x140005260 | .rdata | ascii | `_set_app_type` |
| 0x140005270 | .rdata | ascii | `__setusermatherr` |
| 0x140005284 | .rdata | ascii | `_configure_narrow_argv` |
| 0x14000529E | .rdata | ascii | `_initialize_narrow_environment` |
| 0x1400052C0 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x1400052DE | .rdata | utf16 | `t6` |
| 0x1400052E2 | .rdata | ascii | `_initterm` |
| 0x1400052EA | .rdata | utf16 | `m7` |
| 0x1400052EE | .rdata | ascii | `_initterm_e` |
| 0x1400052F8 | .rdata | utf16 | `eU` |
| 0x1400052FC | .rdata | ascii | `exit` |
| 0x140005304 | .rdata | ascii | `_exit` |
| 0x140005308 | .rdata | utf16 | `tT` |
| 0x14000530C | .rdata | ascii | `_set_fmode` |
| 0x14000531A | .rdata | ascii | `__p___argc` |
| 0x140005328 | .rdata | ascii | `__p___argv` |
| 0x140005336 | .rdata | ascii | `_cexit` |
| 0x140005340 | .rdata | ascii | `_c_exit` |
| 0x140005346 | .rdata | utf16 | `t=` |
| 0x14000534A | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140005378 | .rdata | ascii | `_configthreadlocale` |
| 0x14000538E | .rdata | ascii | `_set_new_mode` |
| 0x14000539E | .rdata | ascii | `__p__commode` |
| 0x1400053AE | .rdata | ascii | `_seh_filter_dll` |
| 0x1400053BC | .rdata | utf16 | `l4` |
| 0x1400053C0 | .rdata | ascii | `_initialize_onexit_table` |
| 0x1400053DC | .rdata | ascii | `_register_onexit_function` |
| 0x1400053F4 | .rdata | utf16 | `n"` |
| 0x1400053F8 | .rdata | ascii | `_execute_onexit_table` |
| 0x140005410 | .rdata | ascii | `_crt_atexit` |
| 0x14000541E | .rdata | ascii | `_crt_at_quick_exit` |
| 0x140005434 | .rdata | ascii | `terminate` |
| 0x14000543E | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x14000545E | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x14000547E | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x14000549E | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x1400054C0 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x1400054E2 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140005504 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140006081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  70500000 00000000 8a500000 00000000
140004010  a0500000 00000000 b6500000 00000000
140004020  d0500000 00000000 e6500000 00000000
140004030  04510000 00000000 16510000 00000000
140004040  00000000 00000000 38510000 00000000
140004050  42510000 00000000 5a510000 00000000
140004060  7a510000 00000000 90510000 00000000
140004070  ae510000 00000000 00000000 00000000
140004080  38520000 00000000 00000000 00000000
140004090  2e520000 00000000 24520000 00000000
1400040A0  8c530000 00000000 1c520000 00000000
1400040B0  00000000 00000000 76530000 00000000
1400040C0  00000000 00000000 6e520000 00000000
1400040D0  ca510000 00000000 d4510000 00000000
1400040E0  da510000 00000000 00000000 00000000
1400040F0  5e520000 00000000 82520000 00000000
140004100  9c520000 00000000 be520000 00000000
140004110  e0520000 00000000 4c520000 00000000
140004120  fa520000 00000000 02530000 00000000
140004130  32540000 00000000 18530000 00000000
140004140  26530000 00000000 34530000 00000000
140004150  3e530000 00000000 48530000 00000000
140004160  1c540000 00000000 ec520000 00000000
140004170  0e540000 00000000 ac530000 00000000
140004180  be530000 00000000 da530000 00000000
140004190  f6530000 00000000 00000000 00000000
1400041A0  0a530000 00000000 f2510000 00000000
1400041B0  e0510000 00000000 9c530000 00000000
1400041C0  02520000 00000000 fa510000 00000000
1400041D0  00000000 00000000 42520000 00000000
1400041E0  00000000 00000000 302a0040 01000000
1400041F0  302a0040 01000000 a0300040 01000000
140004200  c0300040 01000000 c0300040 01000000
140004210  00000000 00000000 702f0040 01000000
140004220  00000000 00000000 88200040 01000000
140004230  00000000 00000000 00000000 00000000
140004240  c01f0040 01000000 78200040 01000000
140004250  00000000 00000000 00000000 00000000
140004260  00000000 00000000 00000000 00000000
140004270  00000000 00000000 00000000 00000000
140004280  00000000 0000e040 182d4454 fb2119c0
140004290  45525220 75736167 65000000 00000000
1400042A0  45525220 6d656d00 66697200 00000000
1400042B0  45525220 696e7075 74000000 25640a00
1400042C0  69697200 66667400 25642025 640a0000
1400042D0  ffffffff ffffffff ffffffff ffffffff
1400042E0  40010000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00000000 00000000
140004330  00000000 00000000 40600040 01000000
140004340  00000000 00000000 00000000 00000000
140004350  e8410040 01000000 f8410040 01000000
140004360  00000000 00000000 00000000 00000000
140004370  00010000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  00000000 00000000 00000000 00000000
1400043E0  00460040 01000000 00000000 00000000
1400043F0  00000000 00000000 f0410040 01000000
140004400  00420040 01000000 08420040 01000000
140004410  10420040 01000000 18420040 01000000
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
140004580  00000000 00000000 00000000 00000000
140004590  00000000 00000000 00000000 00000000
1400045A0  00000000 00000000 00000000 00000000
1400045B0  00000000 00000000 00000000 00000000
1400045C0  00000000 00000000 00000000 00000000
1400045D0  00000000 00000000 00000000 00000000
1400045E0  00000000 00000000 00000000 00000000
1400045F0  00000000 00000000 00000000 00000000
140004600  18000000 03800380 18460000 4c000000
140004610  64460000 20000000 54230000 6d230000
140004620  83230000 43260000 342a0000 382a0000
140004630  a02a0000 b82a0000 ec2a0000 082b0000
140004640  402b0000 f92b0000 452c0000 782c0000
140004650  ed2d0000 fc2d0000 5e2e0000 ae2e0000
140004660  032f0000 00100000 600f0000 c01f0000
140004670  800f0000 78300000 18000000 c6300000
140004680  36000000 00000000 00000000 00000000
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
140004950  00000000 00000000 00000000 00000000
140004960  00000000 00000000 00000000 00000000
140004970  00000000 00000000 00000000 00000000
140004980  00000000 00000000 00000000 00000000
140004990  00000000 00000000 00000000 00000000
1400049A0  00000000 00000000 00000000 00000000
1400049B0  00000000 00000000 00000000 00000000
1400049C0  00000000 00000000 00000000 00000000
1400049D0  00000000 00000000 01160600 16640600
1400049E0  16340500 16e01470 210d0400 0df40400
1400049F0  05540300 20140000 3e140000 d8490000
140004A00  21000000 20140000 3e140000 d8490000
140004A10  01060400 06e00470 03600230 211d0800
140004A20  1df40800 12d40700 0ac40600 05540500
140004A30  f0140000 23150000 104a0000 21000000
140004A40  f0140000 23150000 104a0000 01230b00
140004A50  23541702 23341602 23010e02 16f014e0
140004A60  12d01070 0f600000 212f0800 2f980301
140004A70  21880401 10780501 08680601 00100000
140004A80  44100000 4c4a0000 21000000 00100000
140004A90  44100000 4c4a0000 21080200 08c41502
140004AA0  eb100000 5c120000 884a0000 21000000
140004AB0  eb100000 5c120000 884a0000 01090500
140004AC0  09620570 04600350 02300000 011b0400
140004AD0  1b521770 16601530 01100600 10740800
140004AE0  10340700 10320ce0 21050200 05640600
140004AF0  b01e0000 e91e0000 d84a0000 21000200
140004B00  00640600 b01e0000 e91e0000 d84a0000
140004B10  010a0400 0a340a00 0a720670 01110900
140004B20  11820df0 0be009d0 07c00570 04600350
140004B30  02300000 010a0400 0a340600 0a320670
140004B40  01080300 08c204f0 02700000 21190600
140004B50  19c40b00 14640c00 08341000 e0160000
140004B60  0c170000 404b0000 210f0400 0fe40a00
140004B70  08541100 0c170000 9c170000 4c4b0000
140004B80  21000000 0c170000 9c170000 4c4b0000
140004B90  21000400 00e40a00 00541100 0c170000
140004BA0  9c170000 4c4b0000 21000000 0c170000
140004BB0  9c170000 4c4b0000 21000a00 00e40a00
140004BC0  00c40b00 00640c00 00541100 00341000
140004BD0  e0160000 0c170000 404b0000 00000000
140004BE0  01040100 04120000 01040100 04420000
140004BF0  01040100 04420000 01060200 06320230
140004C00  010a0400 0a340600 0a320670 01060200
140004C10  06320230 01040100 04420000 01040100
140004C20  04420000 090f0600 0f640900 0f340800
140004C30  0f520b70 762f0000 02000000 e1200000
140004C40  e6210000 c6300000 e6210000 1a220000
140004C50  2c220000 c6300000 e6210000 01060200
140004C60  06320250 01040100 04420000 01040100
140004C70  04420000 01040100 04420000 01060200
140004C80  06320230 09040100 04220000 762f0000
140004C90  01000000 9b250000 25260000 e4300000
140004CA0  25260000 01020100 02500000 01040100
140004CB0  04420000 01060200 06320230 01040100
140004CC0  04420000 01060200 06320230 01060200
140004CD0  06320230 01140800 14640800 14540700
140004CE0  14340600 14321070 01040100 04420000
140004CF0  01040100 04420000 01040100 04420000
140004D00  01040100 04420000 01040100 04420000
140004D10  01040100 04420000 010d0400 0d340a00
140004D20  0d520650 01090200 09320250 01040100
140004D30  04420000 01070200 07011300 01040100
140004D40  04420000 010a0400 0a340600 0a320670
140004D50  010a0400 0a340600 0a320670 010a0400
140004D60  0a340600 0a320670 01040100 04420000
140004D70  01040100 04420000 01040100 04420000
140004D80  01040100 04420000 01040100 04420000
140004D90  01040100 04420000 01140800 14640700
140004DA0  14540600 14340500 14121070 00000000
140004DB0  01000000 00000000 01000000 884e0000
140004DC0  00000000 00000000 2a510000 00400000
140004DD0  d04e0000 00000000 00000000 b8510000
140004DE0  48400000 504f0000 00000000 00000000
140004DF0  3e540000 c8400000 28500000 00000000
140004E00  00000000 5e540000 a0410000 184f0000
140004E10  00000000 00000000 7e540000 90400000
140004E20  084f0000 00000000 00000000 9e540000
140004E30  80400000 60500000 00000000 00000000
140004E40  c0540000 d8410000 784f0000 00000000
140004E50  00000000 e2540000 f0400000 404f0000
140004E60  00000000 00000000 04550000 b8400000
140004E70  00000000 00000000 00000000 00000000
140004E80  00000000 00000000 70500000 00000000
140004E90  8a500000 00000000 a0500000 00000000
140004EA0  b6500000 00000000 d0500000 00000000
140004EB0  e6500000 00000000 04510000 00000000
140004EC0  16510000 00000000 00000000 00000000
140004ED0  38510000 00000000 42510000 00000000
140004EE0  5a510000 00000000 7a510000 00000000
140004EF0  90510000 00000000 ae510000 00000000
140004F00  00000000 00000000 38520000 00000000
140004F10  00000000 00000000 2e520000 00000000
140004F20  24520000 00000000 8c530000 00000000
140004F30  1c520000 00000000 00000000 00000000
140004F40  76530000 00000000 00000000 00000000
140004F50  6e520000 00000000 ca510000 00000000
140004F60  d4510000 00000000 da510000 00000000
140004F70  00000000 00000000 5e520000 00000000
140004F80  82520000 00000000 9c520000 00000000
140004F90  be520000 00000000 e0520000 00000000
140004FA0  4c520000 00000000 fa520000 00000000
140004FB0  02530000 00000000 32540000 00000000
140004FC0  18530000 00000000 26530000 00000000
140004FD0  34530000 00000000 3e530000 00000000
140004FE0  48530000 00000000 1c540000 00000000
140004FF0  ec520000 00000000 0e540000 00000000
140005000  ac530000 00000000 be530000 00000000
140005010  da530000 00000000 f6530000 00000000
140005020  00000000 00000000 0a530000 00000000
140005030  f2510000 00000000 e0510000 00000000
140005040  9c530000 00000000 02520000 00000000
140005050  fa510000 00000000 00000000 00000000
140005060  42520000 00000000 00000000 00000000
140005070  80045175 65727950 6572666f 726d616e
140005080  6365436f 756e7465 72004102 47657443
140005090  75727265 6e745072 6f636573 73496400
1400050A0  45024765 74437572 72656e74 54687265
1400050B0  61644964 00001903 47657453 79737465
1400050C0  6d54696d 65417346 696c6554 696d6500
1400050D0  9903496e 69746961 6c697a65 534c6973
1400050E0  74486561 6400b705 53657455 6e68616e
1400050F0  646c6564 45786365 7074696f 6e46696c
140005100  74657200 00034765 74537461 72747570
140005110  496e666f 5700a402 4765744d 6f64756c
140005120  6548616e 646c6557 00004b45 524e454c
140005130  33322e64 6c6c0000 3c006d65 6d637079
140005140  00000800 5f5f435f 73706563 69666963
140005150  5f68616e 646c6572 00002500 5f5f7374
140005160  645f7479 70655f69 6e666f5f 64657374
140005170  726f795f 6c697374 00001b00 5f5f6375
140005180  7272656e 745f6578 63657074 696f6e00
140005190  1c005f5f 63757272 656e745f 65786365
1400051A0  7074696f 6e5f636f 6e746578 74003e00
1400051B0  6d656d73 65740000 56435255 4e54494d
1400051C0  45313430 2e646c6c 0000d700 6c6c726f
1400051D0  756e6400 9000636f 73001201 73696e00
1400051E0  00005f5f 61637274 5f696f62 5f66756e
1400051F0  63008300 66726561 64009300 70757473
140005200  00000300 5f5f7374 64696f5f 636f6d6d
140005210  6f6e5f76 66707269 6e746600 18006672
140005220  65650000 19006d61 6c6c6f63 00001a00
140005230  7265616c 6c6f6300 61007374 72746f6c
140005240  00008b00 7374726c 656e0000 40005f73
140005250  65685f66 696c7465 725f6578 65004200
140005260  5f736574 5f617070 5f747970 65000900
140005270  5f5f7365 74757365 726d6174 68657272
140005280  00001800 5f636f6e 66696775 72655f6e
140005290  6172726f 775f6172 67760000 33005f69
1400052A0  6e697469 616c697a 655f6e61 72726f77
1400052B0  5f656e76 69726f6e 6d656e74 00002800
1400052C0  5f676574 5f696e69 7469616c 5f6e6172
1400052D0  726f775f 656e7669 726f6e6d 656e7400
1400052E0  36005f69 6e697474 65726d00 37005f69
1400052F0  6e697474 65726d5f 65005500 65786974
140005300  00002300 5f657869 74005400 5f736574
140005310  5f666d6f 64650000 04005f5f 705f5f5f
140005320  61726763 00000500 5f5f705f 5f5f6172
140005330  67760000 16005f63 65786974 00001500
140005340  5f635f65 78697400 3d005f72 65676973
140005350  7465725f 74687265 61645f6c 6f63616c
140005360  5f657865 5f617465 7869745f 63616c6c
140005370  6261636b 00000800 5f636f6e 66696774
140005380  68726561 646c6f63 616c6500 16005f73
140005390  65745f6e 65775f6d 6f646500 01005f5f
1400053A0  705f5f63 6f6d6d6f 64650000 3f005f73
1400053B0  65685f66 696c7465 725f646c 6c003400
1400053C0  5f696e69 7469616c 697a655f 6f6e6578
1400053D0  69745f74 61626c65 00003c00 5f726567
1400053E0  69737465 725f6f6e 65786974 5f66756e
1400053F0  6374696f 6e002200 5f657865 63757465
140005400  5f6f6e65 7869745f 7461626c 65001e00
140005410  5f637274 5f617465 78697400 1d005f63
140005420  72745f61 745f7175 69636b5f 65786974
140005430  00006700 7465726d 696e6174 65006170
140005440  692d6d73 2d77696e 2d637274 2d6d6174
140005450  682d6c31 2d312d30 2e646c6c 00006170
140005460  692d6d73 2d77696e 2d637274 2d737464
140005470  696f2d6c 312d312d 302e646c 6c006170
140005480  692d6d73 2d77696e 2d637274 2d686561
140005490  702d6c31 2d312d30 2e646c6c 00006170
1400054A0  692d6d73 2d77696e 2d637274 2d636f6e
1400054B0  76657274 2d6c312d 312d302e 646c6c00
1400054C0  6170692d 6d732d77 696e2d63 72742d73
1400054D0  7472696e 672d6c31 2d312d30 2e646c6c
1400054E0  00006170 692d6d73 2d77696e 2d637274
1400054F0  2d72756e 74696d65 2d6c312d 312d302e
140005500  646c6c00 6170692d 6d732d77 696e2d63
140005510  72742d6c 6f63616c 652d6c31 2d312d30
140005520  2e64 6c6c0000
~~~

.data
~~~
140006000  75980000 ffffffff 01000000 00000000
140006010  01000000 02000000 00000800 00000000
140006020  00000002 00000000 ffffffff ffffffff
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
140006130  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004350 -> 1400041E8 "0*"  f8410040 01000000
1400043F8 -> 1400041F0 "0*"  00420040 01000000
140004418 -> 140004218 "p/"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001859  js 00000001400018C7
14000185B  mov r9,rbp
14000185E  mov qword ptr [rsp+20h],rdi
140001863  mov r8,r15
140001866  lea rcx,[rsp+40h]
14000186B  mov edx,r14d
14000186E  call 0000000140001420
140001873  xor ebx,ebx
140001875  test ebp,ebp
140001877  jle 0000000140001896
140001879  nop dword ptr [rax+0000000000000000h]
140001880  movsx edx,word ptr [rdi+rbx*2]
140001884  lea rcx,[00000001400042BCh]
14000188B  call 0000000140001E50

1400019D6  movzx edx,word ptr [rsp+42h]
1400019DB  movzx ecx,word ptr [rsp+40h]
1400019E0  mov qword ptr [rsp+38h],rdi
1400019E5  mov qword ptr [rsp+30h],rbp
1400019EA  mov qword ptr [rsp+28h],r14
1400019EF  mov word ptr [rsp+20h],ax
1400019F4  call 00000001400014F0
1400019F9  xor ebx,ebx
1400019FB  test ebp,ebp
1400019FD  jle 0000000140001A16
1400019FF  nop
140001A00  movsx edx,word ptr [rdi+rbx*2]
140001A04  lea rcx,[00000001400042BCh]
140001A0B  call 0000000140001E50

140001B41  cmp eax,edi
140001B43  jne 0000000140001BA2
140001B49  mov r9,r15
140001B4C  mov r8,r14
140001B4F  mov rdx,rbp
140001B52  mov ecx,edi
140001B54  call 0000000140001000
140001B59  xor ebx,ebx
140001B5B  test edi,edi
140001B5D  jle 0000000140001B7A
140001B5F  nop
140001B60  mov r8d,dword ptr [r15+rbx*4]
140001B64  lea rcx,[00000001400042C8h]
140001B6B  mov edx,dword ptr [r14+rbx*4]
140001B6F  call 0000000140001E50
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
 * variant: B1
 * binary_sha256: a0f6849b31249cc3cc19c169dc6c49f719f7cc2d1f22289db842f5e6fd9f164f
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=1051) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001000(uint param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int *piVar3;
  undefined8 *puVar4;
  undefined4 uVar5;
  undefined1 auVar6 [12];
  undefined1 auVar7 [12];
  undefined1 auVar8 [12];
  undefined1 auVar9 [12];
  uint uVar10;
  int iVar11;
  longlong lVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  ulonglong uVar17;
  longlong lVar18;
  int iVar19;
  longlong lVar20;
  int iVar21;
  longlong lVar22;
  longlong lVar23;
  int iVar24;
  ulonglong uVar25;
  double dVar26;
  undefined1 auVar27 [16];
  undefined1 auVar30 [16];
  undefined1 auVar33 [16];
  undefined1 auVar36 [16];
  double _X;
  int local_1074;
  int aiStack_1068 [512];
  int aiStack_868 [526];
  undefined8 uStack_30;
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar37 [16];
  undefined1 auVar38 [16];
  undefined2 uVar39;
  
  uStack_30 = 0x140001020;
  uVar25 = (ulonglong)(int)param_1;
  uVar17 = 0;
  if (0 < (int)param_1 / 2) {
    do {
      _X = ((double)(int)uVar17 * -6.283185307179586) / (double)(int)param_1;
      dVar26 = cos(_X);
      iVar11 = llround(dVar26 * 32768.0);
      aiStack_868[uVar17] = iVar11;
      dVar26 = sin(_X);
      iVar11 = llround(dVar26 * 32768.0);
      aiStack_1068[uVar17] = iVar11;
      uVar16 = (int)uVar17 + 1;
      uVar17 = (ulonglong)uVar16;
    } while ((int)uVar16 < (int)param_1 / 2);
  }
  if ((int)param_1 < 1) {
LAB_1400011f1:
    if ((int)param_1 < 1) goto LAB_140001248;
  }
  else {
    iVar14 = 0;
    iVar24 = 0;
    iVar11 = iVar14;
    if (0xf < param_1) {
      uVar17 = (param_2 - 2) + uVar25 * 2;
      uVar1 = (param_4 - 4) + uVar25 * 4;
      iVar11 = iVar24;
      if ((((uVar17 < param_4) || (uVar1 < param_2)) &&
          ((uVar2 = (param_3 - 4) + uVar25 * 4, uVar2 < param_4 || (uVar1 < param_3)))) &&
         ((uVar17 < param_3 || (uVar2 < param_2)))) {
        do {
          lVar12 = (longlong)iVar14;
          iVar14 = iVar14 + 0x10;
          uVar17 = *(ulonglong *)(param_2 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar29._8_4_ = 0;
          auVar29._0_8_ = uVar17;
          auVar29._12_2_ = uVar39;
          auVar29._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar28._12_4_ = auVar29._12_4_;
          auVar28._8_2_ = 0;
          auVar28._0_8_ = uVar17;
          auVar28._10_2_ = uVar39;
          auVar27._10_6_ = auVar28._10_6_;
          auVar27._8_2_ = uVar39;
          auVar27._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar6._4_8_ = auVar27._8_8_;
          auVar6._2_2_ = uVar39;
          auVar6._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar6._0_4_ >> 0x10;
          piVar3[2] = auVar27._8_4_ >> 0x10;
          piVar3[3] = auVar28._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 8 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar32._8_4_ = 0;
          auVar32._0_8_ = uVar17;
          auVar32._12_2_ = uVar39;
          auVar32._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar31._12_4_ = auVar32._12_4_;
          auVar31._8_2_ = 0;
          auVar31._0_8_ = uVar17;
          auVar31._10_2_ = uVar39;
          auVar30._10_6_ = auVar31._10_6_;
          auVar30._8_2_ = uVar39;
          auVar30._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar7._4_8_ = auVar30._8_8_;
          auVar7._2_2_ = uVar39;
          auVar7._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + 0x10 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar7._0_4_ >> 0x10;
          piVar3[2] = auVar30._8_4_ >> 0x10;
          piVar3[3] = auVar31._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 0x10 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar35._8_4_ = 0;
          auVar35._0_8_ = uVar17;
          auVar35._12_2_ = uVar39;
          auVar35._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar34._12_4_ = auVar35._12_4_;
          auVar34._8_2_ = 0;
          auVar34._0_8_ = uVar17;
          auVar34._10_2_ = uVar39;
          auVar33._10_6_ = auVar34._10_6_;
          auVar33._8_2_ = uVar39;
          auVar33._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar8._4_8_ = auVar33._8_8_;
          auVar8._2_2_ = uVar39;
          auVar8._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + 0x20 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar8._0_4_ >> 0x10;
          piVar3[2] = auVar33._8_4_ >> 0x10;
          piVar3[3] = auVar34._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 0x18 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar38._8_4_ = 0;
          auVar38._0_8_ = uVar17;
          auVar38._12_2_ = uVar39;
          auVar38._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar37._12_4_ = auVar38._12_4_;
          auVar37._8_2_ = 0;
          auVar37._0_8_ = uVar17;
          auVar37._10_2_ = uVar39;
          auVar36._10_6_ = auVar37._10_6_;
          auVar36._8_2_ = uVar39;
          auVar36._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar9._4_8_ = auVar36._8_8_;
          auVar9._2_2_ = uVar39;
          auVar9._0_2_ = uVar39;
          puVar4 = (undefined8 *)(param_4 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4 = (undefined8 *)(param_4 + 0x10 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4 = (undefined8 *)(param_4 + 0x20 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          piVar3 = (int *)(param_3 + 0x30 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar9._0_4_ >> 0x10;
          piVar3[2] = auVar36._8_4_ >> 0x10;
          piVar3[3] = auVar37._12_4_ >> 0x10;
          puVar4 = (undefined8 *)(param_4 + 0x30 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
        } while (iVar14 < (int)(param_1 & 0xfffffff0));
        iVar11 = iVar14;
        if ((int)param_1 <= iVar14) goto LAB_1400011f1;
      }
    }
    do {
      lVar12 = (longlong)iVar11;
      iVar11 = iVar11 + 1;
      *(int *)(param_3 + lVar12 * 4) = (int)*(short *)(param_2 + lVar12 * 2);
      *(undefined4 *)(param_4 + lVar12 * 4) = 0;
    } while (iVar11 < (int)param_1);
  }
  iVar11 = 0;
  uVar16 = 0;
  do {
    uVar10 = (int)param_1 >> 1;
    if (iVar11 < (int)uVar16) {
      lVar20 = (longlong)iVar11;
      lVar12 = (longlong)(int)uVar16;
      uVar5 = *(undefined4 *)(param_3 + lVar20 * 4);
      *(undefined4 *)(param_3 + lVar20 * 4) = *(undefined4 *)(param_3 + lVar12 * 4);
      *(undefined4 *)(param_3 + lVar12 * 4) = uVar5;
      uVar5 = *(undefined4 *)(param_4 + lVar20 * 4);
      *(undefined4 *)(param_4 + lVar20 * 4) = *(undefined4 *)(param_4 + lVar12 * 4);
      *(undefined4 *)(param_4 + lVar12 * 4) = uVar5;
    }
    while ((uVar10 != 0 && ((uVar16 & uVar10) != 0))) {
      uVar16 = uVar16 ^ uVar10;
      uVar10 = (int)uVar10 >> 1;
    }
    uVar16 = uVar16 ^ uVar10;
    iVar11 = iVar11 + 1;
  } while (iVar11 < (int)param_1);
LAB_140001248:
  local_1074 = 2;
  if (1 < (int)param_1) {
    do {
      iVar11 = (int)uVar25;
      iVar24 = local_1074 >> 1;
      uVar17 = uVar25 & 0xffffffff;
      iVar14 = 0;
      do {
        iVar21 = 0;
        if (0 < iVar24) {
          do {
            iVar13 = (int)((longlong)((ulonglong)(uint)(iVar11 >> 0x1f) << 0x20 | uVar17) /
                          (longlong)local_1074) * iVar21;
            lVar23 = (longlong)(iVar21 + iVar14 + iVar24);
            lVar20 = (longlong)*(int *)(param_4 + lVar23 * 4);
            lVar18 = (longlong)*(int *)(param_3 + lVar23 * 4);
            lVar12 = (aiStack_868[iVar13] * lVar18 - aiStack_1068[iVar13] * lVar20) + 0x4000;
            if (lVar12 < 0) {
              iVar15 = -(int)(0x7fff - lVar12 >> 0xf);
            }
            else {
              iVar15 = (int)(lVar12 >> 0xf);
            }
            lVar12 = aiStack_868[iVar13] * lVar20 + 0x4000 + aiStack_1068[iVar13] * lVar18;
            if (lVar12 < 0) {
              iVar13 = -(int)(0x7fff - lVar12 >> 0xf);
            }
            else {
              iVar13 = (int)(lVar12 >> 0xf);
            }
            lVar22 = (longlong)(iVar21 + iVar14);
            lVar18 = (longlong)*(int *)(param_3 + lVar22 * 4);
            lVar20 = (longlong)*(int *)(param_4 + lVar22 * 4);
            lVar12 = iVar15 + lVar18;
            if (lVar12 < 0) {
              iVar19 = -(int)(1 - lVar12 >> 1);
            }
            else {
              iVar19 = (int)(lVar12 >> 1);
            }
            *(int *)(param_3 + lVar22 * 4) = iVar19;
            lVar12 = iVar13 + lVar20;
            if (lVar12 < 0) {
              iVar19 = -(int)(1 - lVar12 >> 1);
            }
            else {
              iVar19 = (int)(lVar12 >> 1);
            }
            lVar18 = lVar18 - iVar15;
            *(int *)(param_4 + lVar22 * 4) = iVar19;
            if (lVar18 < 0) {
              iVar15 = -(int)(1 - lVar18 >> 1);
            }
            else {
              iVar15 = (int)(lVar18 >> 1);
            }
            lVar20 = lVar20 - iVar13;
            *(int *)(param_3 + lVar23 * 4) = iVar15;
            if (lVar20 < 0) {
              iVar13 = -(int)(1 - lVar20 >> 1);
            }
            else {
              iVar13 = (int)(lVar20 >> 1);
            }
            iVar21 = iVar21 + 1;
            *(int *)(param_4 + lVar23 * 4) = iVar13;
          } while (iVar21 < iVar24);
          uVar25 = (ulonglong)param_1;
        }
        iVar14 = iVar14 + local_1074;
      } while (iVar14 < (int)uVar25);
      local_1074 = local_1074 * 2;
    } while (local_1074 <= (int)uVar25);
  }
  return;
}

// ---- 0x140001420 FUN_140001420 (size=207) ----

void FUN_140001420(longlong param_1,int param_2,longlong param_3,ulonglong param_4,longlong param_5)

{
  uint uVar1;
  ulonglong uVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  if (param_4 != 0) {
    uVar4 = 0;
    do {
      lVar3 = 0;
      uVar2 = 0;
      if (0 < param_2) {
        do {
          if (uVar2 <= uVar4) {
            lVar3 = lVar3 + (longlong)*(short *)(param_3 + (uVar4 - uVar2) * 2) *
                            (longlong)*(short *)(param_1 + uVar2 * 2);
          }
          uVar1 = (int)uVar2 + 1;
          uVar2 = (ulonglong)uVar1;
        } while ((int)uVar1 < param_2);
      }
      lVar3 = lVar3 + 0x4000;
      if (lVar3 < 0) {
        lVar3 = -(0x7fff - lVar3 >> 0xf);
      }
      else {
        lVar3 = lVar3 >> 0xf;
      }
      if (lVar3 < 0x8000) {
        if (lVar3 < -0x8000) {
          lVar3 = 0x8000;
        }
      }
      else {
        lVar3 = 0x7fff;
      }
      *(short *)(param_5 + uVar4 * 2) = (short)lVar3;
      uVar4 = uVar4 + 1;
    } while (uVar4 < param_4);
  }
  return;
}

// ---- 0x1400014F0 FUN_1400014f0 (size=277) ----

void FUN_1400014f0(short param_1,short param_2,short param_3,short param_4,short param_5,
                  longlong param_6,ulonglong param_7,longlong param_8)

{
  short sVar1;
  short sVar2;
  longlong lVar3;
  ulonglong uVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  
  uVar4 = 0;
  if (param_7 != 0) {
    sVar2 = 0;
    sVar5 = 0;
    sVar6 = 0;
    sVar7 = 0;
    do {
      sVar8 = sVar2;
      sVar1 = *(short *)(param_6 + uVar4 * 2);
      lVar3 = (longlong)sVar7 * (longlong)param_4 + 0x4000 +
              (((longlong)sVar1 * (longlong)param_3 - (longlong)sVar8 * (longlong)param_1) -
              (longlong)sVar5 * (longlong)param_2) + (longlong)sVar6 * (longlong)param_5;
      if (lVar3 < 0) {
        lVar3 = -(0x7fff - lVar3 >> 0xf);
      }
      else {
        lVar3 = lVar3 >> 0xf;
      }
      if (lVar3 < 0x8000) {
        if (lVar3 < -0x8000) {
          lVar3 = 0x8000;
        }
      }
      else {
        lVar3 = 0x7fff;
      }
      *(short *)(param_8 + uVar4 * 2) = (short)lVar3;
      uVar4 = uVar4 + 1;
      sVar2 = (short)lVar3;
      sVar5 = sVar8;
      sVar6 = sVar7;
      sVar7 = sVar1;
    } while (uVar4 < param_7);
  }
  return;
}

// ---- 0x140001690 FUN_140001690 (size=8) ----

undefined * FUN_140001690(void)

{
  return &DAT_140006128;
}

// ---- 0x1400016A0 FUN_1400016a0 (size=58) ----

void FUN_1400016a0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140001690();
  __stdio_common_vfprintf(*puVar1,param_1,param_2,param_3,param_4);
  return;
}

// ---- 0x1400016E0 FUN_1400016e0 (size=1385) ----

undefined8 FUN_1400016e0(int param_1,longlong param_2)

{
  uint uVar1;
  void *pvVar2;
  void *_Memory;
  FILE *_File;
  size_t sVar3;
  undefined8 uVar4;
  void *pvVar5;
  void *pvVar6;
  longlong lVar7;
  longlong lVar8;
  char *_Str;
  uint uVar9;
  size_t sVar10;
  longlong lVar11;
  ulonglong uVar12;
  int iVar13;
  int iVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  void *pvVar17;
  size_t sVar18;
  char *local_res18 [2];
  short local_38 [4];
  short local_30;
  
  if (param_1 < 2) {
    puts("ERR usage");
    return 2;
  }
  sVar10 = 0x1000;
  pvVar2 = malloc(0x1000);
  if (pvVar2 == (void *)0x0) {
LAB_1400018b0:
    puts("ERR mem");
    return 3;
  }
  sVar18 = 0;
  do {
    _Memory = pvVar2;
    if (sVar18 == sVar10) {
      sVar10 = sVar10 * 2;
      _Memory = realloc(pvVar2,sVar10);
      if (_Memory == (void *)0x0) {
        free(pvVar2);
        goto LAB_1400018b0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar3 = fread((void *)((longlong)_Memory + sVar18),1,sVar10 - sVar18,_File);
    sVar18 = sVar18 + sVar3;
    pvVar2 = _Memory;
  } while (sVar3 != 0);
  if (_Memory == (void *)0x0) goto LAB_1400018b0;
  lVar11 = *(longlong *)(param_2 + 8);
  lVar8 = 0;
  do {
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_1400042a8)[lVar8]) {
      lVar8 = 0;
      goto LAB_140001904;
    }
    lVar8 = lVar7;
  } while (lVar7 != 4);
  iVar14 = param_1 + -2;
  if (7 < param_1 - 3U) goto LAB_140001c37;
  iVar13 = 0;
  if (0 < iVar14) {
    do {
      lVar11 = (longlong)iVar13;
      sVar10 = strlen(*(char **)(param_2 + 0x10 + lVar11 * 8));
      uVar4 = FUN_140001c90(*(void **)(param_2 + 0x10 + lVar11 * 8),sVar10,local_38 + lVar11);
      if ((int)uVar4 == 0) goto LAB_140001bc0;
      iVar13 = iVar13 + 1;
    } while (iVar13 < iVar14);
  }
  pvVar5 = malloc(200000);
  pvVar2 = malloc(200000);
  if ((pvVar5 == (void *)0x0) || (pvVar2 == (void *)0x0)) {
    free(_Memory);
    free(pvVar5);
    goto LAB_140001c1d;
  }
  iVar13 = FUN_140001d20((longlong)_Memory,sVar18,(longlong)pvVar5,100000);
  uVar15 = (ulonglong)iVar13;
  if (-1 < iVar13) {
    pvVar6 = pvVar5;
    FUN_140001420((longlong)local_38,iVar14,(longlong)pvVar5,uVar15,(longlong)pvVar2);
    uVar12 = 0;
    if (0 < iVar13) {
      do {
        FUN_140001e50(&DAT_1400042bc,(ulonglong)(uint)(int)*(short *)((longlong)pvVar2 + uVar12 * 2)
                      ,pvVar6,uVar15);
        uVar9 = (int)uVar12 + 1;
        uVar12 = (ulonglong)uVar9;
      } while ((int)uVar9 < iVar13);
    }
    free(_Memory);
    goto LAB_140001a22;
  }
  free(_Memory);
  free(pvVar5);
  _Memory = pvVar2;
  goto LAB_140001bc0;
  while (lVar8 = lVar7, lVar7 != 4) {
LAB_140001a63:
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_1400042c4)[lVar8]) goto LAB_140001c37;
  }
  local_res18[0] = (char *)0x0;
  if (param_1 == 3) {
    uVar9 = strtol(*(char **)(param_2 + 0x10),local_res18,10);
    if ((((local_res18[0] != *(char **)(param_2 + 0x10)) && (*local_res18[0] == '\0')) &&
        (uVar9 - 2 < 0x3ff)) && ((uVar9 & uVar9 - 1) == 0)) {
      pvVar5 = malloc((longlong)(int)uVar9 * 2);
      sVar10 = (longlong)(int)uVar9 * 4;
      pvVar6 = malloc(sVar10);
      pvVar2 = malloc(sVar10);
      if (((pvVar5 == (void *)0x0) || (pvVar6 == (void *)0x0)) || (pvVar2 == (void *)0x0)) {
        free(_Memory);
        free(pvVar5);
        free(pvVar6);
        goto LAB_140001c1d;
      }
      uVar1 = FUN_140001d20((longlong)_Memory,sVar18,(longlong)pvVar5,uVar9);
      if ((-1 < (int)uVar1) && (uVar1 == uVar9)) {
        pvVar17 = pvVar2;
        FUN_140001000(uVar9,(ulonglong)pvVar5,(ulonglong)pvVar6,(ulonglong)pvVar2);
        uVar15 = 0;
        if (0 < (int)uVar9) {
          do {
            FUN_140001e50("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar6 + uVar15 * 4),
                          (ulonglong)*(uint *)((longlong)pvVar2 + uVar15 * 4),pvVar17);
            uVar1 = (int)uVar15 + 1;
            uVar15 = (ulonglong)uVar1;
          } while ((int)uVar1 < (int)uVar9);
        }
        free(_Memory);
        free(pvVar5);
        free(pvVar6);
        free(pvVar2);
        return 0;
      }
      free(_Memory);
      free(pvVar5);
      free(pvVar6);
      _Memory = pvVar2;
      goto LAB_140001bc0;
    }
  }
LAB_140001c37:
  free(_Memory);
  _Str = "ERR usage";
  goto LAB_140001bcd;
  while (lVar8 = lVar7, lVar7 != 4) {
LAB_140001904:
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_1400042c0)[lVar8]) {
      lVar8 = 0;
      goto LAB_140001a63;
    }
  }
  if (param_1 != 7) goto LAB_140001c37;
  iVar14 = 0;
  do {
    lVar11 = (longlong)iVar14;
    sVar10 = strlen(*(char **)(param_2 + 0x10 + lVar11 * 8));
    uVar4 = FUN_140001c90(*(void **)(param_2 + 0x10 + lVar11 * 8),sVar10,local_38 + lVar11);
    if ((int)uVar4 == 0) goto LAB_140001bc0;
    iVar14 = iVar14 + 1;
  } while (iVar14 < 5);
  pvVar5 = malloc(200000);
  pvVar2 = malloc(200000);
  if ((pvVar5 == (void *)0x0) || (pvVar2 == (void *)0x0)) {
    free(_Memory);
    free(pvVar5);
LAB_140001c1d:
    free(pvVar2);
    puts("ERR mem");
    return 3;
  }
  iVar14 = FUN_140001d20((longlong)_Memory,sVar18,(longlong)pvVar5,100000);
  if (-1 < iVar14) {
    uVar16 = (ulonglong)(ushort)local_38[3];
    uVar12 = (ulonglong)(ushort)local_38[2];
    FUN_1400014f0(local_38[0],local_38[1],local_38[2],local_38[3],local_30,(longlong)pvVar5,
                  (longlong)iVar14,(longlong)pvVar2);
    uVar15 = 0;
    if (0 < iVar14) {
      do {
        FUN_140001e50(&DAT_1400042bc,(ulonglong)(uint)(int)*(short *)((longlong)pvVar2 + uVar15 * 2)
                      ,uVar12,uVar16);
        uVar9 = (int)uVar15 + 1;
        uVar15 = (ulonglong)uVar9;
      } while ((int)uVar9 < iVar14);
    }
    free(_Memory);
LAB_140001a22:
    free(pvVar5);
    free(pvVar2);
    return 0;
  }
  free(_Memory);
  free(pvVar5);
  _Memory = pvVar2;
LAB_140001bc0:
  free(_Memory);
  _Str = "ERR input";
LAB_140001bcd:
  puts(_Str);
  return 2;
}

// ---- 0x140001C50 FUN_140001c50 (size=55) ----

bool FUN_140001c50(char *param_1,undefined2 *param_2)

{
  size_t sVar1;
  undefined8 uVar2;
  
  sVar1 = strlen(param_1);
  uVar2 = FUN_140001c90(param_1,sVar1,param_2);
  return (int)uVar2 != 0;
}

// ---- 0x140001C90 FUN_140001c90 (size=144) ----

undefined8 FUN_140001c90(void *param_1,size_t param_2,undefined2 *param_3)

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

// ---- 0x140001D20 FUN_140001d20 (size=289) ----

int FUN_140001d20(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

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

// ---- 0x140001E50 FUN_140001e50 (size=85) ----

void FUN_140001e50(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001690();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001EB0 FUN_140001eb0 (size=173) ----

void * FUN_140001eb0(size_t *param_1)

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

// ---- 0x140001F70 __chkstk (size=78) ----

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

// ---- 0x140001FC0 FUN_140001fc0 (size=182) ----

void FUN_140001fc0(void)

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
  uVar5 = FUN_140002820();
  _set_fmode((int)uVar5);
  uVar5 = FUN_14000281c();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400029b8();
    atexit(FUN_1400029f4);
    uVar7 = FUN_140002814();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002830();
      bVar2 = FUN_14000287c();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(&LAB_140002810);
      }
      FUN_140002850();
      FUN_140002854();
      uVar5 = FUN_14000282c();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_14000284c();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400028f0();
      uVar5 = thunk_FUN_140002958();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400028a4(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002078 FUN_140002078 (size=16) ----

undefined8 FUN_140002078(void)

{
  FUN_140002860();
  return 0;
}

// ---- 0x140002088 FUN_140002088 (size=25) ----

void FUN_140002088(void)

{
  ulonglong uVar1;
  
  FUN_140002948();
  uVar1 = FUN_140002828();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400020A4 FUN_1400020a4 (size=18) ----

void FUN_1400020a4(void)

{
  FUN_140002760();
  FUN_1400020b8();
  return;
}

// ---- 0x1400020B8 FUN_1400020b8 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_1400020b8(void)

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
  uVar5 = FUN_1400024cc(1);
  if ((char)uVar5 == '\0') {
    FUN_1400028a4(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400060a0 != 1) {
      if (DAT_1400060a0 == 0) {
        DAT_1400060a0 = 1;
        iVar4 = _initterm_e(&DAT_140004238,&DAT_140004250);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_140004220,&DAT_140004230);
        DAT_1400060a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002888();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002594((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002890();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002594((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_1400016e0(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = FUN_1400028f4();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002224;
    }
  }
  FUN_1400028a4(7);
LAB_140002224:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002250 FUN_140002250 (size=54) ----

void FUN_140002250(void)

{
  longlong lVar1;
  longlong *plVar2;
  int *piVar3;
  
  _get_initial_narrow_environment();
  plVar2 = (longlong *)__p___argv();
  lVar1 = *plVar2;
  piVar3 = (int *)__p___argc();
  FUN_1400016e0(*piVar3,lVar1);
  return;
}

// ---- 0x140002294 FUN_140002294 (size=26) ----

void FUN_140002294(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_14000281c();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x1400022B0 FUN_1400022b0 (size=20) ----

void FUN_1400022b0(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002820();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x1400022C4 entry (size=18) ----

void entry(void)

{
  FUN_140002760();
  FUN_1400020b8();
  return;
}

// ---- 0x140002360 __scrt_acquire_startup_lock (size=57) ----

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
LAB_14000238e:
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
      if (bVar2) goto LAB_14000238e;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x14000239C __scrt_dllmain_after_initialize_c (size=52) ----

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
    uVar3 = FUN_140002814();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = FUN_140002c94();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

// ---- 0x1400023D0 __scrt_dllmain_before_initialize_c (size=21) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Release */

bool __scrt_dllmain_before_initialize_c(void)

{
  undefined8 uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (char)uVar1 != '\0';
}

// ---- 0x1400023E8 FUN_1400023e8 (size=40) ----

undefined1 FUN_1400023e8(void)

{
  char cVar1;
  
  cVar1 = FUN_14000307c();
  if (cVar1 != '\0') {
    cVar1 = FUN_14000307c();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_140003080();
  }
  return 0;
}

// ---- 0x140002410 FUN_140002410 (size=21) ----

undefined1 FUN_140002410(void)

{
  FUN_140003080();
  FUN_140003080();
  return 1;
}

// ---- 0x140002428 __scrt_dllmain_exception_filter (size=96) ----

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

// ---- 0x140002488 __scrt_dllmain_uninitialize_c (size=48) ----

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
  uVar2 = FUN_14000308c();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}

// ---- 0x1400024B8 FUN_1400024b8 (size=20) ----

void FUN_1400024b8(void)

{
  FUN_140003088();
  FUN_140003088();
  return;
}

// ---- 0x1400024CC FUN_1400024cc (size=58) ----

longlong FUN_1400024cc(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400060b0 = 1;
  }
  FUN_140002c94();
  cVar1 = FUN_140003078();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140003078();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140003084();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002508 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_1400028a4(5);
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

// ---- 0x140002594 FUN_140002594 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002621) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002594(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_14000260a;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000260a:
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

// ---- 0x14000262C __scrt_release_startup_lock (size=36) ----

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
    DAT_1400060a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002650 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400060b0 == '\0') || (param_2 == '\0')) {
    FUN_140003084();
    FUN_140003084();
  }
  return 1;
}

// ---- 0x14000267C _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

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

// ---- 0x1400026D8 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400026F0 FUN_1400026f0 (size=110) ----

ulonglong FUN_1400026f0(void)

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

// ---- 0x140002760 FUN_140002760 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002760(void)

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

// ---- 0x140002814 FUN_140002814 (size=6) ----

undefined8 FUN_140002814(void)

{
  return 1;
}

// ---- 0x14000281C FUN_14000281c (size=3) ----

undefined8 FUN_14000281c(void)

{
  return 0;
}

// ---- 0x140002820 FUN_140002820 (size=6) ----

undefined8 FUN_140002820(void)

{
  return 0x4000;
}

// ---- 0x140002828 FUN_140002828 (size=3) ----

undefined8 FUN_140002828(void)

{
  return 0;
}

// ---- 0x14000282C FUN_14000282c (size=3) ----

undefined8 FUN_14000282c(void)

{
  return 0;
}

// ---- 0x140002830 FUN_140002830 (size=14) ----

void FUN_140002830(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002837. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400060f0);
  return;
}

// ---- 0x14000284C FUN_14000284c (size=3) ----

undefined1 FUN_14000284c(void)

{
  return 1;
}

// ---- 0x140002850 FUN_140002850 (size=3) ----

void FUN_140002850(void)

{
  return;
}

// ---- 0x140002854 FUN_140002854 (size=3) ----

void FUN_140002854(void)

{
  return;
}

// ---- 0x140002858 FUN_140002858 (size=8) ----

undefined * FUN_140002858(void)

{
  return &DAT_140006108;
}

// ---- 0x140002860 FUN_140002860 (size=27) ----

void FUN_140002860(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001690();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002858();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x14000287C FUN_14000287c (size=12) ----

bool FUN_14000287c(void)

{
  return DAT_140006008 == 0;
}

// ---- 0x140002888 FUN_140002888 (size=8) ----

undefined * FUN_140002888(void)

{
  return &DAT_140006138;
}

// ---- 0x140002890 FUN_140002890 (size=8) ----

undefined * FUN_140002890(void)

{
  return &DAT_140006130;
}

// ---- 0x1400028A4 FUN_1400028a4 (size=5) ----

void FUN_1400028a4(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400028AC __scrt_get_show_window_mode (size=58) ----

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

// ---- 0x1400028F0 FUN_1400028f0 (size=3) ----

undefined8 FUN_1400028f0(void)

{
  return 0;
}

// ---- 0x1400028F4 FUN_1400028f4 (size=82) ----

bool FUN_1400028f4(void)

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

// ---- 0x140002948 FUN_140002948 (size=14) ----

void FUN_140002948(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000294f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_14000295c);
  return;
}

// ---- 0x140002958 FUN_140002958 (size=3) ----

undefined8 FUN_140002958(void)

{
  return 0;
}

// ---- 0x14000295C FUN_14000295c (size=90) ----

undefined8 FUN_14000295c(undefined8 *param_1)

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

// ---- 0x1400029B8 FUN_1400029b8 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400029b8(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400049c0; puVar1 < &DAT_1400049c0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400029F4 FUN_1400029f4 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400029f4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400049d0; puVar1 < &DAT_1400049d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002A30 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002A80 FUN_140002a80 (size=51) ----

/* WARNING: Removing unreachable block (ram,0x000140002aac) */

void FUN_140002a80(undefined *param_1)

{
  return;
}

// ---- 0x140002AB4 FUN_140002ab4 (size=23) ----

/* WARNING: Removing unreachable block (ram,0x000140002ac4) */

void FUN_140002ab4(void)

{
  return;
}

// ---- 0x140002ACC FUN_140002acc (size=55) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002acc(undefined *param_1)

{
  if ((param_1 == &DAT_140004580) && (DAT_140006118 != 0)) {
    (*(code *)DAT_140006118)();
  }
  return;
}

// ---- 0x140002B04 FUN_140002b04 (size=27) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002b04(void)

{
  if (DAT_140006118 != 0) {
    (*(code *)DAT_140006118)();
  }
  return;
}

// ---- 0x140002BC0 FUN_140002bc0 (size=76) ----

/* WARNING: Removing unreachable block (ram,0x000140002c05) */

void FUN_140002bc0(undefined *param_1,longlong param_2,undefined *param_3)

{
  return;
}

// ---- 0x140002C0C FUN_140002c0c (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002c0c(undefined *param_1,longlong param_2,undefined *param_3)

{
  if (((param_3 < param_1 + (-0x140004580 - param_2)) && (param_1 == &DAT_140004580)) &&
     (DAT_140006118 != 0)) {
    (*(code *)DAT_140006118)();
  }
  return;
}

// ---- 0x140002C94 FUN_140002c94 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002d7f) */
/* WARNING: Removing unreachable block (ram,0x000140002d6f) */
/* WARNING: Removing unreachable block (ram,0x000140002d4a) */
/* WARNING: Removing unreachable block (ram,0x000140002cce) */
/* WARNING: Removing unreachable block (ram,0x000140002cac) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002c94(void)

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
    _DAT_140006018 = 0x8000;
    _DAT_140006020 = 0xffffffffffffffff;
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
  _DAT_140006010 = 1;
  DAT_140006014 = 2;
  uVar7 = DAT_140006028 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140006010 = 2;
    DAT_140006014 = 6;
    uVar7 = DAT_140006028 & 0xffffffffffffffee;
  }
  DAT_140006028 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140006010 = 3;
      uVar5 = DAT_140006014 | 8;
      uVar7 = DAT_140006028;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140006010 = 5;
        uVar5 = DAT_140006014 | 0x28;
        uVar7 = DAT_140006028 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140006014 = DAT_140006014 | 0x68;
          _DAT_140006010 = 6;
          uVar5 = DAT_140006014;
          uVar7 = DAT_140006028 & 0xffffffffffffffd9;
        }
      }
      DAT_140006028 = uVar7;
      DAT_140006014 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140006028 = DAT_140006028 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140006124 = uVar8 & 0x400ff;
        DAT_140006028 = DAT_140006028 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140006124) {
          DAT_140006028 = DAT_140006028 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140006028 = DAT_140006028 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140002F30 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140006090 != 0;
}

// ---- 0x140003078 FUN_140003078 (size=3) ----

undefined1 FUN_140003078(void)

{
  return 1;
}

// ---- 0x14000307C FUN_14000307c (size=3) ----

undefined1 FUN_14000307c(void)

{
  return 1;
}

// ---- 0x140003080 FUN_140003080 (size=3) ----

undefined1 FUN_140003080(void)

{
  return 1;
}

// ---- 0x140003084 FUN_140003084 (size=3) ----

undefined1 FUN_140003084(void)

{
  return 1;
}

// ---- 0x140003088 FUN_140003088 (size=3) ----

undefined1 FUN_140003088(void)

{
  return 1;
}

// ---- 0x14000308C FUN_14000308c (size=3) ----

undefined8 FUN_14000308c(void)

{
  return 0;
}

// ---- 0x1400030A0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400030a0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400030C6 FUN_1400030c6 (size=29) ----

void FUN_1400030c6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400030E4 FUN_1400030e4 (size=23) ----

bool FUN_1400030e4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
