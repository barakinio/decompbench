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

- Program: `p03_crypt`
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p03_crypt / B4

## File
- binary: `p03_crypt.exe`
- sha256: `97bab5a42a1a426cf47abd1386fc829dfa4717649a8b1b41cb5598a669f94840`
- size: 16384 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2B70 (VA 0x140002B70)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x24BC | 0x2600 | 6.226 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0xF9E | 0x1000 | 4.181 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x110 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x1D4 | 0x200 | 3.610 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x30 | 0x200 | 0.662 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (8): `_set_fmode`, `fread`, `fwrite`, `puts`, `_fileno`, `__p__commode`, `_setmode`, `__acrt_iob_func`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `free`, `malloc`, `_set_new_mode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_set_app_type`, `_configure_narrow_argv`, `_seh_filter_exe`, `terminate`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_crt_atexit`, `__p___argc`, `_get_initial_narrow_environment`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_initialize_narrow_environment`, `__p___argv`, `_initialize_onexit_table`, `_register_onexit_function`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140005000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140004230, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

119 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004030 | .rdata | ascii | `4L` |
| 0x140004040 | .rdata | ascii | `VL` |
| 0x140004048 | .rdata | ascii | `nL` |
| 0x140004080 | .rdata | ascii | `RN` |
| 0x140004090 | .rdata | ascii | `<N` |
| 0x1400040A0 | .rdata | ascii | `4M` |
| 0x1400040B0 | .rdata | ascii | `$M` |
| 0x1400040B8 | .rdata | ascii | `HM` |
| 0x140004120 | .rdata | ascii | `bM` |
| 0x140004130 | .rdata | ascii | `rN` |
| 0x140004170 | .rdata | ascii | `bN` |
| 0x140004190 | .rdata | ascii | `hO` |
| 0x1400041B0 | .rdata | ascii | `\`4` |
| 0x1400041D0 | .rdata | ascii | `@4` |
| 0x14000423C | .rdata | ascii | `p+` |
| 0x140004250 | .rdata | ascii | ` 0` |
| 0x140004254 | .rdata | ascii | `@4` |
| 0x140004270 | .rdata | ascii | `0123456789abcdef` |
| 0x140004288 | .rdata | ascii | `ERR key` |
| 0x140004290 | .rdata | ascii | `ERR mem` |
| 0x140004298 | .rdata | ascii | `ERR len` |
| 0x1400042A0 | .rdata | ascii | `enc` |
| 0x1400042A4 | .rdata | ascii | `dec` |
| 0x1400042A8 | .rdata | ascii | `pow` |
| 0x1400042B0 | .rdata | ascii | `ERR hex` |
| 0x1400042B8 | .rdata | ascii | `ERR usage` |
| 0x140004350 | .rdata | ascii | `0B` |
| 0x1400044A0 | .rdata | ascii | `K-` |
| 0x1400044AC | .rdata | ascii | `&2` |
| 0x1400044B0 | .rdata | ascii | `v2` |
| 0x140004864 | .rdata | ascii | `!(` |
| 0x140004884 | .rdata | ascii | `LH` |
| 0x140004894 | .rdata | ascii | `LH` |
| 0x1400048D4 | .rdata | ascii | `N+` |
| 0x1400048D8 | .rdata | ascii | `\`+` |
| 0x140004900 | .rdata | ascii | `--` |
| 0x140004908 | .rdata | ascii | `--` |
| 0x140004958 | .rdata | ascii | `HL` |
| 0x140004960 | .rdata | ascii | `@J` |
| 0x140004970 | .rdata | ascii | `@@` |
| 0x140004974 | .rdata | ascii | `HK` |
| 0x140004984 | .rdata | ascii | `HA` |
| 0x140004988 | .rdata | ascii | `hJ` |
| 0x140004998 | .rdata | ascii | `h@` |
| 0x1400049BC | .rdata | ascii | `&O` |
| 0x1400049D0 | .rdata | ascii | `FO` |
| 0x1400049E4 | .rdata | ascii | `rO` |
| 0x140004A30 | .rdata | ascii | `4L` |
| 0x140004A40 | .rdata | ascii | `VL` |
| 0x140004A48 | .rdata | ascii | `nL` |
| 0x140004A80 | .rdata | ascii | `RN` |
| 0x140004A90 | .rdata | ascii | `<N` |
| 0x140004AA0 | .rdata | ascii | `4M` |
| 0x140004AB0 | .rdata | ascii | `$M` |
| 0x140004AB8 | .rdata | ascii | `HM` |
| 0x140004B20 | .rdata | ascii | `bM` |
| 0x140004B30 | .rdata | ascii | `rN` |
| 0x140004B70 | .rdata | ascii | `bN` |
| 0x140004B90 | .rdata | ascii | `hO` |
| 0x140004BA2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004BBC | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004BD2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004BE8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004C02 | .rdata | ascii | `InitializeSListHead` |
| 0x140004C18 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004C36 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004C48 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004C58 | .rdata | ascii | `__C_specific_handler` |
| 0x140004C70 | .rdata | ascii | `__current_exception` |
| 0x140004C86 | .rdata | ascii | `__current_exception_context` |
| 0x140004CA2 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004CB6 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004CC8 | .rdata | ascii | `realloc` |
| 0x140004CD2 | .rdata | ascii | `puts` |
| 0x140004CDA | .rdata | ascii | `_setmode` |
| 0x140004CE6 | .rdata | ascii | `_fileno` |
| 0x140004CF0 | .rdata | ascii | `fwrite` |
| 0x140004CFA | .rdata | ascii | `free` |
| 0x140004D02 | .rdata | ascii | `fread` |
| 0x140004D0A | .rdata | ascii | `malloc` |
| 0x140004D14 | .rdata | ascii | `_seh_filter_exe` |
| 0x140004D22 | .rdata | utf16 | `eB` |
| 0x140004D26 | .rdata | ascii | `_set_app_type` |
| 0x140004D36 | .rdata | ascii | `__setusermatherr` |
| 0x140004D4A | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004D64 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004D86 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004DA4 | .rdata | utf16 | `t6` |
| 0x140004DA8 | .rdata | ascii | `_initterm` |
| 0x140004DB0 | .rdata | utf16 | `m7` |
| 0x140004DB4 | .rdata | ascii | `_initterm_e` |
| 0x140004DBE | .rdata | utf16 | `eU` |
| 0x140004DC2 | .rdata | ascii | `exit` |
| 0x140004DCA | .rdata | ascii | `_exit` |
| 0x140004DCE | .rdata | utf16 | `tT` |
| 0x140004DD2 | .rdata | ascii | `_set_fmode` |
| 0x140004DE0 | .rdata | ascii | `__p___argc` |
| 0x140004DEE | .rdata | ascii | `__p___argv` |
| 0x140004DFC | .rdata | ascii | `_cexit` |
| 0x140004E06 | .rdata | ascii | `_c_exit` |
| 0x140004E0C | .rdata | utf16 | `t=` |
| 0x140004E10 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004E3E | .rdata | ascii | `_configthreadlocale` |
| 0x140004E54 | .rdata | ascii | `_set_new_mode` |
| 0x140004E64 | .rdata | ascii | `__p__commode` |
| 0x140004E74 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004E90 | .rdata | ascii | `_register_onexit_function` |
| 0x140004EAC | .rdata | ascii | `_crt_atexit` |
| 0x140004EB6 | .rdata | utf16 | `tg` |
| 0x140004EBA | .rdata | ascii | `terminate` |
| 0x140004EC4 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004EE4 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004F04 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004F26 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004F46 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004F6A | .rdata | ascii | `strlen` |
| 0x140004F72 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004F96 | .rdata | ascii | `memcpy` |
| 0x140005041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  a04b0000 00000000 ba4b0000 00000000
140004010  d04b0000 00000000 e64b0000 00000000
140004020  004c0000 00000000 164c0000 00000000
140004030  344c0000 00000000 00000000 00000000
140004040  564c0000 00000000 6e4c0000 00000000
140004050  844c0000 00000000 944f0000 00000000
140004060  00000000 00000000 c64c0000 00000000
140004070  f84c0000 00000000 084d0000 00000000
140004080  524e0000 00000000 00000000 00000000
140004090  3c4e0000 00000000 00000000 00000000
1400040A0  344d0000 00000000 00000000 00000000
1400040B0  244d0000 00000000 484d0000 00000000
1400040C0  124d0000 00000000 b84e0000 00000000
1400040D0  a64d0000 00000000 b24d0000 00000000
1400040E0  c04d0000 00000000 c84d0000 00000000
1400040F0  aa4e0000 00000000 de4d0000 00000000
140004100  844d0000 00000000 fa4d0000 00000000
140004110  044e0000 00000000 0e4e0000 00000000
140004120  624d0000 00000000 ec4d0000 00000000
140004130  724e0000 00000000 8e4e0000 00000000
140004140  00000000 00000000 d04d0000 00000000
140004150  004d0000 00000000 ee4c0000 00000000
140004160  d04c0000 00000000 e44c0000 00000000
140004170  624e0000 00000000 d84c0000 00000000
140004180  b44c0000 00000000 00000000 00000000
140004190  684f0000 00000000 00000000 00000000
1400041A0  c02e0040 01000000 c02e0040 01000000
1400041B0  60340040 01000000 80340040 01000000
1400041C0  80340040 01000000 00000000 00000000
1400041D0  40340040 01000000 00000000 00000000
1400041E0  d0290040 01000000 00000000 00000000
1400041F0  00000000 00000000 00290040 01000000
140004200  c0290040 01000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  00290000 c0290000 d0290000 702b0000
140004240  902b0000 902e0000 c02e0000 802f0000
140004250  20300000 40340000 00000000 00000000
140004260  ffffffff ffffffff ffffffff ffffffff
140004270  30313233 34353637 38396162 63646566
140004280  00000000 00000000 45525220 6b657900
140004290  45525220 6d656d00 45525220 6c656e00
1400042A0  656e6300 64656300 706f7700 00000000
1400042B0  45525220 68657800 45525220 75736167
1400042C0  65000000 00000000 00000000 00000000
1400042D0  40010000 00000000 00000000 00000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00500040 01000000
140004330  00000000 00000000 00000000 00000000
140004340  a0410040 01000000 b0410040 01000000
140004350  30420040 01000000 0a000000 00000000
140004360  00750100 00000000 00000000 00000000
140004370  00000000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  80440040 01000000 00000000 00000000
1400043E0  00000000 00000000 a8410040 01000000
1400043F0  b8410040 01000000 c0410040 01000000
140004400  c8410040 01000000 d0410040 01000000
140004410  00000000 00000000 00000000 00000000
140004420  00000000 00000000 00000000 00000000
140004430  00000000 00000000 00000000 00000000
140004440  00000000 00000000 00000000 00000000
140004450  00000000 00000000 00000000 00000000
140004460  00000000 00000000 00000000 00000000
140004470  00000000 00000000 00000000 00000000
140004480  18000000 03800380 98440000 20000000
140004490  b8440000 20000000 a52b0000 bb2b0000
1400044A0  4b2d0000 b5310000 c4310000 26320000
1400044B0  76320000 cb320000 00100000 d0180000
1400044C0  00290000 100a0000 ac330000 83000000
1400044D0  86340000 36000000 00000000 00000000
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
140004790  01050200 05340100 19220900 14a20df0
1400047A0  0be009d0 07c00570 04600330 02500000
1400047B0  ac330000 40000000 010b0600 0b3207e0
1400047C0  05700460 03500230 19200600 12011300
1400047D0  06c00460 03300250 ac330000 80000000
1400047E0  211f0600 1ff41200 17e41b00 08741800
1400047F0  a0190000 371a0000 c8470000 21000000
140004800  a0190000 371a0000 c8470000 21000600
140004810  00f41200 00e41b00 00741800 a0190000
140004820  371a0000 c8470000 21080200 08d41a00
140004830  151b0000 571b0000 0c480000 21000000
140004840  151b0000 571b0000 0c480000 191e0500
140004850  10011200 04700330 02500000 ac330000
140004860  78000000 21280a00 28f41000 20e41100
140004870  18d41900 10c41800 08641600 a0220000
140004880  de230000 4c480000 21000000 a0220000
140004890  de230000 4c480000 01000000 01060200
1400048A0  06320230 01040100 04420000 090f0600
1400048B0  0f640900 0f340800 0f520b70 10330000
1400048C0  02000000 152a0000 1a2b0000 86340000
1400048D0  1a2b0000 4e2b0000 602b0000 86340000
1400048E0  1a2b0000 01060200 06320250 09040100
1400048F0  04220000 10330000 01000000 a32c0000
140004900  2d2d0000 a4340000 2d2d0000 01020100
140004910  02500000 010d0400 0d340a00 0d520650
140004920  010a0400 0a340600 0a320670 01140800
140004930  14640700 14540600 14340500 14121070
140004940  01000000 00000000 01000000 004a0000
140004950  00000000 00000000 484c0000 00400000
140004960  404a0000 00000000 00000000 a24c0000
140004970  40400000 484b0000 00000000 00000000
140004980  c44e0000 48410000 684a0000 00000000
140004990  00000000 e44e0000 68400000 b04a0000
1400049A0  00000000 00000000 044f0000 b0400000
1400049B0  a04a0000 00000000 00000000 264f0000
1400049C0  a0400000 904a0000 00000000 00000000
1400049D0  464f0000 90400000 904b0000 00000000
1400049E0  00000000 724f0000 90410000 00000000
1400049F0  00000000 00000000 00000000 00000000
140004A00  a04b0000 00000000 ba4b0000 00000000
140004A10  d04b0000 00000000 e64b0000 00000000
140004A20  004c0000 00000000 164c0000 00000000
140004A30  344c0000 00000000 00000000 00000000
140004A40  564c0000 00000000 6e4c0000 00000000
140004A50  844c0000 00000000 944f0000 00000000
140004A60  00000000 00000000 c64c0000 00000000
140004A70  f84c0000 00000000 084d0000 00000000
140004A80  524e0000 00000000 00000000 00000000
140004A90  3c4e0000 00000000 00000000 00000000
140004AA0  344d0000 00000000 00000000 00000000
140004AB0  244d0000 00000000 484d0000 00000000
140004AC0  124d0000 00000000 b84e0000 00000000
140004AD0  a64d0000 00000000 b24d0000 00000000
140004AE0  c04d0000 00000000 c84d0000 00000000
140004AF0  aa4e0000 00000000 de4d0000 00000000
140004B00  844d0000 00000000 fa4d0000 00000000
140004B10  044e0000 00000000 0e4e0000 00000000
140004B20  624d0000 00000000 ec4d0000 00000000
140004B30  724e0000 00000000 8e4e0000 00000000
140004B40  00000000 00000000 d04d0000 00000000
140004B50  004d0000 00000000 ee4c0000 00000000
140004B60  d04c0000 00000000 e44c0000 00000000
140004B70  624e0000 00000000 d84c0000 00000000
140004B80  b44c0000 00000000 00000000 00000000
140004B90  684f0000 00000000 00000000 00000000
140004BA0  80045175 65727950 6572666f 726d616e
140004BB0  6365436f 756e7465 72004102 47657443
140004BC0  75727265 6e745072 6f636573 73496400
140004BD0  45024765 74437572 72656e74 54687265
140004BE0  61644964 00001903 47657453 79737465
140004BF0  6d54696d 65417346 696c6554 696d6500
140004C00  9903496e 69746961 6c697a65 534c6973
140004C10  74486561 6400b705 53657455 6e68616e
140004C20  646c6564 45786365 7074696f 6e46696c
140004C30  74657200 a4024765 744d6f64 756c6548
140004C40  616e646c 65570000 4b45524e 454c3332
140004C50  2e646c6c 00000800 5f5f435f 73706563
140004C60  69666963 5f68616e 646c6572 00001b00
140004C70  5f5f6375 7272656e 745f6578 63657074
140004C80  696f6e00 1c005f5f 63757272 656e745f
140004C90  65786365 7074696f 6e5f636f 6e746578
140004CA0  74005643 52554e54 494d4531 34302e64
140004CB0  6c6c0000 00005f5f 61637274 5f696f62
140004CC0  5f66756e 63001a00 7265616c 6c6f6300
140004CD0  93007075 74730000 57005f73 65746d6f
140004CE0  64650000 26005f66 696c656e 6f008a00
140004CF0  66777269 74650000 18006672 65650000
140004D00  83006672 65616400 19006d61 6c6c6f63
140004D10  00004000 5f736568 5f66696c 7465725f
140004D20  65786500 42005f73 65745f61 70705f74
140004D30  79706500 09005f5f 73657475 7365726d
140004D40  61746865 72720000 18005f63 6f6e6669
140004D50  67757265 5f6e6172 726f775f 61726776
140004D60  00003300 5f696e69 7469616c 697a655f
140004D70  6e617272 6f775f65 6e766972 6f6e6d65
140004D80  6e740000 28005f67 65745f69 6e697469
140004D90  616c5f6e 6172726f 775f656e 7669726f
140004DA0  6e6d656e 74003600 5f696e69 74746572
140004DB0  6d003700 5f696e69 74746572 6d5f6500
140004DC0  55006578 69740000 23005f65 78697400
140004DD0  54005f73 65745f66 6d6f6465 00000400
140004DE0  5f5f705f 5f5f6172 67630000 05005f5f
140004DF0  705f5f5f 61726776 00001600 5f636578
140004E00  69740000 15005f63 5f657869 74003d00
140004E10  5f726567 69737465 725f7468 72656164
140004E20  5f6c6f63 616c5f65 78655f61 74657869
140004E30  745f6361 6c6c6261 636b0000 08005f63
140004E40  6f6e6669 67746872 6561646c 6f63616c
140004E50  65001600 5f736574 5f6e6577 5f6d6f64
140004E60  65000100 5f5f705f 5f636f6d 6d6f6465
140004E70  00003400 5f696e69 7469616c 697a655f
140004E80  6f6e6578 69745f74 61626c65 00003c00
140004E90  5f726567 69737465 725f6f6e 65786974
140004EA0  5f66756e 6374696f 6e001e00 5f637274
140004EB0  5f617465 78697400 67007465 726d696e
140004EC0  61746500 6170692d 6d732d77 696e2d63
140004ED0  72742d73 7464696f 2d6c312d 312d302e
140004EE0  646c6c00 6170692d 6d732d77 696e2d63
140004EF0  72742d68 6561702d 6c312d31 2d302e64
140004F00  6c6c0000 6170692d 6d732d77 696e2d63
140004F10  72742d72 756e7469 6d652d6c 312d312d
140004F20  302e646c 6c006170 692d6d73 2d77696e
140004F30  2d637274 2d6d6174 682d6c31 2d312d30
140004F40  2e646c6c 00006170 692d6d73 2d77696e
140004F50  2d637274 2d6c6f63 616c652d 6c312d31
140004F60  2d302e64 6c6c0000 8b007374 726c656e
140004F70  00006170 692d6d73 2d77696e 2d637274
140004F80  2d737472 696e672d 6c312d31 2d302e64
140004F90  6c6c 00003c00 6d656d63 70790000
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
140004348 -> 1400041B0 "`4"  30420040 01000000
140004408 -> 1400041D0 "@4"  00000000 00000000
~~~

---

## CLI contract

# p03_crypt — CLI contract

    p03_crypt enc <keyhex>
    p03_crypt dec <keyhex>
    p03_crypt pow <basehex> <exphex>

Arguments after the mode are hexadecimal integers. `enc` and `dec` read and
write binary streams. `pow` prints one lowercase hexadecimal integer on a line.

Exit 0 on success, 2 for `ERR usage`, `ERR key` or `ERR hex`, and 3 for
`ERR len` or `ERR mem`. Errors go to stdout.

Example: `p03_crypt pow 2 a` prints `400` and exits 0.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p03_crypt
 * variant: B4
 * binary_sha256: 97bab5a42a1a426cf47abd1386fc829dfa4717649a8b1b41cb5598a669f94840
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=823) ----

void FUN_140001000(longlong param_1,uint *param_2)

{
  uint uVar1;
  ulonglong uVar2;
  
  uVar2 = (param_1 + 0x9e3779b97f4a7c15U >> 0x1e ^ param_1 + 0x9e3779b97f4a7c15U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  *param_2 = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x3c6ef372fe94f82aU >> 0x1e ^ param_1 + 0x3c6ef372fe94f82aU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[1] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xdaa66d2c7ddf743fU >> 0x1e ^ param_1 + 0xdaa66d2c7ddf743fU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[2] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x78dde6e5fd29f054U >> 0x1e ^ param_1 + 0x78dde6e5fd29f054U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[3] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x1715609f7c746c69U >> 0x1e ^ param_1 + 0x1715609f7c746c69U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[4] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xb54cda58fbbee87eU >> 0x1e ^ param_1 + 0xb54cda58fbbee87eU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[5] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x538454127b096493U >> 0x1e ^ param_1 + 0x538454127b096493U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[6] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xf1bbcdcbfa53e0a8U >> 0x1e ^ param_1 + 0xf1bbcdcbfa53e0a8U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[7] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x8ff34785799e5cbdU >> 0x1e ^ param_1 + 0x8ff34785799e5cbdU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[8] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x2e2ac13ef8e8d8d2U >> 0x1e ^ param_1 + 0x2e2ac13ef8e8d8d2U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[9] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xcc623af8783354e7U >> 0x1e ^ param_1 + 0xcc623af8783354e7U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[10] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x6a99b4b1f77dd0fcU >> 0x1e ^ param_1 + 0x6a99b4b1f77dd0fcU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xb] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x8d12e6b76c84d11U >> 0x1e ^ param_1 + 0x8d12e6b76c84d11U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xc] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xa708a824f612c926U >> 0x1e ^ param_1 + 0xa708a824f612c926U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xd] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x454021de755d453bU >> 0x1e ^ param_1 + 0x454021de755d453bU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xe] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xe3779b97f4a7c150U >> 0x1e ^ param_1 + 0xe3779b97f4a7c150U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xf] = uVar1 >> 0x1f ^ uVar1;
  return;
}

// ---- 0x140001340 FUN_140001340 (size=1366) ----

void FUN_140001340(uint *param_1,uint *param_2,uint *param_3)

{
  uint *puVar1;
  ulonglong uVar2;
  byte bVar3;
  int iVar4;
  ulonglong uVar5;
  uint uVar6;
  uint uVar7;
  ulonglong uVar8;
  uint uVar9;
  uint uVar10;
  ulonglong uVar11;
  uint uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  uint uVar15;
  uint uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  ulonglong local_98;
  undefined8 local_90;
  ulonglong local_88;
  undefined8 local_80;
  uint local_78 [4];
  undefined8 local_68;
  undefined8 local_60;
  ulonglong local_58;
  
  local_58 = DAT_140005000 ^ (ulonglong)&local_98;
  uVar8 = (ulonglong)*param_3;
  uVar18 = (ulonglong)param_3[1];
  uVar5 = (ulonglong)*param_2;
  uVar14 = (ulonglong)param_3[2];
  uVar19 = (ulonglong)param_3[3];
  local_68 = 0;
  local_78[0] = (uint)(uVar8 * uVar5);
  local_68._0_4_ = 0;
  uVar11 = uVar18 * uVar5 + (uVar8 * uVar5 >> 0x20);
  local_60 = 0;
  local_78[1] = (uint)uVar11;
  uVar6 = 4;
  uVar13 = param_3[2] * uVar5 + (uVar11 >> 0x20);
  local_78[2] = (uint)uVar13;
  uVar17 = uVar19 * uVar5 + (uVar13 >> 0x20);
  local_78[3] = (uint)uVar17;
  uVar5 = uVar17 >> 0x20;
  if (uVar5 != 0) {
    do {
      if (7 < uVar6) break;
      uVar11 = (ulonglong)uVar6;
      uVar6 = uVar6 + 1;
      uVar5 = uVar5 + local_78[uVar11];
      local_78[uVar11] = (uint)uVar5;
      uVar5 = uVar5 >> 0x20;
    } while (uVar5 != 0);
    uVar17 = (ulonglong)local_78[3];
    uVar13 = (ulonglong)local_78[2];
    uVar11 = (ulonglong)local_78[1];
  }
  uVar2 = (ulonglong)param_2[1];
  uVar5 = uVar8 * uVar2 + (uVar11 & 0xffffffff);
  local_78[1] = (int)uVar5;
  uVar11 = uVar18 * uVar2 + (uVar5 >> 0x20) + (uVar13 & 0xffffffff);
  local_78[2] = (int)uVar11;
  uVar13 = (uVar17 & 0xffffffff) + uVar14 * uVar2 + (uVar11 >> 0x20);
  local_78[3] = (int)uVar13;
  uVar6 = 5;
  uVar17 = (ulonglong)(uint)local_68 + uVar19 * uVar2 + (uVar13 >> 0x20);
  local_68 = CONCAT44(local_68._4_4_,(int)uVar17);
  uVar5 = uVar17 >> 0x20;
  if (uVar5 != 0) {
    do {
      if (7 < uVar6) break;
      uVar2 = (ulonglong)uVar6;
      uVar6 = uVar6 + 1;
      uVar5 = uVar5 + local_78[uVar2];
      local_78[uVar2] = (uint)uVar5;
      uVar5 = uVar5 >> 0x20;
    } while (uVar5 != 0);
    uVar17 = uVar17 & 0xffffffff;
    uVar13 = uVar13 & 0xffffffff;
    uVar11 = uVar11 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[2];
  uVar5 = uVar8 * uVar2 + (uVar11 & 0xffffffff);
  local_78[2] = (int)uVar5;
  uVar13 = (uVar13 & 0xffffffff) + uVar18 * uVar2 + (uVar5 >> 0x20);
  local_78[3] = (int)uVar13;
  uVar17 = (uVar17 & 0xffffffff) + uVar14 * uVar2 + (uVar13 >> 0x20);
  uVar6 = 6;
  uVar11 = (ulonglong)local_68._4_4_ + uVar19 * uVar2 + (uVar17 >> 0x20);
  local_68 = CONCAT44((int)uVar11,(int)uVar17);
  uVar5 = uVar11 >> 0x20;
  if (uVar5 != 0) {
    do {
      if (7 < uVar6) break;
      uVar2 = (ulonglong)uVar6;
      uVar6 = uVar6 + 1;
      uVar5 = uVar5 + local_78[uVar2];
      local_78[uVar2] = (uint)uVar5;
      uVar5 = uVar5 >> 0x20;
    } while (uVar5 != 0);
    uVar11 = uVar11 & 0xffffffff;
    uVar17 = uVar17 & 0xffffffff;
    uVar13 = uVar13 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[3];
  uVar5 = (uVar13 & 0xffffffff) + uVar8 * uVar2;
  local_78[3] = (int)uVar5;
  uVar8 = uVar2 * uVar18 + (uVar5 >> 0x20) + (uVar17 & 0xffffffff);
  uVar5 = (uVar11 & 0xffffffff) + (uVar8 >> 0x20) + uVar14 * uVar2;
  local_68 = CONCAT44((int)uVar5,(int)uVar8);
  uVar5 = (uVar5 >> 0x20) + uVar19 * uVar2 + (local_60 & 0xffffffff);
  local_60 = CONCAT44(local_60._4_4_,(int)uVar5);
  for (uVar6 = 7; (uVar5 >> 0x20 != 0 && (uVar6 < 8)); uVar6 = uVar6 + 1) {
    uVar5 = (uVar5 >> 0x20) + (ulonglong)local_78[uVar6];
    local_78[uVar6] = (uint)uVar5;
  }
  uVar14 = 0;
  local_90 = 0;
  uVar6 = 0;
  local_98 = 0;
  uVar5 = uVar14;
  do {
    uVar8 = uVar5 >> 5;
    bVar3 = (byte)uVar5 & 0x1f;
    uVar7 = (int)uVar5 + 1;
    uVar5 = (ulonglong)uVar7;
    puVar1 = (uint *)((longlong)&local_98 + uVar8 * 4);
    *puVar1 = *puVar1 | (local_78[uVar8] >> bVar3 & 1) << bVar3;
  } while (uVar7 < 0x7f);
  local_80 = 0;
  local_88 = 0;
  uVar5 = uVar14;
  do {
    uVar7 = (int)uVar5 + 0x7f;
    puVar1 = (uint *)((longlong)&local_88 + (uVar5 >> 5) * 4);
    uVar9 = (int)uVar5 + 1;
    *puVar1 = *puVar1 | (local_78[uVar7 >> 5] >> ((byte)uVar7 & 0x1f) & 1) << ((byte)uVar5 & 0x1f);
    uVar5 = (ulonglong)uVar9;
  } while (uVar9 < 0x7f);
  uVar5 = (local_88 & 0xffffffff) + (local_98 & 0xffffffff);
  uVar9 = local_60._4_4_ >> 0x1e;
  uVar8 = (uVar5 >> 0x20) + (local_88 >> 0x20) + (local_98 >> 0x20);
  uVar11 = (uVar8 >> 0x20) + (local_80 & 0xffffffff) + (local_90 & 0xffffffff);
  uVar7 = (int)(uVar11 >> 0x20) + local_80._4_4_ + local_90._4_4_;
  while (iVar4 = (int)uVar7 >> 0x1f, -iVar4 != 0) {
    uVar7 = uVar7 & 0x7fffffff;
    uVar13 = (uVar5 & 0xffffffff) + (ulonglong)(uint)-iVar4;
    uVar5 = uVar13 & 0xffffffff;
    if ((int)(uVar13 >> 0x20) != 0) {
      uVar13 = (uVar13 >> 0x20) + (uVar8 & 0xffffffff);
      uVar8 = uVar13 & 0xffffffff;
      if ((int)(uVar13 >> 0x20) != 0) {
        uVar13 = (uVar13 >> 0x20) + (uVar11 & 0xffffffff);
        uVar11 = uVar13 & 0xffffffff;
        iVar4 = (int)(uVar13 >> 0x20);
        if (iVar4 != 0) {
          uVar7 = uVar7 + iVar4;
        }
      }
    }
  }
  if (((((int)uVar5 == -1) && ((int)uVar8 == -1)) && ((int)uVar11 == -1)) && (uVar7 == 0x7fffffff))
  {
    uVar5 = uVar14;
    uVar8 = uVar14;
    uVar11 = uVar14;
    uVar7 = uVar6;
  }
  uVar10 = (uint)uVar5;
  uVar12 = (uint)uVar8;
  uVar15 = (uint)uVar11;
  if (uVar9 != 0) {
    uVar5 = (uVar5 & 0xffffffff) + (ulonglong)uVar9;
    uVar14 = (uVar8 & 0xffffffff) + (uVar5 >> 0x20);
    uVar8 = (uVar11 & 0xffffffff) + (uVar14 >> 0x20);
    uVar7 = (int)(uVar8 >> 0x20) + uVar7;
    while (iVar4 = (int)uVar7 >> 0x1f, -iVar4 != 0) {
      uVar7 = uVar7 & 0x7fffffff;
      uVar11 = (uVar5 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar5 = uVar11 & 0xffffffff;
      if ((int)(uVar11 >> 0x20) != 0) {
        uVar11 = (uVar11 >> 0x20) + (uVar14 & 0xffffffff);
        uVar14 = uVar11 & 0xffffffff;
        if ((int)(uVar11 >> 0x20) != 0) {
          uVar11 = (uVar11 >> 0x20) + (uVar8 & 0xffffffff);
          uVar8 = uVar11 & 0xffffffff;
          iVar4 = (int)(uVar11 >> 0x20);
          if (iVar4 != 0) {
            uVar7 = uVar7 + iVar4;
          }
        }
      }
    }
    uVar15 = (uint)uVar8;
    uVar12 = (uint)uVar14;
    uVar10 = (uint)uVar5;
    uVar16 = 0;
    if (((uVar10 == 0xffffffff) && (uVar12 == 0xffffffff)) &&
       ((uVar15 == 0xffffffff && (uVar7 == 0x7fffffff)))) {
      uVar7 = uVar6;
      uVar10 = 0;
      uVar12 = uVar16;
      uVar15 = uVar16;
    }
    uVar5 = (ulonglong)uVar10 + (ulonglong)uVar9;
    uVar14 = (ulonglong)uVar12 + (uVar5 >> 0x20);
    uVar8 = (ulonglong)uVar15 + (uVar14 >> 0x20);
    uVar7 = (int)(uVar8 >> 0x20) + uVar7;
    while (iVar4 = (int)uVar7 >> 0x1f, -iVar4 != 0) {
      uVar7 = uVar7 & 0x7fffffff;
      uVar11 = (uVar5 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar5 = uVar11 & 0xffffffff;
      if ((int)(uVar11 >> 0x20) != 0) {
        uVar11 = (uVar11 >> 0x20) + (uVar14 & 0xffffffff);
        uVar14 = uVar11 & 0xffffffff;
        if ((int)(uVar11 >> 0x20) != 0) {
          uVar11 = (uVar11 >> 0x20) + (uVar8 & 0xffffffff);
          uVar8 = uVar11 & 0xffffffff;
          iVar4 = (int)(uVar11 >> 0x20);
          if (iVar4 != 0) {
            uVar7 = uVar7 + iVar4;
          }
        }
      }
    }
    uVar15 = (uint)uVar8;
    uVar12 = (uint)uVar14;
    uVar10 = (uint)uVar5;
    if (((uVar10 == 0xffffffff) && (uVar12 == 0xffffffff)) &&
       ((uVar15 == 0xffffffff && (uVar7 == 0x7fffffff)))) {
      uVar7 = uVar6;
      uVar10 = uVar16;
      uVar12 = uVar16;
      uVar15 = 0;
    }
  }
  *param_1 = uVar10;
  param_1[1] = uVar12;
  param_1[2] = uVar15;
  param_1[3] = uVar7;
  FUN_1400028e0(local_58 ^ (ulonglong)&local_98);
  return;
}

// ---- 0x1400018A0 FUN_1400018a0 (size=250) ----

undefined8 FUN_1400018a0(char *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  size_t sVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  uint uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  
  sVar4 = strlen(param_1);
  if (0x1f < sVar4 - 1) {
    return 0;
  }
  uVar5 = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[0] = 0;
  param_2[1] = 0;
  uVar6 = uVar5;
  uVar8 = uVar5;
  uVar9 = uVar5;
  uVar10 = uVar5;
  if (sVar4 != 0) {
    while( true ) {
      bVar1 = param_1[uVar5];
      if (bVar1 - 0x30 < 10) {
        uVar2 = bVar1 - 0x30;
      }
      else if (bVar1 - 0x61 < 6) {
        uVar2 = bVar1 - 0x57;
      }
      else {
        if (5 < bVar1 - 0x41) {
          return 0;
        }
        uVar2 = bVar1 - 0x37;
      }
      if ((int)uVar2 < 0) {
        return 0;
      }
      uVar2 = (uint)uVar8 << 4 | uVar2;
      uVar11 = (uint)uVar9 << 4 | (uint)uVar8 >> 0x1c;
      uVar7 = (uint)uVar10 << 4 | (uint)uVar9 >> 0x1c;
      uVar3 = (uint)uVar6 << 4 | (uint)uVar10 >> 0x1c;
      *param_2 = uVar2;
      param_2[1] = uVar11;
      param_2[2] = uVar7;
      param_2[3] = uVar3;
      if (0xfffffff < (uint)uVar6) {
        return 0;
      }
      uVar5 = uVar5 + 1;
      if (sVar4 <= uVar5) break;
      uVar6 = (ulonglong)uVar3;
      uVar8 = (ulonglong)uVar2;
      uVar9 = (ulonglong)uVar11;
      uVar10 = (ulonglong)uVar7;
    }
    if ((int)uVar3 < 0) {
      return 0;
    }
  }
  return 1;
}

// ---- 0x1400019A0 FUN_1400019a0 (size=2298) ----

void FUN_1400019a0(int param_1,char *param_2)

{
  byte *pbVar1;
  undefined3 uVar2;
  byte bVar3;
  size_t sVar4;
  void *_Memory;
  void *_Memory_00;
  FILE *pFVar5;
  size_t sVar6;
  void *_Str;
  ulonglong uVar7;
  int iVar8;
  uint uVar9;
  char *_Str_00;
  ulonglong uVar10;
  byte bVar11;
  uint uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  size_t sVar15;
  byte bVar16;
  byte bVar17;
  byte bVar18;
  ulonglong uVar19;
  uint uVar20;
  undefined1 auStack_b8 [32];
  byte local_98;
  int local_94;
  void *local_90;
  ulonglong local_88;
  uint local_78;
  uint local_74;
  uint local_70;
  uint local_6c;
  uint local_68;
  uint local_64;
  uint local_60;
  uint local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  ulonglong local_38;
  
  local_38 = DAT_140005000 ^ (ulonglong)auStack_b8;
  local_94 = param_1;
  sVar4 = strlen(param_2);
  if (0xf < sVar4 - 1) {
LAB_140002283:
    puts("ERR key");
    goto LAB_140001afc;
  }
  uVar19 = 0;
  uVar13 = 0;
  if (sVar4 != 0) {
    do {
      bVar18 = param_2[uVar13];
      if (bVar18 - 0x30 < 10) {
        iVar8 = bVar18 - 0x30;
      }
      else if (bVar18 - 0x61 < 6) {
        iVar8 = bVar18 - 0x57;
      }
      else {
        if (5 < bVar18 - 0x41) goto LAB_140002283;
        iVar8 = bVar18 - 0x37;
      }
      if (iVar8 < 0) goto LAB_140002283;
      uVar13 = uVar13 + 1;
      uVar19 = uVar19 << 4 | (longlong)iVar8;
    } while (uVar13 < sVar4);
  }
  sVar4 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory == (void *)0x0) {
LAB_140001b43:
    _Str_00 = "ERR mem";
  }
  else {
    sVar15 = 0;
    do {
      _Memory_00 = _Memory;
      if (sVar15 == sVar4) {
        sVar4 = sVar4 * 2;
        _Memory_00 = realloc(_Memory,sVar4);
        if (_Memory_00 == (void *)0x0) goto LAB_140001b3a;
      }
      pFVar5 = (FILE *)__acrt_iob_func(0);
      sVar6 = fread((void *)((longlong)_Memory_00 + sVar15),1,sVar4 - sVar15,pFVar5);
      sVar15 = sVar15 + sVar6;
      _Memory = _Memory_00;
    } while (sVar6 != 0);
    if (_Memory_00 == (void *)0x0) goto LAB_140001b43;
    if ((param_1 == 0) || ((sVar15 & 7) == 0)) {
      uVar14 = sVar15 + 7 & 0xfffffffffffffff8;
      uVar13 = uVar14;
      if (uVar14 == 0) {
        uVar13 = 1;
      }
      local_88 = uVar14;
      _Str = malloc(uVar13);
      local_90 = _Str;
      if (_Str != (void *)0x0) {
        uVar13 = 0;
        if (uVar14 != 0) {
          do {
            pbVar1 = (byte *)((longlong)_Memory_00 + uVar13);
            if (uVar13 < sVar15) {
              local_98 = *pbVar1;
            }
            else {
              local_98 = 0;
            }
            if (uVar13 + 1 < sVar15) {
              uVar20 = (uint)pbVar1[1];
            }
            else {
              uVar20 = 0;
            }
            if (uVar13 + 2 < sVar15) {
              uVar9 = (uint)pbVar1[2];
            }
            else {
              uVar9 = 0;
            }
            if (uVar13 + 3 < sVar15) {
              bVar18 = pbVar1[3];
            }
            else {
              bVar18 = 0;
            }
            if (uVar13 + 4 < sVar15) {
              bVar17 = pbVar1[4];
            }
            else {
              bVar17 = 0;
            }
            if (uVar13 + 5 < sVar15) {
              bVar16 = pbVar1[5];
            }
            else {
              bVar16 = 0;
            }
            if (uVar13 + 6 < sVar15) {
              bVar11 = pbVar1[6];
            }
            else {
              bVar11 = 0;
            }
            if (uVar13 + 7 < sVar15) {
              bVar3 = pbVar1[7];
            }
            else {
              bVar3 = 0;
            }
            uVar2 = CONCAT21(CONCAT11(bVar3,bVar11),bVar16);
            uVar12 = CONCAT31(uVar2,bVar17);
            uVar20 = (uint)bVar18 << 0x18 | uVar9 << 0x10 | uVar20 << 8 | (uint)local_98;
            FUN_140001000(uVar19,&local_78);
            uVar14 = local_88;
            _Str = local_90;
            if (local_94 == 0) {
              uVar9 = uVar20 ^ local_78;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar12 = uVar9 >> 0x10 ^ uVar9 ^ uVar12;
              uVar9 = uVar12 ^ local_74;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar20 = uVar9 >> 0x10 ^ uVar9 ^ uVar20;
              uVar9 = local_70 ^ uVar20;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar9 = uVar9 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_6c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_68;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_64;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_60;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_5c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_58;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_54;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_50;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_4c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_48;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_44;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_40;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_3c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar7 = (ulonglong)(uVar12 >> 0x10 ^ uVar12 ^ uVar20);
              uVar10 = (ulonglong)uVar9 << 0x20;
            }
            else {
              uVar9 = CONCAT31(uVar2,bVar17) ^ local_3c;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar20 = uVar9 >> 0x10 ^ uVar9 ^ uVar20;
              uVar9 = local_40 ^ uVar20;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar12 = uVar9 >> 0x10 ^ uVar9 ^ uVar12;
              uVar9 = uVar12 ^ local_44;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar20 = uVar9 >> 0x10 ^ uVar9 ^ uVar20;
              uVar9 = uVar20 ^ local_48;
              uVar9 = ((uVar9 >> 0x19 | uVar9 << 7) ^ uVar9) * -0x7a143595;
              uVar9 = (uVar9 >> 0xd ^ uVar9) * -0x3d4d51cb;
              uVar9 = uVar9 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_4c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_50;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_54;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_58;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_5c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_60;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_64;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_68;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_6c;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_70;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar9 = uVar12 >> 0x10 ^ uVar12 ^ uVar9;
              uVar12 = uVar9 ^ local_74;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar20 = uVar12 >> 0x10 ^ uVar12 ^ uVar20;
              uVar12 = uVar20 ^ local_78;
              uVar12 = ((uVar12 >> 0x19 | uVar12 << 7) ^ uVar12) * -0x7a143595;
              uVar12 = (uVar12 >> 0xd ^ uVar12) * -0x3d4d51cb;
              uVar10 = (ulonglong)uVar20;
              uVar7 = (ulonglong)(uVar12 >> 0x10 ^ uVar12 ^ uVar9) << 0x20;
            }
            uVar7 = uVar7 | uVar10;
            *(char *)((longlong)local_90 + uVar13) = (char)uVar7;
            *(char *)((longlong)local_90 + uVar13 + 1) = (char)(uVar7 >> 8);
            *(char *)((longlong)local_90 + uVar13 + 2) = (char)(uVar7 >> 0x10);
            *(char *)((longlong)local_90 + uVar13 + 3) = (char)(uVar7 >> 0x18);
            *(char *)((longlong)local_90 + uVar13 + 4) = (char)(uVar7 >> 0x20);
            *(char *)((longlong)local_90 + uVar13 + 5) = (char)(uVar7 >> 0x28);
            *(char *)((longlong)local_90 + uVar13 + 6) = (char)(uVar7 >> 0x30);
            *(char *)((longlong)local_90 + uVar13 + 7) = (char)(uVar7 >> 0x38);
            uVar13 = uVar13 + 8;
          } while (uVar13 < local_88);
          pFVar5 = (FILE *)__acrt_iob_func(1);
          fwrite(_Str,1,uVar14,pFVar5);
        }
        free(_Memory_00);
        free(_Str);
        goto LAB_140001afc;
      }
LAB_140001b3a:
      free(_Memory);
      goto LAB_140001b43;
    }
    free(_Memory_00);
    _Str_00 = "ERR len";
  }
  puts(_Str_00);
LAB_140001afc:
  FUN_1400028e0(local_38 ^ (ulonglong)auStack_b8);
  return;
}

// ---- 0x1400022A0 FUN_1400022a0 (size=1573) ----

void FUN_1400022a0(int param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  FILE *pFVar3;
  undefined8 uVar4;
  sbyte sVar5;
  sbyte sVar6;
  sbyte sVar7;
  sbyte sVar8;
  sbyte sVar9;
  sbyte sVar10;
  sbyte sVar11;
  sbyte sVar12;
  longlong lVar13;
  ulonglong uVar14;
  char *_Str;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  uint uVar18;
  ulonglong uVar19;
  uint uVar20;
  undefined1 auStack_a8 [32];
  undefined8 local_88;
  undefined8 uStack_80;
  uint local_78 [4];
  uint local_68 [4];
  char local_58 [40];
  ulonglong local_30;
  
  local_30 = DAT_140005000 ^ (ulonglong)auStack_a8;
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar2 = _fileno(pFVar3);
  _setmode(iVar2,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar2 = _fileno(pFVar3);
  _setmode(iVar2,0x8000);
  if (param_1 == 3) {
    lVar15 = 0;
    lVar16 = lVar15;
    do {
      lVar13 = lVar16 + 1;
      if (*(char *)(*(longlong *)(param_2 + 8) + lVar16) != (&DAT_1400042a0)[lVar16])
      goto LAB_140002350;
      lVar16 = lVar13;
    } while (lVar13 != 4);
    FUN_1400019a0(0,*(char **)(param_2 + 0x10));
  }
  else {
    if (param_1 == 4) {
      uVar17 = 0;
      uVar19 = uVar17;
      do {
        uVar14 = uVar19 + 1;
        if (*(char *)(*(longlong *)(param_2 + 8) + uVar19) != (&DAT_1400042a8)[uVar19])
        goto LAB_14000289c;
        uVar19 = uVar14;
      } while (uVar14 != 4);
      uVar4 = FUN_1400018a0(*(char **)(param_2 + 0x10),local_78);
      if (((int)uVar4 != 0) &&
         (uVar4 = FUN_1400018a0(*(char **)(param_2 + 0x18),local_68), (int)uVar4 != 0)) {
        uVar19 = 0x7e;
        uStack_80 = 0;
        local_88 = 1;
        do {
          FUN_140001340((uint *)&local_88,(uint *)&local_88,(uint *)&local_88);
          if ((local_68[uVar19 >> 5] >> ((byte)uVar19 & 0x1f) & 1) != 0) {
            FUN_140001340((uint *)&local_88,(uint *)&local_88,local_78);
          }
          uVar18 = (int)uVar19 - 1;
          uVar19 = (ulonglong)uVar18;
        } while (-1 < (int)uVar18);
        bVar1 = false;
        uVar19 = 0x1f;
        do {
          uVar20 = (uint)uVar19;
          sVar5 = (sbyte)((uVar20 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (uVar19 >> 3) * 4) >> sVar5 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 0)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar6 = (sbyte)((uVar20 - 1 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 1 >> 3) * 4) >> sVar6 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 1)) {
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            bVar1 = true;
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar7 = (sbyte)((uVar20 - 2 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 2 >> 3) * 4) >> sVar7 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 2)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar8 = (sbyte)((uVar20 - 3 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 3 >> 3) * 4) >> sVar8 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 3)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar9 = (sbyte)((uVar20 - 4 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 4 >> 3) * 4) >> sVar9 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 4)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar10 = (sbyte)((uVar20 + 3 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 5 >> 3) * 4) >> sVar10 & 0xf
          ;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 5)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar11 = (sbyte)((uVar20 + 2 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 6 >> 3) * 4) >> sVar11 & 0xf
          ;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 6)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          sVar12 = (sbyte)((uVar20 + 1 & 7) << 2);
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 7 >> 3) * 4) >> sVar12 & 0xf
          ;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 7)) {
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            bVar1 = true;
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 8 >> 3) * 4) >> sVar5 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 8)) {
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            bVar1 = true;
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 9 >> 3) * 4) >> sVar6 & 0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 9)) {
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            bVar1 = true;
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 10 >> 3) * 4) >> sVar7 & 0xf
          ;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 10)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 0xb >> 3) * 4) >> sVar8 &
                   0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 0xb)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 0xc >> 3) * 4) >> sVar9 &
                   0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 0xc)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 0xd >> 3) * 4) >> sVar10 &
                   0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 0xd)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 0xe >> 3) * 4) >> sVar11 &
                   0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 0xe)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar18 = *(uint *)((longlong)&local_88 + (ulonglong)(uVar20 - 0xf >> 3) * 4) >> sVar12 &
                   0xf;
          if (((uVar18 != 0) || (bVar1)) || (uVar20 == 0xf)) {
            bVar1 = true;
            iVar2 = (int)uVar17;
            uVar17 = (ulonglong)(iVar2 + 1);
            local_58[iVar2] = "0123456789abcdef"[uVar18];
          }
          uVar19 = (ulonglong)(uVar20 - 0x10);
        } while (-1 < (int)(uVar20 - 0x10));
        local_58[(int)uVar17] = '\0';
        puts(local_58);
        goto LAB_1400028ae;
      }
      _Str = "ERR hex";
    }
    else {
LAB_14000289c:
      _Str = "ERR usage";
    }
    puts(_Str);
  }
  goto LAB_1400028ae;
  while (lVar15 = lVar16, lVar16 != 4) {
LAB_140002350:
    lVar16 = lVar15 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar15) != (&DAT_1400042a4)[lVar15])
    goto LAB_14000289c;
  }
  FUN_1400019a0(1,*(char **)(param_2 + 0x10));
LAB_1400028ae:
  FUN_1400028e0(local_30 ^ (ulonglong)auStack_a8);
  return;
}

// ---- 0x1400028E0 FUN_1400028e0 (size=30) ----

void FUN_1400028e0(longlong param_1)

{
  if ((param_1 == DAT_140005000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140002b90();
  return;
}

// ---- 0x140002900 FUN_140002900 (size=182) ----

void FUN_140002900(void)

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
  uVar5 = FUN_140002e9c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002e90();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140002fdc();
    atexit(FUN_140003020);
    uVar7 = FUN_140002e94();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002ea4();
      bVar2 = FUN_140002ef0();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002e90);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002e90();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002eb4();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002e90();
      uVar5 = thunk_FUN_140002e90();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002f0c(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x1400029C0 FUN_1400029c0 (size=16) ----

undefined8 FUN_1400029c0(void)

{
  FUN_140002ed4();
  return 0;
}

// ---- 0x1400029D0 FUN_1400029d0 (size=25) ----

void FUN_1400029d0(void)

{
  ulonglong uVar1;
  
  FUN_140002f70();
  uVar1 = FUN_140002e90();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400029EC __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

int __scrt_common_main_seh(void)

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
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002f0c(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_140005080 != 1) {
      if (DAT_140005080 == 0) {
        DAT_140005080 = 1;
        iVar4 = _initterm_e(&DAT_1400041f0,&DAT_140004208);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041d8,&DAT_1400041e8);
        DAT_140005080 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002efc();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_140002f04();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_1400022a0(*puVar8,lVar1);
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_140002b58;
    }
  }
  FUN_140002f0c(7);
LAB_140002b58:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002B70 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002B90 FUN_140002b90 (size=8) ----

void FUN_140002b90(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140002B98 __scrt_acquire_startup_lock (size=57) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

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
LAB_140002bc6:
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
      if (bVar2) goto LAB_140002bc6;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002BD4 __scrt_initialize_crt (size=58) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_140005090 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140002eb4();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002eb4();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002eb4();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002C10 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002f0c(5);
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

// ---- 0x140002C9C __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002d29) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */
/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002d12;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002d12:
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

// ---- 0x140002D34 __scrt_release_startup_lock (size=36) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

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

// ---- 0x140002D58 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140005090 == '\0') || (param_2 == '\0')) {
    FUN_140002eb4();
    FUN_140002eb4();
  }
  return 1;
}

// ---- 0x140002D84 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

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

// ---- 0x140002DC0 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002DD8 __security_init_cookie (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void __cdecl __security_init_cookie(void)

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

// ---- 0x140002E90 FUN_140002e90 (size=3) ----

undefined8 FUN_140002e90(void)

{
  return 0;
}

// ---- 0x140002E94 FUN_140002e94 (size=6) ----

undefined8 FUN_140002e94(void)

{
  return 1;
}

// ---- 0x140002E9C FUN_140002e9c (size=6) ----

undefined8 FUN_140002e9c(void)

{
  return 0x4000;
}

// ---- 0x140002EA4 FUN_140002ea4 (size=14) ----

void FUN_140002ea4(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002eab. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050d0);
  return;
}

// ---- 0x140002EB4 FUN_140002eb4 (size=3) ----

undefined1 FUN_140002eb4(void)

{
  return 1;
}

// ---- 0x140002EC0 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002EC4 FUN_140002ec4 (size=8) ----

undefined * FUN_140002ec4(void)

{
  return &DAT_1400050e0;
}

// ---- 0x140002ECC FUN_140002ecc (size=8) ----

undefined * FUN_140002ecc(void)

{
  return &DAT_1400050e8;
}

// ---- 0x140002ED4 FUN_140002ed4 (size=27) ----

void FUN_140002ed4(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002ec4();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002ecc();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002EF0 FUN_140002ef0 (size=12) ----

bool FUN_140002ef0(void)

{
  return DAT_14000504c == 0;
}

// ---- 0x140002EFC FUN_140002efc (size=8) ----

undefined * FUN_140002efc(void)

{
  return &DAT_140005108;
}

// ---- 0x140002F04 FUN_140002f04 (size=8) ----

undefined * FUN_140002f04(void)

{
  return &DAT_140005100;
}

// ---- 0x140002F0C FUN_140002f0c (size=5) ----

void FUN_140002f0c(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002F1C __scrt_is_managed_app (size=82) ----

/* Library Function - Single Match
    __scrt_is_managed_app
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

bool __scrt_is_managed_app(void)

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

// ---- 0x140002F70 FUN_140002f70 (size=14) ----

void FUN_140002f70(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002f77. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002f80);
  return;
}

// ---- 0x140002F80 FUN_140002f80 (size=90) ----

undefined8 FUN_140002f80(undefined8 *param_1)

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

// ---- 0x140002FDC FUN_140002fdc (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002fdc(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004778; puVar1 < &DAT_140004778; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140003020 FUN_140003020 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003020(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004788; puVar1 < &DAT_140004788; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000305C __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140003147) */
/* WARNING: Removing unreachable block (ram,0x000140003137) */
/* WARNING: Removing unreachable block (ram,0x000140003112) */
/* WARNING: Removing unreachable block (ram,0x000140003096) */
/* WARNING: Removing unreachable block (ram,0x000140003074) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __isa_available_init
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined8 __isa_available_init(void)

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
  _DAT_140005050 = 1;
  DAT_140005054 = 2;
  uVar7 = DAT_140005068 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005050 = 2;
    DAT_140005054 = 6;
    uVar7 = DAT_140005068 & 0xffffffffffffffee;
  }
  DAT_140005068 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005050 = 3;
      uVar5 = DAT_140005054 | 8;
      uVar7 = DAT_140005068;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005050 = 5;
        uVar5 = DAT_140005054 | 0x28;
        uVar7 = DAT_140005068 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140005054 = DAT_140005054 | 0x68;
          _DAT_140005050 = 6;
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

// ---- 0x1400032F8 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005070 != 0;
}

// ---- 0x1400033AC FUN_1400033ac (size=29) ----

undefined8 FUN_1400033ac(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_1400033cc(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x1400033CC FUN_1400033cc (size=99) ----

void FUN_1400033cc(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_1400028e0(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140003460 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003460. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003486 FUN_140003486 (size=29) ----

void FUN_140003486(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400034A4 FUN_1400034a4 (size=23) ----

bool FUN_1400034a4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
