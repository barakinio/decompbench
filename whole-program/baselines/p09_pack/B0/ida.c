// ---- 0x140001000 sub_140001000 (size=748) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  _BYTE *v5; // [rsp+28h] [rbp-580h]
  unsigned __int64 v6; // [rsp+30h] [rbp-578h]
  unsigned __int8 *Block; // [rsp+38h] [rbp-570h]
  unsigned __int64 i; // [rsp+48h] [rbp-560h]
  unsigned __int64 Size; // [rsp+50h] [rbp-558h]
  __int64 v10; // [rsp+58h] [rbp-550h]
  __int64 v11; // [rsp+68h] [rbp-540h]
  _QWORD v12[2]; // [rsp+78h] [rbp-530h] BYREF
  __int64 v13; // [rsp+88h] [rbp-520h]
  int v14; // [rsp+90h] [rbp-518h]
  _BYTE Src[256]; // [rsp+A0h] [rbp-508h] BYREF
  _DWORD v16[258]; // [rsp+1A0h] [rbp-408h] BYREF

  if ( a2 > 0x1000000 )
    return 3;
  Size = a2 + (a2 + 7) / 8 + 8;
  Block = (unsigned __int8 *)malloc(Size);
  if ( Block == nullptr )
    return 5;
  v6 = sub_140001CD0(a1, a2, Block, Size);
  sub_140002070(Block, v6, Src);
  if ( v6 != 0 )
    v10 = 2 * v6 + 2;
  else
    v10 = 0;
  v5 = malloc(v10 + 268);
  if ( v5 != nullptr )
  {
    *v5 = 68;
    v5[1] = 66;
    v5[2] = 72;
    v5[3] = 49;
    sub_140001C40(v5 + 4, (unsigned int)a2);
    sub_140001C40(v5 + 8, (unsigned int)v6);
    memcpy(v5 + 12, Src, 0x100u);
    v11 = 0;
    if ( v6 != 0 )
    {
      sub_1400024E0(Src, v16);
      v12[0] = v5 + 268;
      v12[1] = v10;
      v13 = 0;
      v14 = 0;
      for ( i = 0; i < v6; ++i )
        sub_140002750(v12, (unsigned int)v16[Block[i]], (unsigned __int8)Src[Block[i]]);
      v11 = (v14 != 0) + v13;
    }
    free(Block);
    *a3 = v5;
    *a4 = v11 + 268;
    return 0;
  }
  else
  {
    free(Block);
    return 5;
  }
}

// ---- 0x140001300 sub_140001300 (size=2235) ----
__int64 __fastcall sub_140001300(_BYTE *a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  unsigned int v5; // [rsp+20h] [rbp-298h]
  int j; // [rsp+24h] [rbp-294h]
  int k; // [rsp+24h] [rbp-294h]
  unsigned int v8; // [rsp+28h] [rbp-290h]
  int i; // [rsp+2Ch] [rbp-28Ch]
  int m; // [rsp+2Ch] [rbp-28Ch]
  unsigned int Size; // [rsp+30h] [rbp-288h]
  int Size_4; // [rsp+34h] [rbp-284h]
  unsigned int v13; // [rsp+38h] [rbp-280h]
  unsigned __int8 v14; // [rsp+3Ch] [rbp-27Ch]
  int v15; // [rsp+40h] [rbp-278h]
  unsigned __int8 *Block; // [rsp+48h] [rbp-270h]
  unsigned int v17; // [rsp+50h] [rbp-268h]
  int v18; // [rsp+54h] [rbp-264h]
  int ii; // [rsp+58h] [rbp-260h]
  int v20; // [rsp+5Ch] [rbp-25Ch]
  int v21; // [rsp+60h] [rbp-258h]
  unsigned int n; // [rsp+64h] [rbp-254h]
  int v23; // [rsp+68h] [rbp-250h]
  int v24; // [rsp+6Ch] [rbp-24Ch]
  int v25; // [rsp+70h] [rbp-248h]
  unsigned int jj; // [rsp+74h] [rbp-244h]
  _BYTE *v27; // [rsp+78h] [rbp-240h]
  unsigned __int8 v28; // [rsp+80h] [rbp-238h]
  unsigned int v29; // [rsp+84h] [rbp-234h]
  unsigned int v30; // [rsp+88h] [rbp-230h]
  unsigned int v31; // [rsp+8Ch] [rbp-22Ch]
  int v32; // [rsp+94h] [rbp-224h] BYREF
  int v33; // [rsp+98h] [rbp-220h]
  unsigned __int64 v34; // [rsp+A0h] [rbp-218h]
  _BYTE *v35; // [rsp+A8h] [rbp-210h]
  __int64 v36; // [rsp+B0h] [rbp-208h]
  unsigned __int64 v37; // [rsp+B8h] [rbp-200h]
  _BYTE *v38; // [rsp+C0h] [rbp-1F8h]
  __int64 v39; // [rsp+C8h] [rbp-1F0h]
  _QWORD v40[2]; // [rsp+D0h] [rbp-1E8h] BYREF
  __int64 v41; // [rsp+E0h] [rbp-1D8h]
  int v42; // [rsp+E8h] [rbp-1D0h]
  _DWORD v43[16]; // [rsp+F0h] [rbp-1C8h] BYREF
  _DWORD v44[16]; // [rsp+130h] [rbp-188h] BYREF
  _DWORD v45[82]; // [rsp+170h] [rbp-148h] BYREF

  Block = nullptr;
  v27 = nullptr;
  v20 = 0;
  v31 = 0;
  *a3 = 0;
  *a4 = 0;
  if ( a2 < 4 )
    return 2;
  if ( *a1 != 68 || a1[1] != 66 || a1[2] != 72 || a1[3] != 49 )
    return 1;
  if ( a2 < 0x10C )
    return 2;
  v13 = sub_140001BD0(a1 + 4);
  Size = sub_140001BD0(a1 + 8);
  if ( v13 > 0x1000000 )
    return 3;
  v36 = v13;
  v37 = ((unsigned __int64)v13 + 7) / 8 + 2LL * v13;
  if ( Size > v37 )
    return 3;
  v35 = a1 + 12;
  v38 = a1 + 268;
  v34 = a2 - 268;
  memset(v43, 0, sizeof(v43));
  memset(v44, 0, sizeof(v44));
  memset(v45, 0, 0x40u);
  for ( i = 0; i < 256; ++i )
  {
    v17 = (unsigned __int8)v35[i];
    if ( v17 > 0xF )
      return 4;
    if ( v35[i] != 0 )
    {
      ++v43[(unsigned __int8)v35[i]];
      ++v20;
      v31 = v17;
    }
  }
  if ( v20 != 0 )
  {
    v23 = 0;
    if ( Size == 0 )
      return 4;
    if ( v20 == 1 )
    {
      if ( v31 != 1 )
        return 4;
    }
    else
    {
      for ( j = 1; j <= 15; ++j )
        v23 += (1 << (15 - j)) * v43[j];
      if ( v23 > 0x8000 )
        return 4;
    }
    v24 = 0;
    v21 = 0;
    for ( k = 1; k <= 15; ++k )
    {
      v24 = 2 * (v43[k - 1] + v24);
      v44[k] = v24;
      v45[k] = v21;
      for ( m = 0; m < 256; ++m )
      {
        if ( (unsigned __int8)v35[m] == k )
          *((_BYTE *)&v45[16] + v21++) = m;
      }
    }
  }
  else if ( Size != 0 )
  {
    return 4;
  }
  if ( Size != 0 )
  {
    Block = (unsigned __int8 *)malloc(Size);
    if ( Block == nullptr )
      return 5;
    v40[0] = v38;
    v40[1] = v34;
    v41 = 0;
    v42 = 0;
    for ( n = 0; n < Size; ++n )
    {
      v18 = 0;
      v25 = -1;
      for ( Size_4 = 1; Size_4 <= 15; ++Size_4 )
      {
        if ( (unsigned int)sub_1400027B0(v40, &v32) == 0 )
        {
          free(Block);
          return 2;
        }
        v18 = v32 | (2 * v18);
        if ( (int)v43[Size_4] > 0 && v18 >= v44[Size_4] && v18 - v44[Size_4] < v43[Size_4] )
        {
          v25 = *((unsigned __int8 *)&v45[16] + v18 - v44[Size_4] + v45[Size_4]);
          break;
        }
      }
      if ( v25 < 0 )
      {
        free(Block);
        return 4;
      }
      Block[n] = v25;
    }
    v39 = (v42 != 0) + v41;
    if ( v39 != v34 )
    {
      free(Block);
      return 3;
    }
  }
  else if ( a2 != 268 )
  {
    return 3;
  }
  if ( v13 == 0 || (v27 = malloc(v13)) != nullptr )
  {
    v5 = 0;
    v8 = 0;
    v15 = 0;
    while ( v5 < Size && v15 == 0 )
    {
      v14 = Block[v5++];
      for ( ii = 0; ii < 8 && v5 < Size; ++ii )
      {
        if ( ((0x80u >> ii) & v14) != 0 )
        {
          if ( v8 >= v13 )
          {
            v15 = 1;
            break;
          }
          v27[v8++] = Block[v5++];
        }
        else
        {
          if ( v5 + 2 > Size )
          {
            v15 = 1;
            break;
          }
          v33 = Block[v5];
          v28 = Block[v5 + 1];
          v5 += 2;
          v30 = (((v28 & 0xF) << 8) | v33) + 1;
          v29 = (v28 >> 4) + 3;
          if ( v30 > v8 || v29 + v8 > v13 )
          {
            v15 = 1;
            break;
          }
          for ( jj = 0; jj < v29; ++jj )
          {
            v27[v8] = v27[v8 - v30];
            ++v8;
          }
        }
      }
      if ( ii == 0 )
        v15 = 1;
    }
    if ( v15 == 0 && v5 == Size && v8 == v13 )
    {
      free(Block);
      *a3 = v27;
      *a4 = v13;
      return 0;
    }
    else
    {
      free(Block);
      free(v27);
      return 3;
    }
  }
  else
  {
    free(Block);
    return 5;
  }
}

// ---- 0x140001BD0 sub_140001BD0 (size=93) ----
__int64 __fastcall sub_140001BD0(unsigned __int16 *a1)
{
  return (*((unsigned __int8 *)a1 + 3) << 24) | (*((unsigned __int8 *)a1 + 2) << 16) | (unsigned int)*a1;
}

// ---- 0x140001C40 sub_140001C40 (size=123) ----
__int64 __fastcall sub_140001C40(__int64 a1, unsigned int a2)
{
  *(_BYTE *)a1 = a2;
  *(_WORD *)(a1 + 1) = a2 >> 8;
  *(_BYTE *)(a1 + 3) = HIBYTE(a2);
  return HIBYTE(a2);
}

// ---- 0x140001CD0 sub_140001CD0 (size=910) ----
unsigned __int64 __fastcall sub_140001CD0(__int64 a1, unsigned __int64 a2, __int64 a3, unsigned __int64 a4)
{
  unsigned __int64 v5; // [rsp+0h] [rbp-78h]
  unsigned __int64 v6; // [rsp+0h] [rbp-78h]
  int v7; // [rsp+8h] [rbp-70h]
  int v8; // [rsp+Ch] [rbp-6Ch]
  unsigned __int64 v9; // [rsp+10h] [rbp-68h]
  unsigned __int64 j; // [rsp+18h] [rbp-60h]
  unsigned __int64 i; // [rsp+28h] [rbp-50h]
  unsigned __int64 v12; // [rsp+30h] [rbp-48h]
  unsigned __int64 v13; // [rsp+38h] [rbp-40h]
  unsigned __int64 v14; // [rsp+40h] [rbp-38h]
  unsigned __int64 v15; // [rsp+58h] [rbp-20h]
  __int16 v16; // [rsp+60h] [rbp-18h]

  v9 = 0;
  v5 = 0;
  v14 = 0;
  v8 = 0;
  v7 = 0;
  while ( v9 < a2 )
  {
    v13 = 0;
    v16 = 0;
    if ( v9 >= 0x1000 )
      v15 = 4096;
    else
      v15 = v9;
    v12 = a2 - v9;
    if ( a2 - v9 > 0x12 )
      v12 = 18;
    if ( v12 >= 3 )
    {
      for ( i = 1; i <= v15; ++i )
      {
        for ( j = 0; j < v12 && *(unsigned __int8 *)(a1 + j + v9 - i) == *(unsigned __int8 *)(a1 + j + v9); ++j )
          ;
        if ( j > v13 )
        {
          v13 = j;
          v16 = i;
          if ( j == v12 )
            break;
        }
      }
    }
    if ( v13 < 3 )
    {
      if ( v7 == 0 )
      {
        if ( v5 >= a4 )
          return 0;
        v14 = v5++;
        v8 = 0;
      }
      v8 |= 0x80u >> v7;
      if ( v5 >= a4 )
        return 0;
      *(_BYTE *)(v5 + a3) = *(_BYTE *)(v9 + a1);
      ++v5;
      ++v9;
    }
    else
    {
      if ( v7 == 0 )
      {
        if ( v5 >= a4 )
          return 0;
        v14 = v5++;
        v8 = 0;
      }
      if ( v5 + 2 > a4 )
        return 0;
      *(_BYTE *)(v5 + a3) = v16 - 1;
      v6 = v5 + 1;
      *(_BYTE *)(v6 + a3) = (16 * ((v13 - 3) & 0xF)) | ((unsigned __int16)(v16 - 1) >> 8) & 0xF;
      v5 = v6 + 1;
      v9 += v13;
    }
    if ( ++v7 == 8 )
    {
      *(_BYTE *)(v14 + a3) = v8;
      v7 = 0;
    }
  }
  if ( v7 != 0 )
    *(_BYTE *)(v14 + a3) = v8;
  return v5;
}

// ---- 0x140002070 sub_140002070 (size=1121) ----
__int64 __fastcall sub_140002070(__int64 a1, unsigned int a2, void *a3)
{
  __int64 result; // rax
  int j; // [rsp+20h] [rbp-3C38h]
  int k; // [rsp+20h] [rbp-3C38h]
  int m; // [rsp+20h] [rbp-3C38h]
  int n; // [rsp+20h] [rbp-3C38h]
  int jj; // [rsp+20h] [rbp-3C38h]
  int v9; // [rsp+24h] [rbp-3C34h]
  int i; // [rsp+28h] [rbp-3C30h]
  _DWORD v11[3]; // [rsp+28h] [rbp-3C30h]
  int v12; // [rsp+34h] [rbp-3C24h]
  int v13; // [rsp+38h] [rbp-3C20h]
  int v14; // [rsp+3Ch] [rbp-3C1Ch]
  int ii; // [rsp+40h] [rbp-3C18h]
  int v16; // [rsp+44h] [rbp-3C14h]
  _QWORD v17[1921]; // [rsp+50h] [rbp-3C08h] BYREF

  v9 = 0;
  v12 = 0;
  v14 = 0;
  v16 = 0;
  memset(a3, 0, 0x100u);
  memset(v17, 0, 0x800u);
  for ( i = 0; ; ++i )
  {
    result = a2;
    if ( i >= (int)a2 )
      break;
    ++v17[*(unsigned __int8 *)(a1 + i)];
  }
  for ( j = 0; j < 256; ++j )
  {
    if ( v17[j] != 0 )
      ++v14;
    result = (unsigned int)(j + 1);
  }
  if ( v14 != 0 )
  {
    if ( v14 == 1 )
    {
      for ( k = 0; k < 256; ++k )
      {
        if ( v17[k] != 0 )
        {
          *((_BYTE *)a3 + k) = 1;
          return k;
        }
        result = (unsigned int)(k + 1);
      }
    }
    else
    {
      for ( m = 0; m < 256; ++m )
      {
        if ( v17[m] != 0 )
        {
          v17[3 * v9 + 384] = v17[m];
          LODWORD(v17[3 * v9 + 385]) = -1;
          HIDWORD(v17[3 * v9 + 385]) = -1;
          LODWORD(v17[3 * v9 + 386]) = -1;
          *((_DWORD *)&v17[256] + m) = v9++;
          ++v12;
        }
        result = (unsigned int)(m + 1);
      }
      while ( v12 > 1 )
      {
        v11[2] = -1;
        *(_QWORD *)v11 = 0xFFFFFFFF00000000uLL;
        while ( v11[0] < v9 )
        {
          if ( LODWORD(v17[3 * v11[0] + 386]) == -1 )
          {
            if ( v11[1] >= 0 && v17[3 * v11[0] + 384] >= v17[3 * v11[1] + 384] )
            {
              if ( v11[2] < 0 || v17[3 * v11[0] + 384] < v17[3 * v11[2] + 384] )
                v11[2] = v11[0];
            }
            else
            {
              *(_QWORD *)&v11[1] = *(_QWORD *)v11;
            }
          }
          ++v11[0];
        }
        v17[3 * v9 + 384] = v17[3 * v11[2] + 384] + v17[3 * v11[1] + 384];
        LODWORD(v17[3 * v9 + 385]) = v11[1];
        HIDWORD(v17[3 * v9 + 385]) = v11[2];
        LODWORD(v17[3 * v9 + 386]) = -1;
        LODWORD(v17[3 * v11[1] + 386]) = v9;
        LODWORD(v17[3 * v11[2] + 386]) = v9++;
        result = (unsigned int)--v12;
      }
      for ( n = 0; n < 256; ++n )
      {
        if ( v17[n] != 0 )
        {
          v13 = 0;
          for ( ii = *((_DWORD *)&v17[256] + n); LODWORD(v17[3 * ii + 386]) != -1; ii = v17[3 * ii + 386] )
            ++v13;
          *((_BYTE *)a3 + n) = v13;
          if ( v13 > v16 )
            v16 = v13;
        }
        result = (unsigned int)(n + 1);
      }
      if ( v16 > 15 )
      {
        for ( jj = 0; jj < 256; ++jj )
        {
          if ( v17[jj] != 0 )
            *((_BYTE *)a3 + jj) = 8;
          result = (unsigned int)(jj + 1);
        }
      }
    }
  }
  return result;
}

// ---- 0x1400024E0 sub_1400024E0 (size=398) ----
unsigned __int64 __fastcall sub_1400024E0(__int64 a1, __int64 a2)
{
  unsigned __int64 result; // rax
  int i; // [rsp+20h] [rbp-98h]
  int k; // [rsp+20h] [rbp-98h]
  int j; // [rsp+24h] [rbp-94h]
  int v6; // [rsp+28h] [rbp-90h]
  _DWORD v7[16]; // [rsp+30h] [rbp-88h] BYREF
  _DWORD v8[18]; // [rsp+70h] [rbp-48h] BYREF

  v6 = 0;
  memset(v8, 0, 0x40u);
  result = (unsigned __int64)memset(v7, 0, sizeof(v7));
  for ( i = 0; i < 256; ++i )
  {
    if ( *(_BYTE *)(a1 + i) != 0 )
      ++v8[*(unsigned __int8 *)(a1 + i)];
    result = (unsigned int)(i + 1);
  }
  for ( j = 1; j <= 15; ++j )
  {
    v6 = 2 * (v8[j - 1] + v6);
    v7[j] = v6;
    result = (unsigned int)(j + 1);
  }
  for ( k = 0; k < 256; ++k )
  {
    if ( *(_BYTE *)(a1 + k) != 0 )
      *(_DWORD *)(a2 + 4LL * k) = v7[*(unsigned __int8 *)(a1 + k)]++;
    else
      *(_DWORD *)(a2 + 4LL * k) = 0;
    result = (unsigned int)(k + 1);
  }
  return result;
}

// ---- 0x140002680 sub_140002680 (size=197) ----
__int64 __fastcall sub_140002680(__int64 a1, int a2)
{
  __int64 result; // rax

  if ( *(_DWORD *)(a1 + 24) == 0 )
    *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) = 0;
  if ( a2 != 0 )
    *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) |= 0x80u >> *(_DWORD *)(a1 + 24);
  ++*(_DWORD *)(a1 + 24);
  result = a1;
  if ( *(_DWORD *)(a1 + 24) == 8 )
  {
    *(_DWORD *)(a1 + 24) = 0;
    result = *(_QWORD *)(a1 + 16) + 1LL;
    *(_QWORD *)(a1 + 16) = result;
  }
  return result;
}

// ---- 0x140002750 sub_140002750 (size=83) ----
__int64 __fastcall sub_140002750(__int64 a1, unsigned int a2, int a3)
{
  __int64 result; // rax
  int i; // [rsp+20h] [rbp-18h]

  result = (unsigned int)(a3 - 1);
  for ( i = a3 - 1; i >= 0; --i )
  {
    sub_140002680(a1, (a2 >> i) & 1);
    result = (unsigned int)(i - 1);
  }
  return result;
}

// ---- 0x1400027B0 sub_1400027B0 (size=150) ----
__int64 __fastcall sub_1400027B0(__int64 a1, int *a2)
{
  if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8) )
    return 0;
  *a2 = ((int)*(unsigned __int8 *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) >> (7 - *(_BYTE *)(a1 + 24))) & 1;
  if ( ++*(_DWORD *)(a1 + 24) == 8 )
  {
    *(_DWORD *)(a1 + 24) = 0;
    ++*(_QWORD *)(a1 + 16);
  }
  return 1;
}

// ---- 0x140002850 sub_140002850 (size=274) ----
char *__fastcall sub_140002850(_QWORD *a1)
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

// ---- 0x140002970 sub_140002970 (size=707) ----
__int64 __fastcall sub_140002970(int a1, __int64 a2)
{
  FILE *v3; // rax
  int v4; // eax
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  unsigned int v8; // [rsp+20h] [rbp-58h]
  int v9; // [rsp+28h] [rbp-50h]
  char *Buffer; // [rsp+30h] [rbp-48h]
  char *Block; // [rsp+40h] [rbp-38h]
  unsigned __int64 v12; // [rsp+48h] [rbp-30h] BYREF
  size_t ElementCount; // [rsp+50h] [rbp-28h] BYREF
  void *v14; // [rsp+58h] [rbp-20h] BYREF
  BOOL v15; // [rsp+60h] [rbp-18h]

  v12 = 0;
  ElementCount = 0;
  v14 = nullptr;
  if ( a1 != 2 || strcmp(*(const char **)(a2 + 8), Str2) != 0 && strcmp(*(const char **)(a2 + 8), aD) != 0 )
  {
    puts(::Buffer);
    return 2;
  }
  v3 = __acrt_iob_func(0);
  v4 = _fileno(v3);
  _setmode(v4, 0x8000);
  v5 = __acrt_iob_func(1u);
  v6 = _fileno(v5);
  _setmode(v6, 0x8000);
  v15 = **(char **)(a2 + 8) == 99;
  Block = sub_140002850(&v12);
  if ( Block == nullptr )
  {
    puts(aErrMem);
    return 3;
  }
  if ( v15 )
  {
    if ( v12 > 0x1000000 )
    {
      free(Block);
      puts(aErrLen);
      return 3;
    }
    v9 = sub_140001000((__int64)Block, v12, &v14, &ElementCount);
  }
  else
  {
    v9 = sub_140001300(Block, v12, &v14, &ElementCount);
  }
  free(Block);
  if ( v9 != 0 )
  {
    Buffer = aErrCode;
    v8 = 4;
    if ( v9 == 1 )
    {
      v8 = 2;
      puts(aErrMagic);
    }
    else if ( v9 == 2 )
    {
      v8 = 2;
      puts(aErrTrunc);
    }
    else if ( v9 == 3 )
    {
      v8 = 3;
      puts(aErrLen_0);
    }
    else if ( v9 == 4 )
    {
      v8 = 4;
      puts(aErrCode_0);
    }
    else
    {
      if ( v9 == 5 )
      {
        Buffer = aErrMem_0;
        v8 = 3;
      }
      puts(Buffer);
    }
    return v8;
  }
  else
  {
    if ( ElementCount != 0 )
    {
      v7 = __acrt_iob_func(1u);
      fwrite(v14, 1u, ElementCount, v7);
    }
    free(v14);
    return 0;
  }
}

