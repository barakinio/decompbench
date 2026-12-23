// ---- 0x140001000 sub_140001000 (size=155) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2)
{
  int i; // [rsp+20h] [rbp-58h]
  _DWORD v4[3]; // [rsp+24h] [rbp-54h]
  _DWORD v5[18]; // [rsp+30h] [rbp-48h] BYREF

  *(_QWORD *)v4 = a2;
  sub_1400014F0(a1, v5);
  for ( i = 0; i < 16; ++i )
  {
    v4[2] = v4[0];
    *(_QWORD *)v4 = (unsigned int)sub_140001550(v4[0], (unsigned int)v5[i]) ^ *(_QWORD *)&v4[1];
  }
  return *(_QWORD *)v4;
}

// ---- 0x1400010B0 sub_1400010B0 (size=169) ----
unsigned __int64 __fastcall sub_1400010B0(__int64 a1, __int64 a2)
{
  int i; // [rsp+20h] [rbp-68h]
  unsigned int v4; // [rsp+24h] [rbp-64h]
  unsigned int v5; // [rsp+28h] [rbp-60h]
  unsigned int v6; // [rsp+30h] [rbp-58h]
  _DWORD v7[18]; // [rsp+40h] [rbp-48h] BYREF

  v4 = HIDWORD(a2);
  v5 = a2;
  sub_1400014F0(a1, v7);
  for ( i = 15; i >= 0; --i )
  {
    v6 = v4;
    v4 = sub_140001550(v4, (unsigned int)v7[i]) ^ v5;
    v5 = v6;
  }
  return v5 | ((unsigned __int64)v4 << 32);
}

// ---- 0x140001160 sub_140001160 (size=201) ----
__int128 *__fastcall sub_140001160(_OWORD *a1, __int64 a2, _OWORD *a3)
{
  int i; // [rsp+20h] [rbp-48h]
  __int128 v5; // [rsp+28h] [rbp-40h] BYREF
  _OWORD v6[3]; // [rsp+38h] [rbp-30h] BYREF

  sub_1400015E0(&v5);
  LODWORD(v5) = 1;
  v6[0] = *a1;
  for ( i = 126; i >= 0; --i )
  {
    sub_140001990(&v5, &v5, &v5);
    if ( ((*(_DWORD *)(a2 + 4LL * ((unsigned int)i >> 5)) >> (i & 0x1F)) & 1) != 0 )
      sub_140001990(&v5, &v5, v6);
  }
  *a3 = v5;
  return &v5;
}

// ---- 0x140001230 sub_140001230 (size=296) ----
_BOOL8 __fastcall sub_140001230(const char *a1, __int64 a2)
{
  unsigned int j; // [rsp+20h] [rbp-28h]
  int v4; // [rsp+24h] [rbp-24h]
  int v5; // [rsp+28h] [rbp-20h]
  int v6; // [rsp+2Ch] [rbp-1Ch]
  size_t i; // [rsp+30h] [rbp-18h]
  size_t v8; // [rsp+38h] [rbp-10h]

  v8 = strlen(a1);
  if ( v8 == 0 || v8 > 0x20 )
    return false;
  sub_1400015E0(a2);
  for ( i = 0; i < v8; ++i )
  {
    v5 = sub_140001BB0((unsigned __int8)a1[i]);
    if ( v5 < 0 )
      return false;
    v4 = v5;
    for ( j = 0; j < 4; ++j )
    {
      v6 = v4 | (16 * *(_DWORD *)(a2 + 4LL * j));
      v4 = *(_DWORD *)(a2 + 4LL * j) >> 28;
      *(_DWORD *)(a2 + 4LL * j) = v6;
    }
    if ( v4 != 0 )
      return false;
  }
  return *(_DWORD *)(a2 + 12) >= 0;
}

// ---- 0x140001360 sub_140001360 (size=175) ----
__int64 __fastcall sub_140001360(__int64 a1, __int64 a2)
{
  int i; // [rsp+0h] [rbp-18h]
  int v4; // [rsp+4h] [rbp-14h]
  int v5; // [rsp+8h] [rbp-10h]
  int v6; // [rsp+Ch] [rbp-Ch]

  v4 = 0;
  v6 = 0;
  for ( i = 31; i >= 0; --i )
  {
    v5 = (*(_DWORD *)(a1 + 4LL * ((unsigned int)i >> 3)) >> (4 * (i & 7))) & 0xF;
    if ( v5 != 0 || v6 != 0 || i == 0 )
    {
      *(_BYTE *)(a2 + v4++) = a0123456789abcd[v5];
      v6 = 1;
    }
  }
  *(_BYTE *)(a2 + v4) = 0;
  return v4;
}

// ---- 0x140001420 sub_140001420 (size=41) ----
__int64 __fastcall sub_140001420(int a1, char a2)
{
  return (unsigned int)__ROL4__(a1, a2);
}

// ---- 0x140001450 sub_140001450 (size=145) ----
unsigned __int64 __fastcall sub_140001450(_QWORD *a1)
{
  unsigned __int64 v2; // [rsp+0h] [rbp-18h]

  *a1 -= 0x61C8864680B583EBLL;
  v2 = 0xBF58476D1CE4E5B9uLL * ((*a1 >> 30) ^ *a1);
  return ((0x94D049BB133111EBuLL * ((v2 >> 27) ^ v2)) >> 31) ^ (0x94D049BB133111EBuLL * ((v2 >> 27) ^ v2));
}

// ---- 0x1400014F0 sub_1400014F0 (size=85) ----
__int64 __fastcall sub_1400014F0(__int64 a1, __int64 a2)
{
  __int64 result; // rax
  int i; // [rsp+20h] [rbp-18h]
  __int64 v4; // [rsp+28h] [rbp-10h] BYREF

  result = a1;
  v4 = a1;
  for ( i = 0; i < 16; ++i )
  {
    *(_DWORD *)(a2 + 4LL * i) = sub_140001450(&v4) >> 32;
    result = (unsigned int)(i + 1);
  }
  return result;
}

// ---- 0x140001550 sub_140001550 (size=125) ----
__int64 __fastcall sub_140001550(unsigned int a1, int a2)
{
  int v2; // eax
  int v4; // [rsp+20h] [rbp-18h]
  unsigned int v5; // [rsp+20h] [rbp-18h]

  v4 = a2 ^ a1;
  v2 = sub_140001420(a2 ^ a1, 7);
  v5 = -1028477387 * (((-2048144789 * (v2 ^ (unsigned int)v4)) >> 13) ^ (-2048144789 * (v2 ^ v4)));
  return HIWORD(v5) ^ v5;
}

// ---- 0x1400015E0 sub_1400015E0 (size=90) ----
__int64 __fastcall sub_1400015E0(_DWORD *a1)
{
  a1[3] = 0;
  a1[2] = 0;
  a1[1] = 0;
  *a1 = 0;
  return 0;
}

// ---- 0x140001640 sub_140001640 (size=108) ----
_BOOL8 __fastcall sub_140001640(_DWORD *a1)
{
  return (a1[3] | a1[2] | a1[1] | *a1) == 0;
}

// ---- 0x1400016C0 sub_1400016C0 (size=116) ----
_BOOL8 __fastcall sub_1400016C0(_DWORD *a1)
{
  return *a1 == -1 && a1[1] == -1 && a1[2] == -1 && a1[3] == 0x7FFFFFFF;
}

// ---- 0x140001740 sub_140001740 (size=380) ----
unsigned int *__fastcall sub_140001740(_OWORD *a1, __int64 a2, __int64 a3)
{
  unsigned int i; // [rsp+20h] [rbp-48h]
  unsigned int j; // [rsp+20h] [rbp-48h]
  unsigned int v6; // [rsp+24h] [rbp-44h]
  unsigned int v7; // [rsp+24h] [rbp-44h]
  unsigned int v8; // [rsp+28h] [rbp-40h]
  unsigned __int64 v9; // [rsp+30h] [rbp-38h]
  unsigned __int64 v10; // [rsp+30h] [rbp-38h]
  unsigned __int64 v11; // [rsp+30h] [rbp-38h]
  unsigned int v12[12]; // [rsp+38h] [rbp-30h] BYREF

  v6 = 0;
  for ( i = 0; i < 4; ++i )
  {
    v9 = v6 + *(unsigned int *)(a3 + 4LL * i) + (unsigned __int64)*(unsigned int *)(a2 + 4LL * i);
    v12[i] = v9;
    v6 = HIDWORD(v9);
  }
  while ( 1 )
  {
    v8 = v12[3] >> 31;
    if ( (v12[3] & 0x80000000) == 0 )
      break;
    v12[3] &= ~0x80000000;
    v10 = v8 + (unsigned __int64)v12[0];
    v12[0] += v8;
    v7 = HIDWORD(v10);
    for ( j = 1; j < 4 && v7 != 0; ++j )
    {
      v11 = v7 + (unsigned __int64)v12[j];
      v12[j] = v11;
      v7 = HIDWORD(v11);
    }
  }
  if ( sub_1400016C0(v12) )
    sub_1400015E0(v12);
  *a1 = *(_OWORD *)v12;
  return v12;
}

// ---- 0x1400018D0 sub_1400018D0 (size=171) ----
__int64 __fastcall sub_1400018D0(__int64 a1, int a2, unsigned int a3, _DWORD *a4)
{
  __int64 result; // rax
  unsigned int i; // [rsp+20h] [rbp-18h]

  sub_1400015E0(a4);
  for ( i = 0; ; ++i )
  {
    result = a3;
    if ( i >= a3 )
      break;
    a4[i >> 5] |= ((*(_DWORD *)(a1 + 4LL * ((i + a2) >> 5)) >> ((i + a2) & 0x1F)) & 1) << (i & 0x1F);
  }
  return result;
}

// ---- 0x140001990 sub_140001990 (size=533) ----
__int128 *__fastcall sub_140001990(_OWORD *a1, __int64 a2, __int64 a3)
{
  unsigned int i; // [rsp+20h] [rbp-B8h]
  unsigned int j; // [rsp+20h] [rbp-B8h]
  unsigned int k; // [rsp+24h] [rbp-B4h]
  unsigned int v7; // [rsp+28h] [rbp-B0h]
  unsigned int v8; // [rsp+2Ch] [rbp-ACh]
  unsigned __int64 v9; // [rsp+30h] [rbp-A8h]
  unsigned __int64 v10; // [rsp+38h] [rbp-A0h]
  unsigned __int64 v11; // [rsp+40h] [rbp-98h]
  _DWORD v12[4]; // [rsp+48h] [rbp-90h] BYREF
  __int128 v13; // [rsp+58h] [rbp-80h] BYREF
  _DWORD v14[8]; // [rsp+68h] [rbp-70h] BYREF
  _DWORD v15[4]; // [rsp+88h] [rbp-50h] BYREF
  _DWORD v16[4]; // [rsp+98h] [rbp-40h] BYREF
  _OWORD v17[3]; // [rsp+A8h] [rbp-30h] BYREF

  for ( i = 0; i < 8; ++i )
    v14[i] = 0;
  for ( j = 0; j < 4; ++j )
  {
    v8 = 0;
    for ( k = 0; k < 4; ++k )
    {
      v10 = v8
          + *(unsigned int *)(a3 + 4LL * k) * (unsigned __int64)*(unsigned int *)(a2 + 4LL * j)
          + (unsigned int)v14[k + j];
      v14[k + j] = v10;
      v8 = HIDWORD(v10);
    }
    v7 = j + 4;
    v9 = v8;
    while ( v9 != 0 && v7 < 8 )
    {
      v11 = v9 + (unsigned int)v14[v7];
      v14[v7] = v11;
      v9 = HIDWORD(v11);
      ++v7;
    }
  }
  sub_1400018D0((__int64)v14, 0, 0x7Fu, v16);
  sub_1400018D0((__int64)v14, 127, 0x7Fu, v15);
  sub_1400018D0((__int64)v14, 254, 2u, v12);
  sub_140001740(&v13, (__int64)v16, (__int64)v15);
  if ( !sub_140001640(v12) )
  {
    sub_140001740(v17, (__int64)&v13, (__int64)v12);
    sub_140001740(&v13, (__int64)v17, (__int64)v12);
  }
  *a1 = v13;
  return &v13;
}

// ---- 0x140001BB0 sub_140001BB0 (size=79) ----
__int64 __fastcall sub_140001BB0(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x140001C00 sub_140001C00 (size=79) ----
__int64 __fastcall sub_140001C00(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x140001C60 sub_140001C60 (size=182) ----
__int64 __fastcall sub_140001C60(const char *a1, unsigned __int64 *a2)
{
  int v3; // [rsp+20h] [rbp-28h]
  size_t i; // [rsp+28h] [rbp-20h]
  size_t v5; // [rsp+30h] [rbp-18h]
  unsigned __int64 v6; // [rsp+38h] [rbp-10h]

  v5 = strlen(a1);
  v6 = 0;
  if ( v5 == 0 || v5 > 0x10 )
    return 0;
  for ( i = 0; i < v5; ++i )
  {
    v3 = sub_140001C00((unsigned __int8)a1[i]);
    if ( v3 < 0 )
      return 0;
    v6 = v3 | (16 * v6);
  }
  *a2 = v6;
  return 1;
}

// ---- 0x140001D20 sub_140001D20 (size=274) ----
char *__fastcall sub_140001D20(_QWORD *a1)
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

// ---- 0x140001E40 sub_140001E40 (size=83) ----
unsigned __int64 __fastcall sub_140001E40(__int64 a1)
{
  int i; // [rsp+0h] [rbp-18h]
  unsigned __int64 v3; // [rsp+8h] [rbp-10h]

  v3 = 0;
  for ( i = 7; i >= 0; --i )
    v3 = *(unsigned __int8 *)(a1 + i) | (v3 << 8);
  return v3;
}

// ---- 0x140001EA0 sub_140001EA0 (size=81) ----
__int64 __fastcall sub_140001EA0(__int64 a1, unsigned __int64 a2)
{
  __int64 result; // rax
  int i; // [rsp+0h] [rbp-18h]

  for ( i = 0; i < 8; ++i )
  {
    *(_BYTE *)(a1 + i) = a2;
    a2 >>= 8;
    result = (unsigned int)(i + 1);
  }
  return result;
}

// ---- 0x140001F00 sub_140001F00 (size=655) ----
__int64 __fastcall sub_140001F00(int a1, const char *a2)
{
  FILE *v3; // rax
  unsigned __int64 i; // [rsp+20h] [rbp-68h]
  unsigned __int64 v5; // [rsp+28h] [rbp-60h]
  char v6; // [rsp+30h] [rbp-58h]
  unsigned __int64 ElementCount; // [rsp+38h] [rbp-50h]
  char *Block; // [rsp+40h] [rbp-48h]
  unsigned __int64 v9; // [rsp+48h] [rbp-40h] BYREF
  unsigned __int64 v10; // [rsp+50h] [rbp-38h]
  void *Buffer; // [rsp+58h] [rbp-30h]
  __int64 v12; // [rsp+60h] [rbp-28h] BYREF
  size_t Size; // [rsp+68h] [rbp-20h]
  __int64 v14; // [rsp+70h] [rbp-18h]
  _BYTE v15[16]; // [rsp+78h] [rbp-10h] BYREF

  v12 = 0;
  v9 = 0;
  v5 = 0;
  if ( (unsigned int)sub_140001C60(a2, (unsigned __int64 *)&v12) != 0 )
  {
    Block = sub_140001D20(&v9);
    if ( Block != nullptr )
    {
      if ( a1 != 0 && v9 % 8 != 0 )
      {
        free(Block);
        puts(aErrLen);
        return 3;
      }
      else
      {
        ElementCount = 8 * ((v9 + 7) / 8);
        if ( ElementCount != 0 )
          Size = 8 * ((v9 + 7) / 8);
        else
          Size = 1;
        Buffer = malloc(Size);
        if ( Buffer != nullptr )
        {
          while ( v5 < ElementCount )
          {
            for ( i = 0; i < 8; ++i )
            {
              if ( i + v5 >= v9 )
                v6 = 0;
              else
                v6 = Block[i + v5];
              v15[i] = v6;
            }
            v10 = sub_140001E40((__int64)v15);
            if ( a1 != 0 )
              v14 = sub_1400010B0(v12, v10);
            else
              v14 = sub_140001000(v12, v10);
            v10 = v14;
            sub_140001EA0((__int64)Buffer + v5, v14);
            v5 += 8LL;
          }
          if ( ElementCount != 0 )
          {
            v3 = __acrt_iob_func(1u);
            fwrite(Buffer, 1u, ElementCount, v3);
          }
          free(Block);
          free(Buffer);
          return 0;
        }
        else
        {
          free(Block);
          puts(aErrMem_0);
          return 3;
        }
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
    puts(::Buffer);
    return 2;
  }
}

// ---- 0x1400021A0 sub_1400021A0 (size=463) ----
__int64 __fastcall sub_1400021A0(int a1, const char **a2)
{
  FILE *v2; // rax
  int v3; // eax
  FILE *v4; // rax
  int v5; // eax
  _BYTE v7[16]; // [rsp+20h] [rbp-68h] BYREF
  __int128 v8; // [rsp+30h] [rbp-58h] BYREF
  __int128 v9; // [rsp+40h] [rbp-48h] BYREF
  char Buffer[56]; // [rsp+50h] [rbp-38h] BYREF

  v2 = __acrt_iob_func(0);
  v3 = _fileno(v2);
  _setmode(v3, 0x8000);
  v4 = __acrt_iob_func(1u);
  v5 = _fileno(v4);
  _setmode(v5, 0x8000);
  if ( a1 == 3 && strcmp(a2[1], Str2) == 0 )
    return sub_140001F00(0, a2[2]);
  if ( a1 == 3 && strcmp(a2[1], aDec) == 0 )
    return sub_140001F00(1, a2[2]);
  if ( a1 == 4 && strcmp(a2[1], aPow) == 0 )
  {
    if ( sub_140001230(a2[2], (__int64)&v8) && sub_140001230(a2[3], (__int64)v7) )
    {
      sub_140001160(&v8, (__int64)v7, &v9);
      sub_140001360((__int64)&v9, (__int64)Buffer);
      puts(Buffer);
      return 0;
    }
    else
    {
      puts(aErrHex);
      return 2;
    }
  }
  else
  {
    puts(aErrUsage);
    return 2;
  }
}

