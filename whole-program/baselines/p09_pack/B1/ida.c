// ---- 0x1400010A0 sub_1400010A0 (size=136) ----
__int64 __fastcall sub_1400010A0(__int64 a1, unsigned int a2, int a3)
{
  int v3; // ebx
  __int64 result; // rax
  _QWORD *v6; // r10
  int v7; // r11d
  _QWORD *v8; // rdx
  int v9; // ecx

  v3 = a3 - 1;
  result = a1;
  if ( a3 - 1 >= 0 )
  {
    v6 = (_QWORD *)(a1 + 16);
    do
    {
      v7 = *(_DWORD *)(result + 24);
      if ( v7 == 0 )
      {
        *(_BYTE *)(*v6 + *(_QWORD *)result) = 0;
        v7 = *(_DWORD *)(result + 24);
      }
      if ( ((a2 >> v3) & 1) != 0 )
      {
        *(_BYTE *)(*(_QWORD *)result + *v6) |= 0x80u >> v7;
        v8 = v6;
      }
      else
      {
        v8 = (_QWORD *)(result + 16);
      }
      v9 = *(_DWORD *)(result + 24) + 1;
      *(_DWORD *)(result + 24) = v9;
      if ( v9 == 8 )
      {
        ++*v6;
        v8 = v6;
        *(_DWORD *)(result + 24) = 0;
      }
      --v3;
      v6 = v8;
    }
    while ( v3 >= 0 );
  }
  return result;
}

// ---- 0x140001130 sub_140001130 (size=292) ----
__int64 __fastcall sub_140001130(__int64 a1, __int64 a2)
{
  __int64 v2; // r8
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 result; // rax
  __int64 v9; // rcx
  __int128 v10; // [rsp+0h] [rbp-80h]
  __int128 v11; // [rsp+10h] [rbp-70h]
  __int128 v12; // [rsp+20h] [rbp-60h]
  __int128 v13; // [rsp+30h] [rbp-50h]
  _DWORD v14[2]; // [rsp+40h] [rbp-40h]
  int v15; // [rsp+48h] [rbp-38h]
  int v16; // [rsp+4Ch] [rbp-34h]
  int v17; // [rsp+50h] [rbp-30h]
  int v18; // [rsp+54h] [rbp-2Ch]
  int v19; // [rsp+58h] [rbp-28h]
  int v20; // [rsp+5Ch] [rbp-24h]
  int v21; // [rsp+60h] [rbp-20h]
  int v22; // [rsp+64h] [rbp-1Ch]
  int v23; // [rsp+68h] [rbp-18h]
  int v24; // [rsp+6Ch] [rbp-14h]
  int v25; // [rsp+70h] [rbp-10h]
  int v26; // [rsp+74h] [rbp-Ch]
  int v27; // [rsp+78h] [rbp-8h]
  int v28; // [rsp+7Ch] [rbp-4h]

  v10 = 0;
  v14[0] = 0;
  v2 = 0;
  v11 = 0;
  v12 = 0;
  v13 = 0;
  do
  {
    v4 = *(unsigned __int8 *)(v2 + a1);
    if ( (_BYTE)v4 != 0 )
      ++*((_DWORD *)&v10 + v4);
    v5 = *(unsigned __int8 *)(v2 + a1 + 1);
    if ( (_BYTE)v5 != 0 )
      ++*((_DWORD *)&v10 + v5);
    v6 = *(unsigned __int8 *)(v2 + a1 + 2);
    if ( (_BYTE)v6 != 0 )
      ++*((_DWORD *)&v10 + v6);
    v7 = *(unsigned __int8 *)(v2 + a1 + 3);
    if ( (_BYTE)v7 != 0 )
      ++*((_DWORD *)&v10 + v7);
    v2 += 4;
  }
  while ( v2 != 256 );
  result = 0;
  v14[1] = 2 * v10;
  v15 = 2 * (DWORD1(v10) + 2 * v10);
  v16 = 2 * (DWORD2(v10) + v15);
  v17 = 2 * (HIDWORD(v10) + v16);
  v18 = 2 * (v11 + v17);
  v19 = 2 * (DWORD1(v11) + v18);
  v20 = 2 * (DWORD2(v11) + v19);
  v21 = 2 * (HIDWORD(v11) + v20);
  v22 = 2 * (v12 + v21);
  v23 = 2 * (DWORD1(v12) + v22);
  v24 = 2 * (DWORD2(v12) + v23);
  v25 = 2 * (HIDWORD(v12) + v24);
  v26 = 2 * (v13 + v25);
  v27 = 2 * (DWORD1(v13) + v26);
  v28 = 2 * (DWORD2(v13) + v27);
  do
  {
    v9 = *(unsigned __int8 *)(result + a1);
    if ( (_BYTE)v9 != 0 )
    {
      *(_DWORD *)(a2 + 4 * result) = v14[v9];
      ++v14[*(unsigned __int8 *)(result + a1)];
    }
    else
    {
      *(_DWORD *)(a2 + 4 * result) = 0;
    }
    ++result;
  }
  while ( result != 256 );
  return result;
}

// ---- 0x140001280 sub_140001280 (size=870) ----
__int64 __fastcall sub_140001280(__int64 a1, int a2, void *a3)
{
  unsigned int v6; // ebx
  __int64 i; // rdx
  __int64 v8; // rcx
  __int64 j; // rdx
  unsigned int v10; // eax
  unsigned int v11; // ecx
  __int64 result; // rax
  int v13; // r9d
  int v14; // ebx
  int v15; // edi
  __int64 k; // rdx
  __int64 v17; // r8
  __int64 v18; // rcx
  __int64 v19; // r8
  __int64 v20; // rcx
  __int64 v21; // r8
  __int64 v22; // rcx
  __int64 v23; // r8
  __int64 v24; // rcx
  __int64 v25; // rax
  int v26; // r11d
  int m; // r10d
  unsigned __int64 v28; // r8
  __int64 v29; // rcx
  __int64 n; // r9
  __int64 v31; // rdx
  int ii; // r8d
  _QWORD v33[1924]; // [rsp+20h] [rbp-E0h] BYREF

  v6 = 0;
  memset(a3, 0, 0x100u);
  memset(v33, 0, 0x800u);
  for ( i = 0; (int)i < a2; ++v33[v8] )
  {
    v8 = *(unsigned __int8 *)(i + a1);
    i = (unsigned int)(i + 1);
  }
  for ( j = 0; j != 256; j += 4 )
  {
    v10 = v6 + 1;
    if ( v33[j] == 0 )
      v10 = v6;
    v11 = v10 + 1;
    if ( v33[j + 1] == 0 )
      v11 = v10;
    result = v11 + 1;
    if ( v33[j + 2] == 0 )
      result = v11;
    v6 = result + 1;
    if ( v33[j + 3] == 0 )
      v6 = result;
  }
  if ( v6 != 0 )
  {
    if ( v6 == 1 )
    {
      result = 0;
      while ( v33[result] == 0 )
      {
        result = (unsigned int)(result + 1);
        if ( (int)result >= 256 )
          return result;
      }
      *((_BYTE *)a3 + result) = 1;
    }
    else
    {
      v13 = 0;
      v14 = 0;
      v15 = 0;
      for ( k = 0; k != 128; k += 2 )
      {
        v17 = v33[k * 2];
        if ( v17 != 0 )
        {
          result = v13;
          LODWORD(v33[k + 256]) = v13++;
          ++v14;
          v18 = 3 * result;
          v33[v18 + 384] = v17;
          v33[v18 + 385] = -1;
          LODWORD(v33[v18 + 386]) = -1;
        }
        v19 = v33[k * 2 + 1];
        if ( v19 != 0 )
        {
          result = v13;
          HIDWORD(v33[k + 256]) = v13++;
          ++v14;
          v20 = 3 * result;
          v33[v20 + 384] = v19;
          v33[v20 + 385] = -1;
          LODWORD(v33[v20 + 386]) = -1;
        }
        v21 = v33[k * 2 + 2];
        if ( v21 != 0 )
        {
          result = v13;
          LODWORD(v33[k + 257]) = v13++;
          ++v14;
          v22 = 3 * result;
          v33[v22 + 384] = v21;
          v33[v22 + 385] = -1;
          LODWORD(v33[v22 + 386]) = -1;
        }
        v23 = v33[k * 2 + 3];
        if ( v23 != 0 )
        {
          result = v13;
          HIDWORD(v33[k + 257]) = v13++;
          ++v14;
          v24 = 3 * result;
          v33[v24 + 384] = v23;
          v33[v24 + 385] = -1;
          LODWORD(v33[v24 + 386]) = -1;
        }
      }
      for ( ; v14 > 1; ++v13 )
      {
        v25 = 0;
        v26 = -1;
        for ( m = -1; (int)v25 < v13; v25 = (unsigned int)(v25 + 1) )
        {
          if ( LODWORD(v33[3 * v25 + 386]) == -1 )
          {
            if ( v26 < 0 || (v28 = v33[3 * v25 + 384]) < v33[3 * v26 + 384] )
            {
              m = v26;
              v26 = v25;
            }
            else if ( m < 0 || v28 < v33[3 * m + 384] )
            {
              m = v25;
            }
          }
        }
        --v14;
        v29 = 3LL * v13;
        result = v33[3 * v26 + 384] + v33[3 * m + 384];
        v33[v29 + 384] = result;
        LODWORD(v33[v29 + 385]) = v26;
        HIDWORD(v33[v29 + 385]) = m;
        LODWORD(v33[v29 + 386]) = -1;
        LODWORD(v33[3 * v26 + 386]) = v13;
        LODWORD(v33[3 * m + 386]) = v13;
      }
      for ( n = 0; n != 256; ++n )
      {
        if ( v33[n] != 0 )
        {
          v31 = *((int *)&v33[256] + n);
          for ( ii = 0; LODWORD(v33[3 * v31 + 386]) != -1; v31 = SLODWORD(v33[3 * (int)v31 + 386]) )
          {
            result = (int)v31;
            ++ii;
          }
          *((_BYTE *)a3 + n) = ii;
          if ( ii > v15 )
            v15 = ii;
        }
      }
      if ( v15 > 15 )
      {
        for ( result = 0; result != 256; ++result )
        {
          if ( v33[result] != 0 )
            *((_BYTE *)a3 + result) = 8;
        }
      }
    }
  }
  return result;
}

// ---- 0x1400015F0 sub_1400015F0 (size=508) ----
unsigned __int64 __fastcall sub_1400015F0(__int64 a1, unsigned __int64 a2, __int64 a3, unsigned __int64 a4)
{
  int v4; // r12d
  __int64 v5; // r11
  unsigned __int64 v6; // r8
  unsigned __int64 v7; // rdx
  unsigned __int64 v8; // rdi
  unsigned __int64 v9; // rbx
  int v10; // ebp
  __int64 v11; // r10
  unsigned __int64 v12; // r13
  unsigned __int64 v13; // r8
  unsigned __int64 v14; // r10
  unsigned __int64 v15; // rcx
  unsigned __int64 v16; // r11
  unsigned __int64 v17; // rax
  unsigned __int64 v18; // r14
  unsigned __int64 v19; // r15
  unsigned __int64 v20; // rsi
  __int16 v21; // cx
  int v23; // [rsp+0h] [rbp-58h]
  unsigned __int64 v24; // [rsp+8h] [rbp-50h]
  unsigned __int64 v28; // [rsp+78h] [rbp+20h]

  v28 = a4;
  v4 = 0;
  v5 = a3;
  v6 = a2;
  v23 = 0;
  v7 = 0;
  v8 = 0;
  v9 = 0;
  v24 = 0;
  v10 = 0;
  v11 = a1;
  if ( v6 == 0 )
    return v9;
  do
  {
    v12 = 4096;
    if ( v8 < 0x1000 )
      v12 = v8;
    v13 = v6 - v8;
    if ( v13 <= 0x12 )
    {
      if ( v13 < 3 )
        goto LABEL_27;
    }
    else
    {
      v13 = 18;
    }
    v14 = 0;
    v15 = 0;
    v16 = 1;
    if ( v12 != 0 )
    {
      do
      {
        v17 = 0;
        v18 = v14;
        v19 = v15;
        v20 = v14;
        do
        {
          if ( *(_BYTE *)(a1 + v8 - v16 + v17) != *(_BYTE *)(a1 + v8 + v17) )
            break;
          ++v17;
        }
        while ( v17 < v13 );
        if ( v17 > v14 )
        {
          v14 = v17;
          LOWORD(v15) = v16;
          if ( v17 == v13 )
            break;
        }
        v15 = v16;
        v14 = v17;
        if ( v17 <= v18 )
          v15 = v19;
        ++v16;
        if ( v17 <= v20 )
          v14 = v20;
      }
      while ( v16 <= v12 );
      v4 = v23;
      a4 = v28;
      if ( v14 >= 3 )
      {
        if ( v23 != 0 )
        {
          v7 = v24;
        }
        else
        {
          if ( v9 >= v28 )
            return 0;
          v7 = v9;
          v24 = v9++;
          v10 = 0;
        }
        if ( v9 + 2 > v28 )
          return 0;
        v5 = a3;
        v21 = v15 - 1;
        *(_BYTE *)(v9 + a3) = v21;
        *(_BYTE *)(++v9 + a3) = (16 * (v14 - 3)) | HIBYTE(v21) & 0xF;
        goto LABEL_32;
      }
      v7 = v24;
    }
    v11 = a1;
    v5 = a3;
LABEL_27:
    if ( v4 == 0 )
    {
      if ( v9 >= a4 )
        return 0;
      v7 = v9;
      v24 = v9++;
      v10 = 0;
    }
    if ( v9 >= a4 )
      return 0;
    v10 |= 0x80u >> v4;
    *(_BYTE *)(v9 + v5) = *(_BYTE *)(v11 + v8);
    v14 = 1;
LABEL_32:
    ++v4;
    ++v9;
    v8 += v14;
    v23 = v4;
    if ( v4 == 8 )
    {
      v4 = 0;
      *(_BYTE *)(v7 + v5) = v10;
      v23 = 0;
    }
    v6 = a2;
    v11 = a1;
  }
  while ( v8 < a2 );
  if ( v4 != 0 )
    *(_BYTE *)(v7 + v5) = v10;
  return v9;
}

// ---- 0x1400017F0 sub_1400017F0 (size=568) ----
__int64 __fastcall sub_1400017F0(__int64 a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  unsigned __int64 v9; // rdi
  unsigned __int8 *v10; // rax
  unsigned __int8 *v11; // rbp
  unsigned __int64 v12; // rdi
  size_t v13; // rcx
  _BYTE *v14; // rax
  _BYTE *v15; // rsi
  __int128 *v16; // rcx
  __int64 v17; // rdx
  char *v18; // rax
  __int128 v19; // xmm0
  __int128 v20; // xmm1
  __int128 v21; // xmm0
  __int128 v22; // xmm1
  __int128 v23; // xmm0
  __int128 v24; // xmm1
  __int128 v25; // xmm0
  __int128 v26; // xmm1
  __int64 v27; // rbx
  __int64 v28; // r8
  int v29; // eax
  unsigned __int64 i; // r11
  int v31; // r9d
  unsigned int j; // r10d
  __int64 v33; // rcx
  int v34; // edx
  int v35; // ecx
  _BYTE v36[256]; // [rsp+20h] [rbp-518h] BYREF
  _DWORD v37[262]; // [rsp+120h] [rbp-418h] BYREF

  if ( a2 > 0x1000000 )
    return 3;
  v9 = (a2 + 7) >> 3;
  v10 = (unsigned __int8 *)malloc(v9 + a2 + 8);
  v11 = v10;
  if ( v10 == nullptr )
    return 5;
  v12 = sub_1400015F0(a1, a2, (__int64)v10, v9 + a2 + 8);
  sub_140001280((__int64)v11, v12, v36);
  v13 = 268;
  if ( v12 != 0 )
    v13 = 2 * v12 + 270;
  v14 = malloc(v13);
  v15 = v14;
  if ( v14 == nullptr )
  {
    free(v11);
    return 5;
  }
  v14[4] = a2;
  v16 = (__int128 *)v36;
  *(_DWORD *)v14 = 826819140;
  v17 = 2;
  v14[8] = v12;
  v14[5] = BYTE1(a2);
  v14[6] = BYTE2(a2);
  v14[9] = BYTE1(v12);
  v14[10] = BYTE2(v12);
  v14[11] = BYTE3(v12);
  v18 = v14 + 12;
  v15[7] = BYTE3(a2);
  do
  {
    v18 += 128;
    v19 = *v16;
    v20 = v16[1];
    v16 += 8;
    *((_OWORD *)v18 - 8) = v19;
    v21 = *(v16 - 6);
    *((_OWORD *)v18 - 7) = v20;
    v22 = *(v16 - 5);
    *((_OWORD *)v18 - 6) = v21;
    v23 = *(v16 - 4);
    *((_OWORD *)v18 - 5) = v22;
    v24 = *(v16 - 3);
    *((_OWORD *)v18 - 4) = v23;
    v25 = *(v16 - 2);
    *((_OWORD *)v18 - 3) = v24;
    v26 = *(v16 - 1);
    *((_OWORD *)v18 - 2) = v25;
    *((_OWORD *)v18 - 1) = v26;
    --v17;
  }
  while ( v17 != 0 );
  v27 = 0;
  if ( v12 != 0 )
  {
    sub_140001130((__int64)v36, (__int64)v37);
    v28 = 0;
    v29 = 0;
    for ( i = 0; i < v12; ++i )
    {
      v31 = (unsigned __int8)v36[v11[i]] - 1;
      for ( j = v37[v11[i]]; v31 >= 0; --v31 )
      {
        if ( v29 == 0 )
          v15[v28 + 268] = 0;
        if ( ((j >> v31) & 1) != 0 )
          v15[v28 + 268] |= 0x80u >> v29;
        v33 = v28 + 1;
        v34 = v29 + 1;
        if ( v29 != 7 )
          v33 = v28;
        v28 = v33;
        v35 = v29;
        v29 = 0;
        if ( v35 != 7 )
          v29 = v34;
      }
    }
    LOBYTE(v27) = v29 != 0;
    v27 += v28;
  }
  free(v11);
  *a3 = v15;
  *a4 = v27 + 268;
  return 0;
}

// ---- 0x140001A30 sub_140001A30 (size=2571) ----
__int64 __fastcall sub_140001A30(__int64 a1, unsigned __int64 a2, _QWORD *a3, _QWORD *a4)
{
  __int64 v6; // r15
  size_t v7; // r10
  unsigned int v8; // esi
  int v9; // r8d
  int v10; // r9d
  __int64 v11; // rdx
  __int64 v12; // rcx
  unsigned __int8 *v13; // rdi
  int v14; // r8d
  __m128i v15; // xmm2
  __m128i v16; // xmm2
  int v17; // edi
  int v18; // r9d
  int v19; // r10d
  char v20; // cl
  int v21; // eax
  int v22; // r10d
  int v23; // r11d
  int v24; // r8d
  __int64 v25; // rdx
  __int64 v26; // rax
  unsigned __int64 v27; // r12
  __int64 v28; // rdx
  unsigned __int64 v29; // rcx
  int v30; // r14d
  __int64 v31; // r13
  int v32; // r9d
  int v33; // r10d
  unsigned int v34; // edx
  int v35; // eax
  unsigned __int64 v36; // r11
  int v37; // r8d
  int v38; // r8d
  int v39; // ecx
  int v40; // eax
  void *v42; // rcx
  _BYTE *v43; // rbx
  __int64 v44; // r9
  __int64 v45; // rax
  int v46; // r13d
  __int64 v47; // rcx
  char v48; // r12
  int v49; // r14d
  int v50; // r8d
  __int64 v51; // rcx
  unsigned int v52; // r11d
  unsigned int v53; // r10d
  unsigned int v54; // r8d
  bool v55; // zf
  int v56; // r8d
  __int64 v57; // rcx
  unsigned int v58; // r11d
  unsigned int v59; // r10d
  unsigned int v60; // r8d
  int v61; // r8d
  __int64 v62; // rcx
  unsigned int v63; // r11d
  unsigned int v64; // r10d
  unsigned int v65; // r8d
  int v66; // r8d
  __int64 v67; // rcx
  unsigned int v68; // r11d
  unsigned int v69; // r10d
  unsigned int v70; // r8d
  int v71; // r8d
  __int64 v72; // rcx
  unsigned int v73; // r11d
  unsigned int v74; // r10d
  unsigned int v75; // r8d
  int v76; // r8d
  __int64 v77; // rcx
  unsigned int v78; // r11d
  unsigned int v79; // r10d
  unsigned int v80; // r8d
  int v81; // r8d
  __int64 v82; // rcx
  unsigned int v83; // r11d
  unsigned int v84; // r10d
  unsigned int v85; // r8d
  int v86; // r8d
  __int64 v87; // rcx
  unsigned int v88; // r11d
  unsigned int v89; // r10d
  unsigned int v90; // r8d
  _BYTE v91[4]; // [rsp+24h] [rbp-E4h]
  _DWORD v92[16]; // [rsp+28h] [rbp-E0h] BYREF
  _QWORD v93[8]; // [rsp+68h] [rbp-A0h] BYREF
  _QWORD v94[38]; // [rsp+A8h] [rbp-60h] BYREF

  *a3 = 0;
  *a4 = 0;
  if ( a2 >= 4 )
  {
    if ( *(_BYTE *)a1 != 68 || *(_BYTE *)(a1 + 1) != 66 || *(_BYTE *)(a1 + 2) != 72 || *(_BYTE *)(a1 + 3) != 49 )
      return 1;
    if ( a2 >= 0x10C )
    {
      v6 = *(unsigned __int8 *)(a1 + 4)
         | ((*(unsigned __int8 *)(a1 + 5) | ((*(unsigned __int8 *)(a1 + 6) | (*(unsigned __int8 *)(a1 + 7) << 8)) << 8)) << 8);
      if ( (unsigned int)v6 <= 0x1000000 )
      {
        v7 = (unsigned int)v6;
        v8 = *(unsigned __int8 *)(a1 + 8)
           | ((*(unsigned __int8 *)(a1 + 9) | (*(unsigned __int16 *)(a1 + 10) << 8)) << 8);
        if ( v8 <= ((unsigned __int64)(v6 + 7) >> 3) + 2 * v6 )
        {
          v9 = 0;
          v10 = 0;
          memset(v92, 0, sizeof(v92));
          v11 = 0;
          memset(v93, 0, sizeof(v93));
          memset(v94, 0, 64);
          do
          {
            v12 = *(unsigned __int8 *)(v11 + a1 + 12);
            if ( (unsigned int)v12 > 0xF )
              return 4;
            if ( *(_BYTE *)(v11 + a1 + 12) != 0 )
            {
              ++v92[v12];
              v10 = v12;
              ++v9;
            }
            v11 = (unsigned int)(v11 + 1);
          }
          while ( (int)v11 < 256 );
          if ( v9 == 0 )
          {
            if ( v8 == 0 )
            {
              v13 = nullptr;
              if ( a2 == 268 )
                goto LABEL_59;
              return 3;
            }
            return 4;
          }
          if ( v8 == 0 )
            return 4;
          if ( v9 == 1 )
          {
            if ( v10 != 1 )
              return 4;
          }
          else
          {
            if ( _isa_available < 5 )
            {
              v17 = 0;
              v14 = 1;
            }
            else
            {
              v14 = 13;
              v15 = _mm_add_epi32(
                      _mm_add_epi32(
                        _mm_sllv_epi32(*(__m128i *)&v92[5], (__m128i)xmmword_140004260),
                        _mm_sllv_epi32(*(__m128i *)&v92[9], (__m128i)xmmword_140004250)),
                      _mm_sllv_epi32(*(__m128i *)&v92[1], (__m128i)xmmword_140004270));
              v16 = _mm_add_epi32(v15, _mm_srli_si128(v15, 8));
              v17 = _mm_cvtsi128_si32(_mm_add_epi32(v16, _mm_srli_si128(v16, 4)));
            }
            v18 = 0;
            v19 = 0;
            do
            {
              v18 += v92[v14] << (15 - v14);
              v20 = 14 - v14;
              v21 = v92[v14 + 1];
              v14 += 2;
              v19 += v21 << v20;
            }
            while ( v14 <= 14 );
            if ( v14 <= 15 )
              v17 += v92[v14] << (15 - v14);
            if ( v17 + v19 + v18 > 0x8000 )
              return 4;
          }
          v22 = 0;
          v23 = 1;
          v24 = 0;
          do
          {
            v22 = 2 * (*(_DWORD *)&v91[4 * v23] + v22);
            *((_DWORD *)v94 + (unsigned int)v23) = v24;
            *((_DWORD *)v93 + (unsigned int)v23) = v22;
            v25 = 0;
            do
            {
              if ( *(unsigned __int8 *)(v25 + a1 + 12) == v23 )
              {
                v26 = v24++;
                *((_BYTE *)&v94[8] + v26) = v25;
              }
              v25 = (unsigned int)(v25 + 1);
            }
            while ( (int)v25 < 256 );
            ++v23;
          }
          while ( v23 <= 15 );
          v27 = a2 - 268;
          v13 = (unsigned __int8 *)malloc(v8);
          if ( v13 == nullptr )
            return 5;
          v28 = a1 + 268;
          v29 = 0;
          v30 = 0;
          v31 = 0;
          while ( 2 )
          {
            v32 = 0;
            v33 = 1;
            while ( 1 )
            {
              if ( v29 >= v27 )
              {
                free(v13);
                return 2;
              }
              v34 = *(unsigned __int8 *)(v29 + v28);
              v35 = v30 + 1;
              v36 = v29 + 1;
              v37 = v30;
              if ( v30 != 7 )
                v36 = v29;
              v30 = 0;
              if ( v37 != 7 )
                v30 = v35;
              v32 = (2 * v32) | (v34 >> (7 - v37)) & 1;
              v38 = v92[v33];
              if ( v38 > 0 )
              {
                v39 = *((_DWORD *)v93 + v33);
                if ( v32 >= v39 && v32 - v39 < v38 )
                  break;
              }
              if ( ++v33 > 15 )
              {
                free(v13);
                return 4;
              }
              v28 = a1 + 268;
              v29 = v36;
            }
            v40 = *((_DWORD *)v94 + v33) - v39;
            v29 = v36;
            v13[v31] = *((_BYTE *)&v94[8] + v32 + v40);
            v31 = (unsigned int)(v31 + 1);
            if ( (unsigned int)v31 < v8 )
            {
              v28 = a1 + 268;
              continue;
            }
            break;
          }
          if ( v36 + (v30 != 0) != v27 )
          {
            v42 = v13;
            goto LABEL_56;
          }
          v7 = (unsigned int)v6;
LABEL_59:
          v43 = nullptr;
          if ( (_DWORD)v6 != 0 )
          {
            v43 = malloc(v7);
            if ( v43 == nullptr )
            {
              free(v13);
              return 5;
            }
          }
          LODWORD(v44) = 0;
          v45 = 0;
          v46 = 0;
          if ( v8 != 0 )
          {
            while ( 2 )
            {
              if ( v46 != 0 )
                goto LABEL_146;
              v47 = (unsigned int)v44;
              v44 = (unsigned int)(v44 + 1);
              if ( (unsigned int)v44 >= v8 )
                goto LABEL_139;
              v48 = v13[v47];
              v49 = 0;
              if ( v48 >= 0 )
              {
                if ( (int)v44 + 2 > v8 )
                  goto LABEL_138;
                v50 = v13[v44];
                v51 = (unsigned int)(v44 + 1);
                LODWORD(v44) = v44 + 2;
                v52 = (v50 | ((v13[v51] & 0xF) << 8)) + 1;
                if ( v52 > (unsigned int)v45 )
                  goto LABEL_138;
                v53 = (v13[v51] >> 4) + 3;
                if ( v53 + (unsigned int)v45 > (unsigned int)v6 )
                  goto LABEL_138;
                v54 = 0;
                if ( v13[v51] >> 4 != -3 )
                {
                  do
                  {
                    ++v54;
                    v43[v45] = v43[(unsigned int)v45 - v52];
                    v45 = (unsigned int)(v45 + 1);
                  }
                  while ( v54 < v53 );
                }
LABEL_74:
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 1;
                if ( (v48 & 0x40) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v56 = v13[(unsigned int)v44];
                  v57 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v58 = (v56 | ((v13[v57] & 0xF) << 8)) + 1;
                  if ( v58 > (unsigned int)v45 )
                    goto LABEL_138;
                  v59 = (v13[v57] >> 4) + 3;
                  if ( v59 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v60 = 0;
                  if ( v13[v57] >> 4 != -3 )
                  {
                    do
                    {
                      ++v60;
                      v43[v45] = v43[(unsigned int)v45 - v58];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v60 < v59 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 2;
                if ( (v48 & 0x20) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v61 = v13[(unsigned int)v44];
                  v62 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v63 = (v61 | ((v13[v62] & 0xF) << 8)) + 1;
                  if ( v63 > (unsigned int)v45 )
                    goto LABEL_138;
                  v64 = (v13[v62] >> 4) + 3;
                  if ( v64 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v65 = 0;
                  if ( v13[v62] >> 4 != -3 )
                  {
                    do
                    {
                      ++v65;
                      v43[v45] = v43[(unsigned int)v45 - v63];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v65 < v64 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 3;
                if ( (v48 & 0x10) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v66 = v13[(unsigned int)v44];
                  v67 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v68 = (v66 | ((v13[v67] & 0xF) << 8)) + 1;
                  if ( v68 > (unsigned int)v45 )
                    goto LABEL_138;
                  v69 = (v13[v67] >> 4) + 3;
                  if ( v69 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v70 = 0;
                  if ( v13[v67] >> 4 != -3 )
                  {
                    do
                    {
                      ++v70;
                      v43[v45] = v43[(unsigned int)v45 - v68];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v70 < v69 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 4;
                if ( (v48 & 8) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v71 = v13[(unsigned int)v44];
                  v72 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v73 = (v71 | ((v13[v72] & 0xF) << 8)) + 1;
                  if ( v73 > (unsigned int)v45 )
                    goto LABEL_138;
                  v74 = (v13[v72] >> 4) + 3;
                  if ( v74 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v75 = 0;
                  if ( v13[v72] >> 4 != -3 )
                  {
                    do
                    {
                      ++v75;
                      v43[v45] = v43[(unsigned int)v45 - v73];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v75 < v74 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 5;
                if ( (v48 & 4) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v76 = v13[(unsigned int)v44];
                  v77 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v78 = (v76 | ((v13[v77] & 0xF) << 8)) + 1;
                  if ( v78 > (unsigned int)v45 )
                    goto LABEL_138;
                  v79 = (v13[v77] >> 4) + 3;
                  if ( v79 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v80 = 0;
                  if ( v13[v77] >> 4 != -3 )
                  {
                    do
                    {
                      ++v80;
                      v43[v45] = v43[(unsigned int)v45 - v78];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v80 < v79 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 6;
                if ( (v48 & 2) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v81 = v13[(unsigned int)v44];
                  v82 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v83 = (v81 | ((v13[v82] & 0xF) << 8)) + 1;
                  if ( v83 > (unsigned int)v45 )
                    goto LABEL_138;
                  v84 = (v13[v82] >> 4) + 3;
                  if ( v84 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v85 = 0;
                  if ( v13[v82] >> 4 != -3 )
                  {
                    do
                    {
                      ++v85;
                      v43[v45] = v43[(unsigned int)v45 - v83];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v85 < v84 );
                  }
                }
                v55 = (_DWORD)v44 == v8;
                if ( (unsigned int)v44 >= v8 )
                  goto LABEL_143;
                v49 = 7;
                if ( (v48 & 1) != 0 )
                {
                  if ( (unsigned int)v45 >= (unsigned int)v6 )
                    goto LABEL_138;
                  v43[v45] = v13[(unsigned int)v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                }
                else
                {
                  if ( (int)v44 + 2 > v8 )
                    goto LABEL_138;
                  v86 = v13[(unsigned int)v44];
                  v87 = (unsigned int)(v44 + 1);
                  LODWORD(v44) = v44 + 2;
                  v88 = (v86 | ((v13[v87] & 0xF) << 8)) + 1;
                  if ( v88 > (unsigned int)v45 )
                    goto LABEL_138;
                  v89 = (v13[v87] >> 4) + 3;
                  if ( v89 + (unsigned int)v45 > (unsigned int)v6 )
                    goto LABEL_138;
                  v90 = 0;
                  if ( v13[v87] >> 4 != -3 )
                  {
                    do
                    {
                      ++v90;
                      v43[v45] = v43[(unsigned int)v45 - v88];
                      v45 = (unsigned int)(v45 + 1);
                    }
                    while ( v90 < v89 );
                  }
                }
              }
              else
              {
                if ( (unsigned int)v45 < (unsigned int)v6 )
                {
                  v43[v45] = v13[v44];
                  v45 = (unsigned int)(v45 + 1);
                  LODWORD(v44) = v44 + 1;
                  goto LABEL_74;
                }
LABEL_138:
                v46 = 1;
                if ( v49 == 0 )
LABEL_139:
                  v46 = 1;
              }
              if ( (unsigned int)v44 >= v8 )
              {
                if ( v46 != 0 )
                  goto LABEL_146;
                break;
              }
              continue;
            }
          }
          v55 = (_DWORD)v44 == v8;
LABEL_143:
          if ( v55 && (_DWORD)v45 == (_DWORD)v6 )
          {
            free(v13);
            *a3 = v43;
            *a4 = (unsigned int)v6;
            return 0;
          }
LABEL_146:
          free(v13);
          v42 = v43;
LABEL_56:
          free(v42);
        }
      }
      return 3;
    }
  }
  return 2;
}

// ---- 0x140002440 sub_140002440 (size=25) ----
__int64 __fastcall sub_140002440(unsigned int *a1, unsigned int a2)
{
  *a1 = a2;
  return HIWORD(a2);
}

// ---- 0x140002460 main (size=657) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rax
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  size_t v9; // rdi
  char v10; // bp
  char *v11; // rsi
  unsigned __int64 v12; // rbx
  char *v13; // rax
  FILE *v14; // rax
  size_t v15; // rax
  const char *v16; // rcx
  int v18; // eax
  int v19; // ebx
  int v20; // ebx
  int v21; // ebx
  int v22; // ebx
  FILE *v23; // rax
  size_t ElementCount; // [rsp+50h] [rbp+18h] BYREF
  void *Buffer; // [rsp+58h] [rbp+20h] BYREF

  ElementCount = 0;
  Buffer = nullptr;
  if ( argc == 2 && (*(_WORD *)(v4 = argv[1]) == 99 || *v4 == 100 && v4[1] == 0) )
  {
    v5 = __acrt_iob_func(0);
    v6 = _fileno(v5);
    _setmode(v6, 0x8000);
    v7 = __acrt_iob_func(1u);
    v8 = _fileno(v7);
    _setmode(v8, 0x8000);
    v9 = 4096;
    v10 = *argv[1];
    v11 = (char *)malloc(0x1000u);
    if ( v11 != nullptr )
    {
      v12 = 0;
      do
      {
        if ( v12 == v9 )
        {
          v9 *= 2LL;
          v13 = (char *)realloc(v11, v9);
          if ( v13 == nullptr )
          {
            free(v11);
            goto LABEL_16;
          }
          v11 = v13;
        }
        v14 = __acrt_iob_func(0);
        v15 = fread(&v11[v12], 1u, v9 - v12, v14);
        v12 += v15;
      }
      while ( v15 != 0 );
      if ( v10 == 99 )
      {
        if ( v12 > 0x1000000 )
        {
          free(v11);
          v16 = "ERR len";
          goto LABEL_14;
        }
        v18 = sub_1400017F0((__int64)v11, v12, &Buffer, &ElementCount);
      }
      else
      {
        v18 = sub_140001A30((__int64)v11, v12, &Buffer, &ElementCount);
      }
      v19 = v18;
      free(v11);
      if ( v19 != 0 )
      {
        v20 = v19 - 1;
        if ( v20 != 0 )
        {
          v21 = v20 - 1;
          if ( v21 != 0 )
          {
            v22 = v21 - 1;
            if ( v22 != 0 )
            {
              if ( v22 == 2 )
              {
                puts("ERR mem");
                return 3;
              }
              else
              {
                puts("ERR code");
                return 4;
              }
            }
            else
            {
              puts("ERR len");
              return 3;
            }
          }
          else
          {
            puts("ERR trunc");
            return 2;
          }
        }
        else
        {
          puts("ERR magic");
          return 2;
        }
      }
      else
      {
        if ( ElementCount != 0 )
        {
          v23 = __acrt_iob_func(1u);
          fwrite(Buffer, 1u, ElementCount, v23);
        }
        free(Buffer);
        return 0;
      }
    }
    else
    {
LABEL_16:
      v16 = "ERR mem";
LABEL_14:
      puts(v16);
      return 3;
    }
  }
  else
  {
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140002700 sub_140002700 (size=173) ----
char *__fastcall sub_140002700(_QWORD *a1)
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

