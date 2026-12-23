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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=823) ----
__int64 __fastcall sub_140001000(__int64 a1, _DWORD *a2)
{
  unsigned __int64 v2; // rax
  unsigned __int64 v3; // rax
  unsigned __int64 v4; // rax
  unsigned __int64 v5; // rax
  unsigned __int64 v6; // rax
  unsigned __int64 v7; // rax
  unsigned __int64 v8; // rax
  unsigned __int64 v9; // rax
  unsigned __int64 v10; // rax
  unsigned __int64 v11; // rax
  unsigned __int64 v12; // rax
  unsigned __int64 v13; // rax
  unsigned __int64 v14; // rax
  unsigned __int64 v15; // rax
  unsigned __int64 v16; // rax
  unsigned __int64 v17; // rax
  __int64 result; // rax

  v2 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x61C8864680B583EBLL) ^ ((unsigned __int64)(a1 - 0x61C8864680B583EBLL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x61C8864680B583EBLL) ^ ((unsigned __int64)(a1 - 0x61C8864680B583EBLL) >> 30))) >> 27));
  *a2 = HIDWORD(v2) ^ (v2 >> 63);
  v3 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x3C6EF372FE94F82ALL) ^ ((unsigned __int64)(a1 + 0x3C6EF372FE94F82ALL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x3C6EF372FE94F82ALL) ^ ((unsigned __int64)(a1 + 0x3C6EF372FE94F82ALL) >> 30))) >> 27));
  a2[1] = HIDWORD(v3) ^ (v3 >> 63);
  v4 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x255992D382208BC1LL) ^ ((unsigned __int64)(a1 - 0x255992D382208BC1LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x255992D382208BC1LL) ^ ((unsigned __int64)(a1 - 0x255992D382208BC1LL) >> 30))) >> 27));
  a2[2] = HIDWORD(v4) ^ (v4 >> 63);
  v5 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x78DDE6E5FD29F054LL) ^ ((unsigned __int64)(a1 + 0x78DDE6E5FD29F054LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x78DDE6E5FD29F054LL) ^ ((unsigned __int64)(a1 + 0x78DDE6E5FD29F054LL) >> 30))) >> 27));
  a2[3] = HIDWORD(v5) ^ (v5 >> 63);
  v6 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x1715609F7C746C69LL) ^ ((unsigned __int64)(a1 + 0x1715609F7C746C69LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x1715609F7C746C69LL) ^ ((unsigned __int64)(a1 + 0x1715609F7C746C69LL) >> 30))) >> 27));
  a2[4] = HIDWORD(v6) ^ (v6 >> 63);
  v7 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x4AB325A704411782LL) ^ ((unsigned __int64)(a1 - 0x4AB325A704411782LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x4AB325A704411782LL) ^ ((unsigned __int64)(a1 - 0x4AB325A704411782LL) >> 30))) >> 27));
  a2[5] = HIDWORD(v7) ^ (v7 >> 63);
  v8 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x538454127B096493LL) ^ ((unsigned __int64)(a1 + 0x538454127B096493LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x538454127B096493LL) ^ ((unsigned __int64)(a1 + 0x538454127B096493LL) >> 30))) >> 27));
  a2[6] = HIDWORD(v8) ^ (v8 >> 63);
  v9 = 0x94D049BB133111EBuLL
     * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0xE44323405AC1F58LL) ^ ((unsigned __int64)(a1 - 0xE44323405AC1F58LL) >> 30)))
      ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0xE44323405AC1F58LL) ^ ((unsigned __int64)(a1 - 0xE44323405AC1F58LL) >> 30))) >> 27));
  a2[7] = HIDWORD(v9) ^ (v9 >> 63);
  v10 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x700CB87A8661A343LL) ^ ((unsigned __int64)(a1 - 0x700CB87A8661A343LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x700CB87A8661A343LL) ^ ((unsigned __int64)(a1 - 0x700CB87A8661A343LL) >> 30))) >> 27));
  a2[8] = HIDWORD(v10) ^ (v10 >> 63);
  v11 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x2E2AC13EF8E8D8D2LL) ^ ((unsigned __int64)(a1 + 0x2E2AC13EF8E8D8D2LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x2E2AC13EF8E8D8D2LL) ^ ((unsigned __int64)(a1 + 0x2E2AC13EF8E8D8D2LL) >> 30))) >> 27));
  a2[9] = HIDWORD(v11) ^ (v11 >> 63);
  v12 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x339DC50787CCAB19LL) ^ ((unsigned __int64)(a1 - 0x339DC50787CCAB19LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x339DC50787CCAB19LL) ^ ((unsigned __int64)(a1 - 0x339DC50787CCAB19LL) >> 30))) >> 27));
  a2[10] = HIDWORD(v12) ^ (v12 >> 63);
  v13 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x6A99B4B1F77DD0FCLL) ^ ((unsigned __int64)(a1 + 0x6A99B4B1F77DD0FCLL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x6A99B4B1F77DD0FCLL) ^ ((unsigned __int64)(a1 + 0x6A99B4B1F77DD0FCLL) >> 30))) >> 27));
  a2[11] = HIDWORD(v13) ^ (v13 >> 63);
  v14 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x8D12E6B76C84D11LL) ^ ((unsigned __int64)(a1 + 0x8D12E6B76C84D11LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x8D12E6B76C84D11LL) ^ ((unsigned __int64)(a1 + 0x8D12E6B76C84D11LL) >> 30))) >> 27));
  a2[12] = HIDWORD(v14) ^ (v14 >> 63);
  v15 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x58F757DB09ED36DALL) ^ ((unsigned __int64)(a1 - 0x58F757DB09ED36DALL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x58F757DB09ED36DALL) ^ ((unsigned __int64)(a1 - 0x58F757DB09ED36DALL) >> 30))) >> 27));
  a2[13] = HIDWORD(v15) ^ (v15 >> 63);
  v16 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x454021DE755D453BLL) ^ ((unsigned __int64)(a1 + 0x454021DE755D453BLL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 + 0x454021DE755D453BLL) ^ ((unsigned __int64)(a1 + 0x454021DE755D453BLL) >> 30))) >> 27));
  a2[14] = HIDWORD(v16) ^ (v16 >> 63);
  v17 = 0x94D049BB133111EBuLL
      * ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x1C8864680B583EB0LL) ^ ((unsigned __int64)(a1 - 0x1C8864680B583EB0LL) >> 30)))
       ^ ((0xBF58476D1CE4E5B9uLL * ((a1 - 0x1C8864680B583EB0LL) ^ ((unsigned __int64)(a1 - 0x1C8864680B583EB0LL) >> 30))) >> 27));
  result = HIDWORD(v17) ^ (unsigned int)(v17 >> 63);
  a2[15] = result;
  return result;
}

// ---- 0x140001340 sub_140001340 (size=1366) ----
__int64 __fastcall sub_140001340(_DWORD *a1, unsigned int *a2, unsigned int *a3)
{
  __int64 v3; // rdi
  __int64 v5; // r12
  __int64 v7; // rdx
  __int64 v8; // rsi
  __int64 v9; // r14
  unsigned int v10; // ebx
  unsigned __int64 v11; // r9
  unsigned int v12; // r8d
  unsigned __int64 v13; // r10
  unsigned __int64 v14; // r11
  unsigned __int64 v15; // rdx
  _DWORD *v16; // rcx
  unsigned __int64 v17; // rdx
  __int64 v18; // r8
  unsigned __int64 v19; // r9
  unsigned __int64 v20; // r10
  __int64 v21; // rax
  unsigned int v22; // r8d
  unsigned __int64 v23; // rax
  unsigned __int64 v24; // r11
  unsigned __int64 v25; // rdx
  _DWORD *v26; // rcx
  unsigned __int64 v27; // rdx
  __int64 v28; // r8
  unsigned __int64 v29; // r10
  unsigned __int64 v30; // r11
  __int64 v31; // rax
  unsigned int v32; // r8d
  unsigned __int64 v33; // rax
  unsigned __int64 v34; // rbx
  unsigned __int64 v35; // rdx
  _DWORD *v36; // rcx
  unsigned __int64 v37; // rdx
  __int64 v38; // r9
  __int64 v39; // rdi
  __int64 v40; // r14
  unsigned __int64 v41; // rax
  unsigned int v42; // r8d
  unsigned __int64 v43; // rdx
  unsigned __int64 i; // rdx
  _DWORD *v45; // rcx
  unsigned __int64 v46; // rdx
  unsigned int v47; // r8d
  unsigned __int64 v48; // rax
  char v49; // cl
  unsigned int v50; // r9d
  _DWORD *v51; // r8
  char v52; // cl
  int v53; // edx
  unsigned __int64 v54; // r9
  __int64 v55; // rbx
  unsigned __int64 v56; // r10
  unsigned __int64 v57; // r11
  int v58; // edx
  __int64 result; // rax
  unsigned __int64 v60; // r8
  unsigned __int64 v61; // r8
  unsigned __int64 v62; // r8
  unsigned __int64 v63; // r8
  unsigned __int64 v64; // r8
  unsigned __int64 v65; // r8
  unsigned __int64 v66; // r9
  unsigned __int64 v67; // r10
  unsigned __int64 v68; // r11
  int v69; // r8d
  __int64 j; // rax
  unsigned __int64 v71; // rdx
  unsigned __int64 v72; // rdx
  unsigned __int64 v73; // rdx
  unsigned __int64 v74; // rdx
  unsigned __int64 v75; // rdx
  unsigned __int64 v76; // rdx
  unsigned __int64 v77; // r8
  unsigned __int64 v78; // r8
  unsigned __int64 v79; // r8
  unsigned __int64 v80; // r8
  unsigned __int64 v81; // r8
  unsigned __int64 v82; // r8
  __int64 v83; // [rsp+0h] [rbp-58h]
  __int64 v84; // [rsp+8h] [rbp-50h]
  __int64 v85; // [rsp+10h] [rbp-48h] BYREF
  __int64 v86; // [rsp+18h] [rbp-40h]
  unsigned __int64 v87; // [rsp+20h] [rbp-38h] BYREF
  int v88; // [rsp+28h] [rbp-30h]
  __int64 v89; // [rsp+2Ch] [rbp-2Ch]
  unsigned int v90; // [rsp+34h] [rbp-24h]
  __int64 v91; // [rsp+38h] [rbp-20h]

  v3 = *a3;
  v5 = a3[1];
  v7 = *a2;
  v8 = a3[2];
  v9 = a3[3];
  v90 = 0;
  v10 = 0;
  v11 = ((unsigned __int64)(v7 * v3) >> 32) + v7 * v5;
  v91 = 0;
  v87 = __PAIR64__(v5, v3) * (unsigned int)v7;
  v12 = 4;
  v13 = HIDWORD(v11) + v7 * v8;
  v88 = HIDWORD(v11) + v7 * v8;
  v14 = HIDWORD(v13) + v7 * (unsigned int)v9;
  v89 = (unsigned int)(HIDWORD(v13) + v7 * v9);
  v15 = HIDWORD(v14);
  if ( HIDWORD(v14) != 0 )
  {
    do
    {
      if ( v12 >= 8 )
        break;
      v16 = (_DWORD *)&v87 + v12++;
      v17 = (unsigned int)*v16 + v15;
      *v16 = v17;
      v15 = HIDWORD(v17);
    }
    while ( v15 != 0 );
    v10 = HIDWORD(v89);
    LODWORD(v14) = v89;
    LODWORD(v13) = v88;
    LODWORD(v11) = HIDWORD(v87);
  }
  v18 = a2[1];
  HIDWORD(v87) = v11 + v18 * v3;
  v19 = (unsigned int)v13 + (((unsigned __int64)(unsigned int)v11 + v18 * v3) >> 32) + v18 * v5;
  v88 = v19;
  v20 = HIDWORD(v19) + v18 * v8 + (unsigned int)v14;
  v21 = v18 * v9;
  LODWORD(v89) = HIDWORD(v19) + v18 * v8 + v14;
  v22 = 5;
  v23 = HIDWORD(v20) + v21;
  v24 = v23 + v10;
  HIDWORD(v89) = v23 + v10;
  v25 = HIDWORD(v24);
  if ( HIDWORD(v24) != 0 )
  {
    do
    {
      if ( v22 >= 8 )
        break;
      v26 = (_DWORD *)&v87 + v22++;
      v27 = (unsigned int)*v26 + v25;
      *v26 = v27;
      v25 = HIDWORD(v27);
    }
    while ( v25 != 0 );
    LODWORD(v24) = HIDWORD(v89);
    LODWORD(v20) = v89;
    LODWORD(v19) = v88;
  }
  v28 = a2[2];
  v88 = v19 + v28 * v3;
  v29 = (((unsigned __int64)(unsigned int)v19 + v28 * v3) >> 32) + v28 * v5 + (unsigned int)v20;
  LODWORD(v89) = v29;
  v30 = HIDWORD(v29) + v28 * v8 + (unsigned int)v24;
  v31 = v28 * v9;
  HIDWORD(v89) = v30;
  v32 = 6;
  v33 = HIDWORD(v30) + v31;
  v34 = v33 + v90;
  v90 += v33;
  v35 = HIDWORD(v34);
  if ( HIDWORD(v34) != 0 )
  {
    do
    {
      if ( v32 >= 8 )
        break;
      v36 = (_DWORD *)&v87 + v32++;
      v37 = (unsigned int)*v36 + v35;
      *v36 = v37;
      v35 = HIDWORD(v37);
    }
    while ( v35 != 0 );
    LODWORD(v34) = v90;
    LODWORD(v30) = HIDWORD(v89);
    LODWORD(v29) = v89;
  }
  v38 = a2[3];
  v39 = v38 * v3;
  v40 = v38 * v9;
  LODWORD(v89) = v39 + v29;
  HIDWORD(v89) = v30 + ((v39 + (unsigned __int64)(unsigned int)v29) >> 32) + v5 * v38;
  v41 = (((unsigned int)v30 + ((v39 + (unsigned __int64)(unsigned int)v29) >> 32) + v5 * v38) >> 32) + v38 * v8;
  v42 = 7;
  v90 = v41 + v34;
  v43 = (unsigned int)v91 + v40 + ((v41 + (unsigned int)v34) >> 32);
  LODWORD(v91) = v91 + v40 + ((v41 + (unsigned int)v34) >> 32);
  for ( i = HIDWORD(v43); i != 0; i = HIDWORD(v46) )
  {
    if ( v42 >= 8 )
      break;
    v45 = (_DWORD *)&v87 + v42++;
    v46 = (unsigned int)*v45 + i;
    *v45 = v46;
  }
  v84 = 0;
  v47 = 0;
  v83 = 0;
  do
  {
    v48 = (unsigned __int64)v47 >> 5;
    v49 = v47++ & 0x1F;
    *((_DWORD *)&v83 + v48) |= ((*((_DWORD *)&v87 + v48) >> v49) & 1) << v49;
  }
  while ( v47 < 0x7F );
  v86 = 0;
  v50 = 0;
  v85 = 0;
  do
  {
    v51 = (_DWORD *)&v85 + ((unsigned __int64)v50 >> 5);
    v52 = v50;
    v53 = (*((_DWORD *)&v87 + ((unsigned __int64)(v50 + 127) >> 5)) >> (v50 + 127)) & 1;
    ++v50;
    *v51 |= v53 << v52;
  }
  while ( v50 < 0x7F );
  LODWORD(v54) = v83 + v85;
  v55 = HIDWORD(v91) >> 30;
  v56 = HIDWORD(v83) + HIDWORD(v85) + (((unsigned int)v83 + (unsigned __int64)(unsigned int)v85) >> 32);
  v57 = (unsigned int)v84 + (unsigned int)v86 + HIDWORD(v56);
  v58 = HIDWORD(v84) + HIDWORD(v86) + HIDWORD(v57);
  for ( result = (unsigned int)v58 >> 31; v58 < 0; result = (unsigned int)v58 >> 31 )
  {
    v58 &= ~0x80000000;
    v60 = result + (unsigned int)v54;
    LODWORD(v54) = result + v54;
    v61 = HIDWORD(v60);
    if ( (_DWORD)v61 != 0 )
    {
      v62 = (unsigned int)v56 + v61;
      LODWORD(v56) = v62;
      v63 = HIDWORD(v62);
      if ( (_DWORD)v63 != 0 )
      {
        v64 = (unsigned int)v57 + v63;
        LODWORD(v57) = v64;
        v65 = HIDWORD(v64);
        if ( (_DWORD)v65 != 0 )
          v58 += v65;
      }
    }
  }
  if ( (_DWORD)v54 == -1 && (_DWORD)v56 == -1 && (_DWORD)v57 == -1 && v58 == 0x7FFFFFFF )
  {
    v58 = 0;
    LODWORD(v57) = 0;
    LODWORD(v56) = 0;
    LODWORD(v54) = 0;
  }
  if ( (_DWORD)v55 != 0 )
  {
    v66 = v55 + (unsigned int)v54;
    v67 = HIDWORD(v66) + (unsigned int)v56;
    v68 = HIDWORD(v67) + (unsigned int)v57;
    v69 = v58 + HIDWORD(v68);
    for ( j = (unsigned int)(v58 + HIDWORD(v68)) >> 31; v69 < 0; j = (unsigned int)v69 >> 31 )
    {
      v69 &= ~0x80000000;
      v71 = j + (unsigned int)v66;
      LODWORD(v66) = j + v66;
      v72 = HIDWORD(v71);
      if ( (_DWORD)v72 != 0 )
      {
        v73 = (unsigned int)v67 + v72;
        LODWORD(v67) = v73;
        v74 = HIDWORD(v73);
        if ( (_DWORD)v74 != 0 )
        {
          v75 = (unsigned int)v68 + v74;
          LODWORD(v68) = v75;
          v76 = HIDWORD(v75);
          if ( (_DWORD)v76 != 0 )
            v69 += v76;
        }
      }
    }
    if ( (_DWORD)v66 == -1 && (_DWORD)v67 == -1 && (_DWORD)v68 == -1 && v69 == 0x7FFFFFFF )
    {
      v69 = 0;
      LODWORD(v68) = 0;
      LODWORD(v67) = 0;
      LODWORD(v66) = 0;
    }
    v54 = v55 + (unsigned int)v66;
    v56 = HIDWORD(v54) + (unsigned int)v67;
    v57 = HIDWORD(v56) + (unsigned int)v68;
    v58 = v69 + HIDWORD(v57);
    for ( result = (unsigned int)(v69 + HIDWORD(v57)) >> 31; v58 < 0; result = (unsigned int)v58 >> 31 )
    {
      v58 &= ~0x80000000;
      v77 = result + (unsigned int)v54;
      LODWORD(v54) = result + v54;
      v78 = HIDWORD(v77);
      if ( (_DWORD)v78 != 0 )
      {
        v79 = (unsigned int)v56 + v78;
        LODWORD(v56) = v79;
        v80 = HIDWORD(v79);
        if ( (_DWORD)v80 != 0 )
        {
          v81 = (unsigned int)v57 + v80;
          LODWORD(v57) = v81;
          v82 = HIDWORD(v81);
          if ( (_DWORD)v82 != 0 )
            v58 += v82;
        }
      }
    }
    if ( (_DWORD)v54 == -1 && (_DWORD)v56 == -1 && (_DWORD)v57 == -1 && v58 == 0x7FFFFFFF )
    {
      v58 = 0;
      LODWORD(v57) = 0;
      LODWORD(v56) = 0;
      LODWORD(v54) = 0;
    }
  }
  *a1 = v54;
  a1[1] = v56;
  a1[2] = v57;
  a1[3] = v58;
  return result;
}

// ---- 0x1400018A0 sub_1400018A0 (size=250) ----
_BOOL8 __fastcall sub_1400018A0(const char *a1, __int64 a2)
{
  size_t v4; // rsi
  unsigned int v5; // ebp
  __int64 v6; // rdx
  unsigned int v7; // r8d
  unsigned int v8; // r9d
  unsigned int v9; // r10d
  int v10; // eax
  int v11; // eax
  int v12; // ecx
  int v13; // r11d
  int v14; // edi
  int v15; // eax

  v4 = strlen(a1);
  if ( v4 - 1 <= 0x1F )
  {
    v5 = 0;
    *(_QWORD *)(a2 + 8) = 0;
    v6 = 0;
    *(_QWORD *)a2 = 0;
    v7 = 0;
    v8 = 0;
    v9 = 0;
    while ( 1 )
    {
      v10 = (unsigned __int8)a1[v6];
      if ( (unsigned int)(v10 - 48) > 9 )
      {
        if ( (unsigned int)(v10 - 97) > 5 )
        {
          if ( (unsigned int)(v10 - 65) > 5 )
            return false;
          v11 = v10 - 55;
        }
        else
        {
          v11 = v10 - 87;
        }
      }
      else
      {
        v11 = v10 - 48;
      }
      if ( v11 < 0 )
        break;
      v12 = v11 | (16 * v7);
      v13 = (v7 >> 28) | (16 * v8);
      v14 = (v8 >> 28) | (16 * v9);
      v15 = (v9 >> 28) | (16 * v5);
      *(_DWORD *)a2 = v12;
      *(_DWORD *)(a2 + 4) = v13;
      *(_DWORD *)(a2 + 8) = v14;
      *(_DWORD *)(a2 + 12) = v15;
      if ( v5 >= 0x10000000 )
        break;
      if ( ++v6 >= v4 )
        return v15 >= 0;
      v7 = v12;
      v8 = v13;
      v9 = v14;
      v5 = v15;
    }
  }
  return false;
}

// ---- 0x1400019A0 sub_1400019A0 (size=2298) ----
__int64 __fastcall sub_1400019A0(int a1, const char *a2)
{
  size_t v4; // r9
  unsigned __int64 v5; // r12
  size_t v6; // rdx
  int v7; // ecx
  int v8; // ecx
  size_t v9; // rbx
  char *v10; // r15
  unsigned __int64 v11; // rdi
  char *v12; // rax
  FILE *v13; // rax
  size_t v14; // rax
  const char *v15; // rcx
  size_t v17; // rcx
  void *v18; // r14
  unsigned __int64 v19; // rbx
  char *v20; // rcx
  unsigned __int8 v21; // r13
  unsigned __int8 v22; // r11
  unsigned __int8 v23; // r10
  unsigned __int8 v24; // r9
  unsigned __int8 v25; // r8
  unsigned __int8 v26; // dl
  unsigned __int8 v27; // al
  int v28; // esi
  int v29; // r14d
  unsigned int v30; // eax
  unsigned int v31; // r8d
  int v32; // eax
  unsigned int v33; // edx
  int v34; // eax
  unsigned int v35; // ecx
  int v36; // r9d
  unsigned int v37; // eax
  unsigned int v38; // ecx
  int v39; // r8d
  unsigned int v40; // eax
  unsigned int v41; // ecx
  int v42; // edx
  unsigned int v43; // eax
  unsigned int v44; // ecx
  int v45; // r9d
  unsigned int v46; // eax
  unsigned int v47; // ecx
  int v48; // r8d
  unsigned int v49; // eax
  unsigned int v50; // ecx
  int v51; // edx
  unsigned int v52; // eax
  unsigned int v53; // ecx
  int v54; // r9d
  unsigned int v55; // eax
  unsigned int v56; // ecx
  int v57; // r8d
  unsigned int v58; // eax
  unsigned int v59; // ecx
  int v60; // edx
  unsigned int v61; // eax
  unsigned int v62; // ecx
  int v63; // r9d
  unsigned int v64; // eax
  unsigned int v65; // ecx
  int v66; // r8d
  unsigned int v67; // eax
  unsigned int v68; // ecx
  unsigned int v69; // r10d
  int v70; // eax
  unsigned int v71; // ecx
  unsigned int v72; // edx
  int v73; // eax
  __int64 v74; // rcx
  unsigned __int64 v75; // rax
  unsigned __int64 v76; // rcx
  unsigned __int64 v77; // rax
  unsigned int v78; // eax
  unsigned int v79; // edx
  int v80; // eax
  unsigned int v81; // ecx
  int v82; // r8d
  unsigned int v83; // eax
  unsigned int v84; // r9d
  int v85; // eax
  unsigned int v86; // ecx
  int v87; // edx
  unsigned int v88; // eax
  unsigned int v89; // ecx
  int v90; // r8d
  unsigned int v91; // eax
  unsigned int v92; // ecx
  int v93; // r9d
  unsigned int v94; // eax
  unsigned int v95; // ecx
  int v96; // edx
  unsigned int v97; // eax
  unsigned int v98; // ecx
  int v99; // r8d
  unsigned int v100; // eax
  unsigned int v101; // ecx
  int v102; // r9d
  unsigned int v103; // eax
  unsigned int v104; // ecx
  int v105; // edx
  unsigned int v106; // eax
  unsigned int v107; // ecx
  int v108; // r8d
  unsigned int v109; // eax
  unsigned int v110; // ecx
  int v111; // r9d
  unsigned int v112; // eax
  unsigned int v113; // ecx
  int v114; // r10d
  unsigned int v115; // eax
  unsigned int v116; // ecx
  unsigned int v117; // r8d
  int v118; // eax
  unsigned int v119; // ecx
  unsigned int v120; // edx
  int v121; // eax
  __int64 v122; // rcx
  unsigned __int64 v123; // rax
  FILE *v124; // rax
  unsigned __int8 v125; // [rsp+20h] [rbp-39h]
  char *Buffer; // [rsp+28h] [rbp-31h]
  size_t ElementCount; // [rsp+30h] [rbp-29h]
  int v129; // [rsp+40h] [rbp-19h] BYREF
  int v130; // [rsp+44h] [rbp-15h]
  int v131; // [rsp+48h] [rbp-11h]
  int v132; // [rsp+4Ch] [rbp-Dh]
  int v133; // [rsp+50h] [rbp-9h]
  int v134; // [rsp+54h] [rbp-5h]
  int v135; // [rsp+58h] [rbp-1h]
  int v136; // [rsp+5Ch] [rbp+3h]
  int v137; // [rsp+60h] [rbp+7h]
  int v138; // [rsp+64h] [rbp+Bh]
  int v139; // [rsp+68h] [rbp+Fh]
  int v140; // [rsp+6Ch] [rbp+13h]
  int v141; // [rsp+70h] [rbp+17h]
  int v142; // [rsp+74h] [rbp+1Bh]
  int v143; // [rsp+78h] [rbp+1Fh]
  int v144; // [rsp+7Ch] [rbp+23h]

  v4 = strlen(a2);
  if ( v4 - 1 <= 0xF )
  {
    v5 = 0;
    v6 = 0;
    while ( 1 )
    {
      v7 = (unsigned __int8)a2[v6];
      if ( (unsigned int)(v7 - 48) > 9 )
      {
        if ( (unsigned int)(v7 - 97) > 5 )
        {
          if ( (unsigned int)(v7 - 65) > 5 )
            break;
          v8 = v7 - 55;
        }
        else
        {
          v8 = v7 - 87;
        }
      }
      else
      {
        v8 = v7 - 48;
      }
      if ( v8 < 0 )
        break;
      ++v6;
      v5 = v8 | (16 * v5);
      if ( v6 >= v4 )
      {
        v9 = 4096;
        v10 = (char *)malloc(0x1000u);
        if ( v10 != nullptr )
        {
          v11 = 0;
          do
          {
            if ( v11 == v9 )
            {
              v9 *= 2LL;
              v12 = (char *)realloc(v10, v9);
              if ( v12 == nullptr )
                goto LABEL_24;
              v10 = v12;
            }
            v13 = _acrt_iob_func(0);
            v14 = fread(&v10[v11], 1u, v9 - v11, v13);
            v11 += v14;
          }
          while ( v14 != 0 );
          if ( a1 != 0 && (v11 & 7) != 0 )
          {
            free(v10);
            v15 = "ERR len";
            goto LABEL_20;
          }
          v17 = (v11 + 7) & 0xFFFFFFFFFFFFFFF8uLL;
          ElementCount = v17;
          if ( v17 == 0 )
            v17 = 1;
          Buffer = (char *)malloc(v17);
          v18 = Buffer;
          if ( Buffer == nullptr )
          {
LABEL_24:
            free(v10);
            goto LABEL_25;
          }
          v19 = 0;
          if ( ((v11 + 7) & 0xFFFFFFFFFFFFFFF8uLL) != 0 )
          {
            do
            {
              v20 = &v10[v19];
              if ( v19 >= v11 )
                v125 = 0;
              else
                v125 = *v20;
              if ( v19 + 1 >= v11 )
                v21 = 0;
              else
                v21 = v20[1];
              if ( v19 + 2 >= v11 )
                v22 = 0;
              else
                v22 = v20[2];
              if ( v19 + 3 >= v11 )
                v23 = 0;
              else
                v23 = v20[3];
              if ( v19 + 4 >= v11 )
                v24 = 0;
              else
                v24 = v20[4];
              if ( v19 + 5 >= v11 )
                v25 = 0;
              else
                v25 = v20[5];
              if ( v19 + 6 >= v11 )
                v26 = 0;
              else
                v26 = v20[6];
              if ( v19 + 7 >= v11 )
                v27 = 0;
              else
                v27 = v20[7];
              v28 = v24 | ((v25 | ((v26 | (v27 << 8)) << 8)) << 8);
              v29 = v125 | (v21 << 8) | (v22 << 16) | (v23 << 24);
              sub_140001000(v5, &v129);
              if ( a1 != 0 )
              {
                v30 = __ROR4__(v144 ^ v28, 25);
                v31 = v29
                    ^ (-1028477387 * ((-2048144789 * (v144 ^ v28 ^ v30)) ^ ((-2048144789 * (v144 ^ v28 ^ v30)) >> 13)))
                    ^ ((-1028477387 * ((-2048144789 * (v144 ^ v28 ^ v30)) ^ ((-2048144789 * (v144 ^ v28 ^ v30)) >> 13))) >> 16);
                v32 = __ROR4__(v31 ^ v143, 25);
                v33 = v28
                    ^ (-1028477387 * ((-2048144789 * (v31 ^ v143 ^ v32)) ^ ((-2048144789 * (v31 ^ v143 ^ v32)) >> 13)))
                    ^ ((-1028477387 * ((-2048144789 * (v31 ^ v143 ^ v32)) ^ ((-2048144789 * (v31 ^ v143 ^ v32)) >> 13))) >> 16);
                v34 = __ROR4__(v142 ^ v33, 25);
                v35 = -1028477387 * ((-2048144789 * (v142 ^ v33 ^ v34)) ^ ((-2048144789 * (v142 ^ v33 ^ v34)) >> 13));
                v36 = v31 ^ v35 ^ HIWORD(v35);
                v37 = __ROR4__(v141 ^ v36, 25);
                v38 = -1028477387 * ((-2048144789 * (v141 ^ v36 ^ v37)) ^ ((-2048144789 * (v141 ^ v36 ^ v37)) >> 13));
                v39 = v38 ^ v33 ^ HIWORD(v38);
                v40 = __ROR4__(v140 ^ v39, 25);
                v41 = -1028477387 * ((-2048144789 * (v140 ^ v39 ^ v40)) ^ ((-2048144789 * (v140 ^ v39 ^ v40)) >> 13));
                v42 = v36 ^ v41 ^ HIWORD(v41);
                v43 = __ROR4__(v139 ^ v42, 25);
                v44 = -1028477387 * ((-2048144789 * (v139 ^ v42 ^ v43)) ^ ((-2048144789 * (v139 ^ v42 ^ v43)) >> 13));
                v45 = v39 ^ v44 ^ HIWORD(v44);
                v46 = __ROR4__(v138 ^ v45, 25);
                v47 = -1028477387 * ((-2048144789 * (v138 ^ v45 ^ v46)) ^ ((-2048144789 * (v138 ^ v45 ^ v46)) >> 13));
                v48 = v42 ^ v47 ^ HIWORD(v47);
                v49 = __ROR4__(v137 ^ v48, 25);
                v50 = -1028477387 * ((-2048144789 * (v137 ^ v48 ^ v49)) ^ ((-2048144789 * (v137 ^ v48 ^ v49)) >> 13));
                v51 = v45 ^ v50 ^ HIWORD(v50);
                v52 = __ROR4__(v136 ^ v51, 25);
                v53 = -1028477387 * ((-2048144789 * (v136 ^ v51 ^ v52)) ^ ((-2048144789 * (v136 ^ v51 ^ v52)) >> 13));
                v54 = v48 ^ v53 ^ HIWORD(v53);
                v55 = __ROR4__(v135 ^ v54, 25);
                v56 = -1028477387 * ((-2048144789 * (v135 ^ v54 ^ v55)) ^ ((-2048144789 * (v135 ^ v54 ^ v55)) >> 13));
                v57 = v51 ^ v56 ^ HIWORD(v56);
                v58 = __ROR4__(v134 ^ v57, 25);
                v59 = -1028477387 * ((-2048144789 * (v134 ^ v57 ^ v58)) ^ ((-2048144789 * (v134 ^ v57 ^ v58)) >> 13));
                v60 = v54 ^ v59 ^ HIWORD(v59);
                v61 = __ROR4__(v133 ^ v60, 25);
                v62 = -1028477387 * ((-2048144789 * (v133 ^ v60 ^ v61)) ^ ((-2048144789 * (v133 ^ v60 ^ v61)) >> 13));
                v63 = v57 ^ v62 ^ HIWORD(v62);
                v64 = __ROR4__(v132 ^ v63, 25);
                v65 = -1028477387 * ((-2048144789 * (v132 ^ v63 ^ v64)) ^ ((-2048144789 * (v132 ^ v63 ^ v64)) >> 13));
                v66 = v60 ^ v65 ^ HIWORD(v65);
                v67 = __ROR4__(v131 ^ v66, 25);
                v68 = -1028477387 * ((-2048144789 * (v131 ^ v66 ^ v67)) ^ ((-2048144789 * (v131 ^ v66 ^ v67)) >> 13));
                v69 = v63 ^ v68 ^ HIWORD(v68);
                v70 = __ROR4__(v130 ^ v69, 25);
                v71 = -1028477387 * ((-2048144789 * (v130 ^ v69 ^ v70)) ^ ((-2048144789 * (v130 ^ v69 ^ v70)) >> 13));
                v72 = v66 ^ v71 ^ HIWORD(v71);
                v73 = __ROR4__(v129 ^ v72, 25);
                v74 = -1028477387 * ((-2048144789 * (v129 ^ v72 ^ v73)) ^ ((-2048144789 * (v129 ^ v72 ^ v73)) >> 13));
                v75 = v69 ^ v74 ^ ((unsigned __int64)(unsigned int)v74 >> 16);
                v76 = v72;
                v77 = v75 << 32;
              }
              else
              {
                v78 = __ROR4__(v129 ^ v29, 25);
                v79 = v28
                    ^ (-1028477387 * ((-2048144789 * (v129 ^ v29 ^ v78)) ^ ((-2048144789 * (v129 ^ v29 ^ v78)) >> 13)))
                    ^ ((-1028477387 * ((-2048144789 * (v129 ^ v29 ^ v78)) ^ ((-2048144789 * (v129 ^ v29 ^ v78)) >> 13))) >> 16);
                v80 = __ROR4__(v130 ^ v79, 25);
                v81 = -1028477387 * ((-2048144789 * (v130 ^ v79 ^ v80)) ^ ((-2048144789 * (v130 ^ v79 ^ v80)) >> 13));
                v82 = v29 ^ v81 ^ HIWORD(v81);
                v83 = __ROR4__(v82 ^ v131, 25);
                v84 = (-1028477387 * ((-2048144789 * (v82 ^ v131 ^ v83)) ^ ((-2048144789 * (v82 ^ v131 ^ v83)) >> 13)))
                    ^ v79
                    ^ ((-1028477387 * ((-2048144789 * (v82 ^ v131 ^ v83)) ^ ((-2048144789 * (v82 ^ v131 ^ v83)) >> 13))) >> 16);
                v85 = __ROR4__(v132 ^ v84, 25);
                v86 = -1028477387 * ((-2048144789 * (v132 ^ v84 ^ v85)) ^ ((-2048144789 * (v132 ^ v84 ^ v85)) >> 13));
                v87 = v82 ^ v86 ^ HIWORD(v86);
                v88 = __ROR4__(v133 ^ v87, 25);
                v89 = -1028477387 * ((-2048144789 * (v133 ^ v87 ^ v88)) ^ ((-2048144789 * (v133 ^ v87 ^ v88)) >> 13));
                v90 = v84 ^ v89 ^ HIWORD(v89);
                v91 = __ROR4__(v134 ^ v90, 25);
                v92 = -1028477387 * ((-2048144789 * (v134 ^ v90 ^ v91)) ^ ((-2048144789 * (v134 ^ v90 ^ v91)) >> 13));
                v93 = v87 ^ v92 ^ HIWORD(v92);
                v94 = __ROR4__(v135 ^ v93, 25);
                v95 = -1028477387 * ((-2048144789 * (v135 ^ v93 ^ v94)) ^ ((-2048144789 * (v135 ^ v93 ^ v94)) >> 13));
                v96 = v90 ^ v95 ^ HIWORD(v95);
                v97 = __ROR4__(v136 ^ v96, 25);
                v98 = -1028477387 * ((-2048144789 * (v136 ^ v96 ^ v97)) ^ ((-2048144789 * (v136 ^ v96 ^ v97)) >> 13));
                v99 = v93 ^ v98 ^ HIWORD(v98);
                v100 = __ROR4__(v137 ^ v99, 25);
                v101 = -1028477387 * ((-2048144789 * (v137 ^ v99 ^ v100)) ^ ((-2048144789 * (v137 ^ v99 ^ v100)) >> 13));
                v102 = v96 ^ v101 ^ HIWORD(v101);
                v103 = __ROR4__(v138 ^ v102, 25);
                v104 = -1028477387
                     * ((-2048144789 * (v138 ^ v102 ^ v103)) ^ ((-2048144789 * (v138 ^ v102 ^ v103)) >> 13));
                v105 = v99 ^ v104 ^ HIWORD(v104);
                v106 = __ROR4__(v139 ^ v105, 25);
                v107 = -1028477387
                     * ((-2048144789 * (v139 ^ v105 ^ v106)) ^ ((-2048144789 * (v139 ^ v105 ^ v106)) >> 13));
                v108 = v102 ^ v107 ^ HIWORD(v107);
                v109 = __ROR4__(v140 ^ v108, 25);
                v110 = -1028477387
                     * ((-2048144789 * (v140 ^ v108 ^ v109)) ^ ((-2048144789 * (v140 ^ v108 ^ v109)) >> 13));
                v111 = v105 ^ v110 ^ HIWORD(v110);
                v112 = __ROR4__(v141 ^ v111, 25);
                v113 = -1028477387
                     * ((-2048144789 * (v141 ^ v111 ^ v112)) ^ ((-2048144789 * (v141 ^ v111 ^ v112)) >> 13));
                v114 = v108 ^ v113 ^ HIWORD(v113);
                v115 = __ROR4__(v142 ^ v114, 25);
                v116 = -1028477387
                     * ((-2048144789 * (v142 ^ v114 ^ v115)) ^ ((-2048144789 * (v142 ^ v114 ^ v115)) >> 13));
                v117 = v111 ^ v116 ^ HIWORD(v116);
                v118 = __ROR4__(v143 ^ v117, 25);
                v119 = -1028477387
                     * ((-2048144789 * (v143 ^ v117 ^ v118)) ^ ((-2048144789 * (v143 ^ v117 ^ v118)) >> 13));
                v120 = v114 ^ v119 ^ HIWORD(v119);
                v121 = __ROR4__(v144 ^ v120, 25);
                v122 = -1028477387
                     * ((-2048144789 * (v144 ^ v120 ^ v121)) ^ ((-2048144789 * (v144 ^ v120 ^ v121)) >> 13));
                v77 = v117 ^ v122 ^ ((unsigned __int64)(unsigned int)v122 >> 16);
                v76 = (unsigned __int64)v120 << 32;
              }
              v18 = Buffer;
              v123 = v76 | v77;
              Buffer[v19] = v123;
              v123 >>= 8;
              Buffer[v19 + 1] = v123;
              v123 >>= 8;
              Buffer[v19 + 2] = v123;
              v123 >>= 8;
              Buffer[v19 + 3] = v123;
              v123 >>= 8;
              Buffer[v19 + 4] = v123;
              v123 >>= 8;
              Buffer[v19 + 5] = v123;
              *(_WORD *)&Buffer[v19 + 6] = (unsigned int)v123 >> 8;
              v19 += 8LL;
            }
            while ( v19 < ElementCount );
            v124 = _acrt_iob_func(1u);
            fwrite(Buffer, 1u, ElementCount, v124);
          }
          free(v10);
          free(v18);
          return 0;
        }
        else
        {
LABEL_25:
          v15 = "ERR mem";
LABEL_20:
          puts(v15);
          return 3;
        }
      }
    }
  }
  puts("ERR key");
  return 2;
}

// ---- 0x1400022A0 main (size=1573) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // r8
  __int64 v10; // rbx
  __int64 v11; // rcx
  char v12; // al
  char v14; // al
  int v15; // ebx
  __int64 v16; // rcx
  char v17; // al
  int v18; // edi
  int v19; // r9d
  int i; // r8d
  unsigned __int64 v21; // rax
  char v22; // r10
  __int64 v23; // rcx
  unsigned __int64 v24; // rax
  char v25; // r11
  __int64 v26; // rcx
  unsigned __int64 v27; // rax
  char v28; // di
  __int64 v29; // rcx
  unsigned __int64 v30; // rax
  char v31; // si
  __int64 v32; // rcx
  unsigned __int64 v33; // rax
  char v34; // r14
  __int64 v35; // rcx
  char v36; // r15
  __int64 v37; // rcx
  char v38; // r12
  __int64 v39; // rcx
  char v40; // r13
  __int64 v41; // rdx
  unsigned __int64 v42; // rdx
  __int64 v43; // rax
  __int64 v44; // rdx
  unsigned __int64 v45; // rdx
  __int64 v46; // rax
  __int64 v47; // rdx
  unsigned __int64 v48; // rdx
  __int64 v49; // rax
  __int64 v50; // rdx
  unsigned __int64 v51; // rdx
  __int64 v52; // rax
  __int64 v53; // rdx
  unsigned __int64 v54; // rdx
  __int64 v55; // rax
  __int64 v56; // rdx
  unsigned __int64 v57; // rdx
  __int64 v58; // rax
  __int64 v59; // rdx
  unsigned __int64 v60; // rdx
  __int64 v61; // rax
  __int64 v62; // rdx
  unsigned __int64 v63; // rdx
  __int64 v64; // rcx
  const char *v65; // rcx
  __int128 v66; // [rsp+20h] [rbp-29h] BYREF
  __int128 v67; // [rsp+30h] [rbp-19h] BYREF
  _DWORD v68[4]; // [rsp+40h] [rbp-9h] BYREF
  char Buffer[40]; // [rsp+50h] [rbp+7h] BYREF

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc == 3 )
  {
    v9 = argv[1];
    v10 = 0;
    v11 = 0;
    while ( 1 )
    {
      v12 = v9[v11++];
      if ( v12 != aEnc[v11 - 1] )
        break;
      if ( v11 == 4 )
        return sub_1400019A0(0, argv[2]);
    }
    while ( 1 )
    {
      v14 = v9[v10++];
      if ( v14 != aDec[v10 - 1] )
        break;
      if ( v10 == 4 )
        return sub_1400019A0(1, argv[2]);
    }
  }
  else if ( argc == 4 )
  {
    v15 = 0;
    v16 = 0;
    while ( 1 )
    {
      v17 = argv[1][v16++];
      if ( v17 != aPow[v16 - 1] )
        break;
      if ( v16 == 4 )
      {
        if ( !sub_1400018A0(argv[2], (__int64)&v67) || !sub_1400018A0(argv[3], (__int64)v68) )
        {
          v65 = "ERR hex";
          goto LABEL_88;
        }
        v18 = 126;
        v66 = 1u;
        do
        {
          sub_140001340(&v66, (unsigned int *)&v66, (unsigned int *)&v66);
          if ( ((v68[(unsigned __int64)(unsigned int)v18 >> 5] >> v18) & 1) != 0 )
            sub_140001340(&v66, (unsigned int *)&v66, (unsigned int *)&v67);
          --v18;
        }
        while ( v18 >= 0 );
        v19 = 0;
        for ( i = 31; i >= 0; i -= 16 )
        {
          v21 = (unsigned __int64)(unsigned int)i >> 3;
          v22 = 4 * (i & 7);
          if ( ((*((_DWORD *)&v66 + v21) >> v22) & 0xF) != 0 || v19 != 0 || i == 0 )
          {
            v19 = 1;
            v23 = v15++;
            Buffer[v23] = a0123456789abcd[(*((_DWORD *)&v66 + v21) >> (4 * (i & 7))) & 0xF];
          }
          v24 = (unsigned __int64)(unsigned int)(i - 1) >> 3;
          v25 = 4 * ((i - 1) & 7);
          if ( ((*((_DWORD *)&v66 + v24) >> v25) & 0xF) != 0 || v19 != 0 || i == 1 )
          {
            v26 = v15++;
            v19 = 1;
            Buffer[v26] = a0123456789abcd[(*((_DWORD *)&v66 + v24) >> (4 * ((i - 1) & 7))) & 0xF];
          }
          v27 = (unsigned __int64)(unsigned int)(i - 2) >> 3;
          v28 = 4 * ((i - 2) & 7);
          if ( ((*((_DWORD *)&v66 + v27) >> v28) & 0xF) != 0 || v19 != 0 || i == 2 )
          {
            v19 = 1;
            v29 = v15++;
            Buffer[v29] = a0123456789abcd[(*((_DWORD *)&v66 + v27) >> (4 * ((i - 2) & 7))) & 0xF];
          }
          v30 = (unsigned __int64)(unsigned int)(i - 3) >> 3;
          v31 = 4 * ((i - 3) & 7);
          if ( ((*((_DWORD *)&v66 + v30) >> v31) & 0xF) != 0 || v19 != 0 || i == 3 )
          {
            v19 = 1;
            v32 = v15++;
            Buffer[v32] = a0123456789abcd[(*((_DWORD *)&v66 + v30) >> (4 * ((i - 3) & 7))) & 0xF];
          }
          v33 = (unsigned __int64)(unsigned int)(i - 4) >> 3;
          v34 = 4 * ((i - 4) & 7);
          if ( ((*((_DWORD *)&v66 + v33) >> v34) & 0xF) != 0 || v19 != 0 || i == 4 )
          {
            v19 = 1;
            v35 = v15++;
            Buffer[v35] = a0123456789abcd[(*((_DWORD *)&v66 + v33) >> (4 * ((i - 4) & 7))) & 0xF];
          }
          v36 = 4 * ((i + 3) & 7);
          if ( ((*((_DWORD *)&v66 + ((unsigned __int64)(unsigned int)(i - 5) >> 3)) >> v36) & 0xF) != 0
            || v19 != 0
            || i == 5 )
          {
            v19 = 1;
            v37 = v15++;
            Buffer[v37] = a0123456789abcd[(*((_DWORD *)&v66 + ((unsigned __int64)(unsigned int)(i - 5) >> 3)) >> (4 * ((i + 3) & 7)))
                                        & 0xF];
          }
          v38 = 4 * ((i + 2) & 7);
          if ( ((*((_DWORD *)&v66 + ((unsigned __int64)(unsigned int)(i - 6) >> 3)) >> v38) & 0xF) != 0
            || v19 != 0
            || i == 6 )
          {
            v19 = 1;
            v39 = v15++;
            Buffer[v39] = a0123456789abcd[(*((_DWORD *)&v66 + ((unsigned __int64)(unsigned int)(i - 6) >> 3)) >> (4 * ((i + 2) & 7)))
                                        & 0xF];
          }
          v40 = 4 * ((i + 1) & 7);
          if ( ((*((_DWORD *)&v66 + ((unsigned __int64)(unsigned int)(i - 7) >> 3)) >> v40) & 0xF) != 0
            || v19 != 0
            || i == 7 )
          {
            v41 = v15++;
            v19 = 1;
            Buffer[v41] = a0123456789abcd[(*((_DWORD *)&v66 + ((unsigned __int64)(unsigned int)(i - 7) >> 3)) >> (4 * ((i + 1) & 7)))
                                        & 0xF];
          }
          v42 = (unsigned __int64)(unsigned int)(i - 8) >> 3;
          v43 = (*((_DWORD *)&v66 + v42) >> v22) & 0xF;
          if ( ((*((_DWORD *)&v66 + v42) >> v22) & 0xF) != 0 || v19 != 0 || i == 8 )
          {
            v44 = v15++;
            v19 = 1;
            Buffer[v44] = a0123456789abcd[v43];
          }
          v45 = (unsigned __int64)(unsigned int)(i - 9) >> 3;
          v46 = (*((_DWORD *)&v66 + v45) >> v25) & 0xF;
          if ( ((*((_DWORD *)&v66 + v45) >> v25) & 0xF) != 0 || v19 != 0 || i == 9 )
          {
            v47 = v15++;
            v19 = 1;
            Buffer[v47] = a0123456789abcd[v46];
          }
          v48 = (unsigned __int64)(unsigned int)(i - 10) >> 3;
          v49 = (*((_DWORD *)&v66 + v48) >> v28) & 0xF;
          if ( ((*((_DWORD *)&v66 + v48) >> v28) & 0xF) != 0 || v19 != 0 || i == 10 )
          {
            v19 = 1;
            v50 = v15++;
            Buffer[v50] = a0123456789abcd[v49];
          }
          v51 = (unsigned __int64)(unsigned int)(i - 11) >> 3;
          v52 = (*((_DWORD *)&v66 + v51) >> v31) & 0xF;
          if ( ((*((_DWORD *)&v66 + v51) >> v31) & 0xF) != 0 || v19 != 0 || i == 11 )
          {
            v19 = 1;
            v53 = v15++;
            Buffer[v53] = a0123456789abcd[v52];
          }
          v54 = (unsigned __int64)(unsigned int)(i - 12) >> 3;
          v55 = (*((_DWORD *)&v66 + v54) >> v34) & 0xF;
          if ( ((*((_DWORD *)&v66 + v54) >> v34) & 0xF) != 0 || v19 != 0 || i == 12 )
          {
            v19 = 1;
            v56 = v15++;
            Buffer[v56] = a0123456789abcd[v55];
          }
          v57 = (unsigned __int64)(unsigned int)(i - 13) >> 3;
          v58 = (*((_DWORD *)&v66 + v57) >> v36) & 0xF;
          if ( ((*((_DWORD *)&v66 + v57) >> v36) & 0xF) != 0 || v19 != 0 || i == 13 )
          {
            v19 = 1;
            v59 = v15++;
            Buffer[v59] = a0123456789abcd[v58];
          }
          v60 = (unsigned __int64)(unsigned int)(i - 14) >> 3;
          v61 = (*((_DWORD *)&v66 + v60) >> v38) & 0xF;
          if ( ((*((_DWORD *)&v66 + v60) >> v38) & 0xF) != 0 || v19 != 0 || i == 14 )
          {
            v19 = 1;
            v62 = v15++;
            Buffer[v62] = a0123456789abcd[v61];
          }
          v63 = (unsigned __int64)(unsigned int)(i - 15) >> 3;
          if ( ((*((_DWORD *)&v66 + v63) >> v40) & 0xF) != 0 || v19 != 0 || i == 15 )
          {
            v19 = 1;
            v64 = v15++;
            Buffer[v64] = a0123456789abcd[(*((_DWORD *)&v66 + v63) >> v40) & 0xF];
          }
        }
        Buffer[v15] = 0;
        puts(Buffer);
        return 0;
      }
    }
  }
  v65 = "ERR usage";
LABEL_88:
  puts(v65);
  return 2;
}

// ---- 0x140002B97 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002EC0 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002F10 nullsub_2 (size=1) ----
void nullsub_2()
{
  ;
}

// ---- 0x140003460 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003480 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
