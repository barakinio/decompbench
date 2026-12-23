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

- Program: `p09_pack`
- Variant: `B3`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p09_pack / B3

## File
- binary: `p09_pack.exe`
- sha256: `0eab29381f4b3363e5e66f9ae1aff37a4a814dc2c75f423255d07325cf24d44b`
- size: 15360 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2848 (VA 0x140002848)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x213C | 0x2200 | 6.262 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0xEFC | 0x1000 | 3.952 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x18C | 0x200 | 3.031 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.648 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memset`, `memcpy`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `malloc`, `free`, `realloc`, `_set_new_mode`
- **api-ms-win-crt-stdio-l1-1-0.dll** (8): `fwrite`, `_fileno`, `_setmode`, `__acrt_iob_func`, `fread`, `_set_fmode`, `puts`, `__p__commode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_set_app_type`, `_seh_filter_exe`, `_configure_narrow_argv`, `_crt_atexit`, `_get_initial_narrow_environment`, `_initterm_e`, `exit`, `_exit`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `terminate`, `_initterm`, `_register_onexit_function`, `_initialize_onexit_table`, `_initialize_narrow_environment`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140005040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

133 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004000 | .rdata | ascii | ` K` |
| 0x140004008 | .rdata | ascii | `:K` |
| 0x140004010 | .rdata | ascii | `PK` |
| 0x140004018 | .rdata | ascii | `fK` |
| 0x140004058 | .rdata | ascii | `"L` |
| 0x140004070 | .rdata | ascii | `FL` |
| 0x140004078 | .rdata | ascii | `>L` |
| 0x140004080 | .rdata | ascii | `bL` |
| 0x1400040D0 | .rdata | ascii | `4N` |
| 0x1400040E0 | .rdata | ascii | `<M` |
| 0x1400040E8 | .rdata | ascii | `JM` |
| 0x1400040F0 | .rdata | ascii | `RM` |
| 0x1400040F8 | .rdata | ascii | `hM` |
| 0x140004100 | .rdata | ascii | `vM` |
| 0x140004120 | .rdata | ascii | `BN` |
| 0x140004128 | .rdata | ascii | `0M` |
| 0x140004160 | .rdata | ascii | `tL` |
| 0x140004168 | .rdata | ascii | `PL` |
| 0x140004178 | .rdata | ascii | `ZM` |
| 0x140004180 | .rdata | ascii | `lL` |
| 0x140004198 | .rdata | ascii | `t+` |
| 0x1400041A0 | .rdata | ascii | `t+` |
| 0x140004240 | .rdata | ascii | `ERR usage` |
| 0x140004250 | .rdata | ascii | `ERR mem` |
| 0x140004258 | .rdata | ascii | `ERR len` |
| 0x140004260 | .rdata | ascii | `ERR code` |
| 0x140004270 | .rdata | ascii | `ERR magic` |
| 0x140004280 | .rdata | ascii | `ERR trunc` |
| 0x140004318 | .rdata | ascii | `@P` |
| 0x140004498 | .rdata | ascii | `i(` |
| 0x1400044A4 | .rdata | ascii | `a.` |
| 0x1400044A8 | .rdata | ascii | `p.` |
| 0x1400044B0 | .rdata | ascii | `"/` |
| 0x1400044B4 | .rdata | ascii | `w/` |
| 0x140004787 | .rdata | ascii | `P!"` |
| 0x1400047A4 | .rdata | ascii | `\|G` |
| 0x1400047EC | .rdata | ascii | `\|G` |
| 0x140004814 | .rdata | ascii | `\|G` |
| 0x140004824 | .rdata | ascii | `\|G` |
| 0x140004860 | .rdata | ascii | `.(` |
| 0x140004864 | .rdata | ascii | `@(` |
| 0x140004888 | .rdata | ascii | `g)` |
| 0x140004890 | .rdata | ascii | `$1` |
| 0x140004908 | .rdata | ascii | `,L` |
| 0x14000490C | .rdata | ascii | `@@` |
| 0x14000491C | .rdata | ascii | `NN` |
| 0x140004920 | .rdata | ascii | `p@` |
| 0x140004930 | .rdata | ascii | `nN` |
| 0x140004934 | .rdata | ascii | `PA` |
| 0x140004938 | .rdata | ascii | `@J` |
| 0x14000494C | .rdata | ascii | `0J` |
| 0x140004960 | .rdata | ascii | ` J` |
| 0x140004988 | .rdata | ascii | ` K` |
| 0x140004990 | .rdata | ascii | `:K` |
| 0x140004998 | .rdata | ascii | `PK` |
| 0x1400049A0 | .rdata | ascii | `fK` |
| 0x1400049E0 | .rdata | ascii | `"L` |
| 0x1400049F8 | .rdata | ascii | `FL` |
| 0x140004A00 | .rdata | ascii | `>L` |
| 0x140004A08 | .rdata | ascii | `bL` |
| 0x140004A58 | .rdata | ascii | `4N` |
| 0x140004A68 | .rdata | ascii | `<M` |
| 0x140004A70 | .rdata | ascii | `JM` |
| 0x140004A78 | .rdata | ascii | `RM` |
| 0x140004A80 | .rdata | ascii | `hM` |
| 0x140004A88 | .rdata | ascii | `vM` |
| 0x140004AA8 | .rdata | ascii | `BN` |
| 0x140004AB0 | .rdata | ascii | `0M` |
| 0x140004AE8 | .rdata | ascii | `tL` |
| 0x140004AF0 | .rdata | ascii | `PL` |
| 0x140004B00 | .rdata | ascii | `ZM` |
| 0x140004B08 | .rdata | ascii | `lL` |
| 0x140004B22 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004B3C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004B52 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004B68 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004B82 | .rdata | ascii | `InitializeSListHead` |
| 0x140004B98 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004BB6 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004BC8 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004BD8 | .rdata | ascii | `__C_specific_handler` |
| 0x140004BF0 | .rdata | ascii | `__current_exception` |
| 0x140004C06 | .rdata | ascii | `__current_exception_context` |
| 0x140004C20 | .rdata | utf16 | `t>` |
| 0x140004C24 | .rdata | ascii | `memset` |
| 0x140004C2C | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004C40 | .rdata | ascii | `free` |
| 0x140004C48 | .rdata | ascii | `malloc` |
| 0x140004C52 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004C64 | .rdata | ascii | `realloc` |
| 0x140004C6E | .rdata | ascii | `puts` |
| 0x140004C76 | .rdata | ascii | `_setmode` |
| 0x140004C82 | .rdata | ascii | `_fileno` |
| 0x140004C8C | .rdata | ascii | `fwrite` |
| 0x140004C96 | .rdata | ascii | `fread` |
| 0x140004C9A | .rdata | utf16 | `d@` |
| 0x140004C9E | .rdata | ascii | `_seh_filter_exe` |
| 0x140004CAC | .rdata | utf16 | `eB` |
| 0x140004CB0 | .rdata | ascii | `_set_app_type` |
| 0x140004CC0 | .rdata | ascii | `__setusermatherr` |
| 0x140004CD4 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004CEE | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004D10 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004D2E | .rdata | utf16 | `t6` |
| 0x140004D32 | .rdata | ascii | `_initterm` |
| 0x140004D3A | .rdata | utf16 | `m7` |
| 0x140004D3E | .rdata | ascii | `_initterm_e` |
| 0x140004D48 | .rdata | utf16 | `eU` |
| 0x140004D4C | .rdata | ascii | `exit` |
| 0x140004D54 | .rdata | ascii | `_exit` |
| 0x140004D58 | .rdata | utf16 | `tT` |
| 0x140004D5C | .rdata | ascii | `_set_fmode` |
| 0x140004D6A | .rdata | ascii | `__p___argc` |
| 0x140004D78 | .rdata | ascii | `__p___argv` |
| 0x140004D86 | .rdata | ascii | `_cexit` |
| 0x140004D90 | .rdata | ascii | `_c_exit` |
| 0x140004D96 | .rdata | utf16 | `t=` |
| 0x140004D9A | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004DC8 | .rdata | ascii | `_configthreadlocale` |
| 0x140004DDE | .rdata | ascii | `_set_new_mode` |
| 0x140004DEE | .rdata | ascii | `__p__commode` |
| 0x140004DFE | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004E1A | .rdata | ascii | `_register_onexit_function` |
| 0x140004E36 | .rdata | ascii | `_crt_atexit` |
| 0x140004E40 | .rdata | utf16 | `tg` |
| 0x140004E44 | .rdata | ascii | `terminate` |
| 0x140004E4E | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004E6E | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004E8E | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004EB0 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004ED0 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004EF4 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  204b0000 00000000 3a4b0000 00000000
140004010  504b0000 00000000 664b0000 00000000
140004020  804b0000 00000000 964b0000 00000000
140004030  b44b0000 00000000 00000000 00000000
140004040  d64b0000 00000000 ee4b0000 00000000
140004050  044c0000 00000000 224c0000 00000000
140004060  f24e0000 00000000 00000000 00000000
140004070  464c0000 00000000 3e4c0000 00000000
140004080  624c0000 00000000 dc4d0000 00000000
140004090  00000000 00000000 c64d0000 00000000
1400040A0  00000000 00000000 be4c0000 00000000
1400040B0  00000000 00000000 ae4c0000 00000000
1400040C0  9c4c0000 00000000 d24c0000 00000000
1400040D0  344e0000 00000000 0e4d0000 00000000
1400040E0  3c4d0000 00000000 4a4d0000 00000000
1400040F0  524d0000 00000000 684d0000 00000000
140004100  764d0000 00000000 844d0000 00000000
140004110  8e4d0000 00000000 984d0000 00000000
140004120  424e0000 00000000 304d0000 00000000
140004130  184e0000 00000000 fc4d0000 00000000
140004140  ec4c0000 00000000 00000000 00000000
140004150  8a4c0000 00000000 804c0000 00000000
140004160  744c0000 00000000 504c0000 00000000
140004170  944c0000 00000000 5a4d0000 00000000
140004180  6c4c0000 00000000 ec4d0000 00000000
140004190  00000000 00000000 742b0040 01000000
1400041A0  742b0040 01000000 e0300040 01000000
1400041B0  00310040 01000000 00310040 01000000
1400041C0  00000000 00000000 be300040 01000000
1400041D0  00000000 00000000 b0260040 01000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  e8250040 01000000 a0260040 01000000
140004200  00000000 00000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  ffffffff ffffffff ffffffff ffffffff
140004240  45525220 75736167 65000000 00000000
140004250  45525220 6d656d00 45525220 6c656e00
140004260  45525220 636f6465 00000000 00000000
140004270  45525220 6d616769 63000000 00000000
140004280  45525220 7472756e 63000000 00000000
140004290  06000000 05000000 04000000 03000000
1400042A0  0a000000 09000000 08000000 07000000
1400042B0  0e000000 0d000000 0c000000 0b000000
1400042C0  40010000 00000000 00000000 00000000
1400042D0  00000000 00000000 00000000 00000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 40500040 01000000
140004320  00000000 00000000 00000000 00000000
140004330  98410040 01000000 a8410040 01000000
140004340  00000000 00000000 00000000 00000000
140004350  00010000 00000000 00000000 00000000
140004360  00000000 00000000 00000000 00000000
140004370  00000000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  80440040 01000000 00000000 00000000
1400043D0  00000000 00000000 a0410040 01000000
1400043E0  b0410040 01000000 b8410040 01000000
1400043F0  c0410040 01000000 c8410040 01000000
140004400  00000000 00000000 00000000 00000000
140004410  00000000 00000000 00000000 00000000
140004420  00000000 00000000 00000000 00000000
140004430  00000000 00000000 00000000 00000000
140004440  00000000 00000000 00000000 00000000
140004450  00000000 00000000 00000000 00000000
140004460  00000000 00000000 00000000 00000000
140004470  00000000 00000000 00000000 00000000
140004480  18000000 03800380 98440000 20000000
140004490  b8440000 10000000 69280000 7f280000
1400044A0  0f2a0000 612e0000 702e0000 d22e0000
1400044B0  222f0000 772f0000 00100000 b01f0000
1400044C0  06310000 36000000 00000000 00000000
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
140004760  00000000 00000000 011c0700 1c018407
140004770  07e00570 04600330 02500000 01120400
140004780  1201c900 03300250 21220800 22d4c600
140004790  1ac4c700 1274c800 0864cd00 70130000
1400047A0  b0130000 7c470000 211b0400 1bf4c400
1400047B0  08e4c500 b0130000 96140000 88470000
1400047C0  21000000 b0130000 96140000 88470000
1400047D0  21000800 00d4c600 00c4c700 0074c800
1400047E0  0064cd00 70130000 b0130000 7c470000
1400047F0  21000c00 00f4c400 00e4c500 00d4c600
140004800  00c4c700 0074c800 0064cd00 70130000
140004810  b0130000 7c470000 21000000 70130000
140004820  b0130000 7c470000 01060200 06320230
140004830  01040100 04420000 090f0600 0f640900
140004840  0f340800 0f520b70 b02f0000 02000000
140004850  f5260000 fa270000 06310000 fa270000
140004860  2e280000 40280000 06310000 fa270000
140004870  01060200 06320250 09040100 04220000
140004880  b02f0000 01000000 67290000 f1290000
140004890  24310000 f1290000 01020100 02500000
1400048A0  010d0400 0d340a00 0d520650 010a0400
1400048B0  0a340600 0a320670 01140800 14640700
1400048C0  14540600 14340500 14121070 00000000
1400048D0  01000000 00000000 01000000 00000000
1400048E0  01040100 04120000 88490000 00000000
1400048F0  00000000 c84b0000 00400000 c8490000
140004900  00000000 00000000 2c4c0000 40400000
140004910  f8490000 00000000 00000000 4e4e0000
140004920  70400000 d84a0000 00000000 00000000
140004930  6e4e0000 50410000 404a0000 00000000
140004940  00000000 8e4e0000 b8400000 304a0000
140004950  00000000 00000000 b04e0000 a8400000
140004960  204a0000 00000000 00000000 d04e0000
140004970  98400000 00000000 00000000 00000000
140004980  00000000 00000000 204b0000 00000000
140004990  3a4b0000 00000000 504b0000 00000000
1400049A0  664b0000 00000000 804b0000 00000000
1400049B0  964b0000 00000000 b44b0000 00000000
1400049C0  00000000 00000000 d64b0000 00000000
1400049D0  ee4b0000 00000000 044c0000 00000000
1400049E0  224c0000 00000000 f24e0000 00000000
1400049F0  00000000 00000000 464c0000 00000000
140004A00  3e4c0000 00000000 624c0000 00000000
140004A10  dc4d0000 00000000 00000000 00000000
140004A20  c64d0000 00000000 00000000 00000000
140004A30  be4c0000 00000000 00000000 00000000
140004A40  ae4c0000 00000000 9c4c0000 00000000
140004A50  d24c0000 00000000 344e0000 00000000
140004A60  0e4d0000 00000000 3c4d0000 00000000
140004A70  4a4d0000 00000000 524d0000 00000000
140004A80  684d0000 00000000 764d0000 00000000
140004A90  844d0000 00000000 8e4d0000 00000000
140004AA0  984d0000 00000000 424e0000 00000000
140004AB0  304d0000 00000000 184e0000 00000000
140004AC0  fc4d0000 00000000 ec4c0000 00000000
140004AD0  00000000 00000000 8a4c0000 00000000
140004AE0  804c0000 00000000 744c0000 00000000
140004AF0  504c0000 00000000 944c0000 00000000
140004B00  5a4d0000 00000000 6c4c0000 00000000
140004B10  ec4d0000 00000000 00000000 00000000
140004B20  80045175 65727950 6572666f 726d616e
140004B30  6365436f 756e7465 72004102 47657443
140004B40  75727265 6e745072 6f636573 73496400
140004B50  45024765 74437572 72656e74 54687265
140004B60  61644964 00001903 47657453 79737465
140004B70  6d54696d 65417346 696c6554 696d6500
140004B80  9903496e 69746961 6c697a65 534c6973
140004B90  74486561 6400b705 53657455 6e68616e
140004BA0  646c6564 45786365 7074696f 6e46696c
140004BB0  74657200 a4024765 744d6f64 756c6548
140004BC0  616e646c 65570000 4b45524e 454c3332
140004BD0  2e646c6c 00000800 5f5f435f 73706563
140004BE0  69666963 5f68616e 646c6572 00001b00
140004BF0  5f5f6375 7272656e 745f6578 63657074
140004C00  696f6e00 1c005f5f 63757272 656e745f
140004C10  65786365 7074696f 6e5f636f 6e746578
140004C20  74003e00 6d656d73 65740000 56435255
140004C30  4e54494d 45313430 2e646c6c 00001800
140004C40  66726565 00001900 6d616c6c 6f630000
140004C50  00005f5f 61637274 5f696f62 5f66756e
140004C60  63001a00 7265616c 6c6f6300 93007075
140004C70  74730000 57005f73 65746d6f 64650000
140004C80  26005f66 696c656e 6f008a00 66777269
140004C90  74650000 83006672 65616400 40005f73
140004CA0  65685f66 696c7465 725f6578 65004200
140004CB0  5f736574 5f617070 5f747970 65000900
140004CC0  5f5f7365 74757365 726d6174 68657272
140004CD0  00001800 5f636f6e 66696775 72655f6e
140004CE0  6172726f 775f6172 67760000 33005f69
140004CF0  6e697469 616c697a 655f6e61 72726f77
140004D00  5f656e76 69726f6e 6d656e74 00002800
140004D10  5f676574 5f696e69 7469616c 5f6e6172
140004D20  726f775f 656e7669 726f6e6d 656e7400
140004D30  36005f69 6e697474 65726d00 37005f69
140004D40  6e697474 65726d5f 65005500 65786974
140004D50  00002300 5f657869 74005400 5f736574
140004D60  5f666d6f 64650000 04005f5f 705f5f5f
140004D70  61726763 00000500 5f5f705f 5f5f6172
140004D80  67760000 16005f63 65786974 00001500
140004D90  5f635f65 78697400 3d005f72 65676973
140004DA0  7465725f 74687265 61645f6c 6f63616c
140004DB0  5f657865 5f617465 7869745f 63616c6c
140004DC0  6261636b 00000800 5f636f6e 66696774
140004DD0  68726561 646c6f63 616c6500 16005f73
140004DE0  65745f6e 65775f6d 6f646500 01005f5f
140004DF0  705f5f63 6f6d6d6f 64650000 34005f69
140004E00  6e697469 616c697a 655f6f6e 65786974
140004E10  5f746162 6c650000 3c005f72 65676973
140004E20  7465725f 6f6e6578 69745f66 756e6374
140004E30  696f6e00 1e005f63 72745f61 74657869
140004E40  74006700 7465726d 696e6174 65006170
140004E50  692d6d73 2d77696e 2d637274 2d686561
140004E60  702d6c31 2d312d30 2e646c6c 00006170
140004E70  692d6d73 2d77696e 2d637274 2d737464
140004E80  696f2d6c 312d312d 302e646c 6c006170
140004E90  692d6d73 2d77696e 2d637274 2d72756e
140004EA0  74696d65 2d6c312d 312d302e 646c6c00
140004EB0  6170692d 6d732d77 696e2d63 72742d6d
140004EC0  6174682d 6c312d31 2d302e64 6c6c0000
140004ED0  6170692d 6d732d77 696e2d63 72742d6c
140004EE0  6f63616c 652d6c31 2d312d30 2e646c6c
140004EF0  00003c00 6d656d63 70790000
~~~

.data
~~~
140005000  ffffffff 01000000 01000000 02000000
140005010  00000800 00000000 00000002 00000000
140005020  ffffffff ffffffff 00000000 00000000
140005030  00000000 00000000 00000000 00000000
140005040  32a2df2d 992b0000 00000000 00000000
140005050  00000000 00000000 00000000 00000000
140005060  00000000 00000000 00000000 00000000
140005070  00000000 00000000 00000000 00000000
140005080  cd5d20d2 66d4ffff 00000000 00000000
140005090  01000000 00000000 00000000 00000000
1400050A0  00000000 00000000 00000000 00000000
1400050B0  00000000 00000000 00000000 00000000
1400050C0  00000000 00000000 00000000 00000000
1400050D0  00000000 00000000 00000000 00000000
1400050E0  00000000 00000000 00000000 00000000
1400050F0  00000000 00000000 00000000 00000000
140005100  00000000 00000000 00000000 00000000
140005110  00000000 00000000 00000000 00000000
140005120  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004330 -> 140004198 "t+"  a8410040 01000000
1400043D8 -> 1400041A0 "t+"  b0410040 01000000
~~~

---

## CLI contract

# p09_pack — CLI contract

    p09_pack c
    p09_pack d

`c` reads raw bytes from stdin and writes a compressed stream to stdout.
`d` reads a compressed stream and writes the original bytes. Both modes
use binary I/O.

Exit 0 on success. Errors appear as a single line on stdout.

- 2 for `ERR usage`, `ERR magic` or `ERR trunc`
- 3 for `ERR len` or `ERR mem`
- 4 for `ERR code`

Example: `p09_pack d` with empty stdin prints `ERR trunc` and exits 2.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p09_pack
 * variant: B3
 * binary_sha256: 0eab29381f4b3363e5e66f9ae1aff37a4a814dc2c75f423255d07325cf24d44b
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=870) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001000(longlong param_1,int param_2,void *param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  uint uVar7;
  longlong lVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  ulonglong local_3c28 [256];
  int aiStack_3428 [256];
  ulonglong uStack_3028;
  int aiStack_3020 [3068];
  undefined8 uStack_30;
  
  uStack_30 = 0x140001019;
  iVar9 = 0;
  memset(param_3,0,0x100);
  memset(local_3c28,0,0x800);
  uVar5 = 0;
  if (0 < param_2) {
    do {
      pbVar1 = (byte *)(uVar5 + param_1);
      uVar7 = (int)uVar5 + 1;
      uVar5 = (ulonglong)uVar7;
      local_3c28[*pbVar1] = local_3c28[*pbVar1] + 1;
    } while ((int)uVar7 < param_2);
  }
  lVar8 = 0;
  do {
    iVar11 = iVar9 + 1;
    if (local_3c28[lVar8] == 0) {
      iVar11 = iVar9;
    }
    iVar9 = iVar11 + 1;
    if (local_3c28[lVar8 + 1] == 0) {
      iVar9 = iVar11;
    }
    iVar11 = iVar9 + 1;
    if (local_3c28[lVar8 + 2] == 0) {
      iVar11 = iVar9;
    }
    iVar9 = iVar11 + 1;
    if (local_3c28[lVar8 + 3] == 0) {
      iVar9 = iVar11;
    }
    lVar8 = lVar8 + 4;
  } while (lVar8 != 0x100);
  if (iVar9 != 0) {
    if (iVar9 == 1) {
      uVar5 = 0;
      do {
        if (local_3c28[uVar5] != 0) {
          *(undefined1 *)(uVar5 + (longlong)param_3) = 1;
          return;
        }
        uVar7 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar7;
      } while ((int)uVar7 < 0x100);
      return;
    }
    iVar11 = 0;
    iVar9 = 0;
    iVar10 = 0;
    lVar8 = 0;
    do {
      uVar5 = local_3c28[lVar8];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      uVar5 = local_3c28[lVar8 + 1];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8 + 1] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      uVar5 = local_3c28[lVar8 + 2];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8 + 2] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      uVar5 = local_3c28[lVar8 + 3];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8 + 3] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      lVar8 = lVar8 + 4;
    } while (lVar8 != 0x100);
    for (; 1 < iVar9; iVar9 = iVar9 + -1) {
      uVar5 = 0;
      iVar13 = -1;
      iVar12 = -1;
      if (0 < iVar11) {
        do {
          iVar4 = (int)uVar5;
          iVar2 = iVar13;
          iVar3 = iVar12;
          if ((((aiStack_3020[uVar5 * 6 + 2] == -1) && (iVar2 = iVar4, iVar3 = iVar13, -1 < iVar13))
              && ((&uStack_3028)[(longlong)iVar13 * 3] <= (&uStack_3028)[uVar5 * 3])) &&
             ((iVar12 < 0 ||
              (iVar2 = iVar13, iVar3 = iVar12,
              (&uStack_3028)[uVar5 * 3] < (&uStack_3028)[(longlong)iVar12 * 3])))) {
            iVar2 = iVar13;
            iVar3 = iVar4;
          }
          iVar12 = iVar3;
          iVar13 = iVar2;
          uVar5 = (ulonglong)(iVar4 + 1U);
        } while ((int)(iVar4 + 1U) < iVar11);
      }
      lVar8 = (longlong)iVar11;
      (&uStack_3028)[lVar8 * 3] =
           (&uStack_3028)[(longlong)iVar12 * 3] + (&uStack_3028)[(longlong)iVar13 * 3];
      aiStack_3020[lVar8 * 6] = iVar13;
      aiStack_3020[lVar8 * 6 + 1] = iVar12;
      aiStack_3020[lVar8 * 6 + 2] = -1;
      aiStack_3020[(longlong)iVar13 * 6 + 2] = iVar11;
      aiStack_3020[(longlong)iVar12 * 6 + 2] = iVar11;
      iVar11 = iVar11 + 1;
    }
    lVar8 = 0;
    do {
      if (local_3c28[lVar8] != 0) {
        lVar6 = (longlong)aiStack_3428[lVar8];
        iVar11 = 0;
        iVar9 = aiStack_3020[lVar6 * 6 + 2];
        while (iVar9 != -1) {
          iVar11 = iVar11 + 1;
          lVar6 = (longlong)aiStack_3020[(longlong)(int)lVar6 * 6 + 2];
          iVar9 = aiStack_3020[lVar6 * 6 + 2];
        }
        *(char *)((longlong)param_3 + lVar8) = (char)iVar11;
        if (iVar10 < iVar11) {
          iVar10 = iVar11;
        }
      }
      lVar8 = lVar8 + 1;
    } while (lVar8 != 0x100);
    if (0xf < iVar10) {
      lVar8 = 0;
      do {
        if (local_3c28[lVar8] != 0) {
          *(undefined1 *)((longlong)param_3 + lVar8) = 8;
        }
        lVar8 = lVar8 + 1;
      } while (lVar8 != 0x100);
    }
  }
  return;
}

// ---- 0x140001370 FUN_140001370 (size=4725) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_140001370(int param_1,longlong param_2)

{
  char cVar1;
  byte bVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  int iVar10;
  FILE *pFVar11;
  char *_Memory;
  size_t sVar12;
  void *_Memory_00;
  undefined4 *_Memory_01;
  undefined8 *puVar13;
  longlong lVar14;
  int iVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  byte *pbVar18;
  char *pcVar19;
  uint uVar20;
  ulonglong uVar21;
  longlong lVar22;
  size_t sVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  undefined4 *_Count;
  uint uVar26;
  uint uVar27;
  byte bVar28;
  uint uVar29;
  ulonglong uVar30;
  ulonglong uVar31;
  int iVar32;
  ulonglong uVar33;
  int iVar34;
  uint uVar35;
  ulonglong uVar36;
  size_t sVar37;
  bool bVar38;
  bool bVar39;
  uint local_res8;
  char *local_628;
  ulonglong local_620;
  int local_608 [16];
  ulonglong local_5c8;
  undefined8 local_5c0;
  uint local_5b8 [32];
  byte local_538 [256];
  uint auStack_438 [256];
  
  if ((param_1 != 2) ||
     (((pcVar19 = *(char **)(param_2 + 8), *pcVar19 != 'c' || (pcVar19[1] != '\0')) &&
      ((*pcVar19 != 'd' || (pcVar19[1] != '\0')))))) {
    puts("ERR usage");
    return 2;
  }
  pFVar11 = (FILE *)__acrt_iob_func(0);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  pFVar11 = (FILE *)__acrt_iob_func(1);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  cVar1 = **(char **)(param_2 + 8);
  local_628 = (char *)malloc(0x1000);
  if (local_628 == (char *)0x0) {
LAB_140001522:
    puts("ERR mem");
                    /* WARNING: Read-only address (ram,0x000140004290) is written */
                    /* WARNING: Read-only address (ram,0x0001400042a0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042b0) is written */
    return 3;
  }
  uVar25 = 0;
  sVar23 = 0x1000;
  sVar37 = uVar25;
  pcVar19 = local_628;
  do {
    _Memory = pcVar19;
    if (sVar37 == sVar23) {
      sVar23 = sVar23 * 2;
      _Memory = (char *)realloc(pcVar19,sVar23);
      local_628 = _Memory;
      if (_Memory == (char *)0x0) {
        free(pcVar19);
        goto LAB_140001522;
      }
    }
    pFVar11 = (FILE *)__acrt_iob_func(0);
    sVar12 = fread(_Memory + sVar37,1,sVar23 - sVar37,pFVar11);
    sVar37 = sVar37 + sVar12;
    pcVar19 = _Memory;
  } while (sVar12 != 0);
  if (_Memory == (char *)0x0) goto LAB_140001522;
  iVar10 = 4;
  if (cVar1 == 'c') {
    if (0x1000000 < sVar37) {
      free(_Memory);
      puts("ERR len");
      return 3;
    }
    sVar23 = (sVar37 + 7 >> 3) + 8 + sVar37;
    local_5c0 = sVar23;
    _Memory_00 = malloc(sVar23);
    if (_Memory_00 == (void *)0x0) {
      iVar10 = 5;
    }
    else {
      uVar30 = 0;
      local_620 = 0;
      iVar10 = 0;
      local_res8 = 0;
      uVar24 = 0;
      if (sVar37 != 0) {
        do {
          local_5c8 = 0x1000;
          if (uVar25 < 0x1000) {
            local_5c8 = uVar25;
          }
          uVar33 = sVar37 - uVar25;
          if (uVar33 < 0x13) {
            if (2 < uVar33) goto LAB_1400015de;
LAB_1400016e9:
            uVar33 = uVar24;
            if (iVar10 == 0) {
              if (uVar24 < sVar23) {
                uVar33 = uVar24 + 1;
                local_res8 = 0;
                uVar30 = uVar24;
                local_620 = uVar24;
                goto LAB_140001704;
              }
            }
            else {
LAB_140001704:
              if (uVar33 < sVar23) {
                uVar21 = 1;
                local_res8 = local_res8 | 0x80U >> ((byte)iVar10 & 0x1f);
                *(char *)(uVar33 + (longlong)_Memory_00) = local_628[uVar25];
                goto LAB_14000172f;
              }
            }
LAB_14000179a:
            uVar24 = 0;
            FUN_140001000((longlong)_Memory_00,0,local_538);
            sVar23 = 0x10c;
            goto LAB_1400017b9;
          }
          uVar33 = 0x12;
LAB_1400015de:
          uVar36 = 0;
          uVar16 = 0;
          uVar31 = 1;
          uVar30 = local_620;
          if (local_5c8 == 0) goto LAB_1400016e9;
          do {
            uVar21 = 0;
            uVar17 = uVar31;
            if (uVar33 != 0) {
              do {
                if (local_628[uVar21 + (uVar25 - uVar31)] != local_628[uVar21 + uVar25]) break;
                uVar21 = uVar21 + 1;
              } while (uVar21 < uVar33);
              if ((uVar36 < uVar21) && (uVar21 == uVar33)) break;
            }
            if (uVar21 <= uVar36) {
              uVar17 = uVar16;
            }
            uVar31 = uVar31 + 1;
            if (uVar21 <= uVar36) {
              uVar21 = uVar36;
            }
            uVar16 = uVar17;
            uVar36 = uVar21;
          } while (uVar31 <= local_5c8);
          sVar23 = local_5c0;
          if (uVar21 < 3) goto LAB_1400016e9;
          uVar33 = uVar24;
          if (iVar10 == 0) {
            if (local_5c0 <= uVar24) {
              uVar24 = 0;
              FUN_140001000((longlong)_Memory_00,0,local_538);
              sVar23 = 0x10c;
              goto LAB_1400017b9;
            }
            local_res8 = 0;
            uVar33 = uVar24 + 1;
            local_620 = uVar24;
          }
          if (local_5c0 < uVar33 + 2) goto LAB_14000179a;
          iVar15 = (int)uVar17 + -1;
          *(char *)(uVar33 + (longlong)_Memory_00) = (char)iVar15;
          uVar33 = uVar33 + 1;
          *(byte *)(uVar33 + (longlong)_Memory_00) =
               (byte)((uint)iVar15 >> 8) & 0xf | ((char)uVar21 + -3) * '\x10';
          uVar30 = local_620;
LAB_14000172f:
          iVar10 = iVar10 + 1;
          uVar24 = uVar33 + 1;
          uVar25 = uVar25 + uVar21;
          if (iVar10 == 8) {
            iVar10 = 0;
            *(char *)(uVar30 + (longlong)_Memory_00) = (char)local_res8;
          }
        } while (uVar25 < sVar37);
        if (iVar10 != 0) {
          *(char *)(uVar30 + (longlong)_Memory_00) = (char)local_res8;
        }
      }
      FUN_140001000((longlong)_Memory_00,(int)uVar24,local_538);
      if (uVar24 == 0) {
        sVar23 = 0x10c;
      }
      else {
        sVar23 = uVar24 * 2 + 0x10e;
      }
LAB_1400017b9:
      _Memory_01 = (undefined4 *)malloc(sVar23);
      if (_Memory_01 != (undefined4 *)0x0) {
        *(char *)(_Memory_01 + 1) = (char)sVar37;
        *_Memory_01 = 0x31484244;
        lVar22 = 2;
        *(char *)(_Memory_01 + 2) = (char)uVar24;
        *(char *)((longlong)_Memory_01 + 5) = (char)(sVar37 >> 8);
        *(char *)((longlong)_Memory_01 + 6) = (char)(sVar37 >> 0x10);
        *(char *)((longlong)_Memory_01 + 9) = (char)(uVar24 >> 8);
        *(char *)((longlong)_Memory_01 + 10) = (char)(uVar24 >> 0x10);
        *(char *)((longlong)_Memory_01 + 0xb) = (char)(uVar24 >> 0x18);
        *(char *)((longlong)_Memory_01 + 7) = (char)(sVar37 >> 0x18);
        puVar13 = (undefined8 *)(_Memory_01 + 3);
        pbVar18 = local_538;
        do {
          uVar6 = *(undefined8 *)(pbVar18 + 8);
          uVar7 = *(undefined8 *)(pbVar18 + 0x10);
          uVar8 = *(undefined8 *)(pbVar18 + 0x18);
          *puVar13 = *(undefined8 *)pbVar18;
          puVar13[1] = uVar6;
          uVar6 = *(undefined8 *)(pbVar18 + 0x20);
          uVar9 = *(undefined8 *)(pbVar18 + 0x28);
          puVar13[2] = uVar7;
          puVar13[3] = uVar8;
          uVar7 = *(undefined8 *)(pbVar18 + 0x30);
          uVar8 = *(undefined8 *)(pbVar18 + 0x38);
          puVar13[4] = uVar6;
          puVar13[5] = uVar9;
          uVar6 = *(undefined8 *)(pbVar18 + 0x40);
          uVar9 = *(undefined8 *)(pbVar18 + 0x48);
          puVar13[6] = uVar7;
          puVar13[7] = uVar8;
          uVar7 = *(undefined8 *)(pbVar18 + 0x50);
          uVar8 = *(undefined8 *)(pbVar18 + 0x58);
          puVar13[8] = uVar6;
          puVar13[9] = uVar9;
          uVar6 = *(undefined8 *)(pbVar18 + 0x60);
          uVar9 = *(undefined8 *)(pbVar18 + 0x68);
          puVar13[10] = uVar7;
          puVar13[0xb] = uVar8;
          uVar7 = *(undefined8 *)(pbVar18 + 0x70);
          uVar8 = *(undefined8 *)(pbVar18 + 0x78);
          puVar13[0xc] = uVar6;
          puVar13[0xd] = uVar9;
          puVar13[0xe] = uVar7;
          puVar13[0xf] = uVar8;
          lVar22 = lVar22 + -1;
          puVar13 = puVar13 + 0x10;
          pbVar18 = pbVar18 + 0x80;
        } while (lVar22 != 0);
        lVar22 = 0;
        if (uVar24 != 0) {
          local_5b8[0] = 0;
          local_608[0] = 0;
          local_608[1] = 0;
          local_608[2] = 0;
          local_608[3] = 0;
          lVar22 = 0;
          local_608[4] = 0;
          local_608[5] = 0;
          local_608[6] = 0;
          local_608[7] = 0;
          local_608[8] = 0;
          local_608[9] = 0;
          local_608[10] = 0;
          local_608[0xb] = 0;
          local_608[0xc] = 0;
          local_608[0xd] = 0;
          local_608[0xe] = 0;
          local_608[0xf] = 0;
          do {
            if (local_538[lVar22] != 0) {
              local_608[local_538[lVar22]] = local_608[local_538[lVar22]] + 1;
            }
            if (local_538[lVar22 + 1] != 0) {
              local_608[local_538[lVar22 + 1]] = local_608[local_538[lVar22 + 1]] + 1;
            }
            if (local_538[lVar22 + 2] != 0) {
              local_608[local_538[lVar22 + 2]] = local_608[local_538[lVar22 + 2]] + 1;
            }
            if (local_538[lVar22 + 3] != 0) {
              local_608[local_538[lVar22 + 3]] = local_608[local_538[lVar22 + 3]] + 1;
            }
            lVar22 = lVar22 + 4;
          } while (lVar22 != 0x100);
          local_5b8[1] = local_608[0] * 2;
          local_5b8[2] = (local_608[0] * 2 + local_608[1]) * 2;
          local_5b8[3] = (local_5b8[2] + local_608[2]) * 2;
          local_5b8[4] = (local_5b8[3] + local_608[3]) * 2;
          local_5b8[5] = (local_5b8[4] + local_608[4]) * 2;
          local_5b8[6] = (local_5b8[5] + local_608[5]) * 2;
          local_5b8[7] = (local_5b8[6] + local_608[6]) * 2;
          local_5b8[8] = (local_5b8[7] + local_608[7]) * 2;
          local_5b8[9] = (local_5b8[8] + local_608[8]) * 2;
          local_5b8[10] = (local_5b8[9] + local_608[9]) * 2;
          local_5b8[0xb] = (local_5b8[10] + local_608[10]) * 2;
          local_5b8[0xc] = (local_5b8[0xb] + local_608[0xb]) * 2;
          local_5b8[0xd] = (local_5b8[0xc] + local_608[0xc]) * 2;
          local_5b8[0xe] = (local_5b8[0xd] + local_608[0xd]) * 2;
          local_5b8[0xf] = (local_5b8[0xe] + local_608[0xe]) * 2;
          lVar22 = 0;
          do {
            bVar28 = local_538[lVar22];
            if (bVar28 == 0) {
              uVar26 = 0;
            }
            else {
              uVar26 = local_5b8[bVar28];
              local_5b8[bVar28] = uVar26 + 1;
            }
            auStack_438[lVar22] = uVar26;
            lVar22 = lVar22 + 1;
          } while (lVar22 != 0x100);
          lVar22 = 0;
          iVar10 = 0;
          uVar25 = 0;
          if (uVar24 != 0) {
            do {
              uVar29 = (uint)local_538[*(byte *)((longlong)_Memory_00 + uVar25)];
              uVar26 = auStack_438[*(byte *)((longlong)_Memory_00 + uVar25)];
              while (uVar29 = uVar29 - 1, -1 < (int)uVar29) {
                if (iVar10 == 0) {
                  *(undefined1 *)(lVar22 + 0x10c + (longlong)_Memory_01) = 0;
                }
                if ((uVar26 >> ((byte)uVar29 & 0x1f) & 1) != 0) {
                  pbVar18 = (byte *)(lVar22 + 0x10c + (longlong)_Memory_01);
                  *pbVar18 = *pbVar18 | (byte)(0x80 >> ((byte)iVar10 & 0x1f));
                }
                iVar15 = iVar10 + 1;
                lVar14 = lVar22 + 1;
                if (iVar10 != 7) {
                  lVar14 = lVar22;
                }
                bVar38 = iVar10 != 7;
                lVar22 = lVar14;
                iVar10 = 0;
                if (bVar38) {
                  iVar10 = iVar15;
                }
              }
              uVar25 = uVar25 + 1;
            } while (uVar25 < uVar24);
          }
          lVar22 = (ulonglong)(iVar10 != 0) + lVar22;
        }
        free(_Memory_00);
        _Count = (undefined4 *)(lVar22 + 0x10c);
        iVar10 = 0;
        goto LAB_1400024ba;
      }
LAB_1400017cd:
      free(_Memory_00);
      iVar10 = 5;
    }
  }
  else {
    local_628 = _Memory;
    if (sVar37 < 4) {
      iVar10 = 2;
    }
    else if ((((*_Memory == 'D') && (_Memory[1] == 'B')) && (_Memory[2] == 'H')) &&
            (_Memory[3] == '1')) {
      if (sVar37 < 0x10c) {
        iVar10 = 2;
      }
      else {
        uVar26 = *(uint *)(_Memory + 4);
        if (uVar26 < 0x1000001) {
          uVar29 = *(uint *)(_Memory + 8);
          if (((ulonglong)uVar26 + 7 >> 3) + (ulonglong)uVar26 * 2 < (ulonglong)uVar29) {
            iVar10 = 3;
          }
          else {
            iVar15 = 0;
            bVar28 = 0;
            local_5b8[0] = 0;
            local_5b8[1] = 0;
            local_5b8[2] = 0;
            local_5b8[3] = 0;
            uVar25 = 0;
            local_5b8[4] = 0;
            local_5b8[5] = 0;
            local_5b8[6] = 0;
            local_5b8[7] = 0;
            local_5b8[8] = 0;
            local_5b8[9] = 0;
            local_5b8[10] = 0;
            local_5b8[0xb] = 0;
            local_5b8[0xc] = 0;
            local_5b8[0xd] = 0;
            local_5b8[0xe] = 0;
            local_5b8[0xf] = 0;
            local_608[0] = 0;
            local_608[1] = 0;
            local_608[2] = 0;
            local_608[3] = 0;
            local_608[4] = 0;
            local_608[5] = 0;
            local_608[6] = 0;
            local_608[7] = 0;
            local_608[8] = 0;
            local_608[9] = 0;
            local_608[10] = 0;
            local_608[0xb] = 0;
            local_608[0xc] = 0;
            local_608[0xd] = 0;
            local_608[0xe] = 0;
            local_608[0xf] = 0;
            local_5b8[0x10] = 0;
            local_5b8[0x11] = 0;
            local_5b8[0x12] = 0;
            local_5b8[0x13] = 0;
            local_5b8[0x14] = 0;
            local_5b8[0x15] = 0;
            local_5b8[0x16] = 0;
            local_5b8[0x17] = 0;
            local_5b8[0x18] = 0;
            local_5b8[0x19] = 0;
            local_5b8[0x1a] = 0;
            local_5b8[0x1b] = 0;
            local_5b8[0x1c] = 0;
            local_5b8[0x1d] = 0;
            local_5b8[0x1e] = 0;
            local_5b8[0x1f] = 0;
            do {
              bVar2 = _Memory[uVar25 + 0xc];
              if (0xf < bVar2) {
                iVar10 = 4;
                goto LAB_1400024b7;
              }
              if (bVar2 != 0) {
                local_5b8[bVar2] = local_5b8[bVar2] + 1;
                iVar15 = iVar15 + 1;
                bVar28 = bVar2;
              }
              uVar20 = (int)uVar25 + 1;
              uVar25 = (ulonglong)uVar20;
            } while ((int)uVar20 < 0x100);
            if (iVar15 == 0) {
              if (uVar29 == 0) {
                if (sVar37 == 0x10c) {
                  _Memory_00 = (void *)0x0;
LAB_140001ed0:
                  _Memory_01 = (undefined4 *)0x0;
                  if ((uVar26 != 0) &&
                     (_Memory_01 = (undefined4 *)malloc((ulonglong)uVar26),
                     _Memory_01 == (undefined4 *)0x0)) goto LAB_1400017cd;
                  uVar25 = 0;
                  uVar24 = 0;
                  bVar38 = false;
                  uVar30 = uVar25;
                  if (uVar29 == 0) {
LAB_1400023b6:
                    bVar39 = (uint)uVar30 == uVar29;
LAB_1400023b9:
                    if ((bVar39) && ((uint)uVar24 == uVar26)) {
                      free(_Memory_00);
                      _Count = (undefined4 *)(ulonglong)uVar26;
                      iVar10 = 0;
                      goto LAB_1400024ba;
                    }
                  }
                  else {
                    do {
                      if (bVar38) goto LAB_14000247e;
                      iVar10 = (int)uVar25;
                      uVar30 = (ulonglong)(iVar10 + 1U);
                      if (iVar10 + 1U < uVar29) {
                        bVar28 = *(byte *)(uVar25 + (longlong)_Memory_00);
                        iVar15 = 0;
                        uVar20 = (uint)uVar24;
                        if ((char)bVar28 < '\0') {
                          iVar15 = 0;
                          if (uVar26 <= uVar20) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar20 + 1);
                          uVar30 = (ulonglong)(iVar10 + 2);
LAB_140001fb7:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 1;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 0x40) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002056;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002056:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 2;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 0x20) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_1400020f6;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_1400020f6:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 3;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 0x10) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002196;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002196:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 4;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 8) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002236;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002236:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          uVar27 = (uint)uVar24;
                          iVar15 = 5;
                          if ((bVar28 & 4) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              iVar15 = 5;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_1400022d6;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_1400022d6:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 6;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 2) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002376;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002376:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 7;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 1) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar28 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar28 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar28 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_1400023a5;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
                        }
                        else {
                          if (iVar10 + 3U <= uVar29) {
                            pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                            bVar2 = *(byte *)((ulonglong)(iVar10 + 2) + (longlong)_Memory_00);
                            uVar30 = (ulonglong)(iVar10 + 3U);
                            uVar27 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                            if ((uVar27 <= uVar20) &&
                               (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar20 <= uVar26)) {
                              uVar20 = 0;
                              if (uVar35 != 0) {
                                do {
                                  uVar20 = uVar20 + 1;
                                  *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                       *(undefined1 *)
                                        ((ulonglong)((int)uVar24 - uVar27) + (longlong)_Memory_01);
                                  uVar24 = (ulonglong)((int)uVar24 + 1);
                                } while (uVar20 < uVar35);
                              }
                              goto LAB_140001fb7;
                            }
                          }
LAB_14000245b:
                          bVar38 = true;
                          if (iVar15 == 0) goto LAB_14000246e;
                        }
                      }
                      else {
LAB_14000246e:
                        bVar38 = true;
                      }
LAB_1400023a5:
                      uVar25 = uVar30;
                    } while ((uint)uVar30 < uVar29);
                    if (!bVar38) goto LAB_1400023b6;
                  }
LAB_14000247e:
                  free(_Memory_00);
                  free(_Memory_01);
                  iVar10 = 3;
                }
                else {
                  iVar10 = 3;
                }
              }
            }
            else if (uVar29 == 0) {
              iVar10 = 4;
            }
            else if (iVar15 == 1) {
              if (bVar28 == 1) {
LAB_140001d01:
                iVar10 = 0;
                uVar20 = 1;
                uVar27 = 0;
                do {
                  uVar25 = (ulonglong)uVar20;
                  iVar10 = (iVar10 + *(int *)((longlong)&local_5c0 + uVar25 * 4 + 4)) * 2;
                  local_5b8[uVar25 + 0x10] = uVar27;
                  local_608[uVar25] = iVar10;
                  uVar25 = 0;
                  do {
                    if ((byte)_Memory[uVar25 + 0xc] == uVar20) {
                      lVar22 = (longlong)(int)uVar27;
                      uVar27 = uVar27 + 1;
                      local_538[lVar22] = (byte)uVar25;
                    }
                    uVar35 = (int)uVar25 + 1;
                    uVar25 = (ulonglong)uVar35;
                  } while ((int)uVar35 < 0x100);
                  uVar20 = uVar20 + 1;
                } while ((int)uVar20 < 0x10);
                _Memory_00 = malloc((ulonglong)uVar29);
                if (_Memory_00 == (void *)0x0) {
                  iVar10 = 5;
                }
                else {
                  uVar30 = 0;
                  uVar25 = 0;
                  iVar10 = 0;
                  if (uVar29 != 0) {
                    do {
                      uVar20 = 0;
                      iVar32 = 1;
                      iVar15 = iVar10;
                      while( true ) {
                        if (sVar37 - 0x10c <= uVar25) {
                          free(_Memory_00);
                          iVar10 = 2;
                          goto LAB_1400024b7;
                        }
                        lVar22 = uVar25 + 0x10c;
                        uVar24 = uVar25 + 1;
                        if (iVar15 != 7) {
                          uVar24 = uVar25;
                        }
                        uVar25 = uVar24;
                        iVar10 = 0;
                        if (iVar15 != 7) {
                          iVar10 = iVar15 + 1;
                        }
                        uVar20 = (byte)_Memory[lVar22] >> (7U - (char)iVar15 & 0x1f) & 1 |
                                 uVar20 * 2;
                        if (((0 < (int)local_5b8[iVar32]) &&
                            (iVar15 = local_608[iVar32], iVar15 <= (int)uVar20)) &&
                           ((int)(uVar20 - iVar15) < (int)local_5b8[iVar32])) break;
                        iVar32 = iVar32 + 1;
                        iVar15 = iVar10;
                        if (0xf < iVar32) {
                          free(_Memory_00);
                          iVar10 = 4;
                          goto LAB_1400024b7;
                        }
                      }
                      *(byte *)(uVar30 + (longlong)_Memory_00) =
                           local_538[(int)((local_5b8[(longlong)iVar32 + 0x10] - iVar15) + uVar20)];
                      uVar20 = (int)uVar30 + 1;
                      uVar30 = (ulonglong)uVar20;
                    } while (uVar20 < uVar29);
                  }
                  if ((iVar10 != 0) + uVar25 == sVar37 - 0x10c) goto LAB_140001ed0;
                  free(_Memory_00);
                  iVar10 = 3;
                }
              }
              else {
                iVar10 = 4;
              }
            }
            else {
              if (DAT_140005008 < 5) {
                iVar10 = 0;
                iVar15 = 1;
              }
              else {
                auVar3._4_4_ = local_5b8[6];
                auVar3._0_4_ = local_5b8[5];
                auVar3._8_4_ = local_5b8[7];
                auVar3._12_4_ = local_5b8[8];
                iVar15 = 0xd;
                auVar3 = vpsllvd_avx2(auVar3,_DAT_1400042a0);
                auVar4._4_4_ = local_5b8[10];
                auVar4._0_4_ = local_5b8[9];
                auVar4._8_4_ = local_5b8[0xb];
                auVar4._12_4_ = local_5b8[0xc];
                auVar4 = vpsllvd_avx2(auVar4,_DAT_140004290);
                auVar5._4_4_ = local_5b8[2];
                auVar5._0_4_ = local_5b8[1];
                auVar5._8_4_ = local_5b8[3];
                auVar5._12_4_ = local_5b8[4];
                auVar5 = vpsllvd_avx2(auVar5,_DAT_1400042b0);
                iVar10 = auVar3._0_4_ + auVar4._0_4_ + auVar5._0_4_ +
                         auVar3._8_4_ + auVar4._8_4_ + auVar5._8_4_ +
                         auVar3._4_4_ + auVar4._4_4_ + auVar5._4_4_ +
                         auVar3._12_4_ + auVar4._12_4_ + auVar5._12_4_;
              }
              iVar32 = 0;
              iVar34 = 0;
              do {
                cVar1 = (char)iVar15;
                iVar32 = iVar32 + (local_5b8[iVar15] << (0xfU - cVar1 & 0x1f));
                lVar22 = (longlong)iVar15;
                iVar15 = iVar15 + 2;
                iVar34 = iVar34 + (local_5b8[lVar22 + 1] << (0xeU - cVar1 & 0x1f));
              } while (iVar15 < 0xf);
              if (iVar15 < 0x10) {
                iVar10 = iVar10 + (local_5b8[iVar15] << (0xfU - (char)iVar15 & 0x1f));
              }
              if (iVar34 + iVar32 + iVar10 < 0x8001) goto LAB_140001d01;
              iVar10 = 4;
            }
          }
        }
        else {
          iVar10 = 3;
        }
      }
    }
    else {
      iVar10 = 1;
    }
  }
LAB_1400024b7:
  _Memory_01 = (undefined4 *)0x0;
  _Count = _Memory_01;
LAB_1400024ba:
  free(local_628);
  if (iVar10 == 0) {
    if (_Count != (undefined4 *)0x0) {
      pFVar11 = (FILE *)__acrt_iob_func(1);
      fwrite(_Memory_01,1,(size_t)_Count,pFVar11);
    }
    free(_Memory_01);
    return 0;
  }
  if (iVar10 == 1) {
    pcVar19 = "ERR magic";
  }
  else {
    if (iVar10 != 2) {
      if (iVar10 == 3) {
        puts("ERR len");
        return 3;
      }
      if (iVar10 != 4) {
        if (iVar10 != 5) {
          puts("ERR code");
          return 4;
        }
        puts("ERR mem");
        return 3;
      }
      puts("ERR code");
      return 4;
    }
    pcVar19 = "ERR trunc";
  }
  puts(pcVar19);
  return 2;
}

// ---- 0x1400025E8 FUN_1400025e8 (size=182) ----

void FUN_1400025e8(void)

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
  uVar5 = FUN_140002b58();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002b4c();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002c90();
    atexit(FUN_140002ccc);
    uVar7 = FUN_140002b50();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002b60();
      bVar2 = FUN_140002ba4();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002b4c);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002b4c();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002b70();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002b4c();
      uVar5 = thunk_FUN_140002b4c();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002bc0(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x1400026A0 FUN_1400026a0 (size=16) ----

undefined8 FUN_1400026a0(void)

{
  FUN_140002b88();
  return 0;
}

// ---- 0x1400026B0 FUN_1400026b0 (size=25) ----

void FUN_1400026b0(void)

{
  ulonglong uVar1;
  
  FUN_140002c24();
  uVar1 = FUN_140002b4c();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400026CC FUN_1400026cc (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_1400026cc(void)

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
  uVar5 = FUN_140002898(1);
  if ((char)uVar5 == '\0') {
    FUN_140002bc0(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar4 = _initterm_e(&DAT_1400041e8,&DAT_140004200);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041d0,&DAT_1400041e0);
        DAT_1400050a0 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002bb0();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002960((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_140002bb8();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002960((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_140001370(*puVar8,lVar1);
      bVar3 = FUN_140002bd0();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_140002838;
    }
  }
  FUN_140002bc0(7);
LAB_140002838:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002848 entry (size=18) ----

void entry(void)

{
  FUN_140002a9c();
  FUN_1400026cc();
  return;
}

// ---- 0x14000285C __scrt_acquire_startup_lock (size=57) ----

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
LAB_14000288a:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400050a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400050a8;
        pvVar1 = DAT_1400050a8;
      }
      DAT_1400050a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_14000288a;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002898 FUN_140002898 (size=58) ----

longlong FUN_140002898(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400050b0 = 1;
  }
  FUN_140002d08();
  cVar1 = FUN_140002b70();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002b70();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002b70();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400028D4 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400050b1 == '\0') {
    if (1 < param_1) {
      FUN_140002bc0(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400050b8 = 0xffffffffffffffff;
      uRam00000001400050c0 = 0xffffffffffffffff;
      _DAT_1400050c8 = 0xffffffffffffffff;
      _DAT_1400050d0 = 0xffffffffffffffff;
      uRam00000001400050d8 = 0xffffffffffffffff;
      _DAT_1400050e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400050b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400050d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400050b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002960 FUN_140002960 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400029ed) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002960(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f8; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400029d6;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400029d6:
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

// ---- 0x1400029F8 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400050a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002A1C __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_140002b70();
    FUN_140002b70();
  }
  return 1;
}

// ---- 0x140002A48 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400050b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400050b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002A84 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002A9C FUN_140002a9c (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002a9c(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140005040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140005040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140005040 == 0x2b992ddfa232) {
      DAT_140005040 = 0x2b992ddfa233;
    }
  }
  _DAT_140005080 = ~DAT_140005040;
  return;
}

// ---- 0x140002B4C FUN_140002b4c (size=3) ----

undefined8 FUN_140002b4c(void)

{
  return 0;
}

// ---- 0x140002B50 FUN_140002b50 (size=6) ----

undefined8 FUN_140002b50(void)

{
  return 1;
}

// ---- 0x140002B58 FUN_140002b58 (size=6) ----

undefined8 FUN_140002b58(void)

{
  return 0x4000;
}

// ---- 0x140002B60 FUN_140002b60 (size=14) ----

void FUN_140002b60(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002b67. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x140002B70 FUN_140002b70 (size=3) ----

undefined1 FUN_140002b70(void)

{
  return 1;
}

// ---- 0x140002B74 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002B78 FUN_140002b78 (size=8) ----

undefined * FUN_140002b78(void)

{
  return &DAT_140005100;
}

// ---- 0x140002B80 FUN_140002b80 (size=8) ----

undefined * FUN_140002b80(void)

{
  return &DAT_140005108;
}

// ---- 0x140002B88 FUN_140002b88 (size=27) ----

void FUN_140002b88(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002b78();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002b80();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002BA4 FUN_140002ba4 (size=12) ----

bool FUN_140002ba4(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x140002BB0 FUN_140002bb0 (size=8) ----

undefined * FUN_140002bb0(void)

{
  return &DAT_140005128;
}

// ---- 0x140002BB8 FUN_140002bb8 (size=8) ----

undefined * FUN_140002bb8(void)

{
  return &DAT_140005120;
}

// ---- 0x140002BC0 FUN_140002bc0 (size=5) ----

void FUN_140002bc0(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002BD0 FUN_140002bd0 (size=82) ----

bool FUN_140002bd0(void)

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

// ---- 0x140002C24 FUN_140002c24 (size=14) ----

void FUN_140002c24(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002c2b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002c34);
  return;
}

// ---- 0x140002C34 FUN_140002c34 (size=90) ----

undefined8 FUN_140002c34(undefined8 *param_1)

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

// ---- 0x140002C90 FUN_140002c90 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002c90(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004750; puVar1 < &DAT_140004750; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002CCC FUN_140002ccc (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002ccc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004760; puVar1 < &DAT_140004760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002D08 FUN_140002d08 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002df3) */
/* WARNING: Removing unreachable block (ram,0x000140002de3) */
/* WARNING: Removing unreachable block (ram,0x000140002dbe) */
/* WARNING: Removing unreachable block (ram,0x000140002d42) */
/* WARNING: Removing unreachable block (ram,0x000140002d20) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002d08(void)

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
    _DAT_140005010 = 0x8000;
    _DAT_140005018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_140005114 = DAT_140005114 | 1;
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
      DAT_140005114 = DAT_140005114 | 2;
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
  DAT_140005008 = 1;
  DAT_14000500c = 2;
  uVar7 = DAT_140005020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    DAT_140005008 = 2;
    DAT_14000500c = 6;
    uVar7 = DAT_140005020 & 0xffffffffffffffee;
  }
  DAT_140005020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      DAT_140005008 = 3;
      uVar5 = DAT_14000500c | 8;
      uVar7 = DAT_140005020;
      if ((uVar11 & 0x20) != 0) {
        DAT_140005008 = 5;
        uVar5 = DAT_14000500c | 0x28;
        uVar7 = DAT_140005020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000500c = DAT_14000500c | 0x68;
          DAT_140005008 = 6;
          uVar5 = DAT_14000500c;
          uVar7 = DAT_140005020 & 0xffffffffffffffd9;
        }
      }
      DAT_140005020 = uVar7;
      DAT_14000500c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005020 = DAT_140005020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140005118 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140005118) {
          DAT_140005020 = DAT_140005020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005020 = DAT_140005020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140002FA4 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140003070 __chkstk (size=78) ----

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

// ---- 0x1400030E0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400030e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003106 FUN_140003106 (size=29) ----

void FUN_140003106(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140003124 FUN_140003124 (size=23) ----

bool FUN_140003124(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
