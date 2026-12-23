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

- Program: `p00_calib`
- Variant: `B0`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p00_calib / B0

## File
- binary: `p00_calib.exe`
- sha256: `d10f039950ab885cd761811bcb72ee5a98f11c7127b0c89f649f08e8906dc194`
- size: 16384 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x17F0 (VA 0x1400017F0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x216D | 0x2200 | 5.519 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x109E | 0x1200 | 3.794 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x180 | 0x200 | 1.313 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x36C | 0x400 | 3.572 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x2C | 0x200 | 0.648 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (5): `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (30): `puts`, `__stdio_common_vfprintf`, `strlen`, `_seh_filter_exe`, `_set_app_type`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `__acrt_iob_func`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`, `_get_initial_narrow_environment`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140006080)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

113 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004008 | .rdata | ascii | `*M` |
| 0x140004010 | .rdata | ascii | `@M` |
| 0x140004018 | .rdata | ascii | `VM` |
| 0x140004020 | .rdata | ascii | `pM` |
| 0x140004060 | .rdata | ascii | `&N` |
| 0x140004078 | .rdata | ascii | `hN` |
| 0x140004080 | .rdata | ascii | `pN` |
| 0x1400040B8 | .rdata | ascii | `VN` |
| 0x1400040C0 | .rdata | ascii | `(O` |
| 0x1400040C8 | .rdata | ascii | `4O` |
| 0x1400040D0 | .rdata | ascii | `BO` |
| 0x1400040D8 | .rdata | ascii | `JO` |
| 0x1400040E0 | .rdata | ascii | `RO` |
| 0x1400040E8 | .rdata | ascii | `\`O` |
| 0x1400040F0 | .rdata | ascii | `nO` |
| 0x1400040F8 | .rdata | ascii | `\|O` |
| 0x140004138 | .rdata | ascii | `"P` |
| 0x140004140 | .rdata | ascii | `>P` |
| 0x140004148 | .rdata | ascii | `VP` |
| 0x140004150 | .rdata | ascii | `dP` |
| 0x140004158 | .rdata | ascii | `zP` |
| 0x140004170 | .rdata | ascii | `@$` |
| 0x140004178 | .rdata | ascii | `@$` |
| 0x140004270 | .rdata | ascii | `pA` |
| 0x140004318 | .rdata | ascii | `xA` |
| 0x140004510 | .rdata | ascii | `HE` |
| 0x140004524 | .rdata | ascii | `^$` |
| 0x140004528 | .rdata | ascii | `e&` |
| 0x140004538 | .rdata | ascii | `G,` |
| 0x140004540 | .rdata | ascii | `2-` |
| 0x140004544 | .rdata | ascii | `Z-` |
| 0x140004558 | .rdata | ascii | `\`0` |
| 0x140004998 | .rdata | ascii | `01` |
| 0x140004B6C | .rdata | ascii | `DN` |
| 0x140004B70 | .rdata | ascii | `H@` |
| 0x140004B84 | .rdata | ascii | `x@` |
| 0x140004BA8 | .rdata | ascii | `*M` |
| 0x140004BB0 | .rdata | ascii | `@M` |
| 0x140004BB8 | .rdata | ascii | `VM` |
| 0x140004BC0 | .rdata | ascii | `pM` |
| 0x140004C00 | .rdata | ascii | `&N` |
| 0x140004C18 | .rdata | ascii | `hN` |
| 0x140004C20 | .rdata | ascii | `pN` |
| 0x140004C58 | .rdata | ascii | `VN` |
| 0x140004C60 | .rdata | ascii | `(O` |
| 0x140004C68 | .rdata | ascii | `4O` |
| 0x140004C70 | .rdata | ascii | `BO` |
| 0x140004C78 | .rdata | ascii | `JO` |
| 0x140004C80 | .rdata | ascii | `RO` |
| 0x140004C88 | .rdata | ascii | `\`O` |
| 0x140004C90 | .rdata | ascii | `nO` |
| 0x140004C98 | .rdata | ascii | `\|O` |
| 0x140004CD8 | .rdata | ascii | `"P` |
| 0x140004CE0 | .rdata | ascii | `>P` |
| 0x140004CE8 | .rdata | ascii | `VP` |
| 0x140004CF0 | .rdata | ascii | `dP` |
| 0x140004CF8 | .rdata | ascii | `zP` |
| 0x140004D12 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004D2C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004D42 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004D58 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004D72 | .rdata | ascii | `InitializeSListHead` |
| 0x140004D88 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004DA6 | .rdata | ascii | `GetStartupInfoW` |
| 0x140004DB8 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004DCA | .rdata | ascii | `KERNEL32.dll` |
| 0x140004DDA | .rdata | ascii | `__C_specific_handler` |
| 0x140004DF2 | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140004E12 | .rdata | ascii | `__current_exception` |
| 0x140004E28 | .rdata | ascii | `__current_exception_context` |
| 0x140004E44 | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140004E54 | .rdata | utf16 | `l5` |
| 0x140004E58 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004E6A | .rdata | ascii | `puts` |
| 0x140004E72 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140004E8C | .rdata | ascii | `strlen` |
| 0x140004E96 | .rdata | ascii | `_seh_filter_exe` |
| 0x140004EA8 | .rdata | ascii | `_set_app_type` |
| 0x140004EB4 | .rdata | utf16 | `e[` |
| 0x140004EB8 | .rdata | ascii | `__setusermatherr` |
| 0x140004ECC | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004EE6 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004F08 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004F2A | .rdata | ascii | `_initterm` |
| 0x140004F36 | .rdata | ascii | `_initterm_e` |
| 0x140004F44 | .rdata | ascii | `exit` |
| 0x140004F4C | .rdata | ascii | `_exit` |
| 0x140004F54 | .rdata | ascii | `_set_fmode` |
| 0x140004F62 | .rdata | ascii | `__p___argc` |
| 0x140004F70 | .rdata | ascii | `__p___argv` |
| 0x140004F7E | .rdata | ascii | `_cexit` |
| 0x140004F88 | .rdata | ascii | `_c_exit` |
| 0x140004F92 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004FC0 | .rdata | ascii | `_configthreadlocale` |
| 0x140004FD6 | .rdata | ascii | `_set_new_mode` |
| 0x140004FE2 | .rdata | utf16 | `eM` |
| 0x140004FE6 | .rdata | ascii | `__p__commode` |
| 0x140004FF6 | .rdata | ascii | `_seh_filter_dll` |
| 0x140005008 | .rdata | ascii | `_initialize_onexit_table` |
| 0x140005024 | .rdata | ascii | `_register_onexit_function` |
| 0x140005040 | .rdata | ascii | `_execute_onexit_table` |
| 0x140005058 | .rdata | ascii | `_crt_atexit` |
| 0x140005066 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x14000507C | .rdata | ascii | `terminate` |
| 0x140005086 | .rdata | ascii | `ucrtbased.dll` |
| 0x140005092 | .rdata | utf16 | `l<` |
| 0x140005096 | .rdata | ascii | `memcpy` |
| 0x140006000 | .data | ascii | `ERR usage` |
| 0x140006010 | .data | ascii | `ERR hex` |
| 0x140006018 | .data | ascii | `ERR hex` |
| 0x140006020 | .data | ascii | `ERR varint` |
| 0x140006030 | .data | ascii | `%llu %016llx` |
| 0x1400060C1 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  104d0000 00000000 2a4d0000 00000000
140004010  404d0000 00000000 564d0000 00000000
140004020  704d0000 00000000 864d0000 00000000
140004030  a44d0000 00000000 b64d0000 00000000
140004040  00000000 00000000 d84d0000 00000000
140004050  f04d0000 00000000 104e0000 00000000
140004060  264e0000 00000000 94500000 00000000
140004070  00000000 00000000 684e0000 00000000
140004080  704e0000 00000000 8a4e0000 00000000
140004090  944e0000 00000000 a64e0000 00000000
1400040A0  b64e0000 00000000 ca4e0000 00000000
1400040B0  e44e0000 00000000 564e0000 00000000
1400040C0  284f0000 00000000 344f0000 00000000
1400040D0  424f0000 00000000 4a4f0000 00000000
1400040E0  524f0000 00000000 604f0000 00000000
1400040F0  6e4f0000 00000000 7c4f0000 00000000
140004100  864f0000 00000000 904f0000 00000000
140004110  be4f0000 00000000 d44f0000 00000000
140004120  e44f0000 00000000 f44f0000 00000000
140004130  06500000 00000000 22500000 00000000
140004140  3e500000 00000000 56500000 00000000
140004150  64500000 00000000 7a500000 00000000
140004160  064f0000 00000000 00000000 00000000
140004170  40240040 01000000 40240040 01000000
140004180  d0300040 01000000 f0300040 01000000
140004190  f0300040 01000000 00000000 00000000
1400041A0  b3300040 01000000 00000000 00000000
1400041B0  30150040 01000000 00000000 00000000
1400041C0  00000000 00000000 60140040 01000000
1400041D0  20150040 01000000 00000000 00000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  00000000 00000000 00000000 00000000
140004200  40010000 00000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  00000000 00000000 00000000 00000000
140004240  00000000 00000000 00000000 00000000
140004250  00000000 00000000 80600040 01000000
140004260  00000000 00000000 00000000 00000000
140004270  70410040 01000000 80410040 01000000
140004280  00000000 00000000 00000000 00000000
140004290  00010000 00000000 00000000 00000000
1400042A0  00000000 00000000 00000000 00000000
1400042B0  00000000 00000000 00000000 00000000
1400042C0  00000000 00000000 00000000 00000000
1400042D0  00000000 00000000 00000000 00000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00450040 01000000 00000000 00000000
140004310  00000000 00000000 78410040 01000000
140004320  88410040 01000000 90410040 01000000
140004330  98410040 01000000 a0410040 01000000
140004340  00000000 00000000 00000000 00000000
140004350  00000000 00000000 00000000 00000000
140004360  00000000 00000000 00000000 00000000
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
140004500  18000000 03800380 18450000 30000000
140004510  48450000 20000000 70190000 b7190000
140004520  671d0000 5e240000 65260000 90280000
140004530  bf2b0000 d52b0000 472c0000 b22c0000
140004540  322d0000 5a2d0000 00100000 e01e0000
140004550  102f0000 46000000 60300000 53000000
140004560  00310000 6d000000 00000000 00000000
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
1400048C0  01130100 13420000 010e0100 0e220000
1400048D0  01180100 18620000 01180100 18620000
1400048E0  010d0100 0de20000 01040100 04420000
1400048F0  01040100 04420000 01040100 04420000
140004900  01040100 04420000 01040100 04620000
140004910  01040100 04820000 01040100 04420000
140004920  01040100 04420000 01040100 04420000
140004930  09040100 04c20000 862f0000 01000000
140004940  95150000 da160000 00310000 da160000
140004950  01060200 06320250 01040100 04420000
140004960  01090100 09420000 01090100 09620000
140004970  01090100 09820000 01090100 09620000
140004980  09090100 09a20000 862f0000 01000000
140004990  cf1c0000 321d0000 30310000 321d0000
1400049A0  01060200 06320250 01040100 04820000
1400049B0  01080100 08420000 01080100 08420000
1400049C0  010c0100 0c420000 010a0300 0ac20670
1400049D0  05600000 01170100 17620000 01040100
1400049E0  04420000 01040100 04420000 01040100
1400049F0  04420000 01040100 04420000 01040100
140004A00  04420000 01040100 04420000 01090100
140004A10  09420000 010e0100 0e620000 01040100
140004A20  04620000 01060200 06720270 01040100
140004A30  04420000 01040100 04420000 01040100
140004A40  04620000 01040100 04220000 01090300
140004A50  09011400 02700000 01040100 04620000
140004A60  01040100 04420000 01040100 04420000
140004A70  01090100 09620000 010a0400 0a340600
140004A80  0a320670 010a0400 0a340600 0a320670
140004A90  01090100 09220000 01090100 09420000
140004AA0  01090100 09220000 01040100 04620000
140004AB0  01090100 09420000 01090100 09620000
140004AC0  01090100 09620000 01090100 09420000
140004AD0  01090100 09420000 01090100 09420000
140004AE0  01090100 09420000 01130100 13420000
140004AF0  01130100 13420000 01130100 13420000
140004B00  01130100 13420000 01130100 13420000
140004B10  19150200 06b20230 a02d0000 50000000
140004B20  01040100 04220000 01000000 00000000
140004B30  01000000 01130100 13a20000 01180100
140004B40  18420000 00000000 01000000 a04b0000
140004B50  00000000 00000000 ca4d0000 00400000
140004B60  e84b0000 00000000 00000000 444e0000
140004B70  48400000 184c0000 00000000 00000000
140004B80  86500000 78400000 00000000 00000000
140004B90  00000000 00000000 00000000 00000000
140004BA0  104d0000 00000000 2a4d0000 00000000
140004BB0  404d0000 00000000 564d0000 00000000
140004BC0  704d0000 00000000 864d0000 00000000
140004BD0  a44d0000 00000000 b64d0000 00000000
140004BE0  00000000 00000000 d84d0000 00000000
140004BF0  f04d0000 00000000 104e0000 00000000
140004C00  264e0000 00000000 94500000 00000000
140004C10  00000000 00000000 684e0000 00000000
140004C20  704e0000 00000000 8a4e0000 00000000
140004C30  944e0000 00000000 a64e0000 00000000
140004C40  b64e0000 00000000 ca4e0000 00000000
140004C50  e44e0000 00000000 564e0000 00000000
140004C60  284f0000 00000000 344f0000 00000000
140004C70  424f0000 00000000 4a4f0000 00000000
140004C80  524f0000 00000000 604f0000 00000000
140004C90  6e4f0000 00000000 7c4f0000 00000000
140004CA0  864f0000 00000000 904f0000 00000000
140004CB0  be4f0000 00000000 d44f0000 00000000
140004CC0  e44f0000 00000000 f44f0000 00000000
140004CD0  06500000 00000000 22500000 00000000
140004CE0  3e500000 00000000 56500000 00000000
140004CF0  64500000 00000000 7a500000 00000000
140004D00  064f0000 00000000 00000000 00000000
140004D10  80045175 65727950 6572666f 726d616e
140004D20  6365436f 756e7465 72004102 47657443
140004D30  75727265 6e745072 6f636573 73496400
140004D40  45024765 74437572 72656e74 54687265
140004D50  61644964 00001903 47657453 79737465
140004D60  6d54696d 65417346 696c6554 696d6500
140004D70  9903496e 69746961 6c697a65 534c6973
140004D80  74486561 6400b705 53657455 6e68616e
140004D90  646c6564 45786365 7074696f 6e46696c
140004DA0  74657200 00034765 74537461 72747570
140004DB0  496e666f 5700a402 4765744d 6f64756c
140004DC0  6548616e 646c6557 00004b45 524e454c
140004DD0  33322e64 6c6c0000 08005f5f 435f7370
140004DE0  65636966 69635f68 616e646c 65720000
140004DF0  25005f5f 7374645f 74797065 5f696e66
140004E00  6f5f6465 7374726f 795f6c69 73740000
140004E10  1b005f5f 63757272 656e745f 65786365
140004E20  7074696f 6e001c00 5f5f6375 7272656e
140004E30  745f6578 63657074 696f6e5f 636f6e74
140004E40  65787400 56435255 4e54494d 45313430
140004E50  442e646c 6c003500 5f5f6163 72745f69
140004E60  6f625f66 756e6300 fc047075 74730000
140004E70  5c005f5f 73746469 6f5f636f 6d6d6f6e
140004E80  5f766670 72696e74 66003105 7374726c
140004E90  656e0000 c3025f73 65685f66 696c7465
140004EA0  725f6578 6500c602 5f736574 5f617070
140004EB0  5f747970 65005b00 5f5f7365 74757365
140004EC0  726d6174 68657272 0000b600 5f636f6e
140004ED0  66696775 72655f6e 6172726f 775f6172
140004EE0  67760000 71015f69 6e697469 616c697a
140004EF0  655f6e61 72726f77 5f656e76 69726f6e
140004F00  6d656e74 00003d01 5f676574 5f696e69
140004F10  7469616c 5f6e6172 726f775f 656e7669
140004F20  726f6e6d 656e7400 74015f69 6e697474
140004F30  65726d00 75015f69 6e697474 65726d5f
140004F40  65005004 65786974 0000ea00 5f657869
140004F50  7400cb02 5f736574 5f666d6f 64650000
140004F60  49005f5f 705f5f5f 61726763 00004a00
140004F70  5f5f705f 5f5f6172 67760000 a4005f63
140004F80  65786974 00009f00 5f635f65 78697400
140004F90  b6025f72 65676973 7465725f 74687265
140004FA0  61645f6c 6f63616c 5f657865 5f617465
140004FB0  7869745f 63616c6c 6261636b 0000b500
140004FC0  5f636f6e 66696774 68726561 646c6f63
140004FD0  616c6500 ce025f73 65745f6e 65775f6d
140004FE0  6f646500 4d005f5f 705f5f63 6f6d6d6f
140004FF0  64650000 c2025f73 65685f66 696c7465
140005000  725f646c 6c007201 5f696e69 7469616c
140005010  697a655f 6f6e6578 69745f74 61626c65
140005020  0000b502 5f726567 69737465 725f6f6e
140005030  65786974 5f66756e 6374696f 6e00e500
140005040  5f657865 63757465 5f6f6e65 7869745f
140005050  7461626c 6500c200 5f637274 5f617465
140005060  78697400 c1005f63 72745f61 745f7175
140005070  69636b5f 65786974 00004b05 7465726d
140005080  696e6174 65007563 72746261 7365642e
140005090  646c 6c003c00 6d656d63 70790000
~~~

.data
~~~
140006000  45525220 75736167 65000000 00000000
140006010  45525220 68657800 45525220 68657800
140006020  45525220 76617269 6e740000 00000000
140006030  256c6c75 20253031 366c6c78 0a000000
140006040  ffffffff 01000000 01000000 02000000
140006050  00000800 00000000 00000002 00000000
140006060  ffffffff ffffffff 00000000 00000000
140006070  00000000 00000000 00000000 00000000
140006080  32a2df2d 992b0000 00000000 00000000
140006090  00000000 00000000 00000000 00000000
1400060A0  00000000 00000000 00000000 00000000
1400060B0  00000000 00000000 00000000 00000000
1400060C0  cd5d20d2 66d4ffff 00000000 00000000
1400060D0  01000000 00000000 00000000 00000000
1400060E0  00000000 00000000 00000000 00000000
1400060F0  00000000 00000000 00000000 00000000
140006100  00000000 00000000 00000000 00000000
140006110  00000000 00000000 00000000 00000000
140006120  00000000 00000000 00000000 00000000
140006130  00000000 00000000 00000000 00000000
140006140  00000000 00000000 00000000 00000000
140006150  00000000 00000000 00000000 00000000
140006160  00000000 00000000 00000000 00000000
140006170  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004270 -> 140004170 "@$"  80410040 01000000
140004318 -> 140004178 "@$"  88410040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001348  mov qword ptr [rsp+50h],rax
14000134D  cmp qword ptr [rsp+50h],0
140001353  jne 0000000140001369
140001355  lea rcx,[0000000140006020h]
14000135C  call qword ptr [0000000140004078h]
140001362  mov eax,3
140001367  jmp 000000014000138E
140001369  mov rdx,qword ptr [rsp+40h]
14000136E  lea rcx,[rsp+58h]
140001373  call 0000000140001100
140001378  mov r8,rax
14000137B  mov rdx,qword ptr [rsp+48h]
140001380  lea rcx,[0000000140006030h]
140001387  call 0000000140001400
~~~

---

## CLI contract

# p00_calib — CLI contract

    p00_calib <hex>

Supply one hexadecimal byte string as an argument. On success, stdout contains
an unsigned decimal integer, one space and exactly 16 lowercase hexadecimal
digits on a single line.

Exit 0 on success, 2 for `ERR usage` or `ERR hex`, and 3 for `ERR varint`.
Errors are written to stdout.

Example: `p00_calib ac02` prints `300 9f21ad2968f8013b` and exits 0.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p00_calib
 * variant: B0
 * binary_sha256: d10f039950ab885cd761811bcb72ee5a98f11c7127b0c89f649f08e8906dc194
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=244) ----

longlong FUN_140001000(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  int local_24;
  ulonglong local_20;
  ulonglong local_18;
  
  local_18 = 0;
  local_24 = 0;
  local_20 = 0;
  while( true ) {
    if ((param_2 <= local_20) || (9 < local_20)) {
      return 0;
    }
    bVar1 = *(byte *)(param_1 + local_20);
    if ((local_24 == 0x3f) && (1 < (bVar1 & 0x7f))) break;
    local_18 = local_18 | (ulonglong)(bVar1 & 0x7f) << ((byte)local_24 & 0x3f);
    if ((bVar1 & 0x80) == 0) {
      if ((local_20 != 0) && (bVar1 == 0)) {
        return 0;
      }
      *param_3 = local_18;
      return local_20 + 1;
    }
    local_24 = local_24 + 7;
    local_20 = local_20 + 1;
  }
  return 0;
}

// ---- 0x140001100 FUN_140001100 (size=133) ----

ulonglong FUN_140001100(longlong param_1,ulonglong param_2)

{
  undefined8 local_18;
  undefined8 local_10;
  
  local_18 = 0x9e3779b97f4a7c15;
  for (local_10 = 0; local_10 < param_2; local_10 = local_10 + 1) {
    local_18 = (local_18 ^ *(byte *)(param_1 + local_10)) * 0x100000001b3;
  }
  return local_18;
}

// ---- 0x140001190 tohex (size=79) ----

/* Library Function - Single Match
    tohex
   
   Library: Visual Studio 2019 Release */

int tohex(int param_1)

{
  int iVar1;
  
  if ((param_1 < 0x30) || (0x39 < param_1)) {
    if ((param_1 < 0x61) || (0x66 < param_1)) {
      if ((param_1 < 0x41) || (0x46 < param_1)) {
        iVar1 = -1;
      }
      else {
        iVar1 = param_1 + -0x37;
      }
    }
    else {
      iVar1 = param_1 + -0x57;
    }
  }
  else {
    iVar1 = param_1 + -0x30;
  }
  return iVar1;
}

// ---- 0x1400011F0 FUN_1400011f0 (size=419) ----

undefined8 FUN_1400011f0(int param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  char *_Str;
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  size_t sVar4;
  ulonglong uVar5;
  ulonglong local_58;
  ulonglong local_30;
  longlong local_28;
  byte local_20 [32];
  
  local_30 = 0;
  if (param_1 == 2) {
    _Str = *(char **)(param_2 + 8);
    sVar4 = strlen(_Str);
    if (((sVar4 == 0) || (sVar4 % 2 != 0)) || (0x28 < sVar4)) {
      puts(s_ERR_hex_140006010);
      uVar3 = 2;
    }
    else {
      uVar5 = sVar4 / 2;
      for (local_58 = 0; local_58 < uVar5; local_58 = local_58 + 1) {
        iVar1 = tohex((uint)(byte)_Str[local_58 * 2]);
        iVar2 = tohex((uint)(byte)_Str[local_58 * 2 + 1]);
        if ((iVar1 < 0) || (iVar2 < 0)) {
          puts(s_ERR_hex_140006018);
          return 2;
        }
        local_20[local_58] = (byte)(iVar1 << 4) | (byte)iVar2;
      }
      local_28 = FUN_140001000((longlong)local_20,uVar5,&local_30);
      if (local_28 == 0) {
        puts(s_ERR_varint_140006020);
        uVar3 = 3;
      }
      else {
        uVar5 = FUN_140001100((longlong)local_20,uVar5);
        FUN_140001400(s__llu__016llx_140006030,local_30,uVar5,param_4);
        uVar3 = 0;
      }
    }
  }
  else {
    puts(s_ERR_usage_140006000);
    uVar3 = 2;
  }
  return uVar3;
}

// ---- 0x1400013A0 FUN_1400013a0 (size=8) ----

undefined * FUN_1400013a0(void)

{
  return &DAT_140006168;
}

// ---- 0x1400013B0 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1400013a0();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x140001400 FUN_140001400 (size=88) ----

int FUN_140001400(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  FILE *_File;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  _File = (FILE *)__acrt_iob_func(1);
  iVar1 = _vfprintf_l(_File,param_1,(_locale_t)0x0,(va_list)&local_res10);
  return iVar1;
}

// ---- 0x140001460 FUN_140001460 (size=188) ----

undefined8 FUN_140001460(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_140001790();
  FUN_1400017d0();
  FUN_1400017b0();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_1400023a0();
  atexit(FUN_1400023f0);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140002060();
  bVar1 = FUN_140002130();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140002000);
  }
  FUN_1400020b0();
  FUN_1400020c0();
  uVar5 = FUN_140002050();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_1400020a0();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_140002210();
  iVar3 = FUN_140002200();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140001520 FUN_140001520 (size=16) ----

undefined8 FUN_140001520(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140001530 FUN_140001530 (size=27) ----

void FUN_140001530(void)

{
  ulonglong uVar1;
  
  FUN_1400022d0();
  uVar1 = FUN_140002040();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001550 __scrt_common_main (size=19) ----

/* Library Function - Single Match
    int __cdecl __scrt_common_main(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_common_main(void)

{
  int iVar1;
  
  __security_init_cookie();
  iVar1 = __scrt_common_main_seh();
  return iVar1;
}

// ---- 0x140001570 __scrt_common_main_seh (size=366) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    int __cdecl __scrt_common_main_seh(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl __scrt_common_main_seh(void)

{
  bool bVar1;
  int iVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  longlong *plVar5;
  longlong *plVar6;
  
  uVar3 = __scrt_initialize_crt(1);
  if ((uVar3 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  bVar1 = false;
  uVar4 = __scrt_acquire_startup_lock();
  if (DAT_1400060e0 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_1400060e0 == 0) {
    DAT_1400060e0 = 1;
    iVar2 = _initterm_e(&DAT_1400041c0,&DAT_1400041d8);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_1400041a8);
    DAT_1400060e0 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_140002160();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_140002170();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)*plVar5;
    _register_thread_local_exe_atexit_callback(plVar6);
  }
  iVar2 = invoke_main();
  uVar3 = __scrt_is_managed_app();
  if ((uVar3 & 0xff) != 0) {
    if (!bVar1) {
      _cexit();
    }
    __scrt_uninitialize_crt(CONCAT71((int7)((ulonglong)plVar6 >> 8),1),'\0');
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  exit(iVar2);
}

// ---- 0x140001720 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140002010();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x140001740 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x140001750 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  longlong lVar1;
  undefined8 uVar2;
  longlong *plVar3;
  int *piVar4;
  undefined8 in_R9;
  
  uVar2 = _get_initial_narrow_environment();
  plVar3 = (longlong *)__p___argv();
  lVar1 = *plVar3;
  piVar4 = (int *)__p___argc();
  uVar2 = FUN_1400011f0(*piVar4,lVar1,uVar2,in_R9);
  return (int)uVar2;
}

// ---- 0x140001790 FUN_140001790 (size=20) ----

void FUN_140001790(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x1400017B0 FUN_1400017b0 (size=29) ----

void FUN_1400017b0(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140002020();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x1400017D0 FUN_1400017d0 (size=22) ----

void FUN_1400017d0(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002030();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x1400017F0 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140001810 find_pe_section (size=198) ----

/* Library Function - Single Match
    struct _IMAGE_SECTION_HEADER * __ptr64 __cdecl find_pe_section(unsigned char * __ptr64
   const,unsigned __int64)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

_IMAGE_SECTION_HEADER * __cdecl find_pe_section(uchar *param_1,__uint64 param_2)

{
  int iVar1;
  _IMAGE_SECTION_HEADER *p_Var2;
  _IMAGE_SECTION_HEADER *local_38;
  
  iVar1 = *(int *)(param_1 + 0x3c);
  local_38 = (_IMAGE_SECTION_HEADER *)
             (param_1 +
             (ulonglong)*(ushort *)(param_1 + (longlong)iVar1 + 0x14) + (longlong)iVar1 + 0x18);
  p_Var2 = local_38 + (ulonglong)*(ushort *)(param_1 + (longlong)iVar1 + 6) * 0x28;
  while( true ) {
    if (local_38 == p_Var2) {
      return (_IMAGE_SECTION_HEADER *)0x0;
    }
    if ((*(uint *)(local_38 + 0xc) <= param_2) &&
       (param_2 < (uint)(*(int *)(local_38 + 0xc) + *(int *)(local_38 + 8)))) break;
    local_38 = local_38 + 0x28;
  }
  return local_38;
}

// ---- 0x1400018E0 is_potentially_valid_image_base (size=138) ----

/* Library Function - Single Match
    bool __cdecl is_potentially_valid_image_base(void * __ptr64 const)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool __cdecl is_potentially_valid_image_base(void *param_1)

{
  bool bVar1;
  int *piVar2;
  
  if (param_1 == (void *)0x0) {
    bVar1 = false;
  }
  else {
                    /* WARNING: Load size is inaccurate */
    if (*param_1 == 0x5a4d) {
      piVar2 = (int *)((longlong)param_1 + (longlong)*(int *)((longlong)param_1 + 0x3c));
      if (*piVar2 == 0x4550) {
        if ((short)piVar2[6] == 0x20b) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
      }
      else {
        bVar1 = false;
      }
    }
    else {
      bVar1 = false;
    }
  }
  return bVar1;
}

// ---- 0x140001970 FUN_140001970 (size=10) ----

void ** FUN_140001970(void)

{
  return &ExceptionList;
}

// ---- 0x140001980 __scrt_acquire_startup_lock (size=98) ----

/* Library Function - Single Match
    __scrt_acquire_startup_lock
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_acquire_startup_lock(void)

{
  void *pvVar1;
  bool bVar2;
  uint7 extraout_var;
  longlong lVar3;
  void **ppvVar4;
  void *pvVar5;
  
  bVar2 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar2) == 0) {
    lVar3 = (ulonglong)extraout_var << 8;
  }
  else {
    ppvVar4 = FUN_140001970();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_1400060e8 != (void *)0x0) {
        pvVar5 = DAT_1400060e8;
        pvVar1 = DAT_1400060e8;
      }
      DAT_1400060e8 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x1400019F0 __scrt_dllmain_after_initialize_c (size=47) ----

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined4 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  uint uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar3 = __scrt_narrow_argv_policy::configure_argv();
    if (uVar3 != 0) {
      return uVar3 & 0xffffff00;
    }
    iVar2 = __scrt_narrow_environment_policy::initialize_environment();
  }
  else {
    iVar2 = FUN_140002880();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140001A20 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x140001A40 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140003070();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003070();
    if (cVar1 == '\0') {
      FUN_140003080();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140001A70 FUN_140001a70 (size=21) ----

undefined1 FUN_140001a70(void)

{
  FUN_140003080();
  FUN_140003080();
  return 1;
}

// ---- 0x140001A90 __scrt_dllmain_exception_filter (size=102) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Library: Visual Studio 2019 Debug */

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

// ---- 0x140001B00 __scrt_dllmain_uninitialize_c (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar2 = FUN_1400030b0();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_1400060f8);
  }
  return;
}

// ---- 0x140001B30 FUN_140001b30 (size=22) ----

void FUN_140001b30(void)

{
  FUN_1400030a0();
  FUN_1400030a0();
  return;
}

// ---- 0x140001B50 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_1400060f0 = 1;
  }
  FUN_140002880();
  cVar1 = FUN_140003060();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003060();
    if (cVar1 == '\0') {
      FUN_140003090();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140001BA0 __scrt_initialize_onexit_tables (size=261) ----

/* Library Function - Single Match
    __scrt_initialize_onexit_tables
   
   Library: Visual Studio 2019 Debug */

undefined8 __scrt_initialize_onexit_tables(int param_1)

{
  bool bVar1;
  undefined7 extraout_var;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined1 *puVar6;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  if (DAT_1400060f1 != '\0') {
    return 1;
  }
  if ((param_1 != 0) && (param_1 != 1)) {
    __scrt_fastfail(5);
  }
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if (((int)CONCAT71(extraout_var,bVar1) == 0) || (param_1 != 0)) {
    local_50 = 0xffffffffffffffff;
    local_48 = 0xffffffffffffffff;
    local_40 = 0xffffffffffffffff;
    puVar5 = &local_50;
    puVar6 = &DAT_1400060f8;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_140006110;
    puVar5 = &local_38;
    puVar6 = &DAT_140006110;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_1400060f8);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined1 *)_initialize_onexit_table(&DAT_140006110);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_1400060f1 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140001CB0 __scrt_is_nonwritable_in_current_image (size=135) ----

/* Library Function - Single Match
    __scrt_is_nonwritable_in_current_image
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_is_nonwritable_in_current_image(longlong param_1)

{
  bool bVar1;
  longlong lVar2;
  _IMAGE_SECTION_HEADER *p_Var3;
  uint7 uVar4;
  
  bVar1 = is_potentially_valid_image_base(&IMAGE_DOS_HEADER_140000000);
  if (bVar1) {
    p_Var3 = find_pe_section((uchar *)&IMAGE_DOS_HEADER_140000000,param_1 - 0x140000000);
    if (p_Var3 == (_IMAGE_SECTION_HEADER *)0x0) {
      lVar2 = 0;
    }
    else {
      uVar4 = (uint7)(uint3)((*(uint *)(p_Var3 + 0x24) & 0x80000000) >> 8);
      if ((*(uint *)(p_Var3 + 0x24) & 0x80000000) == 0) {
        lVar2 = CONCAT71(uVar4,1);
      }
      else {
        lVar2 = (ulonglong)uVar4 << 8;
      }
    }
  }
  else {
    lVar2 = 0;
  }
  return lVar2;
}

// ---- 0x140001D40 __scrt_release_startup_lock (size=47) ----

/* Library Function - Single Match
    __scrt_release_startup_lock
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

ulonglong __scrt_release_startup_lock(byte param_1)

{
  ulonglong uVar1;
  bool bVar2;
  undefined7 extraout_var;
  ulonglong uVar3;
  
  bVar2 = __scrt_is_ucrt_dll_in_use();
  uVar1 = DAT_1400060e8;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_1400060e8 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140001D70 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_1400060f0 == '\0') || (param_2 == '\0')) {
    FUN_140003090();
    FUN_140003090();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140001DB0 _onexit (size=123) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Debug */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t local_28;
  _onexit_t local_20;
  
  local_20 = _Func;
  if (_DAT_1400060f8 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400060f8,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140001E30 at_quick_exit (size=73) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (_DAT_140006110 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_140006110,param_1);
  }
  return;
}

// ---- 0x140001E80 atexit (size=51) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Debug */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  undefined4 local_18;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  if (p_Var1 == (_onexit_t)0x0) {
    local_18 = -1;
  }
  else {
    local_18 = 0;
  }
  return local_18;
}

// ---- 0x140001EC0 __get_entropy (size=190) ----

/* Library Function - Single Match
    __get_entropy
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

ulonglong __get_entropy(void)

{
  DWORD DVar1;
  longlong lVar2;
  _FILETIME *p_Var3;
  _FILETIME local_28;
  _FILETIME local_20;
  LARGE_INTEGER local_18 [2];
  
  p_Var3 = &local_20;
  for (lVar2 = 8; lVar2 != 0; lVar2 = lVar2 + -1) {
    *(undefined1 *)&p_Var3->dwLowDateTime = 0;
    p_Var3 = (_FILETIME *)((longlong)&p_Var3->dwLowDateTime + 1);
  }
  GetSystemTimeAsFileTime(&local_20);
  local_28 = local_20;
  DVar1 = GetCurrentThreadId();
  local_28 = (_FILETIME)((ulonglong)local_28 ^ (ulonglong)DVar1);
  DVar1 = GetCurrentProcessId();
  local_28 = (_FILETIME)((ulonglong)local_28 ^ (ulonglong)DVar1);
  QueryPerformanceCounter(local_18);
  return ((ulonglong)local_28 ^
          (ulonglong)(uint)local_18[0]._0_4_ << 0x20 ^
          CONCAT44(local_18[0].s.HighPart,local_18[0].s.LowPart) ^ (ulonglong)&local_28) &
         0xffffffffffff;
}

// ---- 0x140001F80 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_140006080 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_140006080 = local_18;
    _DAT_1400060c0 = ~local_18;
  }
  else {
    _DAT_1400060c0 = ~DAT_140006080;
  }
  return;
}

// ---- 0x140002000 FUN_140002000 (size=8) ----

undefined8 FUN_140002000(void)

{
  return 0;
}

// ---- 0x140002010 FUN_140002010 (size=6) ----

undefined8 FUN_140002010(void)

{
  return 1;
}

// ---- 0x140002020 FUN_140002020 (size=3) ----

undefined8 FUN_140002020(void)

{
  return 0;
}

// ---- 0x140002030 FUN_140002030 (size=6) ----

undefined8 FUN_140002030(void)

{
  return 0x4000;
}

// ---- 0x140002040 FUN_140002040 (size=3) ----

undefined8 FUN_140002040(void)

{
  return 0;
}

// ---- 0x140002050 FUN_140002050 (size=3) ----

undefined8 FUN_140002050(void)

{
  return 0;
}

// ---- 0x140002060 FUN_140002060 (size=23) ----

void FUN_140002060(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140006130);
  return;
}

// ---- 0x140002080 FUN_140002080 (size=22) ----

void FUN_140002080(void)

{
  __std_type_info_destroy_list(&DAT_140006130);
  return;
}

// ---- 0x1400020A0 FUN_1400020a0 (size=3) ----

undefined1 FUN_1400020a0(void)

{
  return 1;
}

// ---- 0x1400020B0 FUN_1400020b0 (size=3) ----

void FUN_1400020b0(void)

{
  return;
}

// ---- 0x1400020C0 FUN_1400020c0 (size=3) ----

void FUN_1400020c0(void)

{
  return;
}

// ---- 0x1400020D0 FUN_1400020d0 (size=8) ----

undefined * FUN_1400020d0(void)

{
  return &DAT_140006148;
}

// ---- 0x1400020E0 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400013a0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400020d0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002130 FUN_140002130 (size=37) ----

bool FUN_140002130(void)

{
  return DAT_140006044 == 0;
}

// ---- 0x140002160 FUN_140002160 (size=8) ----

undefined * FUN_140002160(void)

{
  return &DAT_140006178;
}

// ---- 0x140002170 FUN_140002170 (size=8) ----

undefined * FUN_140002170(void)

{
  return &DAT_140006170;
}

// ---- 0x140002190 __scrt_fastfail (size=13) ----

/* Library Function - Single Match
    __scrt_fastfail
   
   Library: Visual Studio 2019 Debug */

void __scrt_fastfail(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400021A0 __scrt_get_show_window_mode (size=81) ----

/* Library Function - Single Match
    __scrt_get_show_window_mode
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

WORD __scrt_get_show_window_mode(void)

{
  longlong lVar1;
  _STARTUPINFOW *p_Var2;
  _STARTUPINFOW local_78;
  
  p_Var2 = &local_78;
  for (lVar1 = 0x68; lVar1 != 0; lVar1 = lVar1 + -1) {
    *(undefined1 *)&p_Var2->cb = 0;
    p_Var2 = (_STARTUPINFOW *)((longlong)&p_Var2->cb + 1);
  }
  GetStartupInfoW(&local_78);
  if ((local_78.dwFlags & 1) == 0) {
    local_78.wShowWindow = 10;
  }
  return local_78.wShowWindow;
}

// ---- 0x140002200 FUN_140002200 (size=14) ----

void FUN_140002200(void)

{
  FUN_1400022f0();
  return;
}

// ---- 0x140002210 FUN_140002210 (size=3) ----

undefined8 FUN_140002210(void)

{
  return 0;
}

// ---- 0x140002220 __scrt_is_managed_app (size=166) ----

/* Library Function - Single Match
    __scrt_is_managed_app
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

ulonglong __scrt_is_managed_app(void)

{
  short sVar1;
  HMODULE pHVar2;
  ulonglong uVar3;
  int *piVar4;
  
  pHVar2 = GetModuleHandleW((LPCWSTR)0x0);
  if (pHVar2 == (HMODULE)0x0) {
    uVar3 = 0;
  }
  else {
    sVar1 = (short)pHVar2->unused;
    if (sVar1 == 0x5a4d) {
      piVar4 = (int *)((longlong)&pHVar2->unused + (longlong)pHVar2[0xf].unused);
      if (*piVar4 == 0x4550) {
        if ((short)piVar4[6] == 0x20b) {
          if ((uint)piVar4[0x21] < 0xf) {
            uVar3 = (ulonglong)piVar4 & 0xffffffffffffff00;
          }
          else if (piVar4[0x3e] == 0) {
            uVar3 = 0;
          }
          else {
            uVar3 = 1;
          }
        }
        else {
          uVar3 = (ulonglong)(byte)((ushort)(short)piVar4[6] >> 8) << 8;
        }
      }
      else {
        uVar3 = (ulonglong)piVar4 & 0xffffffffffffff00;
      }
    }
    else {
      uVar3 = (ulonglong)(byte)((ushort)sVar1 >> 8) << 8;
    }
  }
  return uVar3;
}

// ---- 0x1400022D0 FUN_1400022d0 (size=23) ----

void FUN_1400022d0(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x1400022F0 FUN_1400022f0 (size=3) ----

undefined8 FUN_1400022f0(void)

{
  return 0;
}

// ---- 0x140002300 __scrt_unhandled_exception_filter (size=154) ----

/* Library Function - Single Match
    __scrt_unhandled_exception_filter
   
   Library: Visual Studio 2019 Debug */

undefined8 __scrt_unhandled_exception_filter(undefined8 *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  piVar1 = (int *)*param_1;
  if (((*piVar1 == -0x1f928c9d) && (piVar1[6] == 4)) &&
     ((piVar1[8] == 0x19930520 ||
      (((piVar1[8] == 0x19930521 || (piVar1[8] == 0x19930522)) || (piVar1[8] == 0x1994000)))))) {
    puVar3 = (undefined8 *)__current_exception();
    *puVar3 = piVar1;
    uVar2 = param_1[1];
    puVar3 = (undefined8 *)__current_exception_context();
    *puVar3 = uVar2;
                    /* WARNING: Subroutine does not return */
    terminate();
  }
  return 0;
}

// ---- 0x1400023A0 FUN_1400023a0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x0001400023c0) */
/* WARNING: Removing unreachable block (ram,0x0001400023c8) */
/* WARNING: Removing unreachable block (ram,0x0001400023ce) */

void FUN_1400023a0(void)

{
  return;
}

// ---- 0x1400023F0 FUN_1400023f0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140002410) */
/* WARNING: Removing unreachable block (ram,0x000140002418) */
/* WARNING: Removing unreachable block (ram,0x00014000241e) */

void FUN_1400023f0(void)

{
  return;
}

// ---- 0x140002440 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002450 FUN_140002450 (size=30) ----

undefined8 FUN_140002450(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x140002470 FUN_140002470 (size=24) ----

void FUN_140002470(undefined8 *param_1)

{
  FUN_140002450(param_1);
  return;
}

// ---- 0x140002490 FUN_140002490 (size=29) ----

void FUN_140002490(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_1400025e0(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x1400024B0 FUN_1400024b0 (size=35) ----

void FUN_1400024b0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_1400025e0(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x1400024E0 FUN_1400024e0 (size=6) ----

void FUN_1400024e0(void)

{
  return;
}

// ---- 0x1400024F0 FUN_1400024f0 (size=39) ----

void FUN_1400024f0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_1400025e0(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140002520(param_1);
  }
  return;
}

// ---- 0x140002520 FUN_140002520 (size=49) ----

void FUN_140002520(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140002470((undefined8 *)&DAT_140004198);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140002560 FUN_140002560 (size=39) ----

void FUN_140002560(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_1400025e0(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140002590(param_1);
  }
  return;
}

// ---- 0x140002590 FUN_140002590 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002590(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140002470(&DAT_140006158);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x1400025E0 FUN_1400025e0 (size=107) ----

bool FUN_1400025e0(undefined *param_1)

{
  return param_1 == &DAT_140004480;
}

// ---- 0x140002650 FUN_140002650 (size=37) ----

undefined8 FUN_140002650(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140006158;
  LOCK();
  DAT_140006158 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x140002680 FUN_140002680 (size=63) ----

void FUN_140002680(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_1400027c0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_1400025e0(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x1400026C0 FUN_1400026c0 (size=69) ----

void FUN_1400026c0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_1400027c0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_1400025e0(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140002720 FUN_140002720 (size=73) ----

void FUN_140002720(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_1400027c0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_1400025e0(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140002520(param_1);
    }
  }
  return;
}

// ---- 0x140002770 FUN_140002770 (size=73) ----

void FUN_140002770(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_1400027c0((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_1400025e0(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140002590(param_1);
    }
  }
  return;
}

// ---- 0x1400027C0 FUN_1400027c0 (size=105) ----

bool FUN_1400027c0(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140004480 + param_2));
}

// ---- 0x140002830 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_140002470(&PTR__guard_check_icall_140004170);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x140002880 FUN_140002880 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x000140002b1a) */
/* WARNING: Removing unreachable block (ram,0x000140002ae5) */
/* WARNING: Removing unreachable block (ram,0x000140002a77) */
/* WARNING: Removing unreachable block (ram,0x00014000297c) */
/* WARNING: Removing unreachable block (ram,0x000140002899) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140002880(void)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  ulonglong uVar4;
  uint in_XCR0;
  undefined1 local_68 [4];
  uint local_64;
  uint local_60;
  undefined1 local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  int local_44;
  uint local_40;
  ulonglong local_30;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  ulonglong local_18;
  
  local_18 = DAT_140006080 ^ (ulonglong)local_68;
  piVar1 = (int *)cpuid_basic_info(0);
  local_44 = *piVar1;
  local_68[0] = (piVar1[1] == 0x756e6547 && piVar1[2] == 0x49656e69) && piVar1[3] == 0x6c65746e;
  local_4c = (uint)(byte)local_68[0];
  local_5c = (piVar1[1] == 0x68747541 && piVar1[2] == 0x69746e65) && piVar1[3] == 0x444d4163;
  local_48 = (uint)(byte)local_5c;
  puVar2 = (uint *)cpuid_Version_info(1);
  local_64 = *puVar2;
  local_24 = puVar2[1];
  local_1c = puVar2[2];
  local_58 = puVar2[3];
  if ((bool)local_68[0]) {
    _DAT_140006050 = 0x8000;
    _DAT_140006058 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140006160 = DAT_140006160 | 1;
    }
  }
  local_60 = 0;
  local_40 = 0;
  local_50 = 0;
  local_54 = 0;
  local_28 = local_64;
  local_20 = local_58;
  if (6 < local_44) {
    puVar2 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
    local_28 = *puVar2;
    local_60 = puVar2[1];
    local_40 = puVar2[2];
    local_20 = puVar2[3];
    if ((local_60 & 0x200) != 0) {
      DAT_140006160 = DAT_140006160 | 2;
    }
    local_24 = local_60;
    local_1c = local_40;
    if (0 < (int)local_28) {
      puVar2 = (uint *)cpuid_Extended_Feature_Enumeration_info(7);
      local_28 = *puVar2;
      local_24 = puVar2[1];
      local_50 = puVar2[2];
      local_20 = puVar2[3];
      local_1c = local_50;
    }
    if (0x23 < local_44) {
      puVar2 = (uint *)cpuid(0x24);
      local_28 = *puVar2;
      local_54 = puVar2[1];
      local_1c = puVar2[2];
      local_20 = puVar2[3];
      local_24 = local_54;
    }
  }
  _DAT_140006048 = 1;
  DAT_14000604c = 2;
  uVar4 = DAT_140006060 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140006048 = 2;
    DAT_14000604c = 6;
    uVar4 = DAT_140006060 & 0xffffffffffffffee;
  }
  DAT_140006060 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140006048 = 3;
      uVar3 = DAT_14000604c | 8;
      uVar4 = DAT_140006060;
      if ((local_60 & 0x20) != 0) {
        _DAT_140006048 = 5;
        uVar3 = DAT_14000604c | 0x28;
        uVar4 = DAT_140006060 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140006048 = 6;
          uVar3 = DAT_14000604c | 0x68;
          uVar4 = DAT_140006060 & 0xffffffffffffffd9;
        }
      }
      DAT_140006060 = uVar4;
      DAT_14000604c = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_140006060 = DAT_140006060 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140006164 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_140006060 = DAT_140006060 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_140006060 = DAT_140006060 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_140006060 = DAT_140006060 & 0xffffffffffffff7f;
    }
  }
  FUN_140002ef0(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140002D70 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_1400060d0 != 0;
}

// ---- 0x140002DA0 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140002DE0 __GSHandlerCheckCommon (size=249) ----

/* Library Function - Single Match
    __GSHandlerCheckCommon
   
   Libraries: Visual Studio 2012 Debug, Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual
   Studio 2019 Debug */

void __GSHandlerCheckCommon(ulonglong param_1,longlong param_2,uint *param_3)

{
  longlong lVar1;
  ulonglong local_30;
  ulonglong local_20;
  
  local_20 = param_1;
  if ((*param_3 >> 2 & 1) != 0) {
    local_20 = param_1 + (longlong)(int)param_3[1] & (longlong)(int)-param_3[2];
  }
  lVar1 = (ulonglong)*(uint *)(*(longlong *)(param_2 + 0x10) + 8) + *(longlong *)(param_2 + 8);
  local_30 = param_1;
  if ((*(byte *)(lVar1 + 3) & 0xf) != 0) {
    local_30 = param_1 + (longlong)(int)((uint)(*(byte *)(lVar1 + 3) >> 4) * 0x10);
  }
  FUN_140002ef0(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140002EF0 FUN_140002ef0 (size=43) ----

void FUN_140002ef0(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_140006080) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140003060 FUN_140003060 (size=3) ----

undefined1 FUN_140003060(void)

{
  return 1;
}

// ---- 0x140003070 FUN_140003070 (size=3) ----

undefined1 FUN_140003070(void)

{
  return 1;
}

// ---- 0x140003080 FUN_140003080 (size=3) ----

undefined1 FUN_140003080(void)

{
  return 1;
}

// ---- 0x140003090 FUN_140003090 (size=7) ----

undefined1 FUN_140003090(void)

{
  return 1;
}

// ---- 0x1400030A0 FUN_1400030a0 (size=7) ----

undefined1 FUN_1400030a0(void)

{
  return 1;
}

// ---- 0x1400030B0 FUN_1400030b0 (size=3) ----

undefined8 FUN_1400030b0(void)

{
  return 0;
}

// ---- 0x1400030D0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400030d0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003100 FUN_140003100 (size=47) ----

void FUN_140003100(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x140003130 FUN_140003130 (size=60) ----

undefined4 FUN_140003130(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x48) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x48);
  if (*(int *)(param_2 + 0x24) == -0x3ffffffb) {
    *(undefined4 *)(param_2 + 0x20) = 1;
  }
  else {
    *(undefined4 *)(param_2 + 0x20) = 0;
  }
  return *(undefined4 *)(param_2 + 0x20);
}

---

Output exactly one ```c code block with the complete C source file.
