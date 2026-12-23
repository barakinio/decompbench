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

- Program: `p06_sched`
- Variant: `B3`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p06_sched / B3

## File
- binary: `p06_sched.exe`
- sha256: `1874c8547f989b174a6631b56fb61aca94976bc90209448accd24d89d51f6c18`
- size: 12800 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x1F70 (VA 0x140001F70)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x17EC | 0x1800 | 6.122 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0xF88 | 0x1000 | 4.128 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140004000 | 0x27E0 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140007000 | 0x174 | 0x200 | 2.879 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140008000 | 0x2C | 0x200 | 0.636 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (11): `DeleteFiber`, `SwitchToFiber`, `ConvertThreadToFiber`, `CreateFiber`, `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (4): `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-stdio-l1-1-0.dll** (6): `_set_fmode`, `fread`, `__acrt_iob_func`, `__p__commode`, `puts`, `__stdio_common_vfprintf`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `_set_new_mode`, `free`, `realloc`, `malloc`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtol`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `_configure_narrow_argv`, `_exit`, `_set_app_type`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_seh_filter_exe`, `exit`, `terminate`, `_initialize_onexit_table`, `_register_onexit_function`, `_crt_atexit`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`
- **api-ms-win-crt-string-l1-1-0.dll** (1): `strlen`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140004040)
- CFG GuardFlags: 0x00000100 (CF_INSTRUMENTED)
- CFG function table: absent
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

122 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | ` ;` |
| 0x140003008 | .rdata | ascii | `.;` |
| 0x140003010 | .rdata | ascii | `>;` |
| 0x140003018 | .rdata | ascii | `V;` |
| 0x140003020 | .rdata | ascii | `d;` |
| 0x140003028 | .rdata | ascii | `~;` |
| 0x140003068 | .rdata | ascii | `2<` |
| 0x140003070 | .rdata | ascii | `H<` |
| 0x140003078 | .rdata | ascii | `R?` |
| 0x1400030E0 | .rdata | ascii | `*=` |
| 0x1400030E8 | .rdata | ascii | `L=` |
| 0x1400030F0 | .rdata | ascii | `n=` |
| 0x1400030F8 | .rdata | ascii | `z=` |
| 0x140003158 | .rdata | ascii | `:>` |
| 0x140003160 | .rdata | ascii | `V>` |
| 0x140003168 | .rdata | ascii | `r>` |
| 0x140003188 | .rdata | ascii | `x<` |
| 0x140003190 | .rdata | ascii | `*>` |
| 0x1400031B0 | .rdata | ascii | `\\?` |
| 0x1400031F0 | .rdata | ascii | `l'` |
| 0x140003260 | .rdata | ascii | `run %s %d` |
| 0x140003270 | .rdata | ascii | `done %s %llu` |
| 0x140003280 | .rdata | ascii | `ticks %llu` |
| 0x140003290 | .rdata | ascii | `ERR mem` |
| 0x140003298 | .rdata | ascii | `task` |
| 0x1400032A0 | .rdata | ascii | `ERR task %d` |
| 0x140003308 | .rdata | ascii | `@@` |
| 0x1400034A0 | .rdata | ascii | `7!` |
| 0x1400034B0 | .rdata | ascii | `B&` |
| 0x140003793 | .rdata | ascii | `0!)` |
| 0x140003894 | .rdata | ascii | `\`9` |
| 0x1400038B4 | .rdata | ascii | `f<` |
| 0x1400038B8 | .rdata | ascii | `\`0` |
| 0x1400038CC | .rdata | ascii | `x1` |
| 0x1400038F8 | .rdata | ascii | `@:` |
| 0x14000390C | .rdata | ascii | `0:` |
| 0x140003920 | .rdata | ascii | ` :` |
| 0x14000392C | .rdata | ascii | `0?` |
| 0x140003940 | .rdata | ascii | `f?` |
| 0x140003960 | .rdata | ascii | ` ;` |
| 0x140003968 | .rdata | ascii | `.;` |
| 0x140003970 | .rdata | ascii | `>;` |
| 0x140003978 | .rdata | ascii | `V;` |
| 0x140003980 | .rdata | ascii | `d;` |
| 0x140003988 | .rdata | ascii | `~;` |
| 0x1400039C8 | .rdata | ascii | `2<` |
| 0x1400039D0 | .rdata | ascii | `H<` |
| 0x1400039D8 | .rdata | ascii | `R?` |
| 0x140003A40 | .rdata | ascii | `*=` |
| 0x140003A48 | .rdata | ascii | `L=` |
| 0x140003A50 | .rdata | ascii | `n=` |
| 0x140003A58 | .rdata | ascii | `z=` |
| 0x140003AB8 | .rdata | ascii | `:>` |
| 0x140003AC0 | .rdata | ascii | `V>` |
| 0x140003AC8 | .rdata | ascii | `r>` |
| 0x140003AE8 | .rdata | ascii | `x<` |
| 0x140003AF0 | .rdata | ascii | `*>` |
| 0x140003B10 | .rdata | ascii | `\\?` |
| 0x140003B22 | .rdata | ascii | `DeleteFiber` |
| 0x140003B30 | .rdata | ascii | `SwitchToFiber` |
| 0x140003B40 | .rdata | ascii | `ConvertThreadToFiber` |
| 0x140003B58 | .rdata | ascii | `CreateFiber` |
| 0x140003B66 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003B80 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003B96 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003BAC | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003BC6 | .rdata | ascii | `InitializeSListHead` |
| 0x140003BDC | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003BFA | .rdata | ascii | `GetModuleHandleW` |
| 0x140003C0C | .rdata | ascii | `KERNEL32.dll` |
| 0x140003C1C | .rdata | ascii | `__C_specific_handler` |
| 0x140003C34 | .rdata | ascii | `__current_exception` |
| 0x140003C4A | .rdata | ascii | `__current_exception_context` |
| 0x140003C66 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003C7A | .rdata | ascii | `__acrt_iob_func` |
| 0x140003C8C | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003CA6 | .rdata | ascii | `realloc` |
| 0x140003CB0 | .rdata | ascii | `puts` |
| 0x140003CB8 | .rdata | ascii | `strtol` |
| 0x140003CC2 | .rdata | ascii | `free` |
| 0x140003CCA | .rdata | ascii | `fread` |
| 0x140003CD2 | .rdata | ascii | `malloc` |
| 0x140003CDC | .rdata | ascii | `_seh_filter_exe` |
| 0x140003CEA | .rdata | utf16 | `eB` |
| 0x140003CEE | .rdata | ascii | `_set_app_type` |
| 0x140003CFE | .rdata | ascii | `__setusermatherr` |
| 0x140003D12 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140003D2C | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140003D4E | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140003D6C | .rdata | utf16 | `t6` |
| 0x140003D70 | .rdata | ascii | `_initterm` |
| 0x140003D78 | .rdata | utf16 | `m7` |
| 0x140003D7C | .rdata | ascii | `_initterm_e` |
| 0x140003D86 | .rdata | utf16 | `eU` |
| 0x140003D8A | .rdata | ascii | `exit` |
| 0x140003D92 | .rdata | ascii | `_exit` |
| 0x140003D96 | .rdata | utf16 | `tT` |
| 0x140003D9A | .rdata | ascii | `_set_fmode` |
| 0x140003DA8 | .rdata | ascii | `__p___argc` |
| 0x140003DB6 | .rdata | ascii | `__p___argv` |
| 0x140003DC4 | .rdata | ascii | `_cexit` |
| 0x140003DCE | .rdata | ascii | `_c_exit` |
| 0x140003DD4 | .rdata | utf16 | `t=` |
| 0x140003DD8 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140003E06 | .rdata | ascii | `_configthreadlocale` |
| 0x140003E1C | .rdata | ascii | `_set_new_mode` |
| 0x140003E2C | .rdata | ascii | `__p__commode` |
| 0x140003E3C | .rdata | ascii | `_initialize_onexit_table` |
| 0x140003E58 | .rdata | ascii | `_register_onexit_function` |
| 0x140003E74 | .rdata | ascii | `_crt_atexit` |
| 0x140003E7E | .rdata | utf16 | `tg` |
| 0x140003E82 | .rdata | ascii | `terminate` |
| 0x140003E8C | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140003EAC | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140003ECC | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140003EEE | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140003F10 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140003F30 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140003F54 | .rdata | ascii | `memcpy` |
| 0x140003F5E | .rdata | ascii | `strlen` |
| 0x140003F66 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x140004081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  203b0000 00000000 2e3b0000 00000000
140003010  3e3b0000 00000000 563b0000 00000000
140003020  643b0000 00000000 7e3b0000 00000000
140003030  943b0000 00000000 aa3b0000 00000000
140003040  c43b0000 00000000 da3b0000 00000000
140003050  f83b0000 00000000 00000000 00000000
140003060  1a3c0000 00000000 323c0000 00000000
140003070  483c0000 00000000 523f0000 00000000
140003080  00000000 00000000 b63c0000 00000000
140003090  00000000 00000000 1a3e0000 00000000
1400030A0  c03c0000 00000000 a43c0000 00000000
1400030B0  d03c0000 00000000 00000000 00000000
1400030C0  043e0000 00000000 00000000 00000000
1400030D0  fc3c0000 00000000 00000000 00000000
1400030E0  2a3d0000 00000000 4c3d0000 00000000
1400030F0  6e3d0000 00000000 7a3d0000 00000000
140003100  103d0000 00000000 903d0000 00000000
140003110  ec3c0000 00000000 a63d0000 00000000
140003120  b43d0000 00000000 c23d0000 00000000
140003130  cc3d0000 00000000 d63d0000 00000000
140003140  da3c0000 00000000 883d0000 00000000
140003150  803e0000 00000000 3a3e0000 00000000
140003160  563e0000 00000000 723e0000 00000000
140003170  00000000 00000000 983d0000 00000000
140003180  c83c0000 00000000 783c0000 00000000
140003190  2a3e0000 00000000 ae3c0000 00000000
1400031A0  8a3c0000 00000000 00000000 00000000
1400031B0  5c3f0000 00000000 00000000 00000000
1400031C0  9c220040 01000000 9c220040 01000000
1400031D0  90270040 01000000 b0270040 01000000
1400031E0  b0270040 01000000 00000000 00000000
1400031F0  6c270040 01000000 00000000 00000000
140003200  d81d0040 01000000 00000000 00000000
140003210  00000000 00000000 101d0040 01000000
140003220  c81d0040 01000000 00000000 00000000
140003230  00000000 00000000 00000000 00000000
140003240  00000000 00000000 00000000 00000000
140003250  ffffffff ffffffff ffffffff ffffffff
140003260  72756e20 25732025 640a0000 00000000
140003270  646f6e65 20257320 256c6c75 0a000000
140003280  7469636b 7320256c 6c750a00 00000000
140003290  45525220 6d656d00 7461736b 00000000
1400032A0  45525220 7461736b 2025640a 00000000
1400032B0  40010000 00000000 00000000 00000000
1400032C0  00000000 00000000 00000000 00000000
1400032D0  00000000 00000000 00000000 00000000
1400032E0  00000000 00000000 00000000 00000000
1400032F0  00000000 00000000 00000000 00000000
140003300  00000000 00000000 40400040 01000000
140003310  00000000 00000000 00000000 00000000
140003320  c0310040 01000000 d0310040 01000000
140003330  00000000 00000000 00000000 00000000
140003340  00010000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 00000000 00000000
140003370  00000000 00000000 00000000 00000000
140003380  00000000 00000000 00000000 00000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00000000 00000000 00000000 00000000
1400033B0  80340040 01000000 00000000 00000000
1400033C0  00000000 00000000 c8310040 01000000
1400033D0  d8310040 01000000 e0310040 01000000
1400033E0  e8310040 01000000 f0310040 01000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00000000 00000000 00000000 00000000
140003420  00000000 00000000 00000000 00000000
140003430  00000000 00000000 00000000 00000000
140003440  00000000 00000000 00000000 00000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  18000000 03800380 98340000 20000000
140003490  b8340000 10000000 911f0000 a71f0000
1400034A0  37210000 81250000 90250000 f2250000
1400034B0  42260000 97260000 00100000 d0160000
1400034C0  b6270000 36000000 00000000 00000000
1400034D0  00000000 00000000 00000000 00000000
1400034E0  00000000 00000000 00000000 00000000
1400034F0  00000000 00000000 00000000 00000000
140003500  00000000 00000000 00000000 00000000
140003510  00000000 00000000 00000000 00000000
140003520  00000000 00000000 00000000 00000000
140003530  00000000 00000000 00000000 00000000
140003540  00000000 00000000 00000000 00000000
140003550  00000000 00000000 00000000 00000000
140003560  00000000 00000000 00000000 00000000
140003570  00000000 00000000 00000000 00000000
140003580  00000000 00000000 00000000 00000000
140003590  00000000 00000000 00000000 00000000
1400035A0  00000000 00000000 00000000 00000000
1400035B0  00000000 00000000 00000000 00000000
1400035C0  00000000 00000000 00000000 00000000
1400035D0  00000000 00000000 00000000 00000000
1400035E0  00000000 00000000 00000000 00000000
1400035F0  00000000 00000000 00000000 00000000
140003600  00000000 00000000 00000000 00000000
140003610  00000000 00000000 00000000 00000000
140003620  00000000 00000000 00000000 00000000
140003630  00000000 00000000 00000000 00000000
140003640  00000000 00000000 00000000 00000000
140003650  00000000 00000000 00000000 00000000
140003660  00000000 00000000 00000000 00000000
140003670  00000000 00000000 00000000 00000000
140003680  00000000 00000000 00000000 00000000
140003690  00000000 00000000 00000000 00000000
1400036A0  00000000 00000000 00000000 00000000
1400036B0  00000000 00000000 00000000 00000000
1400036C0  00000000 00000000 00000000 00000000
1400036D0  00000000 00000000 00000000 00000000
1400036E0  00000000 00000000 00000000 00000000
1400036F0  00000000 00000000 00000000 00000000
140003700  00000000 00000000 00000000 00000000
140003710  00000000 00000000 00000000 00000000
140003720  00000000 00000000 00000000 00000000
140003730  00000000 00000000 00000000 00000000
140003740  00000000 00000000 00000000 00000000
140003750  00000000 00000000 00000000 00000000
140003760  00000000 00000000 011b0400 1b521770
140003770  16601530 010f0600 0f640700 0f340600
140003780  0f320b70 010e0600 0e011500 07e005d0
140003790  03600230 21290800 29f41100 1e541400
1400037A0  13c41200 08741300 00110000 8a110000
1400037B0  84370000 21000000 00110000 8a110000
1400037C0  84370000 21000800 00f41100 00c41200
1400037D0  00741300 00541400 00110000 8a110000
1400037E0  84370000 01040100 04420000 01060200
1400037F0  06320230 090f0600 0f640900 0f340800
140003800  0f520b70 d0260000 02000000 1d1e0000
140003810  221f0000 b6270000 221f0000 561f0000
140003820  681f0000 b6270000 221f0000 01060200
140003830  06320250 09040100 04220000 d0260000
140003840  01000000 8f200000 19210000 d4270000
140003850  19210000 01020100 02500000 010d0400
140003860  0d340a00 0d520650 010a0400 0a340600
140003870  0a320670 01140800 14640700 14540600
140003880  14340500 14121070 01000000 00000000
140003890  01000000 60390000 00000000 00000000
1400038A0  0c3c0000 00300000 c0390000 00000000
1400038B0  00000000 663c0000 60300000 d83a0000
1400038C0  00000000 00000000 8c3e0000 78310000
1400038D0  f8390000 00000000 00000000 ac3e0000
1400038E0  98300000 e8390000 00000000 00000000
1400038F0  cc3e0000 88300000 403a0000 00000000
140003900  00000000 ee3e0000 e0300000 303a0000
140003910  00000000 00000000 103f0000 d0300000
140003920  203a0000 00000000 00000000 303f0000
140003930  c0300000 103b0000 00000000 00000000
140003940  663f0000 b0310000 00000000 00000000
140003950  00000000 00000000 00000000 00000000
140003960  203b0000 00000000 2e3b0000 00000000
140003970  3e3b0000 00000000 563b0000 00000000
140003980  643b0000 00000000 7e3b0000 00000000
140003990  943b0000 00000000 aa3b0000 00000000
1400039A0  c43b0000 00000000 da3b0000 00000000
1400039B0  f83b0000 00000000 00000000 00000000
1400039C0  1a3c0000 00000000 323c0000 00000000
1400039D0  483c0000 00000000 523f0000 00000000
1400039E0  00000000 00000000 b63c0000 00000000
1400039F0  00000000 00000000 1a3e0000 00000000
140003A00  c03c0000 00000000 a43c0000 00000000
140003A10  d03c0000 00000000 00000000 00000000
140003A20  043e0000 00000000 00000000 00000000
140003A30  fc3c0000 00000000 00000000 00000000
140003A40  2a3d0000 00000000 4c3d0000 00000000
140003A50  6e3d0000 00000000 7a3d0000 00000000
140003A60  103d0000 00000000 903d0000 00000000
140003A70  ec3c0000 00000000 a63d0000 00000000
140003A80  b43d0000 00000000 c23d0000 00000000
140003A90  cc3d0000 00000000 d63d0000 00000000
140003AA0  da3c0000 00000000 883d0000 00000000
140003AB0  803e0000 00000000 3a3e0000 00000000
140003AC0  563e0000 00000000 723e0000 00000000
140003AD0  00000000 00000000 983d0000 00000000
140003AE0  c83c0000 00000000 783c0000 00000000
140003AF0  2a3e0000 00000000 ae3c0000 00000000
140003B00  8a3c0000 00000000 00000000 00000000
140003B10  5c3f0000 00000000 00000000 00000000
140003B20  2f014465 6c657465 46696265 7200d105
140003B30  53776974 6368546f 46696265 7200bb00
140003B40  436f6e76 65727454 68726561 64546f46
140003B50  69626572 0000d900 43726561 74654669
140003B60  62657200 80045175 65727950 6572666f
140003B70  726d616e 6365436f 756e7465 72004102
140003B80  47657443 75727265 6e745072 6f636573
140003B90  73496400 45024765 74437572 72656e74
140003BA0  54687265 61644964 00001903 47657453
140003BB0  79737465 6d54696d 65417346 696c6554
140003BC0  696d6500 9903496e 69746961 6c697a65
140003BD0  534c6973 74486561 6400b705 53657455
140003BE0  6e68616e 646c6564 45786365 7074696f
140003BF0  6e46696c 74657200 a4024765 744d6f64
140003C00  756c6548 616e646c 65570000 4b45524e
140003C10  454c3332 2e646c6c 00000800 5f5f435f
140003C20  73706563 69666963 5f68616e 646c6572
140003C30  00001b00 5f5f6375 7272656e 745f6578
140003C40  63657074 696f6e00 1c005f5f 63757272
140003C50  656e745f 65786365 7074696f 6e5f636f
140003C60  6e746578 74005643 52554e54 494d4531
140003C70  34302e64 6c6c0000 00005f5f 61637274
140003C80  5f696f62 5f66756e 63000300 5f5f7374
140003C90  64696f5f 636f6d6d 6f6e5f76 66707269
140003CA0  6e746600 1a007265 616c6c6f 63009300
140003CB0  70757473 00006100 73747274 6f6c0000
140003CC0  18006672 65650000 83006672 65616400
140003CD0  19006d61 6c6c6f63 00004000 5f736568
140003CE0  5f66696c 7465725f 65786500 42005f73
140003CF0  65745f61 70705f74 79706500 09005f5f
140003D00  73657475 7365726d 61746865 72720000
140003D10  18005f63 6f6e6669 67757265 5f6e6172
140003D20  726f775f 61726776 00003300 5f696e69
140003D30  7469616c 697a655f 6e617272 6f775f65
140003D40  6e766972 6f6e6d65 6e740000 28005f67
140003D50  65745f69 6e697469 616c5f6e 6172726f
140003D60  775f656e 7669726f 6e6d656e 74003600
140003D70  5f696e69 74746572 6d003700 5f696e69
140003D80  74746572 6d5f6500 55006578 69740000
140003D90  23005f65 78697400 54005f73 65745f66
140003DA0  6d6f6465 00000400 5f5f705f 5f5f6172
140003DB0  67630000 05005f5f 705f5f5f 61726776
140003DC0  00001600 5f636578 69740000 15005f63
140003DD0  5f657869 74003d00 5f726567 69737465
140003DE0  725f7468 72656164 5f6c6f63 616c5f65
140003DF0  78655f61 74657869 745f6361 6c6c6261
140003E00  636b0000 08005f63 6f6e6669 67746872
140003E10  6561646c 6f63616c 65001600 5f736574
140003E20  5f6e6577 5f6d6f64 65000100 5f5f705f
140003E30  5f636f6d 6d6f6465 00003400 5f696e69
140003E40  7469616c 697a655f 6f6e6578 69745f74
140003E50  61626c65 00003c00 5f726567 69737465
140003E60  725f6f6e 65786974 5f66756e 6374696f
140003E70  6e001e00 5f637274 5f617465 78697400
140003E80  67007465 726d696e 61746500 6170692d
140003E90  6d732d77 696e2d63 72742d73 7464696f
140003EA0  2d6c312d 312d302e 646c6c00 6170692d
140003EB0  6d732d77 696e2d63 72742d68 6561702d
140003EC0  6c312d31 2d302e64 6c6c0000 6170692d
140003ED0  6d732d77 696e2d63 72742d63 6f6e7665
140003EE0  72742d6c 312d312d 302e646c 6c006170
140003EF0  692d6d73 2d77696e 2d637274 2d72756e
140003F00  74696d65 2d6c312d 312d302e 646c6c00
140003F10  6170692d 6d732d77 696e2d63 72742d6d
140003F20  6174682d 6c312d31 2d302e64 6c6c0000
140003F30  6170692d 6d732d77 696e2d63 72742d6c
140003F40  6f63616c 652d6c31 2d312d30 2e646c6c
140003F50  00003c00 6d656d63 70790000 8b007374
140003F60  726c656e 00006170 692d6d73 2d77696e
140003F70  2d637274 2d737472 696e672d 6c312d31
140003F80  2d302e64 6c6c0000
~~~

.data
~~~
140004000  ffffffff 01000000 01000000 02000000
140004010  00000800 00000000 00000002 00000000
140004020  ffffffff ffffffff 00000000 00000000
140004030  00000000 00000000 00000000 00000000
140004040  32a2df2d 992b0000 00000000 00000000
140004050  00000000 00000000 00000000 00000000
140004060  00000000 00000000 00000000 00000000
140004070  00000000 00000000 00000000 00000000
140004080  cd5d20d2 66d4ffff 00000000 00000000
140004090  01000000 00000000 00000000 00000000
1400040A0  00000000 00000000 00000000 00000000
1400040B0  00000000 00000000 00000000 00000000
1400040C0  00000000 00000000 00000000 00000000
1400040D0  00000000 00000000 00000000 00000000
1400040E0  00000000 00000000 00000000 00000000
1400040F0  00000000 00000000 00000000 00000000
140004100  00000000 00000000 00000000 00000000
140004110  00000000 00000000 00000000 00000000
140004120  00000000 00000000 00000000 00000000
140004130  00000000 00000000 00000000 00000000
140004140  00000000 00000000 00000000 00000000
140004150  00000000 00000000 00000000 00000000
140004160  00000000 00000000 00000000 00000000
140004170  00000000 00000000 00000000 00000000
140004180  00000000 00000000 00000000 00000000
140004190  00000000 00000000 00000000 00000000
1400041A0  00000000 00000000 00000000 00000000
1400041B0  00000000 00000000 00000000 00000000
1400041C0  00000000 00000000 00000000 00000000
1400041D0  00000000 00000000 00000000 00000000
1400041E0  00000000 00000000 00000000 00000000
1400041F0  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
1400033E8 -> 1400031F0 "l'"  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000107B  sub rsp,20h
14000107F  movsxd rax,ecx
140001082  lea rbx,[rax+rax*2]
140001086  shl rbx,4
14000108A  lea rax,[0000000140004120h]
140001091  add rbx,rax
140001094  mov esi,dword ptr [rbx+14h]
140001097  test esi,esi
140001099  jle 00000001400010F0
14000109B  xor edi,edi
14000109D  nop dword ptr [rax]
1400010A0  mov r8d,edi
1400010A3  lea rcx,[0000000140003260h]
1400010AA  mov rdx,rbx
1400010AD  call 0000000140001010

140001570  mov dword ptr [rbx+14h],r15d
140001574  lea r15,[0000000140003298h]
14000157B  mov dword ptr [rbx+1Ch],ebp
14000157E  mov rbp,qword ptr [rsp+00000000000000D8h]
140001586  mov qword ptr [rbx+28h],r14
14000158A  mov dword ptr [rbx+10h],r12d
14000158E  inc dword ptr [0000000140004720h]
140001594  cmp rdi,r13
140001597  jae 00000001400015C3
140001599  mov eax,dword ptr [rsp+00000000000000D0h]
1400015A0  jmp 00000001400011D0
1400015A5  mov edx,dword ptr [rsp+00000000000000D0h]
1400015AC  lea rcx,[00000001400032A0h]
1400015B3  call 0000000140001010

140001A51  mov dword ptr [r8+r13+0000000000000E04h],ecx
140001A59  lea rbx,[rdi+rdi*2]
140001A5D  dec dword ptr [r8+r13+0000000000000E44h]
140001A65  shl rbx,4
140001A69  add rbx,r13
140001A6C  mov rcx,qword ptr [rbx+28h]
140001A70  mov dword ptr [rbx+24h],r12d
140001A74  mov rcx,qword ptr [rcx]
140001A77  call qword ptr [0000000140003008h]
140001A7D  cmp dword ptr [rbx+20h],r12d
140001A81  je 0000000140001ACD
140001A83  mov r8,qword ptr [0000000140006790h]
140001A8A  lea rcx,[0000000140003270h]
140001A91  mov rdx,rbx
140001A94  call 0000000140001010

140001C18  and ecx,8000003Fh
140001C1E  jge 0000000140001C27
140001C20  dec ecx
140001C22  or ecx,0FFFFFFC0h
140001C25  inc ecx
140001C27  mov dword ptr [r8+r13+0000000000000E24h],ecx
140001C2F  inc dword ptr [r8+r13+0000000000000E44h]
140001C37  inc qword ptr [0000000140006790h]
140001C3E  mov r11d,dword ptr [0000000140006788h]
140001C45  test r15d,r15d
140001C48  jg 00000001400017A0
140001C4E  mov rdx,qword ptr [0000000140006790h]
140001C55  lea rcx,[0000000140003280h]
140001C5C  call 0000000140001010
~~~

---

## CLI contract

# p06_sched — CLI contract

    p06_sched

Read task descriptions from stdin, one per line. The name is a text token
and the remaining fields are decimal integers.

    task <name> <prio> <burst> <sleep_every> <sleep_for>

Write a trace to stdout using `run <name> <i>` and `done <name> <tick>` lines,
followed by `ticks <total>`. Exit 0 on success, 2 for `ERR task <line>` and
3 for `ERR mem`. Errors go to stdout.

Example: the line `task a 0 3 0 1` produces the following trace.

    run a 0
    run a 1
    run a 2
    done a 2
    ticks 3

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p06_sched
 * variant: B3
 * binary_sha256: 1874c8547f989b174a6631b56fb61aca94976bc90209448accd24d89d51f6c18
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_1400067d8;
}

// ---- 0x140001010 FUN_140001010 (size=85) ----

void FUN_140001010(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  uVar1 = __acrt_iob_func(1);
  puVar2 = (undefined8 *)FUN_140001000();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001070 FUN_140001070 (size=130) ----

void FUN_140001070(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_140004134 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001010("run %s %d\n",&DAT_140004120 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_140004140 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_140004138 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_140004138 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_140004144 + lVar1) = 1;
      }
      SwitchToFiber((LPVOID)*DAT_1400067a0);
      uVar2 = *(uint *)(&DAT_140004134 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001100 FUN_140001100 (size=3055) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001100(void)

{
  int *piVar1;
  undefined8 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  char *pcVar9;
  FILE *pFVar10;
  char cVar11;
  uint uVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  uint uVar17;
  void *_Memory;
  FILE *_File;
  size_t sVar18;
  longlong lVar19;
  size_t sVar20;
  undefined8 *puVar21;
  LPVOID pvVar22;
  char *pcVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  longlong lVar26;
  byte bVar27;
  size_t sVar28;
  char *pcVar29;
  longlong lVar30;
  void *pvVar31;
  int iVar32;
  ulonglong uVar33;
  FILE *pFVar34;
  undefined8 uVar35;
  size_t sVar36;
  bool bVar37;
  void *local_res18;
  char *local_res20;
  undefined4 local_94;
  longlong local_88;
  char *local_80;
  char *local_78;
  char *local_70;
  char *local_68;
  char *local_60;
  
  sVar28 = 0x1000;
  local_res18 = malloc(0x1000);
  if (local_res18 == (void *)0x0) {
LAB_1400011fe:
    puts("ERR mem");
    return 3;
  }
  sVar20 = 0;
  pvVar31 = local_res18;
  sVar36 = sVar20;
  do {
    _Memory = pvVar31;
    if (sVar36 == sVar28) {
      sVar28 = sVar28 * 2;
      _Memory = realloc(pvVar31,sVar28);
      local_res18 = _Memory;
      if (_Memory == (void *)0x0) {
        free(pvVar31);
        goto LAB_1400011fe;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    pFVar34 = (FILE *)(sVar28 - sVar36);
    sVar18 = fread((void *)((longlong)_Memory + sVar36),1,(size_t)pFVar34,_File);
    sVar36 = sVar36 + sVar18;
    pvVar31 = _Memory;
  } while (sVar18 != 0);
  if (_Memory == (void *)0x0) goto LAB_1400011fe;
  uVar33 = sVar20;
  if (sVar36 != 0) {
    do {
      uVar25 = 0;
      uVar12 = (int)sVar20 + 1;
      pcVar29 = (char *)(uVar33 + (longlong)_Memory);
      do {
        if (sVar36 <= uVar33) goto LAB_140001231;
        pcVar23 = (char *)((longlong)pvVar31 + uVar33);
        uVar33 = uVar33 + 1;
      } while (*pcVar23 != '\n');
      *pcVar23 = '\0';
      local_res18 = pvVar31;
LAB_140001231:
      sVar28 = strlen(pcVar29);
      pcVar23 = pcVar29;
      if ((sVar28 != 0) && (pcVar29[sVar28 - 1] == '\r')) {
        pcVar29[sVar28 - 1] = '\0';
      }
      for (; (cVar11 = *pcVar23, cVar11 == ' ' || (cVar11 == '\t')); pcVar23 = pcVar23 + 1) {
      }
      if ((cVar11 != '\0') && (cVar11 != '#')) {
        uVar24 = uVar25;
        if (*pcVar29 != '\0') {
          do {
            if (7 < uVar24) break;
            for (; (cVar11 = *pcVar29, cVar11 == ' ' || (cVar11 == '\t')); pcVar29 = pcVar29 + 1) {
            }
            if (cVar11 == '\0') break;
            (&local_88)[uVar24] = (longlong)pcVar29;
            uVar24 = uVar24 + 1;
            do {
              if ((cVar11 == ' ') || (cVar11 == '\t')) break;
              cVar11 = pcVar29[1];
              pcVar29 = pcVar29 + 1;
            } while (cVar11 != '\0');
            if (*pcVar29 == '\0') break;
            *pcVar29 = '\0';
            pcVar29 = pcVar29 + 1;
          } while (*pcVar29 != '\0');
          pcVar29 = local_78;
          if (uVar24 == 6) {
            do {
              uVar24 = uVar25 + 1;
              if (*(char *)(local_88 + uVar25) != (&DAT_140003298)[uVar25]) goto LAB_1400015a5;
              uVar25 = uVar24;
            } while (uVar24 != 5);
            local_res20 = (char *)0x0;
            if ((local_78 != (char *)0x0) && (*local_78 != '\0')) {
              pFVar34 = (FILE *)0xa;
              lVar13 = strtol(local_78,&local_res20,10);
              pcVar23 = local_70;
              if ((local_res20 != pcVar29) &&
                 ((((*local_res20 == '\0' && (-0x80000000 < lVar13)) &&
                   (local_res20 = (char *)0x0, local_70 != (char *)0x0)) && (*local_70 != '\0')))) {
                pFVar34 = (FILE *)0xa;
                lVar14 = strtol(local_70,&local_res20,10);
                pcVar29 = local_68;
                if ((((local_res20 != pcVar23) && (*local_res20 == '\0')) && (-0x80000000 < lVar14))
                   && ((local_res20 = (char *)0x0, local_68 != (char *)0x0 && (*local_68 != '\0'))))
                {
                  pFVar34 = (FILE *)0xa;
                  lVar15 = strtol(local_68,&local_res20,10);
                  pcVar23 = local_60;
                  if (((local_res20 != pcVar29) &&
                      (((*local_res20 == '\0' && (-0x80000000 < lVar15)) &&
                       (local_res20 = (char *)0x0, local_60 != (char *)0x0)))) &&
                     (*local_60 != '\0')) {
                    pFVar34 = (FILE *)0xa;
                    lVar16 = strtol(local_60,&local_res20,10);
                    pcVar29 = local_80;
                    if (((local_res20 != pcVar23) && (*local_res20 == '\0')) &&
                       ((-0x80000000 < lVar16 &&
                        (_File = (FILE *)strlen(local_80),
                        (undefined1 *)((longlong)&_File[-1]._tmpfname + 7U) < (undefined1 *)0xf))))
                    {
                      pFVar34 = (FILE *)0x0;
                      if (_File != (FILE *)0x0) {
                        do {
                          cVar11 = pcVar29[(longlong)pFVar34];
                          if ((0x19 < (byte)(cVar11 + 0x9fU)) &&
                             ((bVar27 = cVar11 - 0x30, 0x2f < bVar27 ||
                              ((0x87fffffe03ffU >> ((ulonglong)bVar27 & 0x3f) & 1) == 0))))
                          goto LAB_1400015a5;
                          pFVar34 = (FILE *)((longlong)&pFVar34->_ptr + 1);
                        } while (pFVar34 < _File);
                      }
                      if (((((-1 < lVar13) && (lVar13 < 8)) && (0 < lVar14)) &&
                          (((lVar14 < 0x3e9 && (-1 < lVar15)) &&
                           ((lVar15 < 0x3e9 && ((0 < lVar16 && (lVar16 < 0x3e9)))))))) &&
                         (lVar19 = (longlong)DAT_140004720, DAT_140004720 < 0x20)) {
                        lVar30 = lVar19 * 0x30;
                        pFVar34 = (FILE *)((longlong)&_File->_ptr + 1);
                        *(undefined8 *)(&DAT_140004120 + lVar30) = 0;
                        *(undefined8 *)(lVar30 + 0x140004128) = 0;
                        *(undefined8 *)(&DAT_140004130 + lVar19 * 0xc) = 0;
                        *(undefined8 *)(&DAT_140004138 + lVar30) = 0;
                        *(undefined8 *)(&DAT_140004140 + lVar30) = 0;
                        (&DAT_140004148)[lVar19 * 6] = 0;
                        memcpy(&DAT_140004120 + lVar30,pcVar29,(size_t)pFVar34);
                        *(long *)(&DAT_140004138 + lVar30) = lVar15;
                        *(long *)(&DAT_140004134 + lVar30) = lVar14;
                        *(long *)(&DAT_14000413c + lVar30) = lVar16;
                        (&DAT_140004148)[lVar19 * 6] = 0;
                        (&DAT_140004130)[lVar19 * 0xc] = lVar13;
                        DAT_140004720 = DAT_140004720 + 1;
                        pvVar31 = local_res18;
                        goto LAB_140001594;
                      }
                    }
                  }
                }
              }
            }
          }
        }
LAB_1400015a5:
        FUN_140001010("ERR task %d\n",(ulonglong)uVar12,pFVar34,_File);
        uVar35 = 2;
        goto LAB_140001cb0;
      }
LAB_140001594:
      if (sVar36 <= uVar33) break;
      sVar20 = (size_t)uVar12;
    } while( true );
  }
  if (DAT_1400067a8 == (LPVOID)0x0) {
    DAT_1400067a8 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_1400067a8 == (LPVOID)0x0) {
      DAT_1400067a0 = (undefined8 *)0x0;
LAB_140001934:
      puts("ERR mem");
      uVar35 = 3;
      goto LAB_140001cb0;
    }
    _DAT_1400067c0 = 1;
  }
  _DAT_140004f24 = 0;
  iVar32 = 0;
  _DAT_140004f44 = 0;
  DAT_1400067a0 = &DAT_1400067a8;
  _DAT_140004f64 = 0;
  _DAT_140004f2c = 0;
  _DAT_140004f4c = 0;
  _DAT_140004f6c = 0;
  _DAT_140004f34 = 0;
  _DAT_140004f54 = 0;
  _DAT_140004f74 = 0;
  _DAT_140004f3c = 0;
  _DAT_140004f5c = 0;
  _DAT_140004f7c = 0;
  DAT_140006788 = 0;
  DAT_140006790 = (FILE *)0x0;
  DAT_140006798 = (FILE *)0x0;
  if (0 < DAT_140004720) {
    do {
      puVar21 = (undefined8 *)malloc(0x20);
      lVar19 = (longlong)iVar32;
      if (puVar21 == (undefined8 *)0x0) {
LAB_14000192f:
        (&DAT_140004148)[lVar19 * 6] = 0;
        goto LAB_140001934;
      }
      puVar21[1] = FUN_140001070;
      puVar21[2] = lVar19;
      *(undefined4 *)(puVar21 + 3) = 0;
      pvVar22 = CreateFiber(0x10000,FUN_140001cf0,puVar21);
      *puVar21 = pvVar22;
      if (pvVar22 == (LPVOID)0x0) {
        free(puVar21);
        goto LAB_14000192f;
      }
      iVar3 = (&DAT_140004130)[lVar19 * 0xc];
      (&DAT_140004148)[lVar19 * 6] = puVar21;
      pFVar34 = (FILE *)((longlong)iVar3 * 4);
      iVar4 = *(int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
      (&DAT_140004724)[(longlong)iVar3 * 0x40 + (longlong)iVar4] = iVar32;
      uVar12 = iVar4 + 1U & 0x8000003f;
      if ((int)uVar12 < 0) {
        uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)((longlong)&pFVar34[0x6aaac51]._base + 4) = uVar12;
      iVar32 = iVar32 + 1;
      piVar1 = (int *)((longlong)&pFVar34[0x6aaac52]._ptr + 4);
      *piVar1 = *piVar1 + 1;
    } while (iVar32 < DAT_140004720);
  }
  uVar35 = 0;
  iVar32 = DAT_140004720;
  uVar2 = _DAT_140004f64;
  uVar6 = _DAT_140004f6c;
  uVar7 = _DAT_140004f74;
  uVar8 = _DAT_140004f7c;
  uVar12 = DAT_140006788;
  pFVar10 = DAT_140006790;
  do {
    while( true ) {
      DAT_140006790 = pFVar10;
      _DAT_140004f64 = uVar2;
      _DAT_140004f6c = uVar6;
      _DAT_140004f74 = uVar7;
      _DAT_140004f7c = uVar8;
      if (iVar32 < 1) goto LAB_140001c4e;
      while ((_DAT_140004f64 = uVar2, _DAT_140004f6c = uVar6, _DAT_140004f74 = uVar7,
             _DAT_140004f7c = uVar8, 0 < (int)uVar12 && (DAT_140004f88 <= DAT_140006790))) {
        iVar3 = DAT_140004f98;
        lVar30 = (longlong)DAT_140004f98;
        uVar12 = uVar12 - 1;
        lVar19 = (longlong)(int)uVar12;
        _File = (FILE *)0x0;
        DAT_140004f88 = (&DAT_140004f88)[lVar19 * 3];
        DAT_140004f90 = (&DAT_140004f90)[lVar19 * 3];
        _DAT_140004f98 = *(undefined8 *)(&DAT_140004f98 + lVar19 * 6);
        DAT_140006788 = uVar12;
        while( true ) {
          uVar5 = (uint)_File;
          iVar4 = uVar5 * 2;
          pFVar34 = _File;
          if ((int)(iVar4 + 1U) < (int)uVar12) {
            bVar37 = (ulonglong)(&DAT_140004fa0)[(longlong)iVar4 * 3] <
                     (&DAT_140004f88)[(longlong)(int)uVar5 * 3];
            if ((FILE *)(&DAT_140004fa0)[(longlong)iVar4 * 3] ==
                (&DAT_140004f88)[(longlong)(int)uVar5 * 3]) {
              bVar37 = (ulonglong)(&DAT_140004fa8)[(longlong)iVar4 * 3] <
                       (ulonglong)(&DAT_140004f90)[(longlong)(int)uVar5 * 3];
            }
            if (bVar37) {
              pFVar34 = (FILE *)(ulonglong)(iVar4 + 1U);
            }
          }
          uVar17 = (uint)pFVar34;
          if ((int)(iVar4 + 2U) < (int)uVar12) {
            bVar37 = (ulonglong)(&DAT_140004fb8)[(longlong)iVar4 * 3] <
                     (&DAT_140004f88)[(longlong)(int)uVar17 * 3];
            if ((FILE *)(&DAT_140004fb8)[(longlong)iVar4 * 3] ==
                (&DAT_140004f88)[(longlong)(int)uVar17 * 3]) {
              bVar37 = (ulonglong)(&DAT_140004fc0)[(longlong)iVar4 * 3] <
                       (ulonglong)(&DAT_140004f90)[(longlong)(int)uVar17 * 3];
            }
            if (bVar37) {
              uVar17 = iVar4 + 2U;
            }
          }
          if (uVar17 == uVar5) break;
          lVar19 = (longlong)(int)uVar5;
          _File = (FILE *)(ulonglong)uVar17;
          lVar26 = (longlong)(int)uVar17;
          uVar6 = (&DAT_140004f90)[lVar26 * 3];
          uVar7 = (&DAT_140004f88)[lVar19 * 3];
          uVar8 = (&DAT_140004f90)[lVar19 * 3];
          uVar2 = *(undefined8 *)(&DAT_140004f98 + lVar19 * 6);
          (&DAT_140004f88)[lVar19 * 3] = (&DAT_140004f88)[lVar26 * 3];
          (&DAT_140004f90)[lVar19 * 3] = uVar6;
          *(undefined8 *)(&DAT_140004f98 + lVar19 * 6) =
               *(undefined8 *)(&DAT_140004f98 + lVar26 * 6);
          (&DAT_140004f88)[lVar26 * 3] = (FILE *)uVar7;
          (&DAT_140004f90)[lVar26 * 3] = uVar8;
          *(undefined8 *)(&DAT_140004f98 + lVar26 * 6) = uVar2;
        }
        pFVar34 = (FILE *)((longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 4);
        iVar4 = *(int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
        (&DAT_140004724)[(longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] =
             iVar3;
        uVar12 = iVar4 + 1U & 0x8000003f;
        if ((int)uVar12 < 0) {
          uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
        }
        *(uint *)((longlong)&pFVar34[0x6aaac51]._base + 4) = uVar12;
        piVar1 = (int *)((longlong)&pFVar34[0x6aaac52]._ptr + 4);
        *piVar1 = *piVar1 + 1;
        uVar2 = _DAT_140004f64;
        uVar6 = _DAT_140004f6c;
        uVar7 = _DAT_140004f74;
        uVar8 = _DAT_140004f7c;
        uVar12 = DAT_140006788;
      }
      DAT_140004f80 = (int)((ulonglong)uVar8 >> 0x20);
      lVar19 = 7;
      if (DAT_140004f80 < 1) break;
LAB_140001a21:
      iVar3 = (&DAT_140004724)[lVar19 * 0x40 + (longlong)(int)(&DAT_140004f24)[lVar19]];
      lVar30 = (longlong)iVar3;
      uVar12 = (&DAT_140004f24)[lVar19] + 1 & 0x8000003f;
      if ((int)uVar12 < 0) {
        uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
      }
      (&DAT_140004f24)[lVar19] = uVar12;
      (&DAT_140004f64)[lVar19] = (&DAT_140004f64)[lVar19] + -1;
      lVar19 = lVar30 * 0x30;
      puVar21 = (undefined8 *)(&DAT_140004148)[lVar30 * 6];
      *(undefined4 *)(&DAT_140004144 + lVar19) = 0;
      SwitchToFiber((LPVOID)*puVar21);
      pFVar34 = DAT_140006798;
      uVar12 = DAT_140006788;
      if (*(int *)(&DAT_140004140 + lVar19) == 0) {
        if (*(int *)(&DAT_140004144 + lVar19) == 0) {
          pFVar34 = (FILE *)((longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 4);
          iVar4 = *(int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
          (&DAT_140004724)[(longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] =
               iVar3;
          uVar12 = iVar4 + 1U & 0x8000003f;
          if ((int)uVar12 < 0) {
            uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
          }
          *(uint *)((longlong)&pFVar34[0x6aaac51]._base + 4) = uVar12;
          piVar1 = (int *)((longlong)&pFVar34[0x6aaac52]._ptr + 4);
          *piVar1 = *piVar1 + 1;
        }
        else {
          _File = (FILE *)(longlong)(int)DAT_140006788;
          DAT_140006798 = (FILE *)((longlong)&DAT_140006798->_ptr + 1);
          DAT_140006788 = DAT_140006788 + 1;
          (&DAT_140004f88)[(longlong)_File * 3] =
               (FILE *)((longlong)&DAT_140006790->_ptr + (longlong)*(int *)(&DAT_14000413c + lVar19)
                       );
          (&DAT_140004f90)[(longlong)_File * 3] = pFVar34;
          (&DAT_140004f98)[(longlong)_File * 6] = iVar3;
          *(undefined4 *)(&DAT_140004f9c + (longlong)_File * 0x18) = local_94;
          while (0 < (int)uVar12) {
            uVar12 = ((int)_File + -1) / 2;
            lVar19 = (longlong)(int)uVar12;
            pFVar34 = (&DAT_140004f88)[lVar19 * 3];
            _File = (FILE *)(((ulonglong)_File & 0xffffffff) * 0x18);
            bVar37 = (FILE *)_File[0x6aaac52]._tmpfname < pFVar34;
            if ((FILE *)_File[0x6aaac52]._tmpfname == pFVar34) {
              bVar37 = _File[0x6aaac53]._ptr < (char *)(&DAT_140004f90)[lVar19 * 3];
            }
            if (!bVar37) break;
            uVar2 = *(undefined8 *)&_File[0x6aaac53]._cnt;
            pcVar29 = _File[0x6aaac52]._tmpfname;
            pcVar23 = _File[0x6aaac53]._ptr;
            pcVar9 = (char *)(&DAT_140004f90)[lVar19 * 3];
            _File[0x6aaac52]._tmpfname = (char *)(&DAT_140004f88)[lVar19 * 3];
            _File[0x6aaac53]._ptr = pcVar9;
            *(undefined8 *)&_File[0x6aaac53]._cnt = *(undefined8 *)(&DAT_140004f98 + lVar19 * 6);
            _File = (FILE *)(ulonglong)uVar12;
            (&DAT_140004f88)[lVar19 * 3] = (FILE *)pcVar29;
            (&DAT_140004f90)[lVar19 * 3] = pcVar23;
            *(undefined8 *)(&DAT_140004f98 + lVar19 * 6) = uVar2;
          }
        }
      }
      else {
        pFVar34 = DAT_140006790;
        FUN_140001010("done %s %llu\n",&DAT_140004120 + lVar19,DAT_140006790,_File);
        iVar32 = iVar32 + -1;
      }
      DAT_140006790 = (FILE *)((longlong)&DAT_140006790->_ptr + 1);
      uVar2 = _DAT_140004f64;
      uVar6 = _DAT_140004f6c;
      uVar7 = _DAT_140004f74;
      uVar8 = _DAT_140004f7c;
      uVar12 = DAT_140006788;
      pFVar10 = DAT_140006790;
    }
    DAT_140004f7c = (int)uVar8;
    lVar19 = 6;
    if (0 < DAT_140004f7c) goto LAB_140001a21;
    DAT_140004f78 = (int)((ulonglong)uVar7 >> 0x20);
    lVar19 = 5;
    if (0 < DAT_140004f78) goto LAB_140001a21;
    DAT_140004f74 = (int)uVar7;
    lVar19 = 4;
    if (0 < DAT_140004f74) goto LAB_140001a21;
    DAT_140004f70 = (int)((ulonglong)uVar6 >> 0x20);
    lVar19 = 3;
    if (0 < DAT_140004f70) goto LAB_140001a21;
    DAT_140004f6c = (int)uVar6;
    lVar19 = 2;
    if (0 < DAT_140004f6c) goto LAB_140001a21;
    DAT_140004f68 = (int)((ulonglong)uVar2 >> 0x20);
    lVar19 = 1;
    if (0 < DAT_140004f68) goto LAB_140001a21;
    DAT_140004f64 = (int)uVar2;
    if (0 < DAT_140004f64) {
      lVar19 = 0;
      goto LAB_140001a21;
    }
    pFVar10 = DAT_140004f88;
  } while (uVar12 != 0);
LAB_140001c4e:
  FUN_140001010("ticks %llu\n",DAT_140006790,pFVar34,_File);
  iVar32 = 0;
  if (0 < DAT_140004720) {
    do {
      lVar19 = (longlong)iVar32;
      puVar21 = (undefined8 *)(&DAT_140004148)[lVar19 * 6];
      if ((puVar21 != (undefined8 *)0x0) && (*(int *)(puVar21 + 3) == 0)) {
        if ((LPVOID)*puVar21 != (LPVOID)0x0) {
          DeleteFiber((LPVOID)*puVar21);
        }
        free(puVar21);
      }
      iVar32 = iVar32 + 1;
      (&DAT_140004148)[lVar19 * 6] = 0;
    } while (iVar32 < DAT_140004720);
  }
LAB_140001cb0:
  free(_Memory);
  return uVar35;
}

// ---- 0x140001CF0 FUN_140001cf0 (size=31) ----

void FUN_140001cf0(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_1400067a8);
  } while( true );
}

// ---- 0x140001D10 FUN_140001d10 (size=182) ----

void FUN_140001d10(void)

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
  uVar5 = FUN_140002280();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002274();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400023b0();
    atexit(FUN_1400023ec);
    uVar7 = FUN_140002278();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002288();
      bVar2 = FUN_1400022c4();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002274);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002274();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002298();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002274();
      uVar5 = thunk_FUN_140002274();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_1400022e0(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001DC8 FUN_140001dc8 (size=16) ----

undefined8 FUN_140001dc8(void)

{
  FUN_1400022a8();
  return 0;
}

// ---- 0x140001DD8 FUN_140001dd8 (size=25) ----

void FUN_140001dd8(void)

{
  ulonglong uVar1;
  
  FUN_140002344();
  uVar1 = FUN_140002274();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001DF4 FUN_140001df4 (size=346) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

ulonglong FUN_140001df4(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  ulonglong uVar6;
  uint *puVar7;
  ulonglong uVar8;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar9;
  
  iVar3 = (int)unaff_RBX;
  uVar4 = FUN_140001fc0(1);
  if ((char)uVar4 == '\0') {
    FUN_1400022e0(7);
  }
  else {
    bVar1 = false;
    uVar9 = 0;
    uVar4 = __scrt_acquire_startup_lock();
    iVar3 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar4);
    if (DAT_1400040a0 != 1) {
      if (DAT_1400040a0 == 0) {
        DAT_1400040a0 = 1;
        iVar3 = _initterm_e(&DAT_140003210,&DAT_140003228);
        if (iVar3 != 0) {
          return 0xff;
        }
        _initterm(&DAT_1400031f8,&DAT_140003208);
        DAT_1400040a0 = 2;
      }
      else {
        bVar1 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar4);
      plVar5 = (longlong *)FUN_1400022d0();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002088((longlong)plVar5), (char)uVar6 != '\0')) {
        (*(code *)*plVar5)(0,2,0,in_R9,uVar9);
      }
      plVar5 = (longlong *)FUN_1400022d8();
      if ((*plVar5 != 0) && (uVar6 = FUN_140002088((longlong)plVar5), (char)uVar6 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar5);
      }
      _get_initial_narrow_environment();
      __p___argv();
      puVar7 = (uint *)__p___argc();
      uVar8 = (ulonglong)*puVar7;
      uVar6 = FUN_140001100();
      iVar3 = (int)uVar6;
      bVar2 = FUN_1400022f0();
      if (bVar2) {
        if (!bVar1) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar8 >> 8),1),'\0');
        return uVar6 & 0xffffffff;
      }
      goto LAB_140001f60;
    }
  }
  FUN_1400022e0(7);
LAB_140001f60:
                    /* WARNING: Subroutine does not return */
  exit(iVar3);
}

// ---- 0x140001F70 entry (size=18) ----

void entry(void)

{
  FUN_1400021c4();
  FUN_140001df4();
  return;
}

// ---- 0x140001F84 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140001fb2:
    uVar4 = (ulonglong)pvVar3 & 0xffffffffffffff00;
  }
  else {
    do {
      pvVar3 = (void *)0x0;
      LOCK();
      bVar2 = DAT_1400040a8 == (void *)0x0;
      pvVar1 = StackBase;
      if (!bVar2) {
        pvVar3 = DAT_1400040a8;
        pvVar1 = DAT_1400040a8;
      }
      DAT_1400040a8 = pvVar1;
      UNLOCK();
      if (bVar2) goto LAB_140001fb2;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140001FC0 FUN_140001fc0 (size=58) ----

longlong FUN_140001fc0(int param_1)

{
  char cVar1;
  uint7 extraout_var;
  uint7 uVar2;
  undefined7 extraout_var_00;
  uint7 extraout_var_01;
  
  if (param_1 == 0) {
    DAT_1400040b0 = 1;
  }
  FUN_140002428();
  cVar1 = FUN_140002298();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002298();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002298();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x140001FFC __scrt_initialize_onexit_tables (size=139) ----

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
  
  if (DAT_1400040b1 == '\0') {
    if (1 < param_1) {
      FUN_1400022e0(5);
      pcVar1 = (code *)swi(3);
      uVar3 = (*pcVar1)();
      return uVar3;
    }
    bVar2 = __scrt_is_ucrt_dll_in_use();
    if (((int)CONCAT71(extraout_var,bVar2) == 0) || (param_1 != 0)) {
      in_RAX = 0xffffffffffffffff;
      DAT_1400040b8 = 0xffffffffffffffff;
      uRam00000001400040c0 = 0xffffffffffffffff;
      _DAT_1400040c8 = 0xffffffffffffffff;
      _DAT_1400040d0 = 0xffffffffffffffff;
      uRam00000001400040d8 = 0xffffffffffffffff;
      _DAT_1400040e0 = 0xffffffffffffffff;
    }
    else {
      in_RAX = _initialize_onexit_table(&DAT_1400040b8);
      if (((int)in_RAX != 0) ||
         (in_RAX = _initialize_onexit_table(&DAT_1400040d0), (int)in_RAX != 0)) {
        return in_RAX & 0xffffffffffffff00;
      }
    }
    DAT_1400040b1 = '\x01';
  }
  return CONCAT71((int7)(in_RAX >> 8),1);
}

// ---- 0x140002088 FUN_140002088 (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002115) */
/* WARNING: Enum "SectionFlags": Some values do not have unique names */

ulonglong FUN_140002088(longlong param_1)

{
  ulonglong uVar1;
  uint7 uVar2;
  IMAGE_SECTION_HEADER *pIVar3;
  
  uVar1 = 0;
  for (pIVar3 = &IMAGE_SECTION_HEADER_1400001f0; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002b8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400020fe;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400020fe:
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

// ---- 0x140002120 __scrt_release_startup_lock (size=36) ----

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
    DAT_1400040a8 = 0;
    UNLOCK();
  }
  return;
}

// ---- 0x140002144 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: Visual Studio 2019 Release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400040b0 == '\0') || (param_2 == '\0')) {
    FUN_140002298();
    FUN_140002298();
  }
  return 1;
}

// ---- 0x140002170 _onexit (size=58) ----

/* Library Function - Single Match
    _onexit
   
   Library: Visual Studio 2019 Release */

_onexit_t __cdecl _onexit(_onexit_t _Func)

{
  int iVar1;
  _onexit_t p_Var2;
  
  if (DAT_1400040b8 == -1) {
    iVar1 = _crt_atexit();
  }
  else {
    iVar1 = _register_onexit_function(&DAT_1400040b8);
  }
  p_Var2 = (_onexit_t)0x0;
  if (iVar1 == 0) {
    p_Var2 = _Func;
  }
  return p_Var2;
}

// ---- 0x1400021AC atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Library: Visual Studio 2019 Release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400021C4 FUN_1400021c4 (size=175) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1400021c4(void)

{
  DWORD DVar1;
  _FILETIME local_res8;
  LARGE_INTEGER local_res10;
  _FILETIME local_18 [2];
  
  if (DAT_140004040 == 0x2b992ddfa232) {
    local_res8.dwLowDateTime = 0;
    local_res8.dwHighDateTime = 0;
    GetSystemTimeAsFileTime(&local_res8);
    local_18[0] = local_res8;
    DVar1 = GetCurrentThreadId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    DVar1 = GetCurrentProcessId();
    local_18[0] = (_FILETIME)((ulonglong)local_18[0] ^ (ulonglong)DVar1);
    QueryPerformanceCounter(&local_res10);
    DAT_140004040 =
         ((ulonglong)local_res10.s.LowPart << 0x20 ^
          CONCAT44(local_res10.s.HighPart,local_res10.s.LowPart) ^ (ulonglong)local_18[0] ^
         (ulonglong)local_18) & 0xffffffffffff;
    if (DAT_140004040 == 0x2b992ddfa232) {
      DAT_140004040 = 0x2b992ddfa233;
    }
  }
  _DAT_140004080 = ~DAT_140004040;
  return;
}

// ---- 0x140002274 FUN_140002274 (size=3) ----

undefined8 FUN_140002274(void)

{
  return 0;
}

// ---- 0x140002278 FUN_140002278 (size=6) ----

undefined8 FUN_140002278(void)

{
  return 1;
}

// ---- 0x140002280 FUN_140002280 (size=6) ----

undefined8 FUN_140002280(void)

{
  return 0x4000;
}

// ---- 0x140002288 FUN_140002288 (size=14) ----

void FUN_140002288(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000228f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400040f0);
  return;
}

// ---- 0x140002298 FUN_140002298 (size=3) ----

undefined1 FUN_140002298(void)

{
  return 1;
}

// ---- 0x14000229C _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x1400022A0 FUN_1400022a0 (size=8) ----

undefined * FUN_1400022a0(void)

{
  return &DAT_140004100;
}

// ---- 0x1400022A8 FUN_1400022a8 (size=27) ----

void FUN_1400022a8(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_1400022a0();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x1400022C4 FUN_1400022c4 (size=12) ----

bool FUN_1400022c4(void)

{
  return DAT_140004004 == 0;
}

// ---- 0x1400022D0 FUN_1400022d0 (size=8) ----

undefined * FUN_1400022d0(void)

{
  return &DAT_1400067d0;
}

// ---- 0x1400022D8 FUN_1400022d8 (size=8) ----

undefined * FUN_1400022d8(void)

{
  return &DAT_1400067c8;
}

// ---- 0x1400022E0 FUN_1400022e0 (size=5) ----

void FUN_1400022e0(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x1400022F0 FUN_1400022f0 (size=82) ----

bool FUN_1400022f0(void)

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

// ---- 0x140002344 FUN_140002344 (size=14) ----

void FUN_140002344(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000234b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002354);
  return;
}

// ---- 0x140002354 FUN_140002354 (size=90) ----

undefined8 FUN_140002354(undefined8 *param_1)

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

// ---- 0x1400023B0 FUN_1400023b0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400023b0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003750; puVar1 < &DAT_140003750; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400023EC FUN_1400023ec (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400023ec(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003760; puVar1 < &DAT_140003760; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002428 FUN_140002428 (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002513) */
/* WARNING: Removing unreachable block (ram,0x000140002503) */
/* WARNING: Removing unreachable block (ram,0x0001400024de) */
/* WARNING: Removing unreachable block (ram,0x000140002462) */
/* WARNING: Removing unreachable block (ram,0x000140002440) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140002428(void)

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
    _DAT_140004010 = 0x8000;
    _DAT_140004018 = 0xffffffffffffffff;
    if ((((uVar8 == 0x106c0) || (uVar8 == 0x20660)) || (uVar8 == 0x20670)) ||
       ((uVar8 - 0x30650 < 0x21 &&
        ((0x100010001U >> ((ulonglong)(uVar8 - 0x30650) & 0x3f) & 1) != 0)))) {
      DAT_14000410c = DAT_14000410c | 1;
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
      DAT_14000410c = DAT_14000410c | 2;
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
  _DAT_140004008 = 1;
  DAT_14000400c = 2;
  uVar7 = DAT_140004020 & 0xfffffffffffffffe;
  if ((uVar5 >> 0x14 & 1) != 0) {
    _DAT_140004008 = 2;
    DAT_14000400c = 6;
    uVar7 = DAT_140004020 & 0xffffffffffffffee;
  }
  DAT_140004020 = uVar7;
  if ((uVar5 >> 0x1b & 1) != 0) {
    if (((uVar5 >> 0x1c & 1) != 0) && (bVar6 = (byte)in_XCR0, (bVar6 & 6) == 6)) {
      _DAT_140004008 = 3;
      uVar5 = DAT_14000400c | 8;
      uVar7 = DAT_140004020;
      if ((uVar11 & 0x20) != 0) {
        _DAT_140004008 = 5;
        uVar5 = DAT_14000400c | 0x28;
        uVar7 = DAT_140004020 & 0xfffffffffffffffd;
        if (((uVar11 & 0xd0030000) == 0xd0030000) && ((bVar6 & 0xe0) == 0xe0)) {
          DAT_14000400c = DAT_14000400c | 0x68;
          _DAT_140004008 = 6;
          uVar5 = DAT_14000400c;
          uVar7 = DAT_140004020 & 0xffffffffffffffd9;
        }
      }
      DAT_140004020 = uVar7;
      DAT_14000400c = uVar5;
      if ((uVar9 >> 0x17 & 1) != 0) {
        DAT_140004020 = DAT_140004020 & 0xfffffffffeffffff;
      }
      if (((uVar10 >> 0x13 & 1) != 0) && ((bVar6 & 0xe0) == 0xe0)) {
        _DAT_140004110 = uVar8 & 0x400ff;
        DAT_140004020 = DAT_140004020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140004110) {
          DAT_140004020 = DAT_140004020 & 0xffffffffffffffbf;
        }
      }
    }
    if (((uVar10 >> 0x15 & 1) != 0) && ((in_XCR0 >> 0x13 & 1) != 0)) {
      DAT_140004020 = DAT_140004020 & 0xffffffffffffff7f;
    }
  }
  return 0;
}

// ---- 0x1400026C4 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140004090 != 0;
}

// ---- 0x140002790 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002790. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x1400027B6 FUN_1400027b6 (size=29) ----

void FUN_1400027b6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x1400027D4 FUN_1400027d4 (size=23) ----

bool FUN_1400027d4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
