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

- Program: `p07_gc`
- Variant: `B0`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p07_gc / B0

## File
- binary: `p07_gc.exe`
- sha256: `191c1524ada57c40d74ae9b5927dc44d305a5cb4214c0f345831f573bd9a6140`
- size: 20480 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2550 (VA 0x140002550)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x2EED | 0x3000 | 5.543 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140004000 | 0x11C0 | 0x1200 | 3.979 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140006000 | 0xEAE0 | 0x400 | 2.289 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140015000 | 0x3A8 | 0x400 | 3.819 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140016000 | 0x2C | 0x200 | 0.652 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140D.dll** (6): `memset`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memcpy`
- **ucrtbased.dll** (36): `fread`, `puts`, `__stdio_common_vfprintf`, `free`, `malloc`, `realloc`, `strtoll`, `strcmp`, `strlen`, `_seh_filter_exe`, `__acrt_iob_func`, `__setusermatherr`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_set_fmode`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_configthreadlocale`, `_set_new_mode`, `__p__commode`, `_seh_filter_dll`, `_initialize_onexit_table`, `_register_onexit_function`, `_execute_onexit_table`, `_crt_atexit`, `_crt_at_quick_exit`, `terminate`, `_set_app_type`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x1400061C0)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

137 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140004010 | .rdata | ascii | ` N` |
| 0x140004018 | .rdata | ascii | `6N` |
| 0x140004020 | .rdata | ascii | `PN` |
| 0x140004028 | .rdata | ascii | `fN` |
| 0x140004080 | .rdata | ascii | `RO` |
| 0x140004088 | .rdata | ascii | `ZO` |
| 0x140004090 | .rdata | ascii | `bO` |
| 0x140004098 | .rdata | ascii | `\|O` |
| 0x1400040D0 | .rdata | ascii | `@O` |
| 0x1400040F0 | .rdata | ascii | `(P` |
| 0x1400040F8 | .rdata | ascii | `JP` |
| 0x140004100 | .rdata | ascii | `VP` |
| 0x140004108 | .rdata | ascii | `dP` |
| 0x140004110 | .rdata | ascii | `lP` |
| 0x140004118 | .rdata | ascii | `tP` |
| 0x140004168 | .rdata | ascii | `(Q` |
| 0x140004170 | .rdata | ascii | `DQ` |
| 0x140004178 | .rdata | ascii | `\`Q` |
| 0x140004180 | .rdata | ascii | `xQ` |
| 0x1400041B8 | .rdata | ascii | `P>` |
| 0x1400041C0 | .rdata | ascii | `p>` |
| 0x1400041C8 | .rdata | ascii | `p>` |
| 0x1400041D8 | .rdata | ascii | `3>` |
| 0x1400045B4 | .rdata | ascii | `59` |
| 0x1400045D8 | .rdata | ascii | `p<` |
| 0x1400049EC | .rdata | ascii | `:$` |
| 0x1400049F4 | .rdata | ascii | `:$` |
| 0x140004A38 | .rdata | ascii | `/*` |
| 0x140004BF4 | .rdata | ascii | `HL` |
| 0x140004C14 | .rdata | ascii | `.O` |
| 0x140004C18 | .rdata | ascii | `H@` |
| 0x140004C58 | .rdata | ascii | ` N` |
| 0x140004C60 | .rdata | ascii | `6N` |
| 0x140004C68 | .rdata | ascii | `PN` |
| 0x140004C70 | .rdata | ascii | `fN` |
| 0x140004CC8 | .rdata | ascii | `RO` |
| 0x140004CD0 | .rdata | ascii | `ZO` |
| 0x140004CD8 | .rdata | ascii | `bO` |
| 0x140004CE0 | .rdata | ascii | `\|O` |
| 0x140004D18 | .rdata | ascii | `@O` |
| 0x140004D38 | .rdata | ascii | `(P` |
| 0x140004D40 | .rdata | ascii | `JP` |
| 0x140004D48 | .rdata | ascii | `VP` |
| 0x140004D50 | .rdata | ascii | `dP` |
| 0x140004D58 | .rdata | ascii | `lP` |
| 0x140004D60 | .rdata | ascii | `tP` |
| 0x140004DB0 | .rdata | ascii | `(Q` |
| 0x140004DB8 | .rdata | ascii | `DQ` |
| 0x140004DC0 | .rdata | ascii | `\`Q` |
| 0x140004DC8 | .rdata | ascii | `xQ` |
| 0x140004DF2 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140004E0C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004E22 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004E38 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004E52 | .rdata | ascii | `InitializeSListHead` |
| 0x140004E68 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004E86 | .rdata | ascii | `GetStartupInfoW` |
| 0x140004E98 | .rdata | ascii | `GetModuleHandleW` |
| 0x140004EAA | .rdata | ascii | `KERNEL32.dll` |
| 0x140004EBA | .rdata | ascii | `memset` |
| 0x140004EC4 | .rdata | ascii | `__C_specific_handler` |
| 0x140004EDC | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x140004EFC | .rdata | ascii | `__current_exception` |
| 0x140004F12 | .rdata | ascii | `__current_exception_context` |
| 0x140004F2E | .rdata | ascii | `VCRUNTIME140D.dll` |
| 0x140004F3E | .rdata | utf16 | `l5` |
| 0x140004F42 | .rdata | ascii | `__acrt_iob_func` |
| 0x140004F54 | .rdata | ascii | `fread` |
| 0x140004F5C | .rdata | ascii | `puts` |
| 0x140004F64 | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140004F7E | .rdata | ascii | `free` |
| 0x140004F86 | .rdata | ascii | `malloc` |
| 0x140004F90 | .rdata | ascii | `realloc` |
| 0x140004F9A | .rdata | ascii | `strtoll` |
| 0x140004FA4 | .rdata | ascii | `strcmp` |
| 0x140004FAE | .rdata | ascii | `strlen` |
| 0x140004FB8 | .rdata | ascii | `_seh_filter_exe` |
| 0x140004FCA | .rdata | ascii | `_set_app_type` |
| 0x140004FD6 | .rdata | utf16 | `e[` |
| 0x140004FDA | .rdata | ascii | `__setusermatherr` |
| 0x140004FEE | .rdata | ascii | `_configure_narrow_argv` |
| 0x140005008 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x14000502A | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x14000504C | .rdata | ascii | `_initterm` |
| 0x140005058 | .rdata | ascii | `_initterm_e` |
| 0x140005066 | .rdata | ascii | `exit` |
| 0x14000506E | .rdata | ascii | `_exit` |
| 0x140005076 | .rdata | ascii | `_set_fmode` |
| 0x140005084 | .rdata | ascii | `__p___argc` |
| 0x140005092 | .rdata | ascii | `__p___argv` |
| 0x1400050A0 | .rdata | ascii | `_cexit` |
| 0x1400050AA | .rdata | ascii | `_c_exit` |
| 0x1400050B4 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x1400050E2 | .rdata | ascii | `_configthreadlocale` |
| 0x1400050F8 | .rdata | ascii | `_set_new_mode` |
| 0x140005104 | .rdata | utf16 | `eM` |
| 0x140005108 | .rdata | ascii | `__p__commode` |
| 0x140005118 | .rdata | ascii | `_seh_filter_dll` |
| 0x14000512A | .rdata | ascii | `_initialize_onexit_table` |
| 0x140005146 | .rdata | ascii | `_register_onexit_function` |
| 0x140005162 | .rdata | ascii | `_execute_onexit_table` |
| 0x14000517A | .rdata | ascii | `_crt_atexit` |
| 0x140005188 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x14000519E | .rdata | ascii | `terminate` |
| 0x1400051A8 | .rdata | ascii | `ucrtbased.dll` |
| 0x1400051B4 | .rdata | utf16 | `l<` |
| 0x1400051B8 | .rdata | ascii | `memcpy` |
| 0x140006000 | .data | ascii | `ERR mem` |
| 0x140006008 | .data | ascii | `new` |
| 0x14000600C | .data | ascii | `set` |
| 0x140006010 | .data | ascii | `ERR cmd` |
| 0x140006018 | .data | ascii | `ERR cmd` |
| 0x140006020 | .data | ascii | `ERR oom` |
| 0x140006028 | .data | ascii | `new %lld id=%llu` |
| 0x140006040 | .data | ascii | `ERR cmd` |
| 0x140006048 | .data | ascii | `ERR slot` |
| 0x140006054 | .data | ascii | `get` |
| 0x140006058 | .data | ascii | `ERR cmd` |
| 0x140006060 | .data | ascii | `ERR slot` |
| 0x140006070 | .data | ascii | `get %lld %u` |
| 0x140006080 | .data | ascii | `link` |
| 0x140006088 | .data | ascii | `ERR cmd` |
| 0x140006090 | .data | ascii | `ERR slot` |
| 0x1400060A0 | .data | ascii | `ERR child` |
| 0x1400060B0 | .data | ascii | `ERR target` |
| 0x1400060BC | .data | ascii | `drop` |
| 0x1400060C8 | .data | ascii | `ERR cmd` |
| 0x1400060D0 | .data | ascii | `ERR slot` |
| 0x1400060E0 | .data | ascii | `drop %lld` |
| 0x1400060F0 | .data | ascii | `collect` |
| 0x1400060F8 | .data | ascii | `ERR cmd` |
| 0x140006100 | .data | ascii | `collect marked=%u freed=%u live=%u bytes=%llu` |
| 0x140006130 | .data | ascii | `stat` |
| 0x140006138 | .data | ascii | `ERR cmd` |
| 0x140006140 | .data | ascii | `stat live=%u bytes=%llu barriers=%llu` |
| 0x140006168 | .data | ascii | `ERR cmd` |
| 0x140006201 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140004000  f04d0000 00000000 0a4e0000 00000000
140004010  204e0000 00000000 364e0000 00000000
140004020  504e0000 00000000 664e0000 00000000
140004030  844e0000 00000000 964e0000 00000000
140004040  00000000 00000000 b84e0000 00000000
140004050  c24e0000 00000000 da4e0000 00000000
140004060  fa4e0000 00000000 104f0000 00000000
140004070  b6510000 00000000 00000000 00000000
140004080  524f0000 00000000 5a4f0000 00000000
140004090  624f0000 00000000 7c4f0000 00000000
1400040A0  844f0000 00000000 8e4f0000 00000000
1400040B0  984f0000 00000000 a24f0000 00000000
1400040C0  ac4f0000 00000000 b64f0000 00000000
1400040D0  404f0000 00000000 d84f0000 00000000
1400040E0  ec4f0000 00000000 06500000 00000000
1400040F0  28500000 00000000 4a500000 00000000
140004100  56500000 00000000 64500000 00000000
140004110  6c500000 00000000 74500000 00000000
140004120  82500000 00000000 90500000 00000000
140004130  9e500000 00000000 a8500000 00000000
140004140  b2500000 00000000 e0500000 00000000
140004150  f6500000 00000000 06510000 00000000
140004160  16510000 00000000 28510000 00000000
140004170  44510000 00000000 60510000 00000000
140004180  78510000 00000000 86510000 00000000
140004190  9c510000 00000000 c84f0000 00000000
1400041A0  00000000 00000000 a0310040 01000000
1400041B0  a0310040 01000000 503e0040 01000000
1400041C0  703e0040 01000000 703e0040 01000000
1400041D0  00000000 00000000 333e0040 01000000
1400041E0  00000000 00000000 90220040 01000000
1400041F0  00000000 00000000 00000000 00000000
140004200  c0210040 01000000 80220040 01000000
140004210  00000000 00000000 00000000 00000000
140004220  00000000 00000000 00000000 00000000
140004230  00000000 00000000 00000000 00000000
140004240  20000000 00000000 40000000 00000000
140004250  80000000 00000000 00000000 00000000
140004260  40010000 00000000 00000000 00000000
140004270  00000000 00000000 00000000 00000000
140004280  00000000 00000000 00000000 00000000
140004290  00000000 00000000 00000000 00000000
1400042A0  00000000 00000000 00000000 00000000
1400042B0  00000000 00000000 c0610040 01000000
1400042C0  00000000 00000000 00000000 00000000
1400042D0  a8410040 01000000 b8410040 01000000
1400042E0  00000000 00000000 00000000 00000000
1400042F0  00010000 00000000 00000000 00000000
140004300  00000000 00000000 00000000 00000000
140004310  00000000 00000000 00000000 00000000
140004320  00000000 00000000 00000000 00000000
140004330  00000000 00000000 00000000 00000000
140004340  00000000 00000000 00000000 00000000
140004350  00000000 00000000 00000000 00000000
140004360  80450040 01000000 00000000 00000000
140004370  00000000 00000000 b0410040 01000000
140004380  c0410040 01000000 c8410040 01000000
140004390  d0410040 01000000 d8410040 01000000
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
140004500  00000000 00000000 00000000 00000000
140004510  00000000 00000000 00000000 00000000
140004520  00000000 00000000 00000000 00000000
140004530  00000000 00000000 00000000 00000000
140004540  00000000 00000000 00000000 00000000
140004550  00000000 00000000 00000000 00000000
140004560  00000000 00000000 00000000 00000000
140004570  00000000 00000000 00000000 00000000
140004580  18000000 03800380 98450000 30000000
140004590  c8450000 28000000 d0260000 17270000
1400045A0  c72a0000 be310000 c5330000 f0350000
1400045B0  1f390000 35390000 a7390000 123a0000
1400045C0  923a0000 ba3a0000 00100000 60110000
1400045D0  c0210000 801a0000 703c0000 46000000
1400045E0  e03d0000 53000000 803e0000 6d000000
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
1400048C0  00000000 00000000 00000000 00000000
1400048D0  00000000 00000000 00000000 00000000
1400048E0  00000000 00000000 00000000 00000000
1400048F0  00000000 00000000 00000000 00000000
140004900  00000000 00000000 00000000 00000000
140004910  00000000 00000000 00000000 00000000
140004920  00000000 00000000 00000000 00000000
140004930  00000000 00000000 00000000 00000000
140004940  01040100 04420000 01110100 11820000
140004950  01110100 11220000 01170200 17010902
140004960  01180100 18620000 01180100 18620000
140004970  01090100 09a20000 010e0100 0e620000
140004980  01070200 07012900 01040100 04120000
140004990  01040100 04420000 01040100 04420000
1400049A0  01040100 04420000 01040100 04420000
1400049B0  01040100 04620000 01040100 04820000
1400049C0  01040100 04420000 01040100 04420000
1400049D0  01040100 04420000 09040100 04c20000
1400049E0  ec3c0000 01000000 f5220000 3a240000
1400049F0  803e0000 3a240000 01060200 06320250
140004A00  01040100 04420000 01090100 09420000
140004A10  01090100 09620000 01090100 09820000
140004A20  01090100 09620000 09090100 09a20000
140004A30  ec3c0000 01000000 2f2a0000 922a0000
140004A40  b03e0000 922a0000 01060200 06320250
140004A50  01040100 04820000 01080100 08420000
140004A60  01080100 08420000 010c0100 0c420000
140004A70  010a0300 0ac20670 05600000 01170100
140004A80  17620000 01040100 04420000 01040100
140004A90  04420000 01040100 04420000 01040100
140004AA0  04420000 01040100 04420000 01040100
140004AB0  04420000 01090100 09420000 010e0100
140004AC0  0e620000 01040100 04620000 01060200
140004AD0  06720270 01040100 04420000 01040100
140004AE0  04420000 01040100 04620000 01040100
140004AF0  04220000 01090300 09011400 02700000
140004B00  01040100 04620000 01040100 04420000
140004B10  01040100 04420000 01090100 09620000
140004B20  010a0400 0a340600 0a320670 010a0400
140004B30  0a340600 0a320670 01090100 09220000
140004B40  01090100 09420000 01090100 09220000
140004B50  01040100 04620000 01090100 09420000
140004B60  01090100 09620000 01090100 09620000
140004B70  01090100 09420000 01090100 09420000
140004B80  01090100 09420000 01090100 09420000
140004B90  01130100 13420000 01130100 13420000
140004BA0  01130100 13420000 01130100 13420000
140004BB0  01130100 13420000 19150200 06b20230
140004BC0  003b0000 50000000 01040100 04220000
140004BD0  01000000 00000000 01000000 01130100
140004BE0  13a20000 01180100 18420000 00000000
140004BF0  01000000 484c0000 00000000 00000000
140004C00  aa4e0000 00400000 904c0000 00000000
140004C10  00000000 2e4f0000 48400000 c84c0000
140004C20  00000000 00000000 a8510000 80400000
140004C30  00000000 00000000 00000000 00000000
140004C40  00000000 00000000 f04d0000 00000000
140004C50  0a4e0000 00000000 204e0000 00000000
140004C60  364e0000 00000000 504e0000 00000000
140004C70  664e0000 00000000 844e0000 00000000
140004C80  964e0000 00000000 00000000 00000000
140004C90  b84e0000 00000000 c24e0000 00000000
140004CA0  da4e0000 00000000 fa4e0000 00000000
140004CB0  104f0000 00000000 b6510000 00000000
140004CC0  00000000 00000000 524f0000 00000000
140004CD0  5a4f0000 00000000 624f0000 00000000
140004CE0  7c4f0000 00000000 844f0000 00000000
140004CF0  8e4f0000 00000000 984f0000 00000000
140004D00  a24f0000 00000000 ac4f0000 00000000
140004D10  b64f0000 00000000 404f0000 00000000
140004D20  d84f0000 00000000 ec4f0000 00000000
140004D30  06500000 00000000 28500000 00000000
140004D40  4a500000 00000000 56500000 00000000
140004D50  64500000 00000000 6c500000 00000000
140004D60  74500000 00000000 82500000 00000000
140004D70  90500000 00000000 9e500000 00000000
140004D80  a8500000 00000000 b2500000 00000000
140004D90  e0500000 00000000 f6500000 00000000
140004DA0  06510000 00000000 16510000 00000000
140004DB0  28510000 00000000 44510000 00000000
140004DC0  60510000 00000000 78510000 00000000
140004DD0  86510000 00000000 9c510000 00000000
140004DE0  c84f0000 00000000 00000000 00000000
140004DF0  80045175 65727950 6572666f 726d616e
140004E00  6365436f 756e7465 72004102 47657443
140004E10  75727265 6e745072 6f636573 73496400
140004E20  45024765 74437572 72656e74 54687265
140004E30  61644964 00001903 47657453 79737465
140004E40  6d54696d 65417346 696c6554 696d6500
140004E50  9903496e 69746961 6c697a65 534c6973
140004E60  74486561 6400b705 53657455 6e68616e
140004E70  646c6564 45786365 7074696f 6e46696c
140004E80  74657200 00034765 74537461 72747570
140004E90  496e666f 5700a402 4765744d 6f64756c
140004EA0  6548616e 646c6557 00004b45 524e454c
140004EB0  33322e64 6c6c0000 3e006d65 6d736574
140004EC0  00000800 5f5f435f 73706563 69666963
140004ED0  5f68616e 646c6572 00002500 5f5f7374
140004EE0  645f7479 70655f69 6e666f5f 64657374
140004EF0  726f795f 6c697374 00001b00 5f5f6375
140004F00  7272656e 745f6578 63657074 696f6e00
140004F10  1c005f5f 63757272 656e745f 65786365
140004F20  7074696f 6e5f636f 6e746578 74005643
140004F30  52554e54 494d4531 3430442e 646c6c00
140004F40  35005f5f 61637274 5f696f62 5f66756e
140004F50  63008204 66726561 6400fc04 70757473
140004F60  00005c00 5f5f7374 64696f5f 636f6d6d
140004F70  6f6e5f76 66707269 6e746600 84046672
140004F80  65650000 d8046d61 6c6c6f63 00000505
140004F90  7265616c 6c6f6300 41057374 72746f6c
140004FA0  6c002905 73747263 6d700000 31057374
140004FB0  726c656e 0000c302 5f736568 5f66696c
140004FC0  7465725f 65786500 c6025f73 65745f61
140004FD0  70705f74 79706500 5b005f5f 73657475
140004FE0  7365726d 61746865 72720000 b6005f63
140004FF0  6f6e6669 67757265 5f6e6172 726f775f
140005000  61726776 00007101 5f696e69 7469616c
140005010  697a655f 6e617272 6f775f65 6e766972
140005020  6f6e6d65 6e740000 3d015f67 65745f69
140005030  6e697469 616c5f6e 6172726f 775f656e
140005040  7669726f 6e6d656e 74007401 5f696e69
140005050  74746572 6d007501 5f696e69 74746572
140005060  6d5f6500 50046578 69740000 ea005f65
140005070  78697400 cb025f73 65745f66 6d6f6465
140005080  00004900 5f5f705f 5f5f6172 67630000
140005090  4a005f5f 705f5f5f 61726776 0000a400
1400050A0  5f636578 69740000 9f005f63 5f657869
1400050B0  7400b602 5f726567 69737465 725f7468
1400050C0  72656164 5f6c6f63 616c5f65 78655f61
1400050D0  74657869 745f6361 6c6c6261 636b0000
1400050E0  b5005f63 6f6e6669 67746872 6561646c
1400050F0  6f63616c 6500ce02 5f736574 5f6e6577
140005100  5f6d6f64 65004d00 5f5f705f 5f636f6d
140005110  6d6f6465 0000c202 5f736568 5f66696c
140005120  7465725f 646c6c00 72015f69 6e697469
140005130  616c697a 655f6f6e 65786974 5f746162
140005140  6c650000 b5025f72 65676973 7465725f
140005150  6f6e6578 69745f66 756e6374 696f6e00
140005160  e5005f65 78656375 74655f6f 6e657869
140005170  745f7461 626c6500 c2005f63 72745f61
140005180  74657869 7400c100 5f637274 5f61745f
140005190  71756963 6b5f6578 69740000 4b057465
1400051A0  726d696e 61746500 75637274 62617365
1400051B0  642e646c 6c003c00 6d656d63 70790000
~~~

.data
~~~
140006000  45525220 6d656d00 6e657700 73657400
140006010  45525220 636d6400 45525220 636d6400
140006020  45525220 6f6f6d00 6e657720 256c6c64
140006030  2069643d 256c6c75 0a000000 00000000
140006040  45525220 636d6400 45525220 736c6f74
140006050  00000000 67657400 45525220 636d6400
140006060  45525220 736c6f74 00000000 00000000
140006070  67657420 256c6c64 2025750a 00000000
140006080  6c696e6b 00000000 45525220 636d6400
140006090  45525220 736c6f74 00000000 00000000
1400060A0  45525220 6368696c 64000000 00000000
1400060B0  45525220 74617267 65740000 64726f70
1400060C0  00000000 00000000 45525220 636d6400
1400060D0  45525220 736c6f74 00000000 00000000
1400060E0  64726f70 20256c6c 640a0000 00000000
1400060F0  636f6c6c 65637400 45525220 636d6400
140006100  636f6c6c 65637420 6d61726b 65643d25
140006110  75206672 6565643d 2575206c 6976653d
140006120  25752062 79746573 3d256c6c 750a0000
140006130  73746174 00000000 45525220 636d6400
140006140  73746174 206c6976 653d2575 20627974
140006150  65733d25 6c6c7520 62617272 69657273
140006160  3d256c6c 750a0000 45525220 636d6400
140006170  ffffffff 01000000 01000000 02000000
140006180  00000800 00000000 00000002 00000000
140006190  ffffffff ffffffff 00000000 00000000
1400061A0  00000000 00000000 00000000 00000000
1400061B0  00000000 00000000 00000000 00000000
1400061C0  32a2df2d 992b0000 00000000 00000000
1400061D0  00000000 00000000 00000000 00000000
1400061E0  00000000 00000000 00000000 00000000
1400061F0  00000000 00000000 00000000 00000000
140006200  cd5d20d2 66d4ffff 00000000 00000000
140006210  01000000 00000000 00000000 00000000
140006220  00000000 00000000 00000000 00000000
140006230  00000000 00000000 00000000 00000000
140006240  00000000 00000000 00000000 00000000
140006250  00000000 00000000 00000000 00000000
140006260  00000000 00000000 00000000 00000000
140006270  00000000 00000000 00000000 00000000
140006280  00000000 00000000 00000000 00000000
140006290  00000000 00000000 00000000 00000000
1400062A0  00000000 00000000 00000000 00000000
1400062B0  00000000 00000000 00000000 00000000
1400062C0  00000000 00000000 00000000 00000000
1400062D0  00000000 00000000 00000000 00000000
1400062E0  00000000 00000000 00000000 00000000
1400062F0  00000000 00000000 00000000 00000000
140006300  00000000 00000000 00000000 00000000
140006310  00000000 00000000 00000000 00000000
140006320  00000000 00000000 00000000 00000000
140006330  00000000 00000000 00000000 00000000
140006340  00000000 00000000 00000000 00000000
140006350  00000000 00000000 00000000 00000000
140006360  00000000 00000000 00000000 00000000
140006370  00000000 00000000 00000000 00000000
140006380  00000000 00000000 00000000 00000000
140006390  00000000 00000000 00000000 00000000
1400063A0  00000000 00000000 00000000 00000000
1400063B0  00000000 00000000 00000000 00000000
1400063C0  00000000 00000000 00000000 00000000
1400063D0  00000000 00000000 00000000 00000000
1400063E0  00000000 00000000 00000000 00000000
1400063F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400042D8 -> 1400041B8 "P>"  00000000 00000000
140004380 -> 1400041C0 "p>"  c8410040 01000000
140004388 -> 1400041C8 "p>"  d0410040 01000000
140004398 -> 1400041D8 "3>"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001B1D  lea rcx,[0000000140006018h]
140001B24  call qword ptr [0000000140004088h]
140001B2A  mov dword ptr [rsp+30h],2
140001B32  jmp 000000014000207F
140001B37  cmp qword ptr [rsp+0000000000000090h],0
140001B40  jge 0000000140001B5C
140001B42  lea rcx,[0000000140006020h]
140001B49  call qword ptr [0000000140004088h]
140001B4F  mov dword ptr [rsp+30h],5
140001B57  jmp 000000014000207F
140001B5C  mov r8,qword ptr [rsp+0000000000000098h]
140001B64  mov rdx,qword ptr [rsp+00000000000000A0h]
140001B6C  lea rcx,[0000000140006028h]
140001B73  call 0000000140002100

140001CC5  jmp 000000014000207F
140001CCA  lea rdx,[rsp+54h]
140001CCF  mov ecx,dword ptr [rsp+00000000000000A8h]
140001CD6  call 0000000140001270
140001CDB  test eax,eax
140001CDD  jne 0000000140001CF9
140001CDF  lea rcx,[0000000140006060h]
140001CE6  call qword ptr [0000000140004088h]
140001CEC  mov dword ptr [rsp+30h],2
140001CF4  jmp 000000014000207F
140001CF9  mov r8d,dword ptr [rsp+54h]
140001CFE  mov rdx,qword ptr [rsp+00000000000000A8h]
140001D06  lea rcx,[0000000140006070h]
140001D0D  call 0000000140002100

140001EA2  call qword ptr [0000000140004088h]
140001EA8  mov dword ptr [rsp+30h],2
140001EB0  jmp 000000014000207F
140001EB5  mov ecx,dword ptr [rsp+00000000000000B0h]
140001EBC  call 00000001400013E0
140001EC1  test eax,eax
140001EC3  jne 0000000140001EDF
140001EC5  lea rcx,[00000001400060D0h]
140001ECC  call qword ptr [0000000140004088h]
140001ED2  mov dword ptr [rsp+30h],2
140001EDA  jmp 000000014000207F
140001EDF  mov rdx,qword ptr [rsp+00000000000000B0h]
140001EE7  lea rcx,[00000001400060E0h]
140001EEE  call 0000000140002100

140001F70  lea rdx,[rsp+5Ch]
140001F75  lea rcx,[rsp+60h]
140001F7A  call 0000000140001430
140001F7F  lea r8,[rsp+0000000000000138h]
140001F87  lea rdx,[rsp+00000000000000B8h]
140001F8F  lea rcx,[rsp+58h]
140001F94  call 0000000140001650
140001F99  mov rax,qword ptr [rsp+00000000000000B8h]
140001FA1  mov qword ptr [rsp+20h],rax
140001FA6  mov r9d,dword ptr [rsp+58h]
140001FAB  mov r8d,dword ptr [rsp+5Ch]
140001FB0  mov edx,dword ptr [rsp+60h]
140001FB4  lea rcx,[0000000140006100h]
140001FBB  call 0000000140002100

14000200D  je 0000000140002026
14000200F  lea rcx,[0000000140006138h]
140002016  call qword ptr [0000000140004088h]
14000201C  mov dword ptr [rsp+30h],2
140002024  jmp 000000014000207F
140002026  lea r8,[rsp+00000000000000C0h]
14000202E  lea rdx,[rsp+00000000000000C8h]
140002036  lea rcx,[rsp+64h]
14000203B  call 0000000140001650
140002040  mov r9,qword ptr [rsp+00000000000000C0h]
140002048  mov r8,qword ptr [rsp+00000000000000C8h]
140002050  mov edx,dword ptr [rsp+64h]
140002054  lea rcx,[0000000140006140h]
14000205B  call 0000000140002100
~~~

---

## CLI contract

# p07_gc — CLI contract

    p07_gc

Read one text command per line from stdin. Arguments are decimal integers.
Write results and errors to stdout.

| command | output |
|---|---|
| `new <slot> <nchild>` | `new <slot> id=<id>` |
| `set <slot> <value>` | (none) |
| `get <slot>` | `get <slot> <value>` |
| `link <slot> <idx> <target>` | (none); `target` is a slot or `-1` to clear |
| `drop <slot>` | `drop <slot>` |
| `collect` | `collect marked=<m> freed=<f> live=<n> bytes=<b>` |
| `stat` | `stat live=<n> bytes=<b> barriers=<k>` |

Exit 0 on success, 2 for `ERR cmd`, `ERR slot`, `ERR child` or `ERR target`,
3 for `ERR mem` and 5 for `ERR oom`.

Example: the line `new 0 2` in an empty script prints `new 0 id=1`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p07_gc
 * variant: B0
 * binary_sha256: 191c1524ada57c40d74ae9b5927dc44d305a5cb4214c0f345831f573bd9a6140
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=92) ----

void FUN_140001000(void)

{
  memset(&DAT_140006220,0,0xe000);
  memset(&DAT_140014220,0,0x800);
  DAT_140014a20 = 0;
  DAT_140014a28 = 0;
  DAT_140014a30 = 0;
  DAT_140014a38 = 0;
  return;
}

// ---- 0x140001070 FUN_140001070 (size=405) ----

undefined8 FUN_140001070(int param_1,int param_2,longlong *param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  longlong *_Dst;
  undefined1 local_res10;
  int local_28;
  undefined1 local_20;
  
  if ((((param_1 < 0) || (0xff < param_1)) || (param_2 < 0)) || (0xc < param_2)) {
    uVar1 = 0;
  }
  else {
    local_28 = 0;
    while ((local_28 < 0x200 && ((&DAT_14000622c)[(longlong)local_28 * 0x70] != '\0'))) {
      local_28 = local_28 + 1;
    }
    if (local_28 == 0x200) {
      uVar1 = 0xffffffff;
    }
    else {
      lVar2 = (longlong)local_28 * 0x70;
      _Dst = (longlong *)(&DAT_140006220 + lVar2);
      memset(_Dst,0,0x70);
      (&DAT_14000622c)[lVar2] = 1;
      local_res10 = (undefined1)param_2;
      (&DAT_14000622e)[lVar2] = local_res10;
      if (param_2 < 3) {
        local_20 = 0;
      }
      else if (param_2 < 7) {
        local_20 = 1;
      }
      else {
        local_20 = 2;
      }
      (&DAT_14000622f)[lVar2] = local_20;
      DAT_140014a38 = DAT_140014a38 + 1;
      *_Dst = DAT_140014a38;
      DAT_140014a20 = DAT_140014a20 + 1;
      DAT_140014a28 =
           DAT_140014a28 +
           *(longlong *)(&DAT_140004240 + (ulonglong)(byte)(&DAT_14000622f)[lVar2] * 8);
      *(longlong **)(&DAT_140014220 + (longlong)param_1 * 8) = _Dst;
      if (param_3 != (longlong *)0x0) {
        *param_3 = *_Dst;
      }
      uVar1 = 1;
    }
  }
  return uVar1;
}

// ---- 0x140001210 FUN_140001210 (size=77) ----

undefined8 FUN_140001210(int param_1,undefined4 param_2)

{
  undefined8 uVar1;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar1 = 0;
  }
  else {
    *(undefined4 *)(*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) + 8) = param_2;
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140001270 FUN_140001270 (size=81) ----

undefined8 FUN_140001270(int param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar1 = 0;
  }
  else {
    *param_2 = *(undefined4 *)(*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) + 8);
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x1400012D0 FUN_1400012d0 (size=260) ----

undefined8 FUN_1400012d0(int param_1,int param_2,int param_3)

{
  longlong lVar1;
  undefined8 uVar2;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar2 = 0;
  }
  else {
    lVar1 = *(longlong *)(&DAT_140014220 + (longlong)param_1 * 8);
    if ((param_2 < 0) || ((int)(uint)*(byte *)(lVar1 + 0xe) <= param_2)) {
      uVar2 = 0xffffffff;
    }
    else if (param_3 == -1) {
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) = 0;
      DAT_140014a30 = DAT_140014a30 + 1;
      uVar2 = 1;
    }
    else if (((param_3 < 0) || (0xff < param_3)) ||
            (*(longlong *)(&DAT_140014220 + (longlong)param_3 * 8) == 0)) {
      uVar2 = 0xfffffffe;
    }
    else {
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) =
           *(undefined8 *)(&DAT_140014220 + (longlong)param_3 * 8);
      DAT_140014a30 = DAT_140014a30 + 1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x1400013E0 FUN_1400013e0 (size=70) ----

undefined8 FUN_1400013e0(int param_1)

{
  undefined8 uVar1;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar1 = 0;
  }
  else {
    *(undefined8 *)(&DAT_140014220 + (longlong)param_1 * 8) = 0;
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140001430 FUN_140001430 (size=528) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001430(int *param_1,int *param_2)

{
  longlong lVar1;
  longlong lVar2;
  uint local_1048;
  int local_1044;
  int local_1040;
  int local_103c;
  int local_1038;
  longlong alStack_1008 [513];
  
  local_1048 = 0;
  local_1040 = 0;
  local_1038 = 0;
  for (local_1044 = 0; local_1044 < 0x100; local_1044 = local_1044 + 1) {
    lVar2 = *(longlong *)(&DAT_140014220 + (longlong)local_1044 * 8);
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
      *(undefined1 *)(lVar2 + 0xd) = 1;
      alStack_1008[local_1048] = lVar2;
      local_1048 = local_1048 + 1;
      local_1040 = local_1040 + 1;
    }
  }
  while (local_1048 != 0) {
    local_1048 = local_1048 - 1;
    lVar2 = alStack_1008[local_1048];
    for (local_103c = 0; local_103c < (int)(uint)*(byte *)(lVar2 + 0xe); local_103c = local_103c + 1
        ) {
      lVar1 = *(longlong *)(lVar2 + 0x10 + (longlong)local_103c * 8);
      if ((lVar1 != 0) && (*(char *)(lVar1 + 0xd) == '\0')) {
        *(undefined1 *)(lVar1 + 0xd) = 1;
        alStack_1008[local_1048] = lVar1;
        local_1048 = local_1048 + 1;
        local_1040 = local_1040 + 1;
      }
    }
  }
  for (local_1044 = 0; local_1044 < 0x200; local_1044 = local_1044 + 1) {
    lVar2 = (longlong)local_1044 * 0x70;
    if ((&DAT_14000622c)[lVar2] != '\0') {
      if ((&DAT_14000622d)[lVar2] == '\0') {
        (&DAT_14000622c)[lVar2] = 0;
        local_1038 = local_1038 + 1;
        DAT_140014a20 = DAT_140014a20 + -1;
        DAT_140014a28 =
             DAT_140014a28 -
             *(longlong *)(&DAT_140004240 + (ulonglong)(byte)(&DAT_14000622f)[lVar2] * 8);
      }
      else {
        (&DAT_14000622d)[lVar2] = 0;
      }
    }
  }
  *param_1 = local_1040;
  *param_2 = local_1038;
  return;
}

// ---- 0x140001650 FUN_140001650 (size=59) ----

void FUN_140001650(undefined4 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  *param_1 = DAT_140014a20;
  *param_2 = DAT_140014a28;
  *param_3 = DAT_140014a30;
  return;
}

// ---- 0x140001690 FUN_140001690 (size=274) ----

void * FUN_140001690(size_t *param_1)

{
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t local_38;
  size_t local_30;
  void *local_28;
  
  local_38 = 0x1000;
  local_30 = 0;
  local_28 = malloc(0x1000);
  if (local_28 == (void *)0x0) {
    local_28 = (void *)0x0;
  }
  else {
    do {
      pvVar1 = local_28;
      if (local_30 == local_38) {
        local_38 = local_38 << 1;
        pvVar1 = realloc(local_28,local_38);
        if (pvVar1 == (void *)0x0) {
          free(local_28);
          return (void *)0x0;
        }
      }
      local_28 = pvVar1;
      _File = (FILE *)__acrt_iob_func(0);
      sVar2 = fread((void *)((longlong)local_28 + local_30),1,local_38 - local_30,_File);
      local_30 = local_30 + sVar2;
    } while (sVar2 != 0);
    *param_1 = local_30;
  }
  return local_28;
}

// ---- 0x1400017B0 FUN_1400017b0 (size=125) ----

undefined8 FUN_1400017b0(char *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  char *local_18 [3];
  
  local_18[0] = (char *)0x0;
  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar1 = 0;
  }
  else {
    uVar1 = strtoll(param_1,local_18,10);
    if ((local_18[0] == param_1) || (*local_18[0] != '\0')) {
      uVar1 = 0;
    }
    else {
      *param_2 = uVar1;
      uVar1 = 1;
    }
  }
  return uVar1;
}

// ---- 0x140001840 FUN_140001840 (size=2134) ----

undefined4 FUN_140001840(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 local_118;
  char *local_110;
  ulonglong local_108;
  ulonglong local_100;
  uint local_f4;
  uint local_f0;
  uint local_ec;
  uint local_e8;
  uint local_e4;
  void *local_e0;
  size_t local_d8;
  char *local_d0;
  size_t local_c8;
  undefined4 local_c0;
  int iStack_bc;
  longlong local_b8;
  ulonglong local_b0;
  int local_a8;
  undefined4 uStack_a4;
  int local_a0;
  undefined4 uStack_9c;
  int local_98;
  undefined4 uStack_94;
  undefined8 local_90;
  ulonglong local_88;
  ulonglong local_80;
  char *apcStack_78 [8];
  int local_38 [2];
  int local_30 [2];
  uint local_28 [2];
  int local_20 [2];
  int local_18 [2];
  undefined8 local_10 [2];
  
  local_d8 = 0;
  local_100 = 0;
  local_e0 = FUN_140001690(&local_d8);
  local_118 = 0;
  if (local_e0 == (void *)0x0) {
    puts(s_ERR_mem_140006000);
    local_118 = 3;
  }
  else {
    FUN_140001000();
LAB_140001895:
    do {
      if (local_d8 <= local_100) goto LAB_14000207f;
      local_108 = 0;
      local_d0 = (char *)((longlong)local_e0 + local_100);
      for (; (local_100 < local_d8 && (*(char *)((longlong)local_e0 + local_100) != '\n'));
          local_100 = local_100 + 1) {
      }
      if (local_100 < local_d8) {
        *(undefined1 *)((longlong)local_e0 + local_100) = 0;
        local_100 = local_100 + 1;
      }
      local_c8 = strlen(local_d0);
      if ((local_c8 != 0) && (local_d0[local_c8 - 1] == '\r')) {
        local_d0[local_c8 - 1] = '\0';
      }
      local_110 = local_d0;
      while ((*local_110 != '\0' && (local_108 < 8))) {
        for (; (*local_110 == ' ' || (*local_110 == '\t')); local_110 = local_110 + 1) {
        }
        if (*local_110 == '\0') break;
        apcStack_78[local_108] = local_110;
        local_108 = local_108 + 1;
        for (; ((*local_110 != '\0' && (*local_110 != ' ')) && (*local_110 != '\t'));
            local_110 = local_110 + 1) {
        }
        if (*local_110 != '\0') {
          *local_110 = '\0';
          local_110 = local_110 + 1;
        }
      }
    } while (local_108 == 0);
    iVar1 = strcmp(apcStack_78[0],&DAT_140006008);
    if (iVar1 == 0) {
      local_b0 = 0;
      if (((local_108 != 3) ||
          (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)&local_a8), (int)uVar2 == 0)) ||
         (uVar2 = FUN_1400017b0(apcStack_78[2],(undefined8 *)local_38), (int)uVar2 == 0)) {
        puts(s_ERR_cmd_140006010);
        local_118 = 2;
        goto LAB_14000207f;
      }
      uVar2 = FUN_140001070(local_a8,local_38[0],(longlong *)&local_b0);
      local_b8 = (longlong)(int)uVar2;
      if (local_b8 == 0) {
        puts(s_ERR_cmd_140006018);
        local_118 = 2;
        goto LAB_14000207f;
      }
      if (local_b8 < 0) {
        puts(s_ERR_oom_140006020);
        local_118 = 5;
        goto LAB_14000207f;
      }
      param_3 = local_b0;
      FUN_140002100(s_new__lld_id__llu_140006028,CONCAT44(uStack_a4,local_a8),local_b0,param_4);
      goto LAB_140001895;
    }
    iVar1 = strcmp(apcStack_78[0],&DAT_14000600c);
    if (iVar1 != 0) {
      iVar1 = strcmp(apcStack_78[0],&DAT_140006054);
      if (iVar1 == 0) {
        local_f4 = 0;
        if ((local_108 != 2) ||
           (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)&local_a0), (int)uVar2 == 0)) {
          puts(s_ERR_cmd_140006058);
          local_118 = 2;
          goto LAB_14000207f;
        }
        uVar2 = FUN_140001270(local_a0,&local_f4);
        if ((int)uVar2 == 0) {
          puts(s_ERR_slot_140006060);
          local_118 = 2;
          goto LAB_14000207f;
        }
        param_3 = (ulonglong)local_f4;
        FUN_140002100(s_get__lld__u_140006070,CONCAT44(uStack_9c,local_a0),param_3,param_4);
      }
      else {
        iVar1 = strcmp(apcStack_78[0],&DAT_140006080);
        if (iVar1 == 0) {
          if ((((local_108 != 4) ||
               (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)local_18), (int)uVar2 == 0)) ||
              (uVar2 = FUN_1400017b0(apcStack_78[2],(undefined8 *)local_20), (int)uVar2 == 0)) ||
             (uVar2 = FUN_1400017b0(apcStack_78[3],(undefined8 *)local_28), (int)uVar2 == 0)) {
            puts(s_ERR_cmd_140006088);
            local_118 = 2;
            goto LAB_14000207f;
          }
          param_3 = (ulonglong)local_28[0];
          uVar2 = FUN_1400012d0(local_18[0],local_20[0],local_28[0]);
          iVar1 = (int)uVar2;
          if (iVar1 == 0) {
            puts(s_ERR_slot_140006090);
            local_118 = 2;
            goto LAB_14000207f;
          }
          if (iVar1 == -1) {
            puts(s_ERR_child_1400060a0);
            local_118 = 2;
            goto LAB_14000207f;
          }
          if (iVar1 == -2) {
            puts(s_ERR_target_1400060b0);
            local_118 = 2;
            goto LAB_14000207f;
          }
        }
        else {
          iVar1 = strcmp(apcStack_78[0],&DAT_1400060bc);
          if (iVar1 == 0) {
            if ((local_108 != 2) ||
               (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)&local_98), (int)uVar2 == 0)) {
              puts(s_ERR_cmd_1400060c8);
              local_118 = 2;
              goto LAB_14000207f;
            }
            uVar2 = FUN_1400013e0(local_98);
            if ((int)uVar2 == 0) {
              puts(s_ERR_slot_1400060d0);
              local_118 = 2;
              goto LAB_14000207f;
            }
            FUN_140002100(s_drop__lld_1400060e0,CONCAT44(uStack_94,local_98),param_3,param_4);
          }
          else {
            iVar1 = strcmp(apcStack_78[0],s_collect_1400060f0);
            if (iVar1 == 0) {
              local_e8 = 0;
              local_ec = 0;
              local_f0 = 0;
              local_90 = 0;
              local_10[0] = 0;
              if (local_108 != 1) {
                puts(s_ERR_cmd_1400060f8);
                local_118 = 2;
                goto LAB_14000207f;
              }
              FUN_140001430((int *)&local_e8,(int *)&local_ec);
              FUN_140001650(&local_f0,&local_90,local_10);
              param_4 = (ulonglong)local_f0;
              param_3 = (ulonglong)local_ec;
              FUN_140002100(s_collect_marked__u_freed__u_live__140006100,(ulonglong)local_e8,param_3
                            ,param_4);
            }
            else {
              iVar1 = strcmp(apcStack_78[0],&DAT_140006130);
              if (iVar1 != 0) {
                puts(s_ERR_cmd_140006168);
                local_118 = 2;
                goto LAB_14000207f;
              }
              local_e4 = 0;
              local_80 = 0;
              local_88 = 0;
              if (local_108 != 1) {
                puts(s_ERR_cmd_140006138);
                local_118 = 2;
                goto LAB_14000207f;
              }
              FUN_140001650(&local_e4,&local_80,&local_88);
              param_3 = local_80;
              param_4 = local_88;
              FUN_140002100(s_stat_live__u_bytes__llu_barriers_140006140,(ulonglong)local_e4,
                            local_80,local_88);
            }
          }
        }
      }
      goto LAB_140001895;
    }
    if (((local_108 != 3) ||
        (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)local_30), (int)uVar2 == 0)) ||
       ((uVar2 = FUN_1400017b0(apcStack_78[2],(undefined8 *)&local_c0), (int)uVar2 == 0 ||
        ((iStack_bc < 0 || (0xffffffff < CONCAT44(iStack_bc,local_c0))))))) {
      puts(s_ERR_cmd_140006040);
      local_118 = 2;
      goto LAB_14000207f;
    }
    uVar2 = FUN_140001210(local_30[0],local_c0);
    if ((int)uVar2 != 0) goto LAB_140001895;
    puts(s_ERR_slot_140006048);
    local_118 = 2;
LAB_14000207f:
    free(local_e0);
  }
  return local_118;
}

// ---- 0x1400020A0 FUN_1400020a0 (size=8) ----

undefined * FUN_1400020a0(void)

{
  return &DAT_140014ac8;
}

// ---- 0x1400020B0 _vfprintf_l (size=68) ----

/* Library Function - Single Match
    _vfprintf_l
   
   Library: Visual Studio 2019 Release */

int __cdecl _vfprintf_l(FILE *_File,char *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1400020a0();
  iVar1 = __stdio_common_vfprintf(*puVar2,_File,_Format,_Locale,_ArgList);
  return iVar1;
}

// ---- 0x140002100 FUN_140002100 (size=88) ----

int FUN_140002100(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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

// ---- 0x140002170 __chkstk (size=78) ----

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

// ---- 0x1400021C0 FUN_1400021c0 (size=188) ----

undefined8 FUN_1400021c0(void)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  ulonglong uVar4;
  undefined7 extraout_var;
  undefined8 uVar5;
  
  FUN_1400024f0();
  FUN_140002530();
  FUN_140002510();
  uVar4 = __scrt_initialize_onexit_tables(1);
  if ((uVar4 & 0xff) == 0) {
    __scrt_fastfail(7);
  }
  FUN_140003100();
  atexit(FUN_140003150);
  iVar3 = __scrt_narrow_argv_policy::configure_argv();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  FUN_140002dc0();
  bVar1 = FUN_140002e90();
  if ((int)CONCAT71(extraout_var,bVar1) != 0) {
    __setusermatherr(FUN_140002d60);
  }
  FUN_140002e10();
  FUN_140002e20();
  uVar5 = FUN_140002db0();
  _configthreadlocale((int)uVar5);
  cVar2 = FUN_140002e00();
  if (cVar2 != '\0') {
    __scrt_narrow_environment_policy::initialize_environment();
  }
  FUN_140002f70();
  iVar3 = FUN_140002f60();
  if (iVar3 != 0) {
    __scrt_fastfail(7);
  }
  return 0;
}

// ---- 0x140002280 FUN_140002280 (size=16) ----

undefined8 FUN_140002280(void)

{
  __scrt_initialize_default_local_stdio_options();
  return 0;
}

// ---- 0x140002290 FUN_140002290 (size=27) ----

void FUN_140002290(void)

{
  ulonglong uVar1;
  
  FUN_140003030();
  uVar1 = FUN_140002da0();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x1400022B0 __scrt_common_main (size=19) ----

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

// ---- 0x1400022D0 __scrt_common_main_seh (size=366) ----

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
  if (DAT_140014a40 == 1) {
    __scrt_fastfail(7);
  }
  else if (DAT_140014a40 == 0) {
    DAT_140014a40 = 1;
    iVar2 = _initterm_e(&DAT_1400041f8,&DAT_140004210);
    if (iVar2 != 0) {
      return 0xff;
    }
    _initterm(&DAT_1400041e0);
    DAT_140014a40 = 2;
  }
  else {
    bVar1 = true;
  }
  plVar6 = (longlong *)0x0;
  __scrt_release_startup_lock((byte)uVar4);
  plVar5 = (longlong *)FUN_140002ec0();
  if ((*plVar5 != 0) &&
     (plVar6 = plVar5, uVar3 = __scrt_is_nonwritable_in_current_image((longlong)plVar5),
     (uVar3 & 0xff) != 0)) {
    plVar6 = (longlong *)0x0;
    (*(code *)*plVar5)(0,2,0);
  }
  plVar5 = (longlong *)FUN_140002ed0();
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

// ---- 0x140002480 configure_argv (size=21) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_argv_policy::configure_argv(void)
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_argv_policy::configure_argv(void)

{
  int iVar1;
  ulonglong uVar2;
  
  uVar2 = FUN_140002d70();
  iVar1 = _configure_narrow_argv(uVar2 & 0xffffffff);
  return iVar1;
}

// ---- 0x1400024A0 initialize_environment (size=14) ----

/* Library Function - Single Match
    public: static int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

int __cdecl __scrt_narrow_environment_policy::initialize_environment(void)

{
  int iVar1;
  
  iVar1 = _initialize_narrow_environment();
  return iVar1;
}

// ---- 0x1400024B0 invoke_main (size=62) ----

/* Library Function - Single Match
    int __cdecl invoke_main(void)
   
   Library: Visual Studio 2019 Debug */

int __cdecl invoke_main(void)

{
  undefined8 uVar1;
  int iVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  uint *puVar5;
  ulonglong in_R9;
  
  uVar3 = _get_initial_narrow_environment();
  puVar4 = (undefined8 *)__p___argv();
  uVar1 = *puVar4;
  puVar5 = (uint *)__p___argc();
  iVar2 = FUN_140001840((ulonglong)*puVar5,uVar1,uVar3,in_R9);
  return iVar2;
}

// ---- 0x1400024F0 FUN_1400024f0 (size=20) ----

void FUN_1400024f0(void)

{
  _set_app_type(1);
  return;
}

// ---- 0x140002510 FUN_140002510 (size=29) ----

void FUN_140002510(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_140002d80();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x140002530 FUN_140002530 (size=22) ----

void FUN_140002530(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002d90();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x140002550 entry (size=19) ----

void entry(void)

{
  __scrt_common_main();
  return;
}

// ---- 0x140002570 find_pe_section (size=198) ----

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

// ---- 0x140002640 is_potentially_valid_image_base (size=138) ----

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

// ---- 0x1400026D0 FUN_1400026d0 (size=10) ----

void ** FUN_1400026d0(void)

{
  return &ExceptionList;
}

// ---- 0x1400026E0 __scrt_acquire_startup_lock (size=98) ----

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
    ppvVar4 = FUN_1400026d0();
    do {
      pvVar5 = (void *)0x0;
      LOCK();
      pvVar1 = ppvVar4[1];
      if (DAT_140014a48 != (void *)0x0) {
        pvVar5 = DAT_140014a48;
        pvVar1 = DAT_140014a48;
      }
      DAT_140014a48 = pvVar1;
      UNLOCK();
      if (pvVar5 == (void *)0x0) {
        return 0;
      }
    } while (ppvVar4[1] != pvVar5);
    lVar3 = CONCAT71((int7)((ulonglong)pvVar5 >> 8),1);
  }
  return lVar3;
}

// ---- 0x140002750 __scrt_dllmain_after_initialize_c (size=47) ----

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
    iVar2 = FUN_1400035e0();
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

// ---- 0x140002780 __scrt_dllmain_before_initialize_c (size=29) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Debug */

bool __scrt_dllmain_before_initialize_c(void)

{
  ulonglong uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (uVar1 & 0xff) != 0;
}

// ---- 0x1400027A0 __scrt_dllmain_crt_thread_attach (size=48) ----

/* Library Function - Single Match
    __scrt_dllmain_crt_thread_attach
   
   Libraries: Visual Studio 2015 Debug, Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_dllmain_crt_thread_attach(void)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  cVar1 = FUN_140003df0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003df0();
    if (cVar1 == '\0') {
      FUN_140003e00();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x1400027D0 FUN_1400027d0 (size=21) ----

undefined1 FUN_1400027d0(void)

{
  FUN_140003e00();
  FUN_140003e00();
  return 1;
}

// ---- 0x1400027F0 __scrt_dllmain_exception_filter (size=102) ----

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

// ---- 0x140002860 __scrt_dllmain_uninitialize_c (size=48) ----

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
    uVar2 = FUN_140003e30();
    if ((int)uVar2 == 0) {
      _cexit();
    }
  }
  else {
    _execute_onexit_table(&DAT_140014a58);
  }
  return;
}

// ---- 0x140002890 FUN_140002890 (size=22) ----

void FUN_140002890(void)

{
  FUN_140003e20();
  FUN_140003e20();
  return;
}

// ---- 0x1400028B0 __scrt_initialize_crt (size=74) ----

/* Library Function - Single Match
    __scrt_initialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

longlong __scrt_initialize_crt(int param_1)

{
  char cVar1;
  longlong lVar2;
  uint7 extraout_var;
  
  if (param_1 == 0) {
    DAT_140014a50 = 1;
  }
  FUN_1400035e0();
  cVar1 = FUN_140003de0();
  if (cVar1 == '\0') {
    lVar2 = 0;
  }
  else {
    cVar1 = FUN_140003de0();
    if (cVar1 == '\0') {
      FUN_140003e10();
      lVar2 = (ulonglong)extraout_var << 8;
    }
    else {
      lVar2 = 1;
    }
  }
  return lVar2;
}

// ---- 0x140002900 __scrt_initialize_onexit_tables (size=261) ----

/* Library Function - Single Match
    __scrt_initialize_onexit_tables
   
   Library: Visual Studio 2019 Debug */

undefined8 __scrt_initialize_onexit_tables(int param_1)

{
  bool bVar1;
  undefined7 extraout_var;
  ulonglong uVar2;
  undefined8 *puVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined1 *puVar6;
  undefined8 *puVar7;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  if (DAT_140014a51 != '\0') {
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
    puVar6 = &DAT_140014a58;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *puVar6 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar6 = puVar6 + 1;
    }
    local_38 = 0xffffffffffffffff;
    local_30 = 0xffffffffffffffff;
    local_28 = 0xffffffffffffffff;
    puVar3 = &DAT_140014a70;
    puVar5 = &local_38;
    puVar7 = &DAT_140014a70;
    for (lVar4 = 0x18; lVar4 != 0; lVar4 = lVar4 + -1) {
      *(undefined1 *)puVar7 = *(undefined1 *)puVar5;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
      puVar7 = (undefined8 *)((longlong)puVar7 + 1);
    }
  }
  else {
    uVar2 = _initialize_onexit_table(&DAT_140014a58);
    if ((int)uVar2 != 0) {
      return uVar2 & 0xffffffffffffff00;
    }
    puVar3 = (undefined8 *)_initialize_onexit_table(&DAT_140014a70);
    if ((int)puVar3 != 0) {
      return (ulonglong)puVar3 & 0xffffffffffffff00;
    }
  }
  DAT_140014a51 = 1;
  return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
}

// ---- 0x140002A10 __scrt_is_nonwritable_in_current_image (size=135) ----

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

// ---- 0x140002AA0 __scrt_release_startup_lock (size=47) ----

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
  uVar1 = DAT_140014a48;
  uVar3 = CONCAT71(extraout_var,bVar2);
  if (((int)uVar3 != 0) && (uVar3 = (ulonglong)param_1, param_1 == 0)) {
    LOCK();
    DAT_140014a48 = 0;
    UNLOCK();
    uVar3 = uVar1;
  }
  return uVar3;
}

// ---- 0x140002AD0 __scrt_uninitialize_crt (size=63) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

undefined8 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  undefined8 uVar1;
  undefined7 extraout_var;
  
  if ((DAT_140014a50 == '\0') || (param_2 == '\0')) {
    FUN_140003e10();
    FUN_140003e10();
    uVar1 = CONCAT71(extraout_var,1);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140002B10 _onexit (size=123) ----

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
  if (_DAT_140014a58 == -1) {
    iVar1 = _crt_atexit(_Func);
    if (iVar1 != 0) {
      local_28 = (_onexit_t)0x0;
      local_20 = local_28;
    }
  }
  else {
    iVar1 = _register_onexit_function(&DAT_140014a58,_Func);
    if (iVar1 != 0) {
      local_20 = (_onexit_t)0x0;
    }
  }
  return local_20;
}

// ---- 0x140002B90 at_quick_exit (size=73) ----

/* Library Function - Single Match
    at_quick_exit
   
   Library: Visual Studio 2019 Debug */

void at_quick_exit(undefined8 param_1)

{
  if (DAT_140014a70 == -1) {
    _crt_at_quick_exit(param_1);
  }
  else {
    _register_onexit_function(&DAT_140014a70,param_1);
  }
  return;
}

// ---- 0x140002BE0 atexit (size=51) ----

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

// ---- 0x140002C20 __get_entropy (size=190) ----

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

// ---- 0x140002CE0 __security_init_cookie (size=116) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __security_init_cookie
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

void __cdecl __security_init_cookie(void)

{
  undefined8 local_18;
  
  if (DAT_1400061c0 == 0x2b992ddfa232) {
    local_18 = __get_entropy();
    if (local_18 == 0x2b992ddfa232) {
      local_18 = 0x2b992ddfa233;
    }
    DAT_1400061c0 = local_18;
    _DAT_140006200 = ~local_18;
  }
  else {
    _DAT_140006200 = ~DAT_1400061c0;
  }
  return;
}

// ---- 0x140002D60 FUN_140002d60 (size=8) ----

undefined8 FUN_140002d60(void)

{
  return 0;
}

// ---- 0x140002D70 FUN_140002d70 (size=6) ----

undefined8 FUN_140002d70(void)

{
  return 1;
}

// ---- 0x140002D80 FUN_140002d80 (size=3) ----

undefined8 FUN_140002d80(void)

{
  return 0;
}

// ---- 0x140002D90 FUN_140002d90 (size=6) ----

undefined8 FUN_140002d90(void)

{
  return 0x4000;
}

// ---- 0x140002DA0 FUN_140002da0 (size=3) ----

undefined8 FUN_140002da0(void)

{
  return 0;
}

// ---- 0x140002DB0 FUN_140002db0 (size=3) ----

undefined8 FUN_140002db0(void)

{
  return 0;
}

// ---- 0x140002DC0 FUN_140002dc0 (size=23) ----

void FUN_140002dc0(void)

{
  InitializeSListHead((PSLIST_HEADER)&DAT_140014a90);
  return;
}

// ---- 0x140002DE0 FUN_140002de0 (size=22) ----

void FUN_140002de0(void)

{
  __std_type_info_destroy_list(&DAT_140014a90);
  return;
}

// ---- 0x140002E00 FUN_140002e00 (size=3) ----

undefined1 FUN_140002e00(void)

{
  return 1;
}

// ---- 0x140002E10 FUN_140002e10 (size=3) ----

void FUN_140002e10(void)

{
  return;
}

// ---- 0x140002E20 FUN_140002e20 (size=3) ----

void FUN_140002e20(void)

{
  return;
}

// ---- 0x140002E30 FUN_140002e30 (size=8) ----

undefined * FUN_140002e30(void)

{
  return &DAT_140014aa8;
}

// ---- 0x140002E40 __scrt_initialize_default_local_stdio_options (size=69) ----

/* Library Function - Single Match
    __scrt_initialize_default_local_stdio_options
   
   Library: Visual Studio 2019 Debug */

void __scrt_initialize_default_local_stdio_options(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_1400020a0();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002e30();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002E90 FUN_140002e90 (size=37) ----

bool FUN_140002e90(void)

{
  return DAT_140006174 == 0;
}

// ---- 0x140002EC0 FUN_140002ec0 (size=8) ----

undefined * FUN_140002ec0(void)

{
  return &DAT_140014ad8;
}

// ---- 0x140002ED0 FUN_140002ed0 (size=8) ----

undefined * FUN_140002ed0(void)

{
  return &DAT_140014ad0;
}

// ---- 0x140002EF0 __scrt_fastfail (size=13) ----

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

// ---- 0x140002F00 __scrt_get_show_window_mode (size=81) ----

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

// ---- 0x140002F60 FUN_140002f60 (size=14) ----

void FUN_140002f60(void)

{
  FUN_140003050();
  return;
}

// ---- 0x140002F70 FUN_140002f70 (size=3) ----

undefined8 FUN_140002f70(void)

{
  return 0;
}

// ---- 0x140002F80 __scrt_is_managed_app (size=166) ----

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

// ---- 0x140003030 FUN_140003030 (size=23) ----

void FUN_140003030(void)

{
  SetUnhandledExceptionFilter(__scrt_unhandled_exception_filter);
  return;
}

// ---- 0x140003050 FUN_140003050 (size=3) ----

undefined8 FUN_140003050(void)

{
  return 0;
}

// ---- 0x140003060 __scrt_unhandled_exception_filter (size=154) ----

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

// ---- 0x140003100 FUN_140003100 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003120) */
/* WARNING: Removing unreachable block (ram,0x000140003128) */
/* WARNING: Removing unreachable block (ram,0x00014000312e) */

void FUN_140003100(void)

{
  return;
}

// ---- 0x140003150 FUN_140003150 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Removing unreachable block (ram,0x000140003170) */
/* WARNING: Removing unreachable block (ram,0x000140003178) */
/* WARNING: Removing unreachable block (ram,0x00014000317e) */

void FUN_140003150(void)

{
  return;
}

// ---- 0x1400031A0 _guard_check_icall (size=6) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400031B0 FUN_1400031b0 (size=30) ----

undefined8 FUN_1400031b0(undefined8 *param_1)

{
  return *param_1;
}

// ---- 0x1400031D0 FUN_1400031d0 (size=24) ----

void FUN_1400031d0(undefined8 *param_1)

{
  FUN_1400031b0(param_1);
  return;
}

// ---- 0x1400031F0 FUN_1400031f0 (size=29) ----

void FUN_1400031f0(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003340(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  return;
}

// ---- 0x140003210 FUN_140003210 (size=35) ----

void FUN_140003210(undefined *param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  
  bVar2 = FUN_140003340(param_1);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    pcVar1 = (code *)swi(0x29);
    (*pcVar1)(0x41);
  }
  return;
}

// ---- 0x140003240 FUN_140003240 (size=6) ----

void FUN_140003240(void)

{
  return;
}

// ---- 0x140003250 FUN_140003250 (size=39) ----

void FUN_140003250(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003340(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_140003280(param_1);
  }
  return;
}

// ---- 0x140003280 FUN_140003280 (size=49) ----

void FUN_140003280(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400031d0((undefined8 *)&DAT_1400041d0);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x1400032C0 FUN_1400032c0 (size=39) ----

void FUN_1400032c0(undefined *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = FUN_140003340(param_1);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_1400032f0(param_1);
  }
  return;
}

// ---- 0x1400032F0 FUN_1400032f0 (size=66) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400032f0(undefined8 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400031d0(&DAT_140014ab8);
  if (pcVar1 != (code *)0x0) {
    (*pcVar1)(param_1);
  }
  return;
}

// ---- 0x140003340 FUN_140003340 (size=107) ----

bool FUN_140003340(undefined *param_1)

{
  return param_1 == &DAT_140004500;
}

// ---- 0x1400033B0 FUN_1400033b0 (size=37) ----

undefined8 FUN_1400033b0(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_140014ab8;
  LOCK();
  DAT_140014ab8 = param_1;
  UNLOCK();
  return uVar1;
}

// ---- 0x1400033E0 FUN_1400033e0 (size=63) ----

void FUN_1400033e0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003520((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003340(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
  }
  return;
}

// ---- 0x140003420 FUN_140003420 (size=69) ----

void FUN_140003420(undefined *param_1,longlong param_2,ulonglong param_3)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar2 = FUN_140003520((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar2) != 0) {
    bVar2 = FUN_140003340(param_1);
    if (CONCAT31(extraout_var_00,bVar2) != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)(0x41);
    }
  }
  return;
}

// ---- 0x140003480 FUN_140003480 (size=73) ----

void FUN_140003480(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003520((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003340(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_140003280(param_1);
    }
  }
  return;
}

// ---- 0x1400034D0 FUN_1400034d0 (size=73) ----

void FUN_1400034d0(undefined *param_1,longlong param_2,ulonglong param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  
  bVar1 = FUN_140003520((longlong)param_1,param_2,param_3);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    bVar1 = FUN_140003340(param_1);
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_1400032f0(param_1);
    }
  }
  return;
}

// ---- 0x140003520 FUN_140003520 (size=105) ----

bool FUN_140003520(longlong param_1,longlong param_2,ulonglong param_3)

{
  return param_3 < (ulonglong)(param_1 - (longlong)(&DAT_140004500 + param_2));
}

// ---- 0x140003590 _guard_icall_checks_enforced (size=55) ----

/* Library Function - Single Match
    _guard_icall_checks_enforced
   
   Libraries: Visual Studio 2017 Debug, Visual Studio 2019 Debug */

bool _guard_icall_checks_enforced(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)FUN_1400031d0(&PTR__guard_check_icall_1400041a8);
  return pcVar1 != _guard_check_icall;
}

// ---- 0x1400035E0 FUN_1400035e0 (size=1261) ----

/* WARNING: Removing unreachable block (ram,0x00014000387a) */
/* WARNING: Removing unreachable block (ram,0x000140003845) */
/* WARNING: Removing unreachable block (ram,0x0001400037d7) */
/* WARNING: Removing unreachable block (ram,0x0001400036dc) */
/* WARNING: Removing unreachable block (ram,0x0001400035f9) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400035e0(void)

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
  
  local_18 = DAT_1400061c0 ^ (ulonglong)local_68;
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
    _DAT_140006180 = 0x8000;
    _DAT_140006188 = 0xffffffffffffffff;
    if ((((((local_64 & 0xfff3ff0) == 0x106c0) || ((local_64 & 0xfff3ff0) == 0x20660)) ||
         ((local_64 & 0xfff3ff0) == 0x20670)) ||
        (((local_64 & 0xfff3ff0) == 0x30650 || ((local_64 & 0xfff3ff0) == 0x30660)))) ||
       ((local_64 & 0xfff3ff0) == 0x30670)) {
      DAT_140014ac0 = DAT_140014ac0 | 1;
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
      DAT_140014ac0 = DAT_140014ac0 | 2;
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
  _DAT_140006178 = 1;
  DAT_14000617c = 2;
  uVar4 = DAT_140006190 & 0xfffffffffffffffe;
  if ((local_58 & 0x100000) != 0) {
    _DAT_140006178 = 2;
    DAT_14000617c = 6;
    uVar4 = DAT_140006190 & 0xffffffffffffffee;
  }
  DAT_140006190 = uVar4;
  if ((local_58 & 0x8000000) != 0) {
    if (((local_58 & 0x10000000) != 0) && ((in_XCR0 & 6) == 6)) {
      _DAT_140006178 = 3;
      uVar3 = DAT_14000617c | 8;
      uVar4 = DAT_140006190;
      if ((local_60 & 0x20) != 0) {
        _DAT_140006178 = 5;
        uVar3 = DAT_14000617c | 0x28;
        uVar4 = DAT_140006190 & 0xfffffffffffffffd;
        if (((local_60 & 0xd0030000) == 0xd0030000) && ((in_XCR0 & 0xe0) == 0xe0)) {
          _DAT_140006178 = 6;
          uVar3 = DAT_14000617c | 0x68;
          uVar4 = DAT_140006190 & 0xffffffffffffffd9;
        }
      }
      DAT_140006190 = uVar4;
      DAT_14000617c = uVar3;
      if ((local_40 & 0x800000) != 0) {
        DAT_140006190 = DAT_140006190 & 0xfffffffffeffffff;
      }
      if (((local_50 & 0x80000) != 0) && ((in_XCR0 & 0xe0) == 0xe0)) {
        _DAT_140014ac4 = local_54 & 0x400ff;
        local_30 = (ulonglong)(local_54 >> 0x10 & 6);
        DAT_140006190 = DAT_140006190 & ~(local_30 | 0x1000029);
        if (1 < (local_54 & 0xff)) {
          DAT_140006190 = DAT_140006190 & 0xffffffffffffffbf;
        }
      }
    }
    if (((local_50 & 0x200000) != 0) && ((in_XCR0 & 0x80000) == 0x80000)) {
      DAT_140006190 = DAT_140006190 & 0xffffffffffffff7f;
    }
  }
  FUN_140003c50(local_18 ^ (ulonglong)local_68);
  return;
}

// ---- 0x140003AD0 __scrt_is_ucrt_dll_in_use (size=37) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Debug */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140006210 != 0;
}

// ---- 0x140003B00 __GSHandlerCheck (size=58) ----

/* Library Function - Single Match
    __GSHandlerCheck
   
   Library: Visual Studio */

undefined8
__GSHandlerCheck(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  __GSHandlerCheckCommon(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140003B40 __GSHandlerCheckCommon (size=249) ----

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
  FUN_140003c50(*(ulonglong *)(local_20 + (longlong)(int)(*param_3 & 0xfffffff8)) ^ local_30);
  return;
}

// ---- 0x140003C50 FUN_140003c50 (size=43) ----

void FUN_140003c50(longlong param_1)

{
  code *pcVar1;
  
  if ((param_1 == DAT_1400061c0) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140003DE0 FUN_140003de0 (size=3) ----

undefined1 FUN_140003de0(void)

{
  return 1;
}

// ---- 0x140003DF0 FUN_140003df0 (size=3) ----

undefined1 FUN_140003df0(void)

{
  return 1;
}

// ---- 0x140003E00 FUN_140003e00 (size=3) ----

undefined1 FUN_140003e00(void)

{
  return 1;
}

// ---- 0x140003E10 FUN_140003e10 (size=7) ----

undefined1 FUN_140003e10(void)

{
  return 1;
}

// ---- 0x140003E20 FUN_140003e20 (size=7) ----

undefined1 FUN_140003e20(void)

{
  return 1;
}

// ---- 0x140003E30 FUN_140003e30 (size=3) ----

undefined8 FUN_140003e30(void)

{
  return 0;
}

// ---- 0x140003E50 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140003e50. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140003E80 FUN_140003e80 (size=47) ----

void FUN_140003e80(undefined8 param_1,longlong param_2)

{
  *(undefined8 *)(param_2 + 0x40) = param_1;
  *(undefined4 *)(param_2 + 0x24) = *(undefined4 *)**(undefined8 **)(param_2 + 0x40);
  _seh_filter_exe(*(undefined4 *)(param_2 + 0x24),*(undefined8 *)(param_2 + 0x40));
  return;
}

// ---- 0x140003EB0 FUN_140003eb0 (size=60) ----

undefined4 FUN_140003eb0(undefined8 param_1,longlong param_2)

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
