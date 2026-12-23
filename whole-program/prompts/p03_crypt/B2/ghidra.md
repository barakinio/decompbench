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
- Variant: `B2`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p03_crypt / B2

## File
- binary: `p03_crypt.exe`
- sha256: `26f9d1bb4ba7697de4c6b7153dc9e822fb6f190f26074fabba4c3756c4bb51ed`
- size: 16384 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2BB8 (VA 0x140002BB8)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x243C | 0x2600 | 6.201 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0xF7E | 0x1000 | 4.128 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x130 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x1E0 | 0x200 | 3.619 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.634 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`
- **api-ms-win-crt-stdio-l1-1-0.dll** (8): `_setmode`, `puts`, `fwrite`, `__acrt_iob_func`, `_set_fmode`, `__p__commode`, `fread`, `_fileno`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `_set_new_mode`, `realloc`, `malloc`, `free`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_set_app_type`, `terminate`, `_configure_narrow_argv`, `_seh_filter_exe`, `_crt_atexit`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_initialize_narrow_environment`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `__p___argc`, `_register_onexit_function`, `_initialize_onexit_table`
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

124 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004040 | .rdata | ascii | `6L` |
| 0x140004048 | .rdata | ascii | `NL` |
| 0x140004050 | .rdata | ascii | `dL` |
| 0x140004058 | .rdata | ascii | `tO` |
| 0x140004068 | .rdata | ascii | `<N` |
| 0x140004090 | .rdata | ascii | `&N` |
| 0x1400040C0 | .rdata | ascii | `2M` |
| 0x1400040D8 | .rdata | ascii | `nM` |
| 0x140004100 | .rdata | ascii | `LM` |
| 0x140004130 | .rdata | ascii | `xN` |
| 0x140004138 | .rdata | ascii | `\\N` |
| 0x140004170 | .rdata | ascii | `LN` |
| 0x1400041E0 | .rdata | ascii | ` *` |
| 0x1400041F8 | .rdata | ascii | `X)` |
| 0x140004230 | .rdata | ascii | `0123456789abcdef` |
| 0x140004248 | .rdata | ascii | `ERR key` |
| 0x140004250 | .rdata | ascii | `ERR mem` |
| 0x140004258 | .rdata | ascii | `ERR len` |
| 0x140004260 | .rdata | ascii | `enc` |
| 0x140004264 | .rdata | ascii | `dec` |
| 0x140004268 | .rdata | ascii | `pow` |
| 0x140004270 | .rdata | ascii | `ERR hex` |
| 0x140004278 | .rdata | ascii | `ERR usage` |
| 0x1400042F8 | .rdata | ascii | `@P` |
| 0x1400044AC | .rdata | ascii | `B2` |
| 0x1400044BC | .rdata | ascii | ` #` |
| 0x1400047DB | .rdata | ascii | `0!` |
| 0x1400047EC | .rdata | ascii | `P$` |
| 0x140004830 | .rdata | ascii | `P$` |
| 0x140004864 | .rdata | ascii | `P$` |
| 0x14000489B | .rdata | ascii | `p 3` |
| 0x1400048A4 | .rdata | ascii | `e*` |
| 0x1400048A8 | .rdata | ascii | `j+` |
| 0x1400048B0 | .rdata | ascii | `j+` |
| 0x1400048C0 | .rdata | ascii | `j+` |
| 0x1400048D4 | .rdata | ascii | ` 3` |
| 0x1400048E0 | .rdata | ascii | `a-` |
| 0x1400048E4 | .rdata | ascii | `$4` |
| 0x1400048E8 | .rdata | ascii | `a-` |
| 0x140004938 | .rdata | ascii | `(L` |
| 0x140004940 | .rdata | ascii | ` J` |
| 0x140004950 | .rdata | ascii | `@@` |
| 0x140004954 | .rdata | ascii | `pK` |
| 0x140004968 | .rdata | ascii | `(K` |
| 0x140004978 | .rdata | ascii | `HA` |
| 0x14000497C | .rdata | ascii | `HJ` |
| 0x14000498C | .rdata | ascii | `h@` |
| 0x1400049B0 | .rdata | ascii | `2O` |
| 0x1400049B8 | .rdata | ascii | `pJ` |
| 0x1400049C4 | .rdata | ascii | `RO` |
| 0x140004A20 | .rdata | ascii | `6L` |
| 0x140004A28 | .rdata | ascii | `NL` |
| 0x140004A30 | .rdata | ascii | `dL` |
| 0x140004A38 | .rdata | ascii | `tO` |
| 0x140004A48 | .rdata | ascii | `<N` |
| 0x140004A70 | .rdata | ascii | `&N` |
| 0x140004AA0 | .rdata | ascii | `2M` |
| 0x140004AB8 | .rdata | ascii | `nM` |
| 0x140004AE0 | .rdata | ascii | `LM` |
| 0x140004B10 | .rdata | ascii | `xN` |
| 0x140004B18 | .rdata | ascii | `\\N` |
| 0x140004B50 | .rdata | ascii | `LN` |
| 0x140004B82 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004B9C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004BB2 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004BC8 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004BE2 | .rdata | ascii | `InitializeSListHead` |
| 0x140004BF8 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004C16 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004C28 | .rdata | ascii | `KERNEL32.dll` |
| 0x140004C38 | .rdata | ascii | `__C_specific_handler` |
| 0x140004C50 | .rdata | ascii | `__current_exception` |
| 0x140004C66 | .rdata | ascii | `__current_exception_context` |
| 0x140004C82 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140004C96 | .rdata | ascii | `strlen` |
| 0x140004CA0 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004CAE | .rdata | utf16 | `c&` |
| 0x140004CB2 | .rdata | ascii | `_fileno` |
| 0x140004CBC | .rdata | ascii | `fread` |
| 0x140004CC4 | .rdata | ascii | `fwrite` |
| 0x140004CCE | .rdata | ascii | `puts` |
| 0x140004CD6 | .rdata | ascii | `free` |
| 0x140004CDE | .rdata | ascii | `malloc` |
| 0x140004CE8 | .rdata | ascii | `realloc` |
| 0x140004CEE | .rdata | utf16 | `cW` |
| 0x140004CF2 | .rdata | ascii | `_setmode` |
| 0x140004CFE | .rdata | ascii | `_seh_filter_exe` |
| 0x140004D0C | .rdata | utf16 | `eB` |
| 0x140004D10 | .rdata | ascii | `_set_app_type` |
| 0x140004D20 | .rdata | ascii | `__setusermatherr` |
| 0x140004D34 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004D4E | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004D70 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004D8E | .rdata | utf16 | `t6` |
| 0x140004D92 | .rdata | ascii | `_initterm` |
| 0x140004D9A | .rdata | utf16 | `m7` |
| 0x140004D9E | .rdata | ascii | `_initterm_e` |
| 0x140004DA8 | .rdata | utf16 | `eU` |
| 0x140004DAC | .rdata | ascii | `exit` |
| 0x140004DB4 | .rdata | ascii | `_exit` |
| 0x140004DB8 | .rdata | utf16 | `tT` |
| 0x140004DBC | .rdata | ascii | `_set_fmode` |
| 0x140004DCA | .rdata | ascii | `__p___argc` |
| 0x140004DD8 | .rdata | ascii | `__p___argv` |
| 0x140004DE6 | .rdata | ascii | `_cexit` |
| 0x140004DF0 | .rdata | ascii | `_c_exit` |
| 0x140004DF6 | .rdata | utf16 | `t=` |
| 0x140004DFA | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004E28 | .rdata | ascii | `_configthreadlocale` |
| 0x140004E3E | .rdata | ascii | `_set_new_mode` |
| 0x140004E4E | .rdata | ascii | `__p__commode` |
| 0x140004E5E | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004E7A | .rdata | ascii | `_register_onexit_function` |
| 0x140004E96 | .rdata | ascii | `_crt_atexit` |
| 0x140004EA0 | .rdata | utf16 | `tg` |
| 0x140004EA4 | .rdata | ascii | `terminate` |
| 0x140004EAE | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004ED0 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004EF0 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004F10 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004F32 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004F52 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140004F76 | .rdata | ascii | `memcpy` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  804b0000 00000000 9a4b0000 00000000
140004010  b04b0000 00000000 c64b0000 00000000
140004020  e04b0000 00000000 f64b0000 00000000
140004030  144c0000 00000000 00000000 00000000
140004040  364c0000 00000000 4e4c0000 00000000
140004050  644c0000 00000000 744f0000 00000000
140004060  00000000 00000000 3c4e0000 00000000
140004070  e64c0000 00000000 dc4c0000 00000000
140004080  d44c0000 00000000 00000000 00000000
140004090  264e0000 00000000 00000000 00000000
1400040A0  1e4d0000 00000000 00000000 00000000
1400040B0  0e4d0000 00000000 a24e0000 00000000
1400040C0  324d0000 00000000 fc4c0000 00000000
1400040D0  944e0000 00000000 6e4d0000 00000000
1400040E0  904d0000 00000000 9c4d0000 00000000
1400040F0  aa4d0000 00000000 b24d0000 00000000
140004100  4c4d0000 00000000 d64d0000 00000000
140004110  e44d0000 00000000 ee4d0000 00000000
140004120  f84d0000 00000000 c84d0000 00000000
140004130  784e0000 00000000 5c4e0000 00000000
140004140  00000000 00000000 f04c0000 00000000
140004150  cc4c0000 00000000 c24c0000 00000000
140004160  9e4c0000 00000000 ba4d0000 00000000
140004170  4c4e0000 00000000 ba4c0000 00000000
140004180  b04c0000 00000000 00000000 00000000
140004190  944c0000 00000000 00000000 00000000
1400041A0  e42e0040 01000000 e42e0040 01000000
1400041B0  e0330040 01000000 00340040 01000000
1400041C0  00340040 01000000 00000000 00000000
1400041D0  c2330040 01000000 00000000 00000000
1400041E0  202a0040 01000000 00000000 00000000
1400041F0  00000000 00000000 58290040 01000000
140004200  102a0040 01000000 00000000 00000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  30313233 34353637 38396162 63646566
140004240  00000000 00000000 45525220 6b657900
140004250  45525220 6d656d00 45525220 6c656e00
140004260  656e6300 64656300 706f7700 00000000
140004270  45525220 68657800 45525220 75736167
140004280  65000000 00000000 00000000 00000000
140004290  ffffffff ffffffff ffffffff ffffffff
1400042A0  40010000 00000000 00000000 00000000
1400042B0  00000000 00000000 00000000 00000000
1400042C0  00000000 00000000 00000000 00000000
1400042D0  00000000 00000000 00000000 00000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00000000 00000000 40500040 01000000
140004300  00000000 00000000 00000000 00000000
140004310  a0410040 01000000 b0410040 01000000
140004320  00000000 00000000 00000000 00000000
140004330  00010000 00000000 00000000 00000000
140004340  00000000 00000000 00000000 00000000
140004350  00000000 00000000 00000000 00000000
140004360  00000000 00000000 00000000 00000000
140004370  00000000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  80440040 01000000 00000000 00000000
1400043B0  00000000 00000000 a8410040 01000000
1400043C0  b8410040 01000000 c0410040 01000000
1400043D0  c8410040 01000000 d0410040 01000000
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
140004480  18000000 03800380 98440000 20000000
140004490  b8440000 10000000 d92b0000 ef2b0000
1400044A0  7f2d0000 d1310000 e0310000 42320000
1400044B0  92320000 e7320000 00100000 20230000
1400044C0  06340000 36000000 00000000 00000000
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
140004760  00000000 00000000 01060200 06b20230
140004770  010a0400 0a340e00 0ab20670 010f0600
140004780  0f640b00 0f340a00 0f720b70 010b0600
140004790  0b3207e0 05700460 03500230 010d0800
1400047A0  0df00be0 09d007c0 05700460 03500230
1400047B0  01050200 05340100 01140900 14820df0
1400047C0  0be009d0 07c00570 04600330 02500000
1400047D0  010b0400 0b720760 06500530 21160600
1400047E0  16f40400 11e40500 05740d00 50240000
1400047F0  cb240000 d0470000 21050200 05d40600
140004800  cb240000 8a250000 dc470000 21000000
140004810  cb240000 8a250000 dc470000 21000800
140004820  00f40400 00e40500 00d40600 00740d00
140004830  50240000 cb240000 d0470000 21050200
140004840  05c40700 e8250000 f3250000 1c480000
140004850  21000000 e8250000 f3250000 1c480000
140004860  21000000 50240000 cb240000 d0470000
140004870  010d0400 0d341200 0df20670 01060200
140004880  06320230 01040100 04420000 090f0600
140004890  0f640900 0f340800 0f520b70 20330000
1400048A0  02000000 652a0000 6a2b0000 06340000
1400048B0  6a2b0000 9e2b0000 b02b0000 06340000
1400048C0  6a2b0000 01060200 06320250 09040100
1400048D0  04220000 20330000 01000000 d72c0000
1400048E0  612d0000 24340000 612d0000 01020100
1400048F0  02500000 010d0400 0d340a00 0d520650
140004900  010a0400 0a340600 0a320670 01140800
140004910  14640700 14540600 14340500 14121070
140004920  01000000 00000000 01000000 e0490000
140004930  00000000 00000000 284c0000 00400000
140004940  204a0000 00000000 00000000 824c0000
140004950  40400000 704b0000 00000000 00000000
140004960  ae4e0000 90410000 284b0000 00000000
140004970  00000000 d04e0000 48410000 484a0000
140004980  00000000 00000000 f04e0000 68400000
140004990  904a0000 00000000 00000000 104f0000
1400049A0  b0400000 804a0000 00000000 00000000
1400049B0  324f0000 a0400000 704a0000 00000000
1400049C0  00000000 524f0000 90400000 00000000
1400049D0  00000000 00000000 00000000 00000000
1400049E0  804b0000 00000000 9a4b0000 00000000
1400049F0  b04b0000 00000000 c64b0000 00000000
140004A00  e04b0000 00000000 f64b0000 00000000
140004A10  144c0000 00000000 00000000 00000000
140004A20  364c0000 00000000 4e4c0000 00000000
140004A30  644c0000 00000000 744f0000 00000000
140004A40  00000000 00000000 3c4e0000 00000000
140004A50  e64c0000 00000000 dc4c0000 00000000
140004A60  d44c0000 00000000 00000000 00000000
140004A70  264e0000 00000000 00000000 00000000
140004A80  1e4d0000 00000000 00000000 00000000
140004A90  0e4d0000 00000000 a24e0000 00000000
140004AA0  324d0000 00000000 fc4c0000 00000000
140004AB0  944e0000 00000000 6e4d0000 00000000
140004AC0  904d0000 00000000 9c4d0000 00000000
140004AD0  aa4d0000 00000000 b24d0000 00000000
140004AE0  4c4d0000 00000000 d64d0000 00000000
140004AF0  e44d0000 00000000 ee4d0000 00000000
140004B00  f84d0000 00000000 c84d0000 00000000
140004B10  784e0000 00000000 5c4e0000 00000000
140004B20  00000000 00000000 f04c0000 00000000
140004B30  cc4c0000 00000000 c24c0000 00000000
140004B40  9e4c0000 00000000 ba4d0000 00000000
140004B50  4c4e0000 00000000 ba4c0000 00000000
140004B60  b04c0000 00000000 00000000 00000000
140004B70  944c0000 00000000 00000000 00000000
140004B80  80045175 65727950 6572666f 726d616e
140004B90  6365436f 756e7465 72004102 47657443
140004BA0  75727265 6e745072 6f636573 73496400
140004BB0  45024765 74437572 72656e74 54687265
140004BC0  61644964 00001903 47657453 79737465
140004BD0  6d54696d 65417346 696c6554 696d6500
140004BE0  9903496e 69746961 6c697a65 534c6973
140004BF0  74486561 6400b705 53657455 6e68616e
140004C00  646c6564 45786365 7074696f 6e46696c
140004C10  74657200 a4024765 744d6f64 756c6548
140004C20  616e646c 65570000 4b45524e 454c3332
140004C30  2e646c6c 00000800 5f5f435f 73706563
140004C40  69666963 5f68616e 646c6572 00001b00
140004C50  5f5f6375 7272656e 745f6578 63657074
140004C60  696f6e00 1c005f5f 63757272 656e745f
140004C70  65786365 7074696f 6e5f636f 6e746578
140004C80  74005643 52554e54 494d4531 34302e64
140004C90  6c6c0000 8b007374 726c656e 00000000
140004CA0  5f5f6163 72745f69 6f625f66 756e6300
140004CB0  26005f66 696c656e 6f008300 66726561
140004CC0  64008a00 66777269 74650000 93007075
140004CD0  74730000 18006672 65650000 19006d61
140004CE0  6c6c6f63 00001a00 7265616c 6c6f6300
140004CF0  57005f73 65746d6f 64650000 40005f73
140004D00  65685f66 696c7465 725f6578 65004200
140004D10  5f736574 5f617070 5f747970 65000900
140004D20  5f5f7365 74757365 726d6174 68657272
140004D30  00001800 5f636f6e 66696775 72655f6e
140004D40  6172726f 775f6172 67760000 33005f69
140004D50  6e697469 616c697a 655f6e61 72726f77
140004D60  5f656e76 69726f6e 6d656e74 00002800
140004D70  5f676574 5f696e69 7469616c 5f6e6172
140004D80  726f775f 656e7669 726f6e6d 656e7400
140004D90  36005f69 6e697474 65726d00 37005f69
140004DA0  6e697474 65726d5f 65005500 65786974
140004DB0  00002300 5f657869 74005400 5f736574
140004DC0  5f666d6f 64650000 04005f5f 705f5f5f
140004DD0  61726763 00000500 5f5f705f 5f5f6172
140004DE0  67760000 16005f63 65786974 00001500
140004DF0  5f635f65 78697400 3d005f72 65676973
140004E00  7465725f 74687265 61645f6c 6f63616c
140004E10  5f657865 5f617465 7869745f 63616c6c
140004E20  6261636b 00000800 5f636f6e 66696774
140004E30  68726561 646c6f63 616c6500 16005f73
140004E40  65745f6e 65775f6d 6f646500 01005f5f
140004E50  705f5f63 6f6d6d6f 64650000 34005f69
140004E60  6e697469 616c697a 655f6f6e 65786974
140004E70  5f746162 6c650000 3c005f72 65676973
140004E80  7465725f 6f6e6578 69745f66 756e6374
140004E90  696f6e00 1e005f63 72745f61 74657869
140004EA0  74006700 7465726d 696e6174 65006170
140004EB0  692d6d73 2d77696e 2d637274 2d737472
140004EC0  696e672d 6c312d31 2d302e64 6c6c0000
140004ED0  6170692d 6d732d77 696e2d63 72742d73
140004EE0  7464696f 2d6c312d 312d302e 646c6c00
140004EF0  6170692d 6d732d77 696e2d63 72742d68
140004F00  6561702d 6c312d31 2d302e64 6c6c0000
140004F10  6170692d 6d732d77 696e2d63 72742d72
140004F20  756e7469 6d652d6c 312d312d 302e646c
140004F30  6c006170 692d6d73 2d77696e 2d637274
140004F40  2d6d6174 682d6c31 2d312d30 2e646c6c
140004F50  00006170 692d6d73 2d77696e 2d637274
140004F60  2d6c6f63 616c652d 6c312d31 2d302e64
140004F70  6c6c 00003c00 6d656d63 70790000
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
 * variant: B2
 * binary_sha256: 26f9d1bb4ba7697de4c6b7153dc9e822fb6f190f26074fabba4c3756c4bb51ed
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=766) ----

undefined8 FUN_140001000(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  FUN_1400016a0(param_1,&local_48);
  uVar3 = (uint)((ulonglong)param_2 >> 0x20);
  local_c = uVar3 ^ local_c;
  uVar1 = ((local_c >> 0x19 | local_c << 7) ^ local_c) * -0x7a143595;
  uVar1 = (uVar1 >> 0xd ^ uVar1) * -0x3d4d51cb;
  uVar1 = uVar1 >> 0x10 ^ (uint)param_2 ^ uVar1;
  local_10 = uVar1 ^ local_10;
  uVar2 = ((local_10 >> 0x19 | local_10 << 7) ^ local_10) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_14 = uVar3 ^ local_14;
  uVar2 = ((local_14 >> 0x19 | local_14 << 7) ^ local_14) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_18 = uVar1 ^ local_18;
  uVar2 = ((local_18 >> 0x19 | local_18 << 7) ^ local_18) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_1c = uVar3 ^ local_1c;
  uVar2 = ((local_1c >> 0x19 | local_1c << 7) ^ local_1c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_20 = uVar1 ^ local_20;
  uVar2 = ((local_20 >> 0x19 | local_20 << 7) ^ local_20) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_24 = uVar3 ^ local_24;
  uVar2 = ((local_24 >> 0x19 | local_24 << 7) ^ local_24) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_28 = uVar1 ^ local_28;
  uVar2 = ((local_28 >> 0x19 | local_28 << 7) ^ local_28) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_2c = uVar3 ^ local_2c;
  uVar2 = ((local_2c >> 0x19 | local_2c << 7) ^ local_2c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_30 = uVar1 ^ local_30;
  uVar2 = ((local_30 >> 0x19 | local_30 << 7) ^ local_30) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_34 = uVar3 ^ local_34;
  uVar2 = ((local_34 >> 0x19 | local_34 << 7) ^ local_34) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_38 = uVar1 ^ local_38;
  uVar2 = ((local_38 >> 0x19 | local_38 << 7) ^ local_38) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_3c = uVar3 ^ local_3c;
  uVar2 = ((local_3c >> 0x19 | local_3c << 7) ^ local_3c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_40 = uVar1 ^ local_40;
  uVar2 = ((local_40 >> 0x19 | local_40 << 7) ^ local_40) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_44 = uVar3 ^ local_44;
  uVar2 = ((local_44 >> 0x19 | local_44 << 7) ^ local_44) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_48 = uVar1 ^ local_48;
  uVar2 = ((local_48 >> 0x19 | local_48 << 7) ^ local_48) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  return CONCAT44(uVar2 >> 0x10 ^ uVar2 ^ uVar3,uVar1);
}

// ---- 0x140001300 FUN_140001300 (size=755) ----

undefined8 FUN_140001300(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  FUN_1400016a0(param_1,&local_48);
  local_48 = (uint)param_2 ^ local_48;
  uVar1 = ((local_48 >> 0x19 | local_48 << 7) ^ local_48) * -0x7a143595;
  uVar1 = (uVar1 >> 0xd ^ uVar1) * -0x3d4d51cb;
  uVar1 = (uint)((ulonglong)param_2 >> 0x20) ^ uVar1 >> 0x10 ^ uVar1;
  local_44 = uVar1 ^ local_44;
  uVar2 = ((local_44 >> 0x19 | local_44 << 7) ^ local_44) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ (uint)param_2;
  local_40 = uVar3 ^ local_40;
  uVar2 = ((local_40 >> 0x19 | local_40 << 7) ^ local_40) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_3c = uVar1 ^ local_3c;
  uVar2 = ((local_3c >> 0x19 | local_3c << 7) ^ local_3c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_38 = uVar3 ^ local_38;
  uVar2 = ((local_38 >> 0x19 | local_38 << 7) ^ local_38) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_34 = uVar1 ^ local_34;
  uVar2 = ((local_34 >> 0x19 | local_34 << 7) ^ local_34) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_30 = uVar3 ^ local_30;
  uVar2 = ((local_30 >> 0x19 | local_30 << 7) ^ local_30) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_2c = uVar1 ^ local_2c;
  uVar2 = ((local_2c >> 0x19 | local_2c << 7) ^ local_2c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_28 = uVar3 ^ local_28;
  uVar2 = ((local_28 >> 0x19 | local_28 << 7) ^ local_28) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_24 = uVar1 ^ local_24;
  uVar2 = ((local_24 >> 0x19 | local_24 << 7) ^ local_24) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_20 = uVar3 ^ local_20;
  uVar2 = ((local_20 >> 0x19 | local_20 << 7) ^ local_20) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_1c = uVar1 ^ local_1c;
  uVar2 = ((local_1c >> 0x19 | local_1c << 7) ^ local_1c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_18 = uVar3 ^ local_18;
  uVar2 = ((local_18 >> 0x19 | local_18 << 7) ^ local_18) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_14 = uVar1 ^ local_14;
  uVar2 = ((local_14 >> 0x19 | local_14 << 7) ^ local_14) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_10 = uVar3 ^ local_10;
  uVar2 = ((local_10 >> 0x19 | local_10 << 7) ^ local_10) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_c = uVar1 ^ local_c;
  uVar2 = ((local_c >> 0x19 | local_c << 7) ^ local_c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  return CONCAT44(uVar1,uVar2 >> 0x10 ^ uVar2 ^ uVar3);
}

// ---- 0x140001600 FUN_140001600 (size=151) ----

void FUN_140001600(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_18 = *param_1;
  uStack_10 = param_1[1];
  local_28 = 1;
  uStack_20 = 0;
  uVar2 = 0x7e;
  do {
    FUN_140001f10((uint *)&local_28,(uint *)&local_28,(uint *)&local_28);
    if ((*(uint *)(param_2 + (uVar2 >> 5) * 4) >> ((byte)uVar2 & 0x1f) & 1) != 0) {
      FUN_140001f10((uint *)&local_28,(uint *)&local_28,(uint *)&local_18);
    }
    uVar1 = (int)uVar2 - 1;
    uVar2 = (ulonglong)uVar1;
  } while (-1 < (int)uVar1);
  *param_3 = local_28;
  param_3[1] = uStack_20;
  return;
}

// ---- 0x1400016A0 FUN_1400016a0 (size=823) ----

void FUN_1400016a0(longlong param_1,uint *param_2)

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

// ---- 0x1400019E0 FUN_1400019e0 (size=250) ----

undefined8 FUN_1400019e0(char *param_1,uint *param_2)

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

// ---- 0x140001AE0 FUN_140001ae0 (size=1064) ----

void FUN_140001ae0(longlong param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  sbyte sVar3;
  sbyte sVar4;
  sbyte sVar5;
  sbyte sVar6;
  sbyte sVar7;
  sbyte sVar8;
  sbyte sVar9;
  sbyte sVar10;
  uint uVar11;
  longlong lVar12;
  uint uVar13;
  ulonglong uVar14;
  
  iVar2 = 0;
  bVar1 = false;
  uVar14 = 0x1f;
  do {
    uVar13 = (uint)uVar14;
    sVar3 = (sbyte)((uVar13 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (uVar14 >> 3) * 4) >> sVar3 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar4 = (sbyte)((uVar13 - 1 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 1 >> 3) * 4) >> sVar4 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 1)) {
      lVar12 = (longlong)iVar2;
      bVar1 = true;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar5 = (sbyte)((uVar13 - 2 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 2 >> 3) * 4) >> sVar5 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 2)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar6 = (sbyte)((uVar13 - 3 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 3 >> 3) * 4) >> sVar6 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 3)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar7 = (sbyte)((uVar13 - 4 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 4 >> 3) * 4) >> sVar7 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 4)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar8 = (sbyte)((uVar13 + 3 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 5 >> 3) * 4) >> sVar8 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 5)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar9 = (sbyte)((uVar13 + 2 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 6 >> 3) * 4) >> sVar9 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 6)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar10 = (sbyte)((uVar13 + 1 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 7 >> 3) * 4) >> sVar10 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 7)) {
      lVar12 = (longlong)iVar2;
      bVar1 = true;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 8 >> 3) * 4) >> sVar3 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 8)) {
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      bVar1 = true;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 9 >> 3) * 4) >> sVar4 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 9)) {
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      bVar1 = true;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 10 >> 3) * 4) >> sVar5 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 10)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xb >> 3) * 4) >> sVar6 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xb)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xc >> 3) * 4) >> sVar7 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xc)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xd >> 3) * 4) >> sVar8 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xd)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xe >> 3) * 4) >> sVar9 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xe)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xf >> 3) * 4) >> sVar10 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xf)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar14 = (ulonglong)(uVar13 - 0x10);
  } while (-1 < (int)(uVar13 - 0x10));
  *(undefined1 *)(iVar2 + param_2) = 0;
  return;
}

// ---- 0x140001F10 FUN_140001f10 (size=1338) ----

void FUN_140001f10(uint *param_1,uint *param_2,uint *param_3)

{
  uint *puVar1;
  ulonglong uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint uVar14;
  uint uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong local_88;
  undefined8 local_80;
  ulonglong local_78;
  undefined8 local_70;
  uint local_68 [4];
  undefined8 local_58;
  undefined8 local_50;
  
  uVar12 = (ulonglong)*param_2;
  uVar7 = (ulonglong)*param_3;
  uVar17 = (ulonglong)param_3[1];
  uVar13 = (ulonglong)param_3[2];
  uVar18 = (ulonglong)param_3[3];
  uVar9 = *param_3 * uVar12;
  local_58._0_4_ = 0;
  local_58 = 0;
  local_68[0] = (uint)uVar9;
  uVar5 = 4;
  local_50 = 0;
  uVar16 = uVar17 * uVar12 + (uVar9 >> 0x20);
  local_68[1] = (uint)uVar16;
  uVar10 = param_3[2] * uVar12 + (uVar16 >> 0x20);
  local_68[2] = (uint)uVar10;
  uVar12 = uVar12 * uVar18 + (uVar10 >> 0x20);
  local_68[3] = (uint)uVar12;
  uVar9 = uVar12 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar10 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar10];
      local_68[uVar10] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar12 = (ulonglong)local_68[3];
    uVar10 = (ulonglong)local_68[2];
    uVar16 = (ulonglong)local_68[1];
  }
  uVar2 = (ulonglong)param_2[1];
  uVar9 = uVar7 * uVar2 + (uVar16 & 0xffffffff);
  local_68[1] = (int)uVar9;
  uVar10 = (uVar10 & 0xffffffff) + uVar17 * uVar2 + (uVar9 >> 0x20);
  local_68[2] = (int)uVar10;
  uVar12 = (uVar12 & 0xffffffff) + uVar13 * uVar2 + (uVar10 >> 0x20);
  local_68[3] = (int)uVar12;
  uVar5 = 5;
  uVar16 = (ulonglong)(uint)local_58 + uVar18 * uVar2 + (uVar12 >> 0x20);
  local_58 = CONCAT44(local_58._4_4_,(int)uVar16);
  uVar9 = uVar16 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar2];
      local_68[uVar2] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar16 = uVar16 & 0xffffffff;
    uVar12 = uVar12 & 0xffffffff;
    uVar10 = uVar10 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[2];
  uVar9 = uVar7 * uVar2 + (uVar10 & 0xffffffff);
  local_68[2] = (int)uVar9;
  uVar12 = (uVar12 & 0xffffffff) + uVar17 * uVar2 + (uVar9 >> 0x20);
  local_68[3] = (int)uVar12;
  uVar16 = (uVar16 & 0xffffffff) + uVar13 * uVar2 + (uVar12 >> 0x20);
  uVar5 = 6;
  uVar10 = (ulonglong)local_58._4_4_ + uVar18 * uVar2 + (uVar16 >> 0x20);
  local_58 = CONCAT44((int)uVar10,(int)uVar16);
  uVar9 = uVar10 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar2];
      local_68[uVar2] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar10 = uVar10 & 0xffffffff;
    uVar16 = uVar16 & 0xffffffff;
    uVar12 = uVar12 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[3];
  uVar9 = (uVar12 & 0xffffffff) + uVar7 * uVar2;
  local_68[3] = (int)uVar9;
  uVar7 = uVar2 * uVar17 + (uVar9 >> 0x20) + (uVar16 & 0xffffffff);
  uVar9 = (uVar10 & 0xffffffff) + (uVar7 >> 0x20) + uVar13 * uVar2;
  local_58 = CONCAT44((int)uVar9,(int)uVar7);
  uVar9 = (uVar9 >> 0x20) + uVar18 * uVar2 + (local_50 & 0xffffffff);
  local_50 = CONCAT44(local_50._4_4_,(int)uVar9);
  for (uVar5 = 7; (uVar9 >> 0x20 != 0 && (uVar5 < 8)); uVar5 = uVar5 + 1) {
    uVar9 = (uVar9 >> 0x20) + (ulonglong)local_68[uVar5];
    local_68[uVar5] = (uint)uVar9;
  }
  uVar13 = 0;
  local_80 = 0;
  uVar5 = 0;
  local_88 = 0;
  uVar9 = uVar13;
  do {
    uVar7 = uVar9 >> 5;
    bVar3 = (byte)uVar9 & 0x1f;
    uVar6 = (int)uVar9 + 1;
    uVar9 = (ulonglong)uVar6;
    puVar1 = (uint *)((longlong)&local_88 + uVar7 * 4);
    *puVar1 = *puVar1 | (local_68[uVar7] >> bVar3 & 1) << bVar3;
  } while (uVar6 < 0x7f);
  local_70 = 0;
  local_78 = 0;
  uVar9 = uVar13;
  do {
    uVar6 = (int)uVar9 + 0x7f;
    puVar1 = (uint *)((longlong)&local_78 + (uVar9 >> 5) * 4);
    uVar8 = (int)uVar9 + 1;
    *puVar1 = *puVar1 | (local_68[uVar6 >> 5] >> ((byte)uVar6 & 0x1f) & 1) << ((byte)uVar9 & 0x1f);
    uVar9 = (ulonglong)uVar8;
  } while (uVar8 < 0x7f);
  uVar9 = (local_78 & 0xffffffff) + (local_88 & 0xffffffff);
  local_50._4_4_ = local_50._4_4_ >> 0x1e;
  uVar7 = (uVar9 >> 0x20) + (local_78 >> 0x20) + (local_88 >> 0x20);
  uVar10 = (uVar7 >> 0x20) + (local_70 & 0xffffffff) + (local_80 & 0xffffffff);
  uVar6 = (int)(uVar10 >> 0x20) + local_70._4_4_ + local_80._4_4_;
  while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
    uVar6 = uVar6 & 0x7fffffff;
    uVar12 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
    uVar9 = uVar12 & 0xffffffff;
    if ((int)(uVar12 >> 0x20) != 0) {
      uVar12 = (uVar12 >> 0x20) + (uVar7 & 0xffffffff);
      uVar7 = uVar12 & 0xffffffff;
      if ((int)(uVar12 >> 0x20) != 0) {
        uVar12 = (uVar12 >> 0x20) + (uVar10 & 0xffffffff);
        uVar10 = uVar12 & 0xffffffff;
        iVar4 = (int)(uVar12 >> 0x20);
        if (iVar4 != 0) {
          uVar6 = uVar6 + iVar4;
        }
      }
    }
  }
  if (((((int)uVar9 == -1) && ((int)uVar7 == -1)) && ((int)uVar10 == -1)) && (uVar6 == 0x7fffffff))
  {
    uVar9 = uVar13;
    uVar7 = uVar13;
    uVar10 = uVar13;
    uVar6 = uVar5;
  }
  uVar8 = (uint)uVar9;
  uVar11 = (uint)uVar7;
  uVar14 = (uint)uVar10;
  if (local_50._4_4_ != 0) {
    uVar9 = (uVar9 & 0xffffffff) + (ulonglong)local_50._4_4_;
    uVar13 = (uVar7 & 0xffffffff) + (uVar9 >> 0x20);
    uVar7 = (uVar10 & 0xffffffff) + (uVar13 >> 0x20);
    uVar6 = (int)(uVar7 >> 0x20) + uVar6;
    while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
      uVar6 = uVar6 & 0x7fffffff;
      uVar10 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar9 = uVar10 & 0xffffffff;
      if ((int)(uVar10 >> 0x20) != 0) {
        uVar10 = (uVar10 >> 0x20) + (uVar13 & 0xffffffff);
        uVar13 = uVar10 & 0xffffffff;
        if ((int)(uVar10 >> 0x20) != 0) {
          uVar10 = (uVar10 >> 0x20) + (uVar7 & 0xffffffff);
          uVar7 = uVar10 & 0xffffffff;
          iVar4 = (int)(uVar10 >> 0x20);
          if (iVar4 != 0) {
            uVar6 = uVar6 + iVar4;
          }
        }
      }
    }
    uVar14 = (uint)uVar7;
    uVar11 = (uint)uVar13;
    uVar8 = (uint)uVar9;
    uVar15 = 0;
    if (((uVar8 == 0xffffffff) && (uVar11 == 0xffffffff)) &&
       ((uVar14 == 0xffffffff && (uVar6 == 0x7fffffff)))) {
      uVar6 = uVar5;
      uVar8 = 0;
      uVar11 = uVar15;
      uVar14 = uVar15;
    }
    uVar9 = (ulonglong)uVar8 + (ulonglong)local_50._4_4_;
    uVar13 = (ulonglong)uVar11 + (uVar9 >> 0x20);
    uVar7 = (ulonglong)uVar14 + (uVar13 >> 0x20);
    uVar6 = (int)(uVar7 >> 0x20) + uVar6;
    while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
      uVar6 = uVar6 & 0x7fffffff;
      uVar10 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar9 = uVar10 & 0xffffffff;
      if ((int)(uVar10 >> 0x20) != 0) {
        uVar10 = (uVar10 >> 0x20) + (uVar13 & 0xffffffff);
        uVar13 = uVar10 & 0xffffffff;
        if ((int)(uVar10 >> 0x20) != 0) {
          uVar10 = (uVar10 >> 0x20) + (uVar7 & 0xffffffff);
          uVar7 = uVar10 & 0xffffffff;
          iVar4 = (int)(uVar10 >> 0x20);
          if (iVar4 != 0) {
            uVar6 = uVar6 + iVar4;
          }
        }
      }
    }
    uVar14 = (uint)uVar7;
    uVar11 = (uint)uVar13;
    uVar8 = (uint)uVar9;
    if (((uVar8 == 0xffffffff) && (uVar11 == 0xffffffff)) &&
       ((uVar14 == 0xffffffff && (uVar6 == 0x7fffffff)))) {
      uVar6 = uVar5;
      uVar8 = uVar15;
      uVar11 = uVar15;
      uVar14 = 0;
    }
  }
  *param_1 = uVar8;
  param_1[1] = uVar11;
  param_1[2] = uVar14;
  param_1[3] = uVar6;
  return;
}

// ---- 0x140002450 FUN_140002450 (size=854) ----

undefined8 FUN_140002450(int param_1,char *param_2)

{
  byte *pbVar1;
  byte bVar2;
  size_t sVar3;
  void *pvVar4;
  void *_Memory;
  FILE *pFVar5;
  size_t sVar6;
  undefined8 uVar7;
  int iVar8;
  ulonglong uVar9;
  size_t sVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong _Count;
  byte bVar18;
  
  sVar3 = strlen(param_2);
  if (0xf < sVar3 - 1) {
LAB_14000278c:
    puts("ERR key");
    return 2;
  }
  uVar12 = 0;
  uVar13 = 0;
  if (sVar3 != 0) {
    do {
      bVar18 = param_2[uVar13];
      if (bVar18 - 0x30 < 10) {
        iVar8 = bVar18 - 0x30;
      }
      else if (bVar18 - 0x61 < 6) {
        iVar8 = bVar18 - 0x57;
      }
      else {
        if (5 < bVar18 - 0x41) goto LAB_14000278c;
        iVar8 = bVar18 - 0x37;
      }
      if (iVar8 < 0) goto LAB_14000278c;
      uVar13 = uVar13 + 1;
      uVar12 = uVar12 << 4 | (longlong)iVar8;
    } while (uVar13 < sVar3);
  }
  sVar3 = 0x1000;
  pvVar4 = malloc(0x1000);
  if (pvVar4 != (void *)0x0) {
    sVar10 = 0;
    do {
      _Memory = pvVar4;
      if (sVar10 == sVar3) {
        sVar3 = sVar3 * 2;
        _Memory = realloc(pvVar4,sVar3);
        if (_Memory == (void *)0x0) {
          free(pvVar4);
          goto LAB_140002576;
        }
      }
      pFVar5 = (FILE *)__acrt_iob_func(0);
      sVar6 = fread((void *)((longlong)_Memory + sVar10),1,sVar3 - sVar10,pFVar5);
      sVar10 = sVar10 + sVar6;
      pvVar4 = _Memory;
    } while (sVar6 != 0);
    if (_Memory != (void *)0x0) {
      if ((param_1 != 0) && ((sVar10 & 7) != 0)) {
        free(_Memory);
        puts("ERR len");
        return 3;
      }
      _Count = sVar10 + 7 & 0xfffffffffffffff8;
      uVar13 = _Count;
      if (_Count == 0) {
        uVar13 = 1;
      }
      pvVar4 = malloc(uVar13);
      if (pvVar4 == (void *)0x0) {
        free(_Memory);
        puts("ERR mem");
        return 3;
      }
      uVar13 = 0;
      if (_Count != 0) {
        do {
          pbVar1 = (byte *)((longlong)_Memory + uVar13);
          if (uVar13 < sVar10) {
            uVar9 = (ulonglong)*pbVar1;
          }
          else {
            uVar9 = 0;
          }
          if (uVar13 + 1 < sVar10) {
            bVar18 = pbVar1[1];
          }
          else {
            bVar18 = 0;
          }
          if (uVar13 + 2 < sVar10) {
            uVar11 = (ulonglong)pbVar1[2];
          }
          else {
            uVar11 = 0;
          }
          if (uVar13 + 3 < sVar10) {
            uVar17 = (ulonglong)pbVar1[3];
          }
          else {
            uVar17 = 0;
          }
          if (uVar13 + 4 < sVar10) {
            uVar16 = (ulonglong)pbVar1[4];
          }
          else {
            uVar16 = 0;
          }
          if (uVar13 + 5 < sVar10) {
            uVar15 = (ulonglong)pbVar1[5];
          }
          else {
            uVar15 = 0;
          }
          if (uVar13 + 6 < sVar10) {
            uVar14 = (ulonglong)pbVar1[6];
          }
          else {
            uVar14 = 0;
          }
          if (uVar13 + 7 < sVar10) {
            bVar2 = pbVar1[7];
          }
          else {
            bVar2 = 0;
          }
          uVar9 = (((((((ulonglong)bVar2 << 8 | uVar14) << 8 | uVar15) << 8 | uVar16) << 8 | uVar17)
                    << 8 | uVar11) << 8 | (ulonglong)bVar18) << 8 | uVar9;
          if (param_1 == 0) {
            uVar7 = FUN_140001300(uVar12,uVar9);
          }
          else {
            uVar7 = FUN_140001000(uVar12,uVar9);
          }
          *(char *)((longlong)pvVar4 + uVar13) = (char)uVar7;
          *(char *)((longlong)pvVar4 + uVar13 + 1) = (char)((ulonglong)uVar7 >> 8);
          *(char *)((longlong)pvVar4 + uVar13 + 2) = (char)((ulonglong)uVar7 >> 0x10);
          *(char *)((longlong)pvVar4 + uVar13 + 3) = (char)((ulonglong)uVar7 >> 0x18);
          *(char *)((longlong)pvVar4 + uVar13 + 4) = (char)((ulonglong)uVar7 >> 0x20);
          *(char *)((longlong)pvVar4 + uVar13 + 5) = (char)((ulonglong)uVar7 >> 0x28);
          *(char *)((longlong)pvVar4 + uVar13 + 6) = (char)((ulonglong)uVar7 >> 0x30);
          *(char *)((longlong)pvVar4 + uVar13 + 7) = (char)((ulonglong)uVar7 >> 0x38);
          uVar13 = uVar13 + 8;
        } while (uVar13 < _Count);
        pFVar5 = (FILE *)__acrt_iob_func(1);
        fwrite(pvVar4,1,_Count,pFVar5);
      }
      free(_Memory);
      free(pvVar4);
      return 0;
    }
  }
LAB_140002576:
  puts("ERR mem");
  return 3;
}

// ---- 0x1400027B0 FUN_1400027b0 (size=421) ----

undefined8 FUN_1400027b0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong lVar5;
  char *_Str;
  longlong lVar6;
  uint local_68 [4];
  uint local_58 [4];
  undefined8 local_48 [2];
  char local_38 [48];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if (param_1 == 3) {
    lVar3 = 0;
    lVar5 = lVar3;
    while (lVar6 = lVar5 + 1,
          *(char *)(*(longlong *)(param_2 + 8) + lVar5) == (&DAT_140004260)[lVar5]) {
      lVar5 = lVar6;
      if (lVar6 == 4) {
        uVar4 = FUN_140002450(0,*(char **)(param_2 + 0x10));
        return uVar4;
      }
    }
    while (lVar5 = lVar3 + 1,
          *(char *)(*(longlong *)(param_2 + 8) + lVar3) == (&DAT_140004264)[lVar3]) {
      lVar3 = lVar5;
      if (lVar5 == 4) {
        uVar4 = FUN_140002450(1,*(char **)(param_2 + 0x10));
        return uVar4;
      }
    }
  }
  else if (param_1 == 4) {
    lVar3 = 0;
    do {
      lVar5 = lVar3 + 1;
      if (*(char *)(*(longlong *)(param_2 + 8) + lVar3) != (&DAT_140004268)[lVar3])
      goto LAB_140002932;
      lVar3 = lVar5;
    } while (lVar5 != 4);
    uVar4 = FUN_1400019e0(*(char **)(param_2 + 0x10),local_58);
    if (((int)uVar4 != 0) &&
       (uVar4 = FUN_1400019e0(*(char **)(param_2 + 0x18),local_68), (int)uVar4 != 0)) {
      FUN_140001600((undefined8 *)local_58,(longlong)local_68,local_48);
      FUN_140001ae0((longlong)local_48,(longlong)local_38);
      puts(local_38);
      return 0;
    }
    _Str = "ERR hex";
    goto LAB_140002939;
  }
LAB_140002932:
  _Str = "ERR usage";
LAB_140002939:
  puts(_Str);
  return 2;
}

// ---- 0x140002958 FUN_140002958 (size=182) ----

void FUN_140002958(void)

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
  uVar5 = FUN_140002ec8();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002ebc();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_140003000();
    atexit(FUN_14000303c);
    uVar7 = FUN_140002ec0();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002ed0();
      bVar2 = FUN_140002f14();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002ebc);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002ebc();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002ee0();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002ebc();
      uVar5 = thunk_FUN_140002ebc();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002f30(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002A10 FUN_140002a10 (size=16) ----

undefined8 FUN_140002a10(void)

{
  FUN_140002ef8();
  return 0;
}

// ---- 0x140002A20 FUN_140002a20 (size=25) ----

void FUN_140002a20(void)

{
  ulonglong uVar1;
  
  FUN_140002f94();
  uVar1 = FUN_140002ebc();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002A3C __scrt_common_main_seh (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_common_main_seh
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

ulonglong __scrt_common_main_seh(void)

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
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002f30(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar4 = _initterm_e(&DAT_1400041f0,&DAT_140004208);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041d8,&DAT_1400041e8);
        DAT_1400050a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002f20();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002f28();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_1400027b0(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002ba8;
    }
  }
  FUN_140002f30(7);
LAB_140002ba8:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002BB8 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002BCC __scrt_acquire_startup_lock (size=57) ----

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
LAB_140002bfa:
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
      if (bVar2) goto LAB_140002bfa;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002C08 __scrt_initialize_crt (size=58) ----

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
    DAT_1400050b0 = 1;
  }
  __isa_available_init();
  cVar1 = FUN_140002ee0();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002ee0();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002ee0();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002C44 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002f30(5);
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

// ---- 0x140002CD0 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002d5d) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f8; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c0;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_140002d46;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_140002d46:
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

// ---- 0x140002D68 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400050a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002D8C __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_140002ee0();
    FUN_140002ee0();
  }
  return 1;
}

// ---- 0x140002DB8 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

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

// ---- 0x140002DF4 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002E0C __security_init_cookie (size=175) ----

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

// ---- 0x140002EBC FUN_140002ebc (size=3) ----

undefined8 FUN_140002ebc(void)

{
  return 0;
}

// ---- 0x140002EC0 FUN_140002ec0 (size=6) ----

undefined8 FUN_140002ec0(void)

{
  return 1;
}

// ---- 0x140002EC8 FUN_140002ec8 (size=6) ----

undefined8 FUN_140002ec8(void)

{
  return 0x4000;
}

// ---- 0x140002ED0 FUN_140002ed0 (size=14) ----

void FUN_140002ed0(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002ed7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x140002EE0 FUN_140002ee0 (size=3) ----

undefined1 FUN_140002ee0(void)

{
  return 1;
}

// ---- 0x140002EE4 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002EE8 FUN_140002ee8 (size=8) ----

undefined * FUN_140002ee8(void)

{
  return &DAT_140005100;
}

// ---- 0x140002EF0 FUN_140002ef0 (size=8) ----

undefined * FUN_140002ef0(void)

{
  return &DAT_140005108;
}

// ---- 0x140002EF8 FUN_140002ef8 (size=27) ----

void FUN_140002ef8(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140002ee8();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002ef0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002F14 FUN_140002f14 (size=12) ----

bool FUN_140002f14(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x140002F20 FUN_140002f20 (size=8) ----

undefined * FUN_140002f20(void)

{
  return &DAT_140005128;
}

// ---- 0x140002F28 FUN_140002f28 (size=8) ----

undefined * FUN_140002f28(void)

{
  return &DAT_140005120;
}

// ---- 0x140002F30 FUN_140002f30 (size=5) ----

void FUN_140002f30(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002F40 __scrt_is_managed_app (size=82) ----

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

// ---- 0x140002F94 FUN_140002f94 (size=14) ----

void FUN_140002f94(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002f9b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002fa4);
  return;
}

// ---- 0x140002FA4 FUN_140002fa4 (size=90) ----

undefined8 FUN_140002fa4(undefined8 *param_1)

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

// ---- 0x140003000 FUN_140003000 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003000(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004750; puVar1 < &DAT_140004750; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x14000303C FUN_14000303c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000303c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140004760; puVar1 < &DAT_140004760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140003078 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140003163) */
/* WARNING: Removing unreachable block (ram,0x000140003153) */
/* WARNING: Removing unreachable block (ram,0x00014000312e) */
/* WARNING: Removing unreachable block (ram,0x0001400030b2) */
/* WARNING: Removing unreachable block (ram,0x000140003090) */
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
  _DAT_140005008 = 1;
  DAT_14000500c = 2;
  uVar7 = DAT_140005020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140005008 = 2;
    DAT_14000500c = 6;
    uVar7 = DAT_140005020 & 0xffffffffffffffee;
  }
  DAT_140005020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140005008 = 3;
      uVar5 = DAT_14000500c | 8;
      uVar7 = DAT_140005020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140005008 = 5;
        uVar5 = DAT_14000500c | 0x28;
        uVar7 = DAT_140005020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000500c = DAT_14000500c | 0x68;
          _DAT_140005008 = 6;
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

// ---- 0x140003314 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x1400033E0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400033e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003406 FUN_140003406 (size=29) ----

void FUN_140003406(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140003424 FUN_140003424 (size=23) ----

bool FUN_140003424(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
