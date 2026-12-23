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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=292) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2)
{
  __int64 v2; // r8
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 result; // rax
  __int64 v9; // rcx
  __int128 v10; // [rsp+0h] [rbp-80h]
  __int128 v11; // [rsp+10h] [rbp-70h]
  __int128 v12; // [rsp+20h] [rbp-60h]
  __int128 v13; // [rsp+30h] [rbp-50h]
  _DWORD v14[2]; // [rsp+40h] [rbp-40h]
  int v15; // [rsp+48h] [rbp-38h]
  int v16; // [rsp+4Ch] [rbp-34h]
  int v17; // [rsp+50h] [rbp-30h]
  int v18; // [rsp+54h] [rbp-2Ch]
  int v19; // [rsp+58h] [rbp-28h]
  int v20; // [rsp+5Ch] [rbp-24h]
  int v21; // [rsp+60h] [rbp-20h]
  int v22; // [rsp+64h] [rbp-1Ch]
  int v23; // [rsp+68h] [rbp-18h]
  int v24; // [rsp+6Ch] [rbp-14h]
  int v25; // [rsp+70h] [rbp-10h]
  int v26; // [rsp+74h] [rbp-Ch]
  int v27; // [rsp+78h] [rbp-8h]
  int v28; // [rsp+7Ch] [rbp-4h]

  v10 = 0;
  v14[0] = 0;
  v2 = 0;
  v11 = 0;
  v12 = 0;
  v13 = 0;
  do
  {
    v4 = *(unsigned __int8 *)(v2 + a1);
    if ( (_BYTE)v4 != 0 )
      ++*((_DWORD *)&v10 + v4);
    v5 = *(unsigned __int8 *)(v2 + a1 + 1);
    if ( (_BYTE)v5 != 0 )
      ++*((_DWORD *)&v10 + v5);
    v6 = *(unsigned __int8 *)(v2 + a1 + 2);
    if ( (_BYTE)v6 != 0 )
      ++*((_DWORD *)&v10 + v6);
    v7 = *(unsigned __int8 *)(v2 + a1 + 3);
    if ( (_BYTE)v7 != 0 )
      ++*((_DWORD *)&v10 + v7);
    v2 += 4;
  }
  while ( v2 != 256 );
  result = 0;
  v14[1] = 2 * v10;
  v15 = 2 * (DWORD1(v10) + 2 * v10);
  v16 = 2 * (DWORD2(v10) + v15);
  v17 = 2 * (HIDWORD(v10) + v16);
  v18 = 2 * (v11 + v17);
  v19 = 2 * (DWORD1(v11) + v18);
  v20 = 2 * (DWORD2(v11) + v19);
  v21 = 2 * (HIDWORD(v11) + v20);
  v22 = 2 * (v12 + v21);
  v23 = 2 * (DWORD1(v12) + v22);
  v24 = 2 * (DWORD2(v12) + v23);
  v25 = 2 * (HIDWORD(v12) + v24);
  v26 = 2 * (v13 + v25);
  v27 = 2 * (DWORD1(v13) + v26);
  v28 = 2 * (DWORD2(v13) + v27);
  do
  {
    v9 = *(unsigned __int8 *)(result + a1);
    if ( (_BYTE)v9 != 0 )
    {
      *(_DWORD *)(a2 + 4 * result) = v14[v9];
      ++v14[*(unsigned __int8 *)(result + a1)];
    }
    else
    {
      *(_DWORD *)(a2 + 4 * result) = 0;
    }
    ++result;
  }
  while ( result != 256 );
  return result;
}

// ---- 0x140001130 sub_140001130 (size=870) ----
__int64 __fastcall sub_140001130(__int64 a1, int a2, void *a3)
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

// ---- 0x1400014A0 sub_1400014A0 (size=508) ----
unsigned __int64 __fastcall sub_1400014A0(__int64 a1, unsigned __int64 a2, __int64 a3, unsigned __int64 a4)
{
  int v4; // r12d
  __int64 v5; // r11
  unsigned __int64 v6; // r8
  unsigned __int64 v7; // rdx
  unsigned __int64 v8; // rdi
  unsigned __int64 v9; // rbx
  int v10; // ebp
  __int64 v11; // r10
  unsigned __int64 v12; // r13
  unsigned __int64 v13; // r8
  unsigned __int64 v14; // r10
  unsigned __int64 v15; // rcx
  unsigned __int64 v16; // r11
  unsigned __int64 v17; // rax
  unsigned __int64 v18; // r14
  unsigned __int64 v19; // r15
  unsigned __int64 v20; // rsi
  __int16 v21; // cx
  int v23; // [rsp+0h] [rbp-58h]
  unsigned __int64 v24; // [rsp+8h] [rbp-50h]
  unsigned __int64 v28; // [rsp+78h] [rbp+20h]

  v28 = a4;
  v4 = 0;
  v5 = a3;
  v6 = a2;
  v23 = 0;
  v7 = 0;
  v8 = 0;
  v9 = 0;
  v24 = 0;
  v10 = 0;
  v11 = a1;
  if ( v6 == 0 )
    return v9;
  do
  {
    v12 = 4096;
    if ( v8 < 0x1000 )
      v12 = v8;
    v13 = v6 - v8;
    if ( v13 <= 0x12 )
    {
      if ( v13 < 3 )
        goto LABEL_27;
    }
    else
    {
      v13 = 18;
    }
    v14 = 0;
    v15 = 0;
    v16 = 1;
    if ( v12 != 0 )
    {
      do
      {
        v17 = 0;
        v18 = v14;
        v19 = v15;
        v20 = v14;
        do
        {
          if ( *(_BYTE *)(a1 + v8 - v16 + v17) != *(_BYTE *)(a1 + v8 + v17) )
            break;
          ++v17;
        }
        while ( v17 < v13 );
        if ( v17 > v14 )
        {
          v14 = v17;
          LOWORD(v15) = v16;
          if ( v17 == v13 )
            break;
        }
        v15 = v16;
        v14 = v17;
        if ( v17 <= v18 )
          v15 = v19;
        ++v16;
        if ( v17 <= v20 )
          v14 = v20;
      }
      while ( v16 <= v12 );
      v4 = v23;
      a4 = v28;
      if ( v14 >= 3 )
      {
        if ( v23 != 0 )
        {
          v7 = v24;
        }
        else
        {
          if ( v9 >= v28 )
            return 0;
          v7 = v9;
          v24 = v9++;
          v10 = 0;
        }
        if ( v9 + 2 > v28 )
          return 0;
        v5 = a3;
        v21 = v15 - 1;
        *(_BYTE *)(v9 + a3) = v21;
        *(_BYTE *)(++v9 + a3) = (16 * (v14 - 3)) | HIBYTE(v21) & 0xF;
        goto LABEL_32;
      }
      v7 = v24;
    }
    v11 = a1;
    v5 = a3;
LABEL_27:
    if ( v4 == 0 )
    {
      if ( v9 >= a4 )
        return 0;
      v7 = v9;
      v24 = v9++;
      v10 = 0;
    }
    if ( v9 >= a4 )
      return 0;
    v10 |= 0x80u >> v4;
    *(_BYTE *)(v9 + v5) = *(_BYTE *)(v11 + v8);
    v14 = 1;
LABEL_32:
    ++v4;
    ++v9;
    v8 += v14;
    v23 = v4;
    if ( v4 == 8 )
    {
      v4 = 0;
      *(_BYTE *)(v7 + v5) = v10;
      v23 = 0;
    }
    v6 = a2;
    v11 = a1;
  }
  while ( v8 < a2 );
  if ( v4 != 0 )
    *(_BYTE *)(v7 + v5) = v10;
  return v9;
}

// ---- 0x1400016A0 sub_1400016A0 (size=568) ----
__int64 __fastcall sub_1400016A0(__int64 a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  unsigned __int64 v9; // rdi
  unsigned __int8 *v10; // rax
  unsigned __int8 *v11; // rbp
  unsigned __int64 v12; // rdi
  size_t v13; // rcx
  _BYTE *v14; // rax
  _BYTE *v15; // rsi
  __int128 *v16; // rcx
  __int64 v17; // rdx
  char *v18; // rax
  __int128 v19; // xmm0
  __int128 v20; // xmm1
  __int128 v21; // xmm0
  __int128 v22; // xmm1
  __int128 v23; // xmm0
  __int128 v24; // xmm1
  __int128 v25; // xmm0
  __int128 v26; // xmm1
  __int64 v27; // rbx
  __int64 v28; // r8
  int v29; // eax
  unsigned __int64 i; // r11
  int v31; // r9d
  unsigned int j; // r10d
  __int64 v33; // rcx
  int v34; // edx
  int v35; // ecx
  _BYTE v36[256]; // [rsp+20h] [rbp-518h] BYREF
  _DWORD v37[262]; // [rsp+120h] [rbp-418h] BYREF

  if ( a2 > 0x1000000 )
    return 3;
  v9 = (a2 + 7) >> 3;
  v10 = (unsigned __int8 *)malloc(v9 + a2 + 8);
  v11 = v10;
  if ( v10 == nullptr )
    return 5;
  v12 = sub_1400014A0(a1, a2, (__int64)v10, v9 + a2 + 8);
  sub_140001130((__int64)v11, v12, v36);
  v13 = 268;
  if ( v12 != 0 )
    v13 = 2 * v12 + 270;
  v14 = malloc(v13);
  v15 = v14;
  if ( v14 == nullptr )
  {
    free(v11);
    return 5;
  }
  v14[4] = a2;
  v16 = (__int128 *)v36;
  *(_DWORD *)v14 = 826819140;
  v17 = 2;
  v14[8] = v12;
  v14[5] = BYTE1(a2);
  v14[6] = BYTE2(a2);
  v14[9] = BYTE1(v12);
  v14[10] = BYTE2(v12);
  v14[11] = BYTE3(v12);
  v18 = v14 + 12;
  v15[7] = BYTE3(a2);
  do
  {
    v18 += 128;
    v19 = *v16;
    v20 = v16[1];
    v16 += 8;
    *((_OWORD *)v18 - 8) = v19;
    v21 = *(v16 - 6);
    *((_OWORD *)v18 - 7) = v20;
    v22 = *(v16 - 5);
    *((_OWORD *)v18 - 6) = v21;
    v23 = *(v16 - 4);
    *((_OWORD *)v18 - 5) = v22;
    v24 = *(v16 - 3);
    *((_OWORD *)v18 - 4) = v23;
    v25 = *(v16 - 2);
    *((_OWORD *)v18 - 3) = v24;
    v26 = *(v16 - 1);
    *((_OWORD *)v18 - 2) = v25;
    *((_OWORD *)v18 - 1) = v26;
    --v17;
  }
  while ( v17 != 0 );
  v27 = 0;
  if ( v12 != 0 )
  {
    sub_140001000((__int64)v36, (__int64)v37);
    v28 = 0;
    v29 = 0;
    for ( i = 0; i < v12; ++i )
    {
      v31 = (unsigned __int8)v36[v11[i]] - 1;
      for ( j = v37[v11[i]]; v31 >= 0; --v31 )
      {
        if ( v29 == 0 )
          v15[v28 + 268] = 0;
        if ( ((j >> v31) & 1) != 0 )
          v15[v28 + 268] |= 0x80u >> v29;
        v33 = v28 + 1;
        v34 = v29 + 1;
        if ( v29 != 7 )
          v33 = v28;
        v28 = v33;
        v35 = v29;
        v29 = 0;
        if ( v35 != 7 )
          v29 = v34;
      }
    }
    LOBYTE(v27) = v29 != 0;
    v27 += v28;
  }
  free(v11);
  *a3 = v15;
  *a4 = v27 + 268;
  return 0;
}

// ---- 0x1400018E0 sub_1400018E0 (size=2571) ----
__int64 __fastcall sub_1400018E0(__int64 a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  __int64 v6; // r15
  size_t v7; // r10
  unsigned int v8; // esi
  int v9; // r8d
  int v10; // r9d
  __int64 v11; // rdx
  __int64 v12; // rcx
  unsigned __int8 *v13; // rdi
  int v14; // r8d
  __m128i v15; // xmm2
  __m128i v16; // xmm2
  int v17; // edi
  int v18; // r9d
  int v19; // r10d
  char v20; // cl
  int v21; // eax
  int v22; // r10d
  int v23; // r11d
  int v24; // r8d
  __int64 v25; // rdx
  __int64 v26; // rax
  unsigned __int64 v27; // r12
  __int64 v28; // rdx
  unsigned __int64 v29; // rcx
  int v30; // r14d
  __int64 v31; // r13
  int v32; // r9d
  int v33; // r10d
  unsigned int v34; // edx
  int v35; // eax
  unsigned __int64 v36; // r11
  int v37; // r8d
  int v38; // r8d
  int v39; // ecx
  int v40; // eax
  void *v42; // rcx
  _BYTE *v43; // rbx
  __int64 v44; // r9
  __int64 v45; // rax
  int v46; // r13d
  __int64 v47; // rcx
  char v48; // r12
  int v49; // r14d
  int v50; // r8d
  __int64 v51; // rcx
  unsigned int v52; // r11d
  unsigned int v53; // r10d
  unsigned int v54; // r8d
  bool v55; // zf
  int v56; // r8d
  __int64 v57; // rcx
  unsigned int v58; // r11d
  unsigned int v59; // r10d
  unsigned int v60; // r8d
  int v61; // r8d
  __int64 v62; // rcx
  unsigned int v63; // r11d
  unsigned int v64; // r10d
  unsigned int v65; // r8d
  int v66; // r8d
  __int64 v67; // rcx
  unsigned int v68; // r11d
  unsigned int v69; // r10d
  unsigned int v70; // r8d
  int v71; // r8d
  __int64 v72; // rcx
  unsigned int v73; // r11d
  unsigned int v74; // r10d
  unsigned int v75; // r8d
  int v76; // r8d
  __int64 v77; // rcx
  unsigned int v78; // r11d
  unsigned int v79; // r10d
  unsigned int v80; // r8d
  int v81; // r8d
  __int64 v82; // rcx
  unsigned int v83; // r11d
  unsigned int v84; // r10d
  unsigned int v85; // r8d
  int v86; // r8d
  __int64 v87; // rcx
  unsigned int v88; // r11d
  unsigned int v89; // r10d
  unsigned int v90; // r8d
  _BYTE v91[4]; // [rsp+24h] [rbp-E4h]
  _DWORD v92[16]; // [rsp+28h] [rbp-E0h] BYREF
  _QWORD v93[8]; // [rsp+68h] [rbp-A0h] BYREF
  _QWORD v94[38]; // [rsp+A8h] [rbp-60h] BYREF

  *a3 = 0;
  *a4 = 0;
  if ( a2 >= 4 )
  {
    if ( *(_BYTE *)a1 != 68 || *(_BYTE *)(a1 + 1) != 66 || *(_BYTE *)(a1 + 2) != 72 || *(_BYTE *)(a1 + 3) != 49 )
      return 1;
    if ( a2 >= 0x10C )
    {
      v6 = *(unsigned __int8 *)(a1 + 4)
         | ((*(unsigned __int8 *)(a1 + 5) | ((*(unsigned __int8 *)(a1 + 6) | (*(unsigned __int8 *)(a1 + 7) << 8)) << 8)) << 8);
      if ( (unsigned int)v6 <= 0x1000000 )
      {
        v7 = (unsigned int)v6;
        v8 = *(unsigned __int8 *)(a1 + 8)
           | ((*(unsigned __int8 *)(a1 + 9) | (*(unsigned __int16 *)(a1 + 10) << 8)) << 8);
        if ( v8 <= ((unsigned __int64)(v6 + 7) >> 3) + 2 * v6 )
        {
          v9 = 0;
          v10 = 0;
          memset(v92, 0, sizeof(v92));
          v11 = 0;
          memset(v93, 0, sizeof(v93));
          memset(v94, 0, 64);
          do
          {
            v12 = *(unsigned __int8 *)(v11 + a1 + 12);
            if ( (unsigned int)v12 > 0xF )
              return 4;
            if ( *(_BYTE *)(v11 + a1 + 12) != 0 )
            {
              ++v92[v12];
              v10 = v12;
              ++v9;
            }
            v11 = (unsigned int)(v11 + 1);
          }
          while ( (int)v11 < 256 );
          if ( v9 == 0 )
          {
            if ( v8 == 0 )
            {
              v13 = nullptr;
              if ( a2 == 268 )
                goto LABEL_59;
              return 3;
            }
            return 4;
          }
          if ( v8 == 0 )
            return 4;
          if ( v9 == 1 )
          {
            if ( v10 != 1 )
              return 4;
          }
          else
          {
            if ( _isa_available < 5 )
            {
              v17 = 0;
              v14 = 1;
            }
            else
            {
              v14 = 13;
              v15 = _mm_add_epi32(
                      _mm_add_epi32(
                        _mm_sllv_epi32(*(__m128i *)&v92[5], (__m128i)xmmword_140004240),
                        _mm_sllv_epi32(*(__m128i *)&v92[9], (__m128i)xmmword_140004230)),
                      _mm_sllv_epi32(*(__m128i *)&v92[1], (__m128i)xmmword_140004250));
              v16 = _mm_add_epi32(v15, _mm_srli_si128(v15, 8));
              v17 = _mm_cvtsi128_si32(_mm_add_epi32(v16, _mm_srli_si128(v16, 4)));
            }
            v18 = 0;
            v19 = 0;
            do
            {
              v18 += v92[v14] << (15 - v14);
              v20 = 14 - v14;
              v21 = v92[v14 + 1];
              v14 += 2;
              v19 += v21 << v20;
            }
            while ( v14 <= 14 );
            if ( v14 <= 15 )
              v17 += v92[v14] << (15 - v14);
            if ( v17 + v19 + v18 > 0x8000 )
              return 4;
          }
          v22 = 0;
          v23 = 1;
          v24 = 0;
          do
          {
            v22 = 2 * (*(_DWORD *)&v91[4 * v23] + v22);
            *((_DWORD *)v94 + (unsigned int)v23) = v24;
            *((_DWORD *)v93 + (unsigned int)v23) = v22;
            v25 = 0;
            do
            {
              if ( *(unsigned __int8 *)(v25 + a1 + 12) == v23 )
              {
                v26 = v24++;
                *((_BYTE *)&v94[8] + v26) = v25;
              }
              v25 = (unsigned int)(v25 + 1);
            }
            while ( (int)v25 < 256 );
            ++v23;
          }
          while ( v23 <= 15 );
          v27 = a2 - 268;
          v13 = (unsigned __int8 *)malloc(v8);
          if ( v13 == nullptr )
            return 5;
          v28 = a1 + 268;
          v29 = 0;
          v30 = 0;
          v31 = 0;
          while ( 2 )
          {
            v32 = 0;
            v33 = 1;
            while ( 1 )
            {
              if ( v29 >= v27 )
              {
                free(v13);
                return 2;
              }
              v34 = *(unsigned __int8 *)(v29 + v28);
              v35 = v30 + 1;
              v36 = v29 + 1;
              v37 = v30;
              if ( v30 != 7 )
                v36 = v29;
              v30 = 0;
              if ( v37 != 7 )
                v30 = v35;
              v32 = (2 * v32) | (v34 >> (7 - v37)) & 1;
              v38 = v92[v33];
              if ( v38 > 0 )
              {
                v39 = *((_DWORD *)v93 + v33);
                if ( v32 >= v39 && v32 - v39 < v38 )
                  break;
              }
              if ( ++v33 > 15 )
              {
                free(v13);
                return 4;
              }
              v28 = a1 + 268;
              v29 = v36;
            }
            v40 = *((_DWORD *)v94 + v33) - v39;
            v29 = v36;
            v13[v31] = *((_BYTE *)&v94[8] + v32 + v40);
            v31 = (unsigned int)(v31 + 1);
            if ( (unsigned int)v31 < v8 )
            {
              v28 = a1 + 268;
              continue;
            }
            break;
          }
          if ( v36 + (v30 != 0) != v27 )
          {
            v42 = v13;
            goto LABEL_56;
          }
          v7 = (unsigned int)v6;
LABEL_59:
          v43 = nullptr;
          if ( (_DWORD)v6 != 0 )
          {
            v43 = malloc(v7);
            if ( v43 == nullptr )
            {
              free(v13);
              return 5;
            }
          }
          LODWORD(v44) = 0;
          v45 = 0;
          v46 = 0;
          if ( v8 != 0 )
          {
            while ( 2 )
            {
              if ( v46 != 0 )
                goto LABEL_146;
              v47 = (unsigned int)v44;
              v44 = (unsigned int)(v44 + 1);
              if ( (unsigned int)v44 >= v8 )
                goto LABEL_139;
              v48 = v13[v47];
              v49 = 0;
              if ( v48 >= 0 )
              {
                if ( (int)v44 + 2 > v8 )
                  goto LABEL_138;
                v50 = v13[v44];
                v51 = (unsigned int)(v44 + 1);
                LODWORD(v44) = v44 + 2;
                v52 = (v50 | ((v13[v51] & 0xF) << 8)) + 1;
                if ( v52 > (unsigned int)v45 )
                  goto LABEL_138;
                v53 = (v13[v51] >> 4) + 3;
                if ( v53 + (unsigned int)v45 > (unsigned int)v6 )
                  goto LABEL_138;
                v54 = 0;
                if ( v13[v51] >> 4 != -3 )
                {
                  do
                  {
                    ++v54;
                    v43[v45] = v43[(unsigned int)v45 - v52];
                    v45 = (unsigned int)(v45 + 1);
                  }
                  while ( v54 < v53 );
                }
LABEL_74:
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 1;
                if ( (v48 & 0x40) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v56 = v13[(unsigned int)v44];
                  v57 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v58 = (v56 | ((v13[v57] & 0xF) << 8)) + 1;
                  if ( v58 > (unsigned int)v45 )
                    goto LABEL_138;
                  v59 = (v13[v57] >> 4) + 3;
                  if ( v59 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v60 = 0;
                  if ( v13[v57] >> 4 != -3 )
                  {
                    do
                    {
                      ++v60;
                      v43[v45] = v43[(unsigned int)v45 - v58];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v60 < v59 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 2;
                if ( (v48 & 0x20) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v61 = v13[(unsigned int)v44];
                  v62 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v63 = (v61 | ((v13[v62] & 0xF) << 8)) + 1;
                  if ( v63 > (unsigned int)v45 )
                    goto LABEL_138;
                  v64 = (v13[v62] >> 4) + 3;
                  if ( v64 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v65 = 0;
                  if ( v13[v62] >> 4 != -3 )
                  {
                    do
                    {
                      ++v65;
                      v43[v45] = v43[(unsigned int)v45 - v63];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v65 < v64 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 3;
                if ( (v48 & 0x10) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v66 = v13[(unsigned int)v44];
                  v67 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v68 = (v66 | ((v13[v67] & 0xF) << 8)) + 1;
                  if ( v68 > (unsigned int)v45 )
                    goto LABEL_138;
                  v69 = (v13[v67] >> 4) + 3;
                  if ( v69 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v70 = 0;
                  if ( v13[v67] >> 4 != -3 )
                  {
                    do
                    {
                      ++v70;
                      v43[v45] = v43[(unsigned int)v45 - v68];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v70 < v69 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 4;
                if ( (v48 & 8) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v71 = v13[(unsigned int)v44];
                  v72 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v73 = (v71 | ((v13[v72] & 0xF) << 8)) + 1;
                  if ( v73 > (unsigned int)v45 )
                    goto LABEL_138;
                  v74 = (v13[v72] >> 4) + 3;
                  if ( v74 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v75 = 0;
                  if ( v13[v72] >> 4 != -3 )
                  {
                    do
                    {
                      ++v75;
                      v43[v45] = v43[(unsigned int)v45 - v73];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v75 < v74 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 5;
                if ( (v48 & 4) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v76 = v13[(unsigned int)v44];
                  v77 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v78 = (v76 | ((v13[v77] & 0xF) << 8)) + 1;
                  if ( v78 > (unsigned int)v45 )
                    goto LABEL_138;
                  v79 = (v13[v77] >> 4) + 3;
                  if ( v79 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v80 = 0;
                  if ( v13[v77] >> 4 != -3 )
                  {
                    do
                    {
                      ++v80;
                      v43[v45] = v43[(unsigned int)v45 - v78];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v80 < v79 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 6;
                if ( (v48 & 2) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v81 = v13[(unsigned int)v44];
                  v82 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v83 = (v81 | ((v13[v82] & 0xF) << 8)) + 1;
                  if ( v83 > (unsigned int)v45 )
                    goto LABEL_138;
                  v84 = (v13[v82] >> 4) + 3;
                  if ( v84 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v85 = 0;
                  if ( v13[v82] >> 4 != -3 )
                  {
                    do
                    {
                      ++v85;
                      v43[v45] = v43[(unsigned int)v45 - v83];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v85 < v84 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 7;
                if ( (v48 & 1) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v86 = v13[(unsigned int)v44];
                  v87 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v88 = (v86 | ((v13[v87] & 0xF) << 8)) + 1;
                  if ( v88 > (unsigned int)v45 )
                    goto LABEL_138;
                  v89 = (v13[v87] >> 4) + 3;
                  if ( v89 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v90 = 0;
                  if ( v13[v87] >> 4 != -3 )
                  {
                    do
                    {
                      ++v90;
                      v43[v45] = v43[(unsigned int)v45 - v88];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v90 < v89 );
                  }
                }
              }
              else
              {
                if ( (unsigned int)v45 < (unsigned int)v6 )
                {
                  v43[v45] = v13[v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                  goto LABEL_74;
                }
LABEL_138:
                v46 = 1;
                if ( v49 == 0 )
LABEL_139:
                  v46 = 1;
              }
              if ( (unsigned int)v44 >= v8 )
              {
                if ( v46 != 0 )
                  goto LABEL_146;
                break;
              }
              continue;
            }
          }
          v55 = (_DWORD)v44 == v8;
LABEL_143:
          if ( v55 && (_DWORD)v45 == (_DWORD)v6 )
          {
            free(v13);
            *a3 = v43;
            *a4 = (unsigned int)v6;
            return 0;
          }
LABEL_146:
          free(v13);
          v42 = v43;
LABEL_56:
          free(v42);
        }
      }
      return 3;
    }
  }
  return 2;
}

// ---- 0x1400022F0 main (size=657) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rax
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  size_t v9; // rdi
  char v10; // bp
  char *v11; // rsi
  unsigned __int64 v12; // rbx
  char *v13; // rax
  FILE *v14; // rax
  size_t v15; // rax
  const char *v16; // rcx
  int v18; // eax
  int v19; // ebx
  int v20; // ebx
  int v21; // ebx
  int v22; // ebx
  FILE *v23; // rax
  size_t ElementCount; // [rsp+50h] [rbp+18h] BYREF
  void *Buffer; // [rsp+58h] [rbp+20h] BYREF

  ElementCount = 0;
  Buffer = nullptr;
  if ( argc == 2 && (*(_WORD *)(v4 = argv[1]) == 99 || *v4 == 100 && v4[1] == 0) )
  {
    v5 = _acrt_iob_func(0);
    v6 = fileno(v5);
    setmode(v6, 0x8000);
    v7 = _acrt_iob_func(1u);
    v8 = fileno(v7);
    setmode(v8, 0x8000);
    v9 = 4096;
    v10 = *argv[1];
    v11 = (char *)malloc(0x1000u);
    if ( v11 != nullptr )
    {
      v12 = 0;
      do
      {
        if ( v12 == v9 )
        {
          v9 *= 2LL;
          v13 = (char *)realloc(v11, v9);
          if ( v13 == nullptr )
          {
            free(v11);
            goto LABEL_16;
          }
          v11 = v13;
        }
        v14 = _acrt_iob_func(0);
        v15 = fread(&v11[v12], 1u, v9 - v12, v14);
        v12 += v15;
      }
      while ( v15 != 0 );
      if ( v10 == 99 )
      {
        if ( v12 > 0x1000000 )
        {
          free(v11);
          v16 = "ERR len";
          goto LABEL_14;
        }
        v18 = sub_1400016A0((__int64)v11, v12, &Buffer, &ElementCount);
      }
      else
      {
        v18 = sub_1400018E0((__int64)v11, v12, &Buffer, &ElementCount);
      }
      v19 = v18;
      free(v11);
      if ( v19 != 0 )
      {
        v20 = v19 - 1;
        if ( v20 != 0 )
        {
          v21 = v20 - 1;
          if ( v21 != 0 )
          {
            v22 = v21 - 1;
            if ( v22 != 0 )
            {
              if ( v22 == 2 )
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
          else
          {
            puts("ERR trunc");
            return 2;
          }
        }
        else
        {
          puts("ERR magic");
          return 2;
        }
      }
      else
      {
        if ( ElementCount != 0 )
        {
          v23 = _acrt_iob_func(1u);
          fwrite(Buffer, 1u, ElementCount, v23);
        }
        free(Buffer);
        return 0;
      }
    }
    else
    {
LABEL_16:
      v16 = "ERR mem";
LABEL_14:
      puts(v16);
      return 3;
    }
  }
  else
  {
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140002E18 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002E68 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140003080 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400030A0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
