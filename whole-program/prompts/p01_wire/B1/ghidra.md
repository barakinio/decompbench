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

- Program: `p01_wire`
- Variant: `B1`
- Decompiler track: `ghidra`

Reconstruct the original program as a single C11 source file. The full decompiler output, binary context, and CLI contract follow. Nothing has been truncated.

---

## Binary context

# Binary context: p01_wire / B1

## File
- binary: `p01_wire.exe`
- sha256: `5788a9bd40772ff693d1a9720fdbb5428cdeed8f98106f04628400a531f58895`
- size: 16896 bytes
- format: PE32+, machine=0x8664 (x86-64)
- subsystem: 3 (console)
- image base: 0x140000000
- entry point: RVA 0x21B4 (VA 0x1400021B4)
- linker version: 14.50, OS version: 6.0
- DllCharacteristics: 0x8160 (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, TERMINAL_SERVER_AWARE/CET_COMPAT)
- debug directory in artifact: yes (not used, stripped before decompilation)
- PDB file beside artifact: yes (never loaded)

## Sections

| name | VA | vsize | raw | entropy | characteristics |
|---|---|---|---|---|---|
| .text | 0x140001000 | 0x1FEC | 0x2000 | 6.193 | CNT_CODE, MEM_EXECUTE, MEM_READ |
| .rdata | 0x140003000 | 0x149E | 0x1600 | 4.101 | CNT_INITIALIZED_DATA, MEM_READ |
| .data | 0x140005000 | 0x140 | 0x200 | 0.532 | CNT_INITIALIZED_DATA, MEM_READ, MEM_WRITE |
| .pdata | 0x140006000 | 0x33C | 0x400 | 3.517 | CNT_INITIALIZED_DATA, MEM_READ |
| .reloc | 0x140007000 | 0x2C | 0x200 | 0.657 | CNT_INITIALIZED_DATA, MEM_DISCARDABLE, MEM_READ |

## Imports

- **KERNEL32.dll** (8): `QueryPerformanceCounter`, `GetCurrentProcessId`, `GetCurrentThreadId`, `GetSystemTimeAsFileTime`, `InitializeSListHead`, `SetUnhandledExceptionFilter`, `GetStartupInfoW`, `GetModuleHandleW`
- **VCRUNTIME140.dll** (6): `memcpy`, `__C_specific_handler`, `__std_type_info_destroy_list`, `__current_exception`, `__current_exception_context`, `memset`
- **api-ms-win-crt-stdio-l1-1-0.dll** (10): `fread`, `fwrite`, `_set_fmode`, `putchar`, `_setmode`, `__stdio_common_vfprintf`, `_fileno`, `__acrt_iob_func`, `__p__commode`, `puts`
- **api-ms-win-crt-heap-l1-1-0.dll** (4): `realloc`, `malloc`, `_set_new_mode`, `free`
- **api-ms-win-crt-convert-l1-1-0.dll** (1): `strtoul`
- **api-ms-win-crt-runtime-l1-1-0.dll** (21): `terminate`, `_seh_filter_exe`, `_set_app_type`, `_crt_at_quick_exit`, `_configure_narrow_argv`, `_initialize_narrow_environment`, `_get_initial_narrow_environment`, `_initterm`, `_initterm_e`, `exit`, `_exit`, `_crt_atexit`, `__p___argc`, `__p___argv`, `_cexit`, `_c_exit`, `_register_thread_local_exe_atexit_callback`, `_execute_onexit_table`, `_register_onexit_function`, `_initialize_onexit_table`, `_seh_filter_dll`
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

155 printable runs (ASCII or UTF-16LE, length >= 2), including repeated addresses and possible false positives.

| VA | section | encoding | text |
|---|---|---|---|
| 0x140003010 | .rdata | ascii | `0@` |
| 0x140003018 | .rdata | ascii | `F@` |
| 0x140003020 | .rdata | ascii | `\`@` |
| 0x140003028 | .rdata | ascii | `v@` |
| 0x140003068 | .rdata | ascii | ` A` |
| 0x140003070 | .rdata | ascii | `>A` |
| 0x1400030A0 | .rdata | ascii | `&C` |
| 0x140003100 | .rdata | ascii | `6B` |
| 0x140003108 | .rdata | ascii | `XB` |
| 0x140003110 | .rdata | ascii | `zB` |
| 0x140003168 | .rdata | ascii | `tC` |
| 0x140003170 | .rdata | ascii | `XC` |
| 0x140003178 | .rdata | ascii | `FC` |
| 0x140003188 | .rdata | ascii | `vA` |
| 0x140003190 | .rdata | ascii | `~A` |
| 0x1400031B8 | .rdata | ascii | `lA` |
| 0x1400031C0 | .rdata | ascii | `ZA` |
| 0x1400031C8 | .rdata | ascii | `6C` |
| 0x1400031E0 | .rdata | ascii | ` )` |
| 0x1400031E8 | .rdata | ascii | ` )` |
| 0x140003210 | .rdata | ascii | `\`.` |
| 0x140003270 | .rdata | ascii | `ERR mem` |
| 0x140003278 | .rdata | ascii | `ERR line %lu` |
| 0x140003288 | .rdata | ascii | `ERR hdr` |
| 0x140003290 | .rdata | ascii | `ERR type` |
| 0x1400032A0 | .rdata | ascii | `ERR trunc` |
| 0x1400032B0 | .rdata | ascii | `ERR crc` |
| 0x1400032B8 | .rdata | ascii | `ERR len` |
| 0x1400032C0 | .rdata | ascii | `type=%u flags=%u len=%zu data=` |
| 0x1400032E0 | .rdata | ascii | `%02x` |
| 0x1400032E8 | .rdata | ascii | `enc` |
| 0x1400032EC | .rdata | ascii | `dec` |
| 0x1400032F0 | .rdata | ascii | `ERR usage` |
| 0x140003368 | .rdata | ascii | `@P` |
| 0x140003610 | .rdata | ascii | `d6` |
| 0x140003618 | .rdata | ascii | `D"` |
| 0x14000361C | .rdata | ascii | `]"` |
| 0x140003620 | .rdata | ascii | `s"` |
| 0x140003624 | .rdata | ascii | `3%` |
| 0x140003628 | .rdata | ascii | `$)` |
| 0x14000362C | .rdata | ascii | `()` |
| 0x140003640 | .rdata | ascii | `0*` |
| 0x140003648 | .rdata | ascii | `5+` |
| 0x14000364C | .rdata | ascii | `h+` |
| 0x140003658 | .rdata | ascii | `N-` |
| 0x14000366C | .rdata | ascii | `h/` |
| 0x1400039D7 | .rdata | ascii | `\`!` |
| 0x140003A94 | .rdata | ascii | `t:` |
| 0x140003AA8 | .rdata | ascii | `t:` |
| 0x140003ABB | .rdata | ascii | `0!)` |
| 0x140003B58 | .rdata | ascii | `!B` |
| 0x140003B60 | .rdata | ascii | `:T` |
| 0x140003B70 | .rdata | ascii | `H;` |
| 0x140003B84 | .rdata | ascii | `H;` |
| 0x140003B94 | .rdata | ascii | `H;` |
| 0x140003BE3 | .rdata | ascii | `pf.` |
| 0x140003C3C | .rdata | ascii | `f.` |
| 0x140003D6C | .rdata | ascii | ` >` |
| 0x140003D80 | .rdata | ascii | `h>` |
| 0x140003D8C | .rdata | ascii | `HA` |
| 0x140003D90 | .rdata | ascii | `H0` |
| 0x140003DDC | .rdata | ascii | `:D` |
| 0x140003DF0 | .rdata | ascii | `\\D` |
| 0x140003E04 | .rdata | ascii | `\|D` |
| 0x140003E30 | .rdata | ascii | `0@` |
| 0x140003E38 | .rdata | ascii | `F@` |
| 0x140003E40 | .rdata | ascii | `\`@` |
| 0x140003E48 | .rdata | ascii | `v@` |
| 0x140003E88 | .rdata | ascii | ` A` |
| 0x140003E90 | .rdata | ascii | `>A` |
| 0x140003EC0 | .rdata | ascii | `&C` |
| 0x140003F20 | .rdata | ascii | `6B` |
| 0x140003F28 | .rdata | ascii | `XB` |
| 0x140003F30 | .rdata | ascii | `zB` |
| 0x140003F88 | .rdata | ascii | `tC` |
| 0x140003F90 | .rdata | ascii | `XC` |
| 0x140003F98 | .rdata | ascii | `FC` |
| 0x140003FA8 | .rdata | ascii | `vA` |
| 0x140003FB0 | .rdata | ascii | `~A` |
| 0x140003FD8 | .rdata | ascii | `lA` |
| 0x140003FE0 | .rdata | ascii | `ZA` |
| 0x140003FE8 | .rdata | ascii | `6C` |
| 0x140004002 | .rdata | ascii | `QueryPerformanceCounter` |
| 0x14000401C | .rdata | ascii | `GetCurrentProcessId` |
| 0x140004032 | .rdata | ascii | `GetCurrentThreadId` |
| 0x140004048 | .rdata | ascii | `GetSystemTimeAsFileTime` |
| 0x140004062 | .rdata | ascii | `InitializeSListHead` |
| 0x140004078 | .rdata | ascii | `SetUnhandledExceptionFilter` |
| 0x140004096 | .rdata | ascii | `GetStartupInfoW` |
| 0x1400040A8 | .rdata | ascii | `GetModuleHandleW` |
| 0x1400040BA | .rdata | ascii | `KERNEL32.dll` |
| 0x1400040CA | .rdata | ascii | `memcpy` |
| 0x1400040D4 | .rdata | ascii | `__C_specific_handler` |
| 0x1400040EC | .rdata | ascii | `__std_type_info_destroy_list` |
| 0x14000410C | .rdata | ascii | `__current_exception` |
| 0x140004122 | .rdata | ascii | `__current_exception_context` |
| 0x14000413C | .rdata | utf16 | `t>` |
| 0x140004140 | .rdata | ascii | `memset` |
| 0x140004148 | .rdata | ascii | `VCRUNTIME140.dll` |
| 0x14000415C | .rdata | ascii | `__acrt_iob_func` |
| 0x14000416A | .rdata | utf16 | `c&` |
| 0x14000416E | .rdata | ascii | `_fileno` |
| 0x140004178 | .rdata | ascii | `fread` |
| 0x140004180 | .rdata | ascii | `fwrite` |
| 0x14000418A | .rdata | ascii | `putchar` |
| 0x140004194 | .rdata | ascii | `puts` |
| 0x14000419C | .rdata | ascii | `__stdio_common_vfprintf` |
| 0x1400041B6 | .rdata | ascii | `free` |
| 0x1400041BE | .rdata | ascii | `malloc` |
| 0x1400041C8 | .rdata | ascii | `realloc` |
| 0x1400041CE | .rdata | utf16 | `cd` |
| 0x1400041D2 | .rdata | ascii | `strtoul` |
| 0x1400041D8 | .rdata | utf16 | `lW` |
| 0x1400041DC | .rdata | ascii | `_setmode` |
| 0x1400041E8 | .rdata | ascii | `_seh_filter_exe` |
| 0x1400041F6 | .rdata | utf16 | `eB` |
| 0x1400041FA | .rdata | ascii | `_set_app_type` |
| 0x14000420A | .rdata | ascii | `__setusermatherr` |
| 0x14000421E | .rdata | ascii | `_configure_narrow_argv` |
| 0x140004238 | .rdata | ascii | `_initialize_narrow_environment` |
| 0x14000425A | .rdata | ascii | `_get_initial_narrow_environment` |
| 0x140004278 | .rdata | utf16 | `t6` |
| 0x14000427C | .rdata | ascii | `_initterm` |
| 0x140004284 | .rdata | utf16 | `m7` |
| 0x140004288 | .rdata | ascii | `_initterm_e` |
| 0x140004292 | .rdata | utf16 | `eU` |
| 0x140004296 | .rdata | ascii | `exit` |
| 0x14000429E | .rdata | ascii | `_exit` |
| 0x1400042A2 | .rdata | utf16 | `tT` |
| 0x1400042A6 | .rdata | ascii | `_set_fmode` |
| 0x1400042B4 | .rdata | ascii | `__p___argc` |
| 0x1400042C2 | .rdata | ascii | `__p___argv` |
| 0x1400042D0 | .rdata | ascii | `_cexit` |
| 0x1400042DA | .rdata | ascii | `_c_exit` |
| 0x1400042E0 | .rdata | utf16 | `t=` |
| 0x1400042E4 | .rdata | ascii | `_register_thread_local_exe_atexit_callback` |
| 0x140004312 | .rdata | ascii | `_configthreadlocale` |
| 0x140004328 | .rdata | ascii | `_set_new_mode` |
| 0x140004338 | .rdata | ascii | `__p__commode` |
| 0x140004348 | .rdata | ascii | `_seh_filter_dll` |
| 0x140004356 | .rdata | utf16 | `l4` |
| 0x14000435A | .rdata | ascii | `_initialize_onexit_table` |
| 0x140004376 | .rdata | ascii | `_register_onexit_function` |
| 0x14000438E | .rdata | utf16 | `n"` |
| 0x140004392 | .rdata | ascii | `_execute_onexit_table` |
| 0x1400043AA | .rdata | ascii | `_crt_atexit` |
| 0x1400043B8 | .rdata | ascii | `_crt_at_quick_exit` |
| 0x1400043CE | .rdata | ascii | `terminate` |
| 0x1400043D8 | .rdata | ascii | `api-ms-win-crt-stdio-l1-1-0.dll` |
| 0x1400043F8 | .rdata | ascii | `api-ms-win-crt-heap-l1-1-0.dll` |
| 0x140004418 | .rdata | ascii | `api-ms-win-crt-convert-l1-1-0.dll` |
| 0x14000443A | .rdata | ascii | `api-ms-win-crt-runtime-l1-1-0.dll` |
| 0x14000445C | .rdata | ascii | `api-ms-win-crt-math-l1-1-0.dll` |
| 0x14000447C | .rdata | ascii | `api-ms-win-crt-locale-l1-1-0.dll` |
| 0x140005081 | .data | ascii | `] ` |

## Addressed data (hex, little endian)
Initialized bytes only. Debug records are zeroed. Section tails beyond the initialized bytes are zero-filled.
Rows show the starting VA, then up to 16 bytes. Numeric addresses match the pseudo-C.

.rdata
~~~
140003000  00400000 00000000 1a400000 00000000
140003010  30400000 00000000 46400000 00000000
140003020  60400000 00000000 76400000 00000000
140003030  94400000 00000000 a6400000 00000000
140003040  00000000 00000000 c8400000 00000000
140003050  d2400000 00000000 ea400000 00000000
140003060  0a410000 00000000 20410000 00000000
140003070  3e410000 00000000 00000000 00000000
140003080  d0410000 00000000 00000000 00000000
140003090  c6410000 00000000 bc410000 00000000
1400030A0  26430000 00000000 b4410000 00000000
1400030B0  00000000 00000000 10430000 00000000
1400030C0  00000000 00000000 08420000 00000000
1400030D0  00000000 00000000 cc430000 00000000
1400030E0  e6410000 00000000 f8410000 00000000
1400030F0  b6430000 00000000 1c420000 00000000
140003100  36420000 00000000 58420000 00000000
140003110  7a420000 00000000 86420000 00000000
140003120  94420000 00000000 9c420000 00000000
140003130  a8430000 00000000 b2420000 00000000
140003140  c0420000 00000000 ce420000 00000000
140003150  d8420000 00000000 e2420000 00000000
140003160  90430000 00000000 74430000 00000000
140003170  58430000 00000000 46430000 00000000
140003180  00000000 00000000 76410000 00000000
140003190  7e410000 00000000 a4420000 00000000
1400031A0  88410000 00000000 da410000 00000000
1400031B0  9a410000 00000000 6c410000 00000000
1400031C0  5a410000 00000000 36430000 00000000
1400031D0  92410000 00000000 00000000 00000000
1400031E0  20290040 01000000 20290040 01000000
1400031F0  902f0040 01000000 b02f0040 01000000
140003200  b02f0040 01000000 00000000 00000000
140003210  602e0040 01000000 00000000 00000000
140003220  781f0040 01000000 00000000 00000000
140003230  00000000 00000000 b01e0040 01000000
140003240  681f0040 01000000 00000000 00000000
140003250  00000000 00000000 00000000 00000000
140003260  00000000 00000000 00000000 00000000
140003270  45525220 6d656d00 45525220 6c696e65
140003280  20256c75 0a000000 45525220 68647200
140003290  45525220 74797065 00000000 00000000
1400032A0  45525220 7472756e 63000000 00000000
1400032B0  45525220 63726300 45525220 6c656e00
1400032C0  74797065 3d257520 666c6167 733d2575
1400032D0  206c656e 3d257a75 20646174 613d0000
1400032E0  25303278 00000000 656e6300 64656300
1400032F0  45525220 75736167 65000000 00000000
140003300  ffffffff ffffffff ffffffff ffffffff
140003310  40010000 00000000 00000000 00000000
140003320  00000000 00000000 00000000 00000000
140003330  00000000 00000000 00000000 00000000
140003340  00000000 00000000 00000000 00000000
140003350  00000000 00000000 00000000 00000000
140003360  00000000 00000000 40500040 01000000
140003370  00000000 00000000 00000000 00000000
140003380  e0310040 01000000 f0310040 01000000
140003390  00000000 00000000 00000000 00000000
1400033A0  00010000 00000000 00000000 00000000
1400033B0  00000000 00000000 00000000 00000000
1400033C0  00000000 00000000 00000000 00000000
1400033D0  00000000 00000000 00000000 00000000
1400033E0  00000000 00000000 00000000 00000000
1400033F0  00000000 00000000 00000000 00000000
140003400  00000000 00000000 00000000 00000000
140003410  00360040 01000000 00000000 00000000
140003420  00000000 00000000 e8310040 01000000
140003430  f8310040 01000000 00320040 01000000
140003440  08320040 01000000 10320040 01000000
140003450  00000000 00000000 00000000 00000000
140003460  00000000 00000000 00000000 00000000
140003470  00000000 00000000 00000000 00000000
140003480  00000000 00000000 00000000 00000000
140003490  00000000 00000000 00000000 00000000
1400034A0  00000000 00000000 00000000 00000000
1400034B0  00000000 00000000 00000000 00000000
1400034C0  00000000 00000000 00000000 00000000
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
140003600  18000000 03800380 18360000 4c000000
140003610  64360000 18000000 44220000 5d220000
140003620  73220000 33250000 24290000 28290000
140003630  90290000 a8290000 dc290000 f8290000
140003640  302a0000 e92a0000 352b0000 682b0000
140003650  dd2c0000 ec2c0000 4e2d0000 9e2d0000
140003660  f32d0000 00100000 301e0000 682f0000
140003670  18000000 b62f0000 36000000 00000000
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
140003760  00000000 00000000 00000000 00000000
140003770  00000000 00000000 00000000 00000000
140003780  00000000 00000000 00000000 00000000
140003790  00000000 00000000 00000000 00000000
1400037A0  00000000 00000000 00000000 00000000
1400037B0  00000000 00000000 00000000 00000000
1400037C0  00000000 00000000 00000000 00000000
1400037D0  00000000 00000000 00000000 00000000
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
1400039D0  01060200 06320260 210d0400 0d740700
1400039E0  05340600 90120000 cb120000 d0390000
1400039F0  21000000 90120000 cb120000 d0390000
140003A00  01160700 164212f0 10c00e70 0d600c50
140003A10  0b300000 21050200 05d40c00 c0100000
140003A20  c1110000 003a0000 21050400 05e40400
140003A30  00d40c00 c0100000 c1110000 003a0000
140003A40  21000000 c0100000 c1110000 003a0000
140003A50  01050200 05340100 01090500 09620570
140003A60  04600350 02300000 011b0400 1b521770
140003A70  16601530 01100600 10740800 10340700
140003A80  10320ce0 21050200 05640600 001e0000
140003A90  391e0000 743a0000 21000200 00640600
140003AA0  001e0000 391e0000 743a0000 010f0600
140003AB0  0f011500 08e00670 05500430 21290800
140003AC0  29f41200 1ed41300 13c41400 08641d00
140003AD0  a0160000 09170000 ac3a0000 21000000
140003AE0  a0160000 09170000 ac3a0000 010d0500
140003AF0  0da209f0 07c00570 04500000 210d0400
140003B00  0de40800 05640900 90140000 d0140000
140003B10  ec3a0000 21050200 05340a00 d0140000
140003B20  f1140000 fc3a0000 21000000 d0140000
140003B30  f1140000 fc3a0000 21000000 90140000
140003B40  d0140000 ec3a0000 010a0500 0ac206c0
140003B50  04700360 02300000 21420600 42e40b00
140003B60  3a540c00 05f40a00 c01a0000 801b0000
140003B70  483b0000 21000200 00f40a00 c01a0000
140003B80  801b0000 483b0000 21000000 c01a0000
140003B90  801b0000 483b0000 01040100 04420000
140003BA0  01040100 04420000 01060200 06320230
140003BB0  010a0400 0a340600 0a320670 01060200
140003BC0  06320230 01040100 04420000 01040100
140003BD0  04420000 090f0600 0f640900 0f340800
140003BE0  0f520b70 662e0000 02000000 d11f0000
140003BF0  d6200000 b62f0000 d6200000 0a210000
140003C00  1c210000 b62f0000 d6200000 01060200
140003C10  06320250 01040100 04420000 01040100
140003C20  04420000 01040100 04420000 01060200
140003C30  06320230 09040100 04220000 662e0000
140003C40  01000000 8b240000 15250000 d42f0000
140003C50  15250000 01020100 02500000 01040100
140003C60  04420000 01060200 06320230 01040100
140003C70  04420000 01060200 06320230 01060200
140003C80  06320230 01140800 14640800 14540700
140003C90  14340600 14321070 01040100 04420000
140003CA0  01040100 04420000 01040100 04420000
140003CB0  01040100 04420000 01040100 04420000
140003CC0  01040100 04420000 010d0400 0d340a00
140003CD0  0d520650 01090200 09320250 01040100
140003CE0  04420000 01070200 07011300 01040100
140003CF0  04420000 010a0400 0a340600 0a320670
140003D00  010a0400 0a340600 0a320670 010a0400
140003D10  0a340600 0a320670 01040100 04420000
140003D20  01040100 04420000 01040100 04420000
140003D30  01040100 04420000 01040100 04420000
140003D40  01040100 04420000 01140800 14640700
140003D50  14540600 14340500 14121070 00000000
140003D60  01000000 00000000 01000000 203e0000
140003D70  00000000 00000000 ba400000 00300000
140003D80  683e0000 00000000 00000000 48410000
140003D90  48300000 a83f0000 00000000 00000000
140003DA0  d8430000 88310000 b03e0000 00000000
140003DB0  00000000 f8430000 90300000 a03e0000
140003DC0  00000000 00000000 18440000 80300000
140003DD0  f83e0000 00000000 00000000 3a440000
140003DE0  d8300000 e83e0000 00000000 00000000
140003DF0  5c440000 c8300000 d83e0000 00000000
140003E00  00000000 7c440000 b8300000 00000000
140003E10  00000000 00000000 00000000 00000000
140003E20  00400000 00000000 1a400000 00000000
140003E30  30400000 00000000 46400000 00000000
140003E40  60400000 00000000 76400000 00000000
140003E50  94400000 00000000 a6400000 00000000
140003E60  00000000 00000000 c8400000 00000000
140003E70  d2400000 00000000 ea400000 00000000
140003E80  0a410000 00000000 20410000 00000000
140003E90  3e410000 00000000 00000000 00000000
140003EA0  d0410000 00000000 00000000 00000000
140003EB0  c6410000 00000000 bc410000 00000000
140003EC0  26430000 00000000 b4410000 00000000
140003ED0  00000000 00000000 10430000 00000000
140003EE0  00000000 00000000 08420000 00000000
140003EF0  00000000 00000000 cc430000 00000000
140003F00  e6410000 00000000 f8410000 00000000
140003F10  b6430000 00000000 1c420000 00000000
140003F20  36420000 00000000 58420000 00000000
140003F30  7a420000 00000000 86420000 00000000
140003F40  94420000 00000000 9c420000 00000000
140003F50  a8430000 00000000 b2420000 00000000
140003F60  c0420000 00000000 ce420000 00000000
140003F70  d8420000 00000000 e2420000 00000000
140003F80  90430000 00000000 74430000 00000000
140003F90  58430000 00000000 46430000 00000000
140003FA0  00000000 00000000 76410000 00000000
140003FB0  7e410000 00000000 a4420000 00000000
140003FC0  88410000 00000000 da410000 00000000
140003FD0  9a410000 00000000 6c410000 00000000
140003FE0  5a410000 00000000 36430000 00000000
140003FF0  92410000 00000000 00000000 00000000
140004000  80045175 65727950 6572666f 726d616e
140004010  6365436f 756e7465 72004102 47657443
140004020  75727265 6e745072 6f636573 73496400
140004030  45024765 74437572 72656e74 54687265
140004040  61644964 00001903 47657453 79737465
140004050  6d54696d 65417346 696c6554 696d6500
140004060  9903496e 69746961 6c697a65 534c6973
140004070  74486561 6400b705 53657455 6e68616e
140004080  646c6564 45786365 7074696f 6e46696c
140004090  74657200 00034765 74537461 72747570
1400040A0  496e666f 5700a402 4765744d 6f64756c
1400040B0  6548616e 646c6557 00004b45 524e454c
1400040C0  33322e64 6c6c0000 3c006d65 6d637079
1400040D0  00000800 5f5f435f 73706563 69666963
1400040E0  5f68616e 646c6572 00002500 5f5f7374
1400040F0  645f7479 70655f69 6e666f5f 64657374
140004100  726f795f 6c697374 00001b00 5f5f6375
140004110  7272656e 745f6578 63657074 696f6e00
140004120  1c005f5f 63757272 656e745f 65786365
140004130  7074696f 6e5f636f 6e746578 74003e00
140004140  6d656d73 65740000 56435255 4e54494d
140004150  45313430 2e646c6c 00000000 5f5f6163
140004160  72745f69 6f625f66 756e6300 26005f66
140004170  696c656e 6f008300 66726561 64008a00
140004180  66777269 74650000 92007075 74636861
140004190  72009300 70757473 00000300 5f5f7374
1400041A0  64696f5f 636f6d6d 6f6e5f76 66707269
1400041B0  6e746600 18006672 65650000 19006d61
1400041C0  6c6c6f63 00001a00 7265616c 6c6f6300
1400041D0  64007374 72746f75 6c005700 5f736574
1400041E0  6d6f6465 00004000 5f736568 5f66696c
1400041F0  7465725f 65786500 42005f73 65745f61
140004200  70705f74 79706500 09005f5f 73657475
140004210  7365726d 61746865 72720000 18005f63
140004220  6f6e6669 67757265 5f6e6172 726f775f
140004230  61726776 00003300 5f696e69 7469616c
140004240  697a655f 6e617272 6f775f65 6e766972
140004250  6f6e6d65 6e740000 28005f67 65745f69
140004260  6e697469 616c5f6e 6172726f 775f656e
140004270  7669726f 6e6d656e 74003600 5f696e69
140004280  74746572 6d003700 5f696e69 74746572
140004290  6d5f6500 55006578 69740000 23005f65
1400042A0  78697400 54005f73 65745f66 6d6f6465
1400042B0  00000400 5f5f705f 5f5f6172 67630000
1400042C0  05005f5f 705f5f5f 61726776 00001600
1400042D0  5f636578 69740000 15005f63 5f657869
1400042E0  74003d00 5f726567 69737465 725f7468
1400042F0  72656164 5f6c6f63 616c5f65 78655f61
140004300  74657869 745f6361 6c6c6261 636b0000
140004310  08005f63 6f6e6669 67746872 6561646c
140004320  6f63616c 65001600 5f736574 5f6e6577
140004330  5f6d6f64 65000100 5f5f705f 5f636f6d
140004340  6d6f6465 00003f00 5f736568 5f66696c
140004350  7465725f 646c6c00 34005f69 6e697469
140004360  616c697a 655f6f6e 65786974 5f746162
140004370  6c650000 3c005f72 65676973 7465725f
140004380  6f6e6578 69745f66 756e6374 696f6e00
140004390  22005f65 78656375 74655f6f 6e657869
1400043A0  745f7461 626c6500 1e005f63 72745f61
1400043B0  74657869 74001d00 5f637274 5f61745f
1400043C0  71756963 6b5f6578 69740000 67007465
1400043D0  726d696e 61746500 6170692d 6d732d77
1400043E0  696e2d63 72742d73 7464696f 2d6c312d
1400043F0  312d302e 646c6c00 6170692d 6d732d77
140004400  696e2d63 72742d68 6561702d 6c312d31
140004410  2d302e64 6c6c0000 6170692d 6d732d77
140004420  696e2d63 72742d63 6f6e7665 72742d6c
140004430  312d312d 302e646c 6c006170 692d6d73
140004440  2d77696e 2d637274 2d72756e 74696d65
140004450  2d6c312d 312d302e 646c6c00 6170692d
140004460  6d732d77 696e2d63 72742d6d 6174682d
140004470  6c312d31 2d302e64 6c6c0000 6170692d
140004480  6d732d77 696e2d63 72742d6c 6f63616c
140004490  652d 6c312d31 2d302e64 6c6c0000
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
140005130  00000000 00000000 00000000 00000000
~~~

## Possible string pointers
Slot VA -> target VA, text, next eight bytes at slot+8 (hex, little endian).
~~~
140003380 -> 1400031E0 " )"  f0310040 01000000
140003428 -> 1400031E8 " )"  f8310040 01000000
140003448 -> 140003210 "`."  00000000 00000000
~~~

## Call sites near possible format strings
Windows x64 argument registers start with RCX, RDX, R8, R9. Check these excerpts for values omitted from pseudo-C.
~~~

140001526  mov rdx,r14
140001529  mov qword ptr [rsp+20h],rax
14000152E  sub rdx,rsi
140001531  mov qword ptr [rsp+0000000000000090h],r12
140001539  lea r9,[rsp+0000000000000088h]
140001541  mov byte ptr [rsp+0000000000000088h],bpl
140001549  lea r8,[rsp+0000000000000098h]
140001551  mov byte ptr [rsp+0000000000000080h],bpl
140001559  call 00000001400010C0
14000155E  test eax,eax
140001560  jne 00000001400015EB
140001566  movzx r8d,byte ptr [rsp+0000000000000080h]
14000156F  lea rcx,[00000001400032C0h]
140001576  movzx edx,byte ptr [rsp+0000000000000088h]
14000157E  mov r9,qword ptr [rsp+0000000000000090h]
140001586  call 0000000140001DA0
14000158B  mov rax,qword ptr [rsp+0000000000000090h]
140001593  test rax,rax
140001596  jne 00000001400015A5
140001598  mov ecx,2Dh
14000159D  call qword ptr [00000001400031A0h]
1400015A3  jmp 00000001400015CD
1400015A5  mov rbx,r12
1400015A8  test rax,rax
1400015AB  je 00000001400015CD
1400015AD  nop dword ptr [rax]
1400015B0  movzx edx,byte ptr [rdi+rbx]
1400015B4  lea rcx,[00000001400032E0h]
1400015BB  call 0000000140001DA0

1400019BD  mov ecx,1
1400019C2  call qword ptr [00000001400031C0h]
1400019C8  mov r8,rbx
1400019CB  mov edx,1
1400019D0  mov r9,rax
1400019D3  mov rcx,rbp
1400019D6  call qword ptr [0000000140003190h]
1400019DC  xor r14d,r14d
1400019DF  cmp rsi,r15
1400019E2  jb 0000000140001743
1400019E8  jmp 00000001400019FF
1400019EA  mov edx,r13d
1400019ED  lea rcx,[0000000140003278h]
1400019F4  call 0000000140001DA0

140001C03  mov rdx,r14
140001C06  mov qword ptr [rsp+20h],rax
140001C0B  sub rdx,rbp
140001C0E  mov qword ptr [rsp+00000000000000A8h],r12
140001C16  lea r9,[rsp+00000000000000A0h]
140001C1E  mov byte ptr [rsp+00000000000000A0h],sil
140001C26  lea r8,[rsp+40h]
140001C2B  mov byte ptr [rsp+0000000000000090h],sil
140001C33  call 00000001400010C0
140001C38  test eax,eax
140001C3A  jne 0000000140001CC8
140001C40  movzx r8d,byte ptr [rsp+0000000000000090h]
140001C49  lea rcx,[00000001400032C0h]
140001C50  movzx edx,byte ptr [rsp+00000000000000A0h]
140001C58  mov r9,qword ptr [rsp+00000000000000A8h]
140001C60  call 0000000140001DA0
140001C65  mov rax,qword ptr [rsp+00000000000000A8h]
140001C6D  test rax,rax
140001C70  jne 0000000140001C7F
140001C72  mov ecx,2Dh
140001C77  call qword ptr [00000001400031A0h]
140001C7D  jmp 0000000140001CAD
140001C7F  mov rbx,r12
140001C82  test rax,rax
140001C85  je 0000000140001CAD
140001C87  nop word ptr [rax+rax+0000000000000000h]
140001C90  movzx edx,byte ptr [rdi+rbx]
140001C94  lea rcx,[00000001400032E0h]
140001C9B  call 0000000140001DA0
~~~

---

## CLI contract

# p01_wire — CLI contract

    p01_wire enc
    p01_wire dec

`enc` reads text lines of the form `TYPE URGENT ACK HEX` and writes binary
frames to stdout. The first three fields are decimal. Use `-` for empty data.
`dec` reads binary frames and prints one line per frame in this format.

    type=<t> flags=<f> len=<n> data=<lowercase hex or ->

Exit 0 on success. Errors go to stdout.

- 2 for `ERR usage`, `ERR line <n>`, `ERR hdr` or `ERR type`
- 3 for `ERR crc` or `ERR mem`
- 4 for `ERR trunc`
- 5 for `ERR len`

Example: with `dec`, input bytes `0b 00 97 70` produce `type=3 flags=1 len=0 data=-`.

---

## Decompiler pseudo-C

/*
 * decompbench input
 * program: p01_wire
 * variant: B1
 * binary_sha256: 5788a9bd40772ff693d1a9720fdbb5428cdeed8f98106f04628400a531f58895
 * decompiler: Ghidra 11.4.2 (headless, default analyzers, DecompInterface)
 * note: debug directory removed before analysis; no PDB or symbols loaded
 */

// ---- 0x140001000 FUN_140001000 (size=188) ----

void FUN_140001000(longlong param_1,ulonglong param_2)

{
  ushort uVar1;
  ushort uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  uVar2 = 0xffff;
  if (param_2 != 0) {
    do {
      uVar2 = (ushort)*(byte *)(param_1 + uVar3) << 8 ^ uVar2;
      uVar1 = uVar2 * 2;
      if ((short)uVar2 < 0) {
        uVar1 = uVar1 ^ 0x8bb7;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar2 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar2 = uVar1 * 2;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < param_2);
  }
  return;
}

// ---- 0x1400010C0 FUN_1400010c0 (size=451) ----

undefined8
FUN_1400010c0(byte *param_1,ulonglong param_2,longlong *param_3,byte *param_4,byte *param_5,
             void *param_6,ulonglong *param_7)

{
  longlong lVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  undefined8 uVar5;
  byte bVar6;
  ulonglong uVar7;
  ulonglong _Size;
  bool bVar8;
  
  if (param_2 == 0) {
    return 3;
  }
  bVar2 = *param_1;
  if ((bVar2 & 0xc0) == 0) {
    if (5 < (bVar2 & 7)) {
      return 2;
    }
    if (param_2 < 2) {
      return 3;
    }
    _Size = 0;
    bVar6 = 0;
    uVar7 = 0;
    if (param_2 != 1) {
      while (uVar7 < 5) {
        bVar3 = param_1[uVar7 + 1];
        _Size = _Size | (ulonglong)(bVar3 & 0x7f) << (bVar6 & 0x3f);
        if (-1 < (char)bVar3) {
          if ((uVar7 != 0) && (bVar3 == 0)) {
            return 1;
          }
          if (uVar7 == 0xffffffffffffffff) {
            return 1;
          }
          if (_Size < 0x10001) {
            bVar8 = (bool)(bVar2 >> 5 & 1);
            if (0xff < _Size != bVar8) {
              return 1;
            }
            lVar1 = uVar7 + 2;
            if (param_2 - lVar1 < _Size) {
              return 3;
            }
            if ((param_2 - lVar1) - _Size < 2) {
              return 3;
            }
            uVar7 = lVar1 + _Size;
            sVar4 = FUN_140001000((longlong)param_1,uVar7);
            if (sVar4 == CONCAT11(param_1[uVar7 + 1],param_1[uVar7])) {
              if (_Size != 0) {
                memcpy(param_6,param_1 + lVar1,_Size);
              }
              *param_4 = bVar2 & 7;
              *param_5 = (bVar8 * '\x02' | bVar2 >> 4 & 1) * '\x02' | bVar2 >> 3 & 1;
              *param_7 = _Size;
              *param_3 = uVar7 + 2;
              uVar5 = 0;
            }
            else {
              uVar5 = 4;
            }
            return uVar5;
          }
          return 5;
        }
        bVar6 = bVar6 + 7;
        uVar7 = uVar7 + 1;
        if (param_2 - 1 <= uVar7) {
          return 1;
        }
      }
    }
  }
  return 1;
}

// ---- 0x140001290 FUN_140001290 (size=246) ----

longlong FUN_140001290(byte param_1,byte param_2,byte param_3,void *param_4,ulonglong param_5,
                      byte *param_6)

{
  longlong lVar1;
  byte bVar2;
  undefined2 uVar3;
  ulonglong uVar4;
  byte bVar5;
  longlong lVar6;
  
  if ((((param_1 < 6) && (param_2 < 2)) && (param_3 < 2)) && (param_5 < 0x10001)) {
    bVar2 = 0;
    if (0xff < param_5) {
      bVar2 = 0x20;
    }
    *param_6 = ((param_3 & 1) * '\x02' | param_2 & 1) << 3 | bVar2 | param_1 & 7;
    uVar4 = param_5;
    lVar1 = 0;
    do {
      lVar6 = lVar1;
      lVar1 = lVar6 + 1;
      bVar5 = (byte)uVar4 & 0x7f;
      uVar4 = uVar4 >> 7;
      bVar2 = bVar5 | 0x80;
      if (uVar4 == 0) {
        bVar2 = bVar5;
      }
      param_6[lVar1] = bVar2;
    } while (uVar4 != 0);
    uVar4 = lVar6 + 2;
    if (param_5 != 0) {
      memcpy(param_6 + uVar4,param_4,param_5);
      uVar4 = uVar4 + param_5;
    }
    uVar3 = FUN_140001000((longlong)param_6,uVar4);
    param_6[uVar4] = (byte)uVar3;
    param_6[uVar4 + 1] = (byte)((ushort)uVar3 >> 8);
    return uVar4 + 2;
  }
  return 0;
}

// ---- 0x140001390 FUN_140001390 (size=101) ----

longlong FUN_140001390(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  ulonglong uVar2;
  byte bVar3;
  ulonglong uVar4;
  
  uVar4 = 0;
  bVar3 = 0;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      if (4 < uVar2) {
        return 0;
      }
      bVar1 = *(byte *)(param_1 + uVar2);
      uVar4 = uVar4 | (ulonglong)(bVar1 & 0x7f) << (bVar3 & 0x3f);
      if (-1 < (char)bVar1) {
        if ((uVar2 != 0) && (bVar1 == 0)) {
          return 0;
        }
        *param_3 = uVar4;
        return uVar2 + 1;
      }
      bVar3 = bVar3 + 7;
      uVar2 = uVar2 + 1;
    } while (uVar2 < param_2);
  }
  return 0;
}

// ---- 0x140001440 FUN_140001440 (size=8) ----

undefined * FUN_140001440(void)

{
  return &DAT_140005128;
}

// ---- 0x140001450 FUN_140001450 (size=58) ----

void FUN_140001450(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140001440();
  __stdio_common_vfprintf(*puVar1,param_1,param_2,param_3,param_4);
  return;
}

// ---- 0x140001490 FUN_140001490 (size=526) ----

ulonglong FUN_140001490(void)

{
  size_t sVar1;
  int iVar2;
  void *_Memory;
  void *_Memory_00;
  ulonglong uVar3;
  char *_Str;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  size_t local_res8;
  byte local_res10 [8];
  ulonglong local_res18;
  longlong local_res20;
  
  uVar5 = 0;
  local_res8 = 0;
  _Memory = FUN_140001e00(&local_res8);
  _Memory_00 = malloc(0x10000);
  sVar1 = local_res8;
  if ((_Memory == (void *)0x0) || (_Memory_00 == (void *)0x0)) {
    free(_Memory);
    free(_Memory_00);
    puts("ERR mem");
    return 3;
  }
  uVar6 = uVar5;
  if (local_res8 != 0) {
    do {
      local_res20 = 0;
      local_res18 = 0;
      local_res10[0] = 0;
      local_res8 = local_res8 & 0xffffffffffffff00;
      uVar3 = FUN_1400010c0((byte *)((longlong)_Memory + uVar6),sVar1 - uVar6,&local_res20,
                            local_res10,(byte *)&local_res8,_Memory_00,&local_res18);
      iVar2 = (int)uVar3;
      if (iVar2 != 0) {
        _Str = "ERR type";
        if (iVar2 != 2) {
          _Str = "ERR hdr";
        }
        if (iVar2 == 3) {
          _Str = "ERR trunc";
          uVar5 = 4;
        }
        else if (iVar2 == 4) {
          _Str = "ERR crc";
          uVar5 = 3;
        }
        else if (iVar2 == 5) {
          _Str = "ERR len";
          uVar5 = uVar3 & 0xffffffff;
        }
        else {
          uVar5 = 2;
        }
        puts(_Str);
        break;
      }
      uVar7 = local_res8 & 0xff;
      uVar3 = local_res18;
      FUN_140001da0("type=%u flags=%u len=%zu data=",(ulonglong)local_res10[0],uVar7,local_res18);
      if (local_res18 == 0) {
        putchar(0x2d);
      }
      else {
        uVar4 = uVar5;
        if (local_res18 != 0) {
          do {
            FUN_140001da0(&DAT_1400032e0,(ulonglong)*(byte *)((longlong)_Memory_00 + uVar4),uVar7,
                          uVar3);
            uVar4 = uVar4 + 1;
          } while (uVar4 < local_res18);
        }
      }
      putchar(10);
      uVar6 = uVar6 + local_res20;
    } while (uVar6 < sVar1);
  }
  free(_Memory);
  free(_Memory_00);
  return uVar5;
}

// ---- 0x1400016A0 FUN_1400016a0 (size=1006) ----

char * FUN_1400016a0(void)

{
  byte bVar1;
  char *pcVar2;
  longlong lVar3;
  longlong lVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  void *_Memory;
  byte *pbVar8;
  FILE *pFVar9;
  char *pcVar10;
  size_t _Count;
  int iVar11;
  FILE *pFVar12;
  int iVar13;
  char *pcVar14;
  char *pcVar15;
  FILE *pFVar16;
  FILE *in_R9;
  char *pcVar17;
  char *local_res8;
  FILE *local_res10;
  byte *local_res18;
  longlong local_98 [6];
  char *local_68 [6];
  
  pcVar17 = (char *)0x0;
  local_res8 = (char *)0x0;
  _Memory = FUN_140001e00((size_t *)&local_res8);
  pbVar8 = (byte *)malloc(0x10008);
  local_res18 = pbVar8;
  pFVar9 = (FILE *)malloc(0x10000);
  pcVar2 = local_res8;
  local_res10 = pFVar9;
  if (((_Memory == (void *)0x0) || (pbVar8 == (byte *)0x0)) || (pFVar9 == (FILE *)0x0)) {
    free(_Memory);
    free(pbVar8);
    free(pFVar9);
    puts("ERR mem");
    return (char *)0x3;
  }
  pcVar10 = pcVar17;
  pcVar14 = pcVar17;
  if (local_res8 != (char *)0x0) {
    do {
      pFVar9 = (FILE *)0x0;
      pcVar17 = pcVar17 + 1;
      for (pcVar14 = pcVar10;
          (pcVar14 < pcVar2 && (*(char *)((longlong)_Memory + (longlong)pcVar14) != '\n'));
          pcVar14 = pcVar14 + 1) {
      }
      pcVar15 = pcVar14;
      if (pcVar14 < pcVar2) {
        pcVar15 = pcVar14 + 1;
      }
      if (pcVar10 < pcVar14) {
        if ((pcVar14 + -1)[(longlong)_Memory] == '\r') {
          pcVar14 = pcVar14 + -1;
          goto LAB_14000177b;
        }
LAB_140001781:
        pFVar16 = pFVar9;
        if (pcVar10 < pcVar14) {
          while (pFVar16 < (FILE *)0x6) {
            while (*(char *)((longlong)_Memory + (longlong)pcVar10) == ' ') {
              pcVar10 = pcVar10 + 1;
              if (pcVar14 <= pcVar10) goto LAB_1400017d5;
            }
            local_68[(longlong)pFVar16] = (char *)((longlong)_Memory + (longlong)pcVar10);
            local_98[(longlong)pFVar16] = 0;
            pFVar12 = pFVar9;
            do {
              if (*(char *)((longlong)_Memory + (longlong)pcVar10) == ' ') break;
              pFVar12 = (FILE *)((longlong)&pFVar12->_ptr + 1);
              pcVar10 = pcVar10 + 1;
              local_98[(longlong)pFVar16] = (longlong)pFVar12;
            } while (pcVar10 < pcVar14);
            pFVar16 = (FILE *)((longlong)&pFVar16->_ptr + 1);
            if (pcVar14 <= pcVar10) break;
          }
LAB_1400017d5:
          pFVar9 = pFVar16;
          lVar3 = local_98[0];
          if (pFVar9 == (FILE *)0x4) {
            pFVar9 = (FILE *)0xa;
            local_68[0][local_98[0]] = '\0';
            uVar5 = strtoul(local_68[0],&local_res8,10);
            lVar4 = local_98[1];
            if (((*local_res8 == '\0') && (lVar3 != 0)) && (uVar5 < 6)) {
              pFVar9 = (FILE *)0xa;
              local_68[1][local_98[1]] = '\0';
              uVar6 = strtoul(local_68[1],&local_res8,10);
              lVar3 = local_98[2];
              if (((*local_res8 == '\0') && (lVar4 != 0)) && (uVar6 < 2)) {
                pFVar9 = (FILE *)0xa;
                local_68[2][local_98[2]] = '\0';
                uVar7 = strtoul(local_68[2],&local_res8,10);
                pbVar8 = local_res18;
                if (((*local_res8 == '\0') && (lVar3 != 0)) && (uVar7 < 2)) {
                  if ((local_98[3] != 1) ||
                     (in_R9 = (FILE *)0x0, pFVar16 = in_R9, *local_68[3] != '-')) {
                    if (((local_98[3] & 1U) != 0) ||
                       (in_R9 = (FILE *)((ulonglong)local_98[3] >> 1), (FILE *)0x10000 < in_R9))
                    goto LAB_1400019ea;
                    pFVar16 = in_R9;
                    if (in_R9 != (FILE *)0x0) {
                      pFVar9 = (FILE *)0x0;
                      do {
                        bVar1 = local_68[3][(longlong)pFVar9 * 2];
                        if (bVar1 - 0x30 < 10) {
                          iVar13 = bVar1 - 0x30;
                        }
                        else if (bVar1 - 0x61 < 6) {
                          iVar13 = bVar1 - 0x57;
                        }
                        else {
                          iVar13 = bVar1 - 0x37;
                          if (5 < bVar1 - 0x41) {
                            iVar13 = -1;
                          }
                        }
                        bVar1 = local_68[3][(longlong)pFVar9 * 2 + 1];
                        if (bVar1 - 0x30 < 10) {
                          iVar11 = bVar1 - 0x30;
                        }
                        else if (bVar1 - 0x61 < 6) {
                          iVar11 = bVar1 - 0x57;
                        }
                        else if (bVar1 - 0x41 < 6) {
                          iVar11 = bVar1 - 0x37;
                        }
                        else {
                          iVar11 = -1;
                        }
                        if ((iVar13 < 0) || (iVar11 < 0)) goto LAB_1400019ea;
                        *(byte *)((longlong)&pFVar9->_ptr + (longlong)&local_res10->_ptr) =
                             (char)iVar13 << 4 | (byte)iVar11;
                        pFVar9 = (FILE *)((longlong)&pFVar9->_ptr + 1);
                      } while (pFVar9 < in_R9);
                    }
                  }
                  pFVar9 = (FILE *)((ulonglong)uVar7 & 0xff);
                  in_R9 = local_res10;
                  _Count = FUN_140001290((byte)uVar5,(byte)uVar6,(byte)uVar7,local_res10,
                                         (ulonglong)pFVar16,local_res18);
                  if (_Count != 0) {
                    in_R9 = (FILE *)__acrt_iob_func(1);
                    fwrite(pbVar8,1,_Count,in_R9);
                    goto LAB_1400019df;
                  }
                }
              }
            }
          }
        }
LAB_1400019ea:
        FUN_140001da0("ERR line %lu\n",(ulonglong)pcVar17 & 0xffffffff,pFVar9,in_R9);
        pcVar14 = (char *)0x2;
        break;
      }
LAB_14000177b:
      if (pcVar14 != pcVar10) goto LAB_140001781;
LAB_1400019df:
      pcVar10 = pcVar15;
      pcVar14 = (char *)0x0;
    } while (pcVar15 < pcVar2);
  }
  free(_Memory);
  free(local_res18);
  free(local_res10);
  return pcVar14;
}

// ---- 0x140001AC0 FUN_140001ac0 (size=732) ----

char * FUN_140001ac0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  char *pcVar3;
  void *_Memory;
  void *_Memory_00;
  ulonglong uVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  byte local_res8 [16];
  char *local_res18;
  char *local_res20;
  longlong local_48 [2];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if (param_1 != 2) {
LAB_140001d80:
    puts("ERR usage");
    return (char *)0x2;
  }
  pcVar8 = (char *)0x0;
  pcVar3 = pcVar8;
  while (pcVar5 = pcVar3 + 1, pcVar7 = pcVar8,
        pcVar3[*(longlong *)(param_2 + 8)] == pcVar3[0x1400032e8]) {
    pcVar3 = pcVar5;
    if (pcVar5 == (char *)0x4) {
      pcVar3 = FUN_1400016a0();
      return pcVar3;
    }
  }
  do {
    pcVar3 = pcVar7 + 1;
    if (pcVar7[*(longlong *)(param_2 + 8)] != pcVar7[0x1400032ec]) goto LAB_140001d80;
    pcVar7 = pcVar3;
  } while (pcVar3 != (char *)0x4);
  local_res18 = (char *)0x0;
  _Memory = FUN_140001e00((size_t *)&local_res18);
  _Memory_00 = malloc(0x10000);
  pcVar3 = local_res18;
  if ((_Memory == (void *)0x0) || (_Memory_00 == (void *)0x0)) {
    free(_Memory);
    free(_Memory_00);
    puts("ERR mem");
    return (char *)0x3;
  }
  pcVar7 = pcVar8;
  pcVar5 = pcVar8;
  if (local_res18 != (char *)0x0) {
    do {
      local_48[0] = 0;
      local_res20 = (char *)0x0;
      local_res18 = (char *)((ulonglong)local_res18 & 0xffffffffffffff00);
      local_res8[0] = 0;
      uVar4 = FUN_1400010c0((byte *)((longlong)_Memory + (longlong)pcVar7),
                            (longlong)pcVar3 - (longlong)pcVar7,local_48,(byte *)&local_res18,
                            local_res8,_Memory_00,(ulonglong *)&local_res20);
      iVar1 = (int)uVar4;
      if (iVar1 != 0) {
        pcVar3 = "ERR type";
        if (iVar1 != 2) {
          pcVar3 = "ERR hdr";
        }
        if (iVar1 == 3) {
          pcVar3 = "ERR trunc";
          pcVar5 = (char *)0x4;
        }
        else if (iVar1 == 4) {
          pcVar3 = "ERR crc";
          pcVar5 = (char *)0x3;
        }
        else if (iVar1 == 5) {
          pcVar3 = "ERR len";
          pcVar5 = (char *)(uVar4 & 0xffffffff);
        }
        else {
          pcVar5 = (char *)0x2;
        }
        puts(pcVar3);
        break;
      }
      uVar4 = (ulonglong)local_res8[0];
      pcVar5 = local_res20;
      FUN_140001da0("type=%u flags=%u len=%zu data=",(ulonglong)local_res18 & 0xff,uVar4,local_res20
                   );
      if (local_res20 == (char *)0x0) {
        putchar(0x2d);
      }
      else {
        pcVar6 = pcVar8;
        if (local_res20 != (char *)0x0) {
          do {
            FUN_140001da0(&DAT_1400032e0,
                          (ulonglong)*(byte *)((longlong)_Memory_00 + (longlong)pcVar6),uVar4,pcVar5
                         );
            pcVar6 = pcVar6 + 1;
          } while (pcVar6 < local_res20);
        }
      }
      putchar(10);
      pcVar7 = pcVar7 + local_48[0];
      pcVar5 = (char *)0x0;
    } while (pcVar7 < pcVar3);
  }
  free(_Memory);
  free(_Memory_00);
  return pcVar5;
}

// ---- 0x140001DA0 FUN_140001da0 (size=85) ----

void FUN_140001da0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  puVar2 = (undefined8 *)FUN_140001440();
  __stdio_common_vfprintf(*puVar2,uVar1,param_1,0,&local_res10);
  return;
}

// ---- 0x140001E00 FUN_140001e00 (size=173) ----

void * FUN_140001e00(size_t *param_1)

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

// ---- 0x140001EB0 FUN_140001eb0 (size=182) ----

void FUN_140001eb0(void)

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
  uVar5 = FUN_140002710();
  _set_fmode((int)uVar5);
  uVar5 = FUN_14000270c();
  puVar6 = (undefined4 *)__p__commode();
  *puVar6 = (int)uVar5;
  uVar5 = __scrt_initialize_onexit_tables(1);
  if ((char)uVar5 != '\0') {
    FUN_1400028a8();
    atexit(FUN_1400028e4);
    uVar7 = FUN_140002704();
    iVar4 = _configure_narrow_argv(uVar7 & 0xffffffff);
    if (iVar4 == 0) {
      FUN_140002720();
      bVar2 = FUN_14000276c();
      if ((int)CONCAT71(extraout_var,bVar2) != 0) {
        __setusermatherr(&LAB_140002700);
      }
      FUN_140002740();
      FUN_140002744();
      uVar5 = FUN_14000271c();
      _configthreadlocale((int)uVar5);
      cVar3 = FUN_14000273c();
      if (cVar3 != '\0') {
        _initialize_narrow_environment();
      }
      FUN_1400027e0();
      uVar5 = thunk_FUN_140002848();
      if ((int)uVar5 == 0) {
        return;
      }
    }
  }
  FUN_140002794(7);
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}

// ---- 0x140001F68 FUN_140001f68 (size=16) ----

undefined8 FUN_140001f68(void)

{
  FUN_140002750();
  return 0;
}

// ---- 0x140001F78 FUN_140001f78 (size=25) ----

void FUN_140001f78(void)

{
  ulonglong uVar1;
  
  FUN_140002838();
  uVar1 = FUN_140002718();
  _set_new_mode(uVar1 & 0xffffffff);
  return;
}

// ---- 0x140001F94 mainCRTStartup (size=18) ----

/* Library Function - Single Match
    mainCRTStartup
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

void mainCRTStartup(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140001FA8 __scrt_common_main_seh (size=346) ----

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
  char *pcVar9;
  undefined8 unaff_RBX;
  undefined8 in_R9;
  undefined1 uVar10;
  
  iVar4 = (int)unaff_RBX;
  uVar5 = __scrt_initialize_crt(1);
  if ((char)uVar5 == '\0') {
    FUN_140002794(7);
  }
  else {
    bVar2 = false;
    uVar10 = 0;
    uVar5 = __scrt_acquire_startup_lock();
    iVar4 = (int)CONCAT71((int7)((ulonglong)unaff_RBX >> 8),(char)uVar5);
    if (DAT_1400050a0 != 1) {
      if (DAT_1400050a0 == 0) {
        DAT_1400050a0 = 1;
        iVar4 = _initterm_e(&DAT_140003230,&DAT_140003248);
        if (iVar4 != 0) {
          return 0xff;
        }
        _initterm(&DAT_140003218,&DAT_140003228);
        DAT_1400050a0 = 2;
      }
      else {
        bVar2 = true;
        uVar10 = 1;
      }
      __scrt_release_startup_lock((char)uVar5);
      plVar6 = (longlong *)FUN_140002778();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        (*(code *)*plVar6)(0,2,0,in_R9,uVar10);
      }
      plVar6 = (longlong *)FUN_140002780();
      if ((*plVar6 != 0) &&
         (uVar7 = __scrt_is_nonwritable_in_current_image((longlong)plVar6), (char)uVar7 != '\0')) {
        _register_thread_local_exe_atexit_callback(*plVar6);
      }
      _get_initial_narrow_environment();
      plVar6 = (longlong *)__p___argv();
      lVar1 = *plVar6;
      puVar8 = (uint *)__p___argc();
      uVar7 = (ulonglong)*puVar8;
      pcVar9 = FUN_140001ac0(*puVar8,lVar1);
      iVar4 = (int)pcVar9;
      bVar3 = __scrt_is_managed_app();
      if (bVar3) {
        if (!bVar2) {
          _cexit();
        }
        __scrt_uninitialize_crt(CONCAT71((int7)(uVar7 >> 8),1),'\0');
        return (ulonglong)pcVar9 & 0xffffffff;
      }
      goto LAB_140002114;
    }
  }
  FUN_140002794(7);
LAB_140002114:
                    /* WARNING: Subroutine does not return */
  exit(iVar4);
}

// ---- 0x140002140 FUN_140002140 (size=54) ----

void FUN_140002140(void)

{
  longlong lVar1;
  longlong *plVar2;
  int *piVar3;
  
  _get_initial_narrow_environment();
  plVar2 = (longlong *)__p___argv();
  lVar1 = *plVar2;
  piVar3 = (int *)__p___argc();
  FUN_140001ac0(*piVar3,lVar1);
  return;
}

// ---- 0x140002184 FUN_140002184 (size=26) ----

void FUN_140002184(void)

{
  undefined8 uVar1;
  undefined4 *puVar2;
  
  uVar1 = FUN_14000270c();
  puVar2 = (undefined4 *)__p__commode();
  *puVar2 = (int)uVar1;
  return;
}

// ---- 0x1400021A0 FUN_1400021a0 (size=20) ----

void FUN_1400021a0(void)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140002710();
  _set_fmode((int)uVar1);
  return;
}

// ---- 0x1400021B4 entry (size=18) ----

void entry(void)

{
  __security_init_cookie();
  __scrt_common_main_seh();
  return;
}

// ---- 0x140002250 __scrt_acquire_startup_lock (size=57) ----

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
LAB_14000227e:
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
      if (bVar2) goto LAB_14000227e;
    } while (StackBase != pvVar3);
    uVar4 = CONCAT71((int7)((ulonglong)pvVar3 >> 8),1);
  }
  return uVar4;
}

// ---- 0x14000228C __scrt_dllmain_after_initialize_c (size=52) ----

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
    uVar3 = FUN_140002704();
    uVar3 = _configure_narrow_argv(uVar3 & 0xffffffff);
    if ((int)uVar3 != 0) {
      return uVar3 & 0xffffffffffffff00;
    }
    uVar2 = _initialize_narrow_environment();
  }
  else {
    uVar2 = __isa_available_init();
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

// ---- 0x1400022C0 __scrt_dllmain_before_initialize_c (size=21) ----

/* Library Function - Single Match
    __scrt_dllmain_before_initialize_c
   
   Library: Visual Studio 2019 Release */

bool __scrt_dllmain_before_initialize_c(void)

{
  undefined8 uVar1;
  
  uVar1 = __scrt_initialize_onexit_tables(0);
  return (char)uVar1 != '\0';
}

// ---- 0x1400022D8 FUN_1400022d8 (size=40) ----

undefined1 FUN_1400022d8(void)

{
  char cVar1;
  
  cVar1 = FUN_140002f6c();
  if (cVar1 != '\0') {
    cVar1 = FUN_140002f6c();
    if (cVar1 != '\0') {
      return 1;
    }
    FUN_140002f70();
  }
  return 0;
}

// ---- 0x140002300 FUN_140002300 (size=21) ----

undefined1 FUN_140002300(void)

{
  FUN_140002f70();
  FUN_140002f70();
  return 1;
}

// ---- 0x140002318 __scrt_dllmain_exception_filter (size=96) ----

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

// ---- 0x140002378 __scrt_dllmain_uninitialize_c (size=48) ----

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
    _execute_onexit_table(&DAT_1400050b8);
    return;
  }
  uVar2 = FUN_140002f7c();
  if ((int)uVar2 == 0) {
    _cexit();
  }
  return;
}

// ---- 0x1400023A8 FUN_1400023a8 (size=20) ----

void FUN_1400023a8(void)

{
  FUN_140002f78();
  FUN_140002f78();
  return;
}

// ---- 0x1400023BC __scrt_initialize_crt (size=58) ----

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
  cVar1 = FUN_140002f68();
  uVar2 = extraout_var;
  if (cVar1 != '\0') {
    cVar1 = FUN_140002f68();
    if (cVar1 != '\0') {
      return CONCAT71(extraout_var_00,1);
    }
    FUN_140002f74();
    uVar2 = extraout_var_01;
  }
  return (ulonglong)uVar2 << 8;
}

// ---- 0x1400023F8 __scrt_initialize_onexit_tables (size=139) ----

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
      FUN_140002794(5);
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

// ---- 0x140002484 __scrt_is_nonwritable_in_current_image (size=150) ----

/* WARNING: Removing unreachable block (ram,0x000140002511) */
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
  for (pIVar3 = &IMAGE_SECTION_HEADER_140000200; pIVar3 != (IMAGE_SECTION_HEADER *)&DAT_1400002c8;
      pIVar3 = pIVar3 + 1) {
    if (((ulonglong)(uint)pIVar3->VirtualAddress <= param_1 - 0x140000000U) &&
       (uVar1 = (ulonglong)((pIVar3->Misc).PhysicalAddress + pIVar3->VirtualAddress),
       param_1 - 0x140000000U < uVar1)) goto LAB_1400024fa;
  }
  pIVar3 = (IMAGE_SECTION_HEADER *)0x0;
LAB_1400024fa:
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

// ---- 0x14000251C __scrt_release_startup_lock (size=36) ----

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

// ---- 0x140002540 __scrt_uninitialize_crt (size=41) ----

/* Library Function - Single Match
    __scrt_uninitialize_crt
   
   Library: rust_std nightly-2025-06-18 x64_msvc_release */

undefined1 __scrt_uninitialize_crt(undefined8 param_1,char param_2)

{
  if ((DAT_1400050b0 == '\0') || (param_2 == '\0')) {
    FUN_140002f74();
    FUN_140002f74();
  }
  return 1;
}

// ---- 0x14000256C _onexit (size=58) ----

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

// ---- 0x1400025C8 atexit (size=23) ----

/* Library Function - Single Match
    atexit
   
   Libraries: Visual Studio 2019 Release, rust_std nightly-2025-06-18 x64_msvc_release */

int __cdecl atexit(_func_5014 *param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit((_onexit_t)param_1);
  return (p_Var1 != (_onexit_t)0x0) - 1;
}

// ---- 0x1400025E0 FUN_1400025e0 (size=110) ----

ulonglong FUN_1400025e0(void)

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

// ---- 0x140002650 __security_init_cookie (size=175) ----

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

// ---- 0x140002704 FUN_140002704 (size=6) ----

undefined8 FUN_140002704(void)

{
  return 1;
}

// ---- 0x14000270C FUN_14000270c (size=3) ----

undefined8 FUN_14000270c(void)

{
  return 0;
}

// ---- 0x140002710 FUN_140002710 (size=6) ----

undefined8 FUN_140002710(void)

{
  return 0x4000;
}

// ---- 0x140002718 FUN_140002718 (size=3) ----

undefined8 FUN_140002718(void)

{
  return 0;
}

// ---- 0x14000271C FUN_14000271c (size=3) ----

undefined8 FUN_14000271c(void)

{
  return 0;
}

// ---- 0x140002720 FUN_140002720 (size=14) ----

void FUN_140002720(void)

{
                    /* WARNING: Could not recover jumptable at 0x000140002727. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  InitializeSListHead(&DAT_1400050f0);
  return;
}

// ---- 0x14000273C FUN_14000273c (size=3) ----

undefined1 FUN_14000273c(void)

{
  return 1;
}

// ---- 0x140002740 FUN_140002740 (size=3) ----

void FUN_140002740(void)

{
  return;
}

// ---- 0x140002744 FUN_140002744 (size=3) ----

void FUN_140002744(void)

{
  return;
}

// ---- 0x140002748 FUN_140002748 (size=8) ----

undefined * FUN_140002748(void)

{
  return &DAT_140005108;
}

// ---- 0x140002750 FUN_140002750 (size=27) ----

void FUN_140002750(void)

{
  ulonglong *puVar1;
  
  puVar1 = (ulonglong *)FUN_140001440();
  *puVar1 = *puVar1 | 0x24;
  puVar1 = (ulonglong *)FUN_140002748();
  *puVar1 = *puVar1 | 2;
  return;
}

// ---- 0x14000276C FUN_14000276c (size=12) ----

bool FUN_14000276c(void)

{
  return DAT_140005004 == 0;
}

// ---- 0x140002778 FUN_140002778 (size=8) ----

undefined * FUN_140002778(void)

{
  return &DAT_140005138;
}

// ---- 0x140002780 FUN_140002780 (size=8) ----

undefined * FUN_140002780(void)

{
  return &DAT_140005130;
}

// ---- 0x140002794 FUN_140002794 (size=5) ----

void FUN_140002794(undefined4 param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x29);
  (*pcVar1)(param_1);
  return;
}

// ---- 0x14000279C __scrt_get_show_window_mode (size=58) ----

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

// ---- 0x1400027E0 FUN_1400027e0 (size=3) ----

undefined8 FUN_1400027e0(void)

{
  return 0;
}

// ---- 0x1400027E4 __scrt_is_managed_app (size=82) ----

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

// ---- 0x140002838 FUN_140002838 (size=14) ----

void FUN_140002838(void)

{
                    /* WARNING: Could not recover jumptable at 0x00014000283f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SetUnhandledExceptionFilter(FUN_14000284c);
  return;
}

// ---- 0x140002848 FUN_140002848 (size=3) ----

undefined8 FUN_140002848(void)

{
  return 0;
}

// ---- 0x14000284C FUN_14000284c (size=90) ----

undefined8 FUN_14000284c(undefined8 *param_1)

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

// ---- 0x1400028A8 FUN_1400028a8 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400028a8(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400039b8; puVar1 < &DAT_1400039b8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x1400028E4 FUN_1400028e4 (size=60) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400028e4(void)

{
  undefined8 *puVar1;
  
  for (puVar1 = &DAT_1400039c8; puVar1 < &DAT_1400039c8; puVar1 = puVar1 + 1) {
    if ((code *)*puVar1 != (code *)0x0) {
      (*(code *)*puVar1)();
    }
  }
  return;
}

// ---- 0x140002920 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140002970 FUN_140002970 (size=51) ----

/* WARNING: Removing unreachable block (ram,0x00014000299c) */

void FUN_140002970(undefined *param_1)

{
  return;
}

// ---- 0x1400029A4 FUN_1400029a4 (size=23) ----

/* WARNING: Removing unreachable block (ram,0x0001400029b4) */

void FUN_1400029a4(void)

{
  return;
}

// ---- 0x1400029BC FUN_1400029bc (size=55) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400029bc(undefined *param_1)

{
  if ((param_1 == &DAT_140003580) && (DAT_140005118 != 0)) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x1400029F4 FUN_1400029f4 (size=27) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400029f4(void)

{
  if (DAT_140005118 != 0) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x140002AB0 FUN_140002ab0 (size=76) ----

/* WARNING: Removing unreachable block (ram,0x000140002af5) */

void FUN_140002ab0(undefined *param_1,longlong param_2,undefined *param_3)

{
  return;
}

// ---- 0x140002AFC FUN_140002afc (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140002afc(undefined *param_1,longlong param_2,undefined *param_3)

{
  if (((param_3 < param_1 + (-0x140003580 - param_2)) && (param_1 == &DAT_140003580)) &&
     (DAT_140005118 != 0)) {
    (*(code *)DAT_140005118)();
  }
  return;
}

// ---- 0x140002B84 __isa_available_init (size=667) ----

/* WARNING: Removing unreachable block (ram,0x000140002c6f) */
/* WARNING: Removing unreachable block (ram,0x000140002c5f) */
/* WARNING: Removing unreachable block (ram,0x000140002c3a) */
/* WARNING: Removing unreachable block (ram,0x000140002bbe) */
/* WARNING: Removing unreachable block (ram,0x000140002b9c) */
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
      DAT_140005120 = DAT_140005120 | 1;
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
      DAT_140005120 = DAT_140005120 | 2;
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
        _DAT_140005124 = uVar8 & 0x400ff;
        DAT_140005020 = DAT_140005020 & ~((ulonglong)(uVar8 >> 0x10 & 6) | 0x1000029);
        if (1 < (byte)_DAT_140005124) {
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

// ---- 0x140002E20 __scrt_is_ucrt_dll_in_use (size=12) ----

/* Library Function - Single Match
    __scrt_is_ucrt_dll_in_use
   
   Library: Visual Studio 2019 Release */

bool __scrt_is_ucrt_dll_in_use(void)

{
  return DAT_140005090 != 0;
}

// ---- 0x140002F68 FUN_140002f68 (size=3) ----

undefined1 FUN_140002f68(void)

{
  return 1;
}

// ---- 0x140002F6C FUN_140002f6c (size=3) ----

undefined1 FUN_140002f6c(void)

{
  return 1;
}

// ---- 0x140002F70 FUN_140002f70 (size=3) ----

undefined1 FUN_140002f70(void)

{
  return 1;
}

// ---- 0x140002F74 FUN_140002f74 (size=3) ----

undefined1 FUN_140002f74(void)

{
  return 1;
}

// ---- 0x140002F78 FUN_140002f78 (size=3) ----

undefined1 FUN_140002f78(void)

{
  return 1;
}

// ---- 0x140002F7C FUN_140002f7c (size=3) ----

undefined8 FUN_140002f7c(void)

{
  return 0;
}

// ---- 0x140002F90 _guard_dispatch_icall (size=2) ----

/* WARNING: This is an inlined function */

void _guard_dispatch_icall(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
                    /* WARNING: Could not recover jumptable at 0x000140002f90. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

// ---- 0x140002FB6 FUN_140002fb6 (size=29) ----

void FUN_140002fb6(undefined8 *param_1)

{
  _seh_filter_exe(*(undefined4 *)*param_1,param_1);
  return;
}

// ---- 0x140002FD4 FUN_140002fd4 (size=23) ----

bool FUN_140002fd4(undefined8 *param_1)

{
  return *(int *)*param_1 == -0x3ffffffb;
}

---

Output exactly one ```c code block with the complete C source file.
