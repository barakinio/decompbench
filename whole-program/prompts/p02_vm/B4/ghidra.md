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

- Program: `p02_vm`
- Variant: `B4`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p02_vm / B4

## File
- binary: `p02_vm.exe`
- sha256: `c046deab30209de5fdb94ac23d46662f56bf1ef210ab6cadcae3886593a1921d`
- size: 14848 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x2200 (VA 0x140002200)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0xC160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: no

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1B4C | 0x1C00 | 6.120 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x12D0 | 0x1400 | 3.925 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x110 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x174 | 0x200 | 2.881 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x6C | 0x200 | 1.518 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (7): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (5): `strchr`, `__C_specific_handler`, `__current_exception`, `__current_exception_context`, `memcpy`
- **api-ms-win-crt-string-l1-1-0.dll** (5): `isalnum`, `strcmp`, `strcpy`, `strlen`, `isalpha`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoull`
- **api-ms-win-crt-stdio-l1-1-0.dll** (9): `_set_fmode`, `fread`, `fwrite`, `_fileno`, `_setmode`, `__acrt_iob_func`, `__stdio_common_vfprintf`, `puts`, `__p__commode`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `free`, `malloc`, `_set_new_mode`
- **api-ms-win-crt-runtime-l1-1-0.dll** (18): `_crt_atexit`, `_seh_filter_exe`, `_set_app_type`, `_configure_narrow_argv`, `terminate`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_register_onexit_function`, `__p___argc`, `_initialize_narrow_environment`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `__p___argv`, `_initialize_onexit_table`
- **api-ms-win-crt-math-l1-1-0.dll** (1): `__setusermatherr`
- **api-ms-win-crt-locale-l1-1-0.dll** (1): `_configthreadlocale`

## Exports

(none)

## Load config / hardening

- Load config directory: present (size 0x140)
- Security cookie (/GS): present (VA 0x140005000)
- CFG GuardFlags: 0x00017500 (CF_INSTRUMENTED, CF_FUNCTION_TABLE_PRESENT, PROTECT_DELAYLOAD_IAT, DELAYLOAD_IAT_IN_ITS_OWN_SECTION, CF_EXPORT_SUPPRESSION_INFO_PRESENT, CF_LONGJUMP_TABLE_PRESENT)
- CFG function table: present (VA 0x140003270, count 10)
- CFG check function pointer: present

## TLS

- TLS directory: absent

## Resources

(none)

## Strings

175 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003000 | .rdata | ascii | `X>` |
| 0x140003008 | .rdata | ascii | `r>` |
| 0x140003050 | .rdata | ascii | `0?` |
| 0x140003058 | .rdata | ascii | `F?` |
| 0x140003098 | .rdata | ascii | `NA` |
| 0x1400030A8 | .rdata | ascii | `8A` |
| 0x1400030B8 | .rdata | ascii | `0@` |
| 0x1400030D8 | .rdata | ascii | ` @` |
| 0x1400030E0 | .rdata | ascii | `D@` |
| 0x140003128 | .rdata | ascii | `^@` |
| 0x140003150 | .rdata | ascii | `nA` |
| 0x1400031A0 | .rdata | ascii | `^A` |
| 0x1400031D0 | .rdata | ascii | `v?` |
| 0x1400031E0 | .rdata | ascii | `@%` |
| 0x1400031E8 | .rdata | ascii | `@%` |
| 0x140003220 | .rdata | ascii | `\` ` |
| 0x140003240 | .rdata | ascii | `P ` |
| 0x140003278 | .rdata | ascii | `P ` |
| 0x14000327C | .rdata | ascii | `\` ` |
| 0x140003288 | .rdata | ascii | `@%` |
| 0x1400032B0 | .rdata | ascii | `halt` |
| 0x1400032B8 | .rdata | ascii | `push` |
| 0x1400032C0 | .rdata | ascii | `push16` |
| 0x1400032C8 | .rdata | ascii | `dup` |
| 0x1400032CC | .rdata | ascii | `drop` |
| 0x1400032D4 | .rdata | ascii | `add` |
| 0x1400032D8 | .rdata | ascii | `sub` |
| 0x1400032DC | .rdata | ascii | `mul` |
| 0x1400032E0 | .rdata | ascii | `div` |
| 0x1400032E4 | .rdata | ascii | `mod` |
| 0x1400032E8 | .rdata | ascii | `neg` |
| 0x1400032EC | .rdata | ascii | `and` |
| 0x1400032F0 | .rdata | ascii | `or` |
| 0x1400032F4 | .rdata | ascii | `xor` |
| 0x1400032F8 | .rdata | ascii | `shl` |
| 0x1400032FC | .rdata | ascii | `shr` |
| 0x140003300 | .rdata | ascii | `not` |
| 0x140003304 | .rdata | ascii | `lt` |
| 0x140003308 | .rdata | ascii | `eq` |
| 0x14000330C | .rdata | ascii | `jmp` |
| 0x140003310 | .rdata | ascii | `jz` |
| 0x140003314 | .rdata | ascii | `jnz` |
| 0x140003318 | .rdata | ascii | `load` |
| 0x140003320 | .rdata | ascii | `store` |
| 0x140003328 | .rdata | ascii | `print` |
| 0x140003330 | .rdata | ascii | `call` |
| 0x140003338 | .rdata | ascii | `ret` |
| 0x14000333C | .rdata | ascii | `swap` |
| 0x140003344 | .rdata | ascii | `over` |
| 0x14000334C | .rdata | ascii | `rot` |
| 0x1400034C0 | .rdata | ascii | ` 3` |
| 0x1400034D0 | .rdata | ascii | `(3` |
| 0x1400034E0 | .rdata | ascii | `03` |
| 0x1400034F0 | .rdata | ascii | `83` |
| 0x140003500 | .rdata | ascii | `<3` |
| 0x140003510 | .rdata | ascii | `D3` |
| 0x140003520 | .rdata | ascii | `L3` |
| 0x140003530 | .rdata | ascii | `%llu` |
| 0x140003538 | .rdata | ascii | `asm` |
| 0x140003540 | .rdata | ascii | `ERR mem` |
| 0x140003548 | .rdata | ascii | `ERR big` |
| 0x140003550 | .rdata | ascii | `ERR asm %d` |
| 0x14000355C | .rdata | ascii | `run` |
| 0x140003560 | .rdata | ascii | `ERR op` |
| 0x140003568 | .rdata | ascii | `ERR ip` |
| 0x140003570 | .rdata | ascii | `ERR stack` |
| 0x140003580 | .rdata | ascii | `ERR div` |
| 0x140003588 | .rdata | ascii | `ERR call` |
| 0x140003598 | .rdata | ascii | `ERR local` |
| 0x1400035A8 | .rdata | ascii | `ERR usage` |
| 0x140003640 | .rdata | ascii | `p2` |
| 0x140003798 | .rdata | ascii | `!"` |
| 0x14000379C | .rdata | ascii | `7"` |
| 0x1400037A4 | .rdata | ascii | `5(` |
| 0x1400037A8 | .rdata | ascii | `D(` |
| 0x1400037B4 | .rdata | ascii | `K)` |
| 0x1400037C8 | .rdata | ascii | `,*` |
| 0x140003AEB | .rdata | ascii | `P,*` |
| 0x140003B64 | .rdata | ascii | `4+` |
| 0x140003BAC | .rdata | ascii | `x<` |
| 0x140003BCC | .rdata | ascii | `d?` |
| 0x140003BD0 | .rdata | ascii | `@0` |
| 0x140003BD4 | .rdata | ascii | `(>` |
| 0x140003BF8 | .rdata | ascii | `p0` |
| 0x140003C0C | .rdata | ascii | `\`1` |
| 0x140003C1C | .rdata | ascii | `$B` |
| 0x140003C24 | .rdata | ascii | `@=` |
| 0x140003C30 | .rdata | ascii | `DB` |
| 0x140003C38 | .rdata | ascii | `0=` |
| 0x140003C44 | .rdata | ascii | `fB` |
| 0x140003C4C | .rdata | ascii | ` =` |
| 0x140003C78 | .rdata | ascii | `X>` |
| 0x140003C80 | .rdata | ascii | `r>` |
| 0x140003CC8 | .rdata | ascii | `0?` |
| 0x140003CD0 | .rdata | ascii | `F?` |
| 0x140003D10 | .rdata | ascii | `NA` |
| 0x140003D20 | .rdata | ascii | `8A` |
| 0x140003D30 | .rdata | ascii | `0@` |
| 0x140003D50 | .rdata | ascii | ` @` |
| 0x140003D58 | .rdata | ascii | `D@` |
| 0x140003DA0 | .rdata | ascii | `^@` |
| 0x140003DC8 | .rdata | ascii | `nA` |
| 0x140003E18 | .rdata | ascii | `^A` |
| 0x140003E48 | .rdata | ascii | `v?` |
| 0x140003E5A | .rdata | ascii | `QueryPerformanceCounter` |
| 0x140003E74 | .rdata | ascii | `GetCurrentProcessId` |
| 0x140003E8A | .rdata | ascii | `GetCurrentThreadId` |
| 0x140003EA0 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140003EBA | .rdata | ascii | `InitializeSListHead` |
| 0x140003ED0 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140003EEE | .rdata | ascii | `GetModuleHandleW` |
| 0x140003F00 | .rdata | ascii | `KERNEL32.dll` |
| 0x140003F10 | .rdata | ascii | `strchr` |
| 0x140003F1A | .rdata | ascii | `__C_specific_handler` |
| 0x140003F32 | .rdata | ascii | `__current_exception` |
| 0x140003F48 | .rdata | ascii | `__current_exception_context` |
| 0x140003F64 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x140003F78 | .rdata | ascii | `isalpha` |
| 0x140003F7E | .rdata | utf16 | `ad` |
| 0x140003F82 | .rdata | ascii | `isalnum` |
| 0x140003F88 | .rdata | utf16 | `me` |
| 0x140003F8C | .rdata | ascii | `strtoull` |
| 0x140003F98 | .rdata | ascii | `__acrt_iob_func` |
| 0x140003FAA | .rdata | ascii | `realloc` |
| 0x140003FB4 | .rdata | ascii | `puts` |
| 0x140003FBC | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x140003FD2 | .rdata | utf16 | `fW` |
| 0x140003FD6 | .rdata | ascii | `_setmode` |
| 0x140003FE2 | .rdata | ascii | `_fileno` |
| 0x140003FEC | .rdata | ascii | `fwrite` |
| 0x140003FF6 | .rdata | ascii | `free` |
| 0x140003FFE | .rdata | ascii | `fread` |
| 0x140004006 | .rdata | ascii | `malloc` |
| 0x140004010 | .rdata | ascii | `_seh_filter_exe` |
| 0x14000401E | .rdata | utf16 | `eB` |
| 0x140004022 | .rdata | ascii | `_set_app_type` |
| 0x140004032 | .rdata | ascii | `__setusermatherr` |
| 0x140004046 | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004060 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x140004082 | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x1400040A0 | .rdata | utf16 | `t6` |
| 0x1400040A4 | .rdata | ascii | `_initterm` |
| 0x1400040AC | .rdata | utf16 | `m7` |
| 0x1400040B0 | .rdata | ascii | `_initterm_e` |
| 0x1400040BA | .rdata | utf16 | `eU` |
| 0x1400040BE | .rdata | ascii | `exit` |
| 0x1400040C6 | .rdata | ascii | `_exit` |
| 0x1400040CA | .rdata | utf16 | `tT` |
| 0x1400040CE | .rdata | ascii | `_set_fmode` |
| 0x1400040DC | .rdata | ascii | `__p___argc` |
| 0x1400040EA | .rdata | ascii | `__p___argv` |
| 0x1400040F8 | .rdata | ascii | `_cexit` |
| 0x140004102 | .rdata | ascii | `_c_exit` |
| 0x140004108 | .rdata | utf16 | `t=` |
| 0x14000410C | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x14000413A | .rdata | ascii | `_configthreadlocale` |
| 0x140004150 | .rdata | ascii | `_set_new_mode` |
| 0x140004160 | .rdata | ascii | `__p__commode` |
| 0x140004170 | .rdata | ascii | `_initialize_onexit_table` |
| 0x14000418C | .rdata | ascii | `_register_onexit_function` |
| 0x1400041A8 | .rdata | ascii | `_crt_atexit` |
| 0x1400041B2 | .rdata | utf16 | `tg` |
| 0x1400041B6 | .rdata | ascii | `terminate` |
| 0x1400041C0 | .rdata | ascii | `api-ms-win-crt-string-l1-1-0.dll` |
| 0x1400041E2 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x140004204 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x140004224 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004244 | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x140004266 | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x140004286 | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x1400042AA | .rdata | ascii | `strcmp` |
| 0x1400042B4 | .rdata | ascii | `strcpy` |
| 0x1400042BE | .rdata | ascii | `strlen` |
| 0x1400042C8 | .rdata | ascii | `memcpy` |
| 0x140005041 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  583e0000 00000000 723e0000 00000000
140003010  883e0000 00000000 9e3e0000 00000000
140003020  b83e0000 00000000 ce3e0000 00000000
140003030  ec3e0000 00000000 00000000 00000000
140003040  0e3f0000 00000000 183f0000 00000000
140003050  303f0000 00000000 463f0000 00000000
140003060  c6420000 00000000 00000000 00000000
140003070  8a3f0000 00000000 00000000 00000000
140003080  a83f0000 00000000 f43f0000 00000000
140003090  04400000 00000000 4e410000 00000000
1400030A0  00000000 00000000 38410000 00000000
1400030B0  00000000 00000000 30400000 00000000
1400030C0  00000000 00000000 a6410000 00000000
1400030D0  0e400000 00000000 20400000 00000000
1400030E0  44400000 00000000 b4410000 00000000
1400030F0  80400000 00000000 a2400000 00000000
140003100  ae400000 00000000 bc400000 00000000
140003110  c4400000 00000000 8a410000 00000000
140003120  da400000 00000000 5e400000 00000000
140003130  f6400000 00000000 00410000 00000000
140003140  0a410000 00000000 e8400000 00000000
140003150  6e410000 00000000 00000000 00000000
140003160  cc400000 00000000 fc3f0000 00000000
140003170  ea3f0000 00000000 e03f0000 00000000
140003180  d43f0000 00000000 963f0000 00000000
140003190  ba3f0000 00000000 b23f0000 00000000
1400031A0  5e410000 00000000 00000000 00000000
1400031B0  803f0000 00000000 a8420000 00000000
1400031C0  b2420000 00000000 bc420000 00000000
1400031D0  763f0000 00000000 00000000 00000000
1400031E0  40250040 01000000 40250040 01000000
1400031F0  f02a0040 01000000 102b0040 01000000
140003200  102b0040 01000000 00000000 00000000
140003210  d02a0040 01000000 00000000 00000000
140003220  60200040 01000000 00000000 00000000
140003230  00000000 00000000 901f0040 01000000
140003240  50200040 01000000 00000000 00000000
140003250  00000000 00000000 00000000 00000000
140003260  00000000 00000000 00000000 00000000
140003270  801f0000 901f0000 50200000 60200000
140003280  00220000 10250000 40250000 00260000
140003290  a0260000 d02a0000 00000000 00000000
1400032A0  ffffffff ffffffff ffffffff ffffffff
1400032B0  68616c74 00000000 70757368 00000000
1400032C0  70757368 31360000 64757000 64726f70
1400032D0  00000000 61646400 73756200 6d756c00
1400032E0  64697600 6d6f6400 6e656700 616e6400
1400032F0  6f720000 786f7200 73686c00 73687200
140003300  6e6f7400 6c740000 65710000 6a6d7000
140003310  6a7a0000 6a6e7a00 6c6f6164 00000000
140003320  73746f72 65000000 7072696e 74000000
140003330  63616c6c 00000000 72657400 73776170
140003340  00000000 6f766572 00000000 726f7400
140003350  b0320040 01000000 00000000 00000000
140003360  b8320040 01000000 01000000 01000000
140003370  c0320040 01000000 02000000 02000000
140003380  c8320040 01000000 03000000 00000000
140003390  cc320040 01000000 04000000 00000000
1400033A0  d4320040 01000000 05000000 00000000
1400033B0  d8320040 01000000 06000000 00000000
1400033C0  dc320040 01000000 07000000 00000000
1400033D0  e0320040 01000000 08000000 00000000
1400033E0  e4320040 01000000 09000000 00000000
1400033F0  e8320040 01000000 0a000000 00000000
140003400  ec320040 01000000 0b000000 00000000
140003410  f0320040 01000000 0c000000 00000000
140003420  f4320040 01000000 0d000000 00000000
140003430  f8320040 01000000 0e000000 00000000
140003440  fc320040 01000000 0f000000 00000000
140003450  00330040 01000000 10000000 00000000
140003460  04330040 01000000 11000000 00000000
140003470  08330040 01000000 12000000 00000000
140003480  0c330040 01000000 13000000 03000000
140003490  10330040 01000000 14000000 03000000
1400034A0  14330040 01000000 15000000 03000000
1400034B0  18330040 01000000 16000000 01000000
1400034C0  20330040 01000000 17000000 01000000
1400034D0  28330040 01000000 18000000 00000000
1400034E0  30330040 01000000 19000000 03000000
1400034F0  38330040 01000000 1a000000 00000000
140003500  3c330040 01000000 1b000000 00000000
140003510  44330040 01000000 1c000000 00000000
140003520  4c330040 01000000 1d000000 00000000
140003530  256c6c75 0a000000 61736d00 00000000
140003540  45525220 6d656d00 45525220 62696700
140003550  45525220 61736d20 25640a00 72756e00
140003560  45525220 6f700000 45525220 69700000
140003570  45525220 73746163 6b000000 00000000
140003580  45525220 64697600 45525220 63616c6c
140003590  00000000 00000000 45525220 6c6f6361
1400035A0  6c000000 00000000 45525220 75736167
1400035B0  65000000 00000000 00000000 00000000
1400035C0  40010000 00000000 00000000 00000000
1400035D0  00000000 00000000 00000000 00000000
1400035E0  00000000 00000000 00000000 00000000
1400035F0  00000000 00000000 00000000 00000000
140003600  00000000 00000000 00000000 00000000
140003610  00000000 00000000 00500040 01000000
140003620  00000000 00000000 00000000 00000000
140003630  e0310040 01000000 f0310040 01000000
140003640  70320040 01000000 0a000000 00000000
140003650  00750100 00000000 00000000 00000000
140003660  00000000 00000000 00000000 00000000
140003670  00000000 00000000 00000000 00000000
140003680  00000000 00000000 00000000 00000000
140003690  00000000 00000000 00000000 00000000
1400036A0  00000000 00000000 00000000 00000000
1400036B0  00000000 00000000 00000000 00000000
1400036C0  80370040 01000000 00000000 00000000
1400036D0  00000000 00000000 e8310040 01000000
1400036E0  f8310040 01000000 00320040 01000000
1400036F0  08320040 01000000 10320040 01000000
140003700  00000000 00000000 00000000 00000000
140003710  00000000 00000000 00000000 00000000
140003720  00000000 00000000 00000000 00000000
140003730  00000000 00000000 00000000 00000000
140003740  00000000 00000000 00000000 00000000
140003750  00000000 00000000 00000000 00000000
140003760  00000000 00000000 00000000 00000000
140003770  00000000 00000000 00000000 00000000
140003780  18000000 03800380 98370000 20000000
140003790  b8370000 20000000 21220000 37220000
1400037A0  c7230000 35280000 44280000 a6280000
1400037B0  f6280000 4b290000 00100000 500f0000
1400037C0  801f0000 100a0000 2c2a0000 83000000
1400037D0  162b0000 36000000 00000000 00000000
1400037E0  00000000 00000000 00000000 00000000
1400037F0  00000000 00000000 00000000 00000000
140003800  00000000 00000000 00000000 00000000
140003810  00000000 00000000 00000000 00000000
140003820  00000000 00000000 00000000 00000000
140003830  00000000 00000000 00000000 00000000
140003840  00000000 00000000 00000000 00000000
140003850  00000000 00000000 00000000 00000000
140003860  00000000 00000000 00000000 00000000
140003870  00000000 00000000 00000000 00000000
140003880  00000000 00000000 00000000 00000000
140003890  00000000 00000000 00000000 00000000
1400038A0  00000000 00000000 00000000 00000000
1400038B0  00000000 00000000 00000000 00000000
1400038C0  00000000 00000000 00000000 00000000
1400038D0  00000000 00000000 00000000 00000000
1400038E0  00000000 00000000 00000000 00000000
1400038F0  00000000 00000000 00000000 00000000
140003900  00000000 00000000 00000000 00000000
140003910  00000000 00000000 00000000 00000000
140003920  00000000 00000000 00000000 00000000
140003930  00000000 00000000 00000000 00000000
140003940  00000000 00000000 00000000 00000000
140003950  00000000 00000000 00000000 00000000
140003960  00000000 00000000 00000000 00000000
140003970  00000000 00000000 00000000 00000000
140003980  00000000 00000000 00000000 00000000
140003990  00000000 00000000 00000000 00000000
1400039A0  00000000 00000000 00000000 00000000
1400039B0  00000000 00000000 00000000 00000000
1400039C0  00000000 00000000 00000000 00000000
1400039D0  00000000 00000000 00000000 00000000
1400039E0  00000000 00000000 00000000 00000000
1400039F0  00000000 00000000 00000000 00000000
140003A00  00000000 00000000 00000000 00000000
140003A10  00000000 00000000 00000000 00000000
140003A20  00000000 00000000 00000000 00000000
140003A30  00000000 00000000 00000000 00000000
140003A40  00000000 00000000 00000000 00000000
140003A50  00000000 00000000 00000000 00000000
140003A60  00000000 00000000 00000000 00000000
140003A70  00000000 00000000 00000000 00000000
140003A80  00000000 00000000 00000000 00000000
140003A90  011b0400 1b521770 16601530 01100600
140003AA0  10740800 10340700 10320ce0 21050200
140003AB0  05640600 70100000 a9100000 9c3a0000
140003AC0  21000200 00640600 70100000 a9100000
140003AD0  9c3a0000 192d0a00 1c01af01 0df00be0
140003AE0  09d007c0 05700460 03300250 2c2a0000
140003AF0  600d0000 00000000 01000000 01060200
140003B00  06320230 01040100 04420000 090f0600
140003B10  0f640900 0f340800 0f520b70 90290000
140003B20  02000000 a5200000 aa210000 162b0000
140003B30  aa210000 de210000 f0210000 162b0000
140003B40  aa210000 01060200 06320250 09040100
140003B50  04220000 90290000 01000000 1f230000
140003B60  a9230000 342b0000 a9230000 01020100
140003B70  02500000 010d0400 0d340a00 0d520650
140003B80  010a0400 0a340600 0a320670 01140800
140003B90  14640700 14540600 14340500 14121070
140003BA0  01000000 00000000 01000000 783c0000
140003BB0  00000000 00000000 003f0000 00300000
140003BC0  b83c0000 00000000 00000000 643f0000
140003BD0  40300000 283e0000 00000000 00000000
140003BE0  c0410000 b0310000 e83c0000 00000000
140003BF0  00000000 e2410000 70300000 d83d0000
140003C00  00000000 00000000 04420000 60310000
140003C10  f83c0000 00000000 00000000 24420000
140003C20  80300000 403d0000 00000000 00000000
140003C30  44420000 c8300000 303d0000 00000000
140003C40  00000000 66420000 b8300000 203d0000
140003C50  00000000 00000000 86420000 a8300000
140003C60  00000000 00000000 00000000 00000000
140003C70  00000000 00000000 583e0000 00000000
140003C80  723e0000 00000000 883e0000 00000000
140003C90  9e3e0000 00000000 b83e0000 00000000
140003CA0  ce3e0000 00000000 ec3e0000 00000000
140003CB0  00000000 00000000 0e3f0000 00000000
140003CC0  183f0000 00000000 303f0000 00000000
140003CD0  463f0000 00000000 c6420000 00000000
140003CE0  00000000 00000000 8a3f0000 00000000
140003CF0  00000000 00000000 a83f0000 00000000
140003D00  f43f0000 00000000 04400000 00000000
140003D10  4e410000 00000000 00000000 00000000
140003D20  38410000 00000000 00000000 00000000
140003D30  30400000 00000000 00000000 00000000
140003D40  a6410000 00000000 0e400000 00000000
140003D50  20400000 00000000 44400000 00000000
140003D60  b4410000 00000000 80400000 00000000
140003D70  a2400000 00000000 ae400000 00000000
140003D80  bc400000 00000000 c4400000 00000000
140003D90  8a410000 00000000 da400000 00000000
140003DA0  5e400000 00000000 f6400000 00000000
140003DB0  00410000 00000000 0a410000 00000000
140003DC0  e8400000 00000000 6e410000 00000000
140003DD0  00000000 00000000 cc400000 00000000
140003DE0  fc3f0000 00000000 ea3f0000 00000000
140003DF0  e03f0000 00000000 d43f0000 00000000
140003E00  963f0000 00000000 ba3f0000 00000000
140003E10  b23f0000 00000000 5e410000 00000000
140003E20  00000000 00000000 803f0000 00000000
140003E30  a8420000 00000000 b2420000 00000000
140003E40  bc420000 00000000 763f0000 00000000
140003E50  00000000 00000000 80045175 65727950
140003E60  6572666f 726d616e 6365436f 756e7465
140003E70  72004102 47657443 75727265 6e745072
140003E80  6f636573 73496400 45024765 74437572
140003E90  72656e74 54687265 61644964 00001903
140003EA0  47657453 79737465 6d54696d 65417346
140003EB0  696c6554 696d6500 9903496e 69746961
140003EC0  6c697a65 534c6973 74486561 6400b705
140003ED0  53657455 6e68616e 646c6564 45786365
140003EE0  7074696f 6e46696c 74657200 a4024765
140003EF0  744d6f64 756c6548 616e646c 65570000
140003F00  4b45524e 454c3332 2e646c6c 00004000
140003F10  73747263 68720000 08005f5f 435f7370
140003F20  65636966 69635f68 616e646c 65720000
140003F30  1b005f5f 63757272 656e745f 65786365
140003F40  7074696f 6e001c00 5f5f6375 7272656e
140003F50  745f6578 63657074 696f6e5f 636f6e74
140003F60  65787400 56435255 4e54494d 45313430
140003F70  2e646c6c 00006500 6973616c 70686100
140003F80  64006973 616c6e75 6d006500 73747274
140003F90  6f756c6c 00000000 5f5f6163 72745f69
140003FA0  6f625f66 756e6300 1a007265 616c6c6f
140003FB0  63009300 70757473 00000300 5f5f7374
140003FC0  64696f5f 636f6d6d 6f6e5f76 66707269
140003FD0  6e746600 57005f73 65746d6f 64650000
140003FE0  26005f66 696c656e 6f008a00 66777269
140003FF0  74650000 18006672 65650000 83006672
140004000  65616400 19006d61 6c6c6f63 00004000
140004010  5f736568 5f66696c 7465725f 65786500
140004020  42005f73 65745f61 70705f74 79706500
140004030  09005f5f 73657475 7365726d 61746865
140004040  72720000 18005f63 6f6e6669 67757265
140004050  5f6e6172 726f775f 61726776 00003300
140004060  5f696e69 7469616c 697a655f 6e617272
140004070  6f775f65 6e766972 6f6e6d65 6e740000
140004080  28005f67 65745f69 6e697469 616c5f6e
140004090  6172726f 775f656e 7669726f 6e6d656e
1400040A0  74003600 5f696e69 74746572 6d003700
1400040B0  5f696e69 74746572 6d5f6500 55006578
1400040C0  69740000 23005f65 78697400 54005f73
1400040D0  65745f66 6d6f6465 00000400 5f5f705f
1400040E0  5f5f6172 67630000 05005f5f 705f5f5f
1400040F0  61726776 00001600 5f636578 69740000
140004100  15005f63 5f657869 74003d00 5f726567
140004110  69737465 725f7468 72656164 5f6c6f63
140004120  616c5f65 78655f61 74657869 745f6361
140004130  6c6c6261 636b0000 08005f63 6f6e6669
140004140  67746872 6561646c 6f63616c 65001600
140004150  5f736574 5f6e6577 5f6d6f64 65000100
140004160  5f5f705f 5f636f6d 6d6f6465 00003400
140004170  5f696e69 7469616c 697a655f 6f6e6578
140004180  69745f74 61626c65 00003c00 5f726567
140004190  69737465 725f6f6e 65786974 5f66756e
1400041A0  6374696f 6e001e00 5f637274 5f617465
1400041B0  78697400 67007465 726d696e 61746500
1400041C0  6170692d 6d732d77 696e2d63 72742d73
1400041D0  7472696e 672d6c31 2d312d30 2e646c6c
1400041E0  00006170 692d6d73 2d77696e 2d637274
1400041F0  2d636f6e 76657274 2d6c312d 312d302e
140004200  646c6c00 6170692d 6d732d77 696e2d63
140004210  72742d73 7464696f 2d6c312d 312d302e
140004220  646c6c00 6170692d 6d732d77 696e2d63
140004230  72742d68 6561702d 6c312d31 2d302e64
140004240  6c6c0000 6170692d 6d732d77 696e2d63
140004250  72742d72 756e7469 6d652d6c 312d312d
140004260  302e646c 6c006170 692d6d73 2d77696e
140004270  2d637274 2d6d6174 682d6c31 2d312d30
140004280  2e646c6c 00006170 692d6d73 2d77696e
140004290  2d637274 2d6c6f63 616c652d 6c312d31
1400042A0  2d302e64 6c6c0000 86007374 72636d70
1400042B0  00008800 73747263 70790000 8b007374
1400042C0  726c656e 00003c00 6d656d63 70790000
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
140003350 -> 1400032B0 "halt"  00000000 00000000
140003360 -> 1400032B8 "push"  01000000 01000000
140003370 -> 1400032C0 "push16"  02000000 02000000
140003380 -> 1400032C8 "dup"  03000000 00000000
140003390 -> 1400032CC "drop"  04000000 00000000
1400033A0 -> 1400032D4 "add"  05000000 00000000
1400033B0 -> 1400032D8 "sub"  06000000 00000000
1400033C0 -> 1400032DC "mul"  07000000 00000000
1400033D0 -> 1400032E0 "div"  08000000 00000000
1400033E0 -> 1400032E4 "mod"  09000000 00000000
1400033F0 -> 1400032E8 "neg"  0a000000 00000000
140003400 -> 1400032EC "and"  0b000000 00000000
140003410 -> 1400032F0 "or"  0c000000 00000000
140003420 -> 1400032F4 "xor"  0d000000 00000000
140003430 -> 1400032F8 "shl"  0e000000 00000000
140003440 -> 1400032FC "shr"  0f000000 00000000
140003450 -> 140003300 "not"  10000000 00000000
140003460 -> 140003304 "lt"  11000000 00000000
140003470 -> 140003308 "eq"  12000000 00000000
140003480 -> 14000330C "jmp"  13000000 03000000
140003490 -> 140003310 "jz"  14000000 03000000
1400034A0 -> 140003314 "jnz"  15000000 03000000
1400034B0 -> 140003318 "load"  16000000 01000000
1400034C0 -> 140003320 "store"  17000000 01000000
1400034D0 -> 140003328 "print"  18000000 00000000
1400034E0 -> 140003330 "call"  19000000 03000000
1400034F0 -> 140003338 "ret"  1a000000 00000000
140003500 -> 14000333C "swap"  1b000000 00000000
140003510 -> 140003344 "over"  1c000000 00000000
140003520 -> 14000334C "rot"  1d000000 00000000
140003630 -> 1400031E0 "@%"  f0310040 01000000
1400036D8 -> 1400031E8 "@%"  f8310040 01000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

14000187C  xor ebx,ebx
14000187E  mov r9d,1
140001884  jmp 000000014000153B
140001889  mov rsi,qword ptr [rsp+28h]
14000188E  xor ebx,ebx
140001890  mov r9d,ebx
140001893  jmp 000000014000153B
140001898  test r9d,r9d
14000189B  je 00000001400018AC
14000189D  lea rcx,[0000000140003548h]
1400018A4  call qword ptr [0000000140003198h]
1400018AA  jmp 00000001400018B8
1400018AC  lea rcx,[0000000140003550h]
1400018B3  call 0000000140001010

140001C65  cmp cl,10h
140001C68  jae 0000000140001DD9
140001C6E  test ebx,ebx
140001C70  je 0000000140001E17
140001C76  dec ebx
140001C78  mov rdi,rax
140001C7B  mov rax,qword ptr [rbp+rbx*8+00000000000000E0h]
140001C83  mov qword ptr [rsp+rcx*8+50h],rax
140001C88  jmp 0000000140001DA9
140001C8D  test ebx,ebx
140001C8F  je 0000000140001E17
140001C95  dec ebx
140001C97  lea rcx,[0000000140003530h]
140001C9E  mov rdx,qword ptr [rbp+rbx*8+00000000000000E0h]
140001CA6  call 0000000140001010
~~~

---

## CLI contract

# p02_vm — CLI contract

    p02_vm asm
    p02_vm run

`asm` reads text from stdin and writes raw bytecode to stdout. Each line can
contain a label ending in `:`, a lowercase mnemonic and an optional operand.
Operands are integers or labels. Comments start with `;` or `#`.
`run` reads bytecode and prints unsigned decimal integers, one per line.

Exit 0 on success. Errors go to stdout.

- 2 for `ERR usage`, `ERR asm <line>`, `ERR big`, `ERR op` or `ERR local`
- 3 for `ERR mem`
- 4 for `ERR ip`
- 5 for `ERR stack` or `ERR call`
- 6 for `ERR div`

Example: `asm` with the following input prints `ERR asm 2` and exits 2.

    push 1
    frobnicate
    halt

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p02_vm
 * variant: B4
 * binary_sha256: c046deab30209de5fdb94ac23d46662f56bf1ef210ab6cadcae3886593a1921d
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=8) ----

undefined * FUN_140001000(void)

{
  return &DAT_140005108;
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

// ---- 0x140001070 FUN_140001070 (size=173) ----

void * FUN_140001070(size_t *param_1)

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

// ---- 0x140001120 FUN_140001120 (size=3453) ----

void FUN_140001120(int param_1,longlong param_2)

{
  ulonglong *puVar1;
  ushort *puVar2;
  byte bVar3;
  code *pcVar4;
  ushort uVar5;
  byte *pbVar6;
  byte bVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  FILE *pFVar12;
  void *pvVar13;
  size_t sVar14;
  byte *pbVar15;
  ulonglong uVar16;
  ulonglong uVar18;
  ulonglong uVar19;
  byte *pbVar20;
  longlong lVar21;
  undefined2 uVar22;
  longlong lVar23;
  byte *pbVar24;
  ulonglong uVar25;
  undefined8 uVar26;
  uint uVar27;
  undefined1 uVar28;
  bool bVar30;
  undefined1 auStack_db8 [36];
  uint local_d94;
  void *local_d90;
  int local_d88;
  int local_d84;
  size_t local_d80;
  void *local_d78;
  ulonglong local_d70;
  ulonglong local_d68 [16];
  uint auStack_ce8 [64];
  byte *local_be8 [2];
  ulonglong local_bd8 [3];
  uint auStack_bc0 [666];
  byte local_158 [256];
  ulonglong local_58;
  ulonglong uVar17;
  undefined1 uVar29;
  
  local_58 = DAT_140005000 ^ (ulonglong)auStack_db8;
  pFVar12 = (FILE *)__acrt_iob_func(0);
  iVar8 = _fileno(pFVar12);
  _setmode(iVar8,0x8000);
  pFVar12 = (FILE *)__acrt_iob_func(1);
  iVar8 = _fileno(pFVar12);
  _setmode(iVar8,0x8000);
  if (param_1 != 2) {
LAB_140001e62:
    puts("ERR usage");
    goto LAB_140001e74;
  }
  uVar25 = 0;
  uVar19 = uVar25;
  do {
    uVar18 = uVar19 + 1;
    uVar16 = uVar25;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar19) != (&DAT_140003538)[uVar19])
    goto LAB_1400018e0;
    uVar19 = uVar18;
  } while (uVar18 != 4);
  local_d80 = 0;
  pvVar13 = FUN_140001070(&local_d80);
  local_d90 = pvVar13;
  if (pvVar13 != (void *)0x0) {
    local_d78 = malloc(0x10000);
    if (local_d78 != (void *)0x0) {
      iVar8 = 0;
      local_d70 = local_d80;
      local_d88 = 0;
      local_d84 = 0;
      uVar25 = local_d80;
      do {
        uVar19 = 0;
        iVar9 = 0;
        local_d94 = 0;
        iVar10 = local_d84;
        if (uVar25 != 0) {
          do {
            local_d80 = CONCAT44(local_d80._4_4_,iVar9 + 1);
            uVar16 = 0;
            for (uVar18 = uVar19; (uVar18 < uVar25 && (*(byte *)((longlong)pvVar13 + uVar18) != 10))
                ; uVar18 = uVar18 + 1) {
              if (0xff < uVar16 + 1) goto LAB_140001536;
              local_158[uVar16] = *(byte *)((longlong)pvVar13 + uVar18);
              uVar16 = uVar16 + 1;
            }
            uVar19 = uVar18 + 1;
            if (uVar25 <= uVar18) {
              uVar19 = uVar18;
            }
            if (0xff < uVar16) {
LAB_140001e97:
              FUN_140001f88();
              pcVar4 = (code *)swi(3);
              (*pcVar4)();
              return;
            }
            uVar18 = 0;
            local_158[uVar16] = 0;
            if (uVar16 != 0) {
              do {
                if ((local_158[uVar18] == 0x3b) || (local_158[uVar18] == 0x23)) {
                  if (0xff < uVar18) goto LAB_140001e97;
                  local_158[uVar18] = 0;
                  break;
                }
                uVar18 = uVar18 + 1;
              } while (uVar18 < uVar16);
            }
            pbVar20 = local_158;
            while ((*pbVar20 < 0x21 &&
                   ((0x100002600U >> ((longlong)(char)*pbVar20 & 0x3fU) & 1) != 0))) {
              pbVar20 = pbVar20 + 1;
            }
            sVar14 = strlen((char *)pbVar20);
            pbVar15 = pbVar20 + sVar14;
            while (pbVar24 = pbVar15, pbVar20 < pbVar24) {
              if ((0x20 < pbVar24[-1]) ||
                 (pbVar15 = pbVar24 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar24 = 0;
            if (*pbVar20 != 0) {
              pbVar15 = (byte *)strchr((char *)pbVar20,0x3a);
              if (pbVar15 == (byte *)0x0) {
LAB_140001487:
                bVar7 = *pbVar20;
                pbVar15 = pbVar20;
                while (((bVar7 != 0 && (bVar7 != 0x20)) && (bVar7 != 9))) {
                  pbVar24 = pbVar15 + 1;
                  pbVar15 = pbVar15 + 1;
                  bVar7 = *pbVar24;
                }
                if (*pbVar15 == 0) {
                  bVar7 = 0;
                }
                else {
                  *pbVar15 = 0;
                  do {
                    pbVar15 = pbVar15 + 1;
                    if (0x20 < *pbVar15) break;
                  } while ((0x100002600U >> ((longlong)(char)*pbVar15 & 0x3fU) & 1) != 0);
                  sVar14 = strlen((char *)pbVar15);
                  pbVar24 = pbVar15 + sVar14;
                  while (pbVar6 = pbVar24, pbVar15 < pbVar6) {
                    if ((0x20 < pbVar6[-1]) ||
                       (pbVar24 = pbVar6 + -1,
                       (0x100002600U >> ((longlong)(char)pbVar6[-1] & 0x3fU) & 1) == 0)) break;
                  }
                  *pbVar6 = 0;
                  bVar7 = *pbVar15;
                }
                pbVar24 = (byte *)0x0;
                if (bVar7 != 0) {
                  pbVar24 = pbVar15;
                }
                iVar8 = 0;
                while( true ) {
                  lVar23 = (longlong)iVar8;
                  iVar10 = strcmp((char *)pbVar20,(&PTR_DAT_140003350)[lVar23 * 2]);
                  pvVar13 = local_d90;
                  if (iVar10 == 0) break;
                  iVar8 = iVar8 + 1;
                  if (0x1d < iVar8) goto LAB_140001536;
                }
                if (iVar8 < 0) goto LAB_140001536;
                iVar8 = (&DAT_14000335c)[lVar23 * 4];
                uVar16 = 0;
                uVar11 = 0;
                uVar22 = 0;
                if (iVar8 == 0) {
                  if (pbVar24 == (byte *)0x0) {
                    uVar25 = 1;
LAB_14000171c:
                    pvVar13 = local_d90;
                    if (local_d84 == 1) {
                      uVar18 = (ulonglong)local_d94;
                      if (0x10000 < uVar18 + uVar25) {
                        uVar26 = 1;
                        goto LAB_14000153b;
                      }
                      *(undefined1 *)(uVar18 + (longlong)local_d78) =
                           *(undefined1 *)(&DAT_140003358 + lVar23 * 4);
                      uVar11 = local_d94 + 1;
                      uVar17 = (ulonglong)uVar11;
                      uVar28 = (undefined1)uVar16;
                      uVar29 = (undefined1)(uVar16 >> 8);
                      if ((&DAT_140003358)[lVar23 * 4] == 1) {
                        if (uVar25 != 2) {
                          *(undefined1 *)(uVar18 + (longlong)local_d78) = 2;
                          *(undefined1 *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) = uVar29
                          ;
                        }
                        *(undefined1 *)(uVar17 + (longlong)local_d78) = uVar28;
                      }
                      else if ((&DAT_140003358)[lVar23 * 4] == 2) {
                        *(undefined1 *)(uVar17 + (longlong)local_d78) = uVar28;
                        *(undefined1 *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) = uVar29;
                      }
                      else if (iVar8 == 1) {
                        *(undefined1 *)(uVar17 + (longlong)local_d78) = uVar28;
                      }
                      else if (iVar8 == 2) {
                        *(undefined1 *)((ulonglong)uVar11 + (longlong)local_d78) = uVar28;
                        *(undefined1 *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) = uVar29;
                      }
                      else {
                        *(char *)((ulonglong)uVar11 + (longlong)local_d78) = (char)uVar22;
                        *(char *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) =
                             (char)((ushort)uVar22 >> 8);
                      }
                    }
                    local_d94 = local_d94 + (int)uVar25;
                    iVar8 = local_d88;
                    iVar10 = local_d84;
                    if (local_d94 < 0x10000) goto LAB_140001814;
                  }
                  goto LAB_140001536;
                }
                if (1 < iVar8 - 1U) {
                  if (((pbVar24 != (byte *)0x0) && (*pbVar24 != 0)) &&
                     ((iVar10 = isalpha((uint)*pbVar24), iVar10 != 0 ||
                      (pvVar13 = local_d90, *pbVar24 == 0x5f)))) {
                    lVar21 = 1;
                    bVar7 = pbVar24[1];
                    while (bVar7 != 0) {
                      iVar10 = isalnum((uint)pbVar24[lVar21]);
                      if ((iVar10 == 0) && (pvVar13 = local_d90, pbVar24[lVar21] != 0x5f))
                      goto LAB_140001536;
                      lVar21 = lVar21 + 1;
                      bVar7 = pbVar24[lVar21];
                    }
                    if (local_d84 != 1) {
LAB_14000164d:
                      uVar22 = (undefined2)uVar11;
                      uVar25 = 3;
                      goto LAB_14000171c;
                    }
                    iVar10 = 0;
                    pvVar13 = local_d90;
                    if (0 < local_d88) {
                      while( true ) {
                        iVar9 = strcmp((char *)((longlong)local_bd8 + (longlong)iVar10 * 0x1c),
                                       (char *)pbVar24);
                        pvVar13 = local_d90;
                        if (iVar9 == 0) break;
                        iVar10 = iVar10 + 1;
                        if (local_d88 <= iVar10) goto LAB_140001536;
                      }
                      uVar11 = auStack_bc0[(longlong)iVar10 * 7];
                      if (uVar11 < 0x10000) goto LAB_14000164d;
                    }
                  }
                  goto LAB_140001536;
                }
                if (pbVar24 != (byte *)0x0) {
                  local_be8[0] = (byte *)0x0;
                  if ((0x2d < *pbVar24) ||
                     ((0x280000000001U >> ((longlong)(char)*pbVar24 & 0x3fU) & 1) == 0)) {
                    uVar25 = 0;
                    uVar16 = strtoull(pbVar24,local_be8);
                    if ((local_be8[0] != pbVar24) && (*local_be8[0] == 0)) {
                      uVar18 = 0xffff;
                      iVar10 = (&DAT_140003358)[lVar23 * 4];
                      if ((1 < iVar10 - 1U) && (uVar18 = 0xffff, iVar8 == 1)) {
                        uVar18 = 0xf;
                      }
                      pvVar13 = local_d90;
                      if (uVar16 <= uVar18) {
                        if (iVar10 == 1) {
                          bVar30 = 0xff < uVar16;
                        }
                        else {
                          if (iVar10 == 2) {
                            uVar25 = 3;
                            goto LAB_14000171c;
                          }
                          bVar30 = iVar8 != 1;
                        }
                        uVar25 = (ulonglong)bVar30 + 2;
                        goto LAB_14000171c;
                      }
                      goto LAB_140001536;
                    }
                  }
                }
                uVar26 = 0;
                pvVar13 = local_d90;
              }
              else {
                *pbVar15 = 0;
                pvVar13 = local_d90;
                if ((*pbVar20 != 0) &&
                   ((iVar9 = isalpha((uint)*pbVar20), iVar9 != 0 ||
                    (pvVar13 = local_d90, *pbVar20 == 0x5f)))) {
                  lVar23 = 1;
                  bVar7 = pbVar20[1];
                  while (bVar7 != 0) {
                    iVar9 = isalnum((uint)pbVar20[lVar23]);
                    if ((iVar9 == 0) && (pvVar13 = local_d90, pbVar20[lVar23] != 0x5f))
                    goto LAB_140001536;
                    lVar23 = lVar23 + 1;
                    bVar7 = pbVar20[lVar23];
                  }
                  sVar14 = strlen((char *)pbVar20);
                  pvVar13 = local_d90;
                  if (sVar14 < 0x18) {
                    if (iVar10 == 0) {
                      if (0x5f < iVar8) goto LAB_140001536;
                      strcpy((char *)((longlong)local_bd8 + (longlong)iVar8 * 0x1c),(char *)pbVar20)
                      ;
                      local_d88 = iVar8 + 1;
                      auStack_bc0[(longlong)iVar8 * 7] = local_d94;
                      iVar8 = local_d88;
                    }
                    do {
                      pbVar20 = pbVar15 + 1;
                      if (0x20 < *pbVar20) break;
                      pbVar15 = pbVar20;
                    } while ((0x100002600U >> ((longlong)(char)*pbVar20 & 0x3fU) & 1) != 0);
                    sVar14 = strlen((char *)pbVar20);
                    pbVar15 = pbVar20 + sVar14;
                    while (pbVar24 = pbVar15, pbVar20 < pbVar24) {
                      if ((0x20 < pbVar24[-1]) ||
                         (pbVar15 = pbVar24 + -1,
                         (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
                    }
                    *pbVar24 = 0;
                    pvVar13 = local_d90;
                    if (*pbVar20 == 0) goto LAB_140001814;
                    goto LAB_140001487;
                  }
                }
LAB_140001536:
                uVar26 = 0;
              }
LAB_14000153b:
              sVar14 = 0;
              if ((int)local_d80 == 0) {
                if ((int)uVar26 == 0) goto LAB_14000183b;
                puts("ERR big");
              }
              else if ((int)uVar26 == 0) {
                FUN_140001010("ERR asm %d\n",local_d80 & 0xffffffff,uVar25,uVar26);
              }
              else {
                puts("ERR big");
              }
              free(pvVar13);
              free(local_d78);
              goto LAB_140001e74;
            }
LAB_140001814:
            uVar25 = local_d70;
            iVar9 = (int)local_d80;
          } while (uVar19 < local_d70);
        }
        local_d84 = iVar10 + 1;
      } while (local_d84 < 2);
      sVar14 = (size_t)local_d94;
LAB_14000183b:
      pFVar12 = (FILE *)__acrt_iob_func(1);
      fwrite(local_d78,1,sVar14,pFVar12);
      free(pvVar13);
      free(local_d78);
      goto LAB_140001e74;
    }
    free(pvVar13);
  }
  goto LAB_140001201;
  while (uVar16 = uVar19, uVar19 != 4) {
LAB_1400018e0:
    uVar19 = uVar16 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar16) != (&DAT_14000355c)[uVar16])
    goto LAB_140001e62;
  }
  local_be8[0] = (byte *)0x0;
  pvVar13 = FUN_140001070((size_t *)local_be8);
  pbVar20 = local_be8[0];
  if (pvVar13 != (void *)0x0) {
    uVar19 = 0;
    uVar16 = 0;
    pbVar15 = (byte *)0x0;
    local_d68[0] = 0;
    local_d68[1] = 0;
    local_d68[2] = 0;
    local_d68[3] = 0;
    local_d68[4] = 0;
    local_d68[5] = 0;
    local_d68[6] = 0;
    local_d68[7] = 0;
    local_d68[8] = 0;
    local_d68[9] = 0;
    local_d68[10] = 0;
    local_d68[0xb] = 0;
    local_d68[0xc] = 0;
    local_d68[0xd] = 0;
    local_d68[0xe] = 0;
    local_d68[0xf] = 0;
    if (local_be8[0] != (byte *)0x0) {
      do {
        bVar7 = pbVar15[(longlong)pvVar13];
        if (0x1d < bVar7) {
          free(pvVar13);
          puts("ERR op");
          goto LAB_140001e74;
        }
        pbVar24 = pbVar15 + 1;
        uVar11 = (uint)uVar19;
        uVar27 = (uint)uVar16;
        switch(bVar7) {
        case 0:
          free(pvVar13);
          goto LAB_140001e74;
        case 1:
          if (pbVar20 < pbVar15 + 2) goto LAB_140001ba3;
          if (0xff < uVar11) {
LAB_140001e17:
            free(pvVar13);
            puts("ERR stack");
            goto LAB_140001e74;
          }
          local_bd8[uVar19] = (ulonglong)pbVar24[(longlong)pvVar13];
          uVar19 = (ulonglong)(uVar11 + 1);
          pbVar24 = pbVar15 + 2;
          break;
        case 2:
          if (pbVar20 < pbVar15 + 3) goto LAB_140001ba3;
          if (0xff < uVar11) goto LAB_140001e17;
          local_bd8[uVar19] = (ulonglong)*(ushort *)(pbVar24 + (longlong)pvVar13);
          uVar19 = (ulonglong)(uVar11 + 1);
          pbVar24 = pbVar15 + 3;
          break;
        case 3:
          if (0xfe < uVar11 - 1) goto LAB_140001e17;
          local_bd8[uVar19] = local_bd8[uVar11 - 1];
          uVar19 = (ulonglong)(uVar11 + 1);
          break;
        case 4:
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          break;
        default:
          if (uVar11 < 2) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          uVar25 = local_bd8[uVar19];
          uVar18 = local_bd8[uVar11 - 2];
          puVar1 = local_bd8 + (uVar11 - 2);
          switch(bVar7) {
          case 5:
            *puVar1 = uVar18 + uVar25;
            break;
          case 6:
            *puVar1 = uVar18 - uVar25;
            break;
          case 7:
            *puVar1 = uVar18 * uVar25;
            break;
          case 8:
            if (uVar25 == 0) {
LAB_140001db7:
              free(pvVar13);
              puts("ERR div");
              goto LAB_140001e74;
            }
            *puVar1 = uVar18 / uVar25;
            break;
          case 9:
            if (uVar25 == 0) goto LAB_140001db7;
            *puVar1 = uVar18 % uVar25;
            break;
          default:
            *puVar1 = (ulonglong)(uVar18 == uVar25);
            break;
          case 0xb:
            *puVar1 = uVar18 & uVar25;
            break;
          case 0xc:
            *puVar1 = uVar18 | uVar25;
            break;
          case 0xd:
            *puVar1 = uVar18 ^ uVar25;
            break;
          case 0xe:
            if (uVar25 < 0x40) {
              *puVar1 = uVar18 << ((byte)uVar25 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0xf:
            if (uVar25 < 0x40) {
              *puVar1 = uVar18 >> ((byte)uVar25 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0x11:
            *puVar1 = (ulonglong)(uVar18 < uVar25);
          }
          break;
        case 10:
          if (uVar11 == 0) goto LAB_140001e17;
          local_bd8[uVar11 - 1] = -local_bd8[uVar11 - 1];
          break;
        case 0x10:
          if (uVar11 == 0) goto LAB_140001e17;
          local_bd8[uVar11 - 1] = ~local_bd8[uVar11 - 1];
          break;
        case 0x13:
          if (pbVar15 + 3 <= pbVar20) {
            uVar5 = CONCAT11((pbVar15 + 2)[(longlong)pvVar13],pbVar24[(longlong)pvVar13]);
            goto joined_r0x000140001c12;
          }
          goto LAB_140001ba3;
        case 0x14:
        case 0x15:
          if (pbVar20 < pbVar15 + 3) goto LAB_140001ba3;
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          puVar2 = (ushort *)(pbVar24 + (longlong)pvVar13);
          if (bVar7 == 0x14) {
            bVar30 = local_bd8[uVar19] == 0;
          }
          else {
            bVar30 = local_bd8[uVar19] != 0;
          }
          pbVar24 = pbVar15 + 3;
          if (!bVar30) break;
          uVar5 = *puVar2;
joined_r0x000140001c12:
          pbVar24 = (byte *)(ulonglong)uVar5;
          if (pbVar20 < (byte *)(ulonglong)uVar5) goto LAB_140001ba3;
          break;
        case 0x16:
          if (pbVar20 < pbVar15 + 2) goto LAB_140001ba3;
          if (0xf < pbVar24[(longlong)pvVar13]) {
LAB_140001dd9:
            free(pvVar13);
            puts("ERR local");
            goto LAB_140001e74;
          }
          if (0xff < uVar11) goto LAB_140001e17;
          local_bd8[uVar19] = local_d68[pbVar24[(longlong)pvVar13]];
          uVar19 = (ulonglong)(uVar11 + 1);
          pbVar24 = pbVar15 + 2;
          break;
        case 0x17:
          if (pbVar20 < pbVar15 + 2) goto LAB_140001ba3;
          if (0xf < pbVar24[(longlong)pvVar13]) goto LAB_140001dd9;
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          local_d68[pbVar24[(longlong)pvVar13]] = local_bd8[uVar19];
          pbVar24 = pbVar15 + 2;
          break;
        case 0x18:
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          FUN_140001010("%llu\n",local_bd8[uVar19],pbVar24,uVar25);
          break;
        case 0x19:
          if ((pbVar20 < pbVar15 + 3) ||
             (bVar7 = (pbVar15 + 2)[(longlong)pvVar13], bVar3 = pbVar24[(longlong)pvVar13],
             pbVar20 < (byte *)(ulonglong)CONCAT11(bVar7,bVar3))) goto LAB_140001ba3;
          if (0x3f < uVar27) {
LAB_140001df8:
            free(pvVar13);
            puts("ERR call");
            goto LAB_140001e74;
          }
          auStack_ce8[uVar16] = (int)pbVar15 + 3;
          uVar16 = (ulonglong)(uVar27 + 1);
          pbVar24 = (byte *)(ulonglong)CONCAT11(bVar7,bVar3);
          break;
        case 0x1a:
          if (uVar27 == 0) goto LAB_140001df8;
          uVar16 = (ulonglong)(uVar27 - 1);
          pbVar24 = (byte *)(ulonglong)auStack_ce8[uVar16];
          break;
        case 0x1b:
          if (uVar11 < 2) goto LAB_140001e17;
          uVar18 = local_bd8[uVar11 - 1];
          local_bd8[uVar11 - 1] = local_bd8[uVar11 - 2];
          local_bd8[uVar11 - 2] = uVar18;
          break;
        case 0x1c:
          if (0xfd < uVar11 - 2) goto LAB_140001e17;
          local_bd8[uVar19] = local_bd8[uVar11 - 2];
          uVar19 = (ulonglong)(uVar11 + 1);
          break;
        case 0x1d:
          if (uVar11 < 3) goto LAB_140001e17;
          uVar25 = local_bd8[uVar11 - 3];
          local_bd8[uVar11 - 3] = local_bd8[uVar11 - 2];
          local_bd8[uVar11 - 2] = local_bd8[uVar11 - 1];
          local_bd8[uVar11 - 1] = uVar25;
        }
        pbVar15 = pbVar24;
      } while (pbVar24 < pbVar20);
    }
LAB_140001ba3:
    free(pvVar13);
    puts("ERR ip");
    goto LAB_140001e74;
  }
LAB_140001201:
  puts("ERR mem");
LAB_140001e74:
  FUN_140001f60(local_58 ^ (ulonglong)auStack_db8);
  return;
}

// ---- 0x140001F60 FUN_140001f60 (size=30) ----

void FUN_140001f60(longlong param_1)

{
  if ((param_1 == DAT_140005000) && ((short)((ulonglong)param_1 >> 0x30) == 0)) {
    return;
  }
  FUN_140001f80();
  return;
}

// ---- 0x140001F80 FUN_140001f80 (size=8) ----

void FUN_140001f80(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(2);
  return;
}

// ---- 0x140001F88 FUN_140001f88 (size=8) ----

void FUN_140001f88(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(8);
  return;
}

// ---- 0x140001F90 FUN_140001f90 (size=182) ----

void FUN_140001f90(void)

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
  uVar5 = FUN_14000251c();
  _set_fmode((int)uVar5);
  uVar5 = FUN_140002510();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_14000265c();
    atexit(FUN_1400026a0);
    uVar7 = FUN_140002514();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002524();
      bVar2 = FUN_140002568();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(FUN_140002510);
      }
      _guard_check_icall();
      _guard_check_icall();
      uVar5 = FUN_140002510();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_140002534();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_140002510();
      uVar5 = thunk_FUN_140002510();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002584(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140002050 FUN_140002050 (size=16) ----

undefined8 FUN_140002050(void)

{
  FUN_14000254c();
  return 0;
}

// ---- 0x140002060 FUN_140002060 (size=25) ----

void FUN_140002060(void)

{
  ulonglong uVar1;
  
  FUN_1400025e8();
  uVar1 = FUN_140002510();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x14000207C __scrt_common_main_seh (size=346) ----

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
    FUN_140002584(7);
  }
  else {
    bVar2 = false;
    uVar9 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_140005080 != 1) {
      if (DAT_140005080 == 0) {
        DAT_140005080 = 1;
        iVar4 = _initterm_e(&DAT_140003230,&DAT_140003248);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_140003218,&DAT_140003228);
        DAT_140005080 = 2;
      }
      else {
        bVar2 = true;
        uVar9 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002574();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar9);
      }
      plVar6 = (longlong *)FUN_14000257c();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      iVar4 = FUN_140001120(*puVar8,lVar1);
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return iVar4;
      }
      goto LAB_1400021e8;
    }
  }
  FUN_140002584(7);
LAB_1400021e8:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002200 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002214 __scrt_acquire_startup_lock (size=57) ----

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
LAB_140002242:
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
      if (bVar2) goto LAB_140002242;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x140002250 __scrt_initialize_crt (size=58) ----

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
  cVar1 = FUN_140002534();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002534();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002534();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x14000228C __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002584(5);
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

// ---- 0x140002318 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x0001400023a5) */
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
       param_1 - 0x140000000U < uVar1)) goto LAB_14000238e;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_14000238e:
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

// ---- 0x1400023B0 __scrt_release_startup_lock (size=36) ----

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

// ---- 0x1400023D4 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_140005090 == '\0') || (param_2 == '\0')) {
    FUN_140002534();
    FUN_140002534();
  }
  return 1;
}

// ---- 0x140002400 _onexit (size=58) ----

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

// ---- 0x14000243C atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x140002454 __security_init_cookie (size=175) ----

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

// ---- 0x140002510 FUN_140002510 (size=3) ----

undefined8 FUN_140002510(void)

{
  return 0;
}

// ---- 0x140002514 FUN_140002514 (size=6) ----

undefined8 FUN_140002514(void)

{
  return 1;
}

// ---- 0x14000251C FUN_14000251c (size=6) ----

undefined8 FUN_14000251c(void)

{
  return 0x4000;
}

// ---- 0x140002524 FUN_140002524 (size=14) ----

void FUN_140002524(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000252b. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050d0);
  return;
}

// ---- 0x140002534 FUN_140002534 (size=3) ----

undefined1 FUN_140002534(void)

{
  return 1;
}

// ---- 0x140002540 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002544 FUN_140002544 (size=8) ----

undefined * FUN_140002544(void)

{
  return &DAT_1400050e0;
}

// ---- 0x14000254C FUN_14000254c (size=27) ----

void FUN_14000254c(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001000();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002544();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x140002568 FUN_140002568 (size=12) ----

bool FUN_140002568(void)

{
  return DAT_14000504c == 0;
}

// ---- 0x140002574 FUN_140002574 (size=8) ----

undefined * FUN_140002574(void)

{
  return &DAT_140005100;
}

// ---- 0x14000257C FUN_14000257c (size=8) ----

undefined * FUN_14000257c(void)

{
  return &DAT_1400050f8;
}

// ---- 0x140002584 FUN_140002584 (size=5) ----

void FUN_140002584(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x140002594 __scrt_is_managed_app (size=82) ----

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

// ---- 0x1400025E8 FUN_1400025e8 (size=14) ----

void FUN_1400025e8(void)

{
                    /* WARNING: Could not recover jumptable at 0x0001400025ef. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_140002600);
  return;
}

// ---- 0x140002600 FUN_140002600 (size=90) ----

undefined8 FUN_140002600(undefined8 *param_1)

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

// ---- 0x14000265C FUN_14000265c (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_14000265c(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003a78; puVar1 < &DAT_140003a78; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400026A0 FUN_1400026a0 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400026a0(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_140003a88; puVar1 < &DAT_140003a88; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400026DC __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x0001400027c7) */
/* WARNING: Removing unreachable block (ram,0x0001400027b7) */
/* WARNING: Removing unreachable block (ram,0x000140002792) */
/* WARNING: Removing unreachable block (ram,0x000140002716) */
/* WARNING: Removing unreachable block (ram,0x0001400026f4) */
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
      DAT_1400050ec = DAT_1400050ec | 1;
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
      DAT_1400050ec = DAT_1400050ec | 2;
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
        _DAT_1400050f0 = uVar8 & 0x400ff;
        DAT_140005068 = DAT_140005068 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_1400050f0) {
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

// ---- 0x140002978 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005070 != 0;
}

// ---- 0x140002A2C FUN_140002a2c (size=29) ----

undefined8 FUN_140002a2c(undefined8 param_1,ulonglong param_2,undefined8 param_3,longlong param_4)

{
  FUN_140002a4c(param_2,param_4,*(uint **)(param_4 + 0x38));
  return 1;
}

// ---- 0x140002A4C FUN_140002a4c (size=99) ----

void FUN_140002a4c(ulonglong param_1,longlong param_2,uint *param_3)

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
  FUN_140001f60(*(ulonglong *)((longlong)(int)(*param_3 & 0xfffffff8) + uVar2) ^ param_1);
  return;
}

// ---- 0x140002AF0 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002af0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002B16 FUN_140002b16 (size=29) ----

void FUN_140002b16(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002B34 FUN_140002b34 (size=23) ----

bool FUN_140002b34(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
