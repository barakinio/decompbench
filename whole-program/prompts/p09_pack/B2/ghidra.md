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
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p09_pack / B2

## File
- binary: `p09_pack.exe`
- sha256: `9565f96fffcdfc23d1268d6723817c2a555010a4bd174fddd704d56f2165afa9`
- size: 15360 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2AEC (VA 0x140002AEC)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x20DC | 0x2200 | 6.254 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0xF6C | 0x1000 | 4.105 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x128 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x1D4 | 0x200 | 3.575 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.648 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `memset`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `malloc`, `free`, `realloc`, `_set_new_mode`
- **api-ms-win-crt-stdio-l1-1-0.dll** (8): `puts`, `fwrite`, `fread`, `__acrt_iob_func`, `_setmode`, `_set_fmode`, `_fileno`, `__p__commode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_set_app_type`, `_configure_narrow_argv`, `_seh_filter_exe`, `_crt_atexit`, `_get_initial_narrow_environment`, `terminate`, `_initterm_e`, `exit`, `_exit`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_initterm`, `_register_onexit_function`, `_initialize_onexit_table`, `_initialize_narrow_environment`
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

126 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004030 | .rdata | ascii | `$L` |
| 0x140004040 | .rdata | ascii | `FL` |
| 0x140004048 | .rdata | ascii | `PL` |
| 0x140004050 | .rdata | ascii | `hL` |
| 0x140004058 | .rdata | ascii | `~L` |
| 0x140004060 | .rdata | ascii | `bO` |
| 0x140004088 | .rdata | ascii | `LN` |
| 0x140004098 | .rdata | ascii | `6N` |
| 0x1400040A8 | .rdata | ascii | `.M` |
| 0x1400040C0 | .rdata | ascii | `BM` |
| 0x1400040D8 | .rdata | ascii | `~M` |
| 0x140004138 | .rdata | ascii | `lN` |
| 0x140004140 | .rdata | ascii | `\\M` |
| 0x140004188 | .rdata | ascii | `\\N` |
| 0x1400041C8 | .rdata | ascii | `b0` |
| 0x1400041D8 | .rdata | ascii | `T)` |
| 0x1400041F8 | .rdata | ascii | `D)` |
| 0x140004260 | .rdata | ascii | `ERR usage` |
| 0x140004270 | .rdata | ascii | `ERR mem` |
| 0x140004278 | .rdata | ascii | `ERR len` |
| 0x140004280 | .rdata | ascii | `ERR code` |
| 0x140004290 | .rdata | ascii | `ERR magic` |
| 0x1400042A0 | .rdata | ascii | `ERR trunc` |
| 0x140004318 | .rdata | ascii | `@P` |
| 0x140004498 | .rdata | ascii | `I'` |
| 0x14000449C | .rdata | ascii | `X'` |
| 0x1400044A8 | .rdata | ascii | `_(` |
| 0x1400044B0 | .rdata | ascii | `#+` |
| 0x140004798 | .rdata | ascii | `pG` |
| 0x1400047A8 | .rdata | ascii | `pG` |
| 0x1400047C9 | .rdata | ascii | `t?` |
| 0x1400047CD | .rdata | ascii | `dD` |
| 0x1400047F1 | .rdata | ascii | `t?` |
| 0x1400047F5 | .rdata | ascii | `dD` |
| 0x140004818 | .rdata | ascii | `$" ` |
| 0x14000484F | .rdata | ascii | `0!` |
| 0x140004864 | .rdata | ascii | `6#` |
| 0x140004868 | .rdata | ascii | `HH` |
| 0x140004880 | .rdata | ascii | `6#` |
| 0x140004884 | .rdata | ascii | `HH` |
| 0x140004890 | .rdata | ascii | `6#` |
| 0x140004894 | .rdata | ascii | `HH` |
| 0x140004960 | .rdata | ascii | `8L` |
| 0x140004968 | .rdata | ascii | `8J` |
| 0x140004978 | .rdata | ascii | `@@` |
| 0x14000497C | .rdata | ascii | `hJ` |
| 0x14000498C | .rdata | ascii | `p@` |
| 0x140004990 | .rdata | ascii | `HK` |
| 0x1400049A0 | .rdata | ascii | `PA` |
| 0x1400049C4 | .rdata | ascii | ` O` |
| 0x1400049D8 | .rdata | ascii | `@O` |
| 0x140004A28 | .rdata | ascii | `$L` |
| 0x140004A38 | .rdata | ascii | `FL` |
| 0x140004A40 | .rdata | ascii | `PL` |
| 0x140004A48 | .rdata | ascii | `hL` |
| 0x140004A50 | .rdata | ascii | `~L` |
| 0x140004A58 | .rdata | ascii | `bO` |
| 0x140004A80 | .rdata | ascii | `LN` |
| 0x140004A90 | .rdata | ascii | `6N` |
| 0x140004AA0 | .rdata | ascii | `.M` |
| 0x140004AB8 | .rdata | ascii | `BM` |
| 0x140004AD0 | .rdata | ascii | `~M` |
| 0x140004B30 | .rdata | ascii | `lN` |
| 0x140004B38 | .rdata | ascii | `\\M` |
| 0x140004B80 | .rdata | ascii | `\\N` |
| 0x140004B92 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004BAC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004BC2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004BD8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004BF2 | .rdata | ascii | `InitializeSListHead` |
| 0x140004C08 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004C26 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004C38 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004C48 | .rdata | ascii | `memset` |
| 0x140004C52 | .rdata | ascii | `__C_specific_handler` |
| 0x140004C6A | .rdata | ascii | `__current_exception` |
| 0x140004C80 | .rdata | ascii | `__current_exception_context` |
| 0x140004C9C | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004CB0 | .rdata | ascii | `free` |
| 0x140004CB8 | .rdata | ascii | `malloc` |
| 0x140004CC2 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004CD0 | .rdata | utf16 | `c&` |
| 0x140004CD4 | .rdata | ascii | `_fileno` |
| 0x140004CDE | .rdata | ascii | `fread` |
| 0x140004CE6 | .rdata | ascii | `fwrite` |
| 0x140004CF0 | .rdata | ascii | `puts` |
| 0x140004CF8 | .rdata | ascii | `realloc` |
| 0x140004CFE | .rdata | utf16 | `cW` |
| 0x140004D02 | .rdata | ascii | `_setmode` |
| 0x140004D0E | .rdata | ascii | `_seh_filter_exe` |
| 0x140004D1C | .rdata | utf16 | `eB` |
| 0x140004D20 | .rdata | ascii | `_set_app_type` |
| 0x140004D30 | .rdata | ascii | `__setusermatherr` |
| 0x140004D44 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004D5E | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004D80 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004D9E | .rdata | utf16 | `t6` |
| 0x140004DA2 | .rdata | ascii | `_initterm` |
| 0x140004DAA | .rdata | utf16 | `m7` |
| 0x140004DAE | .rdata | ascii | `_initterm_e` |
| 0x140004DB8 | .rdata | utf16 | `eU` |
| 0x140004DBC | .rdata | ascii | `exit` |
| 0x140004DC4 | .rdata | ascii | `_exit` |
| 0x140004DC8 | .rdata | utf16 | `tT` |
| 0x140004DCC | .rdata | ascii | `_set_fmode` |
| 0x140004DDA | .rdata | ascii | `__p___argc` |
| 0x140004DE8 | .rdata | ascii | `__p___argv` |
| 0x140004DF6 | .rdata | ascii | `_cexit` |
| 0x140004E00 | .rdata | ascii | `_c_exit` |
| 0x140004E06 | .rdata | utf16 | `t=` |
| 0x140004E0A | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004E38 | .rdata | ascii | `_configthreadlocale` |
| 0x140004E4E | .rdata | ascii | `_set_new_mode` |
| 0x140004E5E | .rdata | ascii | `__p__commode` |
| 0x140004E6E | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004E8A | .rdata | ascii | `_register_onexit_function` |
| 0x140004EA6 | .rdata | ascii | `_crt_atexit` |
| 0x140004EB0 | .rdata | utf16 | `tg` |
| 0x140004EB4 | .rdata | ascii | `terminate` |
| 0x140004EBE | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004EDE | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004EFE | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004F20 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004F40 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004F64 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  904b0000 00000000 aa4b0000 00000000
140004010  c04b0000 00000000 d64b0000 00000000
140004020  f04b0000 00000000 064c0000 00000000
140004030  244c0000 00000000 00000000 00000000
140004040  464c0000 00000000 504c0000 00000000
140004050  684c0000 00000000 7e4c0000 00000000
140004060  624f0000 00000000 00000000 00000000
140004070  b64c0000 00000000 ae4c0000 00000000
140004080  f64c0000 00000000 4c4e0000 00000000
140004090  00000000 00000000 364e0000 00000000
1400040A0  00000000 00000000 2e4d0000 00000000
1400040B0  00000000 00000000 1e4d0000 00000000
1400040C0  424d0000 00000000 0c4d0000 00000000
1400040D0  a44e0000 00000000 7e4d0000 00000000
1400040E0  b24e0000 00000000 ac4d0000 00000000
1400040F0  ba4d0000 00000000 c24d0000 00000000
140004100  d84d0000 00000000 e64d0000 00000000
140004110  f44d0000 00000000 fe4d0000 00000000
140004120  084e0000 00000000 a04d0000 00000000
140004130  884e0000 00000000 6c4e0000 00000000
140004140  5c4d0000 00000000 00000000 00000000
140004150  ee4c0000 00000000 e44c0000 00000000
140004160  dc4c0000 00000000 c04c0000 00000000
140004170  004d0000 00000000 ca4d0000 00000000
140004180  d24c0000 00000000 5c4e0000 00000000
140004190  00000000 00000000 182e0040 01000000
1400041A0  182e0040 01000000 80300040 01000000
1400041B0  a0300040 01000000 a0300040 01000000
1400041C0  00000000 00000000 62300040 01000000
1400041D0  00000000 00000000 54290040 01000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  8c280040 01000000 44290040 01000000
140004200  00000000 00000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  06000000 05000000 04000000 03000000
140004240  0a000000 09000000 08000000 07000000
140004250  0e000000 0d000000 0c000000 0b000000
140004260  45525220 75736167 65000000 00000000
140004270  45525220 6d656d00 45525220 6c656e00
140004280  45525220 636f6465 00000000 00000000
140004290  45525220 6d616769 63000000 00000000
1400042A0  45525220 7472756e 63000000 00000000
1400042B0  ffffffff ffffffff ffffffff ffffffff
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
140004490  b8440000 18000000 49270000 58270000
1400044A0  ba270000 0a280000 5f280000 0d2b0000
1400044B0  232b0000 b32c0000 00100000 90150000
1400044C0  f0250000 d0090000 a6300000 36000000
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
140004770  01110700 1134aa00 1101a400 0af008e0
140004780  06600000 21100400 1074a900 0854a800
140004790  a0160000 d4160000 70470000 21000000
1400047A0  a0160000 d4160000 70470000 011d0500
1400047B0  1d014000 0fc00d30 0c500000 211d0a00
1400047C0  1de43d00 19d43e00 15743f00 0d644400
1400047D0  04f43c00 e0180000 4f190000 ac470000
1400047E0  21000a00 00f43c00 00e43d00 00d43e00
1400047F0  00743f00 00644400 e0180000 4f190000
140004800  ac470000 21000000 e0180000 4f190000
140004810  ac470000 01240900 242220f0 1ee01cd0
140004820  1ac01870 17601650 15300000 011c0700
140004830  1c018407 07e00570 04600330 02500000
140004840  010c0200 0cf20250 01060200 06520230
140004850  21110600 11740400 0c640500 05540800
140004860  f0220000 36230000 48480000 21000600
140004870  00740400 00640500 00540800 f0220000
140004880  36230000 48480000 21000000 f0220000
140004890  36230000 48480000 01040100 04120000
1400048A0  01140800 14640700 14540600 14340500
1400048B0  14121070 01060200 06320230 01040100
1400048C0  04420000 090f0600 0f640900 0f340800
1400048D0  0f520b70 c62f0000 02000000 99290000
1400048E0  9e2a0000 a6300000 9e2a0000 d22a0000
1400048F0  e42a0000 a6300000 9e2a0000 01060200
140004900  06320250 09040100 04220000 c62f0000
140004910  01000000 0b2c0000 952c0000 c4300000
140004920  952c0000 01020100 02500000 010d0400
140004930  0d340a00 0d520650 010a0400 0a340600
140004940  0a320670 00000000 01000000 00000000
140004950  01000000 f8490000 00000000 00000000
140004960  384c0000 00400000 384a0000 00000000
140004970  00000000 9c4c0000 40400000 684a0000
140004980  00000000 00000000 be4e0000 70400000
140004990  484b0000 00000000 00000000 de4e0000
1400049A0  50410000 b04a0000 00000000 00000000
1400049B0  fe4e0000 b8400000 a04a0000 00000000
1400049C0  00000000 204f0000 a8400000 904a0000
1400049D0  00000000 00000000 404f0000 98400000
1400049E0  00000000 00000000 00000000 00000000
1400049F0  00000000 00000000 904b0000 00000000
140004A00  aa4b0000 00000000 c04b0000 00000000
140004A10  d64b0000 00000000 f04b0000 00000000
140004A20  064c0000 00000000 244c0000 00000000
140004A30  00000000 00000000 464c0000 00000000
140004A40  504c0000 00000000 684c0000 00000000
140004A50  7e4c0000 00000000 624f0000 00000000
140004A60  00000000 00000000 b64c0000 00000000
140004A70  ae4c0000 00000000 f64c0000 00000000
140004A80  4c4e0000 00000000 00000000 00000000
140004A90  364e0000 00000000 00000000 00000000
140004AA0  2e4d0000 00000000 00000000 00000000
140004AB0  1e4d0000 00000000 424d0000 00000000
140004AC0  0c4d0000 00000000 a44e0000 00000000
140004AD0  7e4d0000 00000000 b24e0000 00000000
140004AE0  ac4d0000 00000000 ba4d0000 00000000
140004AF0  c24d0000 00000000 d84d0000 00000000
140004B00  e64d0000 00000000 f44d0000 00000000
140004B10  fe4d0000 00000000 084e0000 00000000
140004B20  a04d0000 00000000 884e0000 00000000
140004B30  6c4e0000 00000000 5c4d0000 00000000
140004B40  00000000 00000000 ee4c0000 00000000
140004B50  e44c0000 00000000 dc4c0000 00000000
140004B60  c04c0000 00000000 004d0000 00000000
140004B70  ca4d0000 00000000 d24c0000 00000000
140004B80  5c4e0000 00000000 00000000 00000000
140004B90  80045175 65727950 6572666f 726d616e
140004BA0  6365436f 756e7465 72004102 47657443
140004BB0  75727265 6e745072 6f636573 73496400
140004BC0  45024765 74437572 72656e74 54687265
140004BD0  61644964 00001903 47657453 79737465
140004BE0  6d54696d 65417346 696c6554 696d6500
140004BF0  9903496e 69746961 6c697a65 534c6973
140004C00  74486561 6400b705 53657455 6e68616e
140004C10  646c6564 45786365 7074696f 6e46696c
140004C20  74657200 a4024765 744d6f64 756c6548
140004C30  616e646c 65570000 4b45524e 454c3332
140004C40  2e646c6c 00003e00 6d656d73 65740000
140004C50  08005f5f 435f7370 65636966 69635f68
140004C60  616e646c 65720000 1b005f5f 63757272
140004C70  656e745f 65786365 7074696f 6e001c00
140004C80  5f5f6375 7272656e 745f6578 63657074
140004C90  696f6e5f 636f6e74 65787400 56435255
140004CA0  4e54494d 45313430 2e646c6c 00001800
140004CB0  66726565 00001900 6d616c6c 6f630000
140004CC0  00005f5f 61637274 5f696f62 5f66756e
140004CD0  63002600 5f66696c 656e6f00 83006672
140004CE0  65616400 8a006677 72697465 00009300
140004CF0  70757473 00001a00 7265616c 6c6f6300
140004D00  57005f73 65746d6f 64650000 40005f73
140004D10  65685f66 696c7465 725f6578 65004200
140004D20  5f736574 5f617070 5f747970 65000900
140004D30  5f5f7365 74757365 726d6174 68657272
140004D40  00001800 5f636f6e 66696775 72655f6e
140004D50  6172726f 775f6172 67760000 33005f69
140004D60  6e697469 616c697a 655f6e61 72726f77
140004D70  5f656e76 69726f6e 6d656e74 00002800
140004D80  5f676574 5f696e69 7469616c 5f6e6172
140004D90  726f775f 656e7669 726f6e6d 656e7400
140004DA0  36005f69 6e697474 65726d00 37005f69
140004DB0  6e697474 65726d5f 65005500 65786974
140004DC0  00002300 5f657869 74005400 5f736574
140004DD0  5f666d6f 64650000 04005f5f 705f5f5f
140004DE0  61726763 00000500 5f5f705f 5f5f6172
140004DF0  67760000 16005f63 65786974 00001500
140004E00  5f635f65 78697400 3d005f72 65676973
140004E10  7465725f 74687265 61645f6c 6f63616c
140004E20  5f657865 5f617465 7869745f 63616c6c
140004E30  6261636b 00000800 5f636f6e 66696774
140004E40  68726561 646c6f63 616c6500 16005f73
140004E50  65745f6e 65775f6d 6f646500 01005f5f
140004E60  705f5f63 6f6d6d6f 64650000 34005f69
140004E70  6e697469 616c697a 655f6f6e 65786974
140004E80  5f746162 6c650000 3c005f72 65676973
140004E90  7465725f 6f6e6578 69745f66 756e6374
140004EA0  696f6e00 1e005f63 72745f61 74657869
140004EB0  74006700 7465726d 696e6174 65006170
140004EC0  692d6d73 2d77696e 2d637274 2d686561
140004ED0  702d6c31 2d312d30 2e646c6c 00006170
140004EE0  692d6d73 2d77696e 2d637274 2d737464
140004EF0  696f2d6c 312d312d 302e646c 6c006170
140004F00  692d6d73 2d77696e 2d637274 2d72756e
140004F10  74696d65 2d6c312d 312d302e 646c6c00
140004F20  6170692d 6d732d77 696e2d63 72742d6d
140004F30  6174682d 6c312d31 2d302e64 6c6c0000
140004F40  6170692d 6d732d77 696e2d63 72742d6c
140004F50  6f63616c 652d6c31 2d312d30 2e646c6c
140004F60  00003c00 6d656d63 70790000
~~~

.data
~~~
140005000  01000000 02000000 00000800 00000000
140005010  00000002 00000000 ffffffff ffffffff
140005020  ffffffff 01000000 00000000 00000000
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
140005120  00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400043F8 -> 1400041C8 "b0"  00000000 00000000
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
 * variant: B2
 * binary_sha256: 9565f96fffcdfc23d1268d6723817c2a555010a4bd174fddd704d56f2165afa9
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=292) ----

void FUN_140001000(longlong param_1,longlong param_2)

{
  byte bVar1;
  longlong lVar2;
  longlong lVar3;
  int local_88 [18];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  lVar2 = 0;
  local_88[0] = 0;
  local_88[1] = 0;
  local_88[2] = 0;
  local_88[3] = 0;
  local_88[0x10] = 0;
  local_88[4] = 0;
  local_88[5] = 0;
  local_88[6] = 0;
  local_88[7] = 0;
  local_88[8] = 0;
  local_88[9] = 0;
  local_88[10] = 0;
  local_88[0xb] = 0;
  local_88[0xc] = 0;
  local_88[0xd] = 0;
  local_88[0xe] = 0;
  local_88[0xf] = 0;
  lVar3 = lVar2;
  do {
    if (*(byte *)(lVar3 + param_1) != 0) {
      local_88[*(byte *)(lVar3 + param_1)] = local_88[*(byte *)(lVar3 + param_1)] + 1;
    }
    bVar1 = *(byte *)(lVar3 + 1 + param_1);
    if (bVar1 != 0) {
      local_88[bVar1] = local_88[bVar1] + 1;
    }
    bVar1 = *(byte *)(lVar3 + 2 + param_1);
    if (bVar1 != 0) {
      local_88[bVar1] = local_88[bVar1] + 1;
    }
    bVar1 = *(byte *)(lVar3 + 3 + param_1);
    if (bVar1 != 0) {
      local_88[bVar1] = local_88[bVar1] + 1;
    }
    lVar3 = lVar3 + 4;
  } while (lVar3 != 0x100);
  local_88[0x11] = local_88[0] * 2;
  local_40 = (local_88[0] * 2 + local_88[1]) * 2;
  local_3c = (local_40 + local_88[2]) * 2;
  local_38 = (local_3c + local_88[3]) * 2;
  local_34 = (local_38 + local_88[4]) * 2;
  local_30 = (local_34 + local_88[5]) * 2;
  local_2c = (local_30 + local_88[6]) * 2;
  local_28 = (local_2c + local_88[7]) * 2;
  local_24 = (local_28 + local_88[8]) * 2;
  local_20 = (local_24 + local_88[9]) * 2;
  local_1c = (local_20 + local_88[10]) * 2;
  local_18 = (local_1c + local_88[0xb]) * 2;
  local_14 = (local_18 + local_88[0xc]) * 2;
  local_10 = (local_14 + local_88[0xd]) * 2;
  local_c = (local_10 + local_88[0xe]) * 2;
  do {
    if (*(byte *)(lVar2 + param_1) == 0) {
      *(undefined4 *)(param_2 + lVar2 * 4) = 0;
    }
    else {
      *(int *)(param_2 + lVar2 * 4) = local_88[(ulonglong)*(byte *)(lVar2 + param_1) + 0x10];
      local_88[(ulonglong)*(byte *)(lVar2 + param_1) + 0x10] =
           local_88[(ulonglong)*(byte *)(lVar2 + param_1) + 0x10] + 1;
    }
    lVar2 = lVar2 + 1;
  } while (lVar2 != 0x100);
  return;
}

// ---- 0x140001130 FUN_140001130 (size=870) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001130(longlong param_1,int param_2,void *param_3)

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
  
  uStack_30 = 0x140001149;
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

// ---- 0x1400014A0 FUN_1400014a0 (size=508) ----

ulonglong FUN_1400014a0(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  int local_58;
  ulonglong local_50;
  
  local_58 = 0;
  uVar5 = 0;
  uVar9 = 0;
  uVar7 = 0;
  local_50 = 0;
  uVar8 = 0;
  if (param_2 != 0) {
    do {
      uVar6 = 0x1000;
      if (uVar9 < 0x1000) {
        uVar6 = uVar9;
      }
      uVar10 = param_2 - uVar9;
      if (uVar10 < 0x13) {
        if (2 < uVar10) goto LAB_140001518;
LAB_140001604:
        uVar6 = uVar7;
        if (local_58 == 0) {
          if (param_4 <= uVar7) {
            return 0;
          }
          uVar6 = uVar7 + 1;
          uVar8 = 0;
          uVar5 = uVar7;
          local_50 = uVar7;
        }
        if (param_4 <= uVar6) {
          return 0;
        }
        uVar8 = uVar8 | 0x80U >> ((byte)local_58 & 0x1f);
        *(undefined1 *)(uVar6 + param_3) = *(undefined1 *)(param_1 + uVar9);
        uVar1 = 1;
      }
      else {
        uVar10 = 0x12;
LAB_140001518:
        uVar11 = 0;
        uVar3 = 0;
        uVar12 = 1;
        if (uVar6 == 0) goto LAB_140001604;
        do {
          uVar1 = 0;
          uVar4 = uVar12;
          if (uVar10 != 0) {
            do {
              if (*(char *)(((param_1 + uVar9) - uVar12) + uVar1) !=
                  *(char *)(param_1 + uVar9 + uVar1)) break;
              uVar1 = uVar1 + 1;
            } while (uVar1 < uVar10);
            if ((uVar11 < uVar1) && (uVar1 == uVar10)) break;
          }
          if (uVar1 <= uVar11) {
            uVar4 = uVar3;
          }
          uVar12 = uVar12 + 1;
          if (uVar1 <= uVar11) {
            uVar1 = uVar11;
          }
          uVar3 = uVar4;
          uVar11 = uVar1;
        } while (uVar12 <= uVar6);
        uVar5 = local_50;
        if (uVar1 < 3) goto LAB_140001604;
        uVar6 = uVar7;
        if (local_58 == 0) {
          if (param_4 <= uVar7) {
            return 0;
          }
          uVar8 = 0;
          uVar6 = uVar7 + 1;
          local_50 = uVar7;
        }
        if (param_4 < uVar6 + 2) {
          return 0;
        }
        iVar2 = (int)uVar4 + -1;
        *(char *)(uVar6 + param_3) = (char)iVar2;
        uVar6 = uVar6 + 1;
        *(byte *)(uVar6 + param_3) = (byte)((uint)iVar2 >> 8) & 0xf | ((char)uVar1 + -3) * '\x10';
        uVar5 = local_50;
      }
      local_58 = local_58 + 1;
      uVar7 = uVar6 + 1;
      uVar9 = uVar9 + uVar1;
      if (local_58 == 8) {
        *(char *)(uVar5 + param_3) = (char)uVar8;
        local_58 = 0;
      }
    } while (uVar9 < param_2);
    if (local_58 != 0) {
      *(char *)(uVar5 + param_3) = (char)uVar8;
    }
  }
  return uVar7;
}

// ---- 0x1400016A0 FUN_1400016a0 (size=568) ----

undefined8 FUN_1400016a0(longlong param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  int iVar10;
  undefined8 uVar11;
  void *_Memory;
  undefined4 *puVar12;
  undefined8 *puVar13;
  size_t _Size;
  byte *pbVar14;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  uint uVar18;
  ulonglong uVar19;
  bool bVar20;
  byte local_518 [256];
  uint local_418 [256];
  
  if (param_2 < 0x1000001) {
    uVar17 = param_2 + 7 >> 3;
    _Memory = malloc(param_2 + 8 + uVar17);
    if (_Memory != (void *)0x0) {
      uVar17 = FUN_1400014a0(param_1,param_2,(longlong)_Memory,param_2 + 8 + uVar17);
      FUN_140001130((longlong)_Memory,(int)uVar17,local_518);
      _Size = 0x10c;
      if (uVar17 != 0) {
        _Size = uVar17 * 2 + 0x10e;
      }
      puVar12 = (undefined4 *)malloc(_Size);
      if (puVar12 != (undefined4 *)0x0) {
        *(char *)(puVar12 + 1) = (char)param_2;
        *puVar12 = 0x31484244;
        lVar16 = 2;
        *(char *)(puVar12 + 2) = (char)uVar17;
        *(char *)((longlong)puVar12 + 5) = (char)(param_2 >> 8);
        *(char *)((longlong)puVar12 + 6) = (char)(param_2 >> 0x10);
        *(char *)((longlong)puVar12 + 9) = (char)(uVar17 >> 8);
        *(char *)((longlong)puVar12 + 10) = (char)(uVar17 >> 0x10);
        *(char *)((longlong)puVar12 + 0xb) = (char)(uVar17 >> 0x18);
        *(char *)((longlong)puVar12 + 7) = (char)(param_2 >> 0x18);
        puVar13 = (undefined8 *)(puVar12 + 3);
        pbVar14 = local_518;
        do {
          uVar11 = *(undefined8 *)(pbVar14 + 8);
          uVar7 = *(undefined8 *)(pbVar14 + 0x10);
          uVar8 = *(undefined8 *)(pbVar14 + 0x18);
          *puVar13 = *(undefined8 *)pbVar14;
          puVar13[1] = uVar11;
          uVar11 = *(undefined8 *)(pbVar14 + 0x20);
          uVar9 = *(undefined8 *)(pbVar14 + 0x28);
          puVar13[2] = uVar7;
          puVar13[3] = uVar8;
          uVar7 = *(undefined8 *)(pbVar14 + 0x30);
          uVar8 = *(undefined8 *)(pbVar14 + 0x38);
          puVar13[4] = uVar11;
          puVar13[5] = uVar9;
          uVar11 = *(undefined8 *)(pbVar14 + 0x40);
          uVar9 = *(undefined8 *)(pbVar14 + 0x48);
          puVar13[6] = uVar7;
          puVar13[7] = uVar8;
          uVar7 = *(undefined8 *)(pbVar14 + 0x50);
          uVar8 = *(undefined8 *)(pbVar14 + 0x58);
          puVar13[8] = uVar11;
          puVar13[9] = uVar9;
          uVar3 = *(undefined4 *)(pbVar14 + 0x60);
          uVar4 = *(undefined4 *)(pbVar14 + 100);
          uVar5 = *(undefined4 *)(pbVar14 + 0x68);
          uVar6 = *(undefined4 *)(pbVar14 + 0x6c);
          puVar13[10] = uVar7;
          puVar13[0xb] = uVar8;
          uVar11 = *(undefined8 *)(pbVar14 + 0x70);
          uVar7 = *(undefined8 *)(pbVar14 + 0x78);
          *(undefined4 *)(puVar13 + 0xc) = uVar3;
          *(undefined4 *)((longlong)puVar13 + 100) = uVar4;
          *(undefined4 *)(puVar13 + 0xd) = uVar5;
          *(undefined4 *)((longlong)puVar13 + 0x6c) = uVar6;
          puVar13[0xe] = uVar11;
          puVar13[0xf] = uVar7;
          lVar16 = lVar16 + -1;
          puVar13 = puVar13 + 0x10;
          pbVar14 = pbVar14 + 0x80;
        } while (lVar16 != 0);
        lVar16 = 0;
        if (uVar17 != 0) {
          FUN_140001000((longlong)local_518,(longlong)local_418);
          lVar16 = 0;
          iVar10 = 0;
          uVar19 = 0;
          if (uVar17 != 0) {
            do {
              uVar18 = (uint)local_518[*(byte *)(uVar19 + (longlong)_Memory)];
              uVar2 = local_418[*(byte *)(uVar19 + (longlong)_Memory)];
              while (uVar18 = uVar18 - 1, -1 < (int)uVar18) {
                if (iVar10 == 0) {
                  *(undefined1 *)(lVar16 + 0x10c + (longlong)puVar12) = 0;
                }
                if ((uVar2 >> ((byte)uVar18 & 0x1f) & 1) != 0) {
                  pbVar14 = (byte *)(lVar16 + 0x10c + (longlong)puVar12);
                  *pbVar14 = *pbVar14 | (byte)(0x80 >> ((byte)iVar10 & 0x1f));
                }
                iVar1 = iVar10 + 1;
                lVar15 = lVar16 + 1;
                if (iVar10 != 7) {
                  lVar15 = lVar16;
                }
                bVar20 = iVar10 != 7;
                lVar16 = lVar15;
                iVar10 = 0;
                if (bVar20) {
                  iVar10 = iVar1;
                }
              }
              uVar19 = uVar19 + 1;
            } while (uVar19 < uVar17);
          }
          lVar16 = (ulonglong)(iVar10 != 0) + lVar16;
        }
        free(_Memory);
        *param_3 = puVar12;
        *param_4 = lVar16 + 0x10c;
        return 0;
      }
      free(_Memory);
    }
    uVar11 = 5;
  }
  else {
    uVar11 = 3;
  }
  return uVar11;
}

// ---- 0x1400018E0 FUN_1400018e0 (size=2571) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1400018e0(char *param_1,ulonglong param_2,undefined8 *param_3,ulonglong *param_4)

{
  byte *pbVar1;
  byte bVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  char cVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  longlong lVar10;
  void *_Memory;
  ulonglong uVar11;
  uint uVar12;
  ulonglong uVar13;
  void *_Memory_00;
  int iVar14;
  int iVar15;
  uint uVar16;
  byte bVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  ulonglong uVar21;
  bool bVar22;
  int aiStack_1fc [3];
  undefined8 uStack_1f0;
  undefined4 local_1e8;
  undefined4 uStack_1e4;
  undefined8 uStack_1e0;
  undefined4 local_1d8;
  undefined4 uStack_1d4;
  undefined8 uStack_1d0;
  undefined4 local_1c8;
  undefined4 uStack_1c4;
  undefined8 uStack_1c0;
  int local_1b8 [32];
  undefined1 auStack_138 [256];
  
  *param_3 = 0;
  *param_4 = 0;
  if (param_2 < 4) {
    return 2;
  }
  if ((((*param_1 != 'D') || (param_1[1] != 'B')) || (param_1[2] != 'H')) || (param_1[3] != '1')) {
    return 1;
  }
  if (param_2 < 0x10c) {
    return 2;
  }
  uVar8 = *(uint *)(param_1 + 4);
  if (0x1000000 < uVar8) {
    return 3;
  }
  uVar7 = *(uint *)(param_1 + 8);
  if (((ulonglong)uVar8 + 7 >> 3) + (ulonglong)uVar8 * 2 < (ulonglong)uVar7) {
    return 3;
  }
  iVar14 = 0;
  bVar17 = 0;
  aiStack_1fc[1] = 0;
  aiStack_1fc[2] = 0;
  uStack_1f0 = 0;
  uVar21 = 0;
  local_1e8 = 0;
  uStack_1e4 = 0;
  uStack_1e0 = 0;
  local_1d8 = 0;
  uStack_1d4 = 0;
  uStack_1d0 = 0;
  local_1c8 = 0;
  uStack_1c4 = 0;
  uStack_1c0 = 0;
  local_1b8[0] = 0;
  local_1b8[1] = 0;
  local_1b8[2] = 0;
  local_1b8[3] = 0;
  local_1b8[4] = 0;
  local_1b8[5] = 0;
  local_1b8[6] = 0;
  local_1b8[7] = 0;
  local_1b8[8] = 0;
  local_1b8[9] = 0;
  local_1b8[10] = 0;
  local_1b8[0xb] = 0;
  local_1b8[0xc] = 0;
  local_1b8[0xd] = 0;
  local_1b8[0xe] = 0;
  local_1b8[0xf] = 0;
  local_1b8[0x10] = 0;
  local_1b8[0x11] = 0;
  local_1b8[0x12] = 0;
  local_1b8[0x13] = 0;
  local_1b8[0x14] = 0;
  local_1b8[0x15] = 0;
  local_1b8[0x16] = 0;
  local_1b8[0x17] = 0;
  local_1b8[0x18] = 0;
  local_1b8[0x19] = 0;
  local_1b8[0x1a] = 0;
  local_1b8[0x1b] = 0;
  local_1b8[0x1c] = 0;
  local_1b8[0x1d] = 0;
  local_1b8[0x1e] = 0;
  local_1b8[0x1f] = 0;
  do {
    bVar2 = param_1[uVar21 + 0xc];
    if (0xf < bVar2) {
      return 4;
    }
    if (bVar2 != 0) {
      aiStack_1fc[(ulonglong)bVar2 + 1] = aiStack_1fc[(ulonglong)bVar2 + 1] + 1;
      iVar14 = iVar14 + 1;
      bVar17 = bVar2;
    }
    uVar12 = (int)uVar21 + 1;
    uVar21 = (ulonglong)uVar12;
  } while ((int)uVar12 < 0x100);
  if (iVar14 == 0) {
    if (uVar7 != 0) {
      return 4;
    }
    _Memory_00 = (void *)0x0;
    if (param_2 != 0x10c) {
      return 3;
    }
  }
  else {
    if (uVar7 == 0) {
      return 4;
    }
    if (iVar14 == 1) {
      if (bVar17 != 1) {
        return 4;
      }
    }
    else {
      if (DAT_140005000 < 5) {
        iVar14 = 0;
        iVar15 = 1;
      }
      else {
        auVar3._4_8_ = uStack_1e0;
        auVar3._0_4_ = uStack_1e4;
        auVar3._12_4_ = local_1d8;
        iVar15 = 0xd;
        auVar3 = vpsllvd_avx2(auVar3,_DAT_140004240);
        auVar4._4_8_ = uStack_1d0;
        auVar4._0_4_ = uStack_1d4;
        auVar4._12_4_ = local_1c8;
        auVar4 = vpsllvd_avx2(auVar4,_DAT_140004230);
        auVar5._4_8_ = uStack_1f0;
        auVar5._0_4_ = aiStack_1fc[2];
        auVar5._12_4_ = local_1e8;
        auVar5 = vpsllvd_avx2(auVar5,_DAT_140004250);
        iVar14 = auVar3._0_4_ + auVar4._0_4_ + auVar5._0_4_ +
                 auVar3._8_4_ + auVar4._8_4_ + auVar5._8_4_ +
                 auVar3._4_4_ + auVar4._4_4_ + auVar5._4_4_ +
                 auVar3._12_4_ + auVar4._12_4_ + auVar5._12_4_;
      }
      iVar19 = 0;
      iVar18 = 0;
      do {
        cVar6 = (char)iVar15;
        iVar19 = iVar19 + (aiStack_1fc[(longlong)iVar15 + 1] << (0xfU - cVar6 & 0x1f));
        lVar10 = (longlong)iVar15;
        iVar15 = iVar15 + 2;
        iVar18 = iVar18 + (aiStack_1fc[lVar10 + 2] << (0xeU - cVar6 & 0x1f));
      } while (iVar15 < 0xf);
      if (iVar15 < 0x10) {
        iVar14 = iVar14 + (aiStack_1fc[(longlong)iVar15 + 1] << (0xfU - (char)iVar15 & 0x1f));
      }
      if (0x8000 < iVar18 + iVar19 + iVar14) {
        return 4;
      }
    }
    iVar14 = 0;
    uVar21 = 1;
    iVar15 = 0;
    do {
      iVar14 = (iVar14 + aiStack_1fc[uVar21]) * 2;
      local_1b8[uVar21 + 0x10] = iVar15;
      local_1b8[uVar21] = iVar14;
      uVar13 = 0;
      do {
        if ((uint)(byte)param_1[uVar13 + 0xc] == (uint)uVar21) {
          lVar10 = (longlong)iVar15;
          iVar15 = iVar15 + 1;
          auStack_138[lVar10] = (char)uVar13;
        }
        uVar12 = (int)uVar13 + 1;
        uVar13 = (ulonglong)uVar12;
      } while ((int)uVar12 < 0x100);
      uVar12 = (uint)uVar21 + 1;
      uVar21 = (ulonglong)uVar12;
    } while ((int)uVar12 < 0x10);
    _Memory = malloc((ulonglong)uVar7);
    if (_Memory == (void *)0x0) {
      return 5;
    }
    uVar21 = 0;
    iVar14 = 0;
    uVar13 = 0;
    if (uVar7 != 0) {
      do {
        uVar12 = 0;
        iVar19 = 1;
        iVar15 = iVar14;
        while( true ) {
          if (param_2 - 0x10c <= uVar21) {
            free(_Memory);
            return 2;
          }
          lVar10 = uVar21 + 0x10c;
          uVar11 = uVar21 + 1;
          if (iVar15 != 7) {
            uVar11 = uVar21;
          }
          uVar21 = uVar11;
          iVar14 = 0;
          if (iVar15 != 7) {
            iVar14 = iVar15 + 1;
          }
          uVar12 = (byte)param_1[lVar10] >> (7U - (char)iVar15 & 0x1f) & 1 | uVar12 * 2;
          if (((0 < aiStack_1fc[(longlong)iVar19 + 1]) &&
              (iVar15 = local_1b8[iVar19], iVar15 <= (int)uVar12)) &&
             ((int)(uVar12 - iVar15) < aiStack_1fc[(longlong)iVar19 + 1])) break;
          iVar19 = iVar19 + 1;
          iVar15 = iVar14;
          if (0xf < iVar19) {
            free(_Memory);
            return 4;
                    /* WARNING: Read-only address (ram,0x000140004230) is written */
                    /* WARNING: Read-only address (ram,0x000140004240) is written */
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
          }
        }
        *(undefined1 *)(uVar13 + (longlong)_Memory) =
             auStack_138[(int)((local_1b8[(longlong)iVar19 + 0x10] - iVar15) + uVar12)];
        uVar12 = (int)uVar13 + 1;
        uVar13 = (ulonglong)uVar12;
      } while (uVar12 < uVar7);
    }
    _Memory_00 = _Memory;
    if ((iVar14 != 0) + uVar21 != param_2 - 0x10c) goto LAB_140001cde;
  }
  _Memory = (void *)0x0;
  if ((uVar8 != 0) && (_Memory = malloc((ulonglong)uVar8), _Memory == (void *)0x0)) {
    free(_Memory_00);
    return 5;
                    /* WARNING: Read-only address (ram,0x000140004230) is written */
                    /* WARNING: Read-only address (ram,0x000140004240) is written */
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
  }
  uVar21 = 0;
  uVar11 = 0;
  bVar9 = false;
  uVar13 = uVar21;
  if (uVar7 == 0) {
LAB_140002287:
    bVar22 = (uint)uVar13 == uVar7;
LAB_14000228a:
    if ((bVar22) && ((uint)uVar11 == uVar8)) {
      free(_Memory_00);
      *param_3 = _Memory;
      *param_4 = (ulonglong)uVar8;
      return 0;
    }
  }
  else {
    do {
      if (bVar9) goto LAB_1400022b8;
      iVar14 = (int)uVar21;
      uVar13 = (ulonglong)(iVar14 + 1U);
      if (iVar14 + 1U < uVar7) {
        bVar17 = *(byte *)(uVar21 + (longlong)_Memory_00);
        iVar15 = 0;
        uVar12 = (uint)uVar11;
        if ((char)bVar17 < '\0') {
          if (uVar8 <= uVar12) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar12 + 1);
          uVar13 = (ulonglong)(iVar14 + 2);
LAB_140001e16:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 1;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 0x40) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140001eb6;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140001eb6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 2;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 0x20) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140001f56;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140001f56:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 3;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 0x10) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140001ff6;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140001ff6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 4;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 8) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002096;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002096:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 5;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 4) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002136;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002136:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 6;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 2) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_1400021d6;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_1400021d6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_14000228a;
          iVar15 = 7;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 1) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar17 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar17 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar17 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002279;
              }
            }
            goto LAB_140002268;
          }
          if (uVar8 <= uVar16) goto LAB_140002268;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
        }
        else {
          if (iVar14 + 3U <= uVar7) {
            pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
            bVar2 = *(byte *)((ulonglong)(iVar14 + 2) + (longlong)_Memory_00);
            uVar13 = (ulonglong)(iVar14 + 3U);
            uVar16 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
            if ((uVar16 <= uVar12) &&
               (uVar20 = (bVar2 >> 4) + 3, iVar15 = 0, uVar20 + uVar12 <= uVar8)) {
              uVar12 = 0;
              if (uVar20 != 0) {
                do {
                  uVar12 = uVar12 + 1;
                  *(undefined1 *)(uVar11 + (longlong)_Memory) =
                       *(undefined1 *)((ulonglong)((int)uVar11 - uVar16) + (longlong)_Memory);
                  uVar11 = (ulonglong)((int)uVar11 + 1);
                } while (uVar12 < uVar20);
              }
              goto LAB_140001e16;
            }
          }
LAB_140002268:
          bVar9 = true;
          if (iVar15 == 0) goto LAB_140002273;
        }
      }
      else {
LAB_140002273:
        bVar9 = true;
      }
LAB_140002279:
      uVar21 = uVar13;
    } while ((uint)uVar13 < uVar7);
    if (!bVar9) goto LAB_140002287;
  }
LAB_1400022b8:
  free(_Memory_00);
LAB_140001cde:
  free(_Memory);
                    /* WARNING: Read-only address (ram,0x000140004230) is written */
                    /* WARNING: Read-only address (ram,0x000140004240) is written */
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004230) is written */
                    /* WARNING: Read-only address (ram,0x000140004240) is written */
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
  return 3;
}

// ---- 0x1400022F0 FUN_1400022f0 (size=657) ----

undefined8 FUN_1400022f0(int param_1,longlong param_2)

{
  char cVar1;
  int iVar2;
  FILE *pFVar3;
  char *pcVar4;
  char *_Memory;
  size_t sVar5;
  undefined8 uVar6;
  size_t sVar7;
  size_t _NewSize;
  ulonglong local_res18;
  void *local_res20;
  
  local_res18 = 0;
  local_res20 = (void *)0x0;
  if ((param_1 != 2) ||
     (((pcVar4 = *(char **)(param_2 + 8), *pcVar4 != 'c' || (pcVar4[1] != '\0')) &&
      ((*pcVar4 != 'd' || (pcVar4[1] != '\0')))))) {
    puts("ERR usage");
    return 2;
  }
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar2 = _fileno(pFVar3);
  _setmode(iVar2,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar2 = _fileno(pFVar3);
  _setmode(iVar2,0x8000);
  _NewSize = 0x1000;
  cVar1 = **(char **)(param_2 + 8);
  pcVar4 = (char *)malloc(0x1000);
  if (pcVar4 != (char *)0x0) {
    sVar7 = 0;
    do {
      _Memory = pcVar4;
      if (sVar7 == _NewSize) {
        _NewSize = _NewSize * 2;
        _Memory = (char *)realloc(pcVar4,_NewSize);
        if (_Memory == (char *)0x0) {
          free(pcVar4);
          goto LAB_140002437;
        }
      }
      pFVar3 = (FILE *)__acrt_iob_func(0);
      sVar5 = fread(_Memory + sVar7,1,_NewSize - sVar7,pFVar3);
      sVar7 = sVar7 + sVar5;
      pcVar4 = _Memory;
    } while (sVar5 != 0);
    if (_Memory != (char *)0x0) {
      if (cVar1 != 'c') {
        uVar6 = FUN_1400018e0(_Memory,sVar7,&local_res20,&local_res18);
        iVar2 = (int)uVar6;
LAB_140002466:
        free(_Memory);
        if (iVar2 == 0) {
          if (local_res18 != 0) {
            pFVar3 = (FILE *)__acrt_iob_func(1);
            fwrite(local_res20,1,local_res18,pFVar3);
          }
          free(local_res20);
          return 0;
        }
        if (iVar2 == 1) {
          puts("ERR magic");
          return 2;
        }
        if (iVar2 == 2) {
          puts("ERR trunc");
          return 2;
        }
        if (iVar2 != 3) {
          if (iVar2 == 4) {
            puts("ERR code");
            return 4;
          }
          if (iVar2 != 5) {
            puts("ERR code");
            return 4;
          }
          puts("ERR mem");
          return 3;
        }
        puts("ERR len");
        return 3;
      }
      if (sVar7 < 0x1000001) {
        uVar6 = FUN_1400016a0((longlong)_Memory,sVar7,&local_res20,(longlong *)&local_res18);
        iVar2 = (int)uVar6;
        goto LAB_140002466;
      }
      free(_Memory);
      pcVar4 = "ERR len";
      goto LAB_14000240e;
    }
  }
LAB_140002437:
  pcVar4 = "ERR mem";
LAB_14000240e:
  puts(pcVar4);
  return 3;
}

// ---- 0x1400025A0 __chkstk (size=78) ----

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

// ---- 0x1400025F0 FUN_1400025f0 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400026db) */
/* WARNING: Removing unreachable block (ram,0x0001400026cb) */
/* WARNING: Removing unreachable block (ram,0x0001400026a6) */
/* WARNING: Removing unreachable block (ram,0x00014000262a) */
/* WARNING: Removing unreachable block (ram,0x000140002608) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1400025f0(void)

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
    _DAT_140005008 = 0x8000;
    _DAT_140005010 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400050a0 = DAT_1400050a0 | 1;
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
      DAT_1400050a0 = DAT_1400050a0 | 2;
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
  DAT_140005000 = 1;
  DAT_140005004 = 2;
  uVar7 = DAT_140005018 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    DAT_140005000 = 2;
    DAT_140005004 = 6;
    uVar7 = DAT_140005018 & 0xffffffffffffffee;
  }
  DAT_140005018 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      DAT_140005000 = 3;
      uVar5 = DAT_140005004 | 8;
      uVar7 = DAT_140005018;
      if ((uVar11 & 0x20) != 0) {
        DAT_140005000 = 5;
        uVar5 = DAT_140005004 | 0x28;
        uVar7 = DAT_140005018 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140005004 = DAT_140005004 | 0x68;
          DAT_140005000 = 6;
          uVar5 = DAT_140005004;
          uVar7 = DAT_140005018 & 0xffffffffffffffd9;
        }
      }
      DAT_140005018 = uVar7;
      DAT_140005004 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005018 = DAT_140005018 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_1400050a4 = uVar8 & 0x400ff;
        DAT_140005018 = DAT_140005018 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400050a4) {
          DAT_140005018 = DAT_140005018 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005018 = DAT_140005018 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x14000288C FUN_14000288c (size=182) ----

void FUN_14000288c(void)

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
  uVar5 = FUN_140002dfc();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002df0();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002f34();
    atexit(FUN_140002f70);
    uVar7 = FUN_140002df4();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002e04();
      bVar2 = FUN_140002e48();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002df0);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002df0();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002e14();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002df0();
      uVar5 = thunk_FUN_140002df0();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002e64(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002944 FUN_140002944 (size=16) ----

undefined8 FUN_140002944(void)

{
  FUN_140002e2c();
  return 0;
}

// ---- 0x140002954 FUN_140002954 (size=25) ----

void FUN_140002954(void)

{
  ulonglong uVar1;
  
  FUN_140002ec8();
  uVar1 = FUN_140002df0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002970 FUN_140002970 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140002970(void)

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
  uVar5 = FUN_140002b3c(1);
  if ((char)uVar5 == '\0') {
    FUN_140002e64(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a8 != 1) {
      if (DAT_1400050a8 == 0) {
        DAT_1400050a8 = 1;
        iVar4 = _initterm_e(&DAT_1400041e8,&DAT_140004200);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041d0,&DAT_1400041e0);
        DAT_1400050a8 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002e54();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002c04((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002e5c();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002c04((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_1400022f0(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = FUN_140002e74();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002adc;
    }
  }
  FUN_140002e64(7);
LAB_140002adc:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002AEC entry (size=18) ----

void entry(void)

{
  FUN_140002d40();
  FUN_140002970();
  return;
}

// ---- 0x140002B00 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140002b2e:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400050b0 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400050b0;
        pvVar1 = DAT_1400050b0;
      }
      DAT_1400050b0 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140002b2e;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002B3C FUN_140002b3c (size=58) ----

longlong FUN_140002b3c(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400050b8 = 1;
  }
  FUN_1400025f0();
  cVar1 = FUN_140002e14();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002e14();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002e14();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002B78 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400050b9 == '\0') {
    if (1 < param_1) {
      FUN_140002e64(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400050c0 = 0xffffffffffffffff;
      uRam00000001400050c8 = 0xffffffffffffffff;
      _DAT_1400050d0 = 0xffffffffffffffff;
      _DAT_1400050d8 = 0xffffffffffffffff;
      uRam00000001400050e0 = 0xffffffffffffffff;
      _DAT_1400050e8 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400050c0);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400050d8), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400050b9 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002C04 FUN_140002c04 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002c91) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002c04(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002c7a;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002c7a:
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

// ---- 0x140002C9C __scrt_release_startup_lock (size=36) ----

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
    DAT_1400050b0 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002CC0 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b8 == '\0') || (param_2 == '\0')) {
    FUN_140002e14();
    FUN_140002e14();
  }
  return 1;
}

// ---- 0x140002CEC _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400050c0 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400050c0);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002D28 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002D40 FUN_140002d40 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002d40(void)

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

// ---- 0x140002DF0 FUN_140002df0 (size=3) ----

undefined8 FUN_140002df0(void)

{
  return 0;
}

// ---- 0x140002DF4 FUN_140002df4 (size=6) ----

undefined8 FUN_140002df4(void)

{
  return 1;
}

// ---- 0x140002DFC FUN_140002dfc (size=6) ----

undefined8 FUN_140002dfc(void)

{
  return 0x4000;
}

// ---- 0x140002E04 FUN_140002e04 (size=14) ----

void FUN_140002e04(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002e0b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x140002E14 FUN_140002e14 (size=3) ----

undefined1 FUN_140002e14(void)

{
  return 1;
}

// ---- 0x140002E18 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002E1C FUN_140002e1c (size=8) ----

undefined * FUN_140002e1c(void)

{
  return &DAT_140005100;
}

// ---- 0x140002E24 FUN_140002e24 (size=8) ----

undefined * FUN_140002e24(void)

{
  return &DAT_140005108;
}

// ---- 0x140002E2C FUN_140002e2c (size=27) ----

void FUN_140002e2c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002e1c();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002e24();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002E48 FUN_140002e48 (size=12) ----

bool FUN_140002e48(void)

{
  return DAT_140005024 == 0;
}

// ---- 0x140002E54 FUN_140002e54 (size=8) ----

undefined * FUN_140002e54(void)

{
  return &DAT_140005120;
}

// ---- 0x140002E5C FUN_140002e5c (size=8) ----

undefined * FUN_140002e5c(void)

{
  return &DAT_140005118;
}

// ---- 0x140002E64 FUN_140002e64 (size=5) ----

void FUN_140002e64(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002E74 FUN_140002e74 (size=82) ----

bool FUN_140002e74(void)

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

// ---- 0x140002EC8 FUN_140002ec8 (size=14) ----

void FUN_140002ec8(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002ecf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002ed8);
  return;
}

// ---- 0x140002ED8 FUN_140002ed8 (size=90) ----

undefined8 FUN_140002ed8(undefined8 *param_1)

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

// ---- 0x140002F34 FUN_140002f34 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002f34(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004758; puVar1 < &DAT_140004758; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002F70 FUN_140002f70 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002f70(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004768; puVar1 < &DAT_140004768; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002FAC __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140003080 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003080. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400030A6 FUN_1400030a6 (size=29) ----

void FUN_1400030a6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400030C4 FUN_1400030c4 (size=23) ----

bool FUN_1400030c4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
