// ---- 0x140001000 sub_140001000 (size=47) ----
__int64 __fastcall sub_140001000(__int64 a1)
{
  if ( a1 > 0x7FFF )
    return 0x7FFF;
  if ( a1 >= -32768 )
    return (unsigned __int16)a1;
  return 4294934528LL;
}

// ---- 0x140001040 sub_140001040 (size=219) ----
unsigned __int64 __fastcall sub_140001040(__int64 a1, int a2, __int64 a3, unsigned __int64 a4, __int64 a5)
{
  unsigned __int64 result; // rax
  __int64 v6; // rax
  int j; // [rsp+20h] [rbp-28h]
  unsigned __int64 i; // [rsp+28h] [rbp-20h]
  __int64 v9; // [rsp+30h] [rbp-18h]

  for ( i = 0; ; ++i )
  {
    result = a4;
    if ( i >= a4 )
      break;
    v9 = 0;
    for ( j = 0; j < a2; ++j )
    {
      if ( j <= i )
        v9 += *(__int16 *)(a3 + 2 * (i - j)) * (__int64)*(__int16 *)(a1 + 2LL * j);
    }
    v6 = sub_140001750(v9);
    *(_WORD *)(a5 + 2 * i) = sub_140001000(v6);
  }
  return result;
}

// ---- 0x140001130 sub_140001130 (size=314) ----
unsigned __int64 __fastcall sub_140001130(
        __int16 a1,
        __int16 a2,
        __int16 a3,
        __int16 a4,
        __int16 a5,
        __int64 a6,
        unsigned __int64 a7,
        __int64 a8)
{
  unsigned __int64 result; // rax
  __int64 v9; // rax
  __int16 v10; // [rsp+20h] [rbp-38h]
  __int16 v11; // [rsp+24h] [rbp-34h]
  __int16 v12; // [rsp+28h] [rbp-30h]
  __int16 v13; // [rsp+2Ch] [rbp-2Ch]
  __int16 v14; // [rsp+30h] [rbp-28h]
  __int16 v15; // [rsp+34h] [rbp-24h]
  unsigned __int64 i; // [rsp+38h] [rbp-20h]

  v10 = 0;
  v12 = 0;
  v11 = 0;
  v14 = 0;
  for ( i = 0; ; ++i )
  {
    result = a7;
    if ( i >= a7 )
      break;
    v13 = *(_WORD *)(a6 + 2 * i);
    v9 = sub_140001750(v12 * (__int64)a5 + v10 * (__int64)a4 + v13 * (__int64)a3 - v11 * (__int64)a1 - v14 * (__int64)a2);
    v15 = sub_140001000(v9);
    *(_WORD *)(a8 + 2 * i) = v15;
    v12 = v10;
    v10 = v13;
    v14 = v11;
    v11 = v15;
  }
  return result;
}

// ---- 0x140001270 sub_140001270 (size=1162) ----
__int64 __fastcall sub_140001270(int a1, __int64 a2, __int64 a3, __int64 a4)
{
  double v4; // xmm0_8
  double v5; // xmm0_8
  __int64 result; // rax
  int j; // [rsp+20h] [rbp-1068h]
  int k; // [rsp+20h] [rbp-1068h]
  int ii; // [rsp+20h] [rbp-1068h]
  int v10; // [rsp+24h] [rbp-1064h]
  int jj; // [rsp+24h] [rbp-1064h]
  int i; // [rsp+28h] [rbp-1060h]
  int m; // [rsp+2Ch] [rbp-105Ch]
  int n; // [rsp+30h] [rbp-1058h]
  int v15; // [rsp+34h] [rbp-1054h]
  int v16; // [rsp+38h] [rbp-1050h]
  int v17; // [rsp+3Ch] [rbp-104Ch]
  int v18; // [rsp+40h] [rbp-1048h]
  int v19; // [rsp+44h] [rbp-1044h]
  int v20; // [rsp+48h] [rbp-1040h]
  int v21; // [rsp+4Ch] [rbp-103Ch]
  int v22; // [rsp+50h] [rbp-1038h]
  int v23; // [rsp+54h] [rbp-1034h]
  int v24; // [rsp+58h] [rbp-1030h]
  int v25; // [rsp+5Ch] [rbp-102Ch]
  int v26; // [rsp+60h] [rbp-1028h]
  __int64 v27; // [rsp+78h] [rbp-1010h]
  _DWORD v28[1026]; // [rsp+80h] [rbp-1008h]

  for ( i = 0; i < a1 / 2; ++i )
  {
    v4 = cos(-6.283185307179586 * (double)i / (double)a1);
    v28[i] = llround(v4 * 32768.0);
    v5 = sin(-6.283185307179586 * (double)i / (double)a1);
    v28[i + 512] = llround(v5 * 32768.0);
  }
  for ( j = 0; j < a1; ++j )
  {
    *(_DWORD *)(a3 + 4LL * j) = *(__int16 *)(a2 + 2LL * j);
    *(_DWORD *)(a4 + 4LL * j) = 0;
  }
  v10 = 0;
  for ( k = 0; k < a1; ++k )
  {
    if ( k < v10 )
    {
      v25 = *(_DWORD *)(a3 + 4LL * k);
      *(_DWORD *)(a3 + 4LL * k) = *(_DWORD *)(a3 + 4LL * v10);
      *(_DWORD *)(a3 + 4LL * v10) = v25;
      v26 = *(_DWORD *)(a4 + 4LL * k);
      *(_DWORD *)(a4 + 4LL * k) = *(_DWORD *)(a4 + 4LL * v10);
      *(_DWORD *)(a4 + 4LL * v10) = v26;
    }
    for ( m = a1 >> 1; m != 0 && (m & v10) != 0; m >>= 1 )
      v10 ^= m;
    v10 ^= m;
  }
  for ( n = 2; ; n *= 2 )
  {
    result = (unsigned int)a1;
    if ( n > a1 )
      break;
    v17 = n >> 1;
    v18 = a1 / n;
    for ( ii = 0; ii < a1; ii += n )
    {
      for ( jj = 0; jj < v17; ++jj )
      {
        v16 = jj + ii;
        v15 = v17 + jj + ii;
        v20 = v28[v18 * jj];
        v19 = v28[v18 * jj + 512];
        v27 = v20 * (__int64)*(int *)(a4 + 4LL * v15) + v19 * (__int64)*(int *)(a3 + 4LL * v15);
        v22 = sub_140001750(v20 * (__int64)*(int *)(a3 + 4LL * v15) - v19 * (__int64)*(int *)(a4 + 4LL * v15));
        v24 = sub_140001750(v27);
        v21 = *(_DWORD *)(a3 + 4LL * (jj + ii));
        v23 = *(_DWORD *)(a4 + 4LL * (jj + ii));
        *(_DWORD *)(a3 + 4LL * v16) = sub_140001700(v22 + (__int64)v21, 1);
        *(_DWORD *)(a4 + 4LL * v16) = sub_140001700(v24 + (__int64)v23, 1);
        *(_DWORD *)(a3 + 4LL * v15) = sub_140001700(v21 - (__int64)v22, 1);
        *(_DWORD *)(a4 + 4LL * v15) = sub_140001700(v23 - (__int64)v24, 1);
      }
    }
  }
  return result;
}

// ---- 0x140001700 sub_140001700 (size=73) ----
__int64 __fastcall sub_140001700(__int64 a1, char a2)
{
  if ( a1 < 0 )
    return -(((1LL << a2) - a1 - 1) >> a2);
  else
    return a1 >> a2;
}

// ---- 0x140001750 sub_140001750 (size=38) ----
__int64 __fastcall sub_140001750(__int64 a1)
{
  return sub_140001700(a1 + 0x4000, 15);
}

// ---- 0x140001780 sub_140001780 (size=274) ----
char *__fastcall sub_140001780(_QWORD *a1)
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

// ---- 0x1400018A0 sub_1400018A0 (size=179) ----
__int64 __fastcall sub_1400018A0(const void *a1, size_t a2, _WORD *a3)
{
  int v4; // [rsp+20h] [rbp-38h]
  char *EndPtr; // [rsp+28h] [rbp-30h] BYREF
  char String[40]; // [rsp+30h] [rbp-28h] BYREF

  EndPtr = nullptr;
  if ( a2 == 0 || a2 >= 0x18 )
    return 0;
  memcpy(String, a1, a2);
  String[a2] = 0;
  v4 = strtol(String, &EndPtr, 10);
  if ( EndPtr == String || *EndPtr != 0 )
    return 0;
  if ( v4 < -32768 || v4 > 0x7FFF )
    return 0;
  *a3 = v4;
  return 1;
}

// ---- 0x140001960 sub_140001960 (size=452) ----
__int64 __fastcall sub_140001960(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
{
  unsigned int i; // [rsp+20h] [rbp-28h]
  unsigned __int64 v6; // [rsp+28h] [rbp-20h]
  unsigned __int64 v7; // [rsp+30h] [rbp-18h]

  v6 = 0;
  for ( i = 0; v6 < a2; ++i )
  {
    while ( v6 < a2
         && (*(_BYTE *)(v6 + a1) == 32
          || *(_BYTE *)(v6 + a1) == 9
          || *(_BYTE *)(v6 + a1) == 10
          || *(_BYTE *)(v6 + a1) == 13) )
      ++v6;
    if ( v6 >= a2 )
      break;
    v7 = v6;
    while ( v6 < a2
         && *(_BYTE *)(v6 + a1) != 32
         && *(_BYTE *)(v6 + a1) != 9
         && *(_BYTE *)(v6 + a1) != 10
         && *(_BYTE *)(v6 + a1) != 13 )
      ++v6;
    if ( (int)i >= a4 )
      return 4294967294LL;
    if ( (unsigned int)sub_1400018A0((const void *)(v7 + a1), v6 - v7, (_WORD *)(a3 + 2LL * (int)i)) == 0 )
      return 0xFFFFFFFFLL;
  }
  return i;
}

// ---- 0x140001B30 sub_140001B30 (size=67) ----
_BOOL8 __fastcall sub_140001B30(const char *a1, _WORD *a2)
{
  size_t v3; // [rsp+20h] [rbp-18h]

  v3 = strlen(a1);
  return (unsigned int)sub_1400018A0(a1, v3, a2) != 0;
}

// ---- 0x140001B80 sub_140001B80 (size=2190) ----
__int64 __fastcall sub_140001B80(int a1, __int64 a2)
{
  int v3; // [rsp+40h] [rbp-A8h]
  int i; // [rsp+44h] [rbp-A4h]
  int j; // [rsp+44h] [rbp-A4h]
  int k; // [rsp+48h] [rbp-A0h]
  int m; // [rsp+48h] [rbp-A0h]
  char *Block; // [rsp+50h] [rbp-98h]
  int n; // [rsp+58h] [rbp-90h]
  int v10; // [rsp+5Ch] [rbp-8Ch]
  int v11; // [rsp+60h] [rbp-88h]
  int v12; // [rsp+64h] [rbp-84h]
  void *v13; // [rsp+68h] [rbp-80h]
  __int16 *v14; // [rsp+70h] [rbp-78h]
  void *v15; // [rsp+78h] [rbp-70h]
  __int16 *v16; // [rsp+80h] [rbp-68h]
  void *v17; // [rsp+88h] [rbp-60h]
  _DWORD *v18; // [rsp+90h] [rbp-58h]
  _DWORD *v19; // [rsp+98h] [rbp-50h]
  int v20; // [rsp+A0h] [rbp-48h]
  unsigned __int64 v21; // [rsp+A8h] [rbp-40h] BYREF
  __int16 v22[8]; // [rsp+B0h] [rbp-38h] BYREF
  char *EndPtr[2]; // [rsp+C0h] [rbp-28h] BYREF
  _WORD v24[12]; // [rsp+D0h] [rbp-18h] BYREF

  v21 = 0;
  if ( a1 >= 2 )
  {
    Block = sub_140001780(&v21);
    if ( Block != nullptr )
    {
      if ( strcmp(*(const char **)(a2 + 8), Str2) == 0 )
      {
        v10 = a1 - 2;
        if ( a1 - 2 >= 1 && v10 <= 8 )
        {
          for ( i = 0; i < v10; ++i )
          {
            if ( !sub_140001B30(*(const char **)(a2 + 8LL * (i + 2)), &v24[i]) )
            {
              free(Block);
              puts(aErrInput);
              return 2;
            }
          }
          v13 = malloc(0x30D40u);
          v14 = (__int16 *)malloc(0x30D40u);
          if ( v13 != nullptr && v14 != nullptr )
          {
            v11 = sub_140001960((__int64)Block, v21, (__int64)v13, 100000);
            if ( v11 == -2 )
            {
              free(Block);
              free(v13);
              free(v14);
              puts(aErrInput_0);
              return 2;
            }
            else if ( v11 >= 0 )
            {
              sub_140001040((__int64)v24, v10, (__int64)v13, v11, (__int64)v14);
              for ( j = 0; j < v11; ++j )
                sub_140002470("%d\n", v14[j]);
              free(Block);
              free(v13);
              free(v14);
              return 0;
            }
            else
            {
              free(Block);
              free(v13);
              free(v14);
              puts(aErrInput_1);
              return 2;
            }
          }
          else
          {
            free(Block);
            free(v13);
            free(v14);
            puts(aErrMem_0);
            return 3;
          }
        }
        else
        {
          free(Block);
          puts(aErrUsage_0);
          return 2;
        }
      }
      else if ( strcmp(*(const char **)(a2 + 8), aIir) == 0 )
      {
        if ( a1 == 7 )
        {
          for ( k = 0; k < 5; ++k )
          {
            if ( !sub_140001B30(*(const char **)(a2 + 8LL * (k + 2)), &v22[k]) )
            {
              free(Block);
              puts(aErrInput_2);
              return 2;
            }
          }
          v15 = malloc(0x30D40u);
          v16 = (__int16 *)malloc(0x30D40u);
          if ( v15 != nullptr && v16 != nullptr )
          {
            v12 = sub_140001960((__int64)Block, v21, (__int64)v15, 100000);
            if ( v12 >= 0 )
            {
              EndPtr[1] = (char *)2;
              sub_140001130(v22[0], v22[1], v22[2], v22[3], v22[4], (__int64)v15, v12, (__int64)v16);
              for ( m = 0; m < v12; ++m )
                sub_140002470("%d\n", v16[m]);
              free(Block);
              free(v15);
              free(v16);
              return 0;
            }
            else
            {
              free(Block);
              free(v15);
              free(v16);
              puts(aErrInput_3);
              return 2;
            }
          }
          else
          {
            free(Block);
            free(v15);
            free(v16);
            puts(aErrMem_1);
            return 3;
          }
        }
        else
        {
          free(Block);
          puts(aErrUsage_1);
          return 2;
        }
      }
      else if ( strcmp(*(const char **)(a2 + 8), aFft) == 0 )
      {
        EndPtr[0] = nullptr;
        if ( a1 == 3 )
        {
          v3 = strtol(*(const char **)(a2 + 16), EndPtr, 10);
          if ( EndPtr[0] == *(char **)(a2 + 16) || *EndPtr[0] != 0 || v3 < 2 || v3 > 1024 || ((v3 - 1) & v3) != 0 )
          {
            free(Block);
            puts(aErrUsage_3);
            return 2;
          }
          else
          {
            v17 = malloc(2LL * v3);
            v18 = malloc(4LL * v3);
            v19 = malloc(4LL * v3);
            if ( v17 != nullptr && v18 != nullptr && v19 != nullptr )
            {
              v20 = sub_140001960((__int64)Block, v21, (__int64)v17, v3);
              if ( v20 >= 0 && v20 == v3 )
              {
                sub_140001270(v3, (__int64)v17, (__int64)v18, (__int64)v19);
                for ( n = 0; n < v3; ++n )
                  sub_140002470("%d %d\n", v18[n], v19[n]);
                free(Block);
                free(v17);
                free(v18);
                free(v19);
                return 0;
              }
              else
              {
                free(Block);
                free(v17);
                free(v18);
                free(v19);
                puts(aErrInput_4);
                return 2;
              }
            }
            else
            {
              free(Block);
              free(v17);
              free(v18);
              free(v19);
              puts(aErrMem_2);
              return 3;
            }
          }
        }
        else
        {
          free(Block);
          puts(aErrUsage_2);
          return 2;
        }
      }
      else
      {
        free(Block);
        puts(aErrUsage_4);
        return 2;
      }
    }
    else
    {
      puts(aErrMem);
      return 3;
    }
  }
  else
  {
    puts(Buffer);
    return 2;
  }
}

