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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=870) ----
__int64 __fastcall sub_140001000(__int64 a1, int a2, void *a3)
{
  unsigned int v6; // ebx
  __int64 i; // rdx
  __int64 v8; // rcx
  __int64 j; // rdx
  unsigned int v10; // eax
  unsigned int v11; // ecx
  __int64 result; // rax
  int v13; // r9d
  int v14; // ebx
  int v15; // edi
  __int64 k; // rdx
  __int64 v17; // r8
  __int64 v18; // rcx
  __int64 v19; // r8
  __int64 v20; // rcx
  __int64 v21; // r8
  __int64 v22; // rcx
  __int64 v23; // r8
  __int64 v24; // rcx
  __int64 v25; // rax
  int v26; // r11d
  int m; // r10d
  unsigned __int64 v28; // r8
  __int64 v29; // rcx
  __int64 n; // r9
  __int64 v31; // rdx
  int ii; // r8d
  _QWORD v33[1924]; // [rsp+20h] [rbp-E0h] BYREF

  v6 = 0;
  memset(a3, 0, 0x100u);
  memset(v33, 0, 0x800u);
  for ( i = 0; (int)i < a2; ++v33[v8] )
  {
    v8 = *(unsigned __int8 *)(i + a1);
    i = (unsigned int)(i + 1);
  }
  for ( j = 0; j != 256; j += 4 )
  {
    v10 = v6 + 1;
    if ( v33[j] == 0 )
      v10 = v6;
    v11 = v10 + 1;
    if ( v33[j + 1] == 0 )
      v11 = v10;
    result = v11 + 1;
    if ( v33[j + 2] == 0 )
      result = v11;
    v6 = result + 1;
    if ( v33[j + 3] == 0 )
      v6 = result;
  }
  if ( v6 != 0 )
  {
    if ( v6 == 1 )
    {
      result = 0;
      while ( v33[result] == 0 )
      {
        result = (unsigned int)(result + 1);
        if ( (int)result >= 256 )
          return result;
      }
      *((_BYTE *)a3 + result) = 1;
    }
    else
    {
      v13 = 0;
      v14 = 0;
      v15 = 0;
      for ( k = 0; k != 128; k += 2 )
      {
        v17 = v33[k * 2];
        if ( v17 != 0 )
        {
          result = v13;
          LODWORD(v33[k + 256]) = v13++;
          ++v14;
          v18 = 3 * result;
          v33[v18 + 384] = v17;
          v33[v18 + 385] = -1;
          LODWORD(v33[v18 + 386]) = -1;
        }
        v19 = v33[k * 2 + 1];
        if ( v19 != 0 )
        {
          result = v13;
          HIDWORD(v33[k + 256]) = v13++;
          ++v14;
          v20 = 3 * result;
          v33[v20 + 384] = v19;
          v33[v20 + 385] = -1;
          LODWORD(v33[v20 + 386]) = -1;
        }
        v21 = v33[k * 2 + 2];
        if ( v21 != 0 )
        {
          result = v13;
          LODWORD(v33[k + 257]) = v13++;
          ++v14;
          v22 = 3 * result;
          v33[v22 + 384] = v21;
          v33[v22 + 385] = -1;
          LODWORD(v33[v22 + 386]) = -1;
        }
        v23 = v33[k * 2 + 3];
        if ( v23 != 0 )
        {
          result = v13;
          HIDWORD(v33[k + 257]) = v13++;
          ++v14;
          v24 = 3 * result;
          v33[v24 + 384] = v23;
          v33[v24 + 385] = -1;
          LODWORD(v33[v24 + 386]) = -1;
        }
      }
      for ( ; v14 > 1; ++v13 )
      {
        v25 = 0;
        v26 = -1;
        for ( m = -1; (int)v25 < v13; v25 = (unsigned int)(v25 + 1) )
        {
          if ( LODWORD(v33[3 * v25 + 386]) == -1 )
          {
            if ( v26 < 0 || (v28 = v33[3 * v25 + 384]) < v33[3 * v26 + 384] )
            {
              m = v26;
              v26 = v25;
            }
            else if ( m < 0 || v28 < v33[3 * m + 384] )
            {
              m = v25;
            }
          }
        }
        --v14;
        v29 = 3LL * v13;
        result = v33[3 * v26 + 384] + v33[3 * m + 384];
        v33[v29 + 384] = result;
        LODWORD(v33[v29 + 385]) = v26;
        HIDWORD(v33[v29 + 385]) = m;
        LODWORD(v33[v29 + 386]) = -1;
        LODWORD(v33[3 * v26 + 386]) = v13;
        LODWORD(v33[3 * m + 386]) = v13;
      }
      for ( n = 0; n != 256; ++n )
      {
        if ( v33[n] != 0 )
        {
          v31 = *((int *)&v33[256] + n);
          for ( ii = 0; LODWORD(v33[3 * v31 + 386]) != -1; v31 = SLODWORD(v33[3 * (int)v31 + 386]) )
          {
            result = (int)v31;
            ++ii;
          }
          *((_BYTE *)a3 + n) = ii;
          if ( ii > v15 )
            v15 = ii;
        }
      }
      if ( v15 > 15 )
      {
        for ( result = 0; result != 256; ++result )
        {
          if ( v33[result] != 0 )
            *((_BYTE *)a3 + result) = 8;
        }
      }
    }
  }
  return result;
}

// ---- 0x140001370 main (size=4725) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rax
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  char v9; // di
  _BYTE *v10; // r13
  _BYTE *v11; // rsi
  size_t v12; // rbx
  unsigned __int64 v13; // r12
  _BYTE *v14; // rax
  FILE *v15; // rax
  size_t v16; // rax
  size_t v18; // r13
  _BYTE *v19; // r15
  int v20; // r12d
  unsigned __int64 v21; // r9
  int v22; // r8d
  int v23; // edi
  unsigned __int64 v24; // rbx
  __int64 v25; // rdx
  unsigned __int64 v26; // r10
  unsigned __int64 v27; // r11
  unsigned __int64 v28; // rcx
  unsigned __int64 v29; // r9
  unsigned __int64 v30; // rdx
  unsigned __int64 v31; // r15
  unsigned __int64 v32; // r13
  unsigned __int64 v33; // rdi
  __int16 v34; // cx
  size_t v35; // rax
  _BYTE *v36; // rax
  void *v37; // rcx
  __int128 *v38; // rcx
  __int64 v39; // rdx
  char *v40; // rax
  __int128 v41; // xmm0
  __int128 v42; // xmm1
  __int128 v43; // xmm0
  __int128 v44; // xmm1
  __int128 v45; // xmm0
  __int128 v46; // xmm1
  __int128 v47; // xmm0
  __int128 v48; // xmm1
  __int64 v49; // rdi
  __int64 v50; // rcx
  __int64 v51; // rax
  __int64 v52; // rax
  __int64 v53; // rax
  __int64 v54; // rax
  __int64 i; // rdx
  __int64 v56; // rax
  __int32 v57; // r8d
  __int64 v58; // r8
  int v59; // edx
  unsigned __int64 j; // r11
  int v61; // r9d
  unsigned int k; // r10d
  __int64 v63; // rax
  int v64; // ecx
  int v65; // eax
  size_t v66; // rdi
  __int64 v67; // r14
  size_t v68; // r11
  unsigned int v69; // esi
  int v70; // r8d
  int v71; // r9d
  __int64 v72; // rdx
  __int64 v73; // rcx
  unsigned __int8 *v74; // rdi
  int v75; // r8d
  __m128i v76; // xmm2
  __m128i v77; // xmm2
  int v78; // edi
  int v79; // r9d
  int v80; // r11d
  char v81; // cl
  __int32 v82; // eax
  int v83; // r11d
  unsigned int v84; // ebx
  int v85; // r8d
  __int64 v86; // rdx
  __int64 v87; // rax
  unsigned __int64 v88; // r12
  _BYTE *v89; // rdx
  __int64 v90; // r13
  unsigned __int64 v91; // rcx
  int v92; // ebx
  int v93; // r9d
  int v94; // r10d
  unsigned int v95; // edx
  int v96; // eax
  unsigned __int64 v97; // r11
  int v98; // r8d
  int v99; // r8d
  int v100; // ecx
  int v101; // eax
  _BYTE *v102; // rbx
  int v103; // ecx
  __int64 v104; // r9
  __int64 v105; // rax
  __int64 v106; // rcx
  char v107; // r13
  int v108; // r15d
  int v109; // r8d
  __int64 v110; // rcx
  unsigned int v111; // r10d
  unsigned int v112; // r11d
  unsigned int v113; // r8d
  bool v114; // zf
  int v115; // r8d
  __int64 v116; // rcx
  unsigned int v117; // r10d
  unsigned int v118; // r11d
  unsigned int v119; // r8d
  int v120; // r8d
  __int64 v121; // rcx
  unsigned int v122; // r10d
  unsigned int v123; // r11d
  unsigned int v124; // r8d
  int v125; // r8d
  __int64 v126; // rcx
  unsigned int v127; // r10d
  unsigned int v128; // r11d
  unsigned int v129; // r8d
  int v130; // r8d
  __int64 v131; // rcx
  unsigned int v132; // r10d
  unsigned int v133; // r11d
  unsigned int v134; // r8d
  int v135; // r8d
  __int64 v136; // rcx
  unsigned int v137; // r10d
  unsigned int v138; // r11d
  unsigned int v139; // r8d
  int v140; // r8d
  __int64 v141; // rcx
  unsigned int v142; // r10d
  unsigned int v143; // r11d
  unsigned int v144; // r8d
  int v145; // r8d
  __int64 v146; // rcx
  unsigned int v147; // r10d
  unsigned int v148; // r11d
  unsigned int v149; // r8d
  int v150; // r12d
  int v151; // r12d
  int v152; // r12d
  const char *v153; // rcx
  FILE *v154; // rax
  void *Block; // [rsp+30h] [rbp-D0h]
  unsigned __int64 v156; // [rsp+38h] [rbp-C8h]
  _BYTE *v157; // [rsp+40h] [rbp-C0h]
  __int128 v158; // [rsp+50h] [rbp-B0h]
  __int128 v159; // [rsp+60h] [rbp-A0h]
  __int128 v160; // [rsp+70h] [rbp-90h]
  __int128 v161; // [rsp+80h] [rbp-80h]
  unsigned __int64 v162; // [rsp+90h] [rbp-70h]
  unsigned __int64 v163; // [rsp+98h] [rbp-68h]
  __m128i v164[4]; // [rsp+A0h] [rbp-60h] BYREF
  _QWORD v165[8]; // [rsp+E0h] [rbp-20h] BYREF
  _BYTE v166[1280]; // [rsp+120h] [rbp+20h] BYREF
  int v167; // [rsp+660h] [rbp+560h]
  int v168; // [rsp+660h] [rbp+560h]
  int v169; // [rsp+678h] [rbp+578h]
  _BYTE *v170; // [rsp+678h] [rbp+578h]

  if ( argc != 2 || *(_WORD *)(v4 = argv[1]) != 99 && (*v4 != 100 || v4[1] != 0) )
  {
    puts("ERR usage");
    return 2;
  }
  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  v9 = *argv[1];
  Block = malloc(0x1000u);
  v10 = Block;
  if ( Block == nullptr )
  {
LABEL_16:
    puts("ERR mem");
    return 3;
  }
  v11 = nullptr;
  v12 = 4096;
  v13 = 0;
  do
  {
    if ( v13 == v12 )
    {
      v12 *= 2LL;
      v14 = realloc(v10, v12);
      if ( v14 == nullptr )
      {
        free(v10);
        goto LABEL_16;
      }
      v10 = v14;
      Block = v14;
    }
    v15 = _acrt_iob_func(0);
    v16 = fread(&v10[v13], 1u, v12 - v13, v15);
    v13 += v16;
  }
  while ( v16 != 0 );
  if ( v10 == nullptr )
    goto LABEL_16;
  if ( v9 != 99 )
  {
    if ( v13 >= 4 )
    {
      if ( *v10 == 68 && v10[1] == 66 && v10[2] == 72 && v10[3] == 49 )
      {
        if ( v13 >= 0x10C )
        {
          v67 = (unsigned __int8)v10[4] | (((unsigned __int8)v10[5] | (*((unsigned __int16 *)v10 + 3) << 8)) << 8);
          if ( (unsigned int)v67 <= 0x1000000 )
          {
            v68 = (unsigned int)v67;
            Block = v10;
            v69 = (unsigned __int8)v10[8] | (((unsigned __int8)v10[9] | (*((unsigned __int16 *)v10 + 5) << 8)) << 8);
            if ( v69 > ((unsigned __int64)(v67 + 7) >> 3) + 2 * v67 )
            {
              v11 = nullptr;
              v20 = 3;
              goto LABEL_250;
            }
            v70 = 0;
            v71 = 0;
            memset(v164, 0, sizeof(v164));
            v72 = 0;
            v158 = 0;
            v159 = 0;
            v160 = 0;
            v161 = 0;
            memset(v165, 0, sizeof(v165));
            do
            {
              v73 = (unsigned __int8)v10[v72 + 12];
              if ( (unsigned int)v73 > 0xF )
              {
                v11 = nullptr;
                v20 = 4;
                goto LABEL_250;
              }
              if ( v10[v72 + 12] != 0 )
              {
                ++v164[0].m128i_i32[v73];
                v71 = v73;
                ++v70;
              }
              v72 = (unsigned int)(v72 + 1);
            }
            while ( (int)v72 < 256 );
            if ( v70 != 0 )
            {
              if ( v69 == 0 )
              {
                v11 = nullptr;
                v20 = 4;
                goto LABEL_250;
              }
              if ( v70 == 1 )
              {
                if ( v71 != 1 )
                {
                  v11 = nullptr;
                  v20 = 4;
                  goto LABEL_250;
                }
              }
              else
              {
                if ( _isa_available < 5 )
                {
                  v78 = 0;
                  v75 = 1;
                }
                else
                {
                  v75 = 13;
                  v76 = _mm_add_epi32(
                          _mm_add_epi32(
                            _mm_sllv_epi32(*(__m128i *)((char *)&v164[1] + 4), (__m128i)xmmword_1400042A0),
                            _mm_sllv_epi32(*(__m128i *)((char *)&v164[2] + 4), (__m128i)xmmword_140004290)),
                          _mm_sllv_epi32(*(__m128i *)((char *)v164 + 4), (__m128i)xmmword_1400042B0));
                  v77 = _mm_add_epi32(v76, _mm_srli_si128(v76, 8));
                  v78 = _mm_cvtsi128_si32(_mm_add_epi32(v77, _mm_srli_si128(v77, 4)));
                }
                v79 = 0;
                v80 = 0;
                do
                {
                  v79 += v164[0].m128i_i32[v75] << (15 - v75);
                  v81 = 14 - v75;
                  v82 = v164[0].m128i_i32[v75 + 1];
                  v75 += 2;
                  v80 += v82 << v81;
                }
                while ( v75 <= 14 );
                if ( v75 <= 15 )
                  v78 += v164[0].m128i_i32[v75] << (15 - v75);
                if ( v78 + v80 + v79 > 0x8000 )
                {
                  v11 = nullptr;
                  v20 = 4;
                  goto LABEL_250;
                }
              }
              v83 = 0;
              v84 = 1;
              v85 = 0;
              do
              {
                v83 = 2 * (*((_DWORD *)&v163 + v84 + 1) + v83);
                *((_DWORD *)v165 + v84) = v85;
                *((_DWORD *)&v158 + v84) = v83;
                v86 = 0;
                do
                {
                  if ( (unsigned __int8)v10[v86 + 12] == v84 )
                  {
                    v87 = v85++;
                    v166[v87] = v86;
                  }
                  v86 = (unsigned int)(v86 + 1);
                }
                while ( (int)v86 < 256 );
                ++v84;
              }
              while ( (int)v84 <= 15 );
              v88 = v13 - 268;
              v74 = (unsigned __int8 *)malloc(v69);
              if ( v74 == nullptr )
              {
                v11 = nullptr;
                v20 = 5;
                goto LABEL_249;
              }
              v89 = v10 + 268;
              v90 = 0;
              v170 = v89;
              v91 = 0;
              v92 = 0;
              while ( 1 )
              {
                v93 = 0;
                v94 = 1;
                while ( 1 )
                {
                  if ( v91 >= v88 )
                  {
                    free(v74);
                    v11 = nullptr;
                    v20 = 2;
                    goto LABEL_250;
                  }
                  v95 = (unsigned __int8)v89[v91];
                  v96 = v92 + 1;
                  v97 = v91 + 1;
                  v98 = v92;
                  if ( v92 != 7 )
                    v97 = v91;
                  v92 = 0;
                  if ( v98 != 7 )
                    v92 = v96;
                  v93 = (2 * v93) | (v95 >> (7 - v98)) & 1;
                  v99 = v164[0].m128i_i32[v94];
                  if ( v99 > 0 )
                  {
                    v100 = *((_DWORD *)&v158 + v94);
                    if ( v93 >= v100 && v93 - v100 < v99 )
                      break;
                  }
                  if ( ++v94 > 15 )
                  {
                    free(v74);
                    v11 = nullptr;
                    v20 = 4;
                    goto LABEL_250;
                  }
                  v89 = v170;
                  v91 = v97;
                }
                v101 = *((_DWORD *)v165 + v94) - v100;
                v91 = v97;
                v74[v90] = v166[v93 + v101];
                v90 = (unsigned int)(v90 + 1);
                if ( (unsigned int)v90 >= v69 )
                  break;
                v89 = v170;
              }
              if ( v97 + (v92 != 0) == v88 )
              {
                v68 = (unsigned int)v67;
                goto LABEL_159;
              }
              free(v74);
              v11 = nullptr;
              v20 = 3;
            }
            else
            {
              if ( v69 != 0 )
              {
                v11 = nullptr;
                v20 = 4;
                goto LABEL_250;
              }
              Block = v10;
              if ( v13 != 268 )
              {
                v11 = nullptr;
                v20 = 3;
                goto LABEL_250;
              }
              v74 = nullptr;
LABEL_159:
              v102 = nullptr;
              if ( (_DWORD)v67 != 0 )
              {
                v102 = malloc(v68);
                if ( v102 == nullptr )
                {
                  v37 = v74;
                  goto LABEL_62;
                }
              }
              v103 = 0;
              LODWORD(v104) = 0;
              v105 = 0;
              v168 = 0;
              if ( v69 != 0 )
              {
                while ( 2 )
                {
                  if ( v103 != 0 )
                    goto LABEL_246;
                  v106 = (unsigned int)v104;
                  v104 = (unsigned int)(v104 + 1);
                  if ( (unsigned int)v104 >= v69 )
                    goto LABEL_245;
                  v107 = v74[v106];
                  v108 = 0;
                  if ( v107 >= 0 )
                  {
                    if ( (int)v104 + 2 > v69 )
                      goto LABEL_244;
                    v109 = v74[v104];
                    v110 = (unsigned int)(v104 + 1);
                    LODWORD(v104) = v104 + 2;
                    v111 = (v109 | ((v74[v110] & 0xF) << 8)) + 1;
                    if ( v111 > (unsigned int)v105 )
                      goto LABEL_244;
                    v112 = (v74[v110] >> 4) + 3;
                    if ( v112 + (unsigned int)v105 > (unsigned int)v67 )
                      goto LABEL_244;
                    v113 = 0;
                    if ( v74[v110] >> 4 != -3 )
                    {
                      do
                      {
                        ++v113;
                        v102[v105] = v102[(unsigned int)v105 - v111];
                        v105 = (unsigned int)(v105 + 1);
                      }
                      while ( v113 < v112 );
                    }
LABEL_173:
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 1;
                    if ( (v107 & 0x40) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v115 = v74[(unsigned int)v104];
                      v116 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v117 = (v115 | ((v74[v116] & 0xF) << 8)) + 1;
                      if ( v117 > (unsigned int)v105 )
                        goto LABEL_244;
                      v118 = (v74[v116] >> 4) + 3;
                      if ( v118 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v119 = 0;
                      if ( v74[v116] >> 4 != -3 )
                      {
                        do
                        {
                          ++v119;
                          v102[v105] = v102[(unsigned int)v105 - v117];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v119 < v118 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 2;
                    if ( (v107 & 0x20) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v120 = v74[(unsigned int)v104];
                      v121 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v122 = (v120 | ((v74[v121] & 0xF) << 8)) + 1;
                      if ( v122 > (unsigned int)v105 )
                        goto LABEL_244;
                      v123 = (v74[v121] >> 4) + 3;
                      if ( v123 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v124 = 0;
                      if ( v74[v121] >> 4 != -3 )
                      {
                        do
                        {
                          ++v124;
                          v102[v105] = v102[(unsigned int)v105 - v122];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v124 < v123 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 3;
                    if ( (v107 & 0x10) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v125 = v74[(unsigned int)v104];
                      v126 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v127 = (v125 | ((v74[v126] & 0xF) << 8)) + 1;
                      if ( v127 > (unsigned int)v105 )
                        goto LABEL_244;
                      v128 = (v74[v126] >> 4) + 3;
                      if ( v128 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v129 = 0;
                      if ( v74[v126] >> 4 != -3 )
                      {
                        do
                        {
                          ++v129;
                          v102[v105] = v102[(unsigned int)v105 - v127];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v129 < v128 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 4;
                    if ( (v107 & 8) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v130 = v74[(unsigned int)v104];
                      v131 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v132 = (v130 | ((v74[v131] & 0xF) << 8)) + 1;
                      if ( v132 > (unsigned int)v105 )
                        goto LABEL_244;
                      v133 = (v74[v131] >> 4) + 3;
                      if ( v133 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v134 = 0;
                      if ( v74[v131] >> 4 != -3 )
                      {
                        do
                        {
                          ++v134;
                          v102[v105] = v102[(unsigned int)v105 - v132];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v134 < v133 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 5;
                    if ( (v107 & 4) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v135 = v74[(unsigned int)v104];
                      v136 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v137 = (v135 | ((v74[v136] & 0xF) << 8)) + 1;
                      if ( v137 > (unsigned int)v105 )
                        goto LABEL_244;
                      v138 = (v74[v136] >> 4) + 3;
                      if ( v138 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v139 = 0;
                      if ( v74[v136] >> 4 != -3 )
                      {
                        do
                        {
                          ++v139;
                          v102[v105] = v102[(unsigned int)v105 - v137];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v139 < v138 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 6;
                    if ( (v107 & 2) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v140 = v74[(unsigned int)v104];
                      v141 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v142 = (v140 | ((v74[v141] & 0xF) << 8)) + 1;
                      if ( v142 > (unsigned int)v105 )
                        goto LABEL_244;
                      v143 = (v74[v141] >> 4) + 3;
                      if ( v143 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v144 = 0;
                      if ( v74[v141] >> 4 != -3 )
                      {
                        do
                        {
                          ++v144;
                          v102[v105] = v102[(unsigned int)v105 - v142];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v144 < v143 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 7;
                    if ( (v107 & 1) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v145 = v74[(unsigned int)v104];
                      v146 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v147 = (v145 | ((v74[v146] & 0xF) << 8)) + 1;
                      if ( v147 > (unsigned int)v105 )
                        goto LABEL_244;
                      v148 = (v74[v146] >> 4) + 3;
                      if ( v148 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v149 = 0;
                      if ( v74[v146] >> 4 != -3 )
                      {
                        do
                        {
                          ++v149;
                          v102[v105] = v102[(unsigned int)v105 - v147];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v149 < v148 );
                      }
                    }
                  }
                  else
                  {
                    if ( (unsigned int)v105 < (unsigned int)v67 )
                    {
                      v102[v105] = v74[v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                      goto LABEL_173;
                    }
LABEL_244:
                    v168 = 1;
                    if ( v108 == 0 )
                    {
LABEL_245:
                      v103 = 1;
                      v168 = 1;
LABEL_232:
                      if ( (unsigned int)v104 >= v69 )
                      {
                        if ( v103 != 0 )
                          goto LABEL_246;
                        goto LABEL_234;
                      }
                      continue;
                    }
                  }
                  break;
                }
                v103 = v168;
                goto LABEL_232;
              }
LABEL_234:
              v114 = (_DWORD)v104 == v69;
LABEL_235:
              if ( v114 && (_DWORD)v105 == (_DWORD)v67 )
              {
                free(v74);
                v11 = v102;
                v66 = (unsigned int)v67;
                v20 = 0;
                goto LABEL_251;
              }
LABEL_246:
              free(v74);
              free(v102);
              v11 = nullptr;
              v20 = 3;
            }
            goto LABEL_250;
          }
          v20 = 3;
        }
        else
        {
          v20 = 2;
        }
      }
      else
      {
        v20 = 1;
      }
    }
    else
    {
      v20 = 2;
    }
LABEL_249:
    Block = v10;
LABEL_250:
    v66 = 0;
    goto LABEL_251;
  }
  if ( v13 > 0x1000000 )
  {
    free(v10);
    puts("ERR len");
    return 3;
  }
  v18 = v13 + ((v13 + 7) >> 3) + 8;
  v163 = v18;
  v157 = malloc(v18);
  v19 = v157;
  if ( v157 == nullptr )
  {
    v20 = 5;
    goto LABEL_250;
  }
  v21 = 0;
  v22 = 0;
  v156 = 0;
  v23 = 0;
  v167 = 0;
  v24 = 0;
  v169 = 0;
  if ( v13 != 0 )
  {
    while ( 2 )
    {
      v25 = 4096;
      if ( (unsigned __int64)v11 < 0x1000 )
        v25 = (__int64)v11;
      v26 = v13 - (_QWORD)v11;
      v162 = v25;
      if ( v13 - (unsigned __int64)v11 > 0x12 )
      {
        v26 = 18;
        goto LABEL_25;
      }
      if ( v26 >= 3 )
      {
LABEL_25:
        v27 = 0;
        v28 = 0;
        v29 = 1;
        if ( v25 != 0 )
        {
          do
          {
            v30 = 0;
            v31 = v27;
            v32 = v28;
            v33 = v27;
            do
            {
              if ( v11[(_QWORD)Block - v29 + v30] != v11[(_QWORD)Block + v30] )
                break;
              ++v30;
            }
            while ( v30 < v26 );
            if ( v30 > v27 )
            {
              v27 = v30;
              LOWORD(v28) = v29;
              if ( v30 == v26 )
                break;
            }
            v28 = v29;
            v27 = v30;
            if ( v30 <= v31 )
              v28 = v32;
            ++v29;
            if ( v30 <= v33 )
              v27 = v33;
          }
          while ( v29 <= v162 );
          v23 = v169;
          v18 = v163;
          if ( v27 >= 3 )
          {
            if ( v169 != 0 )
            {
              v22 = v167;
              v21 = v156;
            }
            else
            {
              if ( v24 >= v163 )
              {
                v19 = v157;
                v24 = 0;
                sub_140001000((__int64)v157, 0, v166);
                v35 = 268;
                goto LABEL_60;
              }
              v21 = v24;
              v156 = v24++;
              v22 = 0;
              v167 = 0;
            }
            v19 = v157;
            if ( v24 + 2 > v163 )
              goto LABEL_58;
            v34 = v28 - 1;
            v157[v24] = v34;
            v157[++v24] = (16 * (v27 - 3)) | HIBYTE(v34) & 0xF;
            goto LABEL_50;
          }
          v22 = v167;
          v19 = v157;
        }
        v21 = v156;
      }
      if ( v23 == 0 )
      {
        if ( v24 >= v18 )
          goto LABEL_58;
        v21 = v24;
        v156 = v24++;
        v22 = 0;
      }
      if ( v24 >= v18 )
      {
LABEL_58:
        v24 = 0;
        sub_140001000((__int64)v19, 0, v166);
        v35 = 268;
        goto LABEL_60;
      }
      v27 = 1;
      v22 |= 0x80u >> v23;
      v19[v24] = v11[(_QWORD)Block];
      v167 = v22;
LABEL_50:
      ++v23;
      ++v24;
      v11 += v27;
      v169 = v23;
      if ( v23 == 8 )
      {
        v23 = 0;
        v19[v21] = v22;
        v169 = 0;
      }
      if ( (unsigned __int64)v11 >= v13 )
      {
        if ( v23 != 0 )
          v19[v21] = v22;
        break;
      }
      continue;
    }
  }
  sub_140001000((__int64)v19, v24, v166);
  if ( v24 != 0 )
    v35 = 2 * v24 + 270;
  else
    v35 = 268;
LABEL_60:
  v36 = malloc(v35);
  v11 = v36;
  if ( v36 == nullptr )
  {
    v37 = v19;
LABEL_62:
    free(v37);
    v11 = nullptr;
    v20 = 5;
    goto LABEL_250;
  }
  v36[4] = v13;
  v38 = (__int128 *)v166;
  *(_DWORD *)v36 = 826819140;
  v39 = 2;
  v36[8] = v24;
  v36[5] = BYTE1(v13);
  v36[6] = BYTE2(v13);
  v36[9] = BYTE1(v24);
  v36[10] = BYTE2(v24);
  v36[11] = BYTE3(v24);
  v40 = v36 + 12;
  v11[7] = BYTE3(v13);
  do
  {
    v40 += 128;
    v41 = *v38;
    v42 = v38[1];
    v38 += 8;
    *((_OWORD *)v40 - 8) = v41;
    v43 = *(v38 - 6);
    *((_OWORD *)v40 - 7) = v42;
    v44 = *(v38 - 5);
    *((_OWORD *)v40 - 6) = v43;
    v45 = *(v38 - 4);
    *((_OWORD *)v40 - 5) = v44;
    v46 = *(v38 - 3);
    *((_OWORD *)v40 - 4) = v45;
    v47 = *(v38 - 2);
    *((_OWORD *)v40 - 3) = v46;
    v48 = *(v38 - 1);
    *((_OWORD *)v40 - 2) = v47;
    *((_OWORD *)v40 - 1) = v48;
    --v39;
  }
  while ( v39 != 0 );
  v49 = 0;
  if ( v24 != 0 )
  {
    v164[0].m128i_i32[0] = 0;
    v158 = 0;
    v50 = 0;
    v159 = 0;
    v160 = 0;
    v161 = 0;
    do
    {
      v51 = (unsigned __int8)v166[v50];
      if ( (_BYTE)v51 != 0 )
        ++*((_DWORD *)&v158 + v51);
      v52 = (unsigned __int8)v166[v50 + 1];
      if ( (_BYTE)v52 != 0 )
        ++*((_DWORD *)&v158 + v52);
      v53 = (unsigned __int8)v166[v50 + 2];
      if ( (_BYTE)v53 != 0 )
        ++*((_DWORD *)&v158 + v53);
      v54 = (unsigned __int8)v166[v50 + 3];
      if ( (_BYTE)v54 != 0 )
        ++*((_DWORD *)&v158 + v54);
      v50 += 4;
    }
    while ( v50 != 256 );
    v164[0].m128i_i32[1] = 2 * v158;
    v164[0].m128i_i32[2] = 2 * (DWORD1(v158) + 2 * v158);
    v164[0].m128i_i32[3] = 2 * (DWORD2(v158) + v164[0].m128i_i32[2]);
    v164[1].m128i_i32[0] = 2 * (HIDWORD(v158) + v164[0].m128i_i32[3]);
    v164[1].m128i_i32[1] = 2 * (v159 + v164[1].m128i_i32[0]);
    v164[1].m128i_i32[2] = 2 * (DWORD1(v159) + v164[1].m128i_i32[1]);
    v164[1].m128i_i32[3] = 2 * (DWORD2(v159) + v164[1].m128i_i32[2]);
    v164[2].m128i_i32[0] = 2 * (HIDWORD(v159) + v164[1].m128i_i32[3]);
    v164[2].m128i_i32[1] = 2 * (v160 + v164[2].m128i_i32[0]);
    v164[2].m128i_i32[2] = 2 * (DWORD1(v160) + v164[2].m128i_i32[1]);
    v164[2].m128i_i32[3] = 2 * (DWORD2(v160) + v164[2].m128i_i32[2]);
    v164[3].m128i_i32[0] = 2 * (HIDWORD(v160) + v164[2].m128i_i32[3]);
    v164[3].m128i_i32[1] = 2 * (v161 + v164[3].m128i_i32[0]);
    v164[3].m128i_i32[2] = 2 * (DWORD1(v161) + v164[3].m128i_i32[1]);
    v164[3].m128i_i32[3] = 2 * (DWORD2(v161) + v164[3].m128i_i32[2]);
    for ( i = 0; i != 256; ++i )
    {
      v56 = (unsigned __int8)v166[i];
      if ( (_BYTE)v56 != 0 )
      {
        v57 = v164[0].m128i_i32[v56];
        v164[0].m128i_i32[v56] = v57 + 1;
      }
      else
      {
        v57 = 0;
      }
      *(_DWORD *)&v166[4 * i + 256] = v57;
    }
    v58 = 0;
    v59 = 0;
    for ( j = 0; j < v24; ++j )
    {
      v61 = (unsigned __int8)v166[(unsigned __int8)v19[j]] - 1;
      for ( k = *(_DWORD *)&v166[4 * (unsigned __int8)v19[j] + 256]; v61 >= 0; --v61 )
      {
        if ( v59 == 0 )
          v11[v58 + 268] = 0;
        if ( ((k >> v61) & 1) != 0 )
          v11[v58 + 268] |= 0x80u >> v59;
        v63 = v58 + 1;
        v64 = v59 + 1;
        if ( v59 != 7 )
          v63 = v58;
        v58 = v63;
        v65 = v59;
        v59 = 0;
        if ( v65 != 7 )
          v59 = v64;
      }
    }
    LOBYTE(v49) = v59 != 0;
    v49 += v58;
  }
  free(v19);
  v66 = v49 + 268;
  v20 = 0;
LABEL_251:
  free(Block);
  if ( v20 != 0 )
  {
    v150 = v20 - 1;
    if ( v150 != 0 )
    {
      v151 = v150 - 1;
      if ( v151 != 0 )
      {
        v152 = v151 - 1;
        if ( v152 != 0 )
        {
          if ( v152 == 2 )
          {
            puts("ERR mem");
            return 3;
          }
          else
          {
            puts("ERR code");
            return 4;
          }
        }
        else
        {
          puts("ERR len");
          return 3;
        }
      }
      v153 = "ERR trunc";
    }
    else
    {
      v153 = "ERR magic";
    }
    puts(v153);
    return 2;
  }
  if ( v66 != 0 )
  {
    v154 = _acrt_iob_func(1u);
    fwrite(v11, 1u, v66, v154);
  }
  free(v11);
  return 0;
}

// ---- 0x140002B74 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002BC4 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400030E0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003100 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
