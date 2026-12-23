// ---- 0x140001000 sub_140001000 (size=911) ----
__int64 __fastcall sub_140001000(__int64 a1, int a2, void *a3)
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
  _QWORD v33[1920]; // [rsp+20h] [rbp-E0h] BYREF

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

// ---- 0x140001390 main (size=4840) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rax
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  char v9; // di
  _BYTE *v10; // r13
  _BYTE *v11; // rsi
  size_t v12; // rbx
  unsigned __int64 v13; // r12
  _BYTE *v14; // rax
  FILE *v15; // rax
  size_t v16; // rax
  size_t v18; // r13
  _BYTE *v19; // r15
  int v20; // r12d
  unsigned __int64 v21; // r9
  int v22; // r8d
  int v23; // edi
  unsigned __int64 v24; // rbx
  __int64 v25; // rdx
  unsigned __int64 v26; // r10
  unsigned __int64 v27; // r11
  unsigned __int64 v28; // rcx
  unsigned __int64 v29; // r9
  unsigned __int64 v30; // rdx
  unsigned __int64 v31; // r15
  unsigned __int64 v32; // r13
  unsigned __int64 v33; // rdi
  __int16 v34; // cx
  size_t v35; // rax
  _BYTE *v36; // rax
  void *v37; // rcx
  __int128 *v38; // rcx
  __int64 v39; // rdx
  char *v40; // rax
  __int128 v41; // xmm0
  __int128 v42; // xmm1
  __int128 v43; // xmm0
  __int128 v44; // xmm1
  __int128 v45; // xmm0
  __int128 v46; // xmm1
  __int128 v47; // xmm0
  __int128 v48; // xmm1
  __int64 v49; // rdi
  __int64 v50; // rcx
  __int64 v51; // rax
  __int64 v52; // rax
  __int64 v53; // rax
  __int64 v54; // rax
  __int64 i; // rdx
  __int64 v56; // rax
  __int32 v57; // r8d
  __int64 v58; // r8
  int v59; // edx
  unsigned __int64 j; // r11
  int v61; // r9d
  unsigned int k; // r10d
  __int64 v63; // rax
  int v64; // ecx
  int v65; // eax
  size_t v66; // rdi
  __int64 v67; // r14
  size_t v68; // r11
  unsigned int v69; // esi
  int v70; // r8d
  int v71; // r9d
  __int64 v72; // rdx
  __int64 v73; // rcx
  unsigned __int8 *v74; // rdi
  int v75; // r8d
  __m128i v76; // xmm2
  __m128i v77; // xmm2
  int v78; // edi
  int v79; // r9d
  int v80; // r11d
  char v81; // cl
  __int32 v82; // eax
  int v83; // r11d
  int v84; // ebx
  int v85; // r8d
  __int64 v86; // rdx
  __int64 v87; // rax
  unsigned __int64 v88; // r12
  _BYTE *v89; // rdx
  __int64 v90; // r13
  unsigned __int64 v91; // rcx
  int v92; // ebx
  int v93; // r9d
  int v94; // r10d
  unsigned int v95; // edx
  int v96; // eax
  unsigned __int64 v97; // r11
  int v98; // r8d
  int v99; // r8d
  int v100; // ecx
  int v101; // eax
  _BYTE *v102; // rbx
  int v103; // ecx
  __int64 v104; // r9
  __int64 v105; // rax
  __int64 v106; // rcx
  char v107; // r13
  int v108; // r15d
  int v109; // r8d
  __int64 v110; // rcx
  unsigned int v111; // r10d
  unsigned int v112; // r11d
  unsigned int v113; // r8d
  bool v114; // zf
  int v115; // r8d
  __int64 v116; // rcx
  unsigned int v117; // r10d
  unsigned int v118; // r11d
  unsigned int v119; // r8d
  int v120; // r8d
  __int64 v121; // rcx
  unsigned int v122; // r10d
  unsigned int v123; // r11d
  unsigned int v124; // r8d
  int v125; // r8d
  __int64 v126; // rcx
  unsigned int v127; // r10d
  unsigned int v128; // r11d
  unsigned int v129; // r8d
  int v130; // r8d
  __int64 v131; // rcx
  unsigned int v132; // r10d
  unsigned int v133; // r11d
  unsigned int v134; // r8d
  int v135; // r8d
  __int64 v136; // rcx
  unsigned int v137; // r10d
  unsigned int v138; // r11d
  unsigned int v139; // r8d
  int v140; // r8d
  __int64 v141; // rcx
  unsigned int v142; // r10d
  unsigned int v143; // r11d
  unsigned int v144; // r8d
  int v145; // r8d
  __int64 v146; // rcx
  unsigned int v147; // r10d
  unsigned int v148; // r11d
  unsigned int v149; // r8d
  int v150; // r12d
  int v151; // r12d
  int v152; // r12d
  const char *v153; // rcx
  FILE *v154; // rax
  int v155; // [rsp+20h] [rbp-E0h]
  int v156; // [rsp+20h] [rbp-E0h]
  void *Block; // [rsp+38h] [rbp-C8h]
  int v158; // [rsp+44h] [rbp-BCh]
  unsigned __int64 v159; // [rsp+48h] [rbp-B8h]
  _BYTE *v160; // [rsp+48h] [rbp-B8h]
  unsigned __int64 v161; // [rsp+50h] [rbp-B0h]
  _BYTE *v162; // [rsp+58h] [rbp-A8h]
  unsigned __int64 v163; // [rsp+60h] [rbp-A0h]
  _QWORD v164[8]; // [rsp+70h] [rbp-90h] BYREF
  _BYTE v165[1280]; // [rsp+B0h] [rbp-50h] BYREF
  __int128 v166; // [rsp+5B0h] [rbp+4B0h]
  __int128 v167; // [rsp+5C0h] [rbp+4C0h]
  __int128 v168; // [rsp+5D0h] [rbp+4D0h]
  _DWORD v169[4]; // [rsp+5E0h] [rbp+4E0h]
  __m128i v170[4]; // [rsp+5F0h] [rbp+4F0h] BYREF

  if ( argc != 2 || *(_WORD *)(v4 = argv[1]) != 99 && (*v4 != 100 || v4[1] != 0) )
  {
    puts("ERR usage");
    return 2;
  }
  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  v9 = *argv[1];
  Block = malloc(0x1000u);
  v10 = Block;
  if ( Block == nullptr )
  {
LABEL_16:
    puts("ERR mem");
    return 3;
  }
  v11 = nullptr;
  v12 = 4096;
  v13 = 0;
  do
  {
    if ( v13 == v12 )
    {
      v12 *= 2LL;
      v14 = realloc(v10, v12);
      if ( v14 == nullptr )
      {
        free(v10);
        goto LABEL_16;
      }
      v10 = v14;
      Block = v14;
    }
    v15 = _acrt_iob_func(0);
    v16 = fread(&v10[v13], 1u, v12 - v13, v15);
    v13 += v16;
  }
  while ( v16 != 0 );
  if ( v10 == nullptr )
    goto LABEL_16;
  if ( v9 != 99 )
  {
    if ( v13 >= 4 )
    {
      if ( *v10 == 68 && v10[1] == 66 && v10[2] == 72 && v10[3] == 49 )
      {
        if ( v13 >= 0x10C )
        {
          v67 = (unsigned __int8)v10[4] | (((unsigned __int8)v10[5] | (*((unsigned __int16 *)v10 + 3) << 8)) << 8);
          if ( (unsigned int)v67 <= 0x1000000 )
          {
            v68 = (unsigned int)v67;
            Block = v10;
            v69 = (unsigned __int8)v10[8] | (((unsigned __int8)v10[9] | (*((unsigned __int16 *)v10 + 5) << 8)) << 8);
            if ( v69 > ((unsigned __int64)(v67 + 7) >> 3) + 2 * v67 )
            {
              v11 = nullptr;
              v20 = 3;
              goto LABEL_250;
            }
            v70 = 0;
            v71 = 0;
            memset(v170, 0, sizeof(v170));
            v72 = 0;
            v166 = 0;
            v167 = 0;
            v168 = 0;
            *(_OWORD *)v169 = 0;
            memset(v164, 0, sizeof(v164));
            do
            {
              v73 = (unsigned __int8)v10[v72 + 12];
              if ( (unsigned int)v73 > 0xF )
              {
                v11 = nullptr;
                v20 = 4;
                goto LABEL_250;
              }
              if ( v10[v72 + 12] != 0 )
              {
                ++v170[0].m128i_i32[v73];
                v71 = v73;
                ++v70;
              }
              v72 = (unsigned int)(v72 + 1);
            }
            while ( (int)v72 < 256 );
            if ( v70 != 0 )
            {
              if ( v69 == 0 )
              {
                v11 = nullptr;
                v20 = 4;
                goto LABEL_250;
              }
              if ( v70 == 1 )
              {
                if ( v71 != 1 )
                {
                  v11 = nullptr;
                  v20 = 4;
                  goto LABEL_250;
                }
              }
              else
              {
                if ( _isa_available < 5 )
                {
                  v78 = 0;
                  v75 = 1;
                }
                else
                {
                  v75 = 13;
                  v76 = _mm_add_epi32(
                          _mm_add_epi32(
                            _mm_sllv_epi32(*(__m128i *)((char *)&v170[2] + 4), (__m128i)xmmword_1400042B0),
                            _mm_sllv_epi32(*(__m128i *)((char *)&v170[1] + 4), (__m128i)xmmword_1400042C0)),
                          _mm_sllv_epi32(*(__m128i *)((char *)v170 + 4), (__m128i)xmmword_1400042D0));
                  v77 = _mm_add_epi32(v76, _mm_srli_si128(v76, 8));
                  v78 = _mm_cvtsi128_si32(_mm_add_epi32(v77, _mm_srli_si128(v77, 4)));
                }
                v79 = 0;
                v80 = 0;
                do
                {
                  v79 += v170[0].m128i_i32[v75] << (15 - v75);
                  v81 = 14 - v75;
                  v82 = v170[0].m128i_i32[v75 + 1];
                  v75 += 2;
                  v80 += v82 << v81;
                }
                while ( v75 <= 14 );
                if ( v75 <= 15 )
                  v78 += v170[0].m128i_i32[v75] << (15 - v75);
                if ( v78 + v80 + v79 > 0x8000 )
                {
                  v11 = nullptr;
                  v20 = 4;
                  goto LABEL_250;
                }
              }
              v83 = 0;
              v84 = 1;
              v85 = 0;
              do
              {
                v83 = 2 * (v169[v84 + 3] + v83);
                *((_DWORD *)v164 + (unsigned int)v84) = v85;
                *((_DWORD *)&v166 + (unsigned int)v84) = v83;
                v86 = 0;
                do
                {
                  if ( (unsigned __int8)v10[v86 + 12] == v84 )
                  {
                    v87 = v85++;
                    v165[v87] = v86;
                  }
                  v86 = (unsigned int)(v86 + 1);
                }
                while ( (int)v86 < 256 );
                ++v84;
              }
              while ( v84 <= 15 );
              v88 = v13 - 268;
              v74 = (unsigned __int8 *)malloc(v69);
              if ( v74 == nullptr )
              {
                v11 = nullptr;
                v20 = 5;
                goto LABEL_249;
              }
              v89 = v10 + 268;
              v90 = 0;
              v160 = v89;
              v91 = 0;
              v92 = 0;
              while ( 1 )
              {
                v93 = 0;
                v94 = 1;
                while ( 1 )
                {
                  if ( v91 >= v88 )
                  {
                    free(v74);
                    v11 = nullptr;
                    v20 = 2;
                    goto LABEL_250;
                  }
                  v95 = (unsigned __int8)v89[v91];
                  v96 = v92 + 1;
                  v97 = v91 + 1;
                  v98 = v92;
                  if ( v92 != 7 )
                    v97 = v91;
                  v92 = 0;
                  if ( v98 != 7 )
                    v92 = v96;
                  v93 = (2 * v93) | (v95 >> (7 - v98)) & 1;
                  v99 = v170[0].m128i_i32[v94];
                  if ( v99 > 0 )
                  {
                    v100 = *((_DWORD *)&v166 + v94);
                    if ( v93 >= v100 && v93 - v100 < v99 )
                      break;
                  }
                  if ( ++v94 > 15 )
                  {
                    free(v74);
                    v11 = nullptr;
                    v20 = 4;
                    goto LABEL_250;
                  }
                  v89 = v160;
                  v91 = v97;
                }
                v101 = *((_DWORD *)v164 + v94) - v100;
                v91 = v97;
                v74[v90] = v165[v93 + v101];
                v90 = (unsigned int)(v90 + 1);
                if ( (unsigned int)v90 >= v69 )
                  break;
                v89 = v160;
              }
              if ( v97 + (v92 != 0) == v88 )
              {
                v68 = (unsigned int)v67;
                goto LABEL_159;
              }
              free(v74);
              v11 = nullptr;
              v20 = 3;
            }
            else
            {
              if ( v69 != 0 )
              {
                v11 = nullptr;
                v20 = 4;
                goto LABEL_250;
              }
              Block = v10;
              if ( v13 != 268 )
              {
                v11 = nullptr;
                v20 = 3;
                goto LABEL_250;
              }
              v74 = nullptr;
LABEL_159:
              v102 = nullptr;
              if ( (_DWORD)v67 != 0 )
              {
                v102 = malloc(v68);
                if ( v102 == nullptr )
                {
                  v37 = v74;
                  goto LABEL_62;
                }
              }
              v103 = 0;
              LODWORD(v104) = 0;
              v105 = 0;
              v156 = 0;
              if ( v69 != 0 )
              {
                while ( 2 )
                {
                  if ( v103 != 0 )
                    goto LABEL_246;
                  v106 = (unsigned int)v104;
                  v104 = (unsigned int)(v104 + 1);
                  if ( (unsigned int)v104 >= v69 )
                    goto LABEL_245;
                  v107 = v74[v106];
                  v108 = 0;
                  if ( v107 >= 0 )
                  {
                    if ( (int)v104 + 2 > v69 )
                      goto LABEL_244;
                    v109 = v74[v104];
                    v110 = (unsigned int)(v104 + 1);
                    LODWORD(v104) = v104 + 2;
                    v111 = (v109 | ((v74[v110] & 0xF) << 8)) + 1;
                    if ( v111 > (unsigned int)v105 )
                      goto LABEL_244;
                    v112 = (v74[v110] >> 4) + 3;
                    if ( v112 + (unsigned int)v105 > (unsigned int)v67 )
                      goto LABEL_244;
                    v113 = 0;
                    if ( v74[v110] >> 4 != -3 )
                    {
                      do
                      {
                        ++v113;
                        v102[v105] = v102[(unsigned int)v105 - v111];
                        v105 = (unsigned int)(v105 + 1);
                      }
                      while ( v113 < v112 );
                    }
LABEL_173:
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 1;
                    if ( (v107 & 0x40) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v115 = v74[(unsigned int)v104];
                      v116 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v117 = (v115 | ((v74[v116] & 0xF) << 8)) + 1;
                      if ( v117 > (unsigned int)v105 )
                        goto LABEL_244;
                      v118 = (v74[v116] >> 4) + 3;
                      if ( v118 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v119 = 0;
                      if ( v74[v116] >> 4 != -3 )
                      {
                        do
                        {
                          ++v119;
                          v102[v105] = v102[(unsigned int)v105 - v117];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v119 < v118 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 2;
                    if ( (v107 & 0x20) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v120 = v74[(unsigned int)v104];
                      v121 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v122 = (v120 | ((v74[v121] & 0xF) << 8)) + 1;
                      if ( v122 > (unsigned int)v105 )
                        goto LABEL_244;
                      v123 = (v74[v121] >> 4) + 3;
                      if ( v123 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v124 = 0;
                      if ( v74[v121] >> 4 != -3 )
                      {
                        do
                        {
                          ++v124;
                          v102[v105] = v102[(unsigned int)v105 - v122];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v124 < v123 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 3;
                    if ( (v107 & 0x10) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v125 = v74[(unsigned int)v104];
                      v126 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v127 = (v125 | ((v74[v126] & 0xF) << 8)) + 1;
                      if ( v127 > (unsigned int)v105 )
                        goto LABEL_244;
                      v128 = (v74[v126] >> 4) + 3;
                      if ( v128 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v129 = 0;
                      if ( v74[v126] >> 4 != -3 )
                      {
                        do
                        {
                          ++v129;
                          v102[v105] = v102[(unsigned int)v105 - v127];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v129 < v128 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 4;
                    if ( (v107 & 8) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v130 = v74[(unsigned int)v104];
                      v131 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v132 = (v130 | ((v74[v131] & 0xF) << 8)) + 1;
                      if ( v132 > (unsigned int)v105 )
                        goto LABEL_244;
                      v133 = (v74[v131] >> 4) + 3;
                      if ( v133 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v134 = 0;
                      if ( v74[v131] >> 4 != -3 )
                      {
                        do
                        {
                          ++v134;
                          v102[v105] = v102[(unsigned int)v105 - v132];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v134 < v133 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 5;
                    if ( (v107 & 4) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v135 = v74[(unsigned int)v104];
                      v136 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v137 = (v135 | ((v74[v136] & 0xF) << 8)) + 1;
                      if ( v137 > (unsigned int)v105 )
                        goto LABEL_244;
                      v138 = (v74[v136] >> 4) + 3;
                      if ( v138 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v139 = 0;
                      if ( v74[v136] >> 4 != -3 )
                      {
                        do
                        {
                          ++v139;
                          v102[v105] = v102[(unsigned int)v105 - v137];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v139 < v138 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 6;
                    if ( (v107 & 2) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v140 = v74[(unsigned int)v104];
                      v141 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v142 = (v140 | ((v74[v141] & 0xF) << 8)) + 1;
                      if ( v142 > (unsigned int)v105 )
                        goto LABEL_244;
                      v143 = (v74[v141] >> 4) + 3;
                      if ( v143 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v144 = 0;
                      if ( v74[v141] >> 4 != -3 )
                      {
                        do
                        {
                          ++v144;
                          v102[v105] = v102[(unsigned int)v105 - v142];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v144 < v143 );
                      }
                    }
                    v114 = (_DWORD)v104 == v69;
                    if ( (unsigned int)v104 >= v69 )
                      goto LABEL_235;
                    v108 = 7;
                    if ( (v107 & 1) != 0 )
                    {
                      if ( (unsigned int)v105 >= (unsigned int)v67 )
                        goto LABEL_244;
                      v102[v105] = v74[(unsigned int)v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                    }
                    else
                    {
                      if ( (int)v104 + 2 > v69 )
                        goto LABEL_244;
                      v145 = v74[(unsigned int)v104];
                      v146 = (unsigned int)(v104 + 1);
                      LODWORD(v104) = v104 + 2;
                      v147 = (v145 | ((v74[v146] & 0xF) << 8)) + 1;
                      if ( v147 > (unsigned int)v105 )
                        goto LABEL_244;
                      v148 = (v74[v146] >> 4) + 3;
                      if ( v148 + (unsigned int)v105 > (unsigned int)v67 )
                        goto LABEL_244;
                      v149 = 0;
                      if ( v74[v146] >> 4 != -3 )
                      {
                        do
                        {
                          ++v149;
                          v102[v105] = v102[(unsigned int)v105 - v147];
                          v105 = (unsigned int)(v105 + 1);
                        }
                        while ( v149 < v148 );
                      }
                    }
                  }
                  else
                  {
                    if ( (unsigned int)v105 < (unsigned int)v67 )
                    {
                      v102[v105] = v74[v104];
                      v105 = (unsigned int)(v105 + 1);
                      LODWORD(v104) = v104 + 1;
                      goto LABEL_173;
                    }
LABEL_244:
                    v156 = 1;
                    if ( v108 == 0 )
                    {
LABEL_245:
                      v103 = 1;
                      v156 = 1;
LABEL_232:
                      if ( (unsigned int)v104 >= v69 )
                      {
                        if ( v103 != 0 )
                          goto LABEL_246;
                        goto LABEL_234;
                      }
                      continue;
                    }
                  }
                  break;
                }
                v103 = v156;
                goto LABEL_232;
              }
LABEL_234:
              v114 = (_DWORD)v104 == v69;
LABEL_235:
              if ( v114 && (_DWORD)v105 == (_DWORD)v67 )
              {
                free(v74);
                v11 = v102;
                v66 = (unsigned int)v67;
                v20 = 0;
                goto LABEL_251;
              }
LABEL_246:
              free(v74);
              free(v102);
              v11 = nullptr;
              v20 = 3;
            }
            goto LABEL_250;
          }
          v20 = 3;
        }
        else
        {
          v20 = 2;
        }
      }
      else
      {
        v20 = 1;
      }
    }
    else
    {
      v20 = 2;
    }
LABEL_249:
    Block = v10;
LABEL_250:
    v66 = 0;
    goto LABEL_251;
  }
  if ( v13 > 0x1000000 )
  {
    free(v10);
    puts("ERR len");
    return 3;
  }
  v18 = v13 + ((v13 + 7) >> 3) + 8;
  v159 = v18;
  v162 = malloc(v18);
  v19 = v162;
  if ( v162 == nullptr )
  {
    v20 = 5;
    goto LABEL_250;
  }
  v21 = 0;
  v22 = 0;
  v161 = 0;
  v23 = 0;
  v155 = 0;
  v24 = 0;
  v158 = 0;
  if ( v13 != 0 )
  {
    while ( 2 )
    {
      v25 = 4096;
      if ( (unsigned __int64)v11 < 0x1000 )
        v25 = (__int64)v11;
      v26 = v13 - (_QWORD)v11;
      v163 = v25;
      if ( v13 - (unsigned __int64)v11 > 0x12 )
      {
        v26 = 18;
        goto LABEL_25;
      }
      if ( v26 >= 3 )
      {
LABEL_25:
        v27 = 0;
        v28 = 0;
        v29 = 1;
        if ( v25 != 0 )
        {
          do
          {
            v30 = 0;
            v31 = v27;
            v32 = v28;
            v33 = v27;
            do
            {
              if ( v11[(_QWORD)Block - v29 + v30] != v11[(_QWORD)Block + v30] )
                break;
              ++v30;
            }
            while ( v30 < v26 );
            if ( v30 > v27 )
            {
              v27 = v30;
              LOWORD(v28) = v29;
              if ( v30 == v26 )
                break;
            }
            v28 = v29;
            v27 = v30;
            if ( v30 <= v31 )
              v28 = v32;
            ++v29;
            if ( v30 <= v33 )
              v27 = v33;
          }
          while ( v29 <= v163 );
          v23 = v158;
          v18 = v13 + ((v13 + 7) >> 3) + 8;
          if ( v27 >= 3 )
          {
            if ( v158 != 0 )
            {
              v22 = v155;
              v21 = v161;
            }
            else
            {
              if ( v24 >= v159 )
              {
                v19 = v162;
                v24 = 0;
                sub_140001000((__int64)v162, 0, v165);
                v35 = 268;
                goto LABEL_60;
              }
              v21 = v24;
              v161 = v24++;
              v22 = 0;
              v155 = 0;
            }
            v19 = v162;
            if ( v24 + 2 > v159 )
              goto LABEL_58;
            v34 = v28 - 1;
            v162[v24] = v34;
            v162[++v24] = (16 * (v27 - 3)) | HIBYTE(v34) & 0xF;
            goto LABEL_50;
          }
          v22 = v155;
          v19 = v162;
        }
        v21 = v161;
      }
      if ( v23 == 0 )
      {
        if ( v24 >= v18 )
          goto LABEL_58;
        v21 = v24;
        v161 = v24++;
        v22 = 0;
      }
      if ( v24 >= v18 )
      {
LABEL_58:
        v24 = 0;
        sub_140001000((__int64)v19, 0, v165);
        v35 = 268;
        goto LABEL_60;
      }
      v27 = 1;
      v22 |= 0x80u >> v23;
      v19[v24] = v11[(_QWORD)Block];
      v155 = v22;
LABEL_50:
      ++v23;
      ++v24;
      v11 += v27;
      v158 = v23;
      if ( v23 == 8 )
      {
        v23 = 0;
        v19[v21] = v22;
        v158 = 0;
      }
      if ( (unsigned __int64)v11 >= v13 )
      {
        if ( v23 != 0 )
          v19[v21] = v22;
        break;
      }
      continue;
    }
  }
  sub_140001000((__int64)v19, v24, v165);
  if ( v24 != 0 )
    v35 = 2 * v24 + 270;
  else
    v35 = 268;
LABEL_60:
  v36 = malloc(v35);
  v11 = v36;
  if ( v36 == nullptr )
  {
    v37 = v19;
LABEL_62:
    free(v37);
    v11 = nullptr;
    v20 = 5;
    goto LABEL_250;
  }
  v36[4] = v13;
  v38 = (__int128 *)v165;
  *(_DWORD *)v36 = 826819140;
  v39 = 2;
  v36[8] = v24;
  v36[5] = BYTE1(v13);
  v36[6] = BYTE2(v13);
  v36[9] = BYTE1(v24);
  v36[10] = BYTE2(v24);
  v36[11] = BYTE3(v24);
  v40 = v36 + 12;
  v11[7] = BYTE3(v13);
  do
  {
    v40 += 128;
    v41 = *v38;
    v42 = v38[1];
    v38 += 8;
    *((_OWORD *)v40 - 8) = v41;
    v43 = *(v38 - 6);
    *((_OWORD *)v40 - 7) = v42;
    v44 = *(v38 - 5);
    *((_OWORD *)v40 - 6) = v43;
    v45 = *(v38 - 4);
    *((_OWORD *)v40 - 5) = v44;
    v46 = *(v38 - 3);
    *((_OWORD *)v40 - 4) = v45;
    v47 = *(v38 - 2);
    *((_OWORD *)v40 - 3) = v46;
    v48 = *(v38 - 1);
    *((_OWORD *)v40 - 2) = v47;
    *((_OWORD *)v40 - 1) = v48;
    --v39;
  }
  while ( v39 != 0 );
  v49 = 0;
  if ( v24 != 0 )
  {
    v170[0].m128i_i32[0] = 0;
    v166 = 0;
    v50 = 0;
    v167 = 0;
    v168 = 0;
    *(_OWORD *)v169 = 0;
    do
    {
      v51 = (unsigned __int8)v165[v50];
      if ( (_BYTE)v51 != 0 )
        ++*((_DWORD *)&v166 + v51);
      v52 = (unsigned __int8)v165[v50 + 1];
      if ( (_BYTE)v52 != 0 )
        ++*((_DWORD *)&v166 + v52);
      v53 = (unsigned __int8)v165[v50 + 2];
      if ( (_BYTE)v53 != 0 )
        ++*((_DWORD *)&v166 + v53);
      v54 = (unsigned __int8)v165[v50 + 3];
      if ( (_BYTE)v54 != 0 )
        ++*((_DWORD *)&v166 + v54);
      v50 += 4;
    }
    while ( v50 != 256 );
    v170[0].m128i_i32[1] = 2 * v166;
    v170[0].m128i_i32[2] = 2 * (DWORD1(v166) + 2 * v166);
    v170[0].m128i_i32[3] = 2 * (DWORD2(v166) + v170[0].m128i_i32[2]);
    v170[1].m128i_i32[0] = 2 * (HIDWORD(v166) + v170[0].m128i_i32[3]);
    v170[1].m128i_i32[1] = 2 * (v167 + v170[1].m128i_i32[0]);
    v170[1].m128i_i32[2] = 2 * (DWORD1(v167) + v170[1].m128i_i32[1]);
    v170[1].m128i_i32[3] = 2 * (DWORD2(v167) + v170[1].m128i_i32[2]);
    v170[2].m128i_i32[0] = 2 * (HIDWORD(v167) + v170[1].m128i_i32[3]);
    v170[2].m128i_i32[1] = 2 * (v168 + v170[2].m128i_i32[0]);
    v170[2].m128i_i32[2] = 2 * (DWORD1(v168) + v170[2].m128i_i32[1]);
    v170[2].m128i_i32[3] = 2 * (DWORD2(v168) + v170[2].m128i_i32[2]);
    v170[3].m128i_i32[0] = 2 * (HIDWORD(v168) + v170[2].m128i_i32[3]);
    v170[3].m128i_i32[1] = 2 * (v169[0] + v170[3].m128i_i32[0]);
    v170[3].m128i_i32[2] = 2 * (v169[1] + v170[3].m128i_i32[1]);
    v170[3].m128i_i32[3] = 2 * (v169[2] + v170[3].m128i_i32[2]);
    for ( i = 0; i != 256; ++i )
    {
      v56 = (unsigned __int8)v165[i];
      if ( (_BYTE)v56 != 0 )
      {
        v57 = v170[0].m128i_i32[v56];
        v170[0].m128i_i32[v56] = v57 + 1;
      }
      else
      {
        v57 = 0;
      }
      *(_DWORD *)&v165[4 * i + 256] = v57;
    }
    v58 = 0;
    v59 = 0;
    for ( j = 0; j < v24; ++j )
    {
      v61 = (unsigned __int8)v165[(unsigned __int8)v19[j]] - 1;
      for ( k = *(_DWORD *)&v165[4 * (unsigned __int8)v19[j] + 256]; v61 >= 0; --v61 )
      {
        if ( v59 == 0 )
          v11[v58 + 268] = 0;
        if ( ((k >> v61) & 1) != 0 )
          v11[v58 + 268] |= 0x80u >> v59;
        v63 = v58 + 1;
        v64 = v59 + 1;
        if ( v59 != 7 )
          v63 = v58;
        v58 = v63;
        v65 = v59;
        v59 = 0;
        if ( v65 != 7 )
          v59 = v64;
      }
    }
    LOBYTE(v49) = v59 != 0;
    v49 += v58;
  }
  free(v19);
  v66 = v49 + 268;
  v20 = 0;
LABEL_251:
  free(Block);
  if ( v20 != 0 )
  {
    v150 = v20 - 1;
    if ( v150 != 0 )
    {
      v151 = v150 - 1;
      if ( v151 != 0 )
      {
        v152 = v151 - 1;
        if ( v152 != 0 )
        {
          if ( v152 == 2 )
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
      v153 = "ERR trunc";
    }
    else
    {
      v153 = "ERR magic";
    }
    puts(v153);
    return 2;
  }
  if ( v66 != 0 )
  {
    v154 = _acrt_iob_func(1u);
    fwrite(v11, 1u, v66, v154);
  }
  free(v11);
  return 0;
}

