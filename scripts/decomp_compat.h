/* Shared header given to every candidate function, whichever tool produced it.
 * Defines the type names decompilers print, so tier 1 measures the code, not naming
 * conventions. Same header for IDA, Ghidra, angr and every model.
 */
#ifndef DECOMP_COMPAT_H
#define DECOMP_COMPAT_H
#include <stdint.h>
#include <stddef.h>

/* IDA / Hex-Rays */
typedef uint8_t  _BYTE;
typedef uint16_t _WORD;
typedef uint32_t _DWORD;
typedef uint64_t _QWORD;
#ifndef _MSC_VER /* built-in types in MSVC and clang-cl */
typedef int8_t   __int8;
typedef int16_t  __int16;
typedef int32_t  __int32;
typedef int64_t  __int64;
#endif
typedef uint8_t  _BOOL1;
typedef uint32_t _BOOL4;

/* Ghidra */
typedef uint8_t  undefined;
typedef uint8_t  undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t  byte;
typedef uint16_t ushort;
typedef uint32_t uint;
typedef uint64_t ulong;
typedef int64_t  longlong;
typedef uint64_t ulonglong;
typedef uint8_t  bool1;

#endif
