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

- Program: `p05_exc`
- Variant: `B0`
- Decompiler track: `ida`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p05_exc / B0

## File
- binary: `p05_exc.exe`
- sha256: `77bf407f4acc5e6d7feff201be86d6ec1b87cbe2fb67c57845f4f6cb4464e705`
- size: 18944 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2120 (VA 0x140002120)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x2ABD | 0x2C00 | 5.489 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x1148 | 0x1200 | 3.965 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x1C0 | 0x200 | 1.747 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x3B4 | 0x400 | 3.860 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x2C | 0x200 | 0.668 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (7): `longjmp`, `__C_specific_handler`, `__intrinsic_setjmp`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (33): `fread`, `puts`, `__stdio_common_vfprintf`, `free`, `malloc`, `realloc`, `_seh_filter_exe`, `_set_app_type`, `__acrt_iob_func`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`, `__setusermatherr`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x1400060C0)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

123 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004038 | .rdata | ascii | `&N` |
| 0x140004048 | .rdata | ascii | `HN` |
| 0x140004050 | .rdata | ascii | `RN` |
| 0x140004058 | .rdata | ascii | `jN` |
| 0x140004078 | .rdata | ascii | `>Q` |
| 0x1400040A0 | .rdata | ascii | `"O` |
| 0x1400040A8 | .rdata | ascii | `*O` |
| 0x1400040B0 | .rdata | ascii | `4O` |
| 0x1400040B8 | .rdata | ascii | `>O` |
| 0x1400040C0 | .rdata | ascii | `PO` |
| 0x1400040D0 | .rdata | ascii | `tO` |
| 0x140004120 | .rdata | ascii | `&P` |
| 0x140004128 | .rdata | ascii | `0P` |
| 0x140004130 | .rdata | ascii | `:P` |
| 0x140004138 | .rdata | ascii | `hP` |
| 0x140004140 | .rdata | ascii | `~P` |
| 0x140004180 | .rdata | ascii | `$Q` |
| 0x140004188 | .rdata | ascii | `\`O` |
| 0x140004198 | .rdata | ascii | `p-` |
| 0x1400041A0 | .rdata | ascii | `p-` |
| 0x1400041B0 | .rdata | ascii | `0:` |
| 0x1400041B8 | .rdata | ascii | `0:` |
| 0x140004510 | .rdata | ascii | `LE` |
| 0x14000453C | .rdata | ascii | `w5` |
| 0x140004544 | .rdata | ascii | `b6` |
| 0x140004554 | .rdata | ascii | `@8` |
| 0x140004564 | .rdata | ascii | `@:` |
| 0x140004920 | .rdata | ascii | `@:` |
| 0x140004990 | .rdata | ascii | `P:` |
| 0x1400049DC | .rdata | ascii | `b&` |
| 0x1400049E4 | .rdata | ascii | `b&` |
| 0x140004BA0 | .rdata | ascii | `:N` |
| 0x140004BA8 | .rdata | ascii | `0L` |
| 0x140004BB8 | .rdata | ascii | `H@` |
| 0x140004BBC | .rdata | ascii | `pL` |
| 0x140004BC8 | .rdata | ascii | `0Q` |
| 0x140004C20 | .rdata | ascii | `&N` |
| 0x140004C30 | .rdata | ascii | `HN` |
| 0x140004C38 | .rdata | ascii | `RN` |
| 0x140004C40 | .rdata | ascii | `jN` |
| 0x140004C60 | .rdata | ascii | `>Q` |
| 0x140004C88 | .rdata | ascii | `"O` |
| 0x140004C90 | .rdata | ascii | `*O` |
| 0x140004C98 | .rdata | ascii | `4O` |
| 0x140004CA0 | .rdata | ascii | `>O` |
| 0x140004CA8 | .rdata | ascii | `PO` |
| 0x140004CB8 | .rdata | ascii | `tO` |
| 0x140004D08 | .rdata | ascii | `&P` |
| 0x140004D10 | .rdata | ascii | `0P` |
| 0x140004D18 | .rdata | ascii | `:P` |
| 0x140004D20 | .rdata | ascii | `hP` |
| 0x140004D28 | .rdata | ascii | `~P` |
| 0x140004D68 | .rdata | ascii | `$Q` |
| 0x140004D70 | .rdata | ascii | `\`O` |
| 0x140004D82 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004D9C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004DB2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004DC8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004DE2 | .rdata | ascii | `InitializeSListHead` |
| 0x140004DF8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004E16 | .rdata | ascii | `GetStartupInfoW` |
| 0x140004E28 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004E3A | .rdata | ascii | `KERNEL32.dll` |
| 0x140004E4A | .rdata | ascii | `longjmp` |
| 0x140004E54 | .rdata | ascii | `__C_specific_handler` |
| 0x140004E6C | .rdata | ascii | `__intrinsic_setjmp` |
| 0x140004E82 | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140004EA2 | .rdata | ascii | `__current_exception` |
| 0x140004EB8 | .rdata | ascii | `__current_exception_context` |
| 0x140004ED4 | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140004EE4 | .rdata | utf16 | `l5` |
| 0x140004EE8 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004EFA | .rdata | ascii | `fread` |
| 0x140004F02 | .rdata | ascii | `puts` |
| 0x140004F0A | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140004F24 | .rdata | ascii | `free` |
| 0x140004F2C | .rdata | ascii | `malloc` |
| 0x140004F36 | .rdata | ascii | `realloc` |
| 0x140004F40 | .rdata | ascii | `_seh_filter_exe` |
| 0x140004F52 | .rdata | ascii | `_set_app_type` |
| 0x140004F5E | .rdata | utf16 | `e[` |
| 0x140004F62 | .rdata | ascii | `__setusermatherr` |
| 0x140004F76 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004F90 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004FB2 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004FD4 | .rdata | ascii | `_initterm` |
| 0x140004FE0 | .rdata | ascii | `_initterm_e` |
| 0x140004FEE | .rdata | ascii | `exit` |
| 0x140004FF6 | .rdata | ascii | `_exit` |
| 0x140004FFE | .rdata | ascii | `_set_fmode` |
| 0x14000500C | .rdata | ascii | `__p___argc` |
| 0x14000501A | .rdata | ascii | `__p___argv` |
| 0x140005028 | .rdata | ascii | `_cexit` |
| 0x140005032 | .rdata | ascii | `_c_exit` |
| 0x14000503C | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x14000506A | .rdata | ascii | `_configthreadlocale` |
| 0x140005080 | .rdata | ascii | `_set_new_mode` |
| 0x14000508C | .rdata | utf16 | `eM` |
| 0x140005090 | .rdata | ascii | `__p__commode` |
| 0x1400050A0 | .rdata | ascii | `_seh_filter_dll` |
| 0x1400050B2 | .rdata | ascii | `_initialize_onexit_table` |
| 0x1400050CE | .rdata | ascii | `_register_onexit_function` |
| 0x1400050EA | .rdata | ascii | `_execute_onexit_table` |
| 0x140005102 | .rdata | ascii | `_crt_atexit` |
| 0x140005110 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x140005126 | .rdata | ascii | `terminate` |
| 0x140005130 | .rdata | ascii | `ucrtbased.dll` |
| 0x14000513C | .rdata | utf16 | `l<` |
| 0x140005140 | .rdata | ascii | `memcpy` |
| 0x140006000 | .data | ascii | `depth` |
| 0x140006008 | .data | ascii | `syntax` |
| 0x140006010 | .data | ascii | `syntax` |
| 0x140006018 | .data | ascii | `syntax` |
| 0x140006020 | .data | ascii | `range` |
| 0x140006028 | .data | ascii | `fault` |
| 0x140006030 | .data | ascii | `syntax` |
| 0x140006038 | .data | ascii | `range` |
| 0x140006040 | .data | ascii | `div0` |
| 0x140006048 | .data | ascii | `syntax` |
| 0x140006050 | .data | ascii | `ERR mem` |
| 0x140006058 | .data | ascii | `%ld` |
| 0x140006060 | .data | ascii | `ERR %s %ld` |
| 0x140006101 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  804d0000 00000000 9a4d0000 00000000
140004010  b04d0000 00000000 c64d0000 00000000
140004020  e04d0000 00000000 f64d0000 00000000
140004030  144e0000 00000000 264e0000 00000000
140004040  00000000 00000000 484e0000 00000000
140004050  524e0000 00000000 6a4e0000 00000000
140004060  804e0000 00000000 a04e0000 00000000
140004070  b64e0000 00000000 3e510000 00000000
140004080  00000000 00000000 f84e0000 00000000
140004090  004f0000 00000000 084f0000 00000000
1400040A0  224f0000 00000000 2a4f0000 00000000
1400040B0  344f0000 00000000 3e4f0000 00000000
1400040C0  504f0000 00000000 e64e0000 00000000
1400040D0  744f0000 00000000 8e4f0000 00000000
1400040E0  b04f0000 00000000 d24f0000 00000000
1400040F0  de4f0000 00000000 ec4f0000 00000000
140004100  f44f0000 00000000 fc4f0000 00000000
140004110  0a500000 00000000 18500000 00000000
140004120  26500000 00000000 30500000 00000000
140004130  3a500000 00000000 68500000 00000000
140004140  7e500000 00000000 8e500000 00000000
140004150  9e500000 00000000 b0500000 00000000
140004160  cc500000 00000000 e8500000 00000000
140004170  00510000 00000000 0e510000 00000000
140004180  24510000 00000000 604f0000 00000000
140004190  00000000 00000000 702d0040 01000000
1400041A0  702d0040 01000000 103a0040 01000000
1400041B0  303a0040 01000000 303a0040 01000000
1400041C0  00000000 00000000 f3390040 01000000
1400041D0  00000000 00000000 601e0040 01000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  901d0040 01000000 501e0040 01000000
140004200  00000000 00000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  40010000 00000000 00000000 00000000
140004240  00000000 00000000 00000000 00000000
140004250  00000000 00000000 00000000 00000000
140004260  00000000 00000000 00000000 00000000
140004270  00000000 00000000 00000000 00000000
140004280  00000000 00000000 c0600040 01000000
140004290  00000000 00000000 00000000 00000000
1400042A0  98410040 01000000 a8410040 01000000
1400042B0  00000000 00000000 00000000 00000000
1400042C0  00010000 00000000 00000000 00000000
1400042D0  00000000 00000000 00000000 00000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00000000 00000000
140004330  00450040 01000000 00000000 00000000
140004340  00000000 00000000 a0410040 01000000
140004350  b0410040 01000000 b8410040 01000000
140004360  c0410040 01000000 c8410040 01000000
140004370  00000000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  00000000 00000000 00000000 00000000
1400043E0  00000000 00000000 00000000 00000000
1400043F0  00000000 00000000 00000000 00000000
140004400  00000000 00000000 00000000 00000000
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
140004500  18000000 03800380 18450000 34000000
140004510  4c450000 20000000 6e1d0000 a0220000
140004520  e7220000 97260000 8e2d0000 952f0000
140004530  c0310000 ef340000 05350000 77350000
140004540  e2350000 62360000 8a360000 00100000
140004550  10280000 40380000 46000000 a0390000
140004560  53000000 403a0000 7d000000 00000000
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
1400048C0  011b0200 1b012d00 01180100 18420000
1400048D0  01090100 09820000 01090100 09a20000
1400048E0  01090100 09820000 01180100 18620000
1400048F0  01180100 18620000 01090100 09a20000
140004900  01070200 07011100 090d0100 0d220000
140004910  bc380000 01000000 5d1d0000 751d0000
140004920  403a0000 751d0000 01020100 02500000
140004930  01040100 04420000 01040100 04420000
140004940  01040100 04420000 01040100 04420000
140004950  01040100 04620000 01040100 04820000
140004960  01040100 04420000 01040100 04420000
140004970  01040100 04420000 09040100 04c20000
140004980  bc380000 01000000 c51e0000 0a200000
140004990  503a0000 0a200000 01060200 06320250
1400049A0  01040100 04420000 01090100 09420000
1400049B0  01090100 09620000 01090100 09820000
1400049C0  01090100 09620000 09090100 09a20000
1400049D0  bc380000 01000000 ff250000 62260000
1400049E0  803a0000 62260000 01060200 06320250
1400049F0  01040100 04820000 01080100 08420000
140004A00  01080100 08420000 010c0100 0c420000
140004A10  010a0300 0ac20670 05600000 01170100
140004A20  17620000 01040100 04420000 01040100
140004A30  04420000 01040100 04420000 01040100
140004A40  04420000 01040100 04420000 01040100
140004A50  04420000 01090100 09420000 010e0100
140004A60  0e620000 01040100 04620000 01060200
140004A70  06720270 01040100 04420000 01040100
140004A80  04420000 01040100 04620000 01040100
140004A90  04220000 01090300 09011400 02700000
140004AA0  01040100 04620000 01040100 04420000
140004AB0  01040100 04420000 01090100 09620000
140004AC0  010a0400 0a340600 0a320670 010a0400
140004AD0  0a340600 0a320670 01090100 09220000
140004AE0  01090100 09420000 01090100 09220000
140004AF0  01040100 04620000 01090100 09420000
140004B00  01090100 09620000 01090100 09620000
140004B10  01090100 09420000 01090100 09420000
140004B20  01090100 09420000 01090100 09420000
140004B30  01130100 13420000 01130100 13420000
140004B40  01130100 13420000 01130100 13420000
140004B50  01130100 13420000 19150200 06b20230
140004B60  d0360000 50000000 01040100 04220000
140004B70  01000000 00000000 01000000 01130100
140004B80  13a20000 01180100 18420000 00000000
140004B90  01000000 e84b0000 00000000 00000000
140004BA0  3a4e0000 00400000 304c0000 00000000
140004BB0  00000000 d44e0000 48400000 704c0000
140004BC0  00000000 00000000 30510000 88400000
140004BD0  00000000 00000000 00000000 00000000
140004BE0  00000000 00000000 804d0000 00000000
140004BF0  9a4d0000 00000000 b04d0000 00000000
140004C00  c64d0000 00000000 e04d0000 00000000
140004C10  f64d0000 00000000 144e0000 00000000
140004C20  264e0000 00000000 00000000 00000000
140004C30  484e0000 00000000 524e0000 00000000
140004C40  6a4e0000 00000000 804e0000 00000000
140004C50  a04e0000 00000000 b64e0000 00000000
140004C60  3e510000 00000000 00000000 00000000
140004C70  f84e0000 00000000 004f0000 00000000
140004C80  084f0000 00000000 224f0000 00000000
140004C90  2a4f0000 00000000 344f0000 00000000
140004CA0  3e4f0000 00000000 504f0000 00000000
140004CB0  e64e0000 00000000 744f0000 00000000
140004CC0  8e4f0000 00000000 b04f0000 00000000
140004CD0  d24f0000 00000000 de4f0000 00000000
140004CE0  ec4f0000 00000000 f44f0000 00000000
140004CF0  fc4f0000 00000000 0a500000 00000000
140004D00  18500000 00000000 26500000 00000000
140004D10  30500000 00000000 3a500000 00000000
140004D20  68500000 00000000 7e500000 00000000
140004D30  8e500000 00000000 9e500000 00000000
140004D40  b0500000 00000000 cc500000 00000000
140004D50  e8500000 00000000 00510000 00000000
140004D60  0e510000 00000000 24510000 00000000
140004D70  604f0000 00000000 00000000 00000000
140004D80  80045175 65727950 6572666f 726d616e
140004D90  6365436f 756e7465 72004102 47657443
140004DA0  75727265 6e745072 6f636573 73496400
140004DB0  45024765 74437572 72656e74 54687265
140004DC0  61644964 00001903 47657453 79737465
140004DD0  6d54696d 65417346 696c6554 696d6500
140004DE0  9903496e 69746961 6c697a65 534c6973
140004DF0  74486561 6400b705 53657455 6e68616e
140004E00  646c6564 45786365 7074696f 6e46696c
140004E10  74657200 00034765 74537461 72747570
140004E20  496e666f 5700a402 4765744d 6f64756c
140004E30  6548616e 646c6557 00004b45 524e454c
140004E40  33322e64 6c6c0000 39006c6f 6e676a6d
140004E50  70000800 5f5f435f 73706563 69666963
140004E60  5f68616e 646c6572 00001d00 5f5f696e
140004E70  7472696e 7369635f 7365746a 6d700000
140004E80  25005f5f 7374645f 74797065 5f696e66
140004E90  6f5f6465 7374726f 795f6c69 73740000
140004EA0  1b005f5f 63757272 656e745f 65786365
140004EB0  7074696f 6e001c00 5f5f6375 7272656e
140004EC0  745f6578 63657074 696f6e5f 636f6e74
140004ED0  65787400 56435255 4e54494d 45313430
140004EE0  442e646c 6c003500 5f5f6163 72745f69
140004EF0  6f625f66 756e6300 82046672 65616400
140004F00  fc047075 74730000 5c005f5f 73746469
140004F10  6f5f636f 6d6d6f6e 5f766670 72696e74
140004F20  66008404 66726565 0000d804 6d616c6c
140004F30  6f630000 05057265 616c6c6f 6300c302
140004F40  5f736568 5f66696c 7465725f 65786500
140004F50  c6025f73 65745f61 70705f74 79706500
140004F60  5b005f5f 73657475 7365726d 61746865
140004F70  72720000 b6005f63 6f6e6669 67757265
140004F80  5f6e6172 726f775f 61726776 00007101
140004F90  5f696e69 7469616c 697a655f 6e617272
140004FA0  6f775f65 6e766972 6f6e6d65 6e740000
140004FB0  3d015f67 65745f69 6e697469 616c5f6e
140004FC0  6172726f 775f656e 7669726f 6e6d656e
140004FD0  74007401 5f696e69 74746572 6d007501
140004FE0  5f696e69 74746572 6d5f6500 50046578
140004FF0  69740000 ea005f65 78697400 cb025f73
140005000  65745f66 6d6f6465 00004900 5f5f705f
140005010  5f5f6172 67630000 4a005f5f 705f5f5f
140005020  61726776 0000a400 5f636578 69740000
140005030  9f005f63 5f657869 7400b602 5f726567
140005040  69737465 725f7468 72656164 5f6c6f63
140005050  616c5f65 78655f61 74657869 745f6361
140005060  6c6c6261 636b0000 b5005f63 6f6e6669
140005070  67746872 6561646c 6f63616c 6500ce02
140005080  5f736574 5f6e6577 5f6d6f64 65004d00
140005090  5f5f705f 5f636f6d 6d6f6465 0000c202
1400050A0  5f736568 5f66696c 7465725f 646c6c00
1400050B0  72015f69 6e697469 616c697a 655f6f6e
1400050C0  65786974 5f746162 6c650000 b5025f72
1400050D0  65676973 7465725f 6f6e6578 69745f66
1400050E0  756e6374 696f6e00 e5005f65 78656375
1400050F0  74655f6f 6e657869 745f7461 626c6500
140005100  c2005f63 72745f61 74657869 7400c100
140005110  5f637274 5f61745f 71756963 6b5f6578
140005120  69740000 4b057465 726d696e 61746500
140005130  75637274 62617365 642e646c 6c003c00
140005140  6d656d63 70790000
~~~

.data
~~~
140006000  64657074 68000000 73796e74 61780000
140006010  73796e74 61780000 73796e74 61780000
140006020  72616e67 65000000 6661756c 74000000
140006030  73796e74 61780000 72616e67 65000000
140006040  64697630 00000000 73796e74 61780000
140006050  45525220 6d656d00 256c640a 00000000
140006060  45525220 25732025 6c640a00 ffffffff
140006070  01000000 00000000 01000000 02000000
140006080  00000800 00000000 00000002 00000000
140006090  ffffffff ffffffff 00000000 00000000
1400060A0  00000000 00000000 00000000 00000000
1400060B0  00000000 00000000 00000000 00000000
1400060C0  32a2df2d 992b0000 00000000 00000000
1400060D0  00000000 00000000 00000000 00000000
1400060E0  00000000 00000000 00000000 00000000
1400060F0  00000000 00000000 00000000 00000000
140006100  cd5d20d2 66d4ffff 00000000 00000000
140006110  01000000 00000000 00000000 00000000
140006120  00000000 00000000 00000000 00000000
140006130  00000000 00000000 00000000 00000000
140006140  00000000 00000000 00000000 00000000
140006150  00000000 00000000 00000000 00000000
140006160  00000000 00000000 00000000 00000000
140006170  00000000 00000000 00000000 00000000
140006180  00000000 00000000 00000000 00000000
140006190  00000000 00000000 00000000 00000000
1400061A0  00000000 00000000 00000000 00000000
1400061B0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400042A0 -> 140004198 "p-"  a8410040 01000000
140004348 -> 1400041A0 "p-"  b0410040 01000000
140004350 -> 1400041B0 "0:"  b8410040 01000000
140004358 -> 1400041B8 "0:"  c0410040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001BDC  add rdx,rcx
140001BDF  mov rcx,rdx
140001BE2  lea rdx,[rsp+70h]
140001BE7  mov qword ptr [rsp+20h],rdx
140001BEC  lea r9,[rsp+3Ch]
140001BF1  lea r8,[rsp+38h]
140001BF6  mov rdx,rax
140001BF9  call 0000000140001000
140001BFE  mov dword ptr [rsp+44h],eax
140001C02  cmp dword ptr [rsp+44h],0
140001C07  jne 0000000140001C1C
140001C09  mov edx,dword ptr [rsp+38h]
140001C0D  lea rcx,[0000000140006058h]
140001C14  call 0000000140001CD0
140001C19  nop
140001C1A  jmp 0000000140001C49
140001C1C  mov r8d,dword ptr [rsp+3Ch]
140001C21  mov rdx,qword ptr [rsp+70h]
140001C26  lea rcx,[0000000140006060h]
140001C2D  call 0000000140001CD0
~~~

---

## CLI contract

# p05_exc — CLI contract

    p05_exc

Read one expression per line from stdin. Expressions use decimal integers,
parentheses and the operators `+ - * / % @`. For each line, print a signed
decimal result or `ERR <name> <offset>` on stdout. Offsets are zero-based
byte positions within the line.

Exit 0 on success. Error codes are 2 for `syntax`, 3 for `div0` or `ERR mem`,
4 for `depth`, 5 for `fault` and 6 for `range`.

Example: the input line `1+2*3` produces `7`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p05_exc
 * variant: B0
 * binary_sha256: 77bf407f4acc5e6d7feff201be86d6ec1b87cbe2fb67c57845f4f6cb4464e705
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=301) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2, _DWORD *a3, _DWORD *a4, _QWORD *a5)
{
  __int64 v6; // [rsp+0h] [rbp-168h] BYREF
  __int64 v7; // [rsp+20h] [rbp-148h] BYREF
  __int64 v8; // [rsp+28h] [rbp-140h]
  __int64 v9; // [rsp+30h] [rbp-138h]
  int v10; // [rsp+38h] [rbp-130h]
  _BYTE v11[256]; // [rsp+40h] [rbp-128h] BYREF
  __int64 v12; // [rsp+140h] [rbp-28h]
  int v13; // [rsp+148h] [rbp-20h]
  unsigned int v14; // [rsp+14Ch] [rbp-1Ch]
  int v15; // [rsp+150h] [rbp-18h]

  v7 = a1;
  v8 = a2;
  v9 = 0;
  v10 = 0;
  v12 = 0;
  v13 = 0;
  v14 = 0;
  v15 = 0;
  if ( (unsigned int)_intrinsic_setjmp(v11, &v6) != 0 )
  {
    *a4 = v13;
    *a5 = v12;
    return v14;
  }
  else
  {
    v15 = sub_140001220(&v7);
    sub_1400011B0(&v7);
    if ( v9 != v8 )
      sub_140001140(&v7, aSyntax, 2, v9);
    *a3 = v15;
    *a4 = 0;
    *a5 = 0;
    return 0;
  }
}

// ---- 0x140001140 sub_140001140 (size=93) ----
void __fastcall __noreturn sub_140001140(__int64 a1, __int64 a2, int a3, int a4)
{
  *(_QWORD *)(a1 + 288) = a2;
  *(_DWORD *)(a1 + 300) = a3;
  *(_DWORD *)(a1 + 296) = a4;
  longjmp((_JBTYPE *)(a1 + 32), 1);
}

// ---- 0x1400011B0 sub_1400011B0 (size=101) ----
unsigned __int64 __fastcall sub_1400011B0(_QWORD *a1)
{
  unsigned __int64 result; // rax

  while ( 1 )
  {
    result = (unsigned __int64)a1;
    if ( a1[2] >= a1[1] )
      break;
    if ( *(_BYTE *)(*a1 + a1[2]) != 32 )
    {
      result = (unsigned int)*(char *)(*a1 + a1[2]);
      if ( (_DWORD)result != 9 )
        break;
    }
    ++a1[2];
  }
  return result;
}

// ---- 0x140001220 sub_140001220 (size=212) ----
__int64 __fastcall sub_140001220(_QWORD *a1)
{
  char v2; // [rsp+20h] [rbp-28h]
  unsigned int v3; // [rsp+24h] [rbp-24h]
  int v4; // [rsp+28h] [rbp-20h]

  v3 = sub_140001830(a1);
  while ( 1 )
  {
    sub_1400011B0(a1);
    if ( a1[2] >= a1[1] )
      break;
    v2 = *(_BYTE *)(*a1 + a1[2]);
    if ( v2 != 43 && v2 != 45 )
      break;
    ++a1[2];
    v4 = sub_140001830(a1);
    if ( v2 == 43 )
      v3 += v4;
    else
      v3 -= v4;
  }
  return v3;
}

// ---- 0x140001300 sub_140001300 (size=1316) ----
__int64 __fastcall sub_140001300(__int64 a1)
{
  _BYTE v2[4]; // [rsp+20h] [rbp-38h] BYREF
  unsigned int v3; // [rsp+24h] [rbp-34h]
  char v4; // [rsp+28h] [rbp-30h]
  unsigned int v5; // [rsp+2Ch] [rbp-2Ch]
  unsigned int v6; // [rsp+30h] [rbp-28h]
  int v7; // [rsp+34h] [rbp-24h]
  __int64 v8; // [rsp+38h] [rbp-20h]
  __int64 v9; // [rsp+40h] [rbp-18h]

  v7 = *(_DWORD *)(a1 + 24) + 1;
  *(_DWORD *)(a1 + 24) = v7;
  if ( v7 > 24 )
  {
    --*(_DWORD *)(a1 + 24);
    sub_140001140(a1, (__int64)aDepth, 4, *(_QWORD *)(a1 + 16));
  }
  sub_1400011B0((_QWORD *)a1);
  if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8) )
  {
    --*(_DWORD *)(a1 + 24);
    sub_140001140(a1, (__int64)aSyntax_0, 2, *(_QWORD *)(a1 + 16));
  }
  v4 = *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16));
  switch ( v4 )
  {
    case '(':
      ++*(_QWORD *)(a1 + 16);
      v3 = sub_140001220((_QWORD *)a1);
      sub_1400011B0((_QWORD *)a1);
      if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8) || *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) != 41 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aSyntax_1, 2, *(_QWORD *)(a1 + 16));
      }
      ++*(_QWORD *)(a1 + 16);
      break;
    case '+':
      ++*(_QWORD *)(a1 + 16);
      v3 = sub_140001300(a1);
      break;
    case '-':
      ++*(_QWORD *)(a1 + 16);
      v3 = -(int)sub_140001300(a1);
      break;
    case '@':
      v5 = 0;
      v2[0] = 0;
      ++*(_QWORD *)(a1 + 16);
      sub_1400011B0((_QWORD *)a1);
      v8 = *(_QWORD *)(a1 + 16);
      if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8)
        || *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) < 48
        || *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) > 57 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aSyntax_2, 2, *(_QWORD *)(a1 + 16));
      }
      while ( *(_QWORD *)(a1 + 16) < *(_QWORD *)(a1 + 8)
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) >= 48
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) <= 57 )
      {
        v5 = 10 * v5 + *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) - 48;
        if ( v5 > 0xFFFF )
        {
          --*(_DWORD *)(a1 + 24);
          sub_140001140(a1, (__int64)aRange, 6, v8);
        }
        ++*(_QWORD *)(a1 + 16);
      }
      if ( (unsigned int)sub_140001D30(v5, v2) == 0 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aFault, 5, v8);
      }
      v3 = v2[0];
      break;
    default:
      if ( *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) < 48 || *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) > 57 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aSyntax_3, 2, *(_QWORD *)(a1 + 16));
      }
      v6 = 0;
      v9 = *(_QWORD *)(a1 + 16);
      while ( *(_QWORD *)(a1 + 16) < *(_QWORD *)(a1 + 8)
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) >= 48
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) <= 57 )
      {
        v6 = 10 * v6 + *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) - 48;
        if ( v6 > 0xFFFF )
        {
          --*(_DWORD *)(a1 + 24);
          sub_140001140(a1, (__int64)aRange_0, 6, v9);
        }
        ++*(_QWORD *)(a1 + 16);
      }
      v3 = v6;
      break;
  }
  --*(_DWORD *)(a1 + 24);
  return v3;
}

// ---- 0x140001830 sub_140001830 (size=339) ----
__int64 __fastcall sub_140001830(_QWORD *a1)
{
  char v2; // [rsp+20h] [rbp-28h]
  signed int v3; // [rsp+24h] [rbp-24h]
  int v4; // [rsp+28h] [rbp-20h]
  __int64 v5; // [rsp+30h] [rbp-18h]

  v3 = sub_140001300((__int64)a1);
  while ( 1 )
  {
    sub_1400011B0(a1);
    if ( a1[2] >= a1[1] )
      break;
    v2 = *(_BYTE *)(*a1 + a1[2]);
    if ( v2 != 42 && v2 != 47 && v2 != 37 )
      break;
    v5 = a1[2];
    a1[2] = v5 + 1;
    v4 = sub_140001300((__int64)a1);
    if ( v2 == 42 )
    {
      v3 *= v4;
    }
    else
    {
      if ( v4 == 0 )
        sub_140001140((__int64)a1, (__int64)aDiv0, 3, v5);
      if ( v2 == 47 )
      {
        if ( v3 == 0x80000000 && v4 == -1 )
          v3 = 0x80000000;
        else
          v3 /= v4;
      }
      else if ( v3 == 0x80000000 && v4 == -1 )
      {
        v3 = 0;
      }
      else
      {
        v3 %= v4;
      }
    }
  }
  return (unsigned int)v3;
}

// ---- 0x140001990 sub_140001990 (size=274) ----
char *__fastcall sub_140001990(_QWORD *a1)
{
  FILE *v2; // rax
  size_t Size; // [rsp+20h] [rbp-38h]
  __int64 v4; // [rsp+28h] [rbp-30h]
  char *Block; // [rsp+30h] [rbp-28h]
  char *v6; // [rsp+38h] [rbp-20h]
  size_t v7; // [rsp+40h] [rbp-18h]

  Size = 4096;
  v4 = 0;
  Block = (char *)malloc(0x1000u);
  if ( Block == nullptr )
    return nullptr;
  do
  {
    if ( v4 == Size )
    {
      Size *= 2LL;
      v6 = (char *)realloc(Block, Size);
      if ( v6 == nullptr )
      {
        free(Block);
        return nullptr;
      }
      Block = v6;
    }
    v2 = __acrt_iob_func(0);
    v7 = fread(&Block[v4], 1u, Size - v4, v2);
    v4 += v7;
  }
  while ( v7 != 0 );
  *a1 = v4;
  return Block;
}

// ---- 0x140001AB0 sub_140001AB0 (size=437) ----
__int64 sub_140001AB0()
{
  unsigned __int64 v1; // [rsp+30h] [rbp-58h]
  int v2; // [rsp+38h] [rbp-50h] BYREF
  int v3; // [rsp+3Ch] [rbp-4Ch] BYREF
  int v4; // [rsp+40h] [rbp-48h]
  unsigned int v5; // [rsp+44h] [rbp-44h]
  unsigned int v6; // [rsp+48h] [rbp-40h]
  unsigned __int64 v7; // [rsp+50h] [rbp-38h]
  void *Block; // [rsp+58h] [rbp-30h]
  unsigned __int64 v9; // [rsp+60h] [rbp-28h] BYREF
  unsigned __int64 v10; // [rsp+68h] [rbp-20h]
  const char *v11; // [rsp+70h] [rbp-18h] BYREF

  v9 = 0;
  v1 = 0;
  Block = sub_140001990(&v9);
  v6 = 0;
  v4 = 0;
  if ( Block != nullptr )
  {
    while ( v1 < v9 )
    {
      v10 = v1;
      v2 = 0;
      v3 = 0;
      v11 = nullptr;
      while ( v1 < v9 && *((_BYTE *)Block + v1) != 10 )
        ++v1;
      v7 = v1;
      if ( v1 < v9 )
        ++v1;
      if ( v7 > v10 && *((char *)Block + v7 - 1) == 13 )
        --v7;
      v5 = sub_140001000((__int64)Block + v10, v7 - v10, &v2, &v3, &v11);
      if ( v5 != 0 )
      {
        sub_140001CD0("ERR %s %ld\n", v11, v3);
        if ( v4 == 0 )
        {
          v4 = 1;
          v6 = v5;
        }
      }
      else
      {
        sub_140001CD0("%ld\n", v2);
      }
    }
    free(Block);
    return v6;
  }
  else
  {
    puts(Buffer);
    return 3;
  }
}

// ---- 0x140001C70 sub_140001C70 (size=8) ----
void *sub_140001C70()
{
  return &unk_1400061A8;
}

// ---- 0x140001C80 sub_140001C80 (size=68) ----
int __fastcall sub_140001C80(FILE *a1, const char *a2, __crt_locale_pointers *a3, va_list a4)
{
  unsigned __int64 *v4; // rax

  v4 = (unsigned __int64 *)sub_140001C70();
  return __stdio_common_vfprintf(*v4, a1, a2, a3, a4);
}

// ---- 0x140001CD0 sub_140001CD0 (size=88) ----
__int64 sub_140001CD0(const char *a1, ...)
{
  FILE *v1; // rax
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, a1);
  v1 = __acrt_iob_func(1u);
  return (unsigned int)sub_140001C80(v1, a1, nullptr, va);
}

// ---- 0x140001D30 sub_140001D30 (size=83) ----
__int64 __fastcall sub_140001D30(unsigned int a1, _BYTE *a2)
{
  if ( a1 >= 0x40 )
    *a2 = MEMORY[0];
  else
    *a2 = (37 * a1 + 11) & 0x3F;
  return 1;
}

// ---- 0x140001D90 sub_140001D90 (size=188) ----
__int64 sub_140001D90()
{
  int v0; // eax

  sub_1400020C0();
  sub_140002100();
  sub_1400020E0();
  if ( (unsigned __int8)sub_1400024D0(1) == 0 )
    _report_securityfailure(7);
  sub_140002CD0();
  sub_1400027B0(sub_140002D20);
  if ( (unsigned int)sub_140002050() != 0 )
    _report_securityfailure(7);
  sub_140002990();
  if ( (unsigned int)sub_140002A60() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140002980();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_1400029D0() != 0 )
    sub_140002070();
  sub_140002B40();
  if ( (unsigned int)sub_140002B30() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x140001E50 sub_140001E50 (size=16) ----
__int64 sub_140001E50()
{
  sub_140002A10();
  return 0;
}

// ---- 0x140001E60 sub_140001E60 (size=27) ----
int sub_140001E60()
{
  int v0; // eax

  sub_140002C00();
  v0 = sub_140002970();
  return set_new_mode(v0);
}

// ---- 0x140001EA0 sub_140001EA0 (size=422) ----
__int64 sub_140001EA0()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140002480(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_1400022B0();
  if ( dword_140006120 == 1 )
    _report_securityfailure(7);
  if ( dword_140006120 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_140006120 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_1400041D0, (_PVFV *)&qword_1400041E0);
    dword_140006120 = 2;
  }
  sub_140002670(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_140002A90();
  if ( *v5 != nullptr && (unsigned __int8)sub_1400025E0(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_140002AA0();
  if ( *v6 != nullptr && (unsigned __int8)sub_1400025E0(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140002080();
  if ( (unsigned __int8)sub_140002B50() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_1400026A0(v1, 0);
  return Code;
}

// ---- 0x140002050 sub_140002050 (size=21) ----
errno_t sub_140002050()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_140002940();
  return configure_narrow_argv(v0);
}

// ---- 0x140002070 sub_140002070 (size=14) ----
int sub_140002070()
{
  return initialize_narrow_environment();
}

// ---- 0x140002080 sub_140002080 (size=62) ----
__int64 sub_140002080()
{
  get_initial_narrow_environment();
  _p___argv();
  _p___argc();
  return sub_140001AB0();
}

// ---- 0x1400020C0 sub_1400020C0 (size=20) ----
void sub_1400020C0()
{
  set_app_type(_crt_console_app);
}

// ---- 0x1400020E0 sub_1400020E0 (size=29) ----
int *sub_1400020E0()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_140002950();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x140002100 sub_140002100 (size=22) ----
errno_t sub_140002100()
{
  int v0; // eax

  v0 = sub_140002960();
  return set_fmode(v0);
}

// ---- 0x140002140 sub_140002140 (size=198) ----
__int64 __fastcall sub_140002140(__int64 a1, unsigned __int64 a2)
{
  __int64 i; // [rsp+0h] [rbp-38h]
  __int64 v4; // [rsp+8h] [rbp-30h]

  v4 = *(int *)(a1 + 60) + a1;
  for ( i = v4 + *(unsigned __int16 *)(v4 + 20) + 24;
        i != 40LL * *(unsigned __int16 *)(v4 + 6) + v4 + *(unsigned __int16 *)(v4 + 20) + 24;
        i += 40 )
  {
    if ( a2 >= *(unsigned int *)(i + 12) && a2 < (unsigned int)(*(_DWORD *)(i + 8) + *(_DWORD *)(i + 12)) )
      return i;
  }
  return 0;
}

// ---- 0x140002210 sub_140002210 (size=138) ----
bool __fastcall sub_140002210(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x1400022A0 sub_1400022A0 (size=10) ----
_TEB *sub_1400022A0()
{
  return NtCurrentTeb();
}

// ---- 0x1400022B0 sub_1400022B0 (size=98) ----
char sub_1400022B0()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_1400036A0() == 0 )
    return 0;
  StackBase = sub_1400022A0()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_140006128, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x140002320 sub_140002320 (size=47) ----
char sub_140002320()
{
  if ( (unsigned int)sub_1400036A0() != 0 )
  {
    sub_1400031B0();
  }
  else
  {
    if ( sub_140002050() != 0 )
      return 0;
    sub_140002070();
  }
  return 1;
}

// ---- 0x140002350 sub_140002350 (size=29) ----
bool sub_140002350()
{
  return (unsigned __int8)sub_1400024D0(0) != 0;
}

// ---- 0x140002370 sub_140002370 (size=48) ----
char sub_140002370()
{
  if ( (unsigned __int8)sub_1400039B0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_1400039B0() != 0 )
    return 1;
  sub_1400039C0();
  return 0;
}

// ---- 0x1400023A0 sub_1400023A0 (size=21) ----
char sub_1400023A0()
{
  sub_1400039C0();
  sub_1400039C0();
  return 1;
}

// ---- 0x1400023C0 sub_1400023C0 (size=102) ----
int __fastcall sub_1400023C0(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_1400036A0() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x140002430 sub_140002430 (size=48) ----
void sub_140002430()
{
  if ( (unsigned int)sub_1400036A0() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_1400039F0() == 0 )
  {
    cexit();
  }
}

// ---- 0x140002460 sub_140002460 (size=22) ----
__int64 sub_140002460()
{
  __int64 v0; // rcx

  sub_1400039E0(0);
  return sub_1400039E0(v0);
}

// ---- 0x140002480 sub_140002480 (size=74) ----
char __fastcall sub_140002480(int a1)
{
  if ( a1 == 0 )
    byte_140006130 = 1;
  sub_1400031B0();
  if ( (unsigned __int8)sub_1400039A0() == 0 )
    return 0;
  if ( (unsigned __int8)sub_1400039A0() != 0 )
    return 1;
  sub_1400039D0(0);
  return 0;
}

// ---- 0x1400024D0 sub_1400024D0 (size=261) ----
char __fastcall sub_1400024D0(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_140006131 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_1400036A0() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_140006150 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_140006150) != 0 )
      return 0;
  }
  byte_140006131 = 1;
  return 1;
}

// ---- 0x1400025E0 sub_1400025E0 (size=139) ----
bool __fastcall sub_1400025E0(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_140002210(0x140000000LL) )
    return false;
  v2 = sub_140002140(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140002670 sub_140002670 (size=47) ----
__int64 __fastcall sub_140002670(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_1400036A0();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_140006128, 0);
  }
  return result;
}

// ---- 0x1400026A0 sub_1400026A0 (size=63) ----
char __fastcall sub_1400026A0(unsigned __int8 a1, char a2)
{
  if ( byte_140006130 != 0 && a2 != 0 )
    return 1;
  sub_1400039D0(a1);
  sub_1400039D0(a1);
  return 1;
}

// ---- 0x1400026E0 sub_1400026E0 (size=125) ----
void (__cdecl *__fastcall sub_1400026E0(void (__cdecl *a1)()))()
{
  if ( Table._first == (_PVFV *)-1LL )
  {
    if ( crt_atexit(a1) != 0 )
      return nullptr;
    else
      return a1;
  }
  else if ( register_onexit_function(&Table, (_onexit_t)a1) != 0 )
  {
    return nullptr;
  }
  else
  {
    return a1;
  }
}

// ---- 0x140002760 sub_140002760 (size=75) ----
int __fastcall sub_140002760(void (__cdecl *a1)())
{
  if ( stru_140006150._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_140006150, (_onexit_t)a1);
}

// ---- 0x1400027B0 sub_1400027B0 (size=51) ----
__int64 __fastcall sub_1400027B0(void (__cdecl *a1)())
{
  if ( sub_1400026E0(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x140002930 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x140002940 sub_140002940 (size=6) ----
__int64 sub_140002940()
{
  return 1;
}

// ---- 0x140002950 sub_140002950 (size=3) ----
__int64 sub_140002950()
{
  return 0;
}

// ---- 0x140002960 sub_140002960 (size=6) ----
__int64 sub_140002960()
{
  return 0x4000;
}

// ---- 0x140002970 sub_140002970 (size=3) ----
__int64 sub_140002970()
{
  return 0;
}

// ---- 0x140002980 sub_140002980 (size=3) ----
__int64 sub_140002980()
{
  return 0;
}

// ---- 0x140002990 sub_140002990 (size=23) ----
void sub_140002990()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x1400029B0 sub_1400029B0 (size=22) ----
__int64 sub_1400029B0()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x1400029D0 sub_1400029D0 (size=3) ----
char sub_1400029D0()
{
  return 1;
}

// ---- 0x1400029E0 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400029F0 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x140002A00 sub_140002A00 (size=8) ----
void *sub_140002A00()
{
  return &unk_140006188;
}

// ---- 0x140002A10 sub_140002A10 (size=69) ----
__int64 sub_140002A10()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_140001C70();
  *v1 |= 0x24uLL;
  v2 = sub_140002A00();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140002A60 sub_140002A60 (size=37) ----
_BOOL8 sub_140002A60()
{
  return dword_140006070 == 0;
}

// ---- 0x140002A90 sub_140002A90 (size=8) ----
void *sub_140002A90()
{
  return &unk_1400061B8;
}

// ---- 0x140002AA0 sub_140002AA0 (size=8) ----
void *sub_140002AA0()
{
  return &unk_1400061B0;
}

// ---- 0x140002AB0 sub_140002AB0 (size=15) ----
void sub_140002AB0()
{
  dword_140006190 = 0;
}

// ---- 0x140002ACC nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140002AD0 sub_140002AD0 (size=81) ----
__int64 sub_140002AD0()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x140002B30 sub_140002B30 (size=14) ----
__int64 sub_140002B30()
{
  return sub_140002C20();
}

// ---- 0x140002B40 sub_140002B40 (size=3) ----
__int64 sub_140002B40()
{
  return 0;
}

// ---- 0x140002B50 sub_140002B50 (size=166) ----
bool sub_140002B50()
{
  HMODULE ModuleHandleW; // [rsp+20h] [rbp-18h]
  char *v2; // [rsp+28h] [rbp-10h]

  ModuleHandleW = GetModuleHandleW(nullptr);
  if ( ModuleHandleW == nullptr )
    return false;
  if ( *(_WORD *)ModuleHandleW != 23117 )
    return false;
  v2 = (char *)ModuleHandleW + *((int *)ModuleHandleW + 15);
  if ( *(_DWORD *)v2 != 17744 )
    return false;
  if ( *((_WORD *)v2 + 12) != 523 )
    return false;
  if ( *((_DWORD *)v2 + 33) > 0xEu )
    return *((_DWORD *)v2 + 62) != 0;
  return false;
}

// ---- 0x140002C00 sub_140002C00 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_140002C00()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x140002C20 sub_140002C20 (size=3) ----
__int64 sub_140002C20()
{
  return 0;
}

// ---- 0x140002C30 TopLevelExceptionFilter (size=155) ----
__int64 __fastcall TopLevelExceptionFilter(struct _EXCEPTION_POINTERS *ExceptionInfo)
{
  PEXCEPTION_RECORD ExceptionRecord; // [rsp+20h] [rbp-18h]
  PCONTEXT ContextRecord; // [rsp+28h] [rbp-10h]

  ExceptionRecord = ExceptionInfo->ExceptionRecord;
  if ( ExceptionInfo->ExceptionRecord->ExceptionCode == -529697949
    && ExceptionRecord->NumberParameters == 4
    && (LODWORD(ExceptionRecord->ExceptionInformation[0]) == 429065504
     || LODWORD(ExceptionRecord->ExceptionInformation[0]) == 429065505
     || LODWORD(ExceptionRecord->ExceptionInformation[0]) == 429065506
     || LODWORD(ExceptionRecord->ExceptionInformation[0]) == 26820608) )
  {
    *(_QWORD *)_current_exception() = ExceptionRecord;
    ContextRecord = ExceptionInfo->ContextRecord;
    *(_QWORD *)_current_exception_context() = ContextRecord;
    terminate();
  }
  return 0;
}

// ---- 0x140002CD0 sub_140002CD0 (size=66) ----
void __spoils<> sub_140002CD0()
{
  ;
}

// ---- 0x140002D20 sub_140002D20 (size=66) ----
void __spoils<> sub_140002D20()
{
  ;
}

// ---- 0x140002D70 sub_140002D70 (size=6) ----
void sub_140002D70()
{
  ;
}

// ---- 0x140002D80 sub_140002D80 (size=30) ----
__int64 __fastcall sub_140002D80(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140002DA0 sub_140002DA0 (size=24) ----
__int64 __fastcall sub_140002DA0(__int64 a1)
{
  return sub_140002D80(a1);
}

// ---- 0x140002DC0 sub_140002DC0 (size=29) ----
__int64 __fastcall sub_140002DC0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140002F10(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x140002DE0 sub_140002DE0 (size=35) ----
__int64 __fastcall sub_140002DE0(__int64 a1)
{
  __int64 result; // rax

  result = sub_140002F10(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x140002E10 sub_140002E10 (size=6) ----
void sub_140002E10()
{
  ;
}

// ---- 0x140002E20 sub_140002E20 (size=39) ----
__int64 __fastcall sub_140002E20(__int64 a1)
{
  __int64 result; // rax

  result = sub_140002F10(a1);
  if ( (_DWORD)result != 0 )
    return sub_140002E50(a1);
  return result;
}

// ---- 0x140002E50 sub_140002E50 (size=49) ----
__int64 (__fastcall *__fastcall sub_140002E50(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140002DA0((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140002E90 sub_140002E90 (size=39) ----
__int64 __fastcall sub_140002E90(__int64 a1)
{
  __int64 result; // rax

  result = sub_140002F10(a1);
  if ( (_DWORD)result != 0 )
    return sub_140002EC0(a1);
  return result;
}

// ---- 0x140002EC0 sub_140002EC0 (size=66) ----
__int64 (__fastcall *__fastcall sub_140002EC0(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140002DA0((__int64)&unk_140006198);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140002F10 sub_140002F10 (size=107) ----
_BOOL8 __fastcall sub_140002F10(void *a1)
{
  return a1 == &unk_140004480;
}

// ---- 0x140002F80 sub_140002F80 (size=37) ----
__int64 __fastcall sub_140002F80(__int64 a1)
{
  return _InterlockedExchange64(&qword_140006198, a1);
}

// ---- 0x140002FB0 sub_140002FB0 (size=63) ----
__int64 __fastcall sub_140002FB0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_1400030F0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140002F10(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x140002FF0 sub_140002FF0 (size=69) ----
__int64 __fastcall sub_140002FF0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_1400030F0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_140002F10(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x140003040 sub_140003040 (size=16) ----
void sub_140003040()
{
  ;
}

// ---- 0x140003050 sub_140003050 (size=73) ----
__int64 (__fastcall *__fastcall sub_140003050(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400030F0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140002F10(a1);
    if ( (_DWORD)result != 0 )
      return sub_140002E50((__int64)a1);
  }
  return result;
}

// ---- 0x1400030A0 sub_1400030A0 (size=73) ----
__int64 (__fastcall *__fastcall sub_1400030A0(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400030F0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_140002F10(a1);
    if ( (_DWORD)result != 0 )
      return sub_140002EC0((__int64)a1);
  }
  return result;
}

// ---- 0x1400030F0 sub_1400030F0 (size=105) ----
_BOOL8 __fastcall sub_1400030F0(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140004480 + a2) > a3;
}

// ---- 0x140003160 sub_140003160 (size=55) ----
_BOOL8 sub_140003160()
{
  return sub_140002DA0((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140002D70;
}

// ---- 0x1400031A0 sub_1400031A0 (size=3) ----
__int64 sub_1400031A0()
{
  return 0;
}

// ---- 0x1400031B0 sub_1400031B0 (size=1261) ----
__int64 sub_1400031B0()
{
  bool v26; // [rsp+0h] [rbp-68h]
  int v27; // [rsp+10h] [rbp-58h]
  int v28; // [rsp+24h] [rbp-44h]

  _RAX = 0;
  __asm { cpuid }
  v28 = _RAX;
  v26 = ((unsigned int)_RCX ^ 0x6C65746E | (unsigned int)_RDX ^ 0x49656E69 | (unsigned int)_RBX ^ 0x756E6547) == 0;
  _RAX = 1;
  __asm { cpuid }
  if ( v26 )
  {
    qword_140006080 = 0x8000;
    qword_140006088 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_1400061A0 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_1400061A0 |= 2u;
    if ( (int)_RAX >= 1 )
    {
      _RAX = 7;
      __asm { cpuid }
    }
    if ( v28 >= 36 )
    {
      _RAX = 36;
      __asm { cpuid }
    }
  }
  dword_140006078 = 1;
  dword_14000607C = 2;
  qword_140006090 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140006078 = 2;
    dword_14000607C |= 4u;
    qword_140006090 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x1400036A0 sub_1400036A0 (size=37) ----
_BOOL8 sub_1400036A0()
{
  return dword_140006110 != 0;
}

// ---- 0x14000384C nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140003857 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x14000386C nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140003885 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x1400039A0 sub_1400039A0 (size=3) ----
char sub_1400039A0()
{
  return 1;
}

// ---- 0x1400039B0 sub_1400039B0 (size=3) ----
char sub_1400039B0()
{
  return 1;
}

// ---- 0x1400039C0 sub_1400039C0 (size=3) ----
char sub_1400039C0()
{
  return 1;
}

// ---- 0x1400039D0 sub_1400039D0 (size=7) ----
char sub_1400039D0()
{
  return 1;
}

// ---- 0x1400039E0 sub_1400039E0 (size=7) ----
char sub_1400039E0()
{
  return 1;
}

// ---- 0x1400039F0 sub_1400039F0 (size=3) ----
__int64 sub_1400039F0()
{
  return 0;
}

// ---- 0x140003A10 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003A30 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003A40 sub_140003A40 (size=13) ----
__int64 sub_140003A40()
{
  return 1;
}

// ---- 0x140003A50 sub_140003A50 (size=48) ----
int __fastcall sub_140003A50(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x140003A80 sub_140003A80 (size=61) ----
__int64 __fastcall sub_140003A80(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
