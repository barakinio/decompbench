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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=1051) ----
__int64 __fastcall sub_140001000(int a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4)
{
  __int64 v4; // r13
  __int64 v6; // rbp
  __int64 result; // rax
  int v10; // r15d
  double v11; // xmm6_8
  double v12; // xmm0_8
  double v13; // xmm0_8
  int v14; // edx
  unsigned __int64 v15; // r9
  unsigned __int64 v16; // rcx
  unsigned __int64 v17; // r8
  __m128i v18; // xmm0
  __m128i v19; // xmm0
  __m128i v20; // xmm0
  __m128i v21; // xmm0
  __int64 v22; // rcx
  int v23; // r9d
  int v24; // r10d
  unsigned int v25; // r11d
  int v26; // ecx
  int v27; // ecx
  int v28; // r8d
  int v29; // r12d
  int v30; // r15d
  int v31; // ecx
  int v32; // r9d
  __int64 v33; // r11
  __int64 v34; // rbx
  __int64 v35; // rbp
  __int64 v36; // rcx
  __int64 v37; // rdx
  __int64 v38; // rdx
  __int64 v39; // rcx
  __int64 v40; // rcx
  __int64 v41; // r10
  __int64 v42; // r14
  __int64 v43; // rdx
  __int64 v44; // rbp
  __int64 v45; // r8
  __int64 v46; // r8
  __int64 v47; // rbx
  __int64 v48; // r8
  __int64 v49; // r8
  __int64 v50; // rdx
  __int64 v51; // rdx
  __int64 v52; // rcx
  __int64 v53; // rcx
  int v54; // [rsp+20h] [rbp-1078h]
  int i; // [rsp+24h] [rbp-1074h]
  _DWORD v56[1024]; // [rsp+30h] [rbp-1068h]

  v4 = a1;
  v6 = 0;
  result = (unsigned int)(a1 / 2);
  v10 = result;
  if ( (int)result > 0 )
  {
    do
    {
      v11 = (double)(int)v6 * -6.283185307179586 / (double)(int)v4;
      v12 = cos(v11);
      v56[v6 + 512] = llround(v12 * 32768.0);
      v13 = sin(v11);
      result = llround(v13 * 32768.0);
      v56[v6] = result;
      v6 = (unsigned int)(v6 + 1);
    }
    while ( (int)v6 < v10 );
  }
  if ( (int)v4 <= 0 )
    goto LABEL_15;
  v14 = 0;
  if ( (unsigned int)v4 < 0x10 )
    goto LABEL_50;
  v15 = a2 - 2 + 2 * v4;
  v16 = a4 - 4 + 4 * v4;
  if ( a4 <= v15 && v16 >= a2 )
    goto LABEL_50;
  v17 = a3 - 4 + 4 * v4;
  if ( a4 <= v17 && v16 >= a3 )
    goto LABEL_50;
  if ( a3 <= v15 && v17 >= a2 )
    goto LABEL_50;
  do
  {
    result = v14;
    v14 += 16;
    v18 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result));
    *(__m128i *)(a3 + 4 * result) = _mm_srai_epi32(_mm_unpacklo_epi16(v18, v18), 0x10u);
    v19 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 8));
    *(__m128i *)(a3 + 4 * result + 16) = _mm_srai_epi32(_mm_unpacklo_epi16(v19, v19), 0x10u);
    v20 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 16));
    *(__m128i *)(a3 + 4 * result + 32) = _mm_srai_epi32(_mm_unpacklo_epi16(v20, v20), 0x10u);
    v21 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 24));
    *(__m128i *)(a4 + 4 * result) = (__m128i)0LL;
    *(__m128i *)(a4 + 4 * result + 16) = (__m128i)0LL;
    *(__m128i *)(a4 + 4 * result + 32) = (__m128i)0LL;
    *(__m128i *)(a3 + 4 * result + 48) = _mm_srai_epi32(_mm_unpacklo_epi16(v21, v21), 0x10u);
    *(__m128i *)(a4 + 4 * result + 48) = (__m128i)0LL;
  }
  while ( v14 < (v4 & 0x7FFFFFF0) );
  if ( v14 >= (int)v4 )
  {
LABEL_15:
    v23 = 0;
    v24 = 0;
    if ( (int)v4 <= 0 )
      goto LABEL_23;
  }
  else
  {
LABEL_50:
    do
    {
      v22 = v14++;
      *(_DWORD *)(a3 + 4 * v22) = *(__int16 *)(a2 + 2 * v22);
      *(_DWORD *)(a4 + 4 * v22) = 0;
    }
    while ( v14 < (int)v4 );
    v23 = 0;
    v24 = 0;
  }
  v25 = (int)v4 >> 1;
  do
  {
    if ( v24 < v23 )
    {
      v26 = *(_DWORD *)(a3 + 4LL * v24);
      *(_DWORD *)(a3 + 4LL * v24) = *(_DWORD *)(a3 + 4LL * v23);
      *(_DWORD *)(a3 + 4LL * v23) = v26;
      v27 = *(_DWORD *)(a4 + 4LL * v24);
      *(_DWORD *)(a4 + 4LL * v24) = *(_DWORD *)(a4 + 4LL * v23);
      *(_DWORD *)(a4 + 4LL * v23) = v27;
    }
    result = v25;
    if ( v25 != 0 )
    {
      do
      {
        if ( ((unsigned int)result & v23) == 0 )
          break;
        v23 ^= result;
        result = (unsigned int)((int)result >> 1);
      }
      while ( (_DWORD)result != 0 );
    }
    v23 ^= result;
    ++v24;
  }
  while ( v24 < (int)v4 );
LABEL_23:
  v28 = 2;
  for ( i = 2; v28 <= (int)v4; i = v28 )
  {
    v29 = v28 >> 1;
    result = (unsigned int)((int)v4 / v28);
    v30 = 0;
    v31 = (int)v4 / v28;
    v54 = (int)v4 / v28;
    do
    {
      v32 = 0;
      if ( v29 > 0 )
      {
        do
        {
          v33 = v32 + v30 + v29;
          v34 = *(int *)(a4 + 4 * v33);
          v35 = *(int *)(a3 + 4 * v33);
          v36 = v32 * v31;
          result = v34 * (int)v56[v36];
          v37 = v35 * (int)v56[v36 + 512] - result + 0x4000;
          if ( v37 < 0 )
          {
            result = 0x7FFF - v37;
            v38 = -((0x7FFF - v37) >> 15);
          }
          else
          {
            v38 = v37 >> 15;
          }
          v39 = v35 * (int)v56[v36] + v34 * (int)v56[v36 + 512] + 0x4000;
          if ( v39 < 0 )
          {
            result = 0x7FFF - v39;
            v40 = -((0x7FFF - v39) >> 15);
          }
          else
          {
            v40 = v39 >> 15;
          }
          v41 = v32 + v30;
          v42 = (int)v38;
          v43 = *(int *)(a3 + 4 * v41);
          v44 = *(int *)(a4 + 4 * v41);
          v45 = v42 + v43;
          if ( v42 + v43 < 0 )
          {
            result = 1 - v45;
            v46 = -((1 - v45) >> 1);
          }
          else
          {
            v46 = v45 >> 1;
          }
          v47 = (int)v40;
          *(_DWORD *)(a3 + 4 * v41) = v46;
          v48 = (int)v40 + v44;
          if ( v48 < 0 )
          {
            result = 1 - v48;
            v49 = -((1 - v48) >> 1);
          }
          else
          {
            v49 = v48 >> 1;
          }
          v50 = v43 - v42;
          *(_DWORD *)(a4 + 4 * v41) = v49;
          if ( v50 < 0 )
          {
            result = 1 - v50;
            v51 = -((1 - v50) >> 1);
          }
          else
          {
            v51 = v50 >> 1;
          }
          v52 = v44 - (int)v40;
          *(_DWORD *)(a3 + 4 * v33) = v51;
          if ( v44 - v47 < 0 )
          {
            result = 1 - v52;
            v53 = -((1 - v52) >> 1);
          }
          else
          {
            v53 = v52 >> 1;
          }
          ++v32;
          *(_DWORD *)(a4 + 4 * v33) = v53;
          v31 = v54;
        }
        while ( v32 < v29 );
        LODWORD(v4) = a1;
        v28 = i;
      }
      v30 += v28;
    }
    while ( v30 < (int)v4 );
    v28 *= 2;
  }
  return result;
}

// ---- 0x140001420 sub_140001420 (size=207) ----
void __fastcall sub_140001420(__int64 a1, int a2, __int64 a3, unsigned __int64 a4, __int64 a5)
{
  unsigned __int64 i; // r10
  __int64 v8; // r9
  __int64 j; // rax
  __int64 v10; // rcx
  __int64 v11; // rcx

  if ( a4 != 0 )
  {
    for ( i = 0; i < a4; ++i )
    {
      v8 = 0;
      for ( j = 0; (int)j < a2; j = (unsigned int)(j + 1) )
      {
        if ( (unsigned int)j <= i )
          v8 += *(__int16 *)(a1 + 2 * j) * (__int64)*(__int16 *)(a3 + 2 * (i - (unsigned int)j));
      }
      v10 = v8 + 0x4000;
      if ( v8 + 0x4000 < 0 )
        v11 = -((0x7FFF - v10) >> 15);
      else
        v11 = v10 >> 15;
      if ( v11 <= 0x7FFF )
      {
        if ( v11 < -32768 )
          LOWORD(v11) = 0x8000;
      }
      else
      {
        LOWORD(v11) = 0x7FFF;
      }
      *(_WORD *)(a5 + 2 * i) = v11;
    }
  }
}

// ---- 0x1400014F0 sub_1400014F0 (size=277) ----
__int16 __fastcall sub_1400014F0(
        __int16 a1,
        __int16 a2,
        __int16 a3,
        __int16 a4,
        __int16 a5,
        __int64 a6,
        unsigned __int64 a7,
        __int64 a8)
{
  __int16 v8; // r10
  __int16 v9; // r11
  __int64 v10; // rax
  __int16 v11; // r9
  __int64 v12; // rbx
  __int16 v13; // r8
  __int64 v14; // rdi
  unsigned __int64 v15; // rdx
  __int64 v16; // r12
  __int64 v17; // r15
  __int16 v18; // bx
  __int64 v19; // rax

  v8 = 0;
  v9 = 0;
  v10 = a4;
  v11 = 0;
  v12 = a3;
  v13 = 0;
  v14 = a2;
  v15 = 0;
  if ( a7 != 0 )
  {
    v16 = v10;
    v17 = v12;
    do
    {
      v18 = *(_WORD *)(a6 + 2 * v15);
      v19 = a5 * (__int64)v11 + v17 * v18 - a1 * (__int64)v9 - v14 * v13 + v16 * v8 + 0x4000;
      if ( v19 < 0 )
        v10 = -((0x7FFF - v19) >> 15);
      else
        v10 = v19 >> 15;
      if ( v10 <= 0x7FFF )
      {
        if ( v10 < -32768 )
          LOWORD(v10) = 0x8000;
      }
      else
      {
        LOWORD(v10) = 0x7FFF;
      }
      *(_WORD *)(a8 + 2 * v15) = v10;
      v11 = v8;
      ++v15;
      v13 = v9;
      v8 = v18;
      v9 = v10;
    }
    while ( v15 < a7 );
  }
  return v10;
}

// ---- 0x1400016A0 sub_1400016A0 (size=58) ----
int __fastcall sub_1400016A0(FILE *Stream, char *Format, _locale_t Locale, va_list ArgList)
{
  unsigned __int64 *v8; // rax

  v8 = _local_stdio_printf_options();
  return __stdio_common_vfprintf(*v8, Stream, Format, Locale, ArgList);
}

// ---- 0x1400016E0 main (size=1385) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v6; // rbx
  char *v7; // rsi
  __int64 v8; // r12
  char *v9; // rax
  FILE *v10; // rax
  size_t v11; // rax
  const char *v12; // rdx
  __int64 v13; // rcx
  char v14; // al
  int v15; // r14d
  int v16; // ebp
  size_t v17; // rax
  void *v18; // r15
  void *v19; // rax
  void *v20; // rdi
  int v21; // eax
  int v22; // ebp
  int j; // ebx
  void *v24; // rcx
  void *v25; // rcx
  void *v26; // rcx
  __int64 v27; // rcx
  char v28; // al
  int v29; // ebp
  size_t v30; // rax
  void *v31; // r14
  void *v32; // rax
  int v33; // eax
  int v34; // ebp
  int i; // ebx
  __int64 v36; // rcx
  char v37; // al
  __int64 v38; // rdi
  void *v39; // rbp
  void *v40; // r14
  void *v41; // rax
  void *v42; // r15
  int v43; // eax
  int v44; // ebx
  const char *v45; // rcx
  __int16 v46[8]; // [rsp+40h] [rbp-38h] BYREF
  char *EndPtr; // [rsp+90h] [rbp+18h] BYREF

  if ( argc >= 2 )
  {
    v6 = 4096;
    v7 = (char *)malloc(0x1000u);
    if ( v7 != nullptr )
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
            goto LABEL_23;
          }
          v7 = v9;
        }
        v10 = __acrt_iob_func(0);
        v11 = fread(&v7[v8], 1u, v6 - v8, v10);
        v8 += v11;
      }
      while ( v11 != 0 );
      v12 = argv[1];
      v13 = 0;
      do
      {
        v14 = v12[v13++];
        if ( v14 != aFir[v13 - 1] )
        {
          v27 = 0;
          do
          {
            v28 = v12[v27++];
            if ( v28 != aIir[v27 - 1] )
            {
              v36 = 0;
              while ( 1 )
              {
                v37 = v12[v36++];
                if ( v37 != aFft[v36 - 1] )
                  goto LABEL_64;
                if ( v36 == 4 )
                {
                  EndPtr = nullptr;
                  if ( argc != 3 )
                    goto LABEL_64;
                  v38 = strtol(argv[2], &EndPtr, 10);
                  if ( EndPtr == argv[2]
                    || *EndPtr != 0
                    || (unsigned int)(v38 - 2) > 0x3FE
                    || (((_DWORD)v38 - 1) & (unsigned int)v38) != 0 )
                  {
                    goto LABEL_64;
                  }
                  v39 = malloc(2 * v38);
                  v40 = malloc(4 * v38);
                  v41 = malloc(4 * v38);
                  v42 = v41;
                  if ( v39 != nullptr && v40 != nullptr && v41 != nullptr )
                  {
                    v43 = sub_140001D20(v7, v8, v39, (unsigned int)v38);
                    if ( v43 < 0 || v43 != (_DWORD)v38 )
                    {
                      free(v7);
                      free(v39);
                      free(v40);
                      v25 = v42;
                      goto LABEL_60;
                    }
                    sub_140001000(v38, (unsigned __int64)v39, (unsigned __int64)v40, (unsigned __int64)v42);
                    v44 = 0;
                    do
                    {
                      sub_140001E50("%d %d\n");
                      ++v44;
                    }
                    while ( v44 < (int)v38 );
                    free(v7);
                    free(v39);
                    free(v40);
                    free(v42);
                    return 0;
                  }
                  else
                  {
                    free(v7);
                    free(v39);
                    free(v40);
                    v26 = v42;
LABEL_63:
                    free(v26);
                    puts("ERR mem");
                    return 3;
                  }
                }
              }
            }
          }
          while ( v27 != 4 );
          if ( argc != 7 )
            goto LABEL_64;
          v29 = 0;
          while ( 1 )
          {
            v30 = strlen(argv[v29 + 2]);
            if ( (unsigned int)sub_140001C90((void *)argv[v29 + 2], v30) == 0 )
              goto LABEL_42;
            if ( ++v29 >= 5 )
            {
              v31 = malloc(0x30D40u);
              v32 = malloc(0x30D40u);
              v20 = v32;
              if ( v31 == nullptr || v32 == nullptr )
              {
                free(v7);
                free(v31);
                v26 = v20;
                goto LABEL_63;
              }
              v33 = sub_140001D20(v7, v8, v31, 100000);
              v34 = v33;
              if ( v33 < 0 )
              {
                free(v7);
                free(v31);
                v25 = v20;
                goto LABEL_60;
              }
              sub_1400014F0(v46[0], v46[1], v46[2], v46[3], v46[4], (__int64)v31, v33, (__int64)v20);
              for ( i = 0; i < v34; ++i )
                sub_140001E50("%d\n");
              free(v7);
              v24 = v31;
LABEL_40:
              free(v24);
              free(v20);
              return 0;
            }
          }
        }
      }
      while ( v13 != 4 );
      v15 = argc - 2;
      if ( (unsigned int)(argc - 3) > 7 )
      {
LABEL_64:
        free(v7);
        v45 = "ERR usage";
        goto LABEL_61;
      }
      v16 = 0;
      while ( 1 )
      {
        v17 = strlen(argv[v16 + 2]);
        if ( (unsigned int)sub_140001C90((void *)argv[v16 + 2], v17) == 0 )
          break;
        if ( ++v16 >= v15 )
        {
          v18 = malloc(0x30D40u);
          v19 = malloc(0x30D40u);
          v20 = v19;
          if ( v18 == nullptr || v19 == nullptr )
          {
            free(v7);
            free(v18);
            v26 = v20;
            goto LABEL_63;
          }
          v21 = sub_140001D20(v7, v8, v18, 100000);
          v22 = v21;
          if ( v21 < 0 )
          {
            free(v7);
            free(v18);
            v25 = v20;
            goto LABEL_60;
          }
          sub_140001420((__int64)v46, v15, (__int64)v18, v21, (__int64)v20);
          for ( j = 0; j < v22; ++j )
            sub_140001E50("%d\n");
          free(v7);
          v24 = v18;
          goto LABEL_40;
        }
      }
LABEL_42:
      v25 = v7;
LABEL_60:
      free(v25);
      v45 = "ERR input";
LABEL_61:
      puts(v45);
      return 2;
    }
    else
    {
LABEL_23:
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

// ---- 0x140001C50 sub_140001C50 (size=55) ----
_BOOL8 __fastcall sub_140001C50(char *Src)
{
  size_t v2; // rax

  v2 = strlen(Src);
  return (unsigned int)sub_140001C90(Src, v2) != 0;
}

// ---- 0x140001C90 sub_140001C90 (size=144) ----
__int64 __fastcall sub_140001C90(void *Src, size_t Size, _WORD *a3)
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

// ---- 0x140001D20 sub_140001D20 (size=289) ----
__int64 __fastcall sub_140001D20(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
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

// ---- 0x140001E50 sub_140001E50 (size=85) ----
int sub_140001E50(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = __acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return __stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001EB0 sub_140001EB0 (size=173) ----
char *__fastcall sub_140001EB0(_QWORD *a1)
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

// ---- 0x140002288 sub_140002288 (size=10) ----
void sub_140002288()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002898 sub_140002898 (size=11) ----
void sub_140002898()
{
  dword_140006110 = 0;
}

// ---- 0x1400028A8 nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140002958 sub_140002958 (size=3) ----
__int64 sub_140002958()
{
  return 0;
}

// ---- 0x140002A34 sub_140002A34 (size=4) ----
__int64 __fastcall sub_140002A34(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140002A38 sub_140002A38 (size=4) ----
__int64 __fastcall sub_140002A38(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140002A7C nullsub_4 (size=3) ----
void nullsub_4()
{
  ;
}

// ---- 0x140002B40 sub_140002B40 (size=11) ----
__int64 __fastcall sub_140002B40(__int64 a1)
{
  return _InterlockedExchange64(&_castguard_check_failure_user_handled_fptr, a1);
}

// ---- 0x140002BBC nullsub_5 (size=3) ----
void nullsub_5()
{
  ;
}

// ---- 0x140002C90 sub_140002C90 (size=3) ----
__int64 sub_140002C90()
{
  return 0;
}

// ---- 0x1400030A0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400030C0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
