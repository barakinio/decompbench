// ---- 0x140001000 sub_140001000 (size=1051) ----
__int64 __fastcall sub_140001000(int a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4)
{
  __int64 v4; // r13
  __int64 v6; // rbp
  __int64 result; // rax
  int v10; // r15d
  double v11; // xmm6_8
  double v12; // xmm0_8
  double v13; // xmm0_8
  int v14; // edx
  unsigned __int64 v15; // r9
  unsigned __int64 v16; // rcx
  unsigned __int64 v17; // r8
  __m128i v18; // xmm0
  __m128i v19; // xmm0
  __m128i v20; // xmm0
  __m128i v21; // xmm0
  __int64 v22; // rcx
  int v23; // r9d
  int v24; // r10d
  unsigned int v25; // r11d
  int v26; // ecx
  int v27; // ecx
  int v28; // r8d
  int v29; // r12d
  int v30; // r15d
  int v31; // ecx
  int v32; // r9d
  __int64 v33; // r11
  __int64 v34; // rbx
  __int64 v35; // rbp
  __int64 v36; // rcx
  __int64 v37; // rdx
  __int64 v38; // rdx
  __int64 v39; // rcx
  __int64 v40; // rcx
  __int64 v41; // r10
  __int64 v42; // r14
  __int64 v43; // rdx
  __int64 v44; // rbp
  __int64 v45; // r8
  __int64 v46; // r8
  __int64 v47; // rbx
  __int64 v48; // r8
  __int64 v49; // r8
  __int64 v50; // rdx
  __int64 v51; // rdx
  __int64 v52; // rcx
  __int64 v53; // rcx
  int v54; // [rsp+20h] [rbp-1078h]
  int i; // [rsp+24h] [rbp-1074h]
  _DWORD v56[1024]; // [rsp+30h] [rbp-1068h]

  v4 = a1;
  v6 = 0;
  result = (unsigned int)(a1 / 2);
  v10 = result;
  if ( (int)result > 0 )
  {
    do
    {
      v11 = (double)(int)v6 * -6.283185307179586 / (double)(int)v4;
      v12 = cos(v11);
      v56[v6 + 512] = llround(v12 * 32768.0);
      v13 = sin(v11);
      result = llround(v13 * 32768.0);
      v56[v6] = result;
      v6 = (unsigned int)(v6 + 1);
    }
    while ( (int)v6 < v10 );
  }
  if ( (int)v4 <= 0 )
    goto LABEL_15;
  v14 = 0;
  if ( (unsigned int)v4 < 0x10 )
    goto LABEL_50;
  v15 = a2 - 2 + 2 * v4;
  v16 = a4 - 4 + 4 * v4;
  if ( a4 <= v15 && v16 >= a2 )
    goto LABEL_50;
  v17 = a3 - 4 + 4 * v4;
  if ( a4 <= v17 && v16 >= a3 )
    goto LABEL_50;
  if ( a3 <= v15 && v17 >= a2 )
    goto LABEL_50;
  do
  {
    result = v14;
    v14 += 16;
    v18 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result));
    *(__m128i *)(a3 + 4 * result) = _mm_srai_epi32(_mm_unpacklo_epi16(v18, v18), 0x10u);
    v19 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 8));
    *(__m128i *)(a3 + 4 * result + 16) = _mm_srai_epi32(_mm_unpacklo_epi16(v19, v19), 0x10u);
    v20 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 16));
    *(__m128i *)(a3 + 4 * result + 32) = _mm_srai_epi32(_mm_unpacklo_epi16(v20, v20), 0x10u);
    v21 = _mm_loadl_epi64((const __m128i *)(a2 + 2 * result + 24));
    *(__m128i *)(a4 + 4 * result) = (__m128i)0LL;
    *(__m128i *)(a4 + 4 * result + 16) = (__m128i)0LL;
    *(__m128i *)(a4 + 4 * result + 32) = (__m128i)0LL;
    *(__m128i *)(a3 + 4 * result + 48) = _mm_srai_epi32(_mm_unpacklo_epi16(v21, v21), 0x10u);
    *(__m128i *)(a4 + 4 * result + 48) = (__m128i)0LL;
  }
  while ( v14 < (v4 & 0x7FFFFFF0) );
  if ( v14 >= (int)v4 )
  {
LABEL_15:
    v23 = 0;
    v24 = 0;
    if ( (int)v4 <= 0 )
      goto LABEL_23;
  }
  else
  {
LABEL_50:
    do
    {
      v22 = v14++;
      *(_DWORD *)(a3 + 4 * v22) = *(__int16 *)(a2 + 2 * v22);
      *(_DWORD *)(a4 + 4 * v22) = 0;
    }
    while ( v14 < (int)v4 );
    v23 = 0;
    v24 = 0;
  }
  v25 = (int)v4 >> 1;
  do
  {
    if ( v24 < v23 )
    {
      v26 = *(_DWORD *)(a3 + 4LL * v24);
      *(_DWORD *)(a3 + 4LL * v24) = *(_DWORD *)(a3 + 4LL * v23);
      *(_DWORD *)(a3 + 4LL * v23) = v26;
      v27 = *(_DWORD *)(a4 + 4LL * v24);
      *(_DWORD *)(a4 + 4LL * v24) = *(_DWORD *)(a4 + 4LL * v23);
      *(_DWORD *)(a4 + 4LL * v23) = v27;
    }
    result = v25;
    if ( v25 != 0 )
    {
      do
      {
        if ( ((unsigned int)result & v23) == 0 )
          break;
        v23 ^= result;
        result = (unsigned int)((int)result >> 1);
      }
      while ( (_DWORD)result != 0 );
    }
    v23 ^= result;
    ++v24;
  }
  while ( v24 < (int)v4 );
LABEL_23:
  v28 = 2;
  for ( i = 2; v28 <= (int)v4; i = v28 )
  {
    v29 = v28 >> 1;
    result = (unsigned int)((int)v4 / v28);
    v30 = 0;
    v31 = (int)v4 / v28;
    v54 = (int)v4 / v28;
    do
    {
      v32 = 0;
      if ( v29 > 0 )
      {
        do
        {
          v33 = v32 + v30 + v29;
          v34 = *(int *)(a4 + 4 * v33);
          v35 = *(int *)(a3 + 4 * v33);
          v36 = v32 * v31;
          result = v34 * (int)v56[v36];
          v37 = v35 * (int)v56[v36 + 512] - result + 0x4000;
          if ( v37 < 0 )
          {
            result = 0x7FFF - v37;
            v38 = -((0x7FFF - v37) >> 15);
          }
          else
          {
            v38 = v37 >> 15;
          }
          v39 = v35 * (int)v56[v36] + v34 * (int)v56[v36 + 512] + 0x4000;
          if ( v39 < 0 )
          {
            result = 0x7FFF - v39;
            v40 = -((0x7FFF - v39) >> 15);
          }
          else
          {
            v40 = v39 >> 15;
          }
          v41 = v32 + v30;
          v42 = (int)v38;
          v43 = *(int *)(a3 + 4 * v41);
          v44 = *(int *)(a4 + 4 * v41);
          v45 = v42 + v43;
          if ( v42 + v43 < 0 )
          {
            result = 1 - v45;
            v46 = -((1 - v45) >> 1);
          }
          else
          {
            v46 = v45 >> 1;
          }
          v47 = (int)v40;
          *(_DWORD *)(a3 + 4 * v41) = v46;
          v48 = (int)v40 + v44;
          if ( v48 < 0 )
          {
            result = 1 - v48;
            v49 = -((1 - v48) >> 1);
          }
          else
          {
            v49 = v48 >> 1;
          }
          v50 = v43 - v42;
          *(_DWORD *)(a4 + 4 * v41) = v49;
          if ( v50 < 0 )
          {
            result = 1 - v50;
            v51 = -((1 - v50) >> 1);
          }
          else
          {
            v51 = v50 >> 1;
          }
          v52 = v44 - (int)v40;
          *(_DWORD *)(a3 + 4 * v33) = v51;
          if ( v44 - v47 < 0 )
          {
            result = 1 - v52;
            v53 = -((1 - v52) >> 1);
          }
          else
          {
            v53 = v52 >> 1;
          }
          ++v32;
          *(_DWORD *)(a4 + 4 * v33) = v53;
          v31 = v54;
        }
        while ( v32 < v29 );
        LODWORD(v4) = a1;
        v28 = i;
      }
      v30 += v28;
    }
    while ( v30 < (int)v4 );
    v28 *= 2;
  }
  return result;
}

// ---- 0x140001420 sub_140001420 (size=207) ----
void __fastcall sub_140001420(__int64 a1, int a2, __int64 a3, unsigned __int64 a4, __int64 a5)
{
  unsigned __int64 i; // r10
  __int64 v8; // r9
  __int64 j; // rax
  __int64 v10; // rcx
  __int64 v11; // rcx

  if ( a4 != 0 )
  {
    for ( i = 0; i < a4; ++i )
    {
      v8 = 0;
      for ( j = 0; (int)j < a2; j = (unsigned int)(j + 1) )
      {
        if ( (unsigned int)j <= i )
          v8 += *(__int16 *)(a1 + 2 * j) * (__int64)*(__int16 *)(a3 + 2 * (i - (unsigned int)j));
      }
      v10 = v8 + 0x4000;
      if ( v8 + 0x4000 < 0 )
        v11 = -((0x7FFF - v10) >> 15);
      else
        v11 = v10 >> 15;
      if ( v11 <= 0x7FFF )
      {
        if ( v11 < -32768 )
          LOWORD(v11) = 0x8000;
      }
      else
      {
        LOWORD(v11) = 0x7FFF;
      }
      *(_WORD *)(a5 + 2 * i) = v11;
    }
  }
}

// ---- 0x1400014F0 sub_1400014F0 (size=277) ----
__int16 __fastcall sub_1400014F0(
        __int16 a1,
        __int16 a2,
        __int16 a3,
        __int16 a4,
        __int16 a5,
        __int64 a6,
        unsigned __int64 a7,
        __int64 a8)
{
  __int16 v8; // r10
  __int16 v9; // r11
  __int64 v10; // rax
  __int16 v11; // r9
  __int64 v12; // rbx
  __int16 v13; // r8
  __int64 v14; // rdi
  unsigned __int64 v15; // rdx
  __int64 v16; // r12
  __int64 v17; // r15
  __int16 v18; // bx
  __int64 v19; // rax

  v8 = 0;
  v9 = 0;
  v10 = a4;
  v11 = 0;
  v12 = a3;
  v13 = 0;
  v14 = a2;
  v15 = 0;
  if ( a7 != 0 )
  {
    v16 = v10;
    v17 = v12;
    do
    {
      v18 = *(_WORD *)(a6 + 2 * v15);
      v19 = a5 * (__int64)v11 + v17 * v18 - a1 * (__int64)v9 - v14 * v13 + v16 * v8 + 0x4000;
      if ( v19 < 0 )
        v10 = -((0x7FFF - v19) >> 15);
      else
        v10 = v19 >> 15;
      if ( v10 <= 0x7FFF )
      {
        if ( v10 < -32768 )
          LOWORD(v10) = 0x8000;
      }
      else
      {
        LOWORD(v10) = 0x7FFF;
      }
      *(_WORD *)(a8 + 2 * v15) = v10;
      v11 = v8;
      ++v15;
      v13 = v9;
      v8 = v18;
      v9 = v10;
    }
    while ( v15 < a7 );
  }
  return v10;
}

// ---- 0x1400016E0 main (size=1385) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v6; // rbx
  char *v7; // rsi
  __int64 v8; // r12
  char *v9; // rax
  FILE *v10; // rax
  size_t v11; // rax
  const char *v12; // rdx
  __int64 v13; // rcx
  char v14; // al
  int v15; // r14d
  int v16; // ebp
  size_t v17; // rax
  void *v18; // r15
  void *v19; // rax
  void *v20; // rdi
  int v21; // eax
  int v22; // ebp
  int j; // ebx
  void *v24; // rcx
  void *v25; // rcx
  void *v26; // rcx
  __int64 v27; // rcx
  char v28; // al
  int v29; // ebp
  size_t v30; // rax
  void *v31; // r14
  void *v32; // rax
  int v33; // eax
  int v34; // ebp
  int i; // ebx
  __int64 v36; // rcx
  char v37; // al
  __int64 v38; // rdi
  void *v39; // rbp
  void *v40; // r14
  void *v41; // rax
  void *v42; // r15
  int v43; // eax
  int v44; // ebx
  const char *v45; // rcx
  __int16 v46[8]; // [rsp+40h] [rbp-38h] BYREF
  char *EndPtr; // [rsp+90h] [rbp+18h] BYREF

  if ( argc >= 2 )
  {
    v6 = 4096;
    v7 = (char *)malloc(0x1000u);
    if ( v7 != nullptr )
    {
      v8 = 0;
      do
      {
        if ( v8 == v6 )
        {
          v6 *= 2LL;
          v9 = (char *)realloc(v7, v6);
          if ( v9 == nullptr )
          {
            free(v7);
            goto LABEL_23;
          }
          v7 = v9;
        }
        v10 = __acrt_iob_func(0);
        v11 = fread(&v7[v8], 1u, v6 - v8, v10);
        v8 += v11;
      }
      while ( v11 != 0 );
      v12 = argv[1];
      v13 = 0;
      do
      {
        v14 = v12[v13++];
        if ( v14 != aFir[v13 - 1] )
        {
          v27 = 0;
          do
          {
            v28 = v12[v27++];
            if ( v28 != aIir[v27 - 1] )
            {
              v36 = 0;
              while ( 1 )
              {
                v37 = v12[v36++];
                if ( v37 != aFft[v36 - 1] )
                  goto LABEL_64;
                if ( v36 == 4 )
                {
                  EndPtr = nullptr;
                  if ( argc != 3 )
                    goto LABEL_64;
                  v38 = strtol(argv[2], &EndPtr, 10);
                  if ( EndPtr == argv[2]
                    || *EndPtr != 0
                    || (unsigned int)(v38 - 2) > 0x3FE
                    || (((_DWORD)v38 - 1) & (unsigned int)v38) != 0 )
                  {
                    goto LABEL_64;
                  }
                  v39 = malloc(2 * v38);
                  v40 = malloc(4 * v38);
                  v41 = malloc(4 * v38);
                  v42 = v41;
                  if ( v39 != nullptr && v40 != nullptr && v41 != nullptr )
                  {
                    v43 = sub_140001D20(v7, v8, v39, (unsigned int)v38);
                    if ( v43 < 0 || v43 != (_DWORD)v38 )
                    {
                      free(v7);
                      free(v39);
                      free(v40);
                      v25 = v42;
                      goto LABEL_60;
                    }
                    sub_140001000(v38, (unsigned __int64)v39, (unsigned __int64)v40, (unsigned __int64)v42);
                    v44 = 0;
                    do
                    {
                      sub_140001E50("%d %d\n");
                      ++v44;
                    }
                    while ( v44 < (int)v38 );
                    free(v7);
                    free(v39);
                    free(v40);
                    free(v42);
                    return 0;
                  }
                  else
                  {
                    free(v7);
                    free(v39);
                    free(v40);
                    v26 = v42;
LABEL_63:
                    free(v26);
                    puts("ERR mem");
                    return 3;
                  }
                }
              }
            }
          }
          while ( v27 != 4 );
          if ( argc != 7 )
            goto LABEL_64;
          v29 = 0;
          while ( 1 )
          {
            v30 = strlen(argv[v29 + 2]);
            if ( (unsigned int)sub_140001C90((void *)argv[v29 + 2], v30) == 0 )
              goto LABEL_42;
            if ( ++v29 >= 5 )
            {
              v31 = malloc(0x30D40u);
              v32 = malloc(0x30D40u);
              v20 = v32;
              if ( v31 == nullptr || v32 == nullptr )
              {
                free(v7);
                free(v31);
                v26 = v20;
                goto LABEL_63;
              }
              v33 = sub_140001D20(v7, v8, v31, 100000);
              v34 = v33;
              if ( v33 < 0 )
              {
                free(v7);
                free(v31);
                v25 = v20;
                goto LABEL_60;
              }
              sub_1400014F0(v46[0], v46[1], v46[2], v46[3], v46[4], (__int64)v31, v33, (__int64)v20);
              for ( i = 0; i < v34; ++i )
                sub_140001E50("%d\n");
              free(v7);
              v24 = v31;
LABEL_40:
              free(v24);
              free(v20);
              return 0;
            }
          }
        }
      }
      while ( v13 != 4 );
      v15 = argc - 2;
      if ( (unsigned int)(argc - 3) > 7 )
      {
LABEL_64:
        free(v7);
        v45 = "ERR usage";
        goto LABEL_61;
      }
      v16 = 0;
      while ( 1 )
      {
        v17 = strlen(argv[v16 + 2]);
        if ( (unsigned int)sub_140001C90((void *)argv[v16 + 2], v17) == 0 )
          break;
        if ( ++v16 >= v15 )
        {
          v18 = malloc(0x30D40u);
          v19 = malloc(0x30D40u);
          v20 = v19;
          if ( v18 == nullptr || v19 == nullptr )
          {
            free(v7);
            free(v18);
            v26 = v20;
            goto LABEL_63;
          }
          v21 = sub_140001D20(v7, v8, v18, 100000);
          v22 = v21;
          if ( v21 < 0 )
          {
            free(v7);
            free(v18);
            v25 = v20;
            goto LABEL_60;
          }
          sub_140001420((__int64)v46, v15, (__int64)v18, v21, (__int64)v20);
          for ( j = 0; j < v22; ++j )
            sub_140001E50("%d\n");
          free(v7);
          v24 = v18;
          goto LABEL_40;
        }
      }
LABEL_42:
      v25 = v7;
LABEL_60:
      free(v25);
      v45 = "ERR input";
LABEL_61:
      puts(v45);
      return 2;
    }
    else
    {
LABEL_23:
      puts("ERR mem");
      return 3;
    }
  }
  else
  {
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140001C50 sub_140001C50 (size=55) ----
_BOOL8 __fastcall sub_140001C50(char *Src)
{
  size_t v2; // rax

  v2 = strlen(Src);
  return (unsigned int)sub_140001C90(Src, v2) != 0;
}

// ---- 0x140001C90 sub_140001C90 (size=144) ----
__int64 __fastcall sub_140001C90(void *Src, size_t Size, _WORD *a3)
{
  int v5; // eax
  char String[40]; // [rsp+20h] [rbp-28h] BYREF
  char *EndPtr; // [rsp+58h] [rbp+10h] BYREF

  EndPtr = nullptr;
  if ( Size - 1 > 0x16 )
    return 0;
  memcpy(String, Src, Size);
  String[Size] = 0;
  v5 = strtol(String, &EndPtr, 10);
  if ( EndPtr == String || *EndPtr != 0 || (unsigned int)(v5 + 0x8000) > 0xFFFF )
    return 0;
  *a3 = v5;
  return 1;
}

// ---- 0x140001D20 sub_140001D20 (size=289) ----
__int64 __fastcall sub_140001D20(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
{
  unsigned __int64 v4; // rbx
  unsigned int v5; // r14d
  __int64 v10; // r13
  char v11; // cl
  const void *v12; // rdx
  unsigned __int64 v14; // rcx
  unsigned __int8 v15; // al
  unsigned __int64 v16; // rbp
  int v17; // ecx
  __int64 v18; // rax
  char String[104]; // [rsp+20h] [rbp-68h] BYREF
  char *EndPtr; // [rsp+98h] [rbp+10h] BYREF

  v4 = 0;
  v5 = 0;
  if ( a2 == 0 )
    return v5;
  v10 = 0x100002600LL;
  while ( 1 )
  {
    v11 = *(_BYTE *)(a1 + v4);
    v12 = (const void *)(a1 + v4);
    if ( v11 == 32 || (unsigned __int8)(v11 - 9) <= 1u || v11 == 13 )
    {
      ++v4;
      goto LABEL_7;
    }
    v14 = v4;
    do
    {
      v15 = *(_BYTE *)(a1 + v4);
      if ( v15 <= 0x20u && _bittest64(&v10, v15) )
        break;
      ++v4;
    }
    while ( v4 < a2 );
    if ( (int)v5 >= a4 )
      return 4294967294LL;
    EndPtr = nullptr;
    v16 = v4 - v14;
    if ( v4 - v14 - 1 > 0x16 )
      return 0xFFFFFFFFLL;
    memcpy(String, v12, v4 - v14);
    String[v16] = 0;
    v17 = strtol(String, &EndPtr, 10);
    if ( EndPtr == String || *EndPtr != 0 || (unsigned int)(v17 + 0x8000) > 0xFFFF )
      return 0xFFFFFFFFLL;
    v18 = (int)v5++;
    *(_WORD *)(a3 + 2 * v18) = v17;
LABEL_7:
    if ( v4 >= a2 )
      return v5;
  }
}

// ---- 0x140001EB0 sub_140001EB0 (size=173) ----
char *__fastcall sub_140001EB0(_QWORD *a1)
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

