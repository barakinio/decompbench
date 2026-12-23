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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=766) ----
unsigned __int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2)
{
  int v2; // ebx
  unsigned __int64 v3; // rdi
  int v4; // eax
  int v5; // edx
  unsigned int v6; // eax
  unsigned int v7; // ecx
  int v8; // r8d
  unsigned int v9; // eax
  unsigned int v10; // ecx
  int v11; // r9d
  unsigned int v12; // eax
  unsigned int v13; // ecx
  int v14; // edx
  unsigned int v15; // eax
  unsigned int v16; // ecx
  int v17; // r8d
  unsigned int v18; // eax
  unsigned int v19; // ecx
  int v20; // r9d
  unsigned int v21; // eax
  unsigned int v22; // ecx
  int v23; // edx
  unsigned int v24; // eax
  unsigned int v25; // ecx
  int v26; // r8d
  unsigned int v27; // eax
  unsigned int v28; // ecx
  int v29; // r9d
  unsigned int v30; // eax
  unsigned int v31; // ecx
  int v32; // edx
  unsigned int v33; // eax
  unsigned int v34; // ecx
  int v35; // r8d
  unsigned int v36; // eax
  unsigned int v37; // ecx
  int v38; // r9d
  unsigned int v39; // eax
  unsigned int v40; // ecx
  int v41; // r10d
  unsigned int v42; // eax
  unsigned int v43; // ecx
  unsigned int v44; // r8d
  int v45; // eax
  unsigned int v46; // ecx
  unsigned int v47; // edx
  int v48; // eax
  __int64 v49; // rcx
  int v51; // [rsp+20h] [rbp-48h] BYREF
  int v52; // [rsp+24h] [rbp-44h]
  int v53; // [rsp+28h] [rbp-40h]
  int v54; // [rsp+2Ch] [rbp-3Ch]
  int v55; // [rsp+30h] [rbp-38h]
  int v56; // [rsp+34h] [rbp-34h]
  int v57; // [rsp+38h] [rbp-30h]
  int v58; // [rsp+3Ch] [rbp-2Ch]
  int v59; // [rsp+40h] [rbp-28h]
  int v60; // [rsp+44h] [rbp-24h]
  int v61; // [rsp+48h] [rbp-20h]
  int v62; // [rsp+4Ch] [rbp-1Ch]
  int v63; // [rsp+50h] [rbp-18h]
  int v64; // [rsp+54h] [rbp-14h]
  int v65; // [rsp+58h] [rbp-10h]
  int v66; // [rsp+5Ch] [rbp-Ch]

  v2 = a2;
  v3 = HIDWORD(a2);
  sub_1400016A0(a1, &v51);
  v4 = __ROR4__(v66 ^ v3, 25);
  v5 = (-1028477387 * ((-2048144789 * (v66 ^ v3 ^ v4)) ^ ((-2048144789 * (v66 ^ (unsigned int)v3 ^ v4)) >> 13)))
     ^ v2
     ^ ((-1028477387
       * ((-2048144789 * (v66 ^ (unsigned int)v3 ^ v4)) ^ ((-2048144789 * (v66 ^ (unsigned int)v3 ^ v4)) >> 13))) >> 16);
  v6 = __ROR4__(v65 ^ v5, 25);
  v7 = -1028477387 * ((-2048144789 * (v65 ^ v5 ^ v6)) ^ ((-2048144789 * (v65 ^ v5 ^ v6)) >> 13));
  v8 = v3 ^ v7 ^ HIWORD(v7);
  v9 = __ROR4__(v64 ^ v8, 25);
  v10 = -1028477387 * ((-2048144789 * (v64 ^ v8 ^ v9)) ^ ((-2048144789 * (v64 ^ v8 ^ v9)) >> 13));
  v11 = v5 ^ v10 ^ HIWORD(v10);
  v12 = __ROR4__(v63 ^ v11, 25);
  v13 = -1028477387 * ((-2048144789 * (v63 ^ v11 ^ v12)) ^ ((-2048144789 * (v63 ^ v11 ^ v12)) >> 13));
  v14 = v8 ^ v13 ^ HIWORD(v13);
  v15 = __ROR4__(v62 ^ v14, 25);
  v16 = -1028477387 * ((-2048144789 * (v62 ^ v14 ^ v15)) ^ ((-2048144789 * (v62 ^ v14 ^ v15)) >> 13));
  v17 = v11 ^ v16 ^ HIWORD(v16);
  v18 = __ROR4__(v61 ^ v17, 25);
  v19 = -1028477387 * ((-2048144789 * (v61 ^ v17 ^ v18)) ^ ((-2048144789 * (v61 ^ v17 ^ v18)) >> 13));
  v20 = v14 ^ v19 ^ HIWORD(v19);
  v21 = __ROR4__(v60 ^ v20, 25);
  v22 = -1028477387 * ((-2048144789 * (v60 ^ v20 ^ v21)) ^ ((-2048144789 * (v60 ^ v20 ^ v21)) >> 13));
  v23 = v17 ^ v22 ^ HIWORD(v22);
  v24 = __ROR4__(v59 ^ v23, 25);
  v25 = -1028477387 * ((-2048144789 * (v59 ^ v23 ^ v24)) ^ ((-2048144789 * (v59 ^ v23 ^ v24)) >> 13));
  v26 = v20 ^ v25 ^ HIWORD(v25);
  v27 = __ROR4__(v58 ^ v26, 25);
  v28 = -1028477387 * ((-2048144789 * (v58 ^ v26 ^ v27)) ^ ((-2048144789 * (v58 ^ v26 ^ v27)) >> 13));
  v29 = v23 ^ v28 ^ HIWORD(v28);
  v30 = __ROR4__(v57 ^ v29, 25);
  v31 = -1028477387 * ((-2048144789 * (v57 ^ v29 ^ v30)) ^ ((-2048144789 * (v57 ^ v29 ^ v30)) >> 13));
  v32 = v26 ^ v31 ^ HIWORD(v31);
  v33 = __ROR4__(v56 ^ v32, 25);
  v34 = -1028477387 * ((-2048144789 * (v56 ^ v32 ^ v33)) ^ ((-2048144789 * (v56 ^ v32 ^ v33)) >> 13));
  v35 = v29 ^ v34 ^ HIWORD(v34);
  v36 = __ROR4__(v55 ^ v35, 25);
  v37 = -1028477387 * ((-2048144789 * (v55 ^ v35 ^ v36)) ^ ((-2048144789 * (v55 ^ v35 ^ v36)) >> 13));
  v38 = v32 ^ v37 ^ HIWORD(v37);
  v39 = __ROR4__(v54 ^ v38, 25);
  v40 = -1028477387 * ((-2048144789 * (v54 ^ v38 ^ v39)) ^ ((-2048144789 * (v54 ^ v38 ^ v39)) >> 13));
  v41 = v35 ^ v40 ^ HIWORD(v40);
  v42 = __ROR4__(v53 ^ v41, 25);
  v43 = -1028477387 * ((-2048144789 * (v53 ^ v41 ^ v42)) ^ ((-2048144789 * (v53 ^ v41 ^ v42)) >> 13));
  v44 = v38 ^ v43 ^ HIWORD(v43);
  v45 = __ROR4__(v52 ^ v44, 25);
  v46 = -1028477387 * ((-2048144789 * (v52 ^ v44 ^ v45)) ^ ((-2048144789 * (v52 ^ v44 ^ v45)) >> 13));
  v47 = v41 ^ v46 ^ HIWORD(v46);
  v48 = __ROR4__(v51 ^ v47, 25);
  v49 = -1028477387 * ((-2048144789 * (v51 ^ v47 ^ v48)) ^ ((-2048144789 * (v51 ^ v47 ^ v48)) >> 13));
  return v47 | ((v44 ^ v49 ^ ((unsigned __int64)(unsigned int)v49 >> 16)) << 32);
}

// ---- 0x140001300 sub_140001300 (size=755) ----
unsigned __int64 __fastcall sub_140001300(__int64 a1, __int64 a2)
{
  int v3; // eax
  int v4; // r9d
  unsigned int v5; // eax
  unsigned int v6; // ecx
  int v7; // edx
  unsigned int v8; // eax
  unsigned int v9; // ecx
  int v10; // r8d
  unsigned int v11; // eax
  unsigned int v12; // ecx
  int v13; // r9d
  unsigned int v14; // eax
  unsigned int v15; // ecx
  int v16; // edx
  unsigned int v17; // eax
  unsigned int v18; // ecx
  int v19; // r8d
  unsigned int v20; // eax
  unsigned int v21; // ecx
  int v22; // r9d
  unsigned int v23; // eax
  unsigned int v24; // ecx
  int v25; // edx
  unsigned int v26; // eax
  unsigned int v27; // ecx
  int v28; // r8d
  unsigned int v29; // eax
  unsigned int v30; // ecx
  int v31; // r9d
  unsigned int v32; // eax
  unsigned int v33; // ecx
  int v34; // edx
  unsigned int v35; // eax
  unsigned int v36; // ecx
  int v37; // r8d
  unsigned int v38; // eax
  unsigned int v39; // ecx
  int v40; // r9d
  unsigned int v41; // eax
  unsigned int v42; // ecx
  unsigned int v43; // r10d
  int v44; // eax
  unsigned int v45; // ecx
  unsigned int v46; // edx
  int v47; // eax
  __int64 v48; // rcx
  int v50; // [rsp+20h] [rbp-48h] BYREF
  int v51; // [rsp+24h] [rbp-44h]
  int v52; // [rsp+28h] [rbp-40h]
  int v53; // [rsp+2Ch] [rbp-3Ch]
  int v54; // [rsp+30h] [rbp-38h]
  int v55; // [rsp+34h] [rbp-34h]
  int v56; // [rsp+38h] [rbp-30h]
  int v57; // [rsp+3Ch] [rbp-2Ch]
  int v58; // [rsp+40h] [rbp-28h]
  int v59; // [rsp+44h] [rbp-24h]
  int v60; // [rsp+48h] [rbp-20h]
  int v61; // [rsp+4Ch] [rbp-1Ch]
  int v62; // [rsp+50h] [rbp-18h]
  int v63; // [rsp+54h] [rbp-14h]
  int v64; // [rsp+58h] [rbp-10h]
  int v65; // [rsp+5Ch] [rbp-Ch]

  sub_1400016A0(a1, &v50);
  v3 = __ROR4__(v50 ^ a2, 25);
  v4 = (-1028477387 * ((-2048144789 * (v50 ^ a2 ^ v3)) ^ ((-2048144789 * (v50 ^ (unsigned int)a2 ^ v3)) >> 13)))
     ^ ((-1028477387
       * ((-2048144789 * (v50 ^ (unsigned int)a2 ^ v3)) ^ ((-2048144789 * (v50 ^ (unsigned int)a2 ^ v3)) >> 13))) >> 16)
     ^ HIDWORD(a2);
  v5 = __ROR4__(v51 ^ v4, 25);
  v6 = -1028477387 * ((-2048144789 * (v51 ^ v4 ^ v5)) ^ ((-2048144789 * (v51 ^ v4 ^ v5)) >> 13));
  v7 = a2 ^ v6 ^ HIWORD(v6);
  v8 = __ROR4__(v52 ^ v7, 25);
  v9 = -1028477387 * ((-2048144789 * (v52 ^ v7 ^ v8)) ^ ((-2048144789 * (v52 ^ v7 ^ v8)) >> 13));
  v10 = v4 ^ v9 ^ HIWORD(v9);
  v11 = __ROR4__(v53 ^ v10, 25);
  v12 = -1028477387 * ((-2048144789 * (v53 ^ v10 ^ v11)) ^ ((-2048144789 * (v53 ^ v10 ^ v11)) >> 13));
  v13 = v7 ^ v12 ^ HIWORD(v12);
  v14 = __ROR4__(v54 ^ v13, 25);
  v15 = -1028477387 * ((-2048144789 * (v54 ^ v13 ^ v14)) ^ ((-2048144789 * (v54 ^ v13 ^ v14)) >> 13));
  v16 = v10 ^ v15 ^ HIWORD(v15);
  v17 = __ROR4__(v55 ^ v16, 25);
  v18 = -1028477387 * ((-2048144789 * (v55 ^ v16 ^ v17)) ^ ((-2048144789 * (v55 ^ v16 ^ v17)) >> 13));
  v19 = v13 ^ v18 ^ HIWORD(v18);
  v20 = __ROR4__(v56 ^ v19, 25);
  v21 = -1028477387 * ((-2048144789 * (v56 ^ v19 ^ v20)) ^ ((-2048144789 * (v56 ^ v19 ^ v20)) >> 13));
  v22 = v16 ^ v21 ^ HIWORD(v21);
  v23 = __ROR4__(v57 ^ v22, 25);
  v24 = -1028477387 * ((-2048144789 * (v57 ^ v22 ^ v23)) ^ ((-2048144789 * (v57 ^ v22 ^ v23)) >> 13));
  v25 = v19 ^ v24 ^ HIWORD(v24);
  v26 = __ROR4__(v58 ^ v25, 25);
  v27 = -1028477387 * ((-2048144789 * (v58 ^ v25 ^ v26)) ^ ((-2048144789 * (v58 ^ v25 ^ v26)) >> 13));
  v28 = v22 ^ v27 ^ HIWORD(v27);
  v29 = __ROR4__(v59 ^ v28, 25);
  v30 = -1028477387 * ((-2048144789 * (v59 ^ v28 ^ v29)) ^ ((-2048144789 * (v59 ^ v28 ^ v29)) >> 13));
  v31 = v25 ^ v30 ^ HIWORD(v30);
  v32 = __ROR4__(v60 ^ v31, 25);
  v33 = -1028477387 * ((-2048144789 * (v60 ^ v31 ^ v32)) ^ ((-2048144789 * (v60 ^ v31 ^ v32)) >> 13));
  v34 = v28 ^ v33 ^ HIWORD(v33);
  v35 = __ROR4__(v61 ^ v34, 25);
  v36 = -1028477387 * ((-2048144789 * (v61 ^ v34 ^ v35)) ^ ((-2048144789 * (v61 ^ v34 ^ v35)) >> 13));
  v37 = v31 ^ v36 ^ HIWORD(v36);
  v38 = __ROR4__(v62 ^ v37, 25);
  v39 = -1028477387 * ((-2048144789 * (v62 ^ v37 ^ v38)) ^ ((-2048144789 * (v62 ^ v37 ^ v38)) >> 13));
  v40 = v34 ^ v39 ^ HIWORD(v39);
  v41 = __ROR4__(v63 ^ v40, 25);
  v42 = -1028477387 * ((-2048144789 * (v63 ^ v40 ^ v41)) ^ ((-2048144789 * (v63 ^ v40 ^ v41)) >> 13));
  v43 = v37 ^ v42 ^ HIWORD(v42);
  v44 = __ROR4__(v64 ^ v43, 25);
  v45 = -1028477387 * ((-2048144789 * (v64 ^ v43 ^ v44)) ^ ((-2048144789 * (v64 ^ v43 ^ v44)) >> 13));
  v46 = v40 ^ v45 ^ HIWORD(v45);
  v47 = __ROR4__(v65 ^ v46, 25);
  v48 = -1028477387 * ((-2048144789 * (v65 ^ v46 ^ v47)) ^ ((-2048144789 * (v65 ^ v46 ^ v47)) >> 13));
  return ((unsigned __int64)v46 << 32) | v43 ^ v48 ^ ((unsigned __int64)(unsigned int)v48 >> 16);
}

// ---- 0x140001600 sub_140001600 (size=151) ----
unsigned __int64 __fastcall sub_140001600(__int128 *a1, __int64 a2, _OWORD *a3)
{
  __int128 v3; // xmm0
  int i; // ebx
  unsigned __int64 result; // rax
  __int128 v8; // [rsp+20h] [rbp-28h] BYREF
  __int128 v9; // [rsp+30h] [rbp-18h] BYREF

  v3 = *a1;
  v8 = 1u;
  v9 = v3;
  for ( i = 126; i >= 0; --i )
  {
    sub_140001F10(&v8, &v8, &v8);
    result = (unsigned __int64)(unsigned int)i >> 5;
    if ( ((*(_DWORD *)(a2 + 4 * result) >> i) & 1) != 0 )
      result = sub_140001F10(&v8, &v8, &v9);
  }
  *a3 = v8;
  return result;
}

// ---- 0x1400016A0 sub_1400016A0 (size=823) ----
__int64 __fastcall sub_1400016A0(__int64 a1, _DWORD *a2)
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

// ---- 0x1400019E0 sub_1400019E0 (size=250) ----
_BOOL8 __fastcall sub_1400019E0(const char *a1, __int64 a2)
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

// ---- 0x140001AE0 sub_140001AE0 (size=1064) ----
__int64 __fastcall sub_140001AE0(__int64 a1, __int64 a2)
{
  __int64 result; // rax
  int v3; // r10d
  int i; // r9d
  char v7; // di
  __int64 v8; // rdx
  char v9; // si
  __int64 v10; // rdx
  char v11; // bp
  __int64 v12; // rdx
  char v13; // r14
  __int64 v14; // rdx
  char v15; // r15
  __int64 v16; // rdx
  unsigned __int64 v17; // rdx
  char v18; // r12
  char v19; // cl
  __int64 v20; // rdx
  char v21; // r13
  int v22; // r8d
  __int64 v23; // rdx
  unsigned int v24; // r8d
  __int64 v25; // rdx
  __int64 v26; // r8
  unsigned __int64 v27; // r8
  __int64 v28; // rdx
  __int64 v29; // r8
  unsigned __int64 v30; // r8
  __int64 v31; // rdx
  __int64 v32; // r8
  unsigned __int64 v33; // r8
  char v34; // dl
  __int64 v35; // r8
  unsigned __int64 v36; // r8
  char v37; // dl
  __int64 v38; // r8
  unsigned __int64 v39; // r8
  char v40; // dl
  __int64 v41; // r8
  unsigned __int64 v42; // r8
  char v43; // dl
  __int64 v44; // r8
  unsigned __int64 v45; // r8
  char v46; // dl
  __int64 v47; // r8
  unsigned int v48; // edx
  __int64 v49; // rcx
  __int64 v50; // rdx

  result = 0;
  v3 = 0;
  for ( i = 31; i >= 0; i -= 16 )
  {
    v7 = 4 * (i & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)i >> 3)) >> v7) & 0xF) != 0 || v3 != 0 || i == 0 )
    {
      v3 = 1;
      v8 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v8 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)i >> 3)) >> (4 * (i & 7)))
                                          & 0xF];
    }
    v9 = 4 * ((i - 1) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 1) >> 3)) >> v9) & 0xF) != 0 || v3 != 0 || i == 1 )
    {
      v10 = (int)result;
      v3 = 1;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v10 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 1) >> 3)) >> (4 * ((i - 1) & 7)))
                                           & 0xF];
    }
    v11 = 4 * ((i - 2) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 2) >> 3)) >> v11) & 0xF) != 0 || v3 != 0 || i == 2 )
    {
      v3 = 1;
      v12 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v12 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 2) >> 3)) >> (4 * ((i - 2) & 7)))
                                           & 0xF];
    }
    v13 = 4 * ((i - 3) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 3) >> 3)) >> v13) & 0xF) != 0 || v3 != 0 || i == 3 )
    {
      v3 = 1;
      v14 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v14 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 3) >> 3)) >> (4 * ((i - 3) & 7)))
                                           & 0xF];
    }
    v15 = 4 * ((i - 4) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 4) >> 3)) >> v15) & 0xF) != 0 || v3 != 0 || i == 4 )
    {
      v3 = 1;
      v16 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v16 + a2) = a0123456789abcd[(*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 4) >> 3)) >> (4 * ((i - 4) & 7)))
                                           & 0xF];
    }
    v17 = (unsigned __int64)(unsigned int)(i - 5) >> 3;
    v18 = 4 * ((i + 3) & 7);
    if ( ((*(_DWORD *)(a1 + 4 * v17) >> v18) & 0xF) != 0 || v3 != 0 || i == 5 )
    {
      v19 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v17) >> (4 * ((i + 3) & 7))) & 0xF];
      v3 = 1;
      v20 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v20 + a2) = v19;
    }
    v21 = 4 * ((i + 2) & 7);
    v22 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 6) >> 3)) >> v21) & 0xF;
    if ( v22 != 0 || v3 != 0 || i == 6 )
    {
      v3 = 1;
      v23 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v23 + a2) = a0123456789abcd[v22];
    }
    v24 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 7) >> 3)) >> (4 * ((i + 1) & 7))) & 0xF;
    if ( v24 != 0 || v3 != 0 || i == 7 )
    {
      v25 = v24;
      v26 = (int)result;
      v3 = 1;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v26 + a2) = a0123456789abcd[v25];
    }
    v27 = (unsigned __int64)(unsigned int)(i - 8) >> 3;
    v28 = (*(_DWORD *)(a1 + 4 * v27) >> v7) & 0xF;
    if ( ((*(_DWORD *)(a1 + 4 * v27) >> v7) & 0xF) != 0 || v3 != 0 || i == 8 )
    {
      v29 = (int)result;
      result = (unsigned int)(result + 1);
      v3 = 1;
      *(_BYTE *)(v29 + a2) = a0123456789abcd[v28];
    }
    v30 = (unsigned __int64)(unsigned int)(i - 9) >> 3;
    v31 = (*(_DWORD *)(a1 + 4 * v30) >> v9) & 0xF;
    if ( ((*(_DWORD *)(a1 + 4 * v30) >> v9) & 0xF) != 0 || v3 != 0 || i == 9 )
    {
      v32 = (int)result;
      result = (unsigned int)(result + 1);
      v3 = 1;
      *(_BYTE *)(v32 + a2) = a0123456789abcd[v31];
    }
    v33 = (unsigned __int64)(unsigned int)(i - 10) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v33) >> v11) & 0xF) != 0 || v3 != 0 || i == 10 )
    {
      v34 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v33) >> v11) & 0xF];
      v3 = 1;
      v35 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v35 + a2) = v34;
    }
    v36 = (unsigned __int64)(unsigned int)(i - 11) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v36) >> v13) & 0xF) != 0 || v3 != 0 || i == 11 )
    {
      v37 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v36) >> v13) & 0xF];
      v3 = 1;
      v38 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v38 + a2) = v37;
    }
    v39 = (unsigned __int64)(unsigned int)(i - 12) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v39) >> v15) & 0xF) != 0 || v3 != 0 || i == 12 )
    {
      v40 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v39) >> v15) & 0xF];
      v3 = 1;
      v41 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v41 + a2) = v40;
    }
    v42 = (unsigned __int64)(unsigned int)(i - 13) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v42) >> v18) & 0xF) != 0 || v3 != 0 || i == 13 )
    {
      v43 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v42) >> v18) & 0xF];
      v3 = 1;
      v44 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v44 + a2) = v43;
    }
    v45 = (unsigned __int64)(unsigned int)(i - 14) >> 3;
    if ( ((*(_DWORD *)(a1 + 4 * v45) >> v21) & 0xF) != 0 || v3 != 0 || i == 14 )
    {
      v46 = a0123456789abcd[(*(_DWORD *)(a1 + 4 * v45) >> v21) & 0xF];
      v3 = 1;
      v47 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v47 + a2) = v46;
    }
    v48 = (*(_DWORD *)(a1 + 4 * ((unsigned __int64)(unsigned int)(i - 15) >> 3)) >> (4 * ((i + 1) & 7))) & 0xF;
    if ( v48 != 0 || v3 != 0 || i == 15 )
    {
      v49 = v48;
      v3 = 1;
      v50 = (int)result;
      result = (unsigned int)(result + 1);
      *(_BYTE *)(v50 + a2) = a0123456789abcd[v49];
    }
  }
  *(_BYTE *)((int)result + a2) = 0;
  return result;
}

// ---- 0x140001F10 sub_140001F10 (size=1338) ----
__int64 __fastcall sub_140001F10(_DWORD *a1, unsigned int *a2, unsigned int *a3)
{
  __int64 v3; // r10
  __int64 v5; // rdi
  __int64 v6; // r12
  __int64 v7; // rsi
  __int64 v8; // r14
  unsigned int v10; // ebx
  unsigned int v11; // r8d
  unsigned __int64 v12; // r11
  unsigned __int64 v13; // r9
  unsigned __int64 v14; // r10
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
  __int64 v83; // [rsp+0h] [rbp-48h]
  __int64 v84; // [rsp+8h] [rbp-40h]
  __int64 v85; // [rsp+10h] [rbp-38h] BYREF
  __int64 v86; // [rsp+18h] [rbp-30h]
  unsigned __int64 v87; // [rsp+20h] [rbp-28h] BYREF
  int v88; // [rsp+28h] [rbp-20h]
  int v89; // [rsp+2Ch] [rbp-1Ch]
  __int64 v90; // [rsp+30h] [rbp-18h]
  __int64 v91; // [rsp+38h] [rbp-10h]

  v3 = *a2;
  v5 = *a3;
  v6 = a3[1];
  v7 = a3[2];
  v8 = a3[3];
  v10 = 0;
  v90 = 0;
  v11 = 4;
  v91 = 0;
  v12 = ((unsigned __int64)(v3 * v5) >> 32) + v3 * v6;
  v87 = __PAIR64__(v6, v5) * (unsigned int)v3;
  v13 = HIDWORD(v12) + v3 * (unsigned int)v7;
  v88 = HIDWORD(v12) + v3 * v7;
  v14 = HIDWORD(v13) + v8 * v3;
  v89 = v14;
  v15 = HIDWORD(v14);
  if ( HIDWORD(v14) != 0 )
  {
    do
    {
      if ( v11 >= 8 )
        break;
      v16 = (_DWORD *)&v87 + v11++;
      v17 = (unsigned int)*v16 + v15;
      *v16 = v17;
      v15 = HIDWORD(v17);
    }
    while ( v15 != 0 );
    v10 = v90;
    LODWORD(v14) = v89;
    LODWORD(v13) = v88;
    LODWORD(v12) = HIDWORD(v87);
  }
  v18 = a2[1];
  HIDWORD(v87) = v12 + v18 * v5;
  v19 = (((unsigned __int64)(unsigned int)v12 + v18 * v5) >> 32) + v18 * v6 + (unsigned int)v13;
  v88 = v19;
  v20 = HIDWORD(v19) + v18 * v7 + (unsigned int)v14;
  v21 = v18 * v8;
  v89 = v20;
  v22 = 5;
  v23 = HIDWORD(v20) + v21;
  v24 = v23 + v10;
  LODWORD(v90) = v23 + v10;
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
    LODWORD(v24) = v90;
    LODWORD(v20) = v89;
    LODWORD(v19) = v88;
  }
  v28 = a2[2];
  v88 = v19 + v28 * v5;
  v29 = (((unsigned __int64)(unsigned int)v19 + v28 * v5) >> 32) + v28 * v6 + (unsigned int)v20;
  v89 = v29;
  v30 = HIDWORD(v29) + v28 * v7 + (unsigned int)v24;
  v31 = v28 * v8;
  LODWORD(v90) = v30;
  v32 = 6;
  v33 = HIDWORD(v30) + v31;
  v34 = v33 + HIDWORD(v90);
  HIDWORD(v90) += v33;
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
    LODWORD(v34) = HIDWORD(v90);
    LODWORD(v30) = v90;
    LODWORD(v29) = v89;
  }
  v38 = a2[3];
  v39 = v38 * v5;
  v40 = v38 * v8;
  v89 = v39 + v29;
  LODWORD(v90) = v30 + ((v39 + (unsigned __int64)(unsigned int)v29) >> 32) + v6 * v38;
  v41 = (((unsigned int)v30 + ((v39 + (unsigned __int64)(unsigned int)v29) >> 32) + v6 * v38) >> 32) + v38 * v7;
  v42 = 7;
  HIDWORD(v90) = v41 + v34;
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

// ---- 0x140002450 sub_140002450 (size=854) ----
__int64 __fastcall sub_140002450(int a1, const char *a2)
{
  size_t v4; // r9
  unsigned __int64 v5; // rsi
  size_t v6; // r8
  int v7; // ecx
  int v8; // ecx
  size_t v9; // rdi
  char *v10; // r14
  unsigned __int64 v11; // rbx
  char *v12; // rax
  FILE *v13; // rax
  size_t v14; // rax
  unsigned __int64 v16; // r13
  size_t v17; // rcx
  void *v18; // r15
  unsigned __int64 v19; // rdi
  char *v20; // rcx
  unsigned __int8 v21; // r12
  unsigned __int8 v22; // r15
  unsigned __int8 v23; // bp
  unsigned __int8 v24; // r11
  unsigned __int8 v25; // r10
  unsigned __int8 v26; // r9
  unsigned __int8 v27; // r8
  unsigned __int8 v28; // al
  unsigned __int64 v29; // rdx
  unsigned __int64 v30; // rax
  unsigned __int64 v31; // rax
  FILE *v32; // rax
  char *Buffer; // [rsp+70h] [rbp+18h]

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
              {
                free(v10);
                goto LABEL_21;
              }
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
            puts("ERR len");
            return 3;
          }
          else
          {
            v16 = (v11 + 7) & 0xFFFFFFFFFFFFFFF8uLL;
            v17 = v16;
            if ( v16 == 0 )
              v17 = 1;
            Buffer = (char *)malloc(v17);
            v18 = Buffer;
            if ( Buffer != nullptr )
            {
              v19 = 0;
              if ( v16 != 0 )
              {
                do
                {
                  v20 = &v10[v19];
                  if ( v19 >= v11 )
                    v21 = 0;
                  else
                    v21 = *v20;
                  if ( v19 + 1 >= v11 )
                    v22 = 0;
                  else
                    v22 = v20[1];
                  if ( v19 + 2 >= v11 )
                    v23 = 0;
                  else
                    v23 = v20[2];
                  if ( v19 + 3 >= v11 )
                    v24 = 0;
                  else
                    v24 = v20[3];
                  if ( v19 + 4 >= v11 )
                    v25 = 0;
                  else
                    v25 = v20[4];
                  if ( v19 + 5 >= v11 )
                    v26 = 0;
                  else
                    v26 = v20[5];
                  if ( v19 + 6 >= v11 )
                    v27 = 0;
                  else
                    v27 = v20[6];
                  if ( v19 + 7 >= v11 )
                    v28 = 0;
                  else
                    v28 = v20[7];
                  v29 = v21
                      | ((v22
                        | ((v23
                          | ((v24 | ((v25 | ((v26 | ((v27 | ((unsigned __int64)v28 << 8)) << 8)) << 8)) << 8)) << 8)) << 8)) << 8);
                  if ( a1 != 0 )
                    v30 = sub_140001000(v5, v29);
                  else
                    v30 = sub_140001300(v5, v29);
                  v18 = Buffer;
                  Buffer[v19] = v30;
                  v31 = v30 >> 8;
                  Buffer[v19 + 1] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 2] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 3] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 4] = v31;
                  v31 >>= 8;
                  Buffer[v19 + 5] = v31;
                  *(_WORD *)&Buffer[v19 + 6] = (unsigned int)v31 >> 8;
                  v19 += 8LL;
                }
                while ( v19 < v16 );
                v32 = _acrt_iob_func(1u);
                fwrite(Buffer, 1u, (v11 + 7) & 0xFFFFFFFFFFFFFFF8uLL, v32);
              }
              free(v10);
              free(v18);
              return 0;
            }
            else
            {
              free(v10);
              puts("ERR mem");
              return 3;
            }
          }
        }
        else
        {
LABEL_21:
          puts("ERR mem");
          return 3;
        }
      }
    }
  }
  puts("ERR key");
  return 2;
}

// ---- 0x1400027B0 main (size=421) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // r8
  __int64 v10; // rax
  __int64 v11; // rdx
  char v12; // cl
  char v14; // dl
  __int64 v15; // rax
  char v16; // cl
  const char *v17; // rcx
  _BYTE v18[16]; // [rsp+20h] [rbp-68h] BYREF
  __int128 v19; // [rsp+30h] [rbp-58h] BYREF
  __int128 v20; // [rsp+40h] [rbp-48h] BYREF
  char Buffer[56]; // [rsp+50h] [rbp-38h] BYREF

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
        return sub_140002450(0, argv[2]);
    }
    while ( 1 )
    {
      v14 = v9[v10++];
      if ( v14 != aDec[v10 - 1] )
        break;
      if ( v10 == 4 )
        return sub_140002450(1, argv[2]);
    }
  }
  else if ( argc == 4 )
  {
    v15 = 0;
    while ( 1 )
    {
      v16 = argv[1][v15++];
      if ( v16 != aPow[v15 - 1] )
        break;
      if ( v15 == 4 )
      {
        if ( sub_1400019E0(argv[2], (__int64)&v19) && sub_1400019E0(argv[3], (__int64)v18) )
        {
          sub_140001600(&v19, (__int64)v18, &v20);
          sub_140001AE0((__int64)&v20, (__int64)Buffer);
          puts(Buffer);
          return 0;
        }
        v17 = "ERR hex";
        goto LABEL_18;
      }
    }
  }
  v17 = "ERR usage";
LABEL_18:
  puts(v17);
  return 2;
}

// ---- 0x140002EE4 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002F34 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x1400033E0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140003400 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
