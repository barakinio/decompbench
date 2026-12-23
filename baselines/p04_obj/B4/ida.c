// ---- 0x140001000 sub_140001000 (size=12) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2)
{
  return **(_QWORD **)(a1 + 16) * a2;
}

// ---- 0x140001010 _guard_check_icall_nop (size=3) ----
void guard_check_icall_nop()
{
  ;
}

// ---- 0x140001020 sub_140001020 (size=42) ----
void __fastcall sub_140001020(void **a1)
{
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001050 sub_140001050 (size=11) ----
__int64 __fastcall sub_140001050(__int64 a1, __int64 a2)
{
  return a2 + **(_QWORD **)(a1 + 16);
}

// ---- 0x140001060 sub_140001060 (size=11) ----
__int64 __fastcall sub_140001060(__int64 a1, __int64 a2)
{
  __int64 v2; // rax

  v2 = *(_QWORD *)(a1 + 16);
  *(_QWORD *)v2 += a2;
  return *(_QWORD *)v2;
}

// ---- 0x140001070 sub_140001070 (size=12) ----
_QWORD *__fastcall sub_140001070(__int64 a1)
{
  _QWORD *result; // rax

  result = *(_QWORD **)(a1 + 16);
  *result = 0;
  return result;
}

// ---- 0x140001080 sub_140001080 (size=80) ----
__int64 __fastcall sub_140001080(__int64 a1, __int64 a2)
{
  _QWORD *v2; // rbx
  __int64 v4; // rdi

  v2 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 8LL))(*v2);
  return v4 + (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v2[1] + 8LL))(v2[1], a2);
}

// ---- 0x1400010D0 sub_1400010D0 (size=49) ----
__int64 __fastcall sub_1400010D0(__int64 a1)
{
  _QWORD *v1; // rbx

  v1 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v1 + 16LL))(*v1);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v1[1] + 16LL))(v1[1]);
}

// ---- 0x140001110 sub_140001110 (size=190) ----
void __fastcall sub_140001110(void **a1, __int64 a2)
{
  _QWORD *v2; // rsi
  _DWORD *v5; // rcx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _DWORD *v9; // rcx
  int v10; // eax
  int v11; // eax
  int v12; // eax

  v2 = a1[2];
  v5 = (_DWORD *)*v2;
  if ( *v2 != 0 )
  {
    v6 = v5[2];
    if ( v6 != 0 )
    {
      v7 = v6 - 1;
      v5[2] = v7;
      if ( v7 == 0 )
      {
        if ( a2 != 0 )
        {
          v8 = *(_DWORD *)(a2 + 512);
          if ( v8 != 0 )
            *(_DWORD *)(a2 + 512) = v8 - 1;
        }
        (*(void (__fastcall **)(_DWORD *))(*(_QWORD *)v5 + 24LL))(v5);
      }
    }
  }
  v9 = (_DWORD *)v2[1];
  if ( v9 != nullptr )
  {
    v10 = v9[2];
    if ( v10 != 0 )
    {
      v11 = v10 - 1;
      v9[2] = v11;
      if ( v11 == 0 )
      {
        if ( a2 != 0 )
        {
          v12 = *(_DWORD *)(a2 + 512);
          if ( v12 != 0 )
            *(_DWORD *)(a2 + 512) = v12 - 1;
        }
        (*(void (__fastcall **)(_DWORD *, __int64))(*(_QWORD *)v9 + 24LL))(v9, a2);
      }
    }
  }
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001240 main (size=3723) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r13
  unsigned __int64 v5; // r12
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  _OWORD *v9; // rax
  unsigned __int64 v10; // r14
  int v11; // r15d
  char *v12; // rdi
  __int64 i; // rcx
  unsigned __int64 v14; // rsi
  const char *v15; // rbx
  char *v16; // rax
  size_t v18; // rax
  __int64 v19; // rax
  char v20; // al
  __int64 v21; // rcx
  char v22; // al
  char *v23; // rdi
  __int64 v24; // rcx
  char v25; // al
  __int64 v26; // rcx
  char v27; // al
  char *v28; // rbx
  __int64 v29; // rsi
  const char **v30; // rax
  const char **v31; // rdi
  const char ***v32; // rbx
  const char **v33; // rax
  __int64 v34; // rcx
  char v35; // al
  const char **v36; // rax
  __int64 v37; // rcx
  char v38; // al
  char *v39; // rbx
  unsigned __int64 v40; // rdi
  char *v41; // rbx
  unsigned __int64 v42; // rsi
  char *v43; // rdi
  char *v44; // rsi
  const char **v45; // rax
  const char **v46; // r14
  bool v47; // zf
  int v48; // eax
  int v49; // eax
  int v50; // eax
  int v51; // eax
  int v52; // edx
  int v53; // eax
  int v54; // eax
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  unsigned __int64 v58; // rdi
  char *v59; // rbx
  __int64 v60; // rsi
  __int64 v61; // rcx
  __int64 v62; // rax
  __int64 v63; // rcx
  char v64; // al
  char *v65; // rbx
  unsigned __int64 v66; // rdi
  __int64 v67; // rcx
  __int64 v68; // rcx
  char v69; // al
  char *v70; // rbx
  unsigned __int64 v71; // rdi
  __int64 v72; // r9
  __int64 v73; // rcx
  char v74; // al
  char *v75; // rbx
  unsigned __int64 v76; // rdi
  _DWORD *v77; // rcx
  int v78; // eax
  _BOOL8 v79; // rbx
  int v80; // eax
  __int64 v81; // rcx
  char v82; // al
  int v83; // r8d
  const char *v84; // rcx
  char *Block; // [rsp+20h] [rbp-E0h]
  __int64 v86; // [rsp+28h] [rbp-D8h]
  __int64 v87; // [rsp+30h] [rbp-D0h]
  char *v88; // [rsp+38h] [rbp-C8h]
  char *String; // [rsp+40h] [rbp-C0h]
  char *v90; // [rsp+48h] [rbp-B8h]
  char *EndPtr[2]; // [rsp+70h] [rbp-90h] BYREF
  _QWORD v92[64]; // [rsp+80h] [rbp-80h] BYREF
  int v93; // [rsp+280h] [rbp+180h]

  v3 = 4096;
  v4 = (char *)malloc(0x1000u);
  if ( v4 != nullptr )
  {
    v5 = 0;
    do
    {
      if ( v5 == v3 )
      {
        v3 *= 2LL;
        v6 = (char *)realloc(v4, v3);
        if ( v6 == nullptr )
        {
          free(v4);
          goto LABEL_15;
        }
        v4 = v6;
      }
      v7 = _acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = v92;
    v10 = 0;
    v86 = 0;
    v11 = 0;
    v12 = v4;
    Block = v4;
    for ( i = 4; i != 0; --i )
    {
      *v9 = 0;
      v9[1] = 0;
      v9[2] = 0;
      v9[3] = 0;
      v9[4] = 0;
      v9[5] = 0;
      v9[6] = 0;
      v9[7] = 0;
      v9 += 8;
    }
    v93 = 0;
    if ( v5 != 0 )
    {
      while ( 1 )
      {
        v14 = 0;
        v15 = &v12[v10];
        if ( v10 < v5 )
        {
          while ( 1 )
          {
            v16 = &v4[v10];
            v86 = ++v10;
            if ( *v16 == 10 )
              break;
            if ( v10 >= v5 )
              goto LABEL_17;
          }
          *v16 = 0;
          v86 = v10;
          Block = v12;
        }
LABEL_17:
        v18 = strlen(v15);
        if ( v18 != 0 && v15[v18 - 1] == 13 )
          v15[v18 - 1] = 0;
        v19 = 0;
        if ( *v15 != 0 )
        {
          do
          {
            if ( v15[v19] == 13 )
              v15[v19] = 0;
            ++v19;
          }
          while ( v15[v19] != 0 );
        }
        if ( *v15 != 0 )
        {
          do
          {
            if ( v14 >= 8 )
              break;
            while ( 1 )
            {
              v20 = *v15;
              if ( *v15 != 32 && v20 != 9 )
                break;
              ++v15;
            }
            if ( v20 == 0 )
              break;
            *(&v87 + v14++) = (__int64)v15;
            do
            {
              if ( v20 == 32 )
                break;
              if ( v20 == 9 )
                break;
              v20 = *++v15;
            }
            while ( v20 != 0 );
            if ( *v15 == 0 )
              break;
            *v15++ = 0;
          }
          while ( *v15 != 0 );
          if ( v14 != 0 )
            break;
        }
LABEL_308:
        if ( v10 >= v5 )
          goto LABEL_313;
      }
      v21 = 0;
      do
      {
        v22 = *(_BYTE *)(v87 + v21++);
        if ( v22 != aNew[v21 - 1] )
        {
          v55 = 0;
          do
          {
            v56 = *(_BYTE *)(v87 + v55++);
            if ( v56 != aStep[v55 - 1] )
            {
              v63 = 0;
              do
              {
                v64 = *(_BYTE *)(v87 + v63++);
                if ( v64 != aReset[v63 - 1] )
                {
                  v68 = 0;
                  do
                  {
                    v69 = *(_BYTE *)(v87 + v68++);
                    if ( v69 != aInfo[v68 - 1] )
                    {
                      v73 = 0;
                      do
                      {
                        v74 = *(_BYTE *)(v87 + v73++);
                        if ( v74 != aRelease[v73 - 1] )
                        {
                          v81 = 0;
                          while ( 1 )
                          {
                            v82 = *(_BYTE *)(v87 + v81++);
                            if ( v82 != aStats[v81 - 1] )
                              goto LABEL_311;
                            if ( v81 == 6 )
                            {
                              if ( v14 != 1 )
                                goto LABEL_311;
                              v83 = v92[0] != 0;
                              if ( v92[1] != 0 )
                                ++v83;
                              if ( v92[2] != 0 )
                                ++v83;
                              if ( v92[3] != 0 )
                                ++v83;
                              if ( v92[4] != 0 )
                                ++v83;
                              if ( v92[5] != 0 )
                                ++v83;
                              if ( v92[6] != 0 )
                                ++v83;
                              if ( v92[7] != 0 )
                                ++v83;
                              if ( v92[8] != 0 )
                                ++v83;
                              if ( v92[9] != 0 )
                                ++v83;
                              if ( v92[10] != 0 )
                                ++v83;
                              if ( v92[11] != 0 )
                                ++v83;
                              if ( v92[12] != 0 )
                                ++v83;
                              if ( v92[13] != 0 )
                                ++v83;
                              if ( v92[14] != 0 )
                                ++v83;
                              if ( v92[15] != 0 )
                                ++v83;
                              if ( v92[16] != 0 )
                                ++v83;
                              if ( v92[17] != 0 )
                                ++v83;
                              if ( v92[18] != 0 )
                                ++v83;
                              if ( v92[19] != 0 )
                                ++v83;
                              if ( v92[20] != 0 )
                                ++v83;
                              if ( v92[21] != 0 )
                                ++v83;
                              if ( v92[22] != 0 )
                                ++v83;
                              if ( v92[23] != 0 )
                                ++v83;
                              if ( v92[24] != 0 )
                                ++v83;
                              if ( v92[25] != 0 )
                                ++v83;
                              if ( v92[26] != 0 )
                                ++v83;
                              if ( v92[27] != 0 )
                                ++v83;
                              if ( v92[28] != 0 )
                                ++v83;
                              if ( v92[29] != 0 )
                                ++v83;
                              if ( v92[30] != 0 )
                                ++v83;
                              if ( v92[31] != 0 )
                                ++v83;
                              if ( v92[32] != 0 )
                                ++v83;
                              if ( v92[33] != 0 )
                                ++v83;
                              if ( v92[34] != 0 )
                                ++v83;
                              if ( v92[35] != 0 )
                                ++v83;
                              if ( v92[36] != 0 )
                                ++v83;
                              if ( v92[37] != 0 )
                                ++v83;
                              if ( v92[38] != 0 )
                                ++v83;
                              if ( v92[39] != 0 )
                                ++v83;
                              if ( v92[40] != 0 )
                                ++v83;
                              if ( v92[41] != 0 )
                                ++v83;
                              if ( v92[42] != 0 )
                                ++v83;
                              if ( v92[43] != 0 )
                                ++v83;
                              if ( v92[44] != 0 )
                                ++v83;
                              if ( v92[45] != 0 )
                                ++v83;
                              if ( v92[46] != 0 )
                                ++v83;
                              if ( v92[47] != 0 )
                                ++v83;
                              if ( v92[48] != 0 )
                                ++v83;
                              if ( v92[49] != 0 )
                                ++v83;
                              if ( v92[50] != 0 )
                                ++v83;
                              if ( v92[51] != 0 )
                                ++v83;
                              if ( v92[52] != 0 )
                                ++v83;
                              if ( v92[53] != 0 )
                                ++v83;
                              if ( v92[54] != 0 )
                                ++v83;
                              if ( v92[55] != 0 )
                                ++v83;
                              if ( v92[56] != 0 )
                                ++v83;
                              if ( v92[57] != 0 )
                                ++v83;
                              if ( v92[58] != 0 )
                                ++v83;
                              if ( v92[59] != 0 )
                                ++v83;
                              if ( v92[60] != 0 )
                                ++v83;
                              if ( v92[61] != 0 )
                                ++v83;
                              if ( v92[62] != 0 )
                                ++v83;
                              if ( v92[63] != 0 )
                                ++v83;
                              sub_1400011E0("stats live=%u slots=%d\n", v93, v83);
                              goto LABEL_308;
                            }
                          }
                        }
                      }
                      while ( v73 != 8 );
                      if ( v14 != 2 )
                        goto LABEL_311;
                      v75 = v88;
                      EndPtr[0] = nullptr;
                      if ( v88 == nullptr )
                        goto LABEL_311;
                      if ( *v88 == 0 )
                        goto LABEL_311;
                      *errno() = 0;
                      v76 = strtoll(v75, EndPtr, 10);
                      if ( *errno() == 34 || EndPtr[0] == v75 || *EndPtr[0] != 0 )
                        goto LABEL_311;
                      if ( v76 > 0x3F )
                        goto LABEL_310;
                      v77 = (_DWORD *)v92[v76];
                      if ( v77 == nullptr )
                        goto LABEL_310;
                      v92[v76] = 0;
                      v78 = v77[2];
                      v79 = v78 == 1;
                      if ( v78 != 0 )
                      {
                        v80 = v78 - 1;
                        v77[2] = v80;
                        if ( v80 == 0 )
                        {
                          if ( v93 != 0 )
                            --v93;
                          (*(void (__fastcall **)(_DWORD *, _QWORD *))(*(_QWORD *)v77 + 24LL))(v77, v92);
                        }
                      }
                      sub_1400011E0("release %lld freed=%d live=%u\n", v76, v79, v93);
                      v12 = Block;
                      goto LABEL_308;
                    }
                  }
                  while ( v68 != 5 );
                  if ( v14 != 2 )
                    goto LABEL_311;
                  v70 = v88;
                  EndPtr[0] = nullptr;
                  if ( v88 == nullptr )
                    goto LABEL_311;
                  if ( *v88 == 0 )
                    goto LABEL_311;
                  *errno() = 0;
                  v71 = strtoll(v70, EndPtr, 10);
                  if ( *errno() == 34 || EndPtr[0] == v70 || *EndPtr[0] != 0 )
                    goto LABEL_311;
                  if ( v71 <= 0x3F )
                  {
                    v72 = v92[v71];
                    if ( v72 != 0 )
                    {
                      sub_1400011E0("%lld %s refs=%u\n", v71, **(const char ***)v72, *(_DWORD *)(v72 + 8));
                      v12 = Block;
                      goto LABEL_308;
                    }
                  }
                  goto LABEL_310;
                }
              }
              while ( v63 != 6 );
              if ( v14 != 2 )
                goto LABEL_311;
              v65 = v88;
              EndPtr[0] = nullptr;
              if ( v88 == nullptr )
                goto LABEL_311;
              if ( *v88 == 0 )
                goto LABEL_311;
              *errno() = 0;
              v66 = strtoll(v65, EndPtr, 10);
              if ( *errno() == 34 || EndPtr[0] == v65 || *EndPtr[0] != 0 )
                goto LABEL_311;
              if ( v66 <= 0x3F )
              {
                v67 = v92[v66];
                if ( v67 != 0 )
                {
                  (*(void (__fastcall **)(__int64))(*(_QWORD *)v67 + 16LL))(v67);
                  sub_1400011E0("%lld reset\n", v66);
                  v12 = Block;
                  goto LABEL_308;
                }
              }
LABEL_310:
              v84 = "ERR handle";
              goto LABEL_312;
            }
          }
          while ( v55 != 5 );
          if ( v14 == 3 )
          {
            v57 = v88;
            EndPtr[0] = nullptr;
            if ( v88 != nullptr && *v88 != 0 )
            {
              *errno() = 0;
              v58 = strtoll(v57, EndPtr, 10);
              if ( *errno() != 34 && EndPtr[0] != v57 && *EndPtr[0] == 0 )
              {
                v59 = String;
                EndPtr[0] = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *errno() = 0;
                  v60 = strtoll(v59, EndPtr, 10);
                  if ( *errno() != 34 && EndPtr[0] != v59 && *EndPtr[0] == 0 )
                  {
                    if ( v58 <= 0x3F )
                    {
                      v61 = v92[v58];
                      if ( v61 != 0 )
                      {
                        v62 = (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v61 + 8LL))(v61, v60);
                        sub_1400011E0("%lld step %lld\n", v58, v62);
                        v12 = Block;
                        goto LABEL_308;
                      }
                    }
                    goto LABEL_310;
                  }
                }
              }
            }
          }
          goto LABEL_311;
        }
      }
      while ( v21 != 4 );
      if ( v14 >= 2 )
      {
        v23 = v88;
        v24 = 0;
        do
        {
          v25 = v88[v24++];
          if ( v25 != aScale[v24 - 1] )
          {
            v26 = 0;
            while ( 1 )
            {
              v27 = v88[v26++];
              if ( v27 != aOffset[v26 - 1] )
                break;
              if ( v26 == 7 )
                goto LABEL_48;
            }
            v34 = 0;
            do
            {
              v35 = v88[v34++];
              if ( v35 != aAccum[v34 - 1] )
              {
                v37 = 0;
                while ( 1 )
                {
                  v38 = v88[v37++];
                  if ( v38 != aMix[v37 - 1] )
                    goto LABEL_311;
                  if ( v37 == 4 )
                  {
                    if ( v14 != 4 )
                      goto LABEL_311;
                    v39 = String;
                    EndPtr[0] = nullptr;
                    if ( String == nullptr )
                      goto LABEL_311;
                    if ( *String == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v40 = strtoll(v39, EndPtr, 10);
                    if ( *errno() == 34 )
                      goto LABEL_311;
                    if ( EndPtr[0] == v39 )
                      goto LABEL_311;
                    if ( *EndPtr[0] != 0 )
                      goto LABEL_311;
                    v41 = v90;
                    EndPtr[0] = nullptr;
                    if ( v90 == nullptr )
                      goto LABEL_311;
                    if ( *v90 == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v42 = strtoll(v41, EndPtr, 10);
                    if ( *errno() == 34 || EndPtr[0] == v41 || *EndPtr[0] != 0 )
                      goto LABEL_311;
                    if ( v40 > 0x3F )
                      goto LABEL_310;
                    if ( v42 > 0x3F )
                      goto LABEL_310;
                    v43 = (char *)v92[v40];
                    if ( v43 == nullptr )
                      goto LABEL_310;
                    v44 = (char *)v92[v42];
                    if ( v44 == nullptr )
                      goto LABEL_310;
                    v45 = (const char **)malloc(0x10u);
                    v46 = v45;
                    if ( v45 != nullptr )
                    {
                      *v45 = v43;
                      v45[1] = v44;
                      qword_140005118 = (__int64)"mix";
                      qword_140005120 = (__int64)sub_140001080;
                      qword_140005128 = (__int64)sub_1400010D0;
                      qword_140005130 = (__int64)sub_140001110;
                      v47 = (*((_DWORD *)v43 + 2))++ == -1;
                      if ( v47 )
                        *((_DWORD *)v43 + 2) = 1;
                      v47 = (*((_DWORD *)v44 + 2))++ == -1;
                      if ( v47 )
                        *((_DWORD *)v44 + 2) = 1;
                      v32 = (const char ***)malloc(0x18u);
                      if ( v32 != nullptr )
                      {
                        *((_DWORD *)v32 + 2) = 1;
                        *v32 = (const char **)&qword_140005118;
                        v32[2] = v46;
                      }
                      else
                      {
                        v48 = *((_DWORD *)v43 + 2);
                        if ( v48 != 0 )
                        {
                          v49 = v48 - 1;
                          *((_DWORD *)v43 + 2) = v49;
                          if ( v49 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v43 + 24LL))(v43, 0);
                        }
                        v50 = *((_DWORD *)v44 + 2);
                        if ( v50 != 0 )
                        {
                          v51 = v50 - 1;
                          *((_DWORD *)v44 + 2) = v51;
                          if ( v51 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v44 + 24LL))(v44, 0);
                        }
                        free(v46);
                      }
                    }
                    else
                    {
                      v32 = nullptr;
                    }
                    v10 = v86;
                    goto LABEL_107;
                  }
                }
              }
            }
            while ( v34 != 6 );
            if ( v14 != 2 )
              goto LABEL_311;
            v36 = (const char **)malloc(8u);
            v31 = v36;
            if ( v36 == nullptr )
            {
              v32 = nullptr;
              goto LABEL_107;
            }
            *v36 = nullptr;
            qword_140005138 = (__int64)"accum";
            qword_140005140 = (__int64)sub_140001060;
            qword_140005148 = (__int64)sub_140001070;
            qword_140005150 = (__int64)sub_140001020;
            v32 = (const char ***)malloc(0x18u);
            if ( v32 != nullptr )
            {
              *((_DWORD *)v32 + 2) = 1;
              *v32 = (const char **)&qword_140005138;
              v32[2] = v31;
              goto LABEL_107;
            }
            goto LABEL_71;
          }
        }
        while ( v24 != 6 );
LABEL_48:
        if ( v14 != 3 )
          goto LABEL_311;
        v28 = String;
        EndPtr[0] = nullptr;
        if ( String == nullptr )
          goto LABEL_311;
        if ( *String == 0 )
          goto LABEL_311;
        *errno() = 0;
        v29 = strtoll(v28, EndPtr, 10);
        if ( *errno() == 34 || EndPtr[0] == v28 || *EndPtr[0] != 0 )
          goto LABEL_311;
        if ( *v23 == 115 )
        {
          v30 = (const char **)malloc(8u);
          v31 = v30;
          if ( v30 == nullptr )
          {
            v32 = nullptr;
            goto LABEL_107;
          }
          *v30 = (const char *)v29;
          qword_1400050F8 = (__int64)"scale";
          qword_140005100 = (__int64)sub_140001000;
          qword_140005108 = (__int64)guard_check_icall_nop;
          qword_140005110 = (__int64)sub_140001020;
          v32 = (const char ***)malloc(0x18u);
          if ( v32 != nullptr )
          {
            *((_DWORD *)v32 + 2) = 1;
            *v32 = (const char **)&qword_1400050F8;
            v32[2] = v31;
            goto LABEL_107;
          }
        }
        else
        {
          v33 = (const char **)malloc(8u);
          v31 = v33;
          if ( v33 == nullptr )
          {
            v32 = nullptr;
            goto LABEL_107;
          }
          *v33 = (const char *)v29;
          qword_140005158 = (__int64)"offset";
          qword_140005160 = (__int64)sub_140001050;
          qword_140005168 = (__int64)guard_check_icall_nop;
          qword_140005170 = (__int64)sub_140001020;
          v32 = (const char ***)malloc(0x18u);
          if ( v32 != nullptr )
          {
            *((_DWORD *)v32 + 2) = 1;
            *v32 = (const char **)&qword_140005158;
            v32[2] = v31;
            goto LABEL_107;
          }
        }
LABEL_71:
        free(v31);
LABEL_107:
        if ( v32 != nullptr )
        {
          v52 = 0;
          while ( v92[v52] != 0 )
          {
            if ( ++v52 >= 64 )
              goto LABEL_111;
          }
          if ( v52 >= 0 )
          {
            v92[v52] = v32;
            ++v93;
            sub_1400011E0("new %d %s\n", v52, **v32);
            v12 = Block;
            goto LABEL_308;
          }
LABEL_111:
          v53 = *((_DWORD *)v32 + 2);
          if ( v53 != 0 )
          {
            v54 = v53 - 1;
            *((_DWORD *)v32 + 2) = v54;
            if ( v54 == 0 )
            {
              if ( v93 != 0 )
                --v93;
              ((void (__fastcall *)(const char ***, _QWORD *))(*v32)[3])(v32, v92);
            }
          }
        }
        puts("ERR mem");
        v11 = 5;
        goto LABEL_313;
      }
LABEL_311:
      v84 = "ERR cmd";
LABEL_312:
      puts(v84);
      v11 = 2;
    }
LABEL_313:
    free(Block);
    return v11;
  }
  else
  {
LABEL_15:
    puts("ERR mem");
    return 3;
  }
}

