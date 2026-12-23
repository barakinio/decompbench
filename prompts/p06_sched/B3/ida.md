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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001010 sub_140001010 (size=85) ----
int sub_140001010(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = _acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return _stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001070 sub_140001070 (size=130) ----
void __fastcall __noreturn sub_140001070(int a1)
{
  char *v1; // rbx
  int v2; // esi
  int v3; // edi
  int v4; // ecx

  v1 = (char *)&unk_140004120 + 48 * a1;
  v2 = *((_DWORD *)v1 + 5);
  if ( v2 > 0 )
  {
    v3 = 0;
    do
    {
      sub_140001010("run %s %d\n", v1, v3++);
      if ( v3 == v2 )
      {
        *((_DWORD *)v1 + 8) = 1;
      }
      else
      {
        v4 = *((_DWORD *)v1 + 6);
        if ( v4 > 0 && v3 % v4 == 0 )
          *((_DWORD *)v1 + 9) = 1;
      }
      SwitchToFiber(*(LPVOID *)qword_1400067A0);
      v2 = *((_DWORD *)v1 + 5);
    }
    while ( v3 < v2 );
  }
  while ( 1 )
    ;
}

// ---- 0x140001100 main (size=3055) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // rsi
  unsigned __int64 v5; // r13
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // rdi
  int v10; // eax
  char *v11; // rbp
  const char *v12; // rbx
  char *v13; // rax
  size_t v15; // rax
  const char *i; // rcx
  char v17; // al
  unsigned __int64 v18; // rcx
  char v19; // al
  __int64 v20; // rcx
  char v21; // al
  char *v22; // rbx
  int v23; // eax
  unsigned int v24; // r12d
  char *v25; // rbx
  int v26; // eax
  int v27; // r15d
  char *v28; // rbx
  int v29; // eax
  unsigned int v30; // r14d
  char *v31; // rbx
  int v32; // eax
  int v33; // ebp
  char *v34; // rsi
  size_t v35; // rax
  __int64 v36; // r8
  char v37; // dl
  unsigned __int8 v38; // dl
  __int64 v39; // rcx
  _OWORD *v40; // rbx
  int v41; // r12d
  int v42; // r11d
  int v43; // edi
  _QWORD *v44; // rbx
  __int64 v45; // r14
  LPVOID Fiber; // rax
  __int64 v47; // rdx
  __int64 v48; // r8
  __int64 v49; // rcx
  int v50; // r15d
  __int64 v51; // r14
  int v52; // r11d
  int v53; // r9d
  int v54; // r8d
  int v55; // eax
  __int64 v56; // rsi
  unsigned __int64 v57; // rdi
  unsigned __int64 v58; // rcx
  int v59; // edx
  bool v60; // cf
  __int64 v61; // rdi
  unsigned __int64 v62; // r10
  __int64 v63; // r8
  int v64; // edx
  unsigned __int64 v65; // rcx
  bool v66; // cf
  __int64 v67; // rcx
  char *v68; // r8
  __int64 v69; // rdx
  __int128 v70; // xmm2
  __int64 v71; // xmm3_8
  __int64 v72; // rdx
  __int64 v73; // r8
  __int64 v74; // rcx
  __int64 v75; // rdx
  __int64 v76; // r8
  __int64 v77; // rcx
  __int64 v78; // rdi
  char *v79; // rbx
  LPVOID *v80; // rcx
  int v81; // r9d
  __int64 v82; // r8
  __int64 v83; // rcx
  __int64 v84; // rdx
  int v85; // r11d
  __int64 v86; // r10
  unsigned __int64 v87; // r8
  __int64 v88; // r9
  int v89; // ecx
  unsigned __int64 v90; // rdx
  bool v91; // cf
  __int64 v92; // xmm3_8
  __int128 v93; // xmm2
  __int64 v94; // rdx
  __int64 v95; // r8
  __int64 v96; // rcx
  int j; // edi
  __int64 v98; // rsi
  __int64 v99; // rbx
  int v100; // [rsp+34h] [rbp-94h]
  __int64 v101; // [rsp+40h] [rbp-88h]
  char *Str; // [rsp+48h] [rbp-80h]
  char *String; // [rsp+50h] [rbp-78h]
  char *v104; // [rsp+58h] [rbp-70h]
  char *v105; // [rsp+60h] [rbp-68h]
  char *v106; // [rsp+68h] [rbp-60h]
  int v107; // [rsp+D0h] [rbp+8h]
  char *Block; // [rsp+D8h] [rbp+10h]
  char *v109; // [rsp+E0h] [rbp+18h]
  char *EndPtr; // [rsp+E8h] [rbp+20h] BYREF

  v3 = 4096;
  v109 = (char *)malloc(0x1000u);
  v4 = v109;
  if ( v109 == nullptr )
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
  v5 = 0;
  do
  {
    if ( v5 == v3 )
    {
      v3 *= 2LL;
      v6 = (char *)realloc(v4, v3);
      if ( v6 == nullptr )
      {
        free(v4);
        goto LABEL_14;
      }
      v4 = v6;
      v109 = v6;
    }
    v7 = _acrt_iob_func(0);
    v8 = fread(&v4[v5], 1u, v3 - v5, v7);
    v5 += v8;
  }
  while ( v8 != 0 );
  if ( v4 == nullptr )
    goto LABEL_14;
  v9 = 0;
  v10 = 0;
  v11 = v4;
  Block = v4;
  if ( v5 != 0 )
  {
    while ( 1 )
    {
      v12 = &v11[v9];
      v107 = v10 + 1;
      if ( v9 < v5 )
      {
        while ( 1 )
        {
          v13 = &v4[v9++];
          if ( *v13 == 10 )
            break;
          if ( v9 >= v5 )
            goto LABEL_16;
        }
        *v13 = 0;
        Block = v11;
        v109 = v4;
      }
LABEL_16:
      v15 = strlen(v12);
      if ( v15 != 0 && v12[v15 - 1] == 13 )
        v12[v15 - 1] = 0;
      for ( i = v12; ; ++i )
      {
        v17 = *i;
        if ( *i != 32 && v17 != 9 )
          break;
      }
      if ( v17 != 0 && v17 != 35 )
        break;
LABEL_75:
      if ( v9 >= v5 )
        goto LABEL_78;
      v10 = v107;
    }
    v18 = 0;
    if ( *v12 != 0 )
    {
      do
      {
        if ( v18 >= 8 )
          break;
        while ( 1 )
        {
          v19 = *v12;
          if ( *v12 != 32 && v19 != 9 )
            break;
          ++v12;
        }
        if ( v19 == 0 )
          break;
        *(&v101 + v18++) = (__int64)v12;
        do
        {
          if ( v19 == 32 )
            break;
          if ( v19 == 9 )
            break;
          v19 = *++v12;
        }
        while ( v19 != 0 );
        if ( *v12 == 0 )
          break;
        *v12++ = 0;
      }
      while ( *v12 != 0 );
      if ( v18 == 6 )
      {
        v20 = 0;
        while ( 1 )
        {
          v21 = *(_BYTE *)(v101 + v20++);
          if ( v21 != aTask[v20 - 1] )
            break;
          if ( v20 == 5 )
          {
            v22 = String;
            EndPtr = nullptr;
            if ( String != nullptr && *String != 0 )
            {
              v23 = strtol(String, &EndPtr, 10);
              v24 = v23;
              if ( EndPtr != v22 && *EndPtr == 0 && v23 != 0x80000000 )
              {
                v25 = v104;
                EndPtr = nullptr;
                if ( v104 != nullptr && *v104 != 0 )
                {
                  v26 = strtol(v104, &EndPtr, 10);
                  v27 = v26;
                  if ( EndPtr != v25 && *EndPtr == 0 && v26 != 0x80000000 )
                  {
                    v28 = v105;
                    EndPtr = nullptr;
                    if ( v105 != nullptr && *v105 != 0 )
                    {
                      v29 = strtol(v105, &EndPtr, 10);
                      v30 = v29;
                      if ( EndPtr != v28 && *EndPtr == 0 && v29 != 0x80000000 )
                      {
                        v31 = v106;
                        EndPtr = nullptr;
                        if ( v106 != nullptr && *v106 != 0 )
                        {
                          v32 = strtol(v106, &EndPtr, 10);
                          v33 = v32;
                          if ( EndPtr != v31 && *EndPtr == 0 && v32 != 0x80000000 )
                          {
                            v34 = Str;
                            v35 = strlen(Str);
                            if ( v35 - 1 <= 0xE )
                            {
                              v36 = 0;
                              while ( 1 )
                              {
                                v37 = Str[v36];
                                if ( (unsigned __int8)(v37 - 97) > 0x19u )
                                {
                                  v38 = v37 - 48;
                                  if ( v38 > 0x2Fu )
                                    break;
                                  v39 = 0x87FFFFFE03FFLL;
                                  if ( !_bittest64(&v39, v38) )
                                    break;
                                }
                                if ( ++v36 >= v35 )
                                {
                                  if ( v24 < 8
                                    && v27 >= 1
                                    && v27 <= 1000
                                    && v30 <= 0x3E8
                                    && v33 >= 1
                                    && v33 <= 1000
                                    && dword_140004720 < 32 )
                                  {
                                    v40 = (_OWORD *)((char *)&unk_140004120 + 48 * dword_140004720);
                                    *v40 = 0;
                                    v40[1] = 0;
                                    v40[2] = 0;
                                    memcpy(v40, v34, v35 + 1);
                                    v4 = v109;
                                    *((_DWORD *)v40 + 6) = v30;
                                    *((_DWORD *)v40 + 5) = v27;
                                    *((_DWORD *)v40 + 7) = v33;
                                    v11 = Block;
                                    *((_QWORD *)v40 + 5) = 0;
                                    *((_DWORD *)v40 + 4) = v24;
                                    ++dword_140004720;
                                    goto LABEL_75;
                                  }
                                  goto LABEL_77;
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
            break;
          }
        }
      }
    }
LABEL_77:
    sub_140001010("ERR task %d\n", v107);
    v41 = 2;
    goto LABEL_138;
  }
LABEL_78:
  if ( lpFiber != nullptr )
    goto LABEL_82;
  lpFiber = ConvertThreadToFiber(nullptr);
  if ( lpFiber != nullptr )
  {
    dword_1400067C0 = 1;
LABEL_82:
    v42 = 0;
    qword_140004F24 = 0;
    v43 = 0;
    qword_140004F44 = 0;
    qword_1400067A0 = (__int64)&lpFiber;
    qword_140004F64 = 0;
    qword_140004F2C = 0;
    qword_140004F4C = 0;
    qword_140004F6C = 0;
    qword_140004F34 = 0;
    qword_140004F54 = 0;
    qword_140004F74 = 0;
    qword_140004F3C = 0;
    qword_140004F5C = 0;
    qword_140004F7C = 0;
    dword_140006788 = 0;
    qword_140006790 = 0;
    qword_140006798 = 0;
    if ( dword_140004720 <= 0 )
      goto LABEL_87;
    do
    {
      v44 = malloc(0x20u);
      v45 = 48LL * v43;
      if ( v44 == nullptr )
        goto LABEL_104;
      v44[1] = sub_140001070;
      v44[2] = v43;
      *((_DWORD *)v44 + 6) = 0;
      Fiber = CreateFiber(0x10000u, StartAddress, v44);
      *v44 = Fiber;
      if ( Fiber == nullptr )
      {
        free(v44);
LABEL_104:
        *(_QWORD *)((char *)&unk_140004120 + v45 + 40) = 0;
        goto LABEL_105;
      }
      v47 = *((int *)&unk_140004120 + 12 * v43 + 4);
      *(_QWORD *)((char *)&unk_140004120 + v45 + 40) = v44;
      Block = v11;
      v48 = 4 * v47;
      v49 = *((int *)&unk_140004120 + v47 + 905);
      *((_DWORD *)&unk_140004120 + 64 * v47 + v49 + 385) = v43;
      *(_DWORD *)((char *)&unk_140004120 + v48 + 3620) = ((int)v49 + 1) % 64;
      ++v43;
      ++*(_DWORD *)((char *)&unk_140004120 + v48 + 3652);
    }
    while ( v43 < dword_140004720 );
    v42 = dword_140006788;
    Block = v11;
LABEL_87:
    v50 = dword_140004720;
    v41 = 0;
    if ( dword_140004720 > 0 )
    {
      while ( 2 )
      {
        if ( v42 > 0 )
        {
          do
          {
            if ( qword_140004F88 > (unsigned __int64)qword_140006790 )
              break;
            v51 = dword_140004F98;
            v52 = v42 - 1;
            v53 = 0;
            dword_140006788 = v52;
            qword_140004F88 = *((_QWORD *)&unk_140004120 + 3 * v52 + 461);
            unk_140004F90 = *(_OWORD *)((char *)&unk_140004120 + 24 * v52 + 3696);
            while ( 1 )
            {
              v54 = 2 * v53;
              v55 = v53;
              if ( 2 * v53 + 1 < v52 )
              {
                v56 = 24LL * v53;
                v57 = *(_QWORD *)((char *)&unk_140004120 + v56 + 3688);
                v58 = *((_QWORD *)&unk_140004120 + 3 * v54 + 464);
                v59 = 0;
                v60 = v58 < v57;
                if ( v58 == v57 )
                  v60 = *((_QWORD *)&unk_140004120 + 3 * v54 + 465) < *(_QWORD *)((char *)&unk_140004120 + v56 + 3696);
                LOBYTE(v59) = v60;
                if ( v59 != 0 )
                  v55 = 2 * v53 + 1;
              }
              if ( 2 * v53 + 2 < v52 )
              {
                v61 = 24LL * v55;
                v62 = *(_QWORD *)((char *)&unk_140004120 + v61 + 3688);
                v63 = 24LL * v54;
                v64 = 0;
                v65 = *(_QWORD *)((char *)&unk_140004120 + v63 + 3736);
                v66 = v65 < v62;
                if ( v65 == v62 )
                  v66 = *(_QWORD *)((char *)&unk_140004120 + v63 + 3744) < *(_QWORD *)((char *)&unk_140004120
                                                                                     + v61
                                                                                     + 3696);
                LOBYTE(v64) = v66;
                if ( v64 != 0 )
                  v55 = 2 * v53 + 2;
              }
              if ( v55 == v53 )
                break;
              v67 = v53;
              v53 = v55;
              v68 = (char *)&unk_140004120 + 24 * v67;
              v69 = 3LL * v55;
              v70 = *(_OWORD *)(v68 + 3688);
              v71 = *((_QWORD *)v68 + 463);
              *(_OWORD *)(v68 + 3688) = *(_OWORD *)((char *)&unk_140004120 + 24 * v55 + 3688);
              *((_QWORD *)v68 + 463) = *((_QWORD *)&unk_140004120 + 3 * v55 + 463);
              *(_OWORD *)((char *)&unk_140004120 + 8 * v69 + 3688) = v70;
              *((_QWORD *)&unk_140004120 + v69 + 463) = v71;
            }
            v72 = *((int *)&unk_140004120 + 12 * v51 + 4);
            v73 = 4 * v72;
            v74 = *((int *)&unk_140004120 + v72 + 905);
            *((_DWORD *)&unk_140004120 + 64 * v72 + v74 + 385) = v51;
            *(_DWORD *)((char *)&unk_140004120 + v73 + 3620) = ((int)v74 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_140004120 + v73 + 3652);
            v42 = dword_140006788;
          }
          while ( dword_140006788 > 0 );
          v11 = Block;
        }
        v75 = 7;
        if ( SHIDWORD(qword_140004F7C) > 0
          || (v75 = 6, (int)qword_140004F7C > 0)
          || (v75 = 5, SHIDWORD(qword_140004F74) > 0)
          || (v75 = 4, (int)qword_140004F74 > 0)
          || (v75 = 3, SHIDWORD(qword_140004F6C) > 0)
          || (v75 = 2, (int)qword_140004F6C > 0)
          || (v75 = 1, SHIDWORD(qword_140004F64) > 0) )
        {
LABEL_117:
          v76 = 4 * v75;
          v77 = *((int *)&unk_140004120 + v75 + 897);
          v78 = *((int *)&unk_140004120 + 64 * v75 + v77 + 385);
          *(_DWORD *)((char *)&unk_140004120 + v76 + 3588) = ((int)v77 + 1) % 64;
          --*(_DWORD *)((char *)&unk_140004120 + v76 + 3652);
          v79 = (char *)&unk_140004120 + 48 * v78;
          v80 = *((LPVOID **)v79 + 5);
          *((_DWORD *)v79 + 9) = 0;
          SwitchToFiber(*v80);
          if ( *((_DWORD *)v79 + 8) != 0 )
          {
            sub_140001010("done %s %llu\n", (const char *)&unk_140004120 + 48 * v78, qword_140006790);
            --v50;
          }
          else if ( *((_DWORD *)v79 + 9) != 0 )
          {
            v81 = dword_140006788;
            v82 = qword_140006798;
            v83 = 3LL * dword_140006788;
            ++qword_140006798;
            v84 = qword_140006790 + *((int *)v79 + 7);
            ++dword_140006788;
            *((_QWORD *)&unk_140004120 + v83 + 461) = v84;
            *((_QWORD *)&unk_140004120 + v83 + 462) = v82;
            *((_DWORD *)&unk_140004120 + 2 * v83 + 926) = v78;
            *((_DWORD *)&unk_140004120 + 2 * v83 + 927) = v100;
            if ( v81 > 0 )
            {
              do
              {
                v85 = (v81 - 1) / 2;
                v86 = 24LL * v85;
                v87 = *(_QWORD *)((char *)&unk_140004120 + v86 + 3688);
                v88 = 24LL * (unsigned int)v81;
                v89 = 0;
                v90 = *(_QWORD *)((char *)&unk_140004120 + v88 + 3688);
                v91 = v90 < v87;
                if ( v90 == v87 )
                  v91 = *(_QWORD *)((char *)&unk_140004120 + v88 + 3696) < *(_QWORD *)((char *)&unk_140004120
                                                                                     + v86
                                                                                     + 3696);
                LOBYTE(v89) = v91;
                if ( v89 == 0 )
                  break;
                v92 = *(_QWORD *)((char *)&unk_140004120 + v88 + 3704);
                v93 = *(_OWORD *)((char *)&unk_140004120 + v88 + 3688);
                *(_OWORD *)((char *)&unk_140004120 + v88 + 3688) = *(_OWORD *)((char *)&unk_140004120 + v86 + 3688);
                *(_QWORD *)((char *)&unk_140004120 + v88 + 3704) = *(_QWORD *)((char *)&unk_140004120 + v86 + 3704);
                v81 = v85;
                *(_OWORD *)((char *)&unk_140004120 + v86 + 3688) = v93;
                *(_QWORD *)((char *)&unk_140004120 + v86 + 3704) = v92;
              }
              while ( v85 > 0 );
            }
          }
          else
          {
            v94 = *((int *)v79 + 4);
            v95 = 4 * v94;
            v96 = *((int *)&unk_140004120 + v94 + 905);
            *((_DWORD *)&unk_140004120 + 64 * v94 + v96 + 385) = v78;
            *(_DWORD *)((char *)&unk_140004120 + v95 + 3620) = ((int)v96 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_140004120 + v95 + 3652);
          }
          ++qword_140006790;
          v42 = dword_140006788;
        }
        else
        {
          if ( (int)qword_140004F64 > 0 )
          {
            v75 = 0;
            goto LABEL_117;
          }
          Block = v11;
          if ( v42 == 0 )
            break;
          qword_140006790 = qword_140004F88;
          Block = v11;
        }
        if ( v50 <= 0 )
          break;
        continue;
      }
    }
    sub_140001010("ticks %llu\n", qword_140006790);
    for ( j = 0; j < dword_140004720; *((_QWORD *)&unk_140004120 + v98 + 5) = 0 )
    {
      v98 = 6LL * j;
      v99 = *((_QWORD *)&unk_140004120 + 6 * j + 5);
      if ( v99 != 0 && *(_DWORD *)(v99 + 24) == 0 )
      {
        if ( *(_QWORD *)v99 != 0 )
          DeleteFiber(*(LPVOID *)v99);
        free((void *)v99);
      }
      ++j;
    }
    goto LABEL_138;
  }
  qword_1400067A0 = 0;
LABEL_105:
  puts("ERR mem");
  v41 = 3;
LABEL_138:
  free(Block);
  return v41;
}

// ---- 0x140001CF0 StartAddress (size=31) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

// ---- 0x14000229C _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x1400022E4 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140002790 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x1400027B0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
