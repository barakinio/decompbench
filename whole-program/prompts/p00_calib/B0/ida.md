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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=244) ----
unsigned __int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  char v4; // [rsp+0h] [rbp-28h]
  int v5; // [rsp+4h] [rbp-24h]
  unsigned __int64 i; // [rsp+8h] [rbp-20h]
  __int64 v7; // [rsp+10h] [rbp-18h]

  v7 = 0;
  v5 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= a2 || i >= 0xA )
      return 0;
    v4 = *(_BYTE *)(i + a1);
    if ( v5 == 63 && (v4 & 0x7Fu) > 1 )
      return 0;
    v7 |= (unsigned __int64)(v4 & 0x7F) << v5;
    if ( (v4 & 0x80) == 0 )
      break;
    v5 += 7;
  }
  if ( i != 0 && v4 == 0 )
    return 0;
  *a3 = v7;
  return i + 1;
}

// ---- 0x140001100 sub_140001100 (size=133) ----
__int64 __fastcall sub_140001100(__int64 a1, unsigned __int64 a2)
{
  __int64 v3; // [rsp+0h] [rbp-18h]
  unsigned __int64 i; // [rsp+8h] [rbp-10h]

  v3 = 0x9E3779B97F4A7C15uLL;
  for ( i = 0; i < a2; ++i )
    v3 = 0x100000001B3LL * (*(unsigned __int8 *)(i + a1) ^ (unsigned __int64)v3);
  return v3;
}

// ---- 0x140001190 sub_140001190 (size=79) ----
__int64 __fastcall sub_140001190(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x1400011F0 sub_1400011F0 (size=419) ----
__int64 __fastcall sub_1400011F0(int a1, __int64 a2)
{
  __int64 v3; // rax
  unsigned __int64 i; // [rsp+20h] [rbp-58h]
  int v5; // [rsp+28h] [rbp-50h]
  int v6; // [rsp+2Ch] [rbp-4Ch]
  size_t v7; // [rsp+30h] [rbp-48h]
  char *Str; // [rsp+38h] [rbp-40h]
  unsigned __int64 v9; // [rsp+40h] [rbp-38h]
  __int64 v10; // [rsp+48h] [rbp-30h] BYREF
  unsigned __int64 v11; // [rsp+50h] [rbp-28h]
  _BYTE v12[32]; // [rsp+58h] [rbp-20h] BYREF

  v10 = 0;
  if ( a1 == 2 )
  {
    Str = *(char **)(a2 + 8);
    v7 = strlen(Str);
    if ( v7 != 0 && v7 % 2 == 0 && v7 <= 0x28 )
    {
      v9 = v7 / 2;
      for ( i = 0; i < v9; ++i )
      {
        v5 = sub_140001190((unsigned __int8)Str[2 * i]);
        v6 = sub_140001190((unsigned __int8)Str[2 * i + 1]);
        if ( v5 < 0 || v6 < 0 )
        {
          puts(aErrHex_0);
          return 2;
        }
        v12[i] = v6 | (16 * v5);
      }
      v11 = sub_140001000((__int64)v12, v9, &v10);
      if ( v11 != 0 )
      {
        v3 = sub_140001100((__int64)v12, v9);
        sub_140001400("%llu %016llx\n", v10, v3);
        return 0;
      }
      else
      {
        puts(aErrVarint);
        return 3;
      }
    }
    else
    {
      puts(aErrHex);
      return 2;
    }
  }
  else
  {
    puts(Buffer);
    return 2;
  }
}

// ---- 0x1400013A0 sub_1400013A0 (size=8) ----
void *sub_1400013A0()
{
  return &unk_140006168;
}

// ---- 0x1400013B0 sub_1400013B0 (size=68) ----
int __fastcall sub_1400013B0(FILE *a1, const char *a2, __crt_locale_pointers *a3, va_list a4)
{
  unsigned __int64 *v4; // rax

  v4 = (unsigned __int64 *)sub_1400013A0();
  return __stdio_common_vfprintf(*v4, a1, a2, a3, a4);
}

// ---- 0x140001400 sub_140001400 (size=88) ----
__int64 sub_140001400(const char *a1, ...)
{
  FILE *v1; // rax
  va_list va; // [rsp+48h] [rbp+10h] BYREF

  va_start(va, a1);
  v1 = __acrt_iob_func(1u);
  return (unsigned int)sub_1400013B0(v1, a1, nullptr, va);
}

// ---- 0x140001460 sub_140001460 (size=188) ----
__int64 sub_140001460()
{
  int v0; // eax

  sub_140001790();
  sub_1400017D0();
  sub_1400017B0();
  if ( (unsigned __int8)sub_140001BA0(1) == 0 )
    _report_securityfailure(7);
  sub_1400023A0();
  sub_140001E80(sub_1400023F0);
  if ( (unsigned int)sub_140001720() != 0 )
    _report_securityfailure(7);
  sub_140002060();
  if ( (unsigned int)sub_140002130() != 0 )
    _setusermatherr(UserMathErrorFunction);
  nullsub_1();
  nullsub_2();
  v0 = sub_140002050();
  configthreadlocale(v0);
  if ( (unsigned __int8)sub_1400020A0() != 0 )
    sub_140001740();
  sub_140002210();
  if ( (unsigned int)sub_140002200() != 0 )
    _report_securityfailure(7);
  return 0;
}

// ---- 0x140001520 sub_140001520 (size=16) ----
__int64 sub_140001520()
{
  sub_1400020E0();
  return 0;
}

// ---- 0x140001530 sub_140001530 (size=27) ----
int sub_140001530()
{
  int v0; // eax

  sub_1400022D0();
  v0 = sub_140002040();
  return set_new_mode(v0);
}

// ---- 0x140001570 sub_140001570 (size=422) ----
__int64 sub_140001570()
{
  __int64 v1; // rcx
  char v2; // [rsp+20h] [rbp-48h]
  unsigned __int8 v3; // [rsp+21h] [rbp-47h]
  unsigned int Code; // [rsp+28h] [rbp-40h]
  void (__fastcall **v5)(_QWORD, __int64, _QWORD); // [rsp+30h] [rbp-38h]
  _tls_callback_type *v6; // [rsp+38h] [rbp-30h]

  if ( (unsigned __int8)sub_140001B50(1) == 0 )
    _report_securityfailure(7);
  v2 = 0;
  v3 = sub_140001980();
  if ( dword_1400060E0 == 1 )
    _report_securityfailure(7);
  if ( dword_1400060E0 != 0 )
  {
    v2 = 1;
  }
  else
  {
    dword_1400060E0 = 1;
    if ( initterm_e((_PIFV *)&First, (_PIFV *)&Last) != 0 )
      return 255;
    initterm((_PVFV *)&qword_1400041A8, (_PVFV *)&qword_1400041B8);
    dword_1400060E0 = 2;
  }
  sub_140001D40(v3);
  v5 = (void (__fastcall **)(_QWORD, __int64, _QWORD))sub_140002160();
  if ( *v5 != nullptr && (unsigned __int8)sub_140001CB0(v5) != 0 )
    (*v5)(0, 2, 0);
  v6 = (_tls_callback_type *)sub_140002170();
  if ( *v6 != nullptr && (unsigned __int8)sub_140001CB0(v6) != 0 )
    register_thread_local_exe_atexit_callback(*v6);
  Code = sub_140001750();
  if ( (unsigned __int8)sub_140002220() == 0 )
    exit(Code);
  if ( v2 == 0 )
    cexit();
  LOBYTE(v1) = 1;
  sub_140001D70(v1, 0);
  return Code;
}

// ---- 0x140001720 sub_140001720 (size=21) ----
errno_t sub_140001720()
{
  _crt_argv_mode v0; // eax

  v0 = (unsigned int)sub_140002010();
  return configure_narrow_argv(v0);
}

// ---- 0x140001740 sub_140001740 (size=14) ----
int sub_140001740()
{
  return initialize_narrow_environment();
}

// ---- 0x140001750 sub_140001750 (size=62) ----
__int64 sub_140001750()
{
  int v1; // [rsp+20h] [rbp-28h]
  char **v2; // [rsp+30h] [rbp-18h]

  get_initial_narrow_environment();
  v2 = *_p___argv();
  v1 = *_p___argc();
  return sub_1400011F0(v1, (__int64)v2);
}

// ---- 0x140001790 sub_140001790 (size=20) ----
void sub_140001790()
{
  set_app_type(_crt_console_app);
}

// ---- 0x1400017B0 sub_1400017B0 (size=29) ----
int *sub_1400017B0()
{
  int *result; // rax
  int v1; // [rsp+20h] [rbp-18h]

  v1 = sub_140002020();
  result = _p__commode();
  *result = v1;
  return result;
}

// ---- 0x1400017D0 sub_1400017D0 (size=22) ----
errno_t sub_1400017D0()
{
  int v0; // eax

  v0 = sub_140002030();
  return set_fmode(v0);
}

// ---- 0x140001810 sub_140001810 (size=198) ----
__int64 __fastcall sub_140001810(__int64 a1, unsigned __int64 a2)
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

// ---- 0x1400018E0 sub_1400018E0 (size=138) ----
bool __fastcall sub_1400018E0(__int64 a1)
{
  __int64 v2; // [rsp+8h] [rbp-20h]

  if ( a1 == 0 )
    return false;
  if ( *(_WORD *)a1 != 23117 )
    return false;
  v2 = *(int *)(a1 + 60) + a1;
  return *(_DWORD *)v2 == 17744 && *(_WORD *)(v2 + 24) == 523;
}

// ---- 0x140001970 sub_140001970 (size=10) ----
_TEB *sub_140001970()
{
  return NtCurrentTeb();
}

// ---- 0x140001980 sub_140001980 (size=98) ----
char sub_140001980()
{
  signed __int64 v1; // [rsp+20h] [rbp-28h]
  PVOID StackBase; // [rsp+28h] [rbp-20h]

  if ( (unsigned int)sub_140002D70() == 0 )
    return 0;
  StackBase = sub_140001970()->NtTib.StackBase;
  while ( 1 )
  {
    v1 = _InterlockedCompareExchange64(&qword_1400060E8, (signed __int64)StackBase, 0);
    if ( v1 == 0 )
      break;
    if ( StackBase == (PVOID)v1 )
      return 1;
  }
  return 0;
}

// ---- 0x1400019F0 sub_1400019F0 (size=47) ----
char sub_1400019F0()
{
  if ( (unsigned int)sub_140002D70() != 0 )
  {
    sub_140002880();
  }
  else
  {
    if ( sub_140001720() != 0 )
      return 0;
    sub_140001740();
  }
  return 1;
}

// ---- 0x140001A20 sub_140001A20 (size=29) ----
bool sub_140001A20()
{
  return (unsigned __int8)sub_140001BA0(0) != 0;
}

// ---- 0x140001A40 sub_140001A40 (size=48) ----
char sub_140001A40()
{
  if ( (unsigned __int8)sub_140003070() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003070() != 0 )
    return 1;
  sub_140003080();
  return 0;
}

// ---- 0x140001A70 sub_140001A70 (size=21) ----
char sub_140001A70()
{
  sub_140003080();
  sub_140003080();
  return 1;
}

// ---- 0x140001A90 sub_140001A90 (size=102) ----
int __fastcall sub_140001A90(
        __int64 a1,
        int a2,
        __int64 a3,
        void (__fastcall *a4)(__int64, _QWORD, __int64),
        unsigned int ExceptionNum,
        struct _EXCEPTION_POINTERS *ExceptionPtr)
{
  if ( (unsigned int)sub_140002D70() == 0 && a2 == 1 )
    a4(a1, 0, a3);
  return seh_filter_dll(ExceptionNum, ExceptionPtr);
}

// ---- 0x140001B00 sub_140001B00 (size=48) ----
void sub_140001B00()
{
  if ( (unsigned int)sub_140002D70() != 0 )
  {
    execute_onexit_table(&Table);
  }
  else if ( (unsigned int)sub_1400030B0() == 0 )
  {
    cexit();
  }
}

// ---- 0x140001B30 sub_140001B30 (size=22) ----
__int64 sub_140001B30()
{
  __int64 v0; // rcx

  sub_1400030A0(0);
  return sub_1400030A0(v0);
}

// ---- 0x140001B50 sub_140001B50 (size=74) ----
char __fastcall sub_140001B50(int a1)
{
  if ( a1 == 0 )
    byte_1400060F0 = 1;
  sub_140002880();
  if ( (unsigned __int8)sub_140003060() == 0 )
    return 0;
  if ( (unsigned __int8)sub_140003060() != 0 )
    return 1;
  sub_140003090(0);
  return 0;
}

// ---- 0x140001BA0 sub_140001BA0 (size=261) ----
char __fastcall sub_140001BA0(unsigned int a1)
{
  _onexit_table_t v2; // [rsp+28h] [rbp-50h] BYREF
  _onexit_table_t v3[2]; // [rsp+40h] [rbp-38h] BYREF

  if ( byte_1400060F1 != 0 )
    return 1;
  if ( a1 >= 2 )
    _report_securityfailure(5);
  if ( (unsigned int)sub_140002D70() == 0 || a1 != 0 )
  {
    memset(&v2, 255, sizeof(v2));
    Table = v2;
    memset(v3, 255, 24);
    stru_140006110 = v3[0];
  }
  else
  {
    if ( initialize_onexit_table(&Table) != 0 )
      return 0;
    if ( initialize_onexit_table(&stru_140006110) != 0 )
      return 0;
  }
  byte_1400060F1 = 1;
  return 1;
}

// ---- 0x140001CB0 sub_140001CB0 (size=139) ----
bool __fastcall sub_140001CB0(__int64 a1)
{
  __int64 v2; // [rsp+30h] [rbp-28h]

  if ( !sub_1400018E0(0x140000000LL) )
    return false;
  v2 = sub_140001810(0x140000000LL, a1 - 0x140000000LL);
  return v2 != 0 && *(_DWORD *)(v2 + 36) >= 0;
}

// ---- 0x140001D40 sub_140001D40 (size=47) ----
__int64 __fastcall sub_140001D40(unsigned __int8 a1)
{
  __int64 result; // rax

  result = sub_140002D70();
  if ( (_DWORD)result != 0 )
  {
    result = a1;
    if ( a1 == 0 )
      return _InterlockedExchange64(&qword_1400060E8, 0);
  }
  return result;
}

// ---- 0x140001D70 sub_140001D70 (size=63) ----
char __fastcall sub_140001D70(unsigned __int8 a1, char a2)
{
  if ( byte_1400060F0 != 0 && a2 != 0 )
    return 1;
  sub_140003090(a1);
  sub_140003090(a1);
  return 1;
}

// ---- 0x140001DB0 sub_140001DB0 (size=125) ----
void (__cdecl *__fastcall sub_140001DB0(void (__cdecl *a1)()))()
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

// ---- 0x140001E30 sub_140001E30 (size=75) ----
int __fastcall sub_140001E30(void (__cdecl *a1)())
{
  if ( stru_140006110._first == (_PVFV *)-1LL )
    return crt_at_quick_exit(a1);
  else
    return register_onexit_function(&stru_140006110, (_onexit_t)a1);
}

// ---- 0x140001E80 sub_140001E80 (size=51) ----
__int64 __fastcall sub_140001E80(void (__cdecl *a1)())
{
  if ( sub_140001DB0(a1) != nullptr )
    return 0;
  else
    return (unsigned int)-1;
}

// ---- 0x140002000 UserMathErrorFunction (size=8) ----
__int64 __fastcall UserMathErrorFunction(struct _exception *a1)
{
  return 0;
}

// ---- 0x140002010 sub_140002010 (size=6) ----
__int64 sub_140002010()
{
  return 1;
}

// ---- 0x140002020 sub_140002020 (size=3) ----
__int64 sub_140002020()
{
  return 0;
}

// ---- 0x140002030 sub_140002030 (size=6) ----
__int64 sub_140002030()
{
  return 0x4000;
}

// ---- 0x140002040 sub_140002040 (size=3) ----
__int64 sub_140002040()
{
  return 0;
}

// ---- 0x140002050 sub_140002050 (size=3) ----
__int64 sub_140002050()
{
  return 0;
}

// ---- 0x140002060 sub_140002060 (size=23) ----
void sub_140002060()
{
  InitializeSListHead(&ListHead);
}

// ---- 0x140002080 sub_140002080 (size=22) ----
__int64 sub_140002080()
{
  return _std_type_info_destroy_list(&ListHead);
}

// ---- 0x1400020A0 sub_1400020A0 (size=3) ----
char sub_1400020A0()
{
  return 1;
}

// ---- 0x1400020B0 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400020C0 nullsub_2 (size=3) ----
void nullsub_2()
{
  ;
}

// ---- 0x1400020D0 sub_1400020D0 (size=8) ----
void *sub_1400020D0()
{
  return &unk_140006148;
}

// ---- 0x1400020E0 sub_1400020E0 (size=69) ----
__int64 sub_1400020E0()
{
  __int64 result; // rax
  _QWORD *v1; // [rsp+20h] [rbp-18h]
  _QWORD *v2; // [rsp+28h] [rbp-10h]

  v1 = sub_1400013A0();
  *v1 |= 0x24uLL;
  v2 = sub_1400020D0();
  result = *v2 | 2LL;
  *v2 = result;
  return result;
}

// ---- 0x140002130 sub_140002130 (size=37) ----
_BOOL8 sub_140002130()
{
  return dword_140006044 == 0;
}

// ---- 0x140002160 sub_140002160 (size=8) ----
void *sub_140002160()
{
  return &unk_140006178;
}

// ---- 0x140002170 sub_140002170 (size=8) ----
void *sub_140002170()
{
  return &unk_140006170;
}

// ---- 0x140002180 sub_140002180 (size=15) ----
void sub_140002180()
{
  dword_140006150 = 0;
}

// ---- 0x14000219C nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x1400021A0 sub_1400021A0 (size=81) ----
__int64 sub_1400021A0()
{
  struct _STARTUPINFOW StartupInfo; // [rsp+30h] [rbp-78h] BYREF

  memset(&StartupInfo, 0, sizeof(StartupInfo));
  GetStartupInfoW(&StartupInfo);
  if ( (StartupInfo.dwFlags & 1) != 0 )
    return StartupInfo.wShowWindow;
  else
    return 10;
}

// ---- 0x140002200 sub_140002200 (size=14) ----
__int64 sub_140002200()
{
  return sub_1400022F0();
}

// ---- 0x140002210 sub_140002210 (size=3) ----
__int64 sub_140002210()
{
  return 0;
}

// ---- 0x140002220 sub_140002220 (size=166) ----
bool sub_140002220()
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

// ---- 0x1400022D0 sub_1400022D0 (size=23) ----
LPTOP_LEVEL_EXCEPTION_FILTER sub_1400022D0()
{
  return SetUnhandledExceptionFilter(TopLevelExceptionFilter);
}

// ---- 0x1400022F0 sub_1400022F0 (size=3) ----
__int64 sub_1400022F0()
{
  return 0;
}

// ---- 0x140002300 TopLevelExceptionFilter (size=155) ----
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

// ---- 0x1400023A0 sub_1400023A0 (size=66) ----
void __spoils<> sub_1400023A0()
{
  ;
}

// ---- 0x1400023F0 sub_1400023F0 (size=66) ----
void __spoils<> sub_1400023F0()
{
  ;
}

// ---- 0x140002440 sub_140002440 (size=6) ----
void sub_140002440()
{
  ;
}

// ---- 0x140002450 sub_140002450 (size=30) ----
__int64 __fastcall sub_140002450(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140002470 sub_140002470 (size=24) ----
__int64 __fastcall sub_140002470(__int64 a1)
{
  return sub_140002450(a1);
}

// ---- 0x140002490 sub_140002490 (size=29) ----
__int64 __fastcall sub_140002490(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400025E0(a1);
  if ( (_DWORD)result != 0 )
    __debugbreak();
  return result;
}

// ---- 0x1400024B0 sub_1400024B0 (size=35) ----
__int64 __fastcall sub_1400024B0(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400025E0(a1);
  if ( (_DWORD)result != 0 )
    __fastfail(0x41u);
  return result;
}

// ---- 0x1400024E0 sub_1400024E0 (size=6) ----
void sub_1400024E0()
{
  ;
}

// ---- 0x1400024F0 sub_1400024F0 (size=39) ----
__int64 __fastcall sub_1400024F0(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400025E0(a1);
  if ( (_DWORD)result != 0 )
    return sub_140002520(a1);
  return result;
}

// ---- 0x140002520 sub_140002520 (size=49) ----
__int64 (__fastcall *__fastcall sub_140002520(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140002470((__int64)&_castguard_check_failure_os_handled_fptr);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x140002560 sub_140002560 (size=39) ----
__int64 __fastcall sub_140002560(__int64 a1)
{
  __int64 result; // rax

  result = sub_1400025E0(a1);
  if ( (_DWORD)result != 0 )
    return sub_140002590(a1);
  return result;
}

// ---- 0x140002590 sub_140002590 (size=66) ----
__int64 (__fastcall *__fastcall sub_140002590(__int64 a1))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_140002470((__int64)&unk_140006158);
  if ( result != nullptr )
    return (__int64 (__fastcall *)(__int64))result(a1);
  return result;
}

// ---- 0x1400025E0 sub_1400025E0 (size=107) ----
_BOOL8 __fastcall sub_1400025E0(void *a1)
{
  return a1 == &unk_140004480;
}

// ---- 0x140002650 sub_140002650 (size=37) ----
__int64 __fastcall sub_140002650(__int64 a1)
{
  return _InterlockedExchange64(&qword_140006158, a1);
}

// ---- 0x140002680 sub_140002680 (size=63) ----
__int64 __fastcall sub_140002680(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_1400027C0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_1400025E0(a1);
    if ( (_DWORD)result != 0 )
      __debugbreak();
  }
  return result;
}

// ---- 0x1400026C0 sub_1400026C0 (size=69) ----
__int64 __fastcall sub_1400026C0(void *a1, __int64 a2, __int64 a3)
{
  __int64 result; // rax

  result = sub_1400027C0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = sub_1400025E0(a1);
    if ( (_DWORD)result != 0 )
      __fastfail(0x41u);
  }
  return result;
}

// ---- 0x140002710 sub_140002710 (size=16) ----
void sub_140002710()
{
  ;
}

// ---- 0x140002720 sub_140002720 (size=73) ----
__int64 (__fastcall *__fastcall sub_140002720(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400027C0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_1400025E0(a1);
    if ( (_DWORD)result != 0 )
      return sub_140002520((__int64)a1);
  }
  return result;
}

// ---- 0x140002770 sub_140002770 (size=73) ----
__int64 (__fastcall *__fastcall sub_140002770(void *a1, __int64 a2, __int64 a3))(__int64)
{
  __int64 (__fastcall *result)(__int64); // rax

  result = (__int64 (__fastcall *)(__int64))sub_1400027C0(a1, a2, a3);
  if ( (_DWORD)result != 0 )
  {
    result = (__int64 (__fastcall *)(__int64))sub_1400025E0(a1);
    if ( (_DWORD)result != 0 )
      return sub_140002590((__int64)a1);
  }
  return result;
}

// ---- 0x1400027C0 sub_1400027C0 (size=105) ----
_BOOL8 __fastcall sub_1400027C0(__int64 a1, __int64 a2, unsigned __int64 a3)
{
  return a1 - ((__int64)&unk_140004480 + a2) > a3;
}

// ---- 0x140002830 sub_140002830 (size=55) ----
_BOOL8 sub_140002830()
{
  return sub_140002470((__int64)_guard_check_icall_fptr) != (_QWORD)sub_140002440;
}

// ---- 0x140002870 sub_140002870 (size=3) ----
__int64 sub_140002870()
{
  return 0;
}

// ---- 0x140002880 sub_140002880 (size=1261) ----
__int64 sub_140002880()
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
    qword_140006050 = 0x8000;
    qword_140006058 = -1;
    if ( (_RAX & 0xFFF3FF0) == 0x106C0
      || (_RAX & 0xFFF3FF0) == 0x20660
      || (_RAX & 0xFFF3FF0) == 0x20670
      || (_RAX & 0xFFF3FF0) == 0x30650
      || (_RAX & 0xFFF3FF0) == 0x30660
      || (_RAX & 0xFFF3FF0) == 0x30670 )
    {
      dword_140006160 |= 1u;
    }
  }
  v27 = _RCX;
  if ( v28 >= 7 )
  {
    _RAX = 7;
    __asm { cpuid }
    if ( (_RBX & 0x200) != 0 )
      dword_140006160 |= 2u;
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
  dword_140006048 = 1;
  dword_14000604C = 2;
  qword_140006060 &= ~1uLL;
  if ( (v27 & 0x100000) != 0 )
  {
    dword_140006048 = 2;
    dword_14000604C |= 4u;
    qword_140006060 &= ~0x10uLL;
  }
  if ( (v27 & 0x8000000) != 0 )
    __asm { xgetbv }
  return 0;
}

// ---- 0x140002D70 sub_140002D70 (size=37) ----
_BOOL8 sub_140002D70()
{
  return dword_1400060D0 != 0;
}

// ---- 0x140002F1C nullsub_4 (size=1) ----
void nullsub_4()
{
  ;
}

// ---- 0x140002F27 nullsub_5 (size=1) ----
void nullsub_5()
{
  ;
}

// ---- 0x140002F3C nullsub_6 (size=1) ----
void nullsub_6()
{
  ;
}

// ---- 0x140002F55 nullsub_7 (size=1) ----
void nullsub_7()
{
  ;
}

// ---- 0x140003060 sub_140003060 (size=3) ----
char sub_140003060()
{
  return 1;
}

// ---- 0x140003070 sub_140003070 (size=3) ----
char sub_140003070()
{
  return 1;
}

// ---- 0x140003080 sub_140003080 (size=3) ----
char sub_140003080()
{
  return 1;
}

// ---- 0x140003090 sub_140003090 (size=7) ----
char sub_140003090()
{
  return 1;
}

// ---- 0x1400030A0 sub_1400030A0 (size=7) ----
char sub_1400030A0()
{
  return 1;
}

// ---- 0x1400030B0 sub_1400030B0 (size=3) ----
__int64 sub_1400030B0()
{
  return 0;
}

// ---- 0x1400030D0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400030F0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003100 sub_140003100 (size=48) ----
int __fastcall sub_140003100(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 64) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 64);
  return seh_filter_exe(*(_DWORD *)(a2 + 36), *(struct _EXCEPTION_POINTERS **)(a2 + 64));
}

// ---- 0x140003130 sub_140003130 (size=61) ----
__int64 __fastcall sub_140003130(__int64 a1, __int64 a2)
{
  *(_QWORD *)(a2 + 72) = a1;
  *(_DWORD *)(a2 + 36) = ***(_DWORD ***)(a2 + 72);
  *(_DWORD *)(a2 + 32) = *(_DWORD *)(a2 + 36) == -1073741819;
  return *(unsigned int *)(a2 + 32);
}

---

Output exactly one ```c code block with the complete C source file.
