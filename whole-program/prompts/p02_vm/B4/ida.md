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
- Decompiler track: `ida`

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

// ---- 0x140001070 sub_140001070 (size=173) ----
char *__fastcall sub_140001070(_QWORD *a1)
{
  size_t v2; // rbx
  char *result; // rax
  char *v4; // rdi
  __int64 v5; // rsi
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax

  v2 = 4096;
  result = (char *)malloc(0x1000u);
  v4 = result;
  if ( result != nullptr )
  {
    v5 = 0;
    while ( 1 )
    {
      if ( v5 == v2 )
      {
        v2 *= 2LL;
        v6 = (char *)realloc(v4, v2);
        if ( v6 == nullptr )
        {
          free(v4);
          return nullptr;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v2 - v5, v7);
      v5 += v8;
      if ( v8 == 0 )
      {
        *a1 = v5;
        return v4;
      }
    }
  }
  return result;
}

// ---- 0x140001120 main (size=3628) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  char *v12; // rsi
  unsigned __int64 v14; // r8
  int v15; // r14d
  int v16; // r15d
  __int64 v17; // rdi
  unsigned int v18; // r11d
  unsigned __int64 v19; // r12
  int v20; // eax
  unsigned __int64 v21; // rcx
  char v22; // dl
  unsigned __int64 v23; // rax
  unsigned __int64 v24; // rax
  char v25; // dl
  char *i; // rbx
  size_t v27; // rax
  char *v28; // rcx
  unsigned __int8 v29; // al
  char *v30; // rdx
  char *v31; // rax
  char *v32; // rsi
  int v33; // ecx
  __int64 v34; // rdi
  __int64 v35; // rdi
  size_t v36; // rax
  char *v37; // rcx
  unsigned __int8 v38; // al
  char *v39; // rdx
  char v40; // al
  const char *j; // rsi
  size_t v42; // rax
  char *v43; // rcx
  unsigned __int8 v44; // al
  char *v45; // rdx
  char v46; // al
  char *v47; // rdi
  int v48; // ebx
  __int64 v49; // r15
  size_t v50; // rbx
  int v51; // r9d
  int v52; // r13d
  unsigned __int64 v53; // r14
  unsigned int v54; // esi
  __int64 v55; // r8
  __int64 v56; // rbx
  int v57; // ebx
  unsigned __int8 v58; // al
  __int64 v59; // rcx
  unsigned __int64 v60; // rax
  int v61; // edx
  _BOOL8 v62; // r8
  unsigned int v63; // r11d
  _BYTE *v64; // rdi
  int v65; // ecx
  __int64 v66; // rax
  __int64 v67; // rdx
  __int64 v68; // rax
  FILE *v69; // rax
  __int64 v70; // rcx
  char v71; // al
  char *v72; // r14
  char *v73; // r15
  __int64 v74; // rbx
  __int64 v75; // r12
  unsigned __int64 v76; // rdi
  __int64 v77; // rcx
  unsigned __int64 v78; // r8
  char *v79; // rax
  unsigned __int64 v80; // r9
  __int64 v81; // rax
  unsigned __int64 v82; // r8
  char **v83; // r10
  char *v84; // r8
  int v85; // eax
  char *v86; // rdx
  __int64 v87; // rcx
  __int64 v88; // rcx
  int v89; // ecx
  __int64 v90; // rax
  char *v91; // r8
  __int64 v92; // rax
  __int64 v93; // rax
  char *v94; // r9
  unsigned int v95; // [rsp+24h] [rbp-DCh]
  char *v96; // [rsp+28h] [rbp-D8h]
  int v97; // [rsp+30h] [rbp-D0h]
  int v98; // [rsp+34h] [rbp-CCh]
  __int64 v99; // [rsp+38h] [rbp-C8h] BYREF
  void *Buffer; // [rsp+40h] [rbp-C0h]
  unsigned __int64 v101; // [rsp+48h] [rbp-B8h]
  _QWORD v102[48]; // [rsp+50h] [rbp-B0h] BYREF
  char *EndPtr[338]; // [rsp+1D0h] [rbp+D0h] BYREF
  char Str[256]; // [rsp+C60h] [rbp+B60h] BYREF

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc != 2 )
  {
LABEL_223:
    puts("ERR usage");
    return 2;
  }
  v9 = argv[1];
  v10 = 0;
  do
  {
    v11 = v9[v10++];
    if ( v11 != aAsm[v10 - 1] )
    {
      v70 = 0;
      do
      {
        v71 = v9[v70++];
        if ( v71 != aRun[v70 - 1] )
          goto LABEL_223;
      }
      while ( v70 != 4 );
      EndPtr[0] = nullptr;
      v72 = sub_140001070(EndPtr);
      if ( v72 != nullptr )
      {
        v73 = EndPtr[0];
        v74 = 0;
        v75 = 0;
        v76 = 0;
        memset(v102, 0, 128);
        if ( EndPtr[0] != nullptr )
        {
          while ( 2 )
          {
            v77 = (unsigned __int8)v72[v76];
            v78 = ++v76;
            switch ( v77 )
            {
              case 0LL:
                free(v72);
                return 0;
              case 1LL:
                if ( ++v76 > (unsigned __int64)v73 )
                  break;
                if ( (unsigned int)v74 >= 0x100 )
                  goto LABEL_220;
                EndPtr[v74 + 2] = (char *)(unsigned __int8)v72[v78];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 2LL:
                if ( v76 + 2 > (unsigned __int64)v73 )
                  break;
                if ( (unsigned int)v74 >= 0x100 )
                  goto LABEL_220;
                v79 = &v72[v76];
                v76 += 2LL;
                EndPtr[v74 + 2] = (char *)((unsigned __int8)*v79 | ((unsigned __int64)(unsigned __int8)v79[1] << 8));
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 3LL:
                if ( (unsigned int)(v74 - 1) > 0xFE )
                  goto LABEL_220;
                EndPtr[v74 + 2] = EndPtr[(unsigned int)(v74 - 1) + 2];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 4LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                goto LABEL_215;
              case 5LL:
              case 6LL:
              case 7LL:
              case 8LL:
              case 9LL:
              case 11LL:
              case 12LL:
              case 13LL:
              case 14LL:
              case 15LL:
              case 17LL:
              case 18LL:
                if ( (unsigned int)v74 < 2 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                v80 = (unsigned __int64)EndPtr[v74 + 2];
                v81 = (unsigned int)(v74 - 1);
                v82 = (unsigned __int64)EndPtr[v81 + 2];
                v83 = &EndPtr[v81 + 2];
                switch ( (int)v77 )
                {
                  case 5:
                    *v83 = (char *)(v80 + v82);
                    goto LABEL_215;
                  case 6:
                    *v83 = (char *)(v82 - v80);
                    goto LABEL_215;
                  case 7:
                    *v83 = (char *)(v80 * v82);
                    goto LABEL_215;
                  case 8:
                    if ( v80 == 0 )
                      goto LABEL_217;
                    *v83 = (char *)(v82 / v80);
                    goto LABEL_215;
                  case 9:
                    if ( v80 == 0 )
                    {
LABEL_217:
                      free(v72);
                      puts("ERR div");
                      return 6;
                    }
                    *v83 = (char *)(v82 % v80);
                    break;
                  case 11:
                    *v83 = (char *)(v80 & v82);
                    goto LABEL_215;
                  case 12:
                    *v83 = (char *)(v80 | v82);
                    goto LABEL_215;
                  case 13:
                    *v83 = (char *)(v80 ^ v82);
                    goto LABEL_215;
                  case 14:
                    if ( v80 < 0x40 )
                      *v83 = (char *)(v82 << v80);
                    else
                      *v83 = nullptr;
                    goto LABEL_215;
                  case 15:
                    if ( v80 < 0x40 )
                      *v83 = (char *)(v82 >> v80);
                    else
                      *v83 = nullptr;
                    goto LABEL_215;
                  case 17:
                    *v83 = (char *)(v82 < v80);
                    goto LABEL_215;
                  default:
                    *v83 = (char *)(v82 == v80);
                    goto LABEL_215;
                }
                goto LABEL_215;
              case 10LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                EndPtr[(unsigned int)(v74 - 1) + 2] = (char *)-(__int64)EndPtr[(unsigned int)(v74 - 1) + 2];
                goto LABEL_215;
              case 16LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                EndPtr[(unsigned int)(v74 - 1) + 2] = (char *)~(unsigned __int64)EndPtr[(unsigned int)(v74 - 1) + 2];
                goto LABEL_215;
              case 19LL:
                if ( v76 + 2 > (unsigned __int64)v73 )
                  break;
                v76 = *(unsigned __int16 *)&v72[v76];
                if ( v76 > (unsigned __int64)v73 )
                  break;
                goto LABEL_215;
              case 20LL:
              case 21LL:
                if ( v76 + 2 > (unsigned __int64)v73 )
                  break;
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                v84 = &v72[v76];
                v76 += 2LL;
                v85 = 0;
                v86 = EndPtr[v74 + 2];
                if ( (_BYTE)v77 == 20 )
                  LOBYTE(v85) = v86 == nullptr;
                else
                  LOBYTE(v85) = v86 != nullptr;
                if ( v85 == 0 )
                  goto LABEL_215;
                v76 = *(unsigned __int16 *)v84;
                if ( v76 <= (unsigned __int64)v73 )
                  goto LABEL_215;
                break;
              case 22LL:
                if ( v76 + 1 > (unsigned __int64)v73 )
                  break;
                v87 = (unsigned __int8)v72[v76];
                if ( (unsigned __int8)v87 >= 0x10u )
                  goto LABEL_218;
                if ( (unsigned int)v74 >= 0x100 )
                  goto LABEL_220;
                ++v76;
                EndPtr[v74 + 2] = (char *)v102[v87];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 23LL:
                if ( v76 + 1 > (unsigned __int64)v73 )
                  break;
                v88 = (unsigned __int8)v72[v76];
                if ( (unsigned __int8)v88 >= 0x10u )
                {
LABEL_218:
                  free(v72);
                  puts("ERR local");
                  return 2;
                }
                if ( (_DWORD)v74 == 0 )
                {
LABEL_220:
                  free(v72);
                  puts("ERR stack");
                  return 5;
                }
                v74 = (unsigned int)(v74 - 1);
                ++v76;
                v102[v88] = EndPtr[(unsigned int)v74 + 2];
LABEL_215:
                if ( v76 >= (unsigned __int64)v73 )
                  break;
                continue;
              case 24LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                sub_140001010("%llu\n", EndPtr[(unsigned int)v74 + 2]);
                goto LABEL_215;
              case 25LL:
                if ( v76 + 2 > (unsigned __int64)v73 || *(unsigned __int16 *)&v72[v76] > (unsigned __int64)v73 )
                  goto LABEL_184;
                if ( (unsigned int)v75 >= 0x40 )
                {
LABEL_219:
                  free(v72);
                  puts("ERR call");
                  return 5;
                }
                v89 = v76 + 2;
                v76 = *(unsigned __int16 *)&v72[v76];
                *((_DWORD *)&v102[16] + v75) = v89;
                v75 = (unsigned int)(v75 + 1);
                goto LABEL_215;
              case 26LL:
                if ( (_DWORD)v75 == 0 )
                  goto LABEL_219;
                v75 = (unsigned int)(v75 - 1);
                v76 = *((unsigned int *)&v102[16] + (unsigned int)v75);
                goto LABEL_215;
              case 27LL:
                if ( (unsigned int)v74 < 2 )
                  goto LABEL_220;
                v90 = (unsigned int)(v74 - 1);
                v91 = EndPtr[v90 + 2];
                EndPtr[v90 + 2] = EndPtr[(unsigned int)(v74 - 2) + 2];
                EndPtr[(unsigned int)(v74 - 2) + 2] = v91;
                goto LABEL_215;
              case 28LL:
                v92 = (unsigned int)(v74 - 2);
                if ( (unsigned int)v92 > 0xFD )
                  goto LABEL_220;
                EndPtr[v74 + 2] = EndPtr[v92 + 2];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 29LL:
                if ( (unsigned int)v74 < 3 )
                  goto LABEL_220;
                v93 = (unsigned int)(v74 - 3);
                v94 = EndPtr[v93 + 2];
                EndPtr[v93 + 2] = EndPtr[(unsigned int)(v74 - 2) + 2];
                EndPtr[(unsigned int)(v74 - 2) + 2] = EndPtr[(unsigned int)(v74 - 1) + 2];
                EndPtr[(unsigned int)(v74 - 1) + 2] = v94;
                goto LABEL_215;
              default:
                free(v72);
                puts("ERR op");
                return 2;
            }
            break;
          }
        }
LABEL_184:
        free(v72);
        puts("ERR ip");
        return 4;
      }
LABEL_8:
      puts("ERR mem");
      return 3;
    }
  }
  while ( v10 != 4 );
  v99 = 0;
  v96 = sub_140001070(&v99);
  v12 = v96;
  if ( v96 == nullptr )
    goto LABEL_8;
  Buffer = malloc(0x10000u);
  if ( Buffer == nullptr )
  {
    free(v96);
    goto LABEL_8;
  }
  v14 = v99;
  v15 = 0;
  v101 = v99;
  v16 = 0;
  v97 = 0;
  v98 = 0;
  v17 = 0x100002600LL;
  while ( 1 )
  {
    v18 = 0;
    v19 = 0;
    v20 = 0;
    v95 = 0;
    if ( v14 != 0 )
      break;
LABEL_134:
    v98 = ++v16;
    if ( v16 >= 2 )
    {
      v50 = v18;
      goto LABEL_136;
    }
  }
  while ( 2 )
  {
    v21 = 0;
    for ( LODWORD(v99) = v20 + 1; v19 < v14; Str[v21++] = v22 )
    {
      v22 = v12[v19];
      if ( v22 == 10 )
        break;
      if ( v21 + 1 >= 0x100 )
        goto LABEL_76;
      ++v19;
    }
    v23 = v19 + 1;
    if ( v19 >= v14 )
      v23 = v19;
    v19 = v23;
    if ( v21 >= 0x100 )
LABEL_225:
      _report_rangecheckfailure();
    v24 = 0;
    Str[v21] = 0;
    if ( v21 != 0 )
    {
      while ( 1 )
      {
        v25 = Str[v24];
        if ( v25 == 59 || v25 == 35 )
          break;
        if ( ++v24 >= v21 )
          goto LABEL_25;
      }
      if ( v24 >= 0x100 )
        goto LABEL_225;
      Str[v24] = 0;
    }
LABEL_25:
    for ( i = Str; (unsigned __int8)*i <= 0x20u && _bittest64(&v17, (unsigned __int8)*i); ++i )
      ;
    v27 = strlen(i);
    v28 = &i[v27];
    if ( &i[v27] > i )
    {
      do
      {
        v29 = *(v28 - 1);
        v30 = v28 - 1;
        if ( v29 > 0x20u )
          break;
        if ( !_bittest64(&v17, v29) )
          break;
        --v28;
      }
      while ( v30 > i );
    }
    *v28 = 0;
    if ( *i == 0 )
      goto LABEL_132;
    v31 = strchr(i, 58);
    v32 = v31;
    if ( v31 == nullptr )
      goto LABEL_55;
    *v31 = 0;
    v33 = (unsigned __int8)*i;
    if ( (_BYTE)v33 == 0 || isalpha(v33) == 0 && *i != 95 )
      goto LABEL_75;
    v34 = 1;
    if ( i[1] == 0 )
    {
LABEL_42:
      if ( strlen(i) >= 0x18 )
        goto LABEL_75;
      if ( v16 == 0 )
      {
        if ( v15 >= 96 )
          goto LABEL_75;
        v35 = 28LL * v15;
        strcpy((char *)&EndPtr[2] + v35, i);
        v97 = ++v15;
        *(_DWORD *)((char *)&EndPtr[5] + v35) = v95;
      }
      i = v32 + 1;
      v17 = 0x100002600LL;
      while ( (unsigned __int8)*i <= 0x20u && _bittest64(&v17, (unsigned __int8)*i) )
        ++i;
      v36 = strlen(i);
      v37 = &i[v36];
      if ( &i[v36] > i )
      {
        do
        {
          v38 = *(v37 - 1);
          v39 = v37 - 1;
          if ( v38 > 0x20u )
            break;
          if ( !_bittest64(&v17, v38) )
            break;
          --v37;
        }
        while ( v39 > i );
      }
      *v37 = 0;
      if ( *i != 0 )
      {
LABEL_55:
        v40 = *i;
        for ( j = i; v40 != 0; v40 = *++i )
        {
          if ( v40 == 32 )
            break;
          if ( v40 == 9 )
            break;
        }
        if ( *i != 0 )
        {
          *i++ = 0;
          while ( (unsigned __int8)*i <= 0x20u && _bittest64(&v17, (unsigned __int8)*i) )
            ++i;
          v42 = strlen(i);
          v43 = &i[v42];
          if ( &i[v42] > i )
          {
            do
            {
              v44 = *(v43 - 1);
              v45 = v43 - 1;
              if ( v44 > 0x20u )
                break;
              if ( !_bittest64(&v17, v44) )
                break;
              --v43;
            }
            while ( v45 > i );
          }
          *v43 = 0;
          v46 = *i;
        }
        else
        {
          v46 = 0;
        }
        v47 = nullptr;
        if ( v46 != 0 )
          v47 = i;
        v48 = 0;
        while ( 1 )
        {
          v49 = 2LL * v48;
          if ( strcmp(j, (&off_140003350)[2 * v48]) == 0 )
            break;
          if ( ++v48 >= 30 )
            goto LABEL_75;
        }
        if ( v48 < 0 )
          goto LABEL_75;
        v52 = dword_14000335C[4 * v48];
        LOWORD(v53) = 0;
        LOWORD(v54) = 0;
        if ( v52 == 0 )
        {
          if ( v47 != nullptr )
            goto LABEL_75;
          v55 = 1;
          goto LABEL_115;
        }
        if ( (unsigned int)(v52 - 1) > 1 )
        {
          if ( v47 == nullptr || *v47 == 0 || isalpha((unsigned __int8)*v47) == 0 && *v47 != 95 )
            goto LABEL_75;
          v56 = 1;
          if ( v47[1] != 0 )
          {
            while ( isalnum((unsigned __int8)v47[v56]) != 0 || v47[v56] == 95 )
            {
              if ( v47[++v56] == 0 )
                goto LABEL_93;
            }
            goto LABEL_75;
          }
LABEL_93:
          if ( v98 == 1 )
          {
            v57 = 0;
            if ( v97 <= 0 )
              goto LABEL_75;
            while ( strcmp((const char *)&EndPtr[2] + 28 * v57, v47) != 0 )
            {
              if ( ++v57 >= v97 )
                goto LABEL_75;
            }
            v54 = *((_DWORD *)&EndPtr[5] + 7 * v57);
            if ( v54 > 0xFFFF )
              goto LABEL_75;
          }
          v55 = 3;
          goto LABEL_115;
        }
        if ( v47 == nullptr
          || (v58 = *v47, EndPtr[0] = nullptr, v58 <= 0x2Du) && (v59 = 0x280000000001LL, _bittest64(&v59, v58))
          || (v53 = strtoull(v47, EndPtr, 0), EndPtr[0] == v47)
          || *EndPtr[0] != 0 )
        {
          v12 = v96;
          v50 = 0;
          v51 = 0;
          goto LABEL_77;
        }
        v60 = 0xFFFF;
        v61 = dword_140003358[4 * v48];
        if ( (unsigned int)(v61 - 1) > 1 && v52 == 1 )
          v60 = 15;
        if ( v53 > v60 )
          goto LABEL_75;
        if ( v61 == 1 )
        {
          v62 = v53 > 0xFF;
        }
        else
        {
          if ( v61 == 2 )
          {
            v55 = 3;
LABEL_115:
            if ( v98 == 1 )
            {
              v63 = v95;
              if ( (unsigned __int64)v95 + v55 > 0x10000 )
              {
                v12 = v96;
                v50 = 0;
                v51 = 1;
                goto LABEL_77;
              }
              v64 = Buffer;
              *((_BYTE *)Buffer + v95) = dword_140003358[2 * v49];
              v65 = dword_140003358[2 * v49];
              v66 = v95 + 1;
              v67 = v66;
              if ( v65 == 1 )
              {
                if ( v55 != 2 )
                {
                  v64[v95] = 2;
                  v64[v95 + 2] = BYTE1(v53);
                }
                v64[v66] = v53;
              }
              else if ( v65 == 2 )
              {
                v64[v66] = v53;
                v64[v95 + 2] = BYTE1(v53);
              }
              else if ( v52 == 1 )
              {
                v64[v66] = v53;
              }
              else
              {
                v68 = v95 + 2;
                if ( v52 == 2 )
                {
                  v64[v67] = v53;
                  v64[v68] = BYTE1(v53);
                }
                else
                {
                  v64[v67] = v54;
                  v64[v68] = BYTE1(v54);
                }
              }
            }
            else
            {
              v63 = v95;
            }
            v12 = v96;
            v18 = v55 + v63;
            v95 = v18;
            if ( v18 > 0xFFFF )
              goto LABEL_76;
            v15 = v97;
            v16 = v98;
            v17 = 0x100002600LL;
            goto LABEL_133;
          }
          v62 = v52 != 1;
        }
        v55 = v62 + 2;
        goto LABEL_115;
      }
      v12 = v96;
LABEL_132:
      v18 = v95;
LABEL_133:
      v14 = v101;
      v20 = v99;
      if ( v19 >= v101 )
        goto LABEL_134;
      continue;
    }
    break;
  }
  while ( isalnum((unsigned __int8)i[v34]) != 0 || i[v34] == 95 )
  {
    if ( i[++v34] == 0 )
      goto LABEL_42;
  }
LABEL_75:
  v12 = v96;
LABEL_76:
  v50 = 0;
  v51 = 0;
LABEL_77:
  if ( (_DWORD)v99 != 0 )
  {
    if ( v51 != 0 )
LABEL_79:
      puts("ERR big");
    else
      sub_140001010("ERR asm %d\n", v99);
    free(v12);
    free(Buffer);
    return 2;
  }
  if ( v51 != 0 )
    goto LABEL_79;
LABEL_136:
  v69 = _acrt_iob_func(1u);
  fwrite(Buffer, 1u, v50, v69);
  free(v12);
  free(Buffer);
  return 0;
}

// ---- 0x140001F87 nullsub_1 (size=1) ----
void nullsub_1()
{
  ;
}

// ---- 0x140001F8F nullsub_2 (size=1) ----
void nullsub_2()
{
  ;
}

// ---- 0x140002540 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140002588 nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140002AF0 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002B10 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
