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

// ---- 0x140001080 sub_140001080 (size=67) ----
__int64 __fastcall sub_140001080(__int64 a1, __int64 a2)
{
  _QWORD *v2; // rbx
  __int64 v4; // rdi

  v2 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 8LL))(*v2);
  return v4 + (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v2[1] + 8LL))(v2[1], a2);
}

// ---- 0x1400010D0 sub_1400010D0 (size=35) ----
__int64 __fastcall sub_1400010D0(__int64 a1)
{
  _QWORD *v1; // rbx

  v1 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v1 + 16LL))(*v1);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v1[1] + 16LL))(v1[1]);
}

// ---- 0x140001100 sub_140001100 (size=176) ----
void __fastcall sub_140001100(void **a1, __int64 a2)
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

// ---- 0x140001220 main (size=3711) ----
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
  bool v17; // zf
  size_t v19; // rax
  __int64 v20; // rax
  char v21; // al
  __int64 v22; // rcx
  char v23; // al
  char *v24; // rdi
  __int64 v25; // rcx
  char v26; // al
  __int64 v27; // rcx
  char v28; // al
  char *v29; // rbx
  __int64 v30; // rsi
  const char **v31; // rax
  const char **v32; // rdi
  const char ***v33; // rbx
  const char **v34; // rax
  __int64 v35; // rcx
  char v36; // al
  const char **v37; // rax
  __int64 v38; // rcx
  char v39; // al
  char *v40; // rbx
  unsigned __int64 v41; // rdi
  char *v42; // rbx
  unsigned __int64 v43; // rsi
  char *v44; // rdi
  char *v45; // rsi
  const char **v46; // rax
  const char **v47; // r14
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
  __int64 v85; // [rsp+20h] [rbp-E0h]
  char *v86; // [rsp+28h] [rbp-D8h]
  char *String; // [rsp+30h] [rbp-D0h]
  char *v88; // [rsp+38h] [rbp-C8h]
  _QWORD v89[64]; // [rsp+60h] [rbp-A0h] BYREF
  int v90; // [rsp+260h] [rbp+160h]
  char *EndPtr; // [rsp+2B0h] [rbp+1B0h] BYREF
  void *Block; // [rsp+2B8h] [rbp+1B8h]
  unsigned __int64 v93; // [rsp+2C0h] [rbp+1C0h]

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
    v9 = v89;
    v10 = 0;
    v93 = 0;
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
    v90 = 0;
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
            v16 = &v4[v10++];
            v17 = *v16 == 10;
            v93 = v10;
            if ( v17 )
              break;
            if ( v10 >= v5 )
              goto LABEL_17;
          }
          *v16 = 0;
          v93 = v10;
          Block = v12;
        }
LABEL_17:
        v19 = strlen(v15);
        if ( v19 != 0 && v15[v19 - 1] == 13 )
          v15[v19 - 1] = 0;
        v20 = 0;
        if ( *v15 != 0 )
        {
          do
          {
            if ( v15[v20] == 13 )
              v15[v20] = 0;
            ++v20;
          }
          while ( v15[v20] != 0 );
        }
        if ( *v15 != 0 )
        {
          do
          {
            if ( v14 >= 8 )
              break;
            while ( 1 )
            {
              v21 = *v15;
              if ( *v15 != 32 && v21 != 9 )
                break;
              ++v15;
            }
            if ( v21 == 0 )
              break;
            *(&v85 + v14++) = (__int64)v15;
            do
            {
              if ( v21 == 32 )
                break;
              if ( v21 == 9 )
                break;
              v21 = *++v15;
            }
            while ( v21 != 0 );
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
      v22 = 0;
      do
      {
        v23 = *(_BYTE *)(v85 + v22++);
        if ( v23 != aNew[v22 - 1] )
        {
          v55 = 0;
          do
          {
            v56 = *(_BYTE *)(v85 + v55++);
            if ( v56 != aStep[v55 - 1] )
            {
              v63 = 0;
              do
              {
                v64 = *(_BYTE *)(v85 + v63++);
                if ( v64 != aReset[v63 - 1] )
                {
                  v68 = 0;
                  do
                  {
                    v69 = *(_BYTE *)(v85 + v68++);
                    if ( v69 != aInfo[v68 - 1] )
                    {
                      v73 = 0;
                      do
                      {
                        v74 = *(_BYTE *)(v85 + v73++);
                        if ( v74 != aRelease[v73 - 1] )
                        {
                          v81 = 0;
                          while ( 1 )
                          {
                            v82 = *(_BYTE *)(v85 + v81++);
                            if ( v82 != aStats[v81 - 1] )
                              goto LABEL_311;
                            if ( v81 == 6 )
                            {
                              if ( v14 != 1 )
                                goto LABEL_311;
                              v83 = v89[0] != 0;
                              if ( v89[1] != 0 )
                                ++v83;
                              if ( v89[2] != 0 )
                                ++v83;
                              if ( v89[3] != 0 )
                                ++v83;
                              if ( v89[4] != 0 )
                                ++v83;
                              if ( v89[5] != 0 )
                                ++v83;
                              if ( v89[6] != 0 )
                                ++v83;
                              if ( v89[7] != 0 )
                                ++v83;
                              if ( v89[8] != 0 )
                                ++v83;
                              if ( v89[9] != 0 )
                                ++v83;
                              if ( v89[10] != 0 )
                                ++v83;
                              if ( v89[11] != 0 )
                                ++v83;
                              if ( v89[12] != 0 )
                                ++v83;
                              if ( v89[13] != 0 )
                                ++v83;
                              if ( v89[14] != 0 )
                                ++v83;
                              if ( v89[15] != 0 )
                                ++v83;
                              if ( v89[16] != 0 )
                                ++v83;
                              if ( v89[17] != 0 )
                                ++v83;
                              if ( v89[18] != 0 )
                                ++v83;
                              if ( v89[19] != 0 )
                                ++v83;
                              if ( v89[20] != 0 )
                                ++v83;
                              if ( v89[21] != 0 )
                                ++v83;
                              if ( v89[22] != 0 )
                                ++v83;
                              if ( v89[23] != 0 )
                                ++v83;
                              if ( v89[24] != 0 )
                                ++v83;
                              if ( v89[25] != 0 )
                                ++v83;
                              if ( v89[26] != 0 )
                                ++v83;
                              if ( v89[27] != 0 )
                                ++v83;
                              if ( v89[28] != 0 )
                                ++v83;
                              if ( v89[29] != 0 )
                                ++v83;
                              if ( v89[30] != 0 )
                                ++v83;
                              if ( v89[31] != 0 )
                                ++v83;
                              if ( v89[32] != 0 )
                                ++v83;
                              if ( v89[33] != 0 )
                                ++v83;
                              if ( v89[34] != 0 )
                                ++v83;
                              if ( v89[35] != 0 )
                                ++v83;
                              if ( v89[36] != 0 )
                                ++v83;
                              if ( v89[37] != 0 )
                                ++v83;
                              if ( v89[38] != 0 )
                                ++v83;
                              if ( v89[39] != 0 )
                                ++v83;
                              if ( v89[40] != 0 )
                                ++v83;
                              if ( v89[41] != 0 )
                                ++v83;
                              if ( v89[42] != 0 )
                                ++v83;
                              if ( v89[43] != 0 )
                                ++v83;
                              if ( v89[44] != 0 )
                                ++v83;
                              if ( v89[45] != 0 )
                                ++v83;
                              if ( v89[46] != 0 )
                                ++v83;
                              if ( v89[47] != 0 )
                                ++v83;
                              if ( v89[48] != 0 )
                                ++v83;
                              if ( v89[49] != 0 )
                                ++v83;
                              if ( v89[50] != 0 )
                                ++v83;
                              if ( v89[51] != 0 )
                                ++v83;
                              if ( v89[52] != 0 )
                                ++v83;
                              if ( v89[53] != 0 )
                                ++v83;
                              if ( v89[54] != 0 )
                                ++v83;
                              if ( v89[55] != 0 )
                                ++v83;
                              if ( v89[56] != 0 )
                                ++v83;
                              if ( v89[57] != 0 )
                                ++v83;
                              if ( v89[58] != 0 )
                                ++v83;
                              if ( v89[59] != 0 )
                                ++v83;
                              if ( v89[60] != 0 )
                                ++v83;
                              if ( v89[61] != 0 )
                                ++v83;
                              if ( v89[62] != 0 )
                                ++v83;
                              if ( v89[63] != 0 )
                                ++v83;
                              sub_1400011C0("stats live=%u slots=%d\n", v90, v83);
                              goto LABEL_308;
                            }
                          }
                        }
                      }
                      while ( v73 != 8 );
                      if ( v14 != 2 )
                        goto LABEL_311;
                      v75 = v86;
                      EndPtr = nullptr;
                      if ( v86 == nullptr )
                        goto LABEL_311;
                      if ( *v86 == 0 )
                        goto LABEL_311;
                      *errno() = 0;
                      v76 = strtoll(v75, &EndPtr, 10);
                      if ( *errno() == 34 || EndPtr == v75 || *EndPtr != 0 )
                        goto LABEL_311;
                      if ( v76 > 0x3F )
                        goto LABEL_310;
                      v77 = (_DWORD *)v89[v76];
                      if ( v77 == nullptr )
                        goto LABEL_310;
                      v89[v76] = 0;
                      v78 = v77[2];
                      v79 = v78 == 1;
                      if ( v78 != 0 )
                      {
                        v80 = v78 - 1;
                        v77[2] = v80;
                        if ( v80 == 0 )
                        {
                          if ( v90 != 0 )
                            --v90;
                          (*(void (__fastcall **)(_DWORD *, _QWORD *))(*(_QWORD *)v77 + 24LL))(v77, v89);
                        }
                      }
                      sub_1400011C0("release %lld freed=%d live=%u\n", v76, v79, v90);
                      v12 = (char *)Block;
                      goto LABEL_308;
                    }
                  }
                  while ( v68 != 5 );
                  if ( v14 != 2 )
                    goto LABEL_311;
                  v70 = v86;
                  EndPtr = nullptr;
                  if ( v86 == nullptr )
                    goto LABEL_311;
                  if ( *v86 == 0 )
                    goto LABEL_311;
                  *errno() = 0;
                  v71 = strtoll(v70, &EndPtr, 10);
                  if ( *errno() == 34 || EndPtr == v70 || *EndPtr != 0 )
                    goto LABEL_311;
                  if ( v71 <= 0x3F )
                  {
                    v72 = v89[v71];
                    if ( v72 != 0 )
                    {
                      sub_1400011C0("%lld %s refs=%u\n", v71, **(const char ***)v72, *(_DWORD *)(v72 + 8));
                      v12 = (char *)Block;
                      goto LABEL_308;
                    }
                  }
                  goto LABEL_310;
                }
              }
              while ( v63 != 6 );
              if ( v14 != 2 )
                goto LABEL_311;
              v65 = v86;
              EndPtr = nullptr;
              if ( v86 == nullptr )
                goto LABEL_311;
              if ( *v86 == 0 )
                goto LABEL_311;
              *errno() = 0;
              v66 = strtoll(v65, &EndPtr, 10);
              if ( *errno() == 34 || EndPtr == v65 || *EndPtr != 0 )
                goto LABEL_311;
              if ( v66 <= 0x3F )
              {
                v67 = v89[v66];
                if ( v67 != 0 )
                {
                  (*(void (__fastcall **)(__int64))(*(_QWORD *)v67 + 16LL))(v67);
                  sub_1400011C0("%lld reset\n", v66);
                  v12 = (char *)Block;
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
            v57 = v86;
            EndPtr = nullptr;
            if ( v86 != nullptr && *v86 != 0 )
            {
              *errno() = 0;
              v58 = strtoll(v57, &EndPtr, 10);
              if ( *errno() != 34 && EndPtr != v57 && *EndPtr == 0 )
              {
                v59 = String;
                EndPtr = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *errno() = 0;
                  v60 = strtoll(v59, &EndPtr, 10);
                  if ( *errno() != 34 && EndPtr != v59 && *EndPtr == 0 )
                  {
                    if ( v58 <= 0x3F )
                    {
                      v61 = v89[v58];
                      if ( v61 != 0 )
                      {
                        v62 = (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v61 + 8LL))(v61, v60);
                        sub_1400011C0("%lld step %lld\n", v58, v62);
                        v12 = (char *)Block;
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
      while ( v22 != 4 );
      if ( v14 >= 2 )
      {
        v24 = v86;
        v25 = 0;
        do
        {
          v26 = v86[v25++];
          if ( v26 != aScale[v25 - 1] )
          {
            v27 = 0;
            while ( 1 )
            {
              v28 = v86[v27++];
              if ( v28 != aOffset[v27 - 1] )
                break;
              if ( v27 == 7 )
                goto LABEL_48;
            }
            v35 = 0;
            do
            {
              v36 = v86[v35++];
              if ( v36 != aAccum[v35 - 1] )
              {
                v38 = 0;
                while ( 1 )
                {
                  v39 = v86[v38++];
                  if ( v39 != aMix[v38 - 1] )
                    goto LABEL_311;
                  if ( v38 == 4 )
                  {
                    if ( v14 != 4 )
                      goto LABEL_311;
                    v40 = String;
                    EndPtr = nullptr;
                    if ( String == nullptr )
                      goto LABEL_311;
                    if ( *String == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v41 = strtoll(v40, &EndPtr, 10);
                    if ( *errno() == 34 )
                      goto LABEL_311;
                    if ( EndPtr == v40 )
                      goto LABEL_311;
                    if ( *EndPtr != 0 )
                      goto LABEL_311;
                    v42 = v88;
                    EndPtr = nullptr;
                    if ( v88 == nullptr )
                      goto LABEL_311;
                    if ( *v88 == 0 )
                      goto LABEL_311;
                    *errno() = 0;
                    v43 = strtoll(v42, &EndPtr, 10);
                    if ( *errno() == 34 || EndPtr == v42 || *EndPtr != 0 )
                      goto LABEL_311;
                    if ( v41 > 0x3F )
                      goto LABEL_310;
                    if ( v43 > 0x3F )
                      goto LABEL_310;
                    v44 = (char *)v89[v41];
                    if ( v44 == nullptr )
                      goto LABEL_310;
                    v45 = (char *)v89[v43];
                    if ( v45 == nullptr )
                      goto LABEL_310;
                    v46 = (const char **)malloc(0x10u);
                    v47 = v46;
                    if ( v46 != nullptr )
                    {
                      *v46 = v44;
                      v46[1] = v45;
                      qword_140004138 = (__int64)"mix";
                      qword_140004140 = (__int64)sub_140001080;
                      qword_140004148 = (__int64)sub_1400010D0;
                      qword_140004150 = (__int64)sub_140001100;
                      v17 = (*((_DWORD *)v44 + 2))++ == -1;
                      if ( v17 )
                        *((_DWORD *)v44 + 2) = 1;
                      v17 = (*((_DWORD *)v45 + 2))++ == -1;
                      if ( v17 )
                        *((_DWORD *)v45 + 2) = 1;
                      v33 = (const char ***)malloc(0x18u);
                      if ( v33 != nullptr )
                      {
                        *((_DWORD *)v33 + 2) = 1;
                        *v33 = (const char **)&qword_140004138;
                        v33[2] = v47;
                      }
                      else
                      {
                        v48 = *((_DWORD *)v44 + 2);
                        if ( v48 != 0 )
                        {
                          v49 = v48 - 1;
                          *((_DWORD *)v44 + 2) = v49;
                          if ( v49 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v44 + 24LL))(v44, 0);
                        }
                        v50 = *((_DWORD *)v45 + 2);
                        if ( v50 != 0 )
                        {
                          v51 = v50 - 1;
                          *((_DWORD *)v45 + 2) = v51;
                          if ( v51 == 0 )
                            (*(void (__fastcall **)(char *, _QWORD))(*(_QWORD *)v45 + 24LL))(v45, 0);
                        }
                        free(v47);
                      }
                    }
                    else
                    {
                      v33 = nullptr;
                    }
                    v10 = v93;
                    goto LABEL_107;
                  }
                }
              }
            }
            while ( v35 != 6 );
            if ( v14 != 2 )
              goto LABEL_311;
            v37 = (const char **)malloc(8u);
            v32 = v37;
            if ( v37 == nullptr )
            {
              v33 = nullptr;
              goto LABEL_107;
            }
            *v37 = nullptr;
            qword_140004158 = (__int64)"accum";
            qword_140004160 = (__int64)sub_140001060;
            qword_140004168 = (__int64)sub_140001070;
            qword_140004170 = (__int64)sub_140001020;
            v33 = (const char ***)malloc(0x18u);
            if ( v33 != nullptr )
            {
              *((_DWORD *)v33 + 2) = 1;
              *v33 = (const char **)&qword_140004158;
              v33[2] = v32;
              goto LABEL_107;
            }
            goto LABEL_71;
          }
        }
        while ( v25 != 6 );
LABEL_48:
        if ( v14 != 3 )
          goto LABEL_311;
        v29 = String;
        EndPtr = nullptr;
        if ( String == nullptr )
          goto LABEL_311;
        if ( *String == 0 )
          goto LABEL_311;
        *errno() = 0;
        v30 = strtoll(v29, &EndPtr, 10);
        if ( *errno() == 34 || EndPtr == v29 || *EndPtr != 0 )
          goto LABEL_311;
        if ( *v24 == 115 )
        {
          v31 = (const char **)malloc(8u);
          v32 = v31;
          if ( v31 == nullptr )
          {
            v33 = nullptr;
            goto LABEL_107;
          }
          *v31 = (const char *)v30;
          qword_140004118 = (__int64)"scale";
          qword_140004120 = (__int64)sub_140001000;
          qword_140004128 = (__int64)guard_check_icall_nop;
          qword_140004130 = (__int64)sub_140001020;
          v33 = (const char ***)malloc(0x18u);
          if ( v33 != nullptr )
          {
            *((_DWORD *)v33 + 2) = 1;
            *v33 = (const char **)&qword_140004118;
            v33[2] = v32;
            goto LABEL_107;
          }
        }
        else
        {
          v34 = (const char **)malloc(8u);
          v32 = v34;
          if ( v34 == nullptr )
          {
            v33 = nullptr;
            goto LABEL_107;
          }
          *v34 = (const char *)v30;
          qword_140004178 = (__int64)"offset";
          qword_140004180 = (__int64)sub_140001050;
          qword_140004188 = (__int64)guard_check_icall_nop;
          qword_140004190 = (__int64)sub_140001020;
          v33 = (const char ***)malloc(0x18u);
          if ( v33 != nullptr )
          {
            *((_DWORD *)v33 + 2) = 1;
            *v33 = (const char **)&qword_140004178;
            v33[2] = v32;
            goto LABEL_107;
          }
        }
LABEL_71:
        free(v32);
LABEL_107:
        if ( v33 != nullptr )
        {
          v52 = 0;
          while ( v89[v52] != 0 )
          {
            if ( ++v52 >= 64 )
              goto LABEL_111;
          }
          if ( v52 >= 0 )
          {
            v89[v52] = v33;
            ++v90;
            sub_1400011C0("new %d %s\n", v52, **v33);
            v12 = (char *)Block;
            goto LABEL_308;
          }
LABEL_111:
          v53 = *((_DWORD *)v33 + 2);
          if ( v53 != 0 )
          {
            v54 = v53 - 1;
            *((_DWORD *)v33 + 2) = v54;
            if ( v54 == 0 )
            {
              if ( v90 != 0 )
                --v90;
              ((void (__fastcall *)(const char ***, _QWORD *))(*v33)[3])(v33, v89);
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

