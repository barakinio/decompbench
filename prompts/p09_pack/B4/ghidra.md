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
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p09_pack / B4

## File
- binary: `p09_pack.exe`
- sha256: `b069073aa444822e93b913a7e3a4302953bdda84cf2a732d18bcb271bfc0390e`
- size: 15872 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2920 (VA 0x140002920)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x22CC | 0x2400 | 6.161 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0xF3C | 0x1000 | 4.085 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x110 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x1B0 | 0x200 | 3.312 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x30 | 0x200 | 0.686 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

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
- Security cookie (/GS): present (VA 0x140005000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140004228, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

131 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004000 | .rdata | ascii | `\`K` |
| 0x140004008 | .rdata | ascii | `zK` |
| 0x140004048 | .rdata | ascii | `.L` |
| 0x140004050 | .rdata | ascii | `DL` |
| 0x140004058 | .rdata | ascii | `bL` |
| 0x140004060 | .rdata | ascii | `2O` |
| 0x140004078 | .rdata | ascii | `~L` |
| 0x1400040D0 | .rdata | ascii | `tN` |
| 0x1400040D8 | .rdata | ascii | `NM` |
| 0x1400040E0 | .rdata | ascii | `\|M` |
| 0x140004128 | .rdata | ascii | `pM` |
| 0x140004130 | .rdata | ascii | `XN` |
| 0x140004138 | .rdata | ascii | `<N` |
| 0x140004140 | .rdata | ascii | `,M` |
| 0x140004188 | .rdata | ascii | `,N` |
| 0x140004198 | .rdata | ascii | `p,` |
| 0x1400041A0 | .rdata | ascii | `p,` |
| 0x1400041A8 | .rdata | ascii | `p2` |
| 0x1400041C8 | .rdata | ascii | `P2` |
| 0x1400041F8 | .rdata | ascii | `p'` |
| 0x14000422C | .rdata | ascii | `p'` |
| 0x140004234 | .rdata | ascii | ` )` |
| 0x140004238 | .rdata | ascii | `@)` |
| 0x14000423C | .rdata | ascii | `@,` |
| 0x140004240 | .rdata | ascii | `p,` |
| 0x140004244 | .rdata | ascii | `0-` |
| 0x14000424C | .rdata | ascii | `P2` |
| 0x140004260 | .rdata | ascii | `ERR usage` |
| 0x140004270 | .rdata | ascii | `ERR mem` |
| 0x140004278 | .rdata | ascii | `ERR len` |
| 0x140004280 | .rdata | ascii | `ERR code` |
| 0x140004290 | .rdata | ascii | `ERR magic` |
| 0x1400042A0 | .rdata | ascii | `ERR trunc` |
| 0x140004360 | .rdata | ascii | `(B` |
| 0x140004498 | .rdata | ascii | `U)` |
| 0x14000449C | .rdata | ascii | `k)` |
| 0x1400044A4 | .rdata | ascii | `e/` |
| 0x1400044A8 | .rdata | ascii | `t/` |
| 0x1400044B0 | .rdata | ascii | `&0` |
| 0x1400044B4 | .rdata | ascii | `{0` |
| 0x1400044C8 | .rdata | ascii | `d1` |
| 0x140004794 | .rdata | ascii | `#d` |
| 0x140004798 | .rdata | ascii | `#4` |
| 0x1400047A8 | .rdata | ascii | `d1` |
| 0x1400047AC | .rdata | ascii | ` <` |
| 0x1400047BB | .rdata | ascii | `Pd1` |
| 0x1400047C4 | .rdata | ascii | `!"` |
| 0x1400048CC | .rdata | ascii | `S*` |
| 0x140004948 | .rdata | ascii | `lL` |
| 0x14000494C | .rdata | ascii | `@@` |
| 0x140004950 | .rdata | ascii | `8J` |
| 0x140004960 | .rdata | ascii | `p@` |
| 0x140004974 | .rdata | ascii | `PA` |
| 0x14000498C | .rdata | ascii | `pJ` |
| 0x1400049A0 | .rdata | ascii | `\`J` |
| 0x1400049C8 | .rdata | ascii | `\`K` |
| 0x1400049D0 | .rdata | ascii | `zK` |
| 0x140004A10 | .rdata | ascii | `.L` |
| 0x140004A18 | .rdata | ascii | `DL` |
| 0x140004A20 | .rdata | ascii | `bL` |
| 0x140004A28 | .rdata | ascii | `2O` |
| 0x140004A40 | .rdata | ascii | `~L` |
| 0x140004A98 | .rdata | ascii | `tN` |
| 0x140004AA0 | .rdata | ascii | `NM` |
| 0x140004AA8 | .rdata | ascii | `\|M` |
| 0x140004AF0 | .rdata | ascii | `pM` |
| 0x140004AF8 | .rdata | ascii | `XN` |
| 0x140004B00 | .rdata | ascii | `<N` |
| 0x140004B08 | .rdata | ascii | `,M` |
| 0x140004B50 | .rdata | ascii | `,N` |
| 0x140004B62 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004B7C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004B92 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004BA8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004BC2 | .rdata | ascii | `InitializeSListHead` |
| 0x140004BD8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004BF6 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004C08 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004C18 | .rdata | ascii | `__C_specific_handler` |
| 0x140004C30 | .rdata | ascii | `__current_exception` |
| 0x140004C46 | .rdata | ascii | `__current_exception_context` |
| 0x140004C60 | .rdata | utf16 | `t>` |
| 0x140004C64 | .rdata | ascii | `memset` |
| 0x140004C6C | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004C80 | .rdata | ascii | `free` |
| 0x140004C88 | .rdata | ascii | `malloc` |
| 0x140004C92 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004CA4 | .rdata | ascii | `realloc` |
| 0x140004CAE | .rdata | ascii | `puts` |
| 0x140004CB6 | .rdata | ascii | `_setmode` |
| 0x140004CC2 | .rdata | ascii | `_fileno` |
| 0x140004CCC | .rdata | ascii | `fwrite` |
| 0x140004CD6 | .rdata | ascii | `fread` |
| 0x140004CDA | .rdata | utf16 | `d@` |
| 0x140004CDE | .rdata | ascii | `_seh_filter_exe` |
| 0x140004CEC | .rdata | utf16 | `eB` |
| 0x140004CF0 | .rdata | ascii | `_set_app_type` |
| 0x140004D00 | .rdata | ascii | `__setusermatherr` |
| 0x140004D14 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004D2E | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004D50 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004D6E | .rdata | utf16 | `t6` |
| 0x140004D72 | .rdata | ascii | `_initterm` |
| 0x140004D7A | .rdata | utf16 | `m7` |
| 0x140004D7E | .rdata | ascii | `_initterm_e` |
| 0x140004D88 | .rdata | utf16 | `eU` |
| 0x140004D8C | .rdata | ascii | `exit` |
| 0x140004D94 | .rdata | ascii | `_exit` |
| 0x140004D98 | .rdata | utf16 | `tT` |
| 0x140004D9C | .rdata | ascii | `_set_fmode` |
| 0x140004DAA | .rdata | ascii | `__p___argc` |
| 0x140004DB8 | .rdata | ascii | `__p___argv` |
| 0x140004DC6 | .rdata | ascii | `_cexit` |
| 0x140004DD0 | .rdata | ascii | `_c_exit` |
| 0x140004DD6 | .rdata | utf16 | `t=` |
| 0x140004DDA | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004E08 | .rdata | ascii | `_configthreadlocale` |
| 0x140004E1E | .rdata | ascii | `_set_new_mode` |
| 0x140004E2E | .rdata | ascii | `__p__commode` |
| 0x140004E3E | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004E5A | .rdata | ascii | `_register_onexit_function` |
| 0x140004E76 | .rdata | ascii | `_crt_atexit` |
| 0x140004E80 | .rdata | utf16 | `tg` |
| 0x140004E84 | .rdata | ascii | `terminate` |
| 0x140004E8E | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004EAE | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004ECE | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004EF0 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004F10 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004F34 | .rdata | ascii | `memcpy` |
| 0x140005041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  604b0000 00000000 7a4b0000 00000000
140004010  904b0000 00000000 a64b0000 00000000
140004020  c04b0000 00000000 d64b0000 00000000
140004030  f44b0000 00000000 00000000 00000000
140004040  164c0000 00000000 2e4c0000 00000000
140004050  444c0000 00000000 624c0000 00000000
140004060  324f0000 00000000 00000000 00000000
140004070  864c0000 00000000 7e4c0000 00000000
140004080  a24c0000 00000000 1c4e0000 00000000
140004090  00000000 00000000 064e0000 00000000
1400040A0  00000000 00000000 fe4c0000 00000000
1400040B0  00000000 00000000 ee4c0000 00000000
1400040C0  dc4c0000 00000000 124d0000 00000000
1400040D0  744e0000 00000000 4e4d0000 00000000
1400040E0  7c4d0000 00000000 8a4d0000 00000000
1400040F0  924d0000 00000000 a84d0000 00000000
140004100  b64d0000 00000000 c44d0000 00000000
140004110  ce4d0000 00000000 d84d0000 00000000
140004120  824e0000 00000000 704d0000 00000000
140004130  584e0000 00000000 3c4e0000 00000000
140004140  2c4d0000 00000000 00000000 00000000
140004150  ca4c0000 00000000 c04c0000 00000000
140004160  b44c0000 00000000 904c0000 00000000
140004170  d44c0000 00000000 9a4d0000 00000000
140004180  ac4c0000 00000000 2c4e0000 00000000
140004190  00000000 00000000 702c0040 01000000
1400041A0  702c0040 01000000 70320040 01000000
1400041B0  90320040 01000000 90320040 01000000
1400041C0  00000000 00000000 50320040 01000000
1400041D0  00000000 00000000 80270040 01000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  b0260040 01000000 70270040 01000000
140004200  00000000 00000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 b0260000 70270000
140004230  80270000 20290000 40290000 402c0000
140004240  702c0000 302d0000 d02d0000 50320000
140004250  ffffffff ffffffff ffffffff ffffffff
140004260  45525220 75736167 65000000 00000000
140004270  45525220 6d656d00 45525220 6c656e00
140004280  45525220 636f6465 00000000 00000000
140004290  45525220 6d616769 63000000 00000000
1400042A0  45525220 7472756e 63000000 00000000
1400042B0  06000000 05000000 04000000 03000000
1400042C0  0a000000 09000000 08000000 07000000
1400042D0  0e000000 0d000000 0c000000 0b000000
1400042E0  40010000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00000000 00000000
140004330  00000000 00000000 00500040 01000000
140004340  00000000 00000000 00000000 00000000
140004350  98410040 01000000 a8410040 01000000
140004360  28420040 01000000 0a000000 00000000
140004370  00750100 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  00000000 00000000 00000000 00000000
1400043E0  80440040 01000000 00000000 00000000
1400043F0  00000000 00000000 a0410040 01000000
140004400  b0410040 01000000 b8410040 01000000
140004410  c0410040 01000000 c8410040 01000000
140004420  00000000 00000000 00000000 00000000
140004430  00000000 00000000 00000000 00000000
140004440  00000000 00000000 00000000 00000000
140004450  00000000 00000000 00000000 00000000
140004460  00000000 00000000 00000000 00000000
140004470  00000000 00000000 00000000 00000000
140004480  18000000 03800380 98440000 20000000
140004490  b8440000 20000000 55290000 6b290000
1400044A0  fb2a0000 652f0000 742f0000 d62f0000
1400044B0  26300000 7b300000 00100000 80160000
1400044C0  b0260000 100a0000 64310000 8c000000
1400044D0  96320000 36000000 00000000 00000000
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
140004770  00000000 00000000 00000000 00000000
140004780  00000000 00000000 00000000 00000000
140004790  19340900 23648d07 23348b07 23018607
1400047A0  0ee00c70 0b500000 64310000 203c0000
1400047B0  19230400 1201cb00 03300250 64310000
1400047C0  30060000 21220800 22d4ca00 1ac4d000
1400047D0  1274cf00 0864ce00 90130000 e1130000
1400047E0  b0470000 21190400 19f4c800 08e4c900
1400047F0  e1130000 c6140000 c4470000 21000000
140004800  e1130000 c6140000 c4470000 21000000
140004810  90130000 e1130000 b0470000 21000800
140004820  00d4ca00 00c4d000 0074cf00 0064ce00
140004830  90130000 e1130000 b0470000 21000c00
140004840  00f4c800 00e4c900 00d4ca00 00c4d000
140004850  0074cf00 0064ce00 90130000 e1130000
140004860  b0470000 00000000 01000000 01060200
140004870  06320230 01040100 04420000 090f0600
140004880  0f640900 0f340800 0f520b70 c0300000
140004890  02000000 c5270000 ca280000 96320000
1400048A0  ca280000 fe280000 10290000 96320000
1400048B0  ca280000 01060200 06320250 09040100
1400048C0  04220000 c0300000 01000000 532a0000
1400048D0  dd2a0000 b4320000 dd2a0000 01020100
1400048E0  02500000 010d0400 0d340a00 0d520650
1400048F0  010a0400 0a340600 0a320670 01140800
140004900  14640700 14540600 14340500 14121070
140004910  01000000 00000000 01000000 00000000
140004920  01040100 04120000 c8490000 00000000
140004930  00000000 084c0000 00400000 084a0000
140004940  00000000 00000000 6c4c0000 40400000
140004950  384a0000 00000000 00000000 8e4e0000
140004960  70400000 184b0000 00000000 00000000
140004970  ae4e0000 50410000 804a0000 00000000
140004980  00000000 ce4e0000 b8400000 704a0000
140004990  00000000 00000000 f04e0000 a8400000
1400049A0  604a0000 00000000 00000000 104f0000
1400049B0  98400000 00000000 00000000 00000000
1400049C0  00000000 00000000 604b0000 00000000
1400049D0  7a4b0000 00000000 904b0000 00000000
1400049E0  a64b0000 00000000 c04b0000 00000000
1400049F0  d64b0000 00000000 f44b0000 00000000
140004A00  00000000 00000000 164c0000 00000000
140004A10  2e4c0000 00000000 444c0000 00000000
140004A20  624c0000 00000000 324f0000 00000000
140004A30  00000000 00000000 864c0000 00000000
140004A40  7e4c0000 00000000 a24c0000 00000000
140004A50  1c4e0000 00000000 00000000 00000000
140004A60  064e0000 00000000 00000000 00000000
140004A70  fe4c0000 00000000 00000000 00000000
140004A80  ee4c0000 00000000 dc4c0000 00000000
140004A90  124d0000 00000000 744e0000 00000000
140004AA0  4e4d0000 00000000 7c4d0000 00000000
140004AB0  8a4d0000 00000000 924d0000 00000000
140004AC0  a84d0000 00000000 b64d0000 00000000
140004AD0  c44d0000 00000000 ce4d0000 00000000
140004AE0  d84d0000 00000000 824e0000 00000000
140004AF0  704d0000 00000000 584e0000 00000000
140004B00  3c4e0000 00000000 2c4d0000 00000000
140004B10  00000000 00000000 ca4c0000 00000000
140004B20  c04c0000 00000000 b44c0000 00000000
140004B30  904c0000 00000000 d44c0000 00000000
140004B40  9a4d0000 00000000 ac4c0000 00000000
140004B50  2c4e0000 00000000 00000000 00000000
140004B60  80045175 65727950 6572666f 726d616e
140004B70  6365436f 756e7465 72004102 47657443
140004B80  75727265 6e745072 6f636573 73496400
140004B90  45024765 74437572 72656e74 54687265
140004BA0  61644964 00001903 47657453 79737465
140004BB0  6d54696d 65417346 696c6554 696d6500
140004BC0  9903496e 69746961 6c697a65 534c6973
140004BD0  74486561 6400b705 53657455 6e68616e
140004BE0  646c6564 45786365 7074696f 6e46696c
140004BF0  74657200 a4024765 744d6f64 756c6548
140004C00  616e646c 65570000 4b45524e 454c3332
140004C10  2e646c6c 00000800 5f5f435f 73706563
140004C20  69666963 5f68616e 646c6572 00001b00
140004C30  5f5f6375 7272656e 745f6578 63657074
140004C40  696f6e00 1c005f5f 63757272 656e745f
140004C50  65786365 7074696f 6e5f636f 6e746578
140004C60  74003e00 6d656d73 65740000 56435255
140004C70  4e54494d 45313430 2e646c6c 00001800
140004C80  66726565 00001900 6d616c6c 6f630000
140004C90  00005f5f 61637274 5f696f62 5f66756e
140004CA0  63001a00 7265616c 6c6f6300 93007075
140004CB0  74730000 57005f73 65746d6f 64650000
140004CC0  26005f66 696c656e 6f008a00 66777269
140004CD0  74650000 83006672 65616400 40005f73
140004CE0  65685f66 696c7465 725f6578 65004200
140004CF0  5f736574 5f617070 5f747970 65000900
140004D00  5f5f7365 74757365 726d6174 68657272
140004D10  00001800 5f636f6e 66696775 72655f6e
140004D20  6172726f 775f6172 67760000 33005f69
140004D30  6e697469 616c697a 655f6e61 72726f77
140004D40  5f656e76 69726f6e 6d656e74 00002800
140004D50  5f676574 5f696e69 7469616c 5f6e6172
140004D60  726f775f 656e7669 726f6e6d 656e7400
140004D70  36005f69 6e697474 65726d00 37005f69
140004D80  6e697474 65726d5f 65005500 65786974
140004D90  00002300 5f657869 74005400 5f736574
140004DA0  5f666d6f 64650000 04005f5f 705f5f5f
140004DB0  61726763 00000500 5f5f705f 5f5f6172
140004DC0  67760000 16005f63 65786974 00001500
140004DD0  5f635f65 78697400 3d005f72 65676973
140004DE0  7465725f 74687265 61645f6c 6f63616c
140004DF0  5f657865 5f617465 7869745f 63616c6c
140004E00  6261636b 00000800 5f636f6e 66696774
140004E10  68726561 646c6f63 616c6500 16005f73
140004E20  65745f6e 65775f6d 6f646500 01005f5f
140004E30  705f5f63 6f6d6d6f 64650000 34005f69
140004E40  6e697469 616c697a 655f6f6e 65786974
140004E50  5f746162 6c650000 3c005f72 65676973
140004E60  7465725f 6f6e6578 69745f66 756e6374
140004E70  696f6e00 1e005f63 72745f61 74657869
140004E80  74006700 7465726d 696e6174 65006170
140004E90  692d6d73 2d77696e 2d637274 2d686561
140004EA0  702d6c31 2d312d30 2e646c6c 00006170
140004EB0  692d6d73 2d77696e 2d637274 2d737464
140004EC0  696f2d6c 312d312d 302e646c 6c006170
140004ED0  692d6d73 2d77696e 2d637274 2d72756e
140004EE0  74696d65 2d6c312d 312d302e 646c6c00
140004EF0  6170692d 6d732d77 696e2d63 72742d6d
140004F00  6174682d 6c312d31 2d302e64 6c6c0000
140004F10  6170692d 6d732d77 696e2d63 72742d6c
140004F20  6f63616c 652d6c31 2d312d30 2e646c6c
140004F30  00003c00 6d656d63 70790000
~~~

.data
~~~
140005000  32a2df2d 992b0000 00000000 00000000
140005010  00000000 00000000 00000000 00000000
140005020  00000000 00000000 00000000 00000000
140005030  00000000 00000000 00000000 00000000
140005040  cd5d20d2 66d4ffff ffffffff 01000000
140005050  01000000 02000000 00000800 00000000
140005060  00000002 00000000 ffffffff ffffffff
140005070  01000000 00000000 00000000 00000000
140005080  00000000 00000000 00000000 00000000
140005090  00000000 00000000 00000000 00000000
1400050A0  00000000 00000000 00000000 00000000
1400050B0  00000000 00000000 00000000 00000000
1400050C0  00000000 00000000 00000000 00000000
1400050D0  00000000 00000000 00000000 00000000
1400050E0  00000000 00000000 00000000 00000000
1400050F0  00000000 00000000 00000000 00000000
140005100  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004350 -> 140004198 "p,"  a8410040 01000000
140004358 -> 1400041A8 "p2"  28420040 01000000
1400043F8 -> 1400041A0 "p,"  b0410040 01000000
140004418 -> 1400041C8 "P2"  00000000 00000000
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
 * variant: B4
 * binary_sha256: b069073aa444822e93b913a7e3a4302953bdda84cf2a732d18bcb271bfc0390e
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=911) ----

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
  undefined1 auStack_3c48 [32];
  ulonglong local_3c28 [256];
  int aiStack_3428 [256];
  ulonglong uStack_3028;
  int aiStack_3020 [3070];
  ulonglong local_28;
  undefined8 uStack_20;
  
  uStack_20 = 0x140001020;
  local_28 = DAT_140005000 ^ (ulonglong)auStack_3c48;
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
          break;
        }
        uVar7 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar7;
      } while ((int)uVar7 < 0x100);
    }
    else {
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
            if ((((aiStack_3020[uVar5 * 6 + 2] == -1) &&
                 (iVar2 = iVar4, iVar3 = iVar13, -1 < iVar13)) &&
                ((&uStack_3028)[(longlong)iVar13 * 3] <= (&uStack_3028)[uVar5 * 3])) &&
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
  }
  FUN_140002690(local_28 ^ (ulonglong)auStack_3c48);
  return;
}

// ---- 0x140001390 FUN_140001390 (size=4840) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001390(int param_1,longlong param_2)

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
  char *pcVar12;
  size_t sVar13;
  void *_Memory;
  undefined8 *puVar14;
  longlong lVar15;
  int iVar16;
  undefined4 *puVar17;
  byte *pbVar18;
  uint uVar19;
  ulonglong uVar20;
  longlong lVar21;
  undefined4 *puVar22;
  char *pcVar23;
  char *pcVar24;
  undefined4 *puVar25;
  uint uVar26;
  uint uVar27;
  byte bVar28;
  uint uVar29;
  undefined4 *puVar30;
  ulonglong uVar31;
  int iVar32;
  ulonglong uVar33;
  int iVar34;
  uint uVar35;
  undefined4 *puVar36;
  char *pcVar37;
  bool bVar38;
  undefined1 auStack_668 [32];
  uint local_648;
  undefined4 *local_640;
  char *local_630;
  undefined4 local_628;
  int local_624;
  char *local_620;
  char *local_618;
  void *local_610;
  undefined4 *local_608;
  int local_5f8 [16];
  byte local_5b8 [256];
  uint auStack_4b8 [256];
  uint local_b8 [32];
  ulonglong local_38;
  
  local_38 = DAT_140005000 ^ (ulonglong)auStack_668;
  if ((param_1 != 2) ||
     (((pcVar37 = *(char **)(param_2 + 8), *pcVar37 != 'c' || (pcVar37[1] != '\0')) &&
      ((*pcVar37 != 'd' || (pcVar37[1] != '\0')))))) {
    puts("ERR usage");
    goto LAB_140001541;
  }
  pFVar11 = (FILE *)__acrt_iob_func(0);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  pFVar11 = (FILE *)__acrt_iob_func(1);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  cVar1 = **(char **)(param_2 + 8);
  local_630 = (char *)malloc(0x1000);
  if (local_630 != (char *)0x0) {
    puVar25 = (undefined4 *)0x0;
    puVar22 = (undefined4 *)0x1000;
    puVar36 = puVar25;
    pcVar37 = local_630;
    do {
      pcVar12 = pcVar37;
      pcVar24 = local_630;
      if (puVar36 == puVar22) {
        puVar22 = (undefined4 *)((longlong)puVar22 * 2);
        pcVar12 = (char *)realloc(pcVar37,(size_t)puVar22);
        pcVar24 = pcVar12;
        if (pcVar12 == (char *)0x0) {
          free(pcVar37);
          goto LAB_140001563;
        }
      }
      local_630 = pcVar24;
      pFVar11 = (FILE *)__acrt_iob_func(0);
      sVar13 = fread((char *)((longlong)puVar36 + (longlong)pcVar12),1,
                     (longlong)puVar22 - (longlong)puVar36,pFVar11);
      puVar36 = (undefined4 *)((longlong)puVar36 + sVar13);
      pcVar37 = pcVar12;
    } while (sVar13 != 0);
    if (pcVar12 != (char *)0x0) {
      local_628 = 4;
      iVar10 = 4;
      if (cVar1 == 'c') {
        if ((undefined4 *)0x1000000 < puVar36) {
          free(pcVar12);
          puts("ERR len");
          goto LAB_140001541;
        }
        local_640 = (undefined4 *)0x0;
        pcVar37 = (char *)(((longlong)puVar36 + 7U >> 3) + 8 + (longlong)puVar36);
        local_620 = pcVar37;
        _Memory = malloc((size_t)pcVar37);
        local_610 = _Memory;
        if (_Memory == (void *)0x0) {
          iVar10 = 5;
          puVar22 = puVar25;
        }
        else {
          pcVar12 = (char *)0x0;
          local_618 = (char *)0x0;
          local_648 = 0;
          pcVar24 = (char *)0x0;
          local_624 = 0;
          if (puVar36 != (undefined4 *)0x0) {
            do {
              local_608 = (undefined4 *)0x1000;
              if (puVar25 < (undefined4 *)0x1000) {
                local_608 = puVar25;
              }
              uVar33 = (longlong)puVar36 - (longlong)puVar25;
              if (uVar33 < 0x13) {
                if (2 < uVar33) goto LAB_14000160f;
LAB_140001713:
                pcVar23 = pcVar24;
                uVar26 = local_648;
                if (local_624 == 0) {
                  if (pcVar24 < pcVar37) {
                    pcVar23 = pcVar24 + 1;
                    uVar26 = 0;
                    pcVar12 = pcVar24;
                    local_618 = pcVar24;
                    goto LAB_14000172e;
                  }
                }
                else {
LAB_14000172e:
                  if (pcVar23 < pcVar37) {
                    uVar20 = 1;
                    local_648 = uVar26 | 0x80U >> ((byte)local_624 & 0x1f);
                    pcVar23[(longlong)_Memory] = local_630[(longlong)puVar25];
                    goto LAB_140001757;
                  }
                }
LAB_1400017be:
                pcVar24 = (char *)0x0;
                FUN_140001000((longlong)_Memory,0,local_5b8);
                sVar13 = 0x10c;
                goto LAB_1400017dd;
              }
              uVar33 = 0x12;
LAB_14000160f:
              uVar31 = 0;
              puVar22 = (undefined4 *)0x0;
              puVar30 = (undefined4 *)0x1;
              pcVar12 = local_618;
              if (local_608 == (undefined4 *)0x0) goto LAB_140001713;
              do {
                uVar20 = 0;
                puVar17 = puVar30;
                if (uVar33 != 0) {
                  do {
                    if ((local_630 + (longlong)puVar25)[uVar20 - (longlong)puVar30] !=
                        (local_630 + (longlong)puVar25)[uVar20]) break;
                    uVar20 = uVar20 + 1;
                  } while (uVar20 < uVar33);
                  if ((uVar31 < uVar20) && (uVar20 == uVar33)) break;
                }
                if (uVar20 <= uVar31) {
                  puVar17 = puVar22;
                }
                puVar30 = (undefined4 *)((longlong)puVar30 + 1);
                if (uVar20 <= uVar31) {
                  uVar20 = uVar31;
                }
                puVar22 = puVar17;
                uVar31 = uVar20;
              } while (puVar30 <= local_608);
              pcVar37 = local_620;
              if (uVar20 < 3) goto LAB_140001713;
              pcVar23 = pcVar24;
              if (local_624 == 0) {
                if (local_620 <= pcVar24) {
                  pcVar24 = (char *)0x0;
                  FUN_140001000((longlong)_Memory,0,local_5b8);
                  sVar13 = 0x10c;
                  goto LAB_1400017dd;
                }
                local_648 = 0;
                pcVar23 = pcVar24 + 1;
                local_618 = pcVar24;
              }
              if (local_620 < pcVar23 + 2) goto LAB_1400017be;
              iVar10 = (int)puVar17 + -1;
              pcVar23[(longlong)_Memory] = (char)iVar10;
              pcVar23 = pcVar23 + 1;
              pcVar23[(longlong)_Memory] =
                   (byte)((uint)iVar10 >> 8) & 0xf | ((char)uVar20 + -3) * '\x10';
              pcVar12 = local_618;
LAB_140001757:
              local_624 = local_624 + 1;
              pcVar24 = pcVar23 + 1;
              puVar25 = (undefined4 *)((longlong)puVar25 + uVar20);
              if (local_624 == 8) {
                pcVar12[(longlong)_Memory] = (char)local_648;
                local_624 = 0;
              }
            } while (puVar25 < puVar36);
            if (local_624 != 0) {
              pcVar12[(longlong)_Memory] = (char)local_648;
            }
          }
          FUN_140001000((longlong)_Memory,(int)pcVar24,local_5b8);
          if (pcVar24 == (char *)0x0) {
            sVar13 = 0x10c;
          }
          else {
            sVar13 = (longlong)pcVar24 * 2 + 0x10e;
          }
LAB_1400017dd:
          puVar25 = (undefined4 *)malloc(sVar13);
          if (puVar25 == (undefined4 *)0x0) {
LAB_1400017f1:
            free(_Memory);
            iVar10 = 5;
            puVar25 = local_640;
            puVar22 = local_640;
          }
          else {
            *(char *)(puVar25 + 1) = (char)puVar36;
            *puVar25 = 0x31484244;
            lVar21 = 2;
            *(char *)(puVar25 + 2) = (char)pcVar24;
            *(char *)((longlong)puVar25 + 5) = (char)((ulonglong)puVar36 >> 8);
            *(char *)((longlong)puVar25 + 6) = (char)((ulonglong)puVar36 >> 0x10);
            *(char *)((longlong)puVar25 + 9) = (char)((ulonglong)pcVar24 >> 8);
            *(char *)((longlong)puVar25 + 10) = (char)((ulonglong)pcVar24 >> 0x10);
            *(char *)((longlong)puVar25 + 0xb) = (char)((ulonglong)pcVar24 >> 0x18);
            *(char *)((longlong)puVar25 + 7) = (char)((ulonglong)puVar36 >> 0x18);
            puVar14 = (undefined8 *)(puVar25 + 3);
            pbVar18 = local_5b8;
            do {
              uVar6 = *(undefined8 *)(pbVar18 + 8);
              uVar7 = *(undefined8 *)(pbVar18 + 0x10);
              uVar8 = *(undefined8 *)(pbVar18 + 0x18);
              *puVar14 = *(undefined8 *)pbVar18;
              puVar14[1] = uVar6;
              uVar6 = *(undefined8 *)(pbVar18 + 0x20);
              uVar9 = *(undefined8 *)(pbVar18 + 0x28);
              puVar14[2] = uVar7;
              puVar14[3] = uVar8;
              uVar7 = *(undefined8 *)(pbVar18 + 0x30);
              uVar8 = *(undefined8 *)(pbVar18 + 0x38);
              puVar14[4] = uVar6;
              puVar14[5] = uVar9;
              uVar6 = *(undefined8 *)(pbVar18 + 0x40);
              uVar9 = *(undefined8 *)(pbVar18 + 0x48);
              puVar14[6] = uVar7;
              puVar14[7] = uVar8;
              uVar7 = *(undefined8 *)(pbVar18 + 0x50);
              uVar8 = *(undefined8 *)(pbVar18 + 0x58);
              puVar14[8] = uVar6;
              puVar14[9] = uVar9;
              uVar6 = *(undefined8 *)(pbVar18 + 0x60);
              uVar9 = *(undefined8 *)(pbVar18 + 0x68);
              puVar14[10] = uVar7;
              puVar14[0xb] = uVar8;
              uVar7 = *(undefined8 *)(pbVar18 + 0x70);
              uVar8 = *(undefined8 *)(pbVar18 + 0x78);
              puVar14[0xc] = uVar6;
              puVar14[0xd] = uVar9;
              puVar14[0xe] = uVar7;
              puVar14[0xf] = uVar8;
              lVar21 = lVar21 + -1;
              puVar14 = puVar14 + 0x10;
              pbVar18 = pbVar18 + 0x80;
            } while (lVar21 != 0);
            lVar21 = 0;
            if (pcVar24 != (char *)0x0) {
              local_b8[0x10] = 0;
              local_b8[0] = 0;
              local_b8[1] = 0;
              local_b8[2] = 0;
              local_b8[3] = 0;
              lVar21 = 0;
              local_b8[4] = 0;
              local_b8[5] = 0;
              local_b8[6] = 0;
              local_b8[7] = 0;
              local_b8[8] = 0;
              local_b8[9] = 0;
              local_b8[10] = 0;
              local_b8[0xb] = 0;
              local_b8[0xc] = 0;
              local_b8[0xd] = 0;
              local_b8[0xe] = 0;
              local_b8[0xf] = 0;
              do {
                if (local_5b8[lVar21] != 0) {
                  local_b8[local_5b8[lVar21]] = local_b8[local_5b8[lVar21]] + 1;
                }
                if (local_5b8[lVar21 + 1] != 0) {
                  local_b8[local_5b8[lVar21 + 1]] = local_b8[local_5b8[lVar21 + 1]] + 1;
                }
                if (local_5b8[lVar21 + 2] != 0) {
                  local_b8[local_5b8[lVar21 + 2]] = local_b8[local_5b8[lVar21 + 2]] + 1;
                }
                if (local_5b8[lVar21 + 3] != 0) {
                  local_b8[local_5b8[lVar21 + 3]] = local_b8[local_5b8[lVar21 + 3]] + 1;
                }
                lVar21 = lVar21 + 4;
              } while (lVar21 != 0x100);
              local_b8[0x11] = local_b8[0] * 2;
              local_b8[0x12] = (local_b8[0] * 2 + local_b8[1]) * 2;
              local_b8[0x13] = (local_b8[0x12] + local_b8[2]) * 2;
              local_b8[0x14] = (local_b8[0x13] + local_b8[3]) * 2;
              local_b8[0x15] = (local_b8[0x14] + local_b8[4]) * 2;
              local_b8[0x16] = (local_b8[0x15] + local_b8[5]) * 2;
              local_b8[0x17] = (local_b8[0x16] + local_b8[6]) * 2;
              local_b8[0x18] = (local_b8[0x17] + local_b8[7]) * 2;
              local_b8[0x19] = (local_b8[0x18] + local_b8[8]) * 2;
              local_b8[0x1a] = (local_b8[0x19] + local_b8[9]) * 2;
              local_b8[0x1b] = (local_b8[0x1a] + local_b8[10]) * 2;
              local_b8[0x1c] = (local_b8[0x1b] + local_b8[0xb]) * 2;
              local_b8[0x1d] = (local_b8[0x1c] + local_b8[0xc]) * 2;
              local_b8[0x1e] = (local_b8[0x1d] + local_b8[0xd]) * 2;
              local_b8[0x1f] = (local_b8[0x1e] + local_b8[0xe]) * 2;
              lVar21 = 0;
              do {
                bVar28 = local_5b8[lVar21];
                if (bVar28 == 0) {
                  uVar26 = 0;
                }
                else {
                  uVar26 = local_b8[(ulonglong)bVar28 + 0x10];
                  local_b8[(ulonglong)bVar28 + 0x10] = uVar26 + 1;
                }
                auStack_4b8[lVar21] = uVar26;
                lVar21 = lVar21 + 1;
              } while (lVar21 != 0x100);
              lVar21 = 0;
              iVar10 = 0;
              pcVar37 = (char *)0x0;
              if (pcVar24 != (char *)0x0) {
                do {
                  uVar29 = (uint)local_5b8[*(byte *)((longlong)_Memory + (longlong)pcVar37)];
                  uVar26 = auStack_4b8[*(byte *)((longlong)_Memory + (longlong)pcVar37)];
                  while (uVar29 = uVar29 - 1, -1 < (int)uVar29) {
                    /* WARNING: Read-only address (ram,0x0001400042b0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042c0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042d0) is written */
                    if (iVar10 == 0) {
                      *(undefined1 *)(lVar21 + 0x10c + (longlong)puVar25) = 0;
                    }
                    if ((uVar26 >> ((byte)uVar29 & 0x1f) & 1) != 0) {
                      pbVar18 = (byte *)(lVar21 + 0x10c + (longlong)puVar25);
                      *pbVar18 = *pbVar18 | (byte)(0x80 >> ((byte)iVar10 & 0x1f));
                    }
                    iVar16 = iVar10 + 1;
                    lVar15 = lVar21 + 1;
                    if (iVar10 != 7) {
                      lVar15 = lVar21;
                    }
                    bVar38 = iVar10 != 7;
                    lVar21 = lVar15;
                    iVar10 = 0;
                    if (bVar38) {
                      iVar10 = iVar16;
                    }
                  }
                    /* WARNING: Read-only address (ram,0x0001400042b0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042c0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042d0) is written */
                  pcVar37 = pcVar37 + 1;
                } while (pcVar37 < pcVar24);
              }
              lVar21 = (ulonglong)(iVar10 != 0) + lVar21;
            }
            free(_Memory);
            iVar10 = 0;
            puVar22 = (undefined4 *)(lVar21 + 0x10c);
          }
        }
      }
      else {
        local_640 = (undefined4 *)0x0;
        puVar25 = local_640;
        puVar22 = local_640;
        local_630 = pcVar12;
        if (puVar36 < (undefined4 *)0x4) {
          iVar10 = 2;
        }
        else if ((((*pcVar12 == 'D') && (pcVar12[1] == 'B')) && (pcVar12[2] == 'H')) &&
                (pcVar12[3] == '1')) {
          if (puVar36 < (undefined4 *)0x10c) {
            iVar10 = 2;
          }
          else {
            uVar26 = *(uint *)(pcVar12 + 4);
            if (uVar26 < 0x1000001) {
              uVar29 = *(uint *)(pcVar12 + 8);
              if (((ulonglong)uVar26 + 7 >> 3) + (ulonglong)uVar26 * 2 < (ulonglong)uVar29) {
                iVar10 = 3;
                puVar25 = (undefined4 *)0x0;
                puVar22 = (undefined4 *)0x0;
              }
              else {
                iVar16 = 0;
                bVar28 = 0;
                local_b8[0x10] = 0;
                local_b8[0x11] = 0;
                local_b8[0x12] = 0;
                local_b8[0x13] = 0;
                uVar33 = 0;
                local_b8[0x14] = 0;
                local_b8[0x15] = 0;
                local_b8[0x16] = 0;
                local_b8[0x17] = 0;
                local_b8[0x18] = 0;
                local_b8[0x19] = 0;
                local_b8[0x1a] = 0;
                local_b8[0x1b] = 0;
                local_b8[0x1c] = 0;
                local_b8[0x1d] = 0;
                local_b8[0x1e] = 0;
                local_b8[0x1f] = 0;
                local_b8[0] = 0;
                local_b8[1] = 0;
                local_b8[2] = 0;
                local_b8[3] = 0;
                local_b8[4] = 0;
                local_b8[5] = 0;
                local_b8[6] = 0;
                local_b8[7] = 0;
                local_b8[8] = 0;
                local_b8[9] = 0;
                local_b8[10] = 0;
                local_b8[0xb] = 0;
                local_b8[0xc] = 0;
                local_b8[0xd] = 0;
                local_b8[0xe] = 0;
                local_b8[0xf] = 0;
                local_5f8[0] = 0;
                local_5f8[1] = 0;
                local_5f8[2] = 0;
                local_5f8[3] = 0;
                local_5f8[4] = 0;
                local_5f8[5] = 0;
                local_5f8[6] = 0;
                local_5f8[7] = 0;
                local_5f8[8] = 0;
                local_5f8[9] = 0;
                local_5f8[10] = 0;
                local_5f8[0xb] = 0;
                local_5f8[0xc] = 0;
                local_5f8[0xd] = 0;
                local_5f8[0xe] = 0;
                local_5f8[0xf] = 0;
                do {
                  bVar2 = pcVar12[uVar33 + 0xc];
                  if (0xf < bVar2) {
                    iVar10 = 4;
                    puVar25 = (undefined4 *)0x0;
                    puVar22 = (undefined4 *)0x0;
                    goto LAB_140002566;
                  }
                  if (bVar2 != 0) {
                    local_b8[(ulonglong)bVar2 + 0x10] = local_b8[(ulonglong)bVar2 + 0x10] + 1;
                    iVar16 = iVar16 + 1;
                    bVar28 = bVar2;
                  }
                  uVar19 = (int)uVar33 + 1;
                  uVar33 = (ulonglong)uVar19;
                } while ((int)uVar19 < 0x100);
                if (iVar16 == 0) {
                  if (uVar29 == 0) {
                    if (puVar36 == (undefined4 *)0x10c) {
                      _Memory = (void *)0x0;
LAB_140001f82:
                      puVar25 = (undefined4 *)0x0;
                      if ((uVar26 != 0) &&
                         (puVar25 = (undefined4 *)malloc((ulonglong)uVar26),
                         puVar25 == (undefined4 *)0x0)) goto LAB_1400017f1;
                      uVar33 = 0;
                      uVar20 = 0;
                      local_648 = 0;
                      uVar31 = uVar33;
                      if (uVar29 == 0) {
LAB_140002464:
                        bVar38 = (uint)uVar31 == uVar29;
LAB_140002467:
                        if ((bVar38) && ((uint)uVar20 == uVar26)) {
                          free(_Memory);
                          iVar10 = 0;
                          puVar22 = (undefined4 *)(ulonglong)uVar26;
                          goto LAB_140002566;
                        }
                      }
                      else {
                        do {
                          if (local_648 != 0) goto LAB_14000252a;
                          iVar10 = (int)uVar33;
                          uVar31 = (ulonglong)(iVar10 + 1U);
                          if (iVar10 + 1U < uVar29) {
                            bVar28 = *(byte *)(uVar33 + (longlong)_Memory);
                            iVar16 = 0;
                            uVar19 = (uint)uVar20;
                            if ((char)bVar28 < '\0') {
                              iVar16 = 0;
                              if (uVar26 <= uVar19) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar19 + 1);
                              uVar31 = (ulonglong)(iVar10 + 2);
LAB_140002067:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 1;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 0x40) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002106;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002106:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 2;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 0x20) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_1400021a6;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_1400021a6:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 3;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 0x10) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002246;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002246:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 4;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 8) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_1400022e6;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_1400022e6:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              uVar27 = (uint)uVar20;
                              iVar16 = 5;
                              if ((bVar28 & 4) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  iVar16 = 5;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002386;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002386:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 6;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 2) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002426;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002426:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 7;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 1) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar28 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar28 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar28 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002453;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
                            }
                            else {
                              if (iVar10 + 3U <= uVar29) {
                                pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                bVar2 = *(byte *)((ulonglong)(iVar10 + 2) + (longlong)_Memory);
                                uVar31 = (ulonglong)(iVar10 + 3U);
                                uVar27 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                if ((uVar27 <= uVar19) &&
                                   (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar19 <= uVar26)) {
                                  uVar19 = 0;
                                  if (uVar35 != 0) {
                                    do {
                                      uVar19 = uVar19 + 1;
                                      *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                           *(undefined1 *)
                                            ((ulonglong)((int)uVar20 - uVar27) + (longlong)puVar25);
                                      uVar20 = (ulonglong)((int)uVar20 + 1);
                                    } while (uVar19 < uVar35);
                                  }
                                  goto LAB_140002067;
                                }
                              }
LAB_14000250b:
                              local_648 = 1;
                              if (iVar16 == 0) goto LAB_14000251c;
                            }
                          }
                          else {
LAB_14000251c:
                            local_648 = 1;
                          }
LAB_140002453:
                          uVar33 = uVar31;
                        } while ((uint)uVar31 < uVar29);
                        if (local_648 == 0) goto LAB_140002464;
                      }
LAB_14000252a:
                      free(_Memory);
                      free(puVar25);
                      iVar10 = 3;
                      puVar25 = local_640;
                      puVar22 = local_640;
                    }
                    else {
                      iVar10 = 3;
                      puVar25 = (undefined4 *)0x0;
                      puVar22 = (undefined4 *)0x0;
                    }
                  }
                  else {
                    puVar25 = (undefined4 *)0x0;
                    puVar22 = (undefined4 *)0x0;
                  }
                }
                else if (uVar29 == 0) {
                  iVar10 = 4;
                  puVar25 = (undefined4 *)0x0;
                  puVar22 = (undefined4 *)0x0;
                }
                else if (iVar16 == 1) {
                  if (bVar28 == 1) {
LAB_140001daa:
                    uVar19 = 0;
                    uVar27 = 1;
                    iVar10 = 0;
                    do {
                      uVar19 = (uVar19 + local_b8[(ulonglong)uVar27 + 0xf]) * 2;
                      local_5f8[uVar27] = iVar10;
                      local_b8[uVar27] = uVar19;
                      uVar33 = 0;
                      do {
                        if ((byte)pcVar12[uVar33 + 0xc] == uVar27) {
                          lVar21 = (longlong)iVar10;
                          iVar10 = iVar10 + 1;
                          local_5b8[lVar21] = (byte)uVar33;
                        }
                        uVar35 = (int)uVar33 + 1;
                        uVar33 = (ulonglong)uVar35;
                      } while ((int)uVar35 < 0x100);
                      uVar27 = uVar27 + 1;
                    } while ((int)uVar27 < 0x10);
                    _Memory = malloc((ulonglong)uVar29);
                    if (_Memory == (void *)0x0) {
                      iVar10 = 5;
                      puVar25 = local_640;
                      puVar22 = local_640;
                      local_630 = pcVar12;
                    }
                    else {
                      local_620 = pcVar12 + 0x10c;
                      uVar33 = 0;
                      puVar22 = (undefined4 *)0x0;
                      iVar10 = 0;
                      if (uVar29 != 0) {
                        do {
                          uVar19 = 0;
                          iVar32 = 1;
                          iVar16 = iVar10;
                          while( true ) {
                            if (puVar36 + -0x43 <= puVar22) {
                              free(_Memory);
                              iVar10 = 2;
                              puVar25 = local_640;
                              puVar22 = local_640;
                              goto LAB_140002566;
                            }
                            pbVar18 = (byte *)((longlong)puVar22 + (longlong)local_620);
                            puVar25 = (undefined4 *)((longlong)puVar22 + 1);
                            if (iVar16 != 7) {
                              puVar25 = puVar22;
                            }
                            puVar22 = puVar25;
                            iVar10 = 0;
                            if (iVar16 != 7) {
                              iVar10 = iVar16 + 1;
                            }
                            uVar19 = *pbVar18 >> (7U - (char)iVar16 & 0x1f) & 1 | uVar19 * 2;
                            if (((0 < (int)local_b8[(longlong)iVar32 + 0x10]) &&
                                (uVar27 = local_b8[iVar32], (int)uVar27 <= (int)uVar19)) &&
                               ((int)(uVar19 - uVar27) < (int)local_b8[(longlong)iVar32 + 0x10]))
                            break;
                            iVar32 = iVar32 + 1;
                            iVar16 = iVar10;
                            if (0xf < iVar32) {
                              free(_Memory);
                              iVar10 = 4;
                              puVar25 = local_640;
                              puVar22 = local_640;
                              goto LAB_140002566;
                            }
                          }
                          *(byte *)(uVar33 + (longlong)_Memory) =
                               local_5b8[(int)((local_5f8[iVar32] - uVar27) + uVar19)];
                          uVar19 = (int)uVar33 + 1;
                          uVar33 = (ulonglong)uVar19;
                        } while (uVar19 < uVar29);
                      }
                      if ((undefined4 *)((ulonglong)(iVar10 != 0) + (longlong)puVar22) ==
                          puVar36 + -0x43) goto LAB_140001f82;
                      free(_Memory);
                      iVar10 = 3;
                      puVar25 = local_640;
                      puVar22 = local_640;
                    }
                  }
                  else {
                    iVar10 = 4;
                    puVar25 = (undefined4 *)0x0;
                    puVar22 = (undefined4 *)0x0;
                  }
                }
                else {
                  if (DAT_140005050 < 5) {
                    iVar10 = 0;
                    iVar16 = 1;
                  }
                  else {
                    auVar3._4_4_ = local_b8[0x1a];
                    auVar3._0_4_ = local_b8[0x19];
                    auVar3._8_4_ = local_b8[0x1b];
                    auVar3._12_4_ = local_b8[0x1c];
                    iVar16 = 0xd;
                    auVar3 = vpsllvd_avx2(auVar3,_DAT_1400042b0);
                    auVar4._4_4_ = local_b8[0x16];
                    auVar4._0_4_ = local_b8[0x15];
                    auVar4._8_4_ = local_b8[0x17];
                    auVar4._12_4_ = local_b8[0x18];
                    auVar4 = vpsllvd_avx2(auVar4,_DAT_1400042c0);
                    auVar5._4_4_ = local_b8[0x12];
                    auVar5._0_4_ = local_b8[0x11];
                    auVar5._8_4_ = local_b8[0x13];
                    auVar5._12_4_ = local_b8[0x14];
                    auVar5 = vpsllvd_avx2(auVar5,_DAT_1400042d0);
                    iVar10 = auVar3._0_4_ + auVar4._0_4_ + auVar5._0_4_ +
                             auVar3._8_4_ + auVar4._8_4_ + auVar5._8_4_ +
                             auVar3._4_4_ + auVar4._4_4_ + auVar5._4_4_ +
                             auVar3._12_4_ + auVar4._12_4_ + auVar5._12_4_;
                  }
                  iVar32 = 0;
                  iVar34 = 0;
                  do {
                    cVar1 = (char)iVar16;
                    iVar32 = iVar32 + (local_b8[(longlong)iVar16 + 0x10] << (0xfU - cVar1 & 0x1f));
                    lVar21 = (longlong)iVar16;
                    iVar16 = iVar16 + 2;
                    iVar34 = iVar34 + (local_b8[lVar21 + 0x11] << (0xeU - cVar1 & 0x1f));
                  } while (iVar16 < 0xf);
                  if (iVar16 < 0x10) {
                    iVar10 = iVar10 + (local_b8[(longlong)iVar16 + 0x10] <<
                                      (0xfU - (char)iVar16 & 0x1f));
                  }
                  if (iVar34 + iVar32 + iVar10 < 0x8001) goto LAB_140001daa;
                  iVar10 = 4;
                  puVar25 = (undefined4 *)0x0;
                  puVar22 = (undefined4 *)0x0;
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
LAB_140002566:
      free(local_630);
      if (iVar10 == 0) {
        if (puVar22 != (undefined4 *)0x0) {
          pFVar11 = (FILE *)__acrt_iob_func(1);
          fwrite(puVar25,1,(size_t)puVar22,pFVar11);
        }
        free(puVar25);
      }
      else {
        if (iVar10 == 1) {
          pcVar37 = "ERR magic";
        }
        else {
          if (iVar10 != 2) {
            if (iVar10 == 3) {
              local_628 = 3;
              puts("ERR len");
            }
            else if (iVar10 == 4) {
              local_628 = 4;
              puts("ERR code");
            }
            else if (iVar10 == 5) {
              local_628 = 3;
              puts("ERR mem");
            }
            else {
              puts("ERR code");
            }
            goto LAB_140001541;
          }
          pcVar37 = "ERR trunc";
        }
        local_628 = 2;
        puts(pcVar37);
      }
      goto LAB_140001541;
    }
  }
LAB_140001563:
  puts("ERR mem");
LAB_140001541:
  FUN_140002690(local_38 ^ (ulonglong)auStack_668);
  return;
}

// ---- 0x140002690 FUN_140002690 (size=30) ----

void FUN_140002690(longlong param_1)

{
  if ((param_1 == DAT_140005000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140002940();
  return;
}

// ---- 0x1400026B0 FUN_1400026b0 (size=182) ----

void FUN_1400026b0(void)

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
  uVar5 = FUN_140002c4c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002c40();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002d8c();
    atexit(FUN_140002dd0);
    uVar7 = FUN_140002c44();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002c54();
      bVar2 = FUN_140002ca0();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002c40);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002c40();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002c64();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002c40();
      uVar5 = thunk_FUN_140002c40();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002cbc(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002770 FUN_140002770 (size=16) ----

undefined8 FUN_140002770(void)

{
  FUN_140002c84();
  return 0;
}

// ---- 0x140002780 FUN_140002780 (size=25) ----

void FUN_140002780(void)

{
  ulonglong uVar1;
  
  FUN_140002d20();
  uVar1 = FUN_140002c40();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x14000279C FUN_14000279c (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

int FUN_14000279c(void)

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
  uVar5 = FUN_140002984(1);
  if ((char)uVar5 == '\0') {
    FUN_140002cbc(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_140005080 != 1) {
      if (DAT_140005080 == 0) {
        DAT_140005080 = 1;
        iVar4 = _initterm_e(&DAT_1400041e8,&DAT_140004200);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041d0,&DAT_1400041e0);
        DAT_140005080 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002cac();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002a4c((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_140002cb4();
      if ((*plVar6 != 0) && (uVar7 = FUN_140002a4c((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_140001390(*puVar8,lVar1);
      bVar3 = FUN_140002ccc();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_140002908;
    }
  }
  FUN_140002cbc(7);
LAB_140002908:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002920 entry (size=18) ----

void entry(void)

{
  FUN_140002b88();
  FUN_14000279c();
  return;
}

// ---- 0x140002940 FUN_140002940 (size=8) ----

void FUN_140002940(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140002948 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140002976:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_140005088 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_140005088;
        pvVar1 = DAT_140005088;
      }
      DAT_140005088 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140002976;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002984 FUN_140002984 (size=58) ----

longlong FUN_140002984(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140005090 = 1;
  }
  FUN_140002e0c();
  cVar1 = FUN_140002c64();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002c64();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002c64();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400029C0 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_140005091 == '\0') {
    if (1 < param_1) {
      FUN_140002cbc(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_140005098 = 0xffffffffffffffff;
      uRam00000001400050a0 = 0xffffffffffffffff;
      _DAT_1400050a8 = 0xffffffffffffffff;
      _DAT_1400050b0 = 0xffffffffffffffff;
      uRam00000001400050b8 = 0xffffffffffffffff;
      _DAT_1400050c0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_140005098);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400050b0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_140005091 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002A4C FUN_140002a4c (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002ad9) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002a4c(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002ac2;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002ac2:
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

// ---- 0x140002AE4 __scrt_release_startup_lock (size=36) ----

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
    DAT_140005088 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002B08 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140005090 == '\0') || (param_2 == '\0')) {
    FUN_140002c64();
    FUN_140002c64();
  }
  return 1;
}

// ---- 0x140002B34 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_140005098 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140005098);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x140002B70 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002B88 FUN_140002b88 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002b88(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140005000 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140005000 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140005000 == 0x2b992ddfa232) {
      DAT_140005000 = 0x2b992ddfa233;
    }
  }
  _DAT_140005040 = ~DAT_140005000;
  return;
}

// ---- 0x140002C40 FUN_140002c40 (size=3) ----

undefined8 FUN_140002c40(void)

{
  return 0;
}

// ---- 0x140002C44 FUN_140002c44 (size=6) ----

undefined8 FUN_140002c44(void)

{
  return 1;
}

// ---- 0x140002C4C FUN_140002c4c (size=6) ----

undefined8 FUN_140002c4c(void)

{
  return 0x4000;
}

// ---- 0x140002C54 FUN_140002c54 (size=14) ----

void FUN_140002c54(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002c5b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050d0);
  return;
}

// ---- 0x140002C64 FUN_140002c64 (size=3) ----

undefined1 FUN_140002c64(void)

{
  return 1;
}

// ---- 0x140002C70 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002C74 FUN_140002c74 (size=8) ----

undefined * FUN_140002c74(void)

{
  return &DAT_1400050e0;
}

// ---- 0x140002C7C FUN_140002c7c (size=8) ----

undefined * FUN_140002c7c(void)

{
  return &DAT_1400050e8;
}

// ---- 0x140002C84 FUN_140002c84 (size=27) ----

void FUN_140002c84(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002c74();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002c7c();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002CA0 FUN_140002ca0 (size=12) ----

bool FUN_140002ca0(void)

{
  return DAT_14000504c == 0;
}

// ---- 0x140002CAC FUN_140002cac (size=8) ----

undefined * FUN_140002cac(void)

{
  return &DAT_140005108;
}

// ---- 0x140002CB4 FUN_140002cb4 (size=8) ----

undefined * FUN_140002cb4(void)

{
  return &DAT_140005100;
}

// ---- 0x140002CBC FUN_140002cbc (size=5) ----

void FUN_140002cbc(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002CCC FUN_140002ccc (size=82) ----

bool FUN_140002ccc(void)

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

// ---- 0x140002D20 FUN_140002d20 (size=14) ----

void FUN_140002d20(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002d27. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002d30);
  return;
}

// ---- 0x140002D30 FUN_140002d30 (size=90) ----

undefined8 FUN_140002d30(undefined8 *param_1)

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

// ---- 0x140002D8C FUN_140002d8c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002d8c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004778; puVar1 < &DAT_140004778; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002DD0 FUN_140002dd0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002dd0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004788; puVar1 < &DAT_140004788; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002E0C FUN_140002e0c (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002ef7) */
/* WARNING: Removing unreachable block (ram,0x000140002ee7) */
/* WARNING: Removing unreachable block (ram,0x000140002ec2) */
/* WARNING: Removing unreachable block (ram,0x000140002e46) */
/* WARNING: Removing unreachable block (ram,0x000140002e24) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002e0c(void)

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
    _DAT_140005058 = 0x8000;
    _DAT_140005060 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400050f4 = DAT_1400050f4 | 1;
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
      DAT_1400050f4 = DAT_1400050f4 | 2;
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
  DAT_140005050 = 1;
  DAT_140005054 = 2;
  uVar7 = DAT_140005068 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    DAT_140005050 = 2;
    DAT_140005054 = 6;
    uVar7 = DAT_140005068 & 0xffffffffffffffee;
  }
  DAT_140005068 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      DAT_140005050 = 3;
      uVar5 = DAT_140005054 | 8;
      uVar7 = DAT_140005068;
      if ((uVar11 & 0x20) != 0) {
        DAT_140005050 = 5;
        uVar5 = DAT_140005054 | 0x28;
        uVar7 = DAT_140005068 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140005054 = DAT_140005054 | 0x68;
          DAT_140005050 = 6;
          uVar5 = DAT_140005054;
          uVar7 = DAT_140005068 & 0xffffffffffffffd9;
        }
      }
      DAT_140005068 = uVar7;
      DAT_140005054 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140005068 = DAT_140005068 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_1400050f8 = uVar8 & 0x400ff;
        DAT_140005068 = DAT_140005068 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400050f8) {
          DAT_140005068 = DAT_140005068 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140005068 = DAT_140005068 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400030A8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005070 != 0;
}

// ---- 0x140003164 FUN_140003164 (size=29) ----

undefined8 FUN_140003164(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_140003184(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003184 FUN_140003184 (size=99) ----

void FUN_140003184(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_140002690(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140003200 __chkstk (size=78) ----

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

// ---- 0x140003270 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003270. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003296 FUN_140003296 (size=29) ----

void FUN_140003296(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400032B4 FUN_1400032b4 (size=23) ----

bool FUN_1400032b4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
