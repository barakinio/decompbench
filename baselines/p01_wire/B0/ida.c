// ---- 0x140001000 sub_140001000 (size=400) ----
__int64 __fastcall sub_140001000(
        unsigned __int8 a1,
        unsigned __int8 a2,
        unsigned __int8 a3,
        const void *a4,
        size_t Size,
        _BYTE *a6)
{
  __int16 v7; // ax
  char v8; // [rsp+28h] [rbp-20h]
  __int64 v9; // [rsp+30h] [rbp-18h]
  __int64 v10; // [rsp+30h] [rbp-18h]

  if ( a1 >= 6u || a2 > 1u || a3 > 1u || Size > 0x10000 )
    return 0;
  if ( Size < 0x100 )
    v8 = 0;
  else
    v8 = 32;
  *a6 = v8 | (16 * (a3 & 1)) | (8 * (a2 & 1)) | a1 & 7;
  v9 = sub_140001520(Size, a6 + 1) + 1;
  if ( Size != 0 )
  {
    memcpy(&a6[v9], a4, Size);
    v9 += Size;
  }
  v7 = sub_140001460(a6, v9);
  a6[v9] = v7;
  v10 = v9 + 1;
  a6[v10] = HIBYTE(v7);
  return v10 + 1;
}

// ---- 0x1400011A0 sub_1400011A0 (size=689) ----
__int64 __fastcall sub_1400011A0(
        unsigned __int8 *a1,
        unsigned __int64 a2,
        _QWORD *a3,
        _BYTE *a4,
        _BYTE *a5,
        void *a6,
        size_t *a7)
{
  unsigned __int8 v8; // [rsp+20h] [rbp-58h]
  size_t Size; // [rsp+28h] [rbp-50h]
  __int64 v10; // [rsp+38h] [rbp-40h]
  unsigned int v11; // [rsp+44h] [rbp-34h]
  int v12; // [rsp+48h] [rbp-30h]
  unsigned __int64 v13; // [rsp+50h] [rbp-28h] BYREF
  int v14; // [rsp+58h] [rbp-20h]
  int v15; // [rsp+5Ch] [rbp-1Ch]
  __int64 v16; // [rsp+60h] [rbp-18h]

  v13 = 0;
  if ( a2 == 0 )
    return 3;
  v8 = *a1;
  if ( (*a1 & 0xC0) != 0 )
    return 1;
  v11 = v8 & 7;
  if ( v11 >= 6 )
    return 2;
  v15 = ((int)v8 >> 3) & 1;
  v14 = ((int)v8 >> 4) & 1;
  v12 = ((int)v8 >> 5) & 1;
  if ( a2 < 2 )
    return 3;
  v16 = sub_1400015A0(a1 + 1, a2 - 1, &v13);
  if ( v16 == 0 )
    return 1;
  if ( v13 > 0x10000 )
    return 5;
  if ( v13 >= 0x100 != v12 )
    return 1;
  v10 = v16 + 1;
  Size = v13;
  if ( a2 - (v16 + 1) < v13 || a2 - v10 - v13 < 2 )
    return 3;
  if ( (unsigned __int16)sub_140001460(a1, v13 + v10) != *(unsigned __int16 *)&a1[Size + v10] )
    return 4;
  if ( Size != 0 )
    memcpy(a6, &a1[v10], Size);
  *a4 = v11;
  *a5 = (4 * v12) | (2 * v14) | v15;
  *a7 = Size;
  *a3 = v10 + Size + 2;
  return 0;
}

// ---- 0x140001460 sub_140001460 (size=179) ----
__int64 __fastcall sub_140001460(__int64 a1, unsigned __int64 a2)
{
  unsigned __int16 v3; // [rsp+0h] [rbp-18h]
  int j; // [rsp+4h] [rbp-14h]
  unsigned __int64 i; // [rsp+8h] [rbp-10h]

  v3 = 0xFFFFu;
  for ( i = 0; i < a2; ++i )
  {
    v3 ^= *(unsigned __int8 *)(i + a1) << 8;
    for ( j = 0; j < 8; ++j )
    {
      if ( (v3 & 0x8000) != 0 )
        v3 = (2 * v3) ^ 0x8BB7;
      else
        v3 *= 2;
    }
  }
  return v3;
}

// ---- 0x140001520 sub_140001520 (size=121) ----
__int64 __fastcall sub_140001520(unsigned __int64 a1, __int64 a2)
{
  char v3; // [rsp+0h] [rbp-18h]
  __int64 v4; // [rsp+8h] [rbp-10h]

  v4 = 0;
  do
  {
    v3 = a1 & 0x7F;
    a1 >>= 7;
    if ( a1 != 0 )
      v3 |= 0x80u;
    *(_BYTE *)(v4 + a2) = v3;
    ++v4;
  }
  while ( a1 != 0 );
  return v4;
}

// ---- 0x1400015A0 sub_1400015A0 (size=217) ----
unsigned __int64 __fastcall sub_1400015A0(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  char v4; // [rsp+0h] [rbp-28h]
  char v5; // [rsp+4h] [rbp-24h]
  unsigned __int64 i; // [rsp+8h] [rbp-20h]
  __int64 v7; // [rsp+10h] [rbp-18h]

  v7 = 0;
  v5 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= a2 || i >= 5 )
      return 0;
    v4 = *(_BYTE *)(i + a1);
    v7 |= (unsigned __int64)(v4 & 0x7F) << v5;
    if ( (v4 & 0x80) == 0 )
      break;
    v5 += 7;
  }
  if ( i != 0 && v4 == 0 )
    return 0;
  *a3 = v7;
  return i + 1;
}

// ---- 0x140001680 sub_140001680 (size=79) ----
__int64 __fastcall sub_140001680(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x1400016E0 sub_1400016E0 (size=274) ----
char *__fastcall sub_1400016E0(_QWORD *a1)
{
  FILE *v2; // rax
  size_t Size; // [rsp+20h] [rbp-38h]
  __int64 v4; // [rsp+28h] [rbp-30h]
  char *Block; // [rsp+30h] [rbp-28h]
  char *v6; // [rsp+38h] [rbp-20h]
  size_t v7; // [rsp+40h] [rbp-18h]

  Size = 4096;
  v4 = 0;
  Block = (char *)malloc(0x1000u);
  if ( Block == nullptr )
    return nullptr;
  do
  {
    if ( v4 == Size )
    {
      Size *= 2LL;
      v6 = (char *)realloc(Block, Size);
      if ( v6 == nullptr )
      {
        free(Block);
        return nullptr;
      }
      Block = v6;
    }
    v2 = __acrt_iob_func(0);
    v7 = fread(&Block[v4], 1u, Size - v4, v2);
    v4 += v7;
  }
  while ( v7 != 0 );
  *a1 = v4;
  return Block;
}

// ---- 0x140001800 sub_140001800 (size=1776) ----
__int64 sub_140001800()
{
  FILE *v1; // rax
  unsigned int v2; // [rsp+30h] [rbp-108h]
  unsigned __int64 v3; // [rsp+38h] [rbp-100h]
  unsigned __int64 v4; // [rsp+40h] [rbp-F8h]
  unsigned __int64 v5; // [rsp+48h] [rbp-F0h]
  int v6; // [rsp+50h] [rbp-E8h]
  unsigned __int64 v7; // [rsp+58h] [rbp-E0h]
  char *Block; // [rsp+60h] [rbp-D8h]
  size_t i; // [rsp+68h] [rbp-D0h]
  unsigned int v10; // [rsp+70h] [rbp-C8h]
  int v11; // [rsp+74h] [rbp-C4h]
  int v12; // [rsp+78h] [rbp-C0h]
  unsigned int v13; // [rsp+7Ch] [rbp-BCh]
  unsigned int v14; // [rsp+80h] [rbp-B8h]
  char *EndPtr; // [rsp+88h] [rbp-B0h] BYREF
  void *Buffer; // [rsp+90h] [rbp-A8h]
  void *v17; // [rsp+98h] [rbp-A0h]
  unsigned __int64 v18; // [rsp+A0h] [rbp-98h] BYREF
  unsigned int v19; // [rsp+A8h] [rbp-90h]
  unsigned __int64 v20; // [rsp+B0h] [rbp-88h]
  size_t Size; // [rsp+B8h] [rbp-80h]
  size_t ElementCount; // [rsp+C0h] [rbp-78h]
  __int64 v23; // [rsp+C8h] [rbp-70h]
  __int64 v24; // [rsp+D0h] [rbp-68h]
  __int64 v25; // [rsp+D8h] [rbp-60h]
  unsigned __int64 v26; // [rsp+E0h] [rbp-58h]
  char *String; // [rsp+F8h] [rbp-40h]
  const char *v28; // [rsp+100h] [rbp-38h]
  const char *v29; // [rsp+108h] [rbp-30h]
  _BYTE *v30; // [rsp+110h] [rbp-28h]

  v18 = 0;
  v4 = 0;
  v6 = 0;
  Block = sub_1400016E0(&v18);
  Buffer = malloc(0x10008u);
  v17 = malloc(0x10000u);
  v2 = 0;
  if ( Block != nullptr && Buffer != nullptr && v17 != nullptr )
  {
    while ( v4 < v18 )
    {
      v20 = v4;
      v7 = 0;
      ++v6;
      while ( v4 < v18 && Block[v4] != 10 )
        ++v4;
      v5 = v4;
      if ( v4 < v18 )
        ++v4;
      if ( v5 > v20 && Block[v5 - 1] == 13 )
        --v5;
      if ( v5 != v20 )
      {
        v3 = v20;
        while ( v3 < v5 && v7 < 6 )
        {
          while ( v3 < v5 && Block[v3] == 32 )
            ++v3;
          if ( v3 >= v5 )
            break;
          (&String)[v7] = &Block[v3];
          *(&v23 + v7) = 0;
          while ( v3 < v5 && Block[v3] != 32 )
          {
            ++*(&v23 + v7);
            ++v3;
          }
          ++v7;
        }
        if ( v7 != 4 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        String[v23] = 0;
        v10 = strtoul(String, &EndPtr, 10);
        if ( *EndPtr != 0 || v23 == 0 || v10 > 5 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        v19 = v10;
        Size = 0;
        v28[v24] = 0;
        v14 = strtoul(v28, &EndPtr, 10);
        if ( *EndPtr != 0 || v24 == 0 || v14 > 1 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        v29[v25] = 0;
        v13 = strtoul(v29, &EndPtr, 10);
        if ( *EndPtr != 0 || v25 == 0 || v13 > 1 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        if ( v26 != 1 || *v30 != 45 )
        {
          if ( v26 % 2 != 0 || v26 / 2 > 0x10000 )
          {
            sub_1400022B0("ERR line %lu\n", v6);
            v2 = 2;
            break;
          }
          Size = v26 / 2;
          for ( i = 0; i < Size; ++i )
          {
            v11 = sub_140001680((unsigned __int8)v30[2 * i]);
            v12 = sub_140001680((unsigned __int8)v30[2 * i + 1]);
            if ( v11 < 0 || v12 < 0 )
            {
              sub_1400022B0("ERR line %lu\n", v6);
              v2 = 2;
              goto LABEL_56;
            }
            *((_BYTE *)v17 + i) = v12 | (16 * v11);
          }
        }
        ElementCount = sub_140001000(v19, v14, v13, v17, Size, Buffer);
        if ( ElementCount == 0 )
        {
          sub_1400022B0("ERR line %lu\n", v6);
          v2 = 2;
          break;
        }
        v1 = __acrt_iob_func(1u);
        fwrite(Buffer, 1u, ElementCount, v1);
      }
    }
LABEL_56:
    free(Block);
    free(Buffer);
    free(v17);
    return v2;
  }
  else
  {
    free(Block);
    free(Buffer);
    free(v17);
    puts(::Buffer);
    return 3;
  }
}

// ---- 0x140001F00 sub_140001F00 (size=634) ----
__int64 sub_140001F00()
{
  _WORD v1[2]; // [rsp+40h] [rbp-58h] BYREF
  int v2; // [rsp+44h] [rbp-54h]
  int v3; // [rsp+48h] [rbp-50h]
  unsigned int v4; // [rsp+4Ch] [rbp-4Ch]
  char *Buffer; // [rsp+50h] [rbp-48h]
  unsigned __int64 v6; // [rsp+58h] [rbp-40h]
  void *v7; // [rsp+60h] [rbp-38h]
  __int64 v8; // [rsp+68h] [rbp-30h] BYREF
  unsigned __int64 i; // [rsp+70h] [rbp-28h]
  void *Block; // [rsp+78h] [rbp-20h]
  unsigned __int64 v11; // [rsp+80h] [rbp-18h] BYREF
  int v12[2]; // [rsp+88h] [rbp-10h] BYREF

  v11 = 0;
  v6 = 0;
  Block = sub_1400016E0(&v11);
  v7 = malloc(0x10000u);
  v4 = 0;
  if ( Block != nullptr && v7 != nullptr )
  {
    while ( v6 < v11 )
    {
      *(_QWORD *)v12 = 0;
      v8 = 0;
      v1[0] = 0;
      v2 = sub_1400011A0((unsigned __int8 *)Block + v6, v11 - v6, v12, (_BYTE *)v1 + 1, v1, v7, (size_t *)&v8);
      if ( v2 != 0 )
      {
        Buffer = aErrHdr;
        v3 = 2;
        if ( v2 == 2 )
        {
          Buffer = aErrType;
          v3 = 2;
        }
        if ( v2 == 3 )
        {
          Buffer = aErrTrunc;
          v3 = 4;
        }
        if ( v2 == 4 )
        {
          Buffer = aErrCrc;
          v3 = 3;
        }
        if ( v2 == 5 )
        {
          Buffer = aErrLen;
          v3 = 5;
        }
        puts(Buffer);
        v4 = v3;
        break;
      }
      sub_1400022B0("type=%u flags=%u len=%zu data=", HIBYTE(v1[0]), LOBYTE(v1[0]), v8);
      if ( v8 != 0 )
      {
        for ( i = 0; i < v8; ++i )
          sub_1400022B0("%02x", *((unsigned __int8 *)v7 + i));
      }
      else
      {
        putchar(45);
      }
      putchar(10);
      v6 += *(_QWORD *)v12;
    }
    free(Block);
    free(v7);
    return v4;
  }
  else
  {
    free(Block);
    free(v7);
    puts(aErrMem_0);
    return 3;
  }
}

// ---- 0x140002180 sub_140002180 (size=195) ----
__int64 __fastcall sub_140002180(int a1, __int64 a2)
{
  FILE *v2; // rax
  int v3; // eax
  FILE *v4; // rax
  int v5; // eax

  v2 = __acrt_iob_func(0);
  v3 = _fileno(v2);
  _setmode(v3, 0x8000);
  v4 = __acrt_iob_func(1u);
  v5 = _fileno(v4);
  _setmode(v5, 0x8000);
  if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), Str2) == 0 )
    return sub_140001800();
  if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), aDec) == 0 )
    return sub_140001F00();
  puts(aErrUsage);
  return 2;
}

