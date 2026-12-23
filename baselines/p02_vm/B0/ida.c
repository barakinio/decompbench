// ---- 0x140001000 sub_140001000 (size=2852) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, void (__fastcall *a3)(__int64, _QWORD), __int64 a4)
{
  unsigned int v5; // [rsp+20h] [rbp-A48h]
  unsigned int v6; // [rsp+20h] [rbp-A48h]
  unsigned int v7; // [rsp+20h] [rbp-A48h]
  unsigned __int64 v8; // [rsp+28h] [rbp-A40h]
  int v9; // [rsp+28h] [rbp-A40h]
  unsigned int v10; // [rsp+30h] [rbp-A38h]
  unsigned __int64 v11; // [rsp+38h] [rbp-A30h]
  unsigned __int64 v12; // [rsp+40h] [rbp-A28h]
  unsigned __int64 v13; // [rsp+48h] [rbp-A20h]
  int i; // [rsp+50h] [rbp-A18h]
  int v15; // [rsp+58h] [rbp-A10h]
  BOOL v16; // [rsp+70h] [rbp-9F8h]
  unsigned int v17; // [rsp+74h] [rbp-9F4h]
  unsigned int v18; // [rsp+78h] [rbp-9F0h]
  unsigned __int64 v19; // [rsp+80h] [rbp-9E8h]
  unsigned __int64 v20; // [rsp+88h] [rbp-9E0h]
  __int64 v21; // [rsp+90h] [rbp-9D8h]
  unsigned __int64 v22; // [rsp+98h] [rbp-9D0h]
  unsigned __int64 v23; // [rsp+A0h] [rbp-9C8h]
  __int64 v24; // [rsp+A8h] [rbp-9C0h]
  __int64 v25; // [rsp+B8h] [rbp-9B0h]
  __int64 v26; // [rsp+C8h] [rbp-9A0h]
  __int64 v27; // [rsp+D0h] [rbp-998h]
  _QWORD v28[305]; // [rsp+E0h] [rbp-988h]

  v5 = 0;
  v10 = 0;
  v8 = 0;
  for ( i = 0; i < 16; ++i )
    v28[i] = 0;
  while ( 2 )
  {
    if ( v8 >= a2 )
      return 1;
    v15 = *(unsigned __int8 *)(v8 + a1);
    ++v8;
    switch ( v15 )
    {
      case 0:
        return 0;
      case 1:
        if ( v8 + 1 > a2 )
          return 1;
        if ( v5 >= 0x100 )
          return 2;
        v28[v5++ + 16] = *(unsigned __int8 *)(v8 + a1);
        ++v8;
        continue;
      case 2:
        if ( v8 + 2 > a2 )
          return 1;
        v24 = *(unsigned __int16 *)(v8 + a1);
        v8 += 2LL;
        if ( v5 >= 0x100 )
          return 2;
        v28[v5++ + 16] = v24;
        continue;
      case 3:
        if ( v5 == 0 || v5 >= 0x100 )
          return 2;
        v28[v5 + 16] = v28[v5 + 15];
        ++v5;
        continue;
      case 4:
        if ( v5 == 0 )
          return 2;
        --v5;
        continue;
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 11:
      case 12:
      case 13:
      case 14:
      case 15:
      case 17:
      case 18:
        if ( v5 < 2 )
          return 2;
        v6 = v5 - 1;
        v11 = v28[v6 + 16];
        v7 = v6 - 1;
        v12 = v28[v7 + 16];
        switch ( v15 )
        {
          case 5:
            v13 = v11 + v12;
            goto LABEL_50;
          case 6:
            v13 = v12 - v11;
            goto LABEL_50;
          case 7:
            v13 = v11 * v12;
            goto LABEL_50;
          case 8:
            if ( v11 == 0 )
              return 3;
            v13 = v12 / v11;
            goto LABEL_50;
          case 9:
            if ( v11 == 0 )
              return 3;
            v13 = v12 % v11;
LABEL_50:
            v28[v7 + 16] = v13;
            v5 = v7 + 1;
            break;
          case 11:
            v13 = v11 & v12;
            goto LABEL_50;
          case 12:
            v13 = v11 | v12;
            goto LABEL_50;
          case 13:
            v13 = v11 ^ v12;
            goto LABEL_50;
          case 14:
            if ( v11 < 0x40 )
              v19 = v12 << v11;
            else
              v19 = 0;
            v13 = v19;
            goto LABEL_50;
          case 15:
            if ( v11 < 0x40 )
              v20 = v12 >> v11;
            else
              v20 = 0;
            v13 = v20;
            goto LABEL_50;
          case 17:
            v13 = v12 < v11;
            goto LABEL_50;
          default:
            v13 = v12 == v11;
            goto LABEL_50;
        }
        continue;
      case 10:
        if ( v5 == 0 )
          return 2;
        v28[v5 + 15] = -v28[v5 + 15];
        continue;
      case 16:
        if ( v5 == 0 )
          return 2;
        v28[v5 + 15] = ~v28[v5 + 15];
        continue;
      case 19:
        if ( v8 + 2 > a2 )
          return 1;
        v8 = *(unsigned __int16 *)(v8 + a1);
        if ( v8 <= a2 )
          continue;
        return 1;
      case 20:
      case 21:
        if ( v8 + 2 > a2 )
          return 1;
        v22 = *(unsigned __int16 *)(v8 + a1);
        v8 += 2LL;
        if ( v5 == 0 )
          return 2;
        v21 = v28[--v5 + 16];
        if ( v15 == 20 )
          v16 = v21 == 0;
        else
          v16 = v21 != 0;
        if ( !v16 )
          continue;
        if ( v22 > a2 )
          return 1;
        v8 = v22;
        continue;
      case 22:
        if ( v8 + 1 > a2 )
          return 1;
        v17 = *(unsigned __int8 *)(v8 + a1);
        ++v8;
        if ( v17 >= 0x10 )
          return 5;
        if ( v5 >= 0x100 )
          return 2;
        v28[v5++ + 16] = v28[v17];
        continue;
      case 23:
        if ( v8 + 1 > a2 )
          return 1;
        v18 = *(unsigned __int8 *)(v8 + a1);
        ++v8;
        if ( v18 >= 0x10 )
          return 5;
        if ( v5 == 0 )
          return 2;
        v28[v18] = v28[--v5 + 16];
        continue;
      case 24:
        if ( v5 == 0 )
          return 2;
        --v5;
        if ( a3 != nullptr )
          a3(a4, v28[v5 + 16]);
        continue;
      case 25:
        if ( v8 + 2 > a2 )
          return 1;
        v23 = *(unsigned __int16 *)(v8 + a1);
        v9 = v8 + 2;
        if ( v23 > a2 )
          return 1;
        if ( v10 >= 0x40 )
          return 4;
        *((_DWORD *)&v28[272] + v10++) = v9;
        v8 = v23;
        continue;
      case 26:
        if ( v10 == 0 )
          return 4;
        v8 = *((unsigned int *)&v28[272] + --v10);
        continue;
      case 27:
        if ( v5 < 2 )
          return 2;
        v25 = v28[v5 + 15];
        v28[v5 + 15] = v28[v5 + 14];
        v28[v5 + 14] = v25;
        continue;
      case 28:
        if ( v5 < 2 || v5 >= 0x100 )
          return 2;
        v28[v5 + 16] = v28[v5 + 14];
        ++v5;
        continue;
      case 29:
        if ( v5 >= 3 )
        {
          v27 = v28[v5 + 13];
          v26 = v28[v5 + 15];
          v28[v5 + 13] = v28[v5 + 14];
          v28[v5 + 14] = v26;
          v28[v5 + 15] = v27;
          continue;
        }
        return 2;
      default:
        return 6;
    }
  }
}

// ---- 0x140001B30 sub_140001B30 (size=2125) ----
__int64 __fastcall sub_140001B30(
        __int64 a1,
        unsigned __int64 a2,
        __int64 a3,
        unsigned __int64 a4,
        _DWORD *a5,
        _DWORD *a6)
{
  unsigned int v7; // [rsp+20h] [rbp-C08h]
  int v8; // [rsp+24h] [rbp-C04h]
  int v9; // [rsp+28h] [rbp-C00h]
  char *Str; // [rsp+30h] [rbp-BF8h]
  int v11; // [rsp+38h] [rbp-BF0h]
  int v12; // [rsp+3Ch] [rbp-BECh]
  int i; // [rsp+40h] [rbp-BE8h]
  int k; // [rsp+44h] [rbp-BE4h]
  unsigned __int64 v15; // [rsp+48h] [rbp-BE0h] BYREF
  unsigned int v16; // [rsp+50h] [rbp-BD8h] BYREF
  unsigned __int64 v17; // [rsp+58h] [rbp-BD0h]
  char *v18; // [rsp+60h] [rbp-BC8h]
  __int64 v19; // [rsp+68h] [rbp-BC0h]
  unsigned __int64 v20; // [rsp+70h] [rbp-BB8h]
  unsigned __int64 j; // [rsp+78h] [rbp-BB0h]
  int v22; // [rsp+80h] [rbp-BA8h]
  int v23; // [rsp+84h] [rbp-BA4h]
  char *v24; // [rsp+88h] [rbp-BA0h]
  unsigned __int64 v25; // [rsp+90h] [rbp-B98h]
  char *Str1; // [rsp+98h] [rbp-B90h]
  char v27[256]; // [rsp+A0h] [rbp-B88h] BYREF
  _DWORD Destination[674]; // [rsp+1A0h] [rbp-A88h] BYREF

  v12 = 0;
  *a5 = 0;
  *a6 = 0;
  for ( i = 0; i < 2; ++i )
  {
    v17 = 0;
    v8 = 0;
    v7 = 0;
    while ( v17 < a2 )
    {
      v20 = 0;
      v9 = -1;
      v15 = 0;
      v16 = 0;
      v19 = 0;
      ++v8;
      while ( v17 < a2 && *(_BYTE *)(v17 + a1) != 10 )
      {
        if ( v20 + 1 >= 0x100 )
        {
          *a5 = v8;
          return 0;
        }
        v27[v20++] = *(_BYTE *)(v17 + a1);
        ++v17;
      }
      if ( v17 < a2 )
        ++v17;
      v27[v20] = 0;
      for ( j = 0; j < v20; ++j )
      {
        if ( v27[j] == 59 || v27[j] == 35 )
        {
          v27[j] = 0;
          break;
        }
      }
      Str = (char *)sub_1400025B0(v27);
      if ( *Str != 0 )
      {
        v24 = strchr(Str, 58);
        if ( v24 == nullptr )
          goto LABEL_29;
        *v24 = 0;
        if ( (unsigned int)sub_140002390(Str) == 0 || strlen(Str) >= 0x18 )
        {
          *a5 = v8;
          return 0;
        }
        if ( i == 0 )
        {
          if ( v12 >= 96 )
          {
            *a5 = v8;
            return 0;
          }
          strcpy((char *)&Destination[7 * v12], Str);
          Destination[7 * v12++ + 6] = v7;
        }
        Str = (char *)sub_1400025B0(v24 + 1);
        if ( *Str != 0 )
        {
LABEL_29:
          Str1 = Str;
          while ( *Str != 0 && *Str != 32 && *Str != 9 )
            ++Str;
          if ( *Str != 0 )
          {
            *Str = 0;
            v18 = (char *)sub_1400025B0(Str + 1);
          }
          else
          {
            v18 = Str;
          }
          if ( *v18 == 0 )
            v18 = nullptr;
          for ( k = 0; k < 30; ++k )
          {
            if ( strcmp(Str1, (&off_140005270)[2 * k]) == 0 )
            {
              v9 = k;
              break;
            }
          }
          if ( v9 < 0 )
          {
            *a5 = v8;
            return 0;
          }
          v11 = *((_DWORD *)&off_140005270 + 4 * v9 + 3);
          if ( v11 != 0 )
          {
            if ( v11 == 1 || v11 == 2 )
            {
              if ( v18 == nullptr || (unsigned int)sub_140002470(v18, &v15) == 0 )
              {
                *a5 = v8;
                return 0;
              }
              if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 1 || LODWORD((&off_140005270)[2 * v9 + 1]) == 2 )
              {
                v25 = 0xFFFF;
              }
              else if ( v11 == 1 )
              {
                v25 = 15;
              }
              else
              {
                v25 = 0xFFFF;
              }
              if ( v15 > v25 )
              {
                *a5 = v8;
                return 0;
              }
              if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 1 )
              {
                if ( v15 > 0xFF )
                  v22 = 3;
                else
                  v22 = 2;
                v19 = v22;
              }
              else if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 2 )
              {
                v19 = 3;
              }
              else
              {
                if ( v11 == 1 )
                  v23 = 2;
                else
                  v23 = 3;
                v19 = v23;
              }
            }
            else
            {
              if ( v18 == nullptr || (unsigned int)sub_140002390(v18) == 0 )
              {
                *a5 = v8;
                return 0;
              }
              if ( i == 1 )
              {
                if ( (unsigned int)sub_140002520(Destination, (unsigned int)v12, v18, &v16) == 0 )
                {
                  *a5 = v8;
                  return 0;
                }
                if ( v16 > 0xFFFF )
                {
                  *a5 = v8;
                  return 0;
                }
              }
              v19 = 3;
            }
          }
          else
          {
            if ( v18 != nullptr )
            {
              *a5 = v8;
              return 0;
            }
            v19 = 1;
          }
          if ( i == 1 )
          {
            if ( v19 + (unsigned __int64)v7 > a4 )
            {
              *a6 = 1;
              *a5 = v8;
              return 0;
            }
            *(_BYTE *)(a3 + v7) = (&off_140005270)[2 * v9 + 1];
            if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 1 )
            {
              if ( v19 == 2 )
              {
                *(_BYTE *)(a3 + v7 + 1) = v15;
              }
              else
              {
                *(_BYTE *)(a3 + v7) = 2;
                *(_BYTE *)(a3 + v7 + 1) = v15;
                *(_BYTE *)(a3 + v7 + 2) = BYTE1(v15);
              }
            }
            else if ( LODWORD((&off_140005270)[2 * v9 + 1]) == 2 )
            {
              *(_BYTE *)(a3 + v7 + 1) = v15;
              *(_BYTE *)(a3 + v7 + 2) = BYTE1(v15);
            }
            else if ( v11 == 1 )
            {
              *(_BYTE *)(a3 + v7 + 1) = v15;
            }
            else if ( v11 == 2 )
            {
              *(_BYTE *)(a3 + v7 + 1) = v15;
              *(_BYTE *)(a3 + v7 + 2) = BYTE1(v15);
            }
            else
            {
              *(_BYTE *)(a3 + v7 + 1) = v16;
              *(_BYTE *)(a3 + v7 + 2) = BYTE1(v16);
            }
          }
          v7 += v19;
          if ( v7 > 0xFFFF )
          {
            *a5 = v8;
            return 0;
          }
        }
      }
    }
  }
  return v7;
}

// ---- 0x140002390 sub_140002390 (size=213) ----
__int64 __fastcall sub_140002390(_BYTE *a1)
{
  __int64 i; // [rsp+20h] [rbp-18h]

  if ( *a1 == 0 )
    return 0;
  if ( isalpha((unsigned __int8)*a1) == 0 && *a1 != 95 )
    return 0;
  for ( i = 1; a1[i] != 0; ++i )
  {
    if ( isalnum((unsigned __int8)a1[i]) == 0 && a1[i] != 95 )
      return 0;
  }
  return 1;
}

// ---- 0x140002470 sub_140002470 (size=170) ----
__int64 __fastcall sub_140002470(const char *a1, unsigned __int64 *a2)
{
  char *EndPtr; // [rsp+20h] [rbp-18h] BYREF
  unsigned __int64 v4; // [rsp+28h] [rbp-10h]

  EndPtr = nullptr;
  if ( *a1 == 0 || *a1 == 45 || *a1 == 43 )
    return 0;
  v4 = strtoull(a1, &EndPtr, 0);
  if ( EndPtr == a1 || *EndPtr != 0 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140002520 sub_140002520 (size=131) ----
__int64 __fastcall sub_140002520(__int64 a1, int a2, const char *a3, _DWORD *a4)
{
  int i; // [rsp+20h] [rbp-18h]

  for ( i = 0; i < a2; ++i )
  {
    if ( strcmp((const char *)(28LL * i + a1), a3) == 0 )
    {
      *a4 = *(_DWORD *)(a1 + 28LL * i + 24);
      return 1;
    }
  }
  return 0;
}

// ---- 0x1400025B0 sub_1400025B0 (size=239) ----
const char *__fastcall sub_1400025B0(const char *a1)
{
  const char *i; // [rsp+20h] [rbp-18h]

  while ( *a1 == 32 || *a1 == 9 || *a1 == 13 || *a1 == 10 )
    ++a1;
  for ( i = &a1[strlen(a1)]; i > a1 && (*(i - 1) == 32 || *(i - 1) == 9 || *(i - 1) == 13 || *(i - 1) == 10); --i )
    ;
  *i = 0;
  return a1;
}

// ---- 0x1400026A0 sub_1400026A0 (size=274) ----
char *__fastcall sub_1400026A0(_QWORD *a1)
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

// ---- 0x1400027C0 sub_1400027C0 (size=37) ----
__int64 __fastcall sub_1400027C0(__int64 a1, __int64 a2)
{
  return sub_140002BC0("%llu\n", a2);
}

// ---- 0x1400027F0 sub_1400027F0 (size=875) ----
__int64 __fastcall sub_1400027F0(int a1, __int64 a2)
{
  FILE *v2; // rax
  int v3; // eax
  FILE *v4; // rax
  int v5; // eax
  FILE *v7; // rax
  unsigned int v8; // [rsp+30h] [rbp-58h]
  int v9; // [rsp+38h] [rbp-50h] BYREF
  int v10; // [rsp+3Ch] [rbp-4Ch] BYREF
  char *v11; // [rsp+40h] [rbp-48h]
  int v12; // [rsp+48h] [rbp-40h]
  void *Block; // [rsp+50h] [rbp-38h]
  void *Buffer; // [rsp+58h] [rbp-30h]
  void *v15; // [rsp+60h] [rbp-28h]
  unsigned __int64 v16; // [rsp+68h] [rbp-20h] BYREF
  size_t ElementCount; // [rsp+70h] [rbp-18h]
  unsigned __int64 v18; // [rsp+78h] [rbp-10h] BYREF

  v2 = __acrt_iob_func(0);
  v3 = _fileno(v2);
  _setmode(v3, 0x8000);
  v4 = __acrt_iob_func(1u);
  v5 = _fileno(v4);
  _setmode(v5, 0x8000);
  if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), Str2) == 0 )
  {
    v16 = 0;
    Block = sub_1400026A0(&v16);
    v10 = 0;
    v9 = 0;
    if ( Block != nullptr )
    {
      Buffer = malloc(0x10000u);
      if ( Buffer != nullptr )
      {
        ElementCount = sub_140001B30((__int64)Block, v16, (__int64)Buffer, 0x10000u, &v10, &v9);
        if ( ElementCount == 0 && (v10 != 0 || v9 != 0) )
        {
          if ( v9 != 0 )
            puts(aErrBig);
          else
            sub_140002BC0("ERR asm %d\n", v10);
          free(Block);
          free(Buffer);
          return 2;
        }
        else
        {
          v7 = __acrt_iob_func(1u);
          fwrite(Buffer, 1u, ElementCount, v7);
          free(Block);
          free(Buffer);
          return 0;
        }
      }
      else
      {
        free(Block);
        puts(aErrMem_0);
        return 3;
      }
    }
    else
    {
      puts(::Buffer);
      return 3;
    }
  }
  else if ( a1 == 2 && strcmp(*(const char **)(a2 + 8), aRun) == 0 )
  {
    v18 = 0;
    v15 = sub_1400026A0(&v18);
    if ( v15 != nullptr )
    {
      v12 = sub_140001000((__int64)v15, v18, (void (__fastcall *)(__int64, _QWORD))sub_1400027C0, 0);
      free(v15);
      if ( v12 != 0 )
      {
        v11 = aErrOp;
        if ( v12 == 1 )
        {
          v11 = aErrIp;
          v8 = 4;
        }
        else if ( v12 == 2 )
        {
          v11 = aErrStack;
          v8 = 5;
        }
        else if ( v12 == 3 )
        {
          v11 = aErrDiv;
          v8 = 6;
        }
        else if ( v12 == 4 )
        {
          v11 = aErrCall;
          v8 = 5;
        }
        else
        {
          if ( v12 == 5 )
            v11 = aErrLocal;
          else
            v11 = aErrOp_0;
          v8 = 2;
        }
        puts(v11);
        return v8;
      }
      else
      {
        return 0;
      }
    }
    else
    {
      puts(aErrMem_1);
      return 3;
    }
  }
  else
  {
    puts(aErrUsage);
    return 2;
  }
}

