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
- Variant: `B1`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p09_pack / B1

## File
- binary: `p09_pack.exe`
- sha256: `ab2434de2e92b6fc666cfbd555689a744defaae6870a3a9e2ea18d22daa5af7c`
- size: 18944 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2DB0 (VA 0x140002DB0)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x294C | 0x2A00 | 6.295 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x13F6 | 0x1400 | 4.199 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0x140 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x30C | 0x400 | 3.332 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x2C | 0x200 | 0.645 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `memset`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `malloc`, `free`, `realloc`, `_set_new_mode`
- **api-ms-win-crt-stdio-l1-1-0.dll** (8): `puts`, `fwrite`, `fread`, `__acrt_iob_func`, `_setmode`, `_set_fmode`, `_fileno`, `__p__commode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (21): `_set_app_type`, `_configure_narrow_argv`, `_seh_filter_exe`, `_crt_atexit`, `_get_initial_narrow_environment`, `terminate`, `_initterm_e`, `exit`, `_exit`, `_execute_onexit_table`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_crt_at_quick_exit`, `_initterm`, `_register_onexit_function`, `_seh_filter_dll`, `_initialize_onexit_table`, `_initialize_narrow_environment`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140006040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

149 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004030 | .rdata | ascii | `<P` |
| 0x140004038 | .rdata | ascii | `NP` |
| 0x140004048 | .rdata | ascii | `pP` |
| 0x140004050 | .rdata | ascii | `zP` |
| 0x140004090 | .rdata | ascii | `@Q` |
| 0x1400040B8 | .rdata | ascii | `xQ` |
| 0x1400040C8 | .rdata | ascii | `hQ` |
| 0x1400040D8 | .rdata | ascii | `VQ` |
| 0x1400040F0 | .rdata | ascii | `<S` |
| 0x140004118 | .rdata | ascii | `"R` |
| 0x140004120 | .rdata | ascii | `0R` |
| 0x140004128 | .rdata | ascii | `>R` |
| 0x140004130 | .rdata | ascii | `HR` |
| 0x140004138 | .rdata | ascii | `RR` |
| 0x140004140 | .rdata | ascii | `&S` |
| 0x140004178 | .rdata | ascii | `8Q` |
| 0x140004180 | .rdata | ascii | `.Q` |
| 0x140004188 | .rdata | ascii | `&Q` |
| 0x140004198 | .rdata | ascii | `JQ` |
| 0x1400041C0 | .rdata | ascii | `$5` |
| 0x1400041C8 | .rdata | ascii | `$5` |
| 0x140004200 | .rdata | ascii | `t+` |
| 0x140004220 | .rdata | ascii | `d+` |
| 0x140004280 | .rdata | ascii | `ERR usage` |
| 0x140004290 | .rdata | ascii | `ERR mem` |
| 0x140004298 | .rdata | ascii | `ERR len` |
| 0x1400042A0 | .rdata | ascii | `ERR code` |
| 0x1400042B0 | .rdata | ascii | `ERR magic` |
| 0x1400042C0 | .rdata | ascii | `ERR trunc` |
| 0x140004338 | .rdata | ascii | `@\`` |
| 0x140004610 | .rdata | ascii | `dF` |
| 0x140004618 | .rdata | ascii | `i)` |
| 0x14000461C | .rdata | ascii | `x)` |
| 0x140004624 | .rdata | ascii | `**` |
| 0x14000462C | .rdata | ascii | `@.` |
| 0x140004630 | .rdata | ascii | `Y.` |
| 0x140004634 | .rdata | ascii | `o.` |
| 0x140004638 | .rdata | ascii | `/1` |
| 0x14000463C | .rdata | ascii | `(5` |
| 0x140004640 | .rdata | ascii | `,5` |
| 0x140004654 | .rdata | ascii | `46` |
| 0x14000465C | .rdata | ascii | `97` |
| 0x140004660 | .rdata | ascii | `l7` |
| 0x140004A31 | .rdata | ascii | `t?` |
| 0x140004A35 | .rdata | ascii | `dD` |
| 0x140004A59 | .rdata | ascii | `t?` |
| 0x140004A5D | .rdata | ascii | `dD` |
| 0x140004A80 | .rdata | ascii | `$" ` |
| 0x140004AFC | .rdata | ascii | `9'` |
| 0x140004B10 | .rdata | ascii | `9'` |
| 0x140004B1F | .rdata | ascii | `0!` |
| 0x140004B30 | .rdata | ascii | `\`$` |
| 0x140004B4C | .rdata | ascii | `\`$` |
| 0x140004B5C | .rdata | ascii | `\`$` |
| 0x140004C38 | .rdata | ascii | `49` |
| 0x140004D50 | .rdata | ascii | `bP` |
| 0x140004D58 | .rdata | ascii | `0N` |
| 0x140004D68 | .rdata | ascii | `H@` |
| 0x140004D6C | .rdata | ascii | `hN` |
| 0x140004D78 | .rdata | ascii | `HS` |
| 0x140004D80 | .rdata | ascii | `\`O` |
| 0x140004D8C | .rdata | ascii | `hS` |
| 0x140004D90 | .rdata | ascii | `xA` |
| 0x140004E18 | .rdata | ascii | `<P` |
| 0x140004E20 | .rdata | ascii | `NP` |
| 0x140004E30 | .rdata | ascii | `pP` |
| 0x140004E38 | .rdata | ascii | `zP` |
| 0x140004E78 | .rdata | ascii | `@Q` |
| 0x140004EA0 | .rdata | ascii | `xQ` |
| 0x140004EB0 | .rdata | ascii | `hQ` |
| 0x140004EC0 | .rdata | ascii | `VQ` |
| 0x140004ED8 | .rdata | ascii | `<S` |
| 0x140004F00 | .rdata | ascii | `"R` |
| 0x140004F08 | .rdata | ascii | `0R` |
| 0x140004F10 | .rdata | ascii | `>R` |
| 0x140004F18 | .rdata | ascii | `HR` |
| 0x140004F20 | .rdata | ascii | `RR` |
| 0x140004F28 | .rdata | ascii | `&S` |
| 0x140004F60 | .rdata | ascii | `8Q` |
| 0x140004F68 | .rdata | ascii | `.Q` |
| 0x140004F70 | .rdata | ascii | `&Q` |
| 0x140004F80 | .rdata | ascii | `JQ` |
| 0x140004FAA | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004FC4 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004FDA | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004FF0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x14000500A | .rdata | ascii | `InitializeSListHead` |
| 0x140005020 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x14000503E | .rdata | ascii | `GetStartupInfoW` |
| 0x140005050 | .rdata | ascii | `GetModuleHandleW` |
| 0x140005062 | .rdata | ascii | `KERNEL32.dll` |
| 0x140005072 | .rdata | ascii | `memset` |
| 0x14000507C | .rdata | ascii | `__C_specific_handler` |
| 0x140005094 | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x1400050B4 | .rdata | ascii | `__current_exception` |
| 0x1400050CA | .rdata | ascii | `__current_exception_context` |
| 0x1400050E6 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x1400050FA | .rdata | ascii | `free` |
| 0x140005102 | .rdata | ascii | `malloc` |
| 0x14000510C | .rdata | ascii | `__acrt_iob_func` |
| 0x14000511A | .rdata | utf16 | `c&` |
| 0x14000511E | .rdata | ascii | `_fileno` |
| 0x140005128 | .rdata | ascii | `fread` |
| 0x140005130 | .rdata | ascii | `fwrite` |
| 0x14000513A | .rdata | ascii | `puts` |
| 0x140005142 | .rdata | ascii | `realloc` |
| 0x140005148 | .rdata | utf16 | `cW` |
| 0x14000514C | .rdata | ascii | `_setmode` |
| 0x140005158 | .rdata | ascii | `_seh_filter_exe` |
| 0x140005166 | .rdata | utf16 | `eB` |
| 0x14000516A | .rdata | ascii | `_set_app_type` |
| 0x14000517A | .rdata | ascii | `__setusermatherr` |
| 0x14000518E | .rdata | ascii | `_configure_narrow_argv` |
| 0x1400051A8 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x1400051CA | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x1400051E8 | .rdata | utf16 | `t6` |
| 0x1400051EC | .rdata | ascii | `_initterm` |
| 0x1400051F4 | .rdata | utf16 | `m7` |
| 0x1400051F8 | .rdata | ascii | `_initterm_e` |
| 0x140005202 | .rdata | utf16 | `eU` |
| 0x140005206 | .rdata | ascii | `exit` |
| 0x14000520E | .rdata | ascii | `_exit` |
| 0x140005212 | .rdata | utf16 | `tT` |
| 0x140005216 | .rdata | ascii | `_set_fmode` |
| 0x140005224 | .rdata | ascii | `__p___argc` |
| 0x140005232 | .rdata | ascii | `__p___argv` |
| 0x140005240 | .rdata | ascii | `_cexit` |
| 0x14000524A | .rdata | ascii | `_c_exit` |
| 0x140005250 | .rdata | utf16 | `t=` |
| 0x140005254 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140005282 | .rdata | ascii | `_configthreadlocale` |
| 0x140005298 | .rdata | ascii | `_set_new_mode` |
| 0x1400052A8 | .rdata | ascii | `__p__commode` |
| 0x1400052B8 | .rdata | ascii | `_seh_filter_dll` |
| 0x1400052C6 | .rdata | utf16 | `l4` |
| 0x1400052CA | .rdata | ascii | `_initialize_onexit_table` |
| 0x1400052E6 | .rdata | ascii | `_register_onexit_function` |
| 0x1400052FE | .rdata | utf16 | `n"` |
| 0x140005302 | .rdata | ascii | `_execute_onexit_table` |
| 0x14000531A | .rdata | ascii | `_crt_atexit` |
| 0x140005328 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x14000533E | .rdata | ascii | `terminate` |
| 0x140005348 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140005368 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140005388 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x1400053AA | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x1400053CA | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x1400053EE | .rdata | ascii | `memcpy` |
| 0x140006081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  a84f0000 00000000 c24f0000 00000000
140004010  d84f0000 00000000 ee4f0000 00000000
140004020  08500000 00000000 1e500000 00000000
140004030  3c500000 00000000 4e500000 00000000
140004040  00000000 00000000 70500000 00000000
140004050  7a500000 00000000 92500000 00000000
140004060  b2500000 00000000 c8500000 00000000
140004070  ec530000 00000000 00000000 00000000
140004080  00510000 00000000 f8500000 00000000
140004090  40510000 00000000 96520000 00000000
1400040A0  00000000 00000000 80520000 00000000
1400040B0  00000000 00000000 78510000 00000000
1400040C0  00000000 00000000 68510000 00000000
1400040D0  8c510000 00000000 56510000 00000000
1400040E0  18530000 00000000 c8510000 00000000
1400040F0  3c530000 00000000 f6510000 00000000
140004100  04520000 00000000 0c520000 00000000
140004110  00530000 00000000 22520000 00000000
140004120  30520000 00000000 3e520000 00000000
140004130  48520000 00000000 52520000 00000000
140004140  26530000 00000000 ea510000 00000000
140004150  e4520000 00000000 b6520000 00000000
140004160  c8520000 00000000 a6510000 00000000
140004170  00000000 00000000 38510000 00000000
140004180  2e510000 00000000 26510000 00000000
140004190  0a510000 00000000 4a510000 00000000
1400041A0  14520000 00000000 1c510000 00000000
1400041B0  a6520000 00000000 00000000 00000000
1400041C0  24350040 01000000 24350040 01000000
1400041D0  f0380040 01000000 10390040 01000000
1400041E0  10390040 01000000 00000000 00000000
1400041F0  d7380040 01000000 00000000 00000000
140004200  742b0040 01000000 00000000 00000000
140004210  00000000 00000000 ac2a0040 01000000
140004220  642b0040 01000000 00000000 00000000
140004230  00000000 00000000 00000000 00000000
140004240  00000000 00000000 00000000 00000000
140004250  06000000 05000000 04000000 03000000
140004260  0a000000 09000000 08000000 07000000
140004270  0e000000 0d000000 0c000000 0b000000
140004280  45525220 75736167 65000000 00000000
140004290  45525220 6d656d00 45525220 6c656e00
1400042A0  45525220 636f6465 00000000 00000000
1400042B0  45525220 6d616769 63000000 00000000
1400042C0  45525220 7472756e 63000000 00000000
1400042D0  ffffffff ffffffff ffffffff ffffffff
1400042E0  40010000 00000000 00000000 00000000
1400042F0  00000000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00000000 00000000
140004330  00000000 00000000 40600040 01000000
140004340  00000000 00000000 00000000 00000000
140004350  c0410040 01000000 d0410040 01000000
140004360  00000000 00000000 00000000 00000000
140004370  00010000 00000000 00000000 00000000
140004380  00000000 00000000 00000000 00000000
140004390  00000000 00000000 00000000 00000000
1400043A0  00000000 00000000 00000000 00000000
1400043B0  00000000 00000000 00000000 00000000
1400043C0  00000000 00000000 00000000 00000000
1400043D0  00000000 00000000 00000000 00000000
1400043E0  00460040 01000000 00000000 00000000
1400043F0  00000000 00000000 c8410040 01000000
140004400  d8410040 01000000 e0410040 01000000
140004410  e8410040 01000000 f0410040 01000000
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
140004600  18000000 03800380 18460000 4c000000
140004610  64460000 20000000 69290000 78290000
140004620  da290000 2a2a0000 7f2a0000 402e0000
140004630  592e0000 6f2e0000 2f310000 28350000
140004640  2c350000 94350000 ac350000 e0350000
140004650  fc350000 34360000 ed360000 39370000
140004660  6c370000 00100000 b0170000 10280000
140004670  900f0000 c0380000 17000000 16390000
140004680  36000000 00000000 00000000 00000000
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
1400048C0  00000000 00000000 00000000 00000000
1400048D0  00000000 00000000 00000000 00000000
1400048E0  00000000 00000000 00000000 00000000
1400048F0  00000000 00000000 00000000 00000000
140004900  00000000 00000000 00000000 00000000
140004910  00000000 00000000 00000000 00000000
140004920  00000000 00000000 00000000 00000000
140004930  00000000 00000000 00000000 00000000
140004940  00000000 00000000 00000000 00000000
140004950  00000000 00000000 00000000 00000000
140004960  00000000 00000000 00000000 00000000
140004970  00000000 00000000 00000000 00000000
140004980  00000000 00000000 00000000 00000000
140004990  00000000 00000000 00000000 00000000
1400049A0  00000000 00000000 00000000 00000000
1400049B0  00000000 00000000 00000000 00000000
1400049C0  00000000 00000000 00000000 00000000
1400049D0  00000000 00000000 01110700 1134aa00
1400049E0  1101a400 0af008e0 06600000 21100400
1400049F0  1074a900 0854a800 f0170000 24180000
140004A00  d8490000 21000000 f0170000 24180000
140004A10  d8490000 011d0500 1d014000 0fc00d30
140004A20  0c500000 211d0a00 1de43d00 19d43e00
140004A30  15743f00 0d644400 04f43c00 301a0000
140004A40  9f1a0000 144a0000 21000a00 00f43c00
140004A50  00e43d00 00d43e00 00743f00 00644400
140004A60  301a0000 9f1a0000 144a0000 21000000
140004A70  301a0000 9f1a0000 144a0000 01240900
140004A80  242220f0 1ee01cd0 1ac01870 17601650
140004A90  15300000 011c0700 1c018407 07e00570
140004AA0  04600330 02500000 010c0200 0cf20250
140004AB0  01060300 06340300 06700000 21050200
140004AC0  05640200 a0100000 b3100000 b04a0000
140004AD0  21000000 a0100000 b3100000 b04a0000
140004AE0  01100600 10740800 10340700 10320ce0
140004AF0  21050200 05640600 00270000 39270000
140004B00  e04a0000 21000200 00640600 00270000
140004B10  39270000 e04a0000 01060200 06520230
140004B20  21110600 11740400 0c640500 05540800
140004B30  60240000 a6240000 184b0000 21000600
140004B40  00740400 00640500 00540800 60240000
140004B50  a6240000 184b0000 21000000 60240000
140004B60  a6240000 184b0000 01040100 04120000
140004B70  01140800 14640700 14540600 14340500
140004B80  14121070 01040100 04420000 01040100
140004B90  04420000 01060200 06320230 010a0400
140004BA0  0a340600 0a320670 01060200 06320230
140004BB0  01040100 04420000 01040100 04420000
140004BC0  090f0600 0f640900 0f340800 0f520b70
140004BD0  d6370000 02000000 cd2b0000 d22c0000
140004BE0  16390000 d22c0000 062d0000 182d0000
140004BF0  16390000 d22c0000 01060200 06320250
140004C00  01040100 04420000 01040100 04420000
140004C10  01040100 04420000 01060200 06320230
140004C20  09040100 04220000 d6370000 01000000
140004C30  87300000 11310000 34390000 11310000
140004C40  01020100 02500000 01040100 04420000
140004C50  01060200 06320230 01040100 04420000
140004C60  01060200 06320230 01060200 06320230
140004C70  01140800 14640800 14540700 14340600
140004C80  14321070 01040100 04420000 01040100
140004C90  04420000 01040100 04420000 01040100
140004CA0  04420000 01040100 04420000 01040100
140004CB0  04420000 010d0400 0d340a00 0d520650
140004CC0  01090200 09320250 01040100 04420000
140004CD0  01070200 07011300 01040100 04420000
140004CE0  010a0400 0a340600 0a320670 010a0400
140004CF0  0a340600 0a320670 010a0400 0a340600
140004D00  0a320670 01040100 04420000 01040100
140004D10  04420000 01040100 04420000 01040100
140004D20  04420000 01040100 04420000 01040100
140004D30  04420000 00000000 01000000 00000000
140004D40  01000000 e84d0000 00000000 00000000
140004D50  62500000 00400000 304e0000 00000000
140004D60  00000000 e6500000 48400000 684e0000
140004D70  00000000 00000000 48530000 80400000
140004D80  604f0000 00000000 00000000 68530000
140004D90  78410000 b04e0000 00000000 00000000
140004DA0  88530000 c8400000 a04e0000 00000000
140004DB0  00000000 aa530000 b8400000 904e0000
140004DC0  00000000 00000000 ca530000 a8400000
140004DD0  00000000 00000000 00000000 00000000
140004DE0  00000000 00000000 a84f0000 00000000
140004DF0  c24f0000 00000000 d84f0000 00000000
140004E00  ee4f0000 00000000 08500000 00000000
140004E10  1e500000 00000000 3c500000 00000000
140004E20  4e500000 00000000 00000000 00000000
140004E30  70500000 00000000 7a500000 00000000
140004E40  92500000 00000000 b2500000 00000000
140004E50  c8500000 00000000 ec530000 00000000
140004E60  00000000 00000000 00510000 00000000
140004E70  f8500000 00000000 40510000 00000000
140004E80  96520000 00000000 00000000 00000000
140004E90  80520000 00000000 00000000 00000000
140004EA0  78510000 00000000 00000000 00000000
140004EB0  68510000 00000000 8c510000 00000000
140004EC0  56510000 00000000 18530000 00000000
140004ED0  c8510000 00000000 3c530000 00000000
140004EE0  f6510000 00000000 04520000 00000000
140004EF0  0c520000 00000000 00530000 00000000
140004F00  22520000 00000000 30520000 00000000
140004F10  3e520000 00000000 48520000 00000000
140004F20  52520000 00000000 26530000 00000000
140004F30  ea510000 00000000 e4520000 00000000
140004F40  b6520000 00000000 c8520000 00000000
140004F50  a6510000 00000000 00000000 00000000
140004F60  38510000 00000000 2e510000 00000000
140004F70  26510000 00000000 0a510000 00000000
140004F80  4a510000 00000000 14520000 00000000
140004F90  1c510000 00000000 a6520000 00000000
140004FA0  00000000 00000000 80045175 65727950
140004FB0  6572666f 726d616e 6365436f 756e7465
140004FC0  72004102 47657443 75727265 6e745072
140004FD0  6f636573 73496400 45024765 74437572
140004FE0  72656e74 54687265 61644964 00001903
140004FF0  47657453 79737465 6d54696d 65417346
140005000  696c6554 696d6500 9903496e 69746961
140005010  6c697a65 534c6973 74486561 6400b705
140005020  53657455 6e68616e 646c6564 45786365
140005030  7074696f 6e46696c 74657200 00034765
140005040  74537461 72747570 496e666f 5700a402
140005050  4765744d 6f64756c 6548616e 646c6557
140005060  00004b45 524e454c 33322e64 6c6c0000
140005070  3e006d65 6d736574 00000800 5f5f435f
140005080  73706563 69666963 5f68616e 646c6572
140005090  00002500 5f5f7374 645f7479 70655f69
1400050A0  6e666f5f 64657374 726f795f 6c697374
1400050B0  00001b00 5f5f6375 7272656e 745f6578
1400050C0  63657074 696f6e00 1c005f5f 63757272
1400050D0  656e745f 65786365 7074696f 6e5f636f
1400050E0  6e746578 74005643 52554e54 494d4531
1400050F0  34302e64 6c6c0000 18006672 65650000
140005100  19006d61 6c6c6f63 00000000 5f5f6163
140005110  72745f69 6f625f66 756e6300 26005f66
140005120  696c656e 6f008300 66726561 64008a00
140005130  66777269 74650000 93007075 74730000
140005140  1a007265 616c6c6f 63005700 5f736574
140005150  6d6f6465 00004000 5f736568 5f66696c
140005160  7465725f 65786500 42005f73 65745f61
140005170  70705f74 79706500 09005f5f 73657475
140005180  7365726d 61746865 72720000 18005f63
140005190  6f6e6669 67757265 5f6e6172 726f775f
1400051A0  61726776 00003300 5f696e69 7469616c
1400051B0  697a655f 6e617272 6f775f65 6e766972
1400051C0  6f6e6d65 6e740000 28005f67 65745f69
1400051D0  6e697469 616c5f6e 6172726f 775f656e
1400051E0  7669726f 6e6d656e 74003600 5f696e69
1400051F0  74746572 6d003700 5f696e69 74746572
140005200  6d5f6500 55006578 69740000 23005f65
140005210  78697400 54005f73 65745f66 6d6f6465
140005220  00000400 5f5f705f 5f5f6172 67630000
140005230  05005f5f 705f5f5f 61726776 00001600
140005240  5f636578 69740000 15005f63 5f657869
140005250  74003d00 5f726567 69737465 725f7468
140005260  72656164 5f6c6f63 616c5f65 78655f61
140005270  74657869 745f6361 6c6c6261 636b0000
140005280  08005f63 6f6e6669 67746872 6561646c
140005290  6f63616c 65001600 5f736574 5f6e6577
1400052A0  5f6d6f64 65000100 5f5f705f 5f636f6d
1400052B0  6d6f6465 00003f00 5f736568 5f66696c
1400052C0  7465725f 646c6c00 34005f69 6e697469
1400052D0  616c697a 655f6f6e 65786974 5f746162
1400052E0  6c650000 3c005f72 65676973 7465725f
1400052F0  6f6e6578 69745f66 756e6374 696f6e00
140005300  22005f65 78656375 74655f6f 6e657869
140005310  745f7461 626c6500 1e005f63 72745f61
140005320  74657869 74001d00 5f637274 5f61745f
140005330  71756963 6b5f6578 69740000 67007465
140005340  726d696e 61746500 6170692d 6d732d77
140005350  696e2d63 72742d68 6561702d 6c312d31
140005360  2d302e64 6c6c0000 6170692d 6d732d77
140005370  696e2d63 72742d73 7464696f 2d6c312d
140005380  312d302e 646c6c00 6170692d 6d732d77
140005390  696e2d63 72742d72 756e7469 6d652d6c
1400053A0  312d312d 302e646c 6c006170 692d6d73
1400053B0  2d77696e 2d637274 2d6d6174 682d6c31
1400053C0  2d312d30 2e646c6c 00006170 692d6d73
1400053D0  2d77696e 2d637274 2d6c6f63 616c652d
1400053E0  6c312d31 2d302e64 6c6c0000 3c006d65
1400053F0  6d63 70790000
~~~

.data
~~~
140006000  01000000 02000000 00000800 00000000
140006010  00000002 00000000 ffffffff ffffffff
140006020  ffffffff 01000000 00000000 00000000
140006030  00000000 00000000 00000000 00000000
140006040  32a2df2d 992b0000 00000000 00000000
140006050  00000000 00000000 00000000 00000000
140006060  00000000 00000000 00000000 00000000
140006070  00000000 00000000 00000000 00000000
140006080  cd5d20d2 66d4ffff 00000000 00000000
140006090  01000000 00000000 00000000 00000000
1400060A0  00000000 00000000 00000000 00000000
1400060B0  00000000 00000000 00000000 00000000
1400060C0  00000000 00000000 00000000 00000000
1400060D0  00000000 00000000 00000000 00000000
1400060E0  00000000 00000000 00000000 00000000
1400060F0  00000000 00000000 00000000 00000000
140006100  00000000 00000000 00000000 00000000
140006110  00000000 00000000 00000000 00000000
140006120  00000000 00000000 00000000 00000000
140006130  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140004350 -> 1400041C0 "$5"  d0410040 01000000
1400043F8 -> 1400041C8 "$5"  d8410040 01000000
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
 * variant: B1
 * binary_sha256: ab2434de2e92b6fc666cfbd555689a744defaae6870a3a9e2ea18d22daa5af7c
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x1400010A0 FUN_1400010a0 (size=136) ----

void FUN_1400010a0(longlong *param_1,uint param_2,int param_3)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  
  for (iVar2 = param_3 + -1; -1 < iVar2; iVar2 = iVar2 + -1) {
    plVar3 = param_1 + 2;
    iVar1 = (int)param_1[3];
    if (iVar1 == 0) {
      *(undefined1 *)(*plVar3 + *param_1) = 0;
      iVar1 = (int)param_1[3];
    }
    if ((param_2 >> ((byte)iVar2 & 0x1f) & 1) != 0) {
      *(byte *)(*plVar3 + *param_1) =
           *(byte *)(*plVar3 + *param_1) | (byte)(0x80 >> ((byte)iVar1 & 0x1f));
    }
    iVar1 = (int)param_1[3] + 1;
    *(int *)(param_1 + 3) = iVar1;
    if (iVar1 == 8) {
      *plVar3 = *plVar3 + 1;
      *(undefined4 *)(param_1 + 3) = 0;
    }
  }
  return;
}

// ---- 0x140001130 FUN_140001130 (size=292) ----

void FUN_140001130(longlong param_1,longlong param_2)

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

// ---- 0x140001280 FUN_140001280 (size=870) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001280(longlong param_1,int param_2,void *param_3)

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
  
  uStack_30 = 0x140001299;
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

// ---- 0x1400015F0 FUN_1400015f0 (size=508) ----

ulonglong FUN_1400015f0(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4)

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
        if (2 < uVar10) goto LAB_140001668;
LAB_140001754:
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
LAB_140001668:
        uVar11 = 0;
        uVar3 = 0;
        uVar12 = 1;
        if (uVar6 == 0) goto LAB_140001754;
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
        if (uVar1 < 3) goto LAB_140001754;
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

// ---- 0x1400017F0 FUN_1400017f0 (size=568) ----

undefined8 FUN_1400017f0(longlong param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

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
      uVar17 = FUN_1400015f0(param_1,param_2,(longlong)_Memory,param_2 + 8 + uVar17);
      FUN_140001280((longlong)_Memory,(int)uVar17,local_518);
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
          FUN_140001130((longlong)local_518,(longlong)local_418);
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

// ---- 0x140001A30 FUN_140001a30 (size=2571) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001a30(char *param_1,ulonglong param_2,undefined8 *param_3,ulonglong *param_4)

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
      if (DAT_140006000 < 5) {
        iVar14 = 0;
        iVar15 = 1;
      }
      else {
        auVar3._4_8_ = uStack_1e0;
        auVar3._0_4_ = uStack_1e4;
        auVar3._12_4_ = local_1d8;
        iVar15 = 0xd;
        auVar3 = vpsllvd_avx2(auVar3,_DAT_140004260);
        auVar4._4_8_ = uStack_1d0;
        auVar4._0_4_ = uStack_1d4;
        auVar4._12_4_ = local_1c8;
        auVar4 = vpsllvd_avx2(auVar4,_DAT_140004250);
        auVar5._4_8_ = uStack_1f0;
        auVar5._0_4_ = aiStack_1fc[2];
        auVar5._12_4_ = local_1e8;
        auVar5 = vpsllvd_avx2(auVar5,_DAT_140004270);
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
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
          }
        }
        *(undefined1 *)(uVar13 + (longlong)_Memory) =
             auStack_138[(int)((local_1b8[(longlong)iVar19 + 0x10] - iVar15) + uVar12)];
        uVar12 = (int)uVar13 + 1;
        uVar13 = (ulonglong)uVar12;
      } while (uVar12 < uVar7);
    }
    _Memory_00 = _Memory;
    if ((iVar14 != 0) + uVar21 != param_2 - 0x10c) goto LAB_140001e2e;
  }
  _Memory = (void *)0x0;
  if ((uVar8 != 0) && (_Memory = malloc((ulonglong)uVar8), _Memory == (void *)0x0)) {
    free(_Memory_00);
    return 5;
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
  }
  uVar21 = 0;
  uVar11 = 0;
  bVar9 = false;
  uVar13 = uVar21;
  if (uVar7 == 0) {
LAB_1400023d7:
    bVar22 = (uint)uVar13 == uVar7;
LAB_1400023da:
    if ((bVar22) && ((uint)uVar11 == uVar8)) {
      free(_Memory_00);
      *param_3 = _Memory;
      *param_4 = (ulonglong)uVar8;
      return 0;
    }
  }
  else {
    do {
      if (bVar9) goto LAB_140002408;
      iVar14 = (int)uVar21;
      uVar13 = (ulonglong)(iVar14 + 1U);
      if (iVar14 + 1U < uVar7) {
        bVar17 = *(byte *)(uVar21 + (longlong)_Memory_00);
        iVar15 = 0;
        uVar12 = (uint)uVar11;
        if ((char)bVar17 < '\0') {
          if (uVar8 <= uVar12) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar12 + 1);
          uVar13 = (ulonglong)(iVar14 + 2);
LAB_140001f66:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_140002006;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002006:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_1400020a6;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_1400020a6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_140002146;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002146:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_1400021e6;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_1400021e6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_140002286;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002286:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_140002326;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002326:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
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
                goto LAB_1400023c9;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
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
              goto LAB_140001f66;
            }
          }
LAB_1400023b8:
          bVar9 = true;
          if (iVar15 == 0) goto LAB_1400023c3;
        }
      }
      else {
LAB_1400023c3:
        bVar9 = true;
      }
LAB_1400023c9:
      uVar21 = uVar13;
    } while ((uint)uVar13 < uVar7);
    if (!bVar9) goto LAB_1400023d7;
  }
LAB_140002408:
  free(_Memory_00);
LAB_140001e2e:
  free(_Memory);
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
  return 3;
}

// ---- 0x140002460 FUN_140002460 (size=657) ----

undefined8 FUN_140002460(int param_1,longlong param_2)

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
          goto LAB_1400025a7;
        }
      }
      pFVar3 = (FILE *)__acrt_iob_func(0);
      sVar5 = fread(_Memory + sVar7,1,_NewSize - sVar7,pFVar3);
      sVar7 = sVar7 + sVar5;
      pcVar4 = _Memory;
    } while (sVar5 != 0);
    if (_Memory != (char *)0x0) {
      if (cVar1 != 'c') {
        uVar6 = FUN_140001a30(_Memory,sVar7,&local_res20,&local_res18);
        iVar2 = (int)uVar6;
LAB_1400025d6:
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
        uVar6 = FUN_1400017f0((longlong)_Memory,sVar7,&local_res20,(longlong *)&local_res18);
        iVar2 = (int)uVar6;
        goto LAB_1400025d6;
      }
      free(_Memory);
      pcVar4 = "ERR len";
      goto LAB_14000257e;
    }
  }
LAB_1400025a7:
  pcVar4 = "ERR mem";
LAB_14000257e:
  puts(pcVar4);
  return 3;
}

// ---- 0x140002700 FUN_140002700 (size=173) ----

void * FUN_140002700(size_t *param_1)

{
  void *_Memory;
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t _NewSize;
  size_t sVar3;
  
  _NewSize = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory == (void *)0x0) {
    return (void *)0x0;
  }
  sVar3 = 0;
  do {
    pvVar1 = _Memory;
    if (sVar3 == _NewSize) {
      _NewSize = _NewSize * 2;
      pvVar1 = realloc(_Memory,_NewSize);
      if (pvVar1 == (void *)0x0) {
        free(_Memory);
        return (void *)0x0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar2 = fread((void *)((longlong)pvVar1 + sVar3),1,_NewSize - sVar3,_File);
    sVar3 = sVar3 + sVar2;
    _Memory = pvVar1;
  } while (sVar2 != 0);
  *param_1 = sVar3;
  return pvVar1;
}

// ---- 0x1400027C0 __chkstk (size=78) ----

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

// ---- 0x140002810 FUN_140002810 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400028fb) */
/* WARNING: Removing unreachable block (ram,0x0001400028eb) */
/* WARNING: Removing unreachable block (ram,0x0001400028c6) */
/* WARNING: Removing unreachable block (ram,0x00014000284a) */
/* WARNING: Removing unreachable block (ram,0x000140002828) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002810(void)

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
    _DAT_140006008 = 0x8000;
    _DAT_140006010 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_1400060a4 = DAT_1400060a4 | 1;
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
      DAT_1400060a4 = DAT_1400060a4 | 2;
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
  DAT_140006000 = 1;
  DAT_140006004 = 2;
  uVar7 = DAT_140006018 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    DAT_140006000 = 2;
    DAT_140006004 = 6;
    uVar7 = DAT_140006018 & 0xffffffffffffffee;
  }
  DAT_140006018 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      DAT_140006000 = 3;
      uVar5 = DAT_140006004 | 8;
      uVar7 = DAT_140006018;
      if ((uVar11 & 0x20) != 0) {
        DAT_140006000 = 5;
        uVar5 = DAT_140006004 | 0x28;
        uVar7 = DAT_140006018 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_140006004 = DAT_140006004 | 0x68;
          DAT_140006000 = 6;
          uVar5 = DAT_140006004;
          uVar7 = DAT_140006018 & 0xffffffffffffffd9;
        }
      }
      DAT_140006018 = uVar7;
      DAT_140006004 = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140006018 = DAT_140006018 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_1400060a8 = uVar8 & 0x400ff;
        DAT_140006018 = DAT_140006018 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400060a8) {
          DAT_140006018 = DAT_140006018 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140006018 = DAT_140006018 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x140002AAC FUN_140002aac (size=182) ----

void FUN_140002aac(void)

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
  uVar5 = FUN_14000330c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140003308();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400034ac();
    atexit(FUN_1400034e8);
    uVar7 = FUN_140003300();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_14000331c();
      bVar2 = FUN_140003370();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(&LAB_1400032fc);
      }
      FUN_14000333c();
      FUN_140003340();
      uVar5 = FUN_140003318();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140003338();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400033e4();
      uVar5 = thunk_FUN_14000344c();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140003398(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002B64 FUN_140002b64 (size=16) ----

undefined8 FUN_140002b64(void)

{
  FUN_140003354();
  return 0;
}

// ---- 0x140002B74 FUN_140002b74 (size=25) ----

void FUN_140002b74(void)

{
  ulonglong uVar1;
  
  FUN_14000343c();
  uVar1 = FUN_140003314();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140002B90 FUN_140002b90 (size=18) ----

void FUN_140002b90(void)

{
  FUN_14000324c();
  FUN_140002ba4();
  return;
}

// ---- 0x140002BA4 FUN_140002ba4 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140002ba4(void)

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
  uVar5 = FUN_140002fb8(1);
  if ((char)uVar5 == '\0') {
    FUN_140003398(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400060b0 != 1) {
      if (DAT_1400060b0 == 0) {
        DAT_1400060b0 = 1;
        iVar4 = _initterm_e(&DAT_140004210,&DAT_140004228);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400041f8,&DAT_140004208);
        DAT_1400060b0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_14000337c();
      if ((*plVar6 != 0) && (uVar7 = FUN_140003080((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140003384();
      if ((*plVar6 != 0) && (uVar7 = FUN_140003080((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar9 = (ulonglong)*puVar8;
      uVar7 = FUN_140002460(*puVar8,lVar1);
      iVar4 = (int)uVar7;
      bVar3 = FUN_1400033e8();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar9 >> 8),1),'\0');
        return uVar7 & 0xffffffff;
      }
      goto LAB_140002d10;
    }
  }
  FUN_140003398(7);
LAB_140002d10:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002D3C FUN_140002d3c (size=54) ----

void FUN_140002d3c(void)

{
  longlong lVar1;
  longlong *plVar2;
  int *piVar3;
  
  _get_initial_narrow_environment();
  plVar2 = (longlong *)__p___argv();
  lVar1 = *plVar2;
  piVar3 = (int *)__p___argc();
  FUN_140002460(*piVar3,lVar1);
  return;
}

// ---- 0x140002D80 FUN_140002d80 (size=26) ----

void FUN_140002d80(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140003308();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140002D9C FUN_140002d9c (size=20) ----

void FUN_140002d9c(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_14000330c();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140002DB0 entry (size=18) ----

void entry(void)

{
  FUN_14000324c();
  FUN_140002ba4();
  return;
}

// ---- 0x140002E4C __scrt_acquire_startup_lock (size=57) ----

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
LAB_140002e7a:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400060b8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400060b8;
        pvVar1 = DAT_1400060b8;
      }
      DAT_1400060b8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140002e7a;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002E88 __scrt_dllmain_after_initialize_c (size=52) ----

/* Library Function - Single Match
    __scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined8 __scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  ulonglong uVar3;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) == 0) {
    uVar3 = FUN_140003300();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = FUN_140002810();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

// ---- 0x140002EBC __scrt_dllmain_before_initialize_c (size=21) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Release */

bool __scrt_dllmain_before_initialize_c(void)

{
  undefined8 uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (char)uVar1 != '\0';
}

// ---- 0x140002ED4 FUN_140002ed4 (size=40) ----

undefined1 FUN_140002ed4(void)

{
  char cVar1;
  
  cVar1 = FUN_1400038c4();
  if (cVar1 != '\0') {
    cVar1 = FUN_1400038c4();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_1400038c8();
  }
  return 0;
}

// ---- 0x140002EFC FUN_140002efc (size=21) ----

undefined1 FUN_140002efc(void)

{
  FUN_1400038c8();
  FUN_1400038c8();
  return 1;
}

// ---- 0x140002F14 __scrt_dllmain_exception_filter (size=96) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* Library Function - Single Match
    __scrt_dllmain_exception_filter
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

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

// ---- 0x140002F74 __scrt_dllmain_uninitialize_c (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_uninitialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __scrt_dllmain_uninitialize_c(void)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = __scrt_is_ucrt_dll_in_use();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    _execute_onexit_table(&DAT_1400060c8);
    return;
  }
  uVar2 = FUN_1400038d4();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}

// ---- 0x140002FA4 FUN_140002fa4 (size=20) ----

void FUN_140002fa4(void)

{
  FUN_1400038d0();
  FUN_1400038d0();
  return;
}

// ---- 0x140002FB8 FUN_140002fb8 (size=58) ----

longlong FUN_140002fb8(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400060c0 = 1;
  }
  FUN_140002810();
  cVar1 = FUN_1400038c0();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_1400038c0();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_1400038cc();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140002FF4 __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400060c1 == '\0') {
    if (1 < param_1) {
      FUN_140003398(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400060c8 = 0xffffffffffffffff;
      uRam00000001400060d0 = 0xffffffffffffffff;
      _DAT_1400060d8 = 0xffffffffffffffff;
      _DAT_1400060e0 = 0xffffffffffffffff;
      uRam00000001400060e8 = 0xffffffffffffffff;
      _DAT_1400060f0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400060c8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400060e0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400060c1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140003080 FUN_140003080 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x00014000310d) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140003080(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400030f6;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400030f6:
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

// ---- 0x140003118 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400060b8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x14000313C __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400060c0 == '\0') || (param_2 == '\0')) {
    FUN_1400038cc();
    FUN_1400038cc();
  }
  return 1;
}

// ---- 0x140003168 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400060c8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400060c8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x1400031C4 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400031DC FUN_1400031dc (size=110) ----

ulonglong FUN_1400031dc(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  _FILETIME local_res10;
  LARGE_INTEGER local_res18 [2];
  
  local_res10.dwLowDateTime = 0;
  local_res10.dwHighDateTime = 0;
  GetSystemTimeAsFileTime(&local_res10);
  local_res8 = local_res10;
  DVar1 = GetCurrentThreadId();
  local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
  DVar1 = GetCurrentProcessId();
  local_res8 = (_FILETIME)((ulonglong)local_res8 ^ (ulonglong)DVar1);
  QueryPerformanceCounter(local_res18);
  return ((ulonglong)(uint)local_res18[0]._0_4_ << 0x20 ^
          CONCAT44(local_res18[0].s.HighPart,local_res18[0].s.LowPart) ^ (ulonglong)local_res8 ^
         (ulonglong)&local_res8) & 0xffffffffffff;
}

// ---- 0x14000324C FUN_14000324c (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14000324c(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140006040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140006040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140006040 == 0x2b992ddfa232) {
      DAT_140006040 = 0x2b992ddfa233;
    }
  }
  _DAT_140006080 = ~DAT_140006040;
  return;
}

// ---- 0x140003300 FUN_140003300 (size=6) ----

undefined8 FUN_140003300(void)

{
  return 1;
}

// ---- 0x140003308 FUN_140003308 (size=3) ----

undefined8 FUN_140003308(void)

{
  return 0;
}

// ---- 0x14000330C FUN_14000330c (size=6) ----

undefined8 FUN_14000330c(void)

{
  return 0x4000;
}

// ---- 0x140003314 FUN_140003314 (size=3) ----

undefined8 FUN_140003314(void)

{
  return 0;
}

// ---- 0x140003318 FUN_140003318 (size=3) ----

undefined8 FUN_140003318(void)

{
  return 0;
}

// ---- 0x14000331C FUN_14000331c (size=14) ----

void FUN_14000331c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140003323. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_140006100);
  return;
}

// ---- 0x140003338 FUN_140003338 (size=3) ----

undefined1 FUN_140003338(void)

{
  return 1;
}

// ---- 0x14000333C FUN_14000333c (size=3) ----

void FUN_14000333c(void)

{
  return;
}

// ---- 0x140003340 FUN_140003340 (size=3) ----

void FUN_140003340(void)

{
  return;
}

// ---- 0x140003344 FUN_140003344 (size=8) ----

undefined * FUN_140003344(void)

{
  return &DAT_140006110;
}

// ---- 0x14000334C FUN_14000334c (size=8) ----

undefined * FUN_14000334c(void)

{
  return &DAT_140006118;
}

// ---- 0x140003354 FUN_140003354 (size=27) ----

void FUN_140003354(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140003344();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_14000334c();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140003370 FUN_140003370 (size=12) ----

bool FUN_140003370(void)

{
  return DAT_140006024 == 0;
}

// ---- 0x14000337C FUN_14000337c (size=8) ----

undefined * FUN_14000337c(void)

{
  return &DAT_140006138;
}

// ---- 0x140003384 FUN_140003384 (size=8) ----

undefined * FUN_140003384(void)

{
  return &DAT_140006130;
}

// ---- 0x140003398 FUN_140003398 (size=5) ----

void FUN_140003398(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400033A0 __scrt_get_show_window_mode (size=58) ----

/* Library Function - Single Match
    __scrt_get_show_window_mode
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

WORD __scrt_get_show_window_mode(void)

{
  WORD WVar1;
  _STARTUPINFOW local_78;
  
  memset(&local_78,0,0x68);
  GetStartupInfoW(&local_78);
  WVar1 = 10;
  if (((byte)local_78.dwFlags & 1) != 0) {
    WVar1 = local_78.wShowWindow;
  }
  return WVar1;
}

// ---- 0x1400033E4 FUN_1400033e4 (size=3) ----

undefined8 FUN_1400033e4(void)

{
  return 0;
}

// ---- 0x1400033E8 FUN_1400033e8 (size=82) ----

bool FUN_1400033e8(void)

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

// ---- 0x14000343C FUN_14000343c (size=14) ----

void FUN_14000343c(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140003443. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140003450);
  return;
}

// ---- 0x14000344C FUN_14000344c (size=3) ----

undefined8 FUN_14000344c(void)

{
  return 0;
}

// ---- 0x140003450 FUN_140003450 (size=90) ----

undefined8 FUN_140003450(undefined8 *param_1)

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

// ---- 0x1400034AC FUN_1400034ac (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400034ac(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400049c0; puVar1 < &DAT_1400049c0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400034E8 FUN_1400034e8 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400034e8(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400049d0; puVar1 < &DAT_1400049d0; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140003524 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140003574 FUN_140003574 (size=51) ----

/* WARNING: Removing unreachable block (ram,0x0001400035a0) */

void FUN_140003574(undefined *param_1)

{
  return;
}

// ---- 0x1400035A8 FUN_1400035a8 (size=23) ----

/* WARNING: Removing unreachable block (ram,0x0001400035b8) */

void FUN_1400035a8(void)

{
  return;
}

// ---- 0x1400035C0 FUN_1400035c0 (size=55) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400035c0(undefined *param_1)

{
  if ((param_1 == &DAT_140004580) && (DAT_140006128 != 0)) {
    (*(code *)DAT_140006128)();
  }
  return;
}

// ---- 0x1400035F8 FUN_1400035f8 (size=27) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400035f8(void)

{
  if (DAT_140006128 != 0) {
    (*(code *)DAT_140006128)();
  }
  return;
}

// ---- 0x1400036B4 FUN_1400036b4 (size=76) ----

/* WARNING: Removing unreachable block (ram,0x0001400036f9) */

void FUN_1400036b4(undefined *param_1,longlong param_2,undefined *param_3)

{
  return;
}

// ---- 0x140003700 FUN_140003700 (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140003700(undefined *param_1,longlong param_2,undefined *param_3)

{
  if (((param_3 < param_1 + (-0x140004580 - param_2)) && (param_1 == &DAT_140004580)) &&
     (DAT_140006128 != 0)) {
    (*(code *)DAT_140006128)();
  }
  return;
}

// ---- 0x140003788 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140006090 != 0;
}

// ---- 0x1400038C0 FUN_1400038c0 (size=3) ----

undefined1 FUN_1400038c0(void)

{
  return 1;
}

// ---- 0x1400038C4 FUN_1400038c4 (size=3) ----

undefined1 FUN_1400038c4(void)

{
  return 1;
}

// ---- 0x1400038C8 FUN_1400038c8 (size=3) ----

undefined1 FUN_1400038c8(void)

{
  return 1;
}

// ---- 0x1400038CC FUN_1400038cc (size=3) ----

undefined1 FUN_1400038cc(void)

{
  return 1;
}

// ---- 0x1400038D0 FUN_1400038d0 (size=3) ----

undefined1 FUN_1400038d0(void)

{
  return 1;
}

// ---- 0x1400038D4 FUN_1400038d4 (size=3) ----

undefined8 FUN_1400038d4(void)

{
  return 0;
}

// ---- 0x1400038F0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x0001400038f0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003916 FUN_140003916 (size=29) ----

void FUN_140003916(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140003934 FUN_140003934 (size=23) ----

bool FUN_140003934(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
