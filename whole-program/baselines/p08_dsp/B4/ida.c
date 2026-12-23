// ---- 0x140001070 sub_140001070 (size=163) ----
__int64 __fastcall sub_140001070(void *Src, size_t Size, _WORD *a3)
{
  int v5; // eax
  char *EndPtr; // [rsp+20h] [rbp-38h] BYREF
  char String[24]; // [rsp+28h] [rbp-30h] BYREF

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

// ---- 0x140001120 sub_140001120 (size=308) ----
__int64 __fastcall sub_140001120(__int64 a1, unsigned __int64 a2, __int64 a3, int a4)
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
  char *EndPtr; // [rsp+20h] [rbp-68h] BYREF
  char String[24]; // [rsp+28h] [rbp-60h] BYREF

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

// ---- 0x140001260 main (size=2891) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v6; // rbx
  char *v7; // r13
  unsigned __int64 v8; // rbp
  char *v9; // rax
  FILE *v10; // rax
  size_t v11; // rax
  const char *v12; // rdx
  __int64 v13; // rcx
  char v14; // al
  int v15; // esi
  int v16; // r14d
  size_t v17; // rax
  __int16 *v18; // rbx
  __int16 *v19; // rax
  __int16 *v20; // r14
  int v21; // eax
  int v22; // ebp
  unsigned __int64 m; // r9
  __int64 v24; // r10
  __int64 v25; // rdx
  __int64 v26; // rcx
  __int64 v27; // rcx
  __int64 v28; // rdi
  char *v29; // rcx
  const char *v30; // rcx
  char *v31; // rcx
  __int64 v32; // rcx
  char v33; // al
  int v34; // esi
  size_t v35; // rax
  char *v36; // rsi
  char *v37; // rax
  char *v38; // rdi
  int v39; // eax
  int v40; // r12d
  __int16 v41; // r9
  __int16 v42; // bp
  __int16 v43; // r10
  __int16 v44; // r14
  unsigned __int64 v45; // r8
  unsigned __int64 v46; // r13
  __int64 v47; // rax
  char *v48; // rdx
  __int64 v49; // r12
  __int16 v50; // bx
  __int64 v51; // rdx
  __int64 v52; // rdx
  __int64 k; // rbx
  void *v54; // rcx
  void *v55; // rcx
  __int64 v56; // rcx
  char v57; // al
  int v58; // eax
  unsigned __int64 v59; // r12
  int v60; // r15d
  char *v61; // rax
  char *v62; // rbx
  int v63; // eax
  __int64 i; // rbp
  __m128d v65; // xmm0
  double v66; // xmm6_8
  int v67; // edx
  char *v68; // r9
  char *v69; // r8
  char *v70; // rcx
  __int64 v71; // rax
  __m128i v72; // xmm0
  __m128i v73; // xmm0
  __m128i v74; // xmm0
  __m128i v75; // xmm0
  __int64 v76; // rcx
  int v77; // r9d
  int v78; // r10d
  int v79; // ecx
  int v80; // ecx
  int j; // eax
  __int64 v82; // r8
  int v83; // r13d
  int v84; // eax
  int v85; // r12d
  int v86; // ecx
  int v87; // eax
  int v88; // r9d
  int v89; // eax
  __int64 v90; // r11
  __int64 v91; // rbx
  __int64 v92; // rbp
  __int64 v93; // rcx
  __int64 v94; // rdx
  __int64 v95; // rdx
  __int64 v96; // rcx
  __int64 v97; // rcx
  __int64 v98; // r10
  __int64 v99; // r14
  __int64 v100; // rdx
  __int64 v101; // rbp
  __int64 v102; // r8
  __int64 v103; // r8
  __int64 v104; // rbx
  __int64 v105; // r8
  __int64 v106; // r8
  __int64 v107; // rdx
  __int64 v108; // rdx
  __int64 v109; // rcx
  __int64 v110; // rcx
  int v111; // ebx
  int v112; // [rsp+20h] [rbp-10A8h]
  int v113; // [rsp+24h] [rbp-10A4h]
  void *Block; // [rsp+28h] [rbp-10A0h] BYREF
  __int16 v115; // [rsp+30h] [rbp-1098h]
  char *v116; // [rsp+38h] [rbp-1090h]
  _DWORD v117[1024]; // [rsp+40h] [rbp-1088h]
  char *EndPtr; // [rsp+1040h] [rbp-88h] BYREF
  _QWORD v119[2]; // [rsp+1048h] [rbp-80h] BYREF

  if ( argc >= 2 )
  {
    v6 = 4096;
    v116 = (char *)malloc(0x1000u);
    v7 = v116;
    if ( v116 != nullptr )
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
            goto LABEL_28;
          }
          v7 = v9;
          v116 = v9;
        }
        v10 = _acrt_iob_func(0);
        v11 = fread(&v7[v8], 1u, v6 - v8, v10);
        v8 += v11;
      }
      while ( v11 != 0 );
      if ( v7 == nullptr )
        goto LABEL_28;
      v12 = argv[1];
      v13 = 0;
      do
      {
        v14 = v12[v13++];
        if ( v14 != aFir[v13 - 1] )
        {
          v32 = 0;
          do
          {
            v33 = v12[v32++];
            if ( v33 != aIir[v32 - 1] )
            {
              v56 = 0;
              while ( 1 )
              {
                v57 = v12[v56++];
                if ( v57 != aFft[v56 - 1] )
                  goto LABEL_135;
                if ( v56 == 4 )
                {
                  EndPtr = nullptr;
                  if ( argc != 3 )
                    goto LABEL_135;
                  v58 = strtol(argv[2], &EndPtr, 10);
                  v59 = v58;
                  v113 = v58;
                  if ( EndPtr == argv[2] )
                    goto LABEL_135;
                  if ( *EndPtr != 0 )
                    goto LABEL_135;
                  if ( (unsigned int)(v58 - 2) > 0x3FE )
                    goto LABEL_135;
                  v60 = v58 - 1;
                  if ( ((v58 - 1) & v58) != 0 )
                    goto LABEL_135;
                  v119[0] = 2;
                  Block = malloc(saturated_mul(v58, 2u));
                  v36 = (char *)malloc(saturated_mul(v59, 4u));
                  v61 = (char *)malloc(saturated_mul(v59, 4u));
                  v62 = (char *)Block;
                  v38 = v61;
                  if ( Block != nullptr && v36 != nullptr && v61 != nullptr )
                  {
                    v63 = sub_140001120((__int64)v7, v8, (__int64)Block, v59);
                    if ( v63 >= 0 && v63 == (_DWORD)v59 )
                    {
                      for ( i = 0; (int)i < (int)v59 / 2; i = (unsigned int)(i + 1) )
                      {
                        v65.m128d_f64[0] = _libm_sse2_sincos_();
                        v66 = v65.m128d_f64[0];
                        v117[i + 512] = llround(_mm_shuffle_pd(v65, v65, 1).m128d_f64[0] * 32768.0);
                        v117[i] = llround(v66 * 32768.0);
                      }
                      v67 = 0;
                      if ( (unsigned int)v59 < 0x10 )
                        goto LABEL_139;
                      v68 = &v62[2 * v60];
                      v69 = &v38[4 * v60];
                      if ( v38 <= v68 && v69 >= v62 )
                        goto LABEL_139;
                      v70 = &v36[4 * v60];
                      if ( v38 <= v70 && v69 >= v36 )
                        goto LABEL_139;
                      if ( v36 <= v68 && v70 >= v62 )
                        goto LABEL_139;
                      do
                      {
                        v71 = v67;
                        v67 += 16;
                        v72 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71]);
                        *(__m128i *)&v36[4 * v71] = _mm_srai_epi32(_mm_unpacklo_epi16(v72, v72), 0x10u);
                        v73 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 8]);
                        *(__m128i *)&v36[4 * v71 + 16] = _mm_srai_epi32(_mm_unpacklo_epi16(v73, v73), 0x10u);
                        v74 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 16]);
                        *(__m128i *)&v36[4 * v71 + 32] = _mm_srai_epi32(_mm_unpacklo_epi16(v74, v74), 0x10u);
                        v75 = _mm_loadl_epi64((const __m128i *)&v62[2 * v71 + 24]);
                        *(__m128i *)&v38[4 * v71] = (__m128i)0LL;
                        *(__m128i *)&v38[4 * v71 + 16] = (__m128i)0LL;
                        *(__m128i *)&v38[4 * v71 + 32] = (__m128i)0LL;
                        *(__m128i *)&v36[4 * v71 + 48] = _mm_srai_epi32(_mm_unpacklo_epi16(v75, v75), 0x10u);
                        *(__m128i *)&v38[4 * v71 + 48] = (__m128i)0LL;
                      }
                      while ( v67 < (int)(v59 - (v59 & 0xF)) );
                      if ( v67 >= (int)v59 )
                      {
                        v77 = 0;
                        v78 = 0;
                      }
                      else
                      {
LABEL_139:
                        do
                        {
                          v76 = v67++;
                          *(_DWORD *)&v36[4 * v76] = *(__int16 *)&v62[2 * v76];
                          *(_DWORD *)&v38[4 * v76] = 0;
                        }
                        while ( v67 < (int)v59 );
                        v77 = 0;
                        v78 = 0;
                      }
                      do
                      {
                        if ( v78 < v77 )
                        {
                          v79 = *(_DWORD *)&v36[4 * v78];
                          *(_DWORD *)&v36[4 * v78] = *(_DWORD *)&v36[4 * v77];
                          *(_DWORD *)&v36[4 * v77] = v79;
                          v80 = *(_DWORD *)&v38[4 * v78];
                          *(_DWORD *)&v38[4 * v78] = *(_DWORD *)&v38[4 * v77];
                          *(_DWORD *)&v38[4 * v77] = v80;
                        }
                        for ( j = (int)v59 >> 1; j != 0; j >>= 1 )
                        {
                          if ( (j & v77) == 0 )
                            break;
                          v77 ^= j;
                        }
                        v77 ^= j;
                        ++v78;
                      }
                      while ( v78 < (int)v59 );
                      LODWORD(v82) = 2;
                      do
                      {
                        v83 = (int)v82 >> 1;
                        v84 = (int)v59 / (int)v82;
                        v85 = 0;
                        v86 = v84;
                        v112 = v84;
                        v87 = v113;
                        do
                        {
                          v88 = 0;
                          if ( v83 > 0 )
                          {
                            v89 = v85 + v83;
                            do
                            {
                              v90 = v88 + v89;
                              v91 = *(int *)&v38[4 * v90];
                              v92 = *(int *)&v36[4 * v90];
                              v93 = v88 * v86;
                              v94 = v92 * (int)v117[v93 + 512] - v91 * (int)v117[v93] + 0x4000;
                              if ( v94 < 0 )
                                v95 = -((0x7FFF - v94) >> 15);
                              else
                                v95 = v94 >> 15;
                              v96 = v92 * (int)v117[v93] + v91 * (int)v117[v93 + 512] + 0x4000;
                              if ( v96 < 0 )
                                v97 = -((0x7FFF - v96) >> 15);
                              else
                                v97 = v96 >> 15;
                              v98 = v88 + v85;
                              v99 = (int)v95;
                              v100 = *(int *)&v36[4 * v98];
                              v101 = *(int *)&v38[4 * v98];
                              v102 = v99 + v100;
                              if ( v99 + v100 < 0 )
                                v103 = -((1 - v102) >> 1);
                              else
                                v103 = v102 >> 1;
                              v104 = (int)v97;
                              *(_DWORD *)&v36[4 * v98] = v103;
                              v105 = (int)v97 + v101;
                              if ( v105 < 0 )
                                v106 = -((1 - v105) >> 1);
                              else
                                v106 = v105 >> 1;
                              v107 = v100 - v99;
                              *(_DWORD *)&v38[4 * v98] = v106;
                              if ( v107 < 0 )
                                v108 = -((1 - v107) >> 1);
                              else
                                v108 = v107 >> 1;
                              v109 = v101 - (int)v97;
                              *(_DWORD *)&v36[4 * v90] = v108;
                              if ( v101 - v104 < 0 )
                                v110 = -((1 - v109) >> 1);
                              else
                                v110 = v109 >> 1;
                              ++v88;
                              *(_DWORD *)&v38[4 * v90] = v110;
                              v86 = v112;
                              v89 = v85 + v83;
                            }
                            while ( v88 < v83 );
                            v87 = v113;
                            LODWORD(v82) = v119[0];
                          }
                          v85 += v82;
                        }
                        while ( v85 < v87 );
                        LODWORD(v59) = v113;
                        v82 = (unsigned int)(2 * v82);
                        v119[0] = v82;
                      }
                      while ( (int)v82 <= v113 );
                      v111 = 0;
                      do
                      {
                        sub_140001010("%d %d\n", *(_DWORD *)&v36[4 * v111], *(_DWORD *)&v38[4 * v111]);
                        ++v111;
                      }
                      while ( v111 < v113 );
                      free(v116);
                      v54 = Block;
LABEL_129:
                      free(v54);
                      free(v36);
                      v29 = v38;
LABEL_130:
                      free(v29);
                      return 0;
                    }
                    else
                    {
                      free(v7);
                      free(Block);
                      free(v36);
                      free(v38);
                      puts("ERR input");
                      return 2;
                    }
                  }
                  else
                  {
                    free(v7);
                    v55 = Block;
LABEL_133:
                    free(v55);
                    free(v36);
                    v31 = v38;
LABEL_134:
                    free(v31);
                    puts("ERR mem");
                    return 3;
                  }
                }
              }
            }
          }
          while ( v32 != 4 );
          if ( argc != 7 )
            goto LABEL_135;
          v34 = 0;
          while ( 1 )
          {
            v35 = strlen(argv[v34 + 2]);
            if ( (unsigned int)sub_140001070((void *)argv[v34 + 2], v35, (_WORD *)&Block + v34) == 0 )
              goto LABEL_66;
            if ( ++v34 >= 5 )
            {
              v36 = (char *)malloc(0x30D40u);
              v37 = (char *)malloc(0x30D40u);
              v38 = v37;
              if ( v36 == nullptr || v37 == nullptr )
              {
                v55 = v7;
                goto LABEL_133;
              }
              v39 = sub_140001120((__int64)v7, v8, (__int64)v36, 100000);
              v40 = v39;
              if ( v39 < 0 )
              {
                free(v7);
                free(v36);
                free(v38);
                v30 = "ERR input";
                goto LABEL_136;
              }
              v41 = 0;
              v42 = 0;
              v43 = 0;
              v44 = 0;
              v45 = 0;
              v46 = v39;
              if ( v39 != 0 )
              {
                v47 = SWORD2(Block);
                v48 = (char *)SWORD1(Block);
                v49 = (__int16)Block;
                v119[0] = SWORD2(Block);
                EndPtr = (char *)SWORD1(Block);
                do
                {
                  v50 = *(_WORD *)&v36[2 * v45];
                  v51 = SHIWORD(Block) * (__int64)v41
                      + v47 * v50
                      - v49 * v43
                      - (_QWORD)v48 * v44
                      + 0x4000
                      + v42 * (__int64)v115;
                  if ( v51 < 0 )
                    v52 = -((0x7FFF - v51) >> 15);
                  else
                    v52 = v51 >> 15;
                  if ( v52 <= 0x7FFF )
                  {
                    if ( v52 < -32768 )
                      LOWORD(v52) = 0x8000;
                  }
                  else
                  {
                    LOWORD(v52) = 0x7FFF;
                  }
                  v47 = v119[0];
                  v44 = v43;
                  *(_WORD *)&v38[2 * v45] = v52;
                  v42 = v41;
                  ++v45;
                  v43 = v52;
                  v48 = EndPtr;
                  v41 = v50;
                }
                while ( v45 < v46 );
                v40 = v46;
              }
              for ( k = 0; (int)k < v40; k = (unsigned int)(k + 1) )
                sub_140001010("%d\n", *(__int16 *)&v38[2 * k]);
              v54 = v116;
              goto LABEL_129;
            }
          }
        }
      }
      while ( v13 != 4 );
      v15 = argc - 2;
      if ( (unsigned int)(argc - 3) <= 7 )
      {
        v16 = 0;
        while ( 1 )
        {
          v17 = strlen(argv[v16 + 2]);
          if ( (unsigned int)sub_140001070((void *)argv[v16 + 2], v17, (_WORD *)v119 + v16) == 0 )
            break;
          if ( ++v16 >= v15 )
          {
            v18 = (__int16 *)malloc(0x30D40u);
            v19 = (__int16 *)malloc(0x30D40u);
            v20 = v19;
            if ( v18 == nullptr || v19 == nullptr )
            {
              free(v7);
              free(v18);
              v31 = (char *)v20;
              goto LABEL_134;
            }
            v21 = sub_140001120((__int64)v7, v8, (__int64)v18, 100000);
            v22 = v21;
            if ( v21 < 0 )
            {
              free(v7);
              free(v18);
              free(v20);
              v30 = "ERR input";
              goto LABEL_136;
            }
            for ( m = 0; m < v21; v20[m++] = v27 )
            {
              v24 = 0;
              v25 = 0;
              do
              {
                if ( (unsigned int)v25 <= m )
                  v24 += *((__int16 *)v119 + v25) * (__int64)v18[m - (unsigned int)v25];
                v25 = (unsigned int)(v25 + 1);
              }
              while ( (int)v25 < v15 );
              v26 = v24 + 0x4000;
              if ( v24 + 0x4000 < 0 )
                v27 = -((0x7FFF - v26) >> 15);
              else
                v27 = v26 >> 15;
              if ( v27 <= 0x7FFF )
              {
                if ( v27 < -32768 )
                  LOWORD(v27) = 0x8000;
              }
              else
              {
                LOWORD(v27) = 0x7FFF;
              }
            }
            v28 = 0;
            if ( v21 > 0 )
            {
              do
              {
                sub_140001010("%d\n", v20[v28]);
                v28 = (unsigned int)(v28 + 1);
              }
              while ( (int)v28 < v22 );
            }
            free(v7);
            free(v18);
            v29 = (char *)v20;
            goto LABEL_130;
          }
        }
LABEL_66:
        free(v7);
        v30 = "ERR input";
        goto LABEL_136;
      }
LABEL_135:
      free(v7);
      v30 = "ERR usage";
LABEL_136:
      puts(v30);
      return 2;
    }
    else
    {
LABEL_28:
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

