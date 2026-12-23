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
- Decompiler track: `ida`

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
 * decompiler: IDA Pro 9.5 + Hex-Rays (idalib 0.0.11)
 * note: debug directory removed before analysis; no PDB or symbols loaded;
 *       Lumina and user plugins disabled
 */

// ---- 0x140001000 sub_140001000 (size=188) ----
__int16 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2)
{
  unsigned __int64 v2; // r9
  __int16 result; // ax
  bool v4; // sf
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 v7; // ax
  __int16 v8; // ax
  __int16 v9; // ax
  __int16 v10; // ax
  __int16 v11; // ax

  v2 = 0;
  for ( result = -1; v2 < a2; ++v2 )
  {
    v4 = ((result ^ (*(unsigned __int8 *)(a1 + v2) << 8)) & 0x8000u) != 0;
    v5 = 2 * (result ^ (*(unsigned __int8 *)(a1 + v2) << 8));
    if ( v4 )
      v5 ^= 0x8BB7u;
    if ( v5 >= 0 )
      v6 = 2 * v5;
    else
      v6 = (2 * v5) ^ 0x8BB7;
    if ( v6 >= 0 )
      v7 = 2 * v6;
    else
      v7 = (2 * v6) ^ 0x8BB7;
    if ( v7 >= 0 )
      v8 = 2 * v7;
    else
      v8 = (2 * v7) ^ 0x8BB7;
    if ( v8 >= 0 )
      v9 = 2 * v8;
    else
      v9 = (2 * v8) ^ 0x8BB7;
    if ( v9 >= 0 )
      v10 = 2 * v9;
    else
      v10 = (2 * v9) ^ 0x8BB7;
    if ( v10 >= 0 )
      v11 = 2 * v10;
    else
      v11 = (2 * v10) ^ 0x8BB7;
    if ( v11 >= 0 )
      result = 2 * v11;
    else
      result = (2 * v11) ^ 0x8BB7;
  }
  return result;
}

// ---- 0x1400010C0 sub_1400010C0 (size=451) ----
__int64 __fastcall sub_1400010C0(char *a1, unsigned __int64 a2, _QWORD *a3, _BYTE *a4, _BYTE *a5, void *a6, size_t *a7)
{
  char v9; // al
  char v10; // bp
  unsigned int v11; // r12d
  size_t v13; // rbx
  unsigned __int64 v14; // r9
  char v15; // cl
  unsigned __int64 v16; // rdx
  char v17; // r8
  unsigned __int64 v18; // rdx
  BOOL v19; // edi
  unsigned __int64 v20; // r15
  size_t v21; // r10
  bool v22; // r14
  bool v23; // bp

  if ( a2 != 0 )
  {
    v9 = *a1;
    if ( (*a1 & 0xC0) != 0 )
      return 1;
    v10 = *a1;
    v11 = v9 & 7;
    if ( v11 >= 6 )
      return 2;
    if ( a2 >= 2 )
    {
      v13 = 0;
      v14 = a2 - 1;
      v15 = 0;
      v16 = 0;
      if ( a2 != 1 )
      {
        while ( v16 < 5 )
        {
          v17 = a1[v16 + 1];
          v13 |= (unsigned __int64)(v17 & 0x7F) << v15;
          if ( v17 >= 0 )
          {
            if ( v16 != 0 && v17 == 0 )
              return 1;
            v18 = v16 + 1;
            if ( v18 == 0 )
              return 1;
            if ( v13 > 0x10000 )
              return 5;
            v19 = (v9 & 0x20) != 0;
            if ( v13 >= 0x100 != v19 )
              return 1;
            v20 = v18 + 1;
            v21 = a2 - (v18 + 1);
            if ( v21 < v13 || v21 - v13 < 2 )
              return 3;
            if ( sub_140001000((__int64)a1, v20 + v13) != *(_WORD *)&a1[v20 + v13] )
              return 4;
            v22 = (v10 & 8) != 0;
            v23 = (v10 & 0x10) != 0;
            if ( v13 != 0 )
              memcpy(a6, &a1[v20], v13);
            *a4 = v11;
            *a5 = v22 | (2 * (v23 | (2 * v19)));
            *a7 = v13;
            *a3 = v20 + v13 + 2;
            return 0;
          }
          v15 += 7;
          if ( ++v16 >= v14 )
            return 1;
        }
      }
      return 1;
    }
  }
  return 3;
}

// ---- 0x140001290 sub_140001290 (size=246) ----
unsigned __int64 __fastcall sub_140001290(
        unsigned __int8 a1,
        unsigned __int8 a2,
        unsigned __int8 a3,
        const void *a4,
        size_t Size,
        _BYTE *a6)
{
  char v7; // al
  char v8; // r8
  char v9; // r8
  size_t v10; // rax
  __int64 v11; // r9
  char v12; // cl
  char v13; // dl
  unsigned __int64 v14; // rbx

  if ( a1 >= 6u || a2 > 1u || a3 > 1u || Size > 0x10000 )
    return 0;
  v7 = 0;
  v8 = 8 * (a2 & 1 | (2 * a3));
  if ( Size >= 0x100 )
    v7 = 32;
  v9 = v7 | v8;
  v10 = Size;
  *a6 = a1 & 7 | v9;
  v11 = 0;
  do
  {
    ++v11;
    v12 = v10 & 0x7F;
    v10 >>= 7;
    v13 = v12 | 0x80;
    if ( v10 == 0 )
      v13 = v12;
    a6[v11] = v13;
  }
  while ( v10 != 0 );
  v14 = v11 + 1;
  if ( Size != 0 )
  {
    memcpy(&a6[v14], a4, Size);
    v14 += Size;
  }
  *(_WORD *)&a6[v14] = sub_140001000((__int64)a6, v14);
  return v14 + 2;
}

// ---- 0x140001390 sub_140001390 (size=101) ----
unsigned __int64 __fastcall sub_140001390(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  __int64 v4; // r9
  char v5; // cl
  unsigned __int64 v6; // rax
  char v8; // r8

  v4 = 0;
  v5 = 0;
  v6 = 0;
  if ( a2 != 0 )
  {
    while ( v6 < 5 )
    {
      v8 = *(_BYTE *)(a1 + v6);
      v4 |= (unsigned __int64)(v8 & 0x7F) << v5;
      if ( v8 >= 0 )
      {
        if ( v6 == 0 || v8 != 0 )
        {
          *a3 = v4;
          return v6 + 1;
        }
        return 0;
      }
      v5 += 7;
      if ( ++v6 >= a2 )
        return 0;
    }
  }
  return 0;
}

// ---- 0x140001450 sub_140001450 (size=58) ----
int __fastcall sub_140001450(FILE *Stream, char *Format, _locale_t Locale, va_list ArgList)
{
  unsigned __int64 *v8; // rax

  v8 = _local_stdio_printf_options();
  return __stdio_common_vfprintf(*v8, Stream, Format, Locale, ArgList);
}

// ---- 0x140001490 sub_140001490 (size=526) ----
__int64 sub_140001490()
{
  char *v0; // r15
  void *v1; // rax
  void *v2; // rdi
  unsigned int v3; // ebp
  unsigned __int64 v4; // rsi
  unsigned __int64 v5; // r14
  int v6; // eax
  unsigned __int64 v7; // rbx
  const char *v8; // rcx
  __int64 v10; // [rsp+80h] [rbp+8h] BYREF
  int v11; // [rsp+88h] [rbp+10h] BYREF
  __int64 v12; // [rsp+90h] [rbp+18h] BYREF
  __int64 v13; // [rsp+98h] [rbp+20h] BYREF

  v10 = 0;
  v0 = (char *)sub_140001E00(&v10);
  v1 = malloc(0x10000u);
  v2 = v1;
  if ( v0 != nullptr && v1 != nullptr )
  {
    v3 = 0;
    v4 = 0;
    v5 = v10;
    if ( v10 != 0 )
    {
      while ( 1 )
      {
        v13 = 0;
        v12 = 0;
        LOBYTE(v11) = 0;
        LOBYTE(v10) = 0;
        v6 = sub_1400010C0(&v0[v4], v5 - v4, &v13, &v11, &v10, v2, (size_t *)&v12);
        if ( v6 != 0 )
          break;
        sub_140001DA0("type=%u flags=%u len=%zu data=");
        if ( v12 != 0 )
        {
          v7 = 0;
          do
          {
            sub_140001DA0("%02x");
            ++v7;
          }
          while ( v7 < v12 );
        }
        else
        {
          putchar(45);
        }
        putchar(10);
        v4 += v13;
        if ( v4 >= v5 )
          goto LABEL_21;
      }
      v8 = "ERR type";
      if ( v6 != 2 )
        v8 = "ERR hdr";
      switch ( v6 )
      {
        case 3:
          v8 = "ERR trunc";
          v3 = 4;
          break;
        case 4:
          v8 = "ERR crc";
          v3 = 3;
          break;
        case 5:
          v8 = "ERR len";
          v3 = 5;
          break;
        default:
          v3 = 2;
          break;
      }
      puts(v8);
    }
LABEL_21:
    free(v0);
    free(v2);
    return v3;
  }
  else
  {
    free(v0);
    free(v2);
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x1400016A0 sub_1400016A0 (size=1006) ----
__int64 sub_1400016A0()
{
  char *v0; // rdi
  void *v1; // rbp
  void *v2; // rax
  void *v3; // rbx
  unsigned __int64 v4; // rsi
  unsigned int v5; // r12d
  __int64 v6; // r13
  char *v7; // r15
  unsigned __int64 i; // rax
  unsigned __int64 v9; // rdx
  bool v10; // zf
  unsigned __int64 v11; // r8
  __int64 v12; // rcx
  char *v13; // rcx
  __int64 v14; // rbx
  unsigned int v15; // eax
  unsigned __int8 v16; // r14
  char *v17; // rcx
  __int64 v18; // rbx
  unsigned int v19; // eax
  unsigned __int8 v20; // bp
  char *v21; // rcx
  __int64 v22; // rbx
  unsigned int v23; // eax
  _BYTE *v24; // r10
  size_t v25; // r9
  size_t v26; // r8
  int v27; // ecx
  int v28; // edx
  int v29; // ecx
  int v30; // ecx
  unsigned __int8 v31; // dl
  void *v32; // rbp
  size_t v33; // rbx
  FILE *v34; // rax
  __int64 v36; // [rsp+30h] [rbp-98h]
  __int64 v37; // [rsp+38h] [rbp-90h]
  __int64 v38; // [rsp+40h] [rbp-88h]
  unsigned __int64 v39; // [rsp+48h] [rbp-80h]
  char *String; // [rsp+60h] [rbp-68h]
  char *v41; // [rsp+68h] [rbp-60h]
  char *v42; // [rsp+70h] [rbp-58h]
  _BYTE *v43; // [rsp+78h] [rbp-50h]
  char *EndPtr; // [rsp+D0h] [rbp+8h] BYREF
  void *Block; // [rsp+D8h] [rbp+10h]
  void *Buffer; // [rsp+E0h] [rbp+18h]

  EndPtr = nullptr;
  v0 = (char *)sub_140001E00(&EndPtr);
  Buffer = malloc(0x10008u);
  v1 = Buffer;
  v2 = malloc(0x10000u);
  Block = v2;
  v3 = v2;
  if ( v0 == nullptr || v1 == nullptr || v2 == nullptr )
  {
    free(v0);
    free(v1);
    free(v3);
    puts("ERR mem");
    return 3;
  }
  v4 = 0;
  v5 = 0;
  v6 = 0;
  v7 = EndPtr;
  if ( EndPtr == nullptr )
    goto LABEL_60;
  while ( 1 )
  {
    ++v6;
    for ( i = v4; v4 < (unsigned __int64)v7; ++v4 )
    {
      if ( v0[v4] == 10 )
        break;
    }
    v9 = v4;
    if ( v4 < (unsigned __int64)v7 )
      ++v4;
    v10 = v9 == i;
    if ( v9 > i )
    {
      if ( v0[v9 - 1] != 13 )
        goto LABEL_14;
      v10 = --v9 == i;
    }
    if ( v10 )
      goto LABEL_57;
LABEL_14:
    v11 = 0;
    if ( i >= v9 )
      goto LABEL_59;
    do
    {
      if ( v11 >= 6 )
        break;
      while ( v0[i] == 32 )
      {
        if ( ++i >= v9 )
          goto LABEL_23;
      }
      (&String)[v11] = &v0[i];
      v12 = 0;
      *(&v36 + v11) = 0;
      do
      {
        if ( v0[i] == 32 )
          break;
        ++v12;
        ++i;
        *(&v36 + v11) = v12;
      }
      while ( i < v9 );
      ++v11;
    }
    while ( i < v9 );
LABEL_23:
    if ( v11 != 4 )
      goto LABEL_59;
    v13 = String;
    v14 = v36;
    String[v36] = 0;
    v15 = strtoul(v13, &EndPtr, 10);
    v16 = v15;
    if ( *EndPtr != 0 )
      goto LABEL_59;
    if ( v14 == 0 )
      goto LABEL_59;
    if ( v15 > 5 )
      goto LABEL_59;
    v17 = v41;
    v18 = v37;
    v41[v37] = 0;
    v19 = strtoul(v17, &EndPtr, 10);
    v20 = v19;
    if ( *EndPtr != 0 )
      goto LABEL_59;
    if ( v18 == 0 )
      goto LABEL_59;
    if ( v19 > 1 )
      goto LABEL_59;
    v21 = v42;
    v22 = v38;
    v42[v38] = 0;
    v23 = strtoul(v21, &EndPtr, 10);
    if ( *EndPtr != 0 || v22 == 0 || v23 > 1 )
      goto LABEL_59;
    v24 = v43;
    if ( v39 != 1 || (v25 = 0, *v43 != 45) )
    {
      if ( (v39 & 1) != 0 )
        goto LABEL_59;
      v25 = v39 >> 1;
      if ( v39 >> 1 > 0x10000 )
        goto LABEL_59;
      if ( v25 != 0 )
        break;
    }
LABEL_55:
    v31 = v20;
    v32 = Buffer;
    v33 = sub_140001290(v16, v31, v23, Block, v25, Buffer);
    if ( v33 == 0 )
      goto LABEL_59;
    v34 = __acrt_iob_func(1u);
    fwrite(v32, 1u, v33, v34);
LABEL_57:
    if ( v4 >= (unsigned __int64)v7 )
      goto LABEL_60;
  }
  v26 = 0;
  while ( 1 )
  {
    v27 = (unsigned __int8)v24[2 * v26];
    if ( (unsigned int)(v27 - 48) > 9 )
    {
      if ( (unsigned int)(v27 - 97) > 5 )
      {
        v28 = v27 - 55;
        if ( (unsigned int)(v27 - 65) > 5 )
          v28 = -1;
      }
      else
      {
        v28 = v27 - 87;
      }
    }
    else
    {
      v28 = v27 - 48;
    }
    v29 = (unsigned __int8)v24[2 * v26 + 1];
    if ( (unsigned int)(v29 - 48) > 9 )
    {
      if ( (unsigned int)(v29 - 97) > 5 )
        v30 = (unsigned int)(v29 - 65) > 5 ? -1 : v29 - 55;
      else
        v30 = v29 - 87;
    }
    else
    {
      v30 = v29 - 48;
    }
    if ( v28 < 0 || v30 < 0 )
      break;
    *((_BYTE *)Block + v26++) = v30 | (16 * v28);
    if ( v26 >= v25 )
      goto LABEL_55;
  }
LABEL_59:
  sub_140001DA0("ERR line %lu\n");
  v5 = 2;
LABEL_60:
  free(v0);
  free(Buffer);
  free(Block);
  return v5;
}

// ---- 0x140001AC0 main (size=732) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  __int64 v13; // rcx
  char v14; // al
  char *v15; // r15
  void *v16; // rax
  void *v17; // rdi
  int v18; // esi
  unsigned __int64 v19; // rbp
  unsigned __int64 v20; // r14
  int v21; // eax
  unsigned __int64 v22; // rbx
  const char *v23; // rcx
  int v24[2]; // [rsp+40h] [rbp-48h] BYREF
  __int64 v25; // [rsp+90h] [rbp+8h] BYREF
  unsigned __int64 v26; // [rsp+A0h] [rbp+18h] BYREF
  __int64 v27; // [rsp+A8h] [rbp+20h] BYREF

  v5 = __acrt_iob_func(0);
  v6 = _fileno(v5);
  _setmode(v6, 0x8000);
  v7 = __acrt_iob_func(1u);
  v8 = _fileno(v7);
  _setmode(v8, 0x8000);
  if ( argc == 2 )
  {
    v9 = argv[1];
    v10 = 0;
    while ( 1 )
    {
      v11 = v9[v10++];
      if ( v11 != aEnc[v10 - 1] )
        break;
      if ( v10 == 4 )
        return sub_1400016A0();
    }
    v13 = 0;
    while ( 1 )
    {
      v14 = v9[v13++];
      if ( v14 != aDec[v13 - 1] )
        break;
      if ( v13 == 4 )
      {
        v26 = 0;
        v15 = (char *)sub_140001E00(&v26);
        v16 = malloc(0x10000u);
        v17 = v16;
        if ( v15 != nullptr && v16 != nullptr )
        {
          v18 = 0;
          v19 = 0;
          v20 = v26;
          if ( v26 != 0 )
          {
            while ( 1 )
            {
              *(_QWORD *)v24 = 0;
              v27 = 0;
              LOBYTE(v26) = 0;
              LOBYTE(v25) = 0;
              v21 = sub_1400010C0(&v15[v19], v20 - v19, v24, &v26, &v25, v17, (size_t *)&v27);
              if ( v21 != 0 )
                break;
              sub_140001DA0("type=%u flags=%u len=%zu data=");
              if ( v27 != 0 )
              {
                v22 = 0;
                do
                {
                  sub_140001DA0("%02x");
                  ++v22;
                }
                while ( v22 < v27 );
              }
              else
              {
                putchar(45);
              }
              putchar(10);
              v19 += *(_QWORD *)v24;
              if ( v19 >= v20 )
                goto LABEL_29;
            }
            v23 = "ERR type";
            if ( v21 != 2 )
              v23 = "ERR hdr";
            switch ( v21 )
            {
              case 3:
                v23 = "ERR trunc";
                v18 = 4;
                break;
              case 4:
                v23 = "ERR crc";
                v18 = 3;
                break;
              case 5:
                v23 = "ERR len";
                v18 = 5;
                break;
              default:
                v18 = 2;
                break;
            }
            puts(v23);
          }
LABEL_29:
          free(v15);
          free(v17);
          return v18;
        }
        else
        {
          free(v15);
          free(v17);
          puts("ERR mem");
          return 3;
        }
      }
    }
  }
  puts("ERR usage");
  return 2;
}

// ---- 0x140001DA0 sub_140001DA0 (size=85) ----
int sub_140001DA0(char *Format, ...)
{
  FILE *v2; // rbx
  unsigned __int64 *v3; // rax
  va_list va; // [rsp+58h] [rbp+10h] BYREF

  va_start(va, Format);
  v2 = __acrt_iob_func(1u);
  v3 = _local_stdio_printf_options();
  return __stdio_common_vfprintf(*v3, v2, Format, nullptr, va);
}

// ---- 0x140001E00 sub_140001E00 (size=173) ----
char *__fastcall sub_140001E00(_QWORD *a1)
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
      v7 = __acrt_iob_func(0);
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

// ---- 0x140002178 sub_140002178 (size=10) ----
void sub_140002178()
{
  set_app_type(_crt_console_app);
}

// ---- 0x140002788 sub_140002788 (size=11) ----
void sub_140002788()
{
  dword_140005110 = 0;
}

// ---- 0x140002798 nullsub_3 (size=1) ----
void nullsub_3()
{
  ;
}

// ---- 0x140002848 sub_140002848 (size=3) ----
__int64 sub_140002848()
{
  return 0;
}

// ---- 0x140002924 sub_140002924 (size=4) ----
__int64 __fastcall sub_140002924(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x140002928 sub_140002928 (size=4) ----
__int64 __fastcall sub_140002928(__int64 a1)
{
  return *(_QWORD *)a1;
}

// ---- 0x14000296C nullsub_4 (size=3) ----
void nullsub_4()
{
  ;
}

// ---- 0x140002A30 sub_140002A30 (size=11) ----
__int64 __fastcall sub_140002A30(__int64 a1)
{
  return _InterlockedExchange64(&_castguard_check_failure_user_handled_fptr, a1);
}

// ---- 0x140002AAC nullsub_5 (size=3) ----
void nullsub_5()
{
  ;
}

// ---- 0x140002B80 sub_140002B80 (size=3) ----
__int64 sub_140002B80()
{
  return 0;
}

// ---- 0x140002F90 _guard_dispatch_icall_nop (size=2) ----
__int64 __fastcall guard_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

// ---- 0x140002FB0 _guard_xfg_dispatch_icall_nop (size=6) ----
// attributes: thunk
__int64 __fastcall guard_xfg_dispatch_icall_nop()
{
  __int64 (*v0)(void); // rax

  return v0();
}

---

Output exactly one ```c code block with the complete C source file.
