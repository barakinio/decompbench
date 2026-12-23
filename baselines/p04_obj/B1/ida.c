// ---- 0x140001000 sub_140001000 (size=12) ----
_QWORD *__fastcall sub_140001000(__int64 a1)
{
  _QWORD *result; // rax

  result = *(_QWORD **)(a1 + 16);
  *result = 0;
  return result;
}

// ---- 0x140001010 sub_140001010 (size=11) ----
__int64 __fastcall sub_140001010(__int64 a1, __int64 a2)
{
  __int64 v2; // rax

  v2 = *(_QWORD *)(a1 + 16);
  *(_QWORD *)v2 += a2;
  return *(_QWORD *)v2;
}

// ---- 0x140001020 sub_140001020 (size=42) ----
void __fastcall sub_140001020(void **a1)
{
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001050 nullsub_1 (size=3) ----
void nullsub_1()
{
  ;
}

// ---- 0x140001060 sub_140001060 (size=176) ----
void __fastcall sub_140001060(void **a1, __int64 a2)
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

// ---- 0x140001110 sub_140001110 (size=35) ----
__int64 __fastcall sub_140001110(__int64 a1)
{
  _QWORD *v1; // rbx

  v1 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v1 + 16LL))(*v1);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v1[1] + 16LL))(v1[1]);
}

// ---- 0x140001140 sub_140001140 (size=67) ----
__int64 __fastcall sub_140001140(__int64 a1, __int64 a2)
{
  _QWORD *v2; // rbx
  __int64 v4; // rdi

  v2 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 8LL))(*v2);
  return v4 + (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v2[1] + 8LL))(v2[1], a2);
}

// ---- 0x140001190 sub_140001190 (size=68) ----
_QWORD *__fastcall sub_140001190(__int64 a1, __int64 a2)
{
  _QWORD *result; // rax

  result = malloc(0x18u);
  if ( result != nullptr )
  {
    result[2] = a2;
    *result = a1;
    *((_DWORD *)result + 2) = 1;
  }
  return result;
}

// ---- 0x1400011E0 sub_1400011E0 (size=176) ----
_QWORD *sub_1400011E0()
{
  _QWORD *result; // rax
  void *v1; // rdi

  result = malloc(8u);
  v1 = result;
  if ( result != nullptr )
  {
    *result = 0;
    qword_1400060E0 = (__int64)"accum";
    qword_1400060E8 = (__int64)sub_140001010;
    qword_1400060F0 = (__int64)sub_140001000;
    qword_1400060F8 = (__int64)sub_140001020;
    result = malloc(0x18u);
    if ( result != nullptr )
    {
      *((_DWORD *)result + 2) = 1;
      *result = &qword_1400060E0;
      result[2] = v1;
    }
    else
    {
      free(v1);
      return nullptr;
    }
  }
  return result;
}

// ---- 0x140001290 sub_140001290 (size=280) ----
_QWORD *__fastcall sub_140001290(_DWORD *a1, _DWORD *a2)
{
  _QWORD *result; // rax
  void *v5; // r14
  bool v6; // zf
  _DWORD *v7; // rsi
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax

  result = malloc(0x10u);
  v5 = result;
  if ( result != nullptr )
  {
    *result = a1;
    result[1] = a2;
    qword_140006100 = (__int64)"mix";
    qword_140006108 = (__int64)sub_140001140;
    qword_140006110 = (__int64)sub_140001110;
    qword_140006118 = (__int64)sub_140001060;
    v6 = a1[2]++ == -1;
    if ( v6 )
      a1[2] = 1;
    v6 = a2[2]++ == -1;
    if ( v6 )
      a2[2] = 1;
    v7 = malloc(0x18u);
    if ( v7 != nullptr )
    {
      v7[2] = 1;
      *(_QWORD *)v7 = &qword_140006100;
      *((_QWORD *)v7 + 2) = v5;
    }
    else
    {
      v8 = a1[2];
      if ( v8 != 0 )
      {
        v9 = v8 - 1;
        a1[2] = v9;
        if ( v9 == 0 )
          (*(void (__fastcall **)(_DWORD *, _QWORD))(*(_QWORD *)a1 + 24LL))(a1, 0);
      }
      v10 = a2[2];
      if ( v10 != 0 )
      {
        v11 = v10 - 1;
        a2[2] = v11;
        if ( v11 == 0 )
          (*(void (__fastcall **)(_DWORD *, _QWORD))(*(_QWORD *)a2 + 24LL))(a2, 0);
      }
      free(v5);
    }
    return v7;
  }
  return result;
}

// ---- 0x1400013B0 sub_1400013B0 (size=179) ----
_QWORD *__fastcall sub_1400013B0(__int64 a1)
{
  _QWORD *result; // rax
  void *v3; // rdi

  result = malloc(8u);
  v3 = result;
  if ( result != nullptr )
  {
    *result = a1;
    qword_1400060C0 = (__int64)"offset";
    qword_1400060C8 = (__int64)sub_1400015F0;
    qword_1400060D0 = (__int64)nullsub_1;
    qword_1400060D8 = (__int64)sub_140001020;
    result = malloc(0x18u);
    if ( result != nullptr )
    {
      *((_DWORD *)result + 2) = 1;
      *result = &qword_1400060C0;
      result[2] = v3;
    }
    else
    {
      free(v3);
      return nullptr;
    }
  }
  return result;
}

// ---- 0x140001470 sub_140001470 (size=179) ----
_QWORD *__fastcall sub_140001470(__int64 a1)
{
  _QWORD *result; // rax
  void *v3; // rdi

  result = malloc(8u);
  v3 = result;
  if ( result != nullptr )
  {
    *result = a1;
    qword_1400060A0 = (__int64)"scale";
    qword_1400060A8 = (__int64)sub_140001600;
    qword_1400060B0 = (__int64)nullsub_1;
    qword_1400060B8 = (__int64)sub_140001020;
    result = malloc(0x18u);
    if ( result != nullptr )
    {
      *((_DWORD *)result + 2) = 1;
      *result = &qword_1400060A0;
      result[2] = v3;
    }
    else
    {
      free(v3);
      return nullptr;
    }
  }
  return result;
}

// ---- 0x140001530 sub_140001530 (size=67) ----
_OWORD *__fastcall sub_140001530(__int64 a1)
{
  _OWORD *result; // rax
  __int64 i; // rdx

  result = (_OWORD *)a1;
  for ( i = 4; i != 0; --i )
  {
    *result = 0;
    result[1] = 0;
    result[2] = 0;
    result[3] = 0;
    result[4] = 0;
    result[5] = 0;
    result[6] = 0;
    result[7] = 0;
    result += 8;
  }
  *(_DWORD *)(a1 + 512) = 0;
  return result;
}

// ---- 0x140001580 sub_140001580 (size=51) ----
void __fastcall sub_140001580(_DWORD *a1, __int64 a2)
{
  int v2; // eax
  int v3; // eax
  int v4; // eax

  if ( a1 != nullptr )
  {
    v2 = a1[2];
    if ( v2 != 0 )
    {
      v3 = v2 - 1;
      a1[2] = v3;
      if ( v3 == 0 )
      {
        if ( a2 != 0 )
        {
          v4 = *(_DWORD *)(a2 + 512);
          if ( v4 != 0 )
            *(_DWORD *)(a2 + 512) = v4 - 1;
        }
        (*(void (__fastcall **)(_DWORD *))(*(_QWORD *)a1 + 24LL))(a1);
      }
    }
  }
}

// ---- 0x1400015C0 sub_1400015C0 (size=7) ----
__int64 __fastcall sub_1400015C0(__int64 a1)
{
  return (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)a1 + 16LL))(a1);
}

// ---- 0x1400015E0 sub_1400015E0 (size=7) ----
__int64 __fastcall sub_1400015E0(__int64 a1)
{
  return (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)a1 + 8LL))(a1);
}

// ---- 0x1400015F0 sub_1400015F0 (size=11) ----
__int64 __fastcall sub_1400015F0(__int64 a1, __int64 a2)
{
  return a2 + **(_QWORD **)(a1 + 16);
}

// ---- 0x140001600 sub_140001600 (size=12) ----
__int64 __fastcall sub_140001600(__int64 a1, __int64 a2)
{
  return **(_QWORD **)(a1 + 16) * a2;
}

// ---- 0x140001680 main (size=2977) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r12
  unsigned __int64 v5; // r15
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // r13
  int v10; // r14d
  char *v11; // rcx
  const char *v12; // rbx
  unsigned __int64 v13; // rsi
  char *v14; // rax
  size_t v16; // rax
  __int64 v17; // rax
  char v18; // al
  __int64 v19; // rcx
  char v20; // al
  __int64 v21; // rcx
  char *v22; // rdi
  char v23; // al
  __int64 v24; // rcx
  char v25; // al
  char *v26; // rbx
  __int64 v27; // rsi
  _QWORD *v28; // rax
  __int64 v29; // rcx
  char v30; // al
  __int64 v31; // rcx
  char v32; // al
  char *v33; // rbx
  unsigned __int64 v34; // rsi
  char *v35; // rbx
  unsigned __int64 v36; // rdi
  _DWORD *v37; // rcx
  _DWORD *v38; // rdx
  int v39; // edx
  __int64 v40; // rcx
  char v41; // al
  char *v42; // rbx
  unsigned __int64 v43; // rdi
  char *v44; // rbx
  __int64 v45; // rcx
  __int64 v46; // rcx
  char v47; // al
  char *v48; // rbx
  unsigned __int64 v49; // rdi
  __int64 v50; // rcx
  __int64 v51; // rcx
  char v52; // al
  char *v53; // rbx
  unsigned __int64 v54; // rdi
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  unsigned __int64 v58; // rdi
  _DWORD *v59; // rcx
  __int64 v60; // rcx
  char v61; // al
  const char *v62; // rcx
  __int64 v63; // [rsp+20h] [rbp-E0h]
  char *v64; // [rsp+28h] [rbp-D8h]
  char *String; // [rsp+30h] [rbp-D0h]
  char *v66; // [rsp+38h] [rbp-C8h]
  __int64 v67; // [rsp+60h] [rbp-A0h] BYREF
  int v68; // [rsp+260h] [rbp+160h]
  char *i; // [rsp+2B0h] [rbp+1B0h]
  char *EndPtr; // [rsp+2B8h] [rbp+1B8h] BYREF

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
          goto LABEL_14;
        }
        v4 = v6;
      }
      v7 = __acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    v9 = 0;
    v10 = 0;
    sub_140001530((__int64)&v67);
    if ( v5 != 0 )
    {
      v11 = v4;
      for ( i = v4; ; v11 = i )
      {
        v12 = &v11[v9];
        v13 = 0;
        if ( v9 < v5 )
        {
          while ( 1 )
          {
            v14 = &v4[v9++];
            if ( *v14 == 10 )
              break;
            if ( v9 >= v5 )
              goto LABEL_16;
          }
          *v14 = 0;
          i = v11;
        }
LABEL_16:
        v16 = strlen(v12);
        if ( v16 != 0 && v12[v16 - 1] == 13 )
          v12[v16 - 1] = 0;
        v17 = 0;
        if ( *v12 != 0 )
        {
          do
          {
            if ( v12[v17] == 13 )
              v12[v17] = 0;
            ++v17;
          }
          while ( v12[v17] != 0 );
          if ( *v12 != 0 )
          {
            do
            {
              if ( v13 >= 8 )
                break;
              while ( 1 )
              {
                v18 = *v12;
                if ( *v12 != 32 && v18 != 9 )
                  break;
                ++v12;
              }
              if ( v18 == 0 )
                break;
              *(&v63 + v13++) = (__int64)v12;
              do
              {
                if ( v18 == 32 )
                  break;
                if ( v18 == 9 )
                  break;
                v18 = *++v12;
              }
              while ( v18 != 0 );
              if ( *v12 == 0 )
                break;
              *v12++ = 0;
            }
            while ( *v12 != 0 );
            if ( v13 != 0 )
              break;
          }
        }
LABEL_146:
        if ( v9 >= v5 )
          goto LABEL_151;
      }
      v19 = 0;
      do
      {
        v20 = *(_BYTE *)(v63 + v19++);
        if ( v20 != aNew[v19 - 1] )
        {
          v40 = 0;
          do
          {
            v41 = *(_BYTE *)(v63 + v40++);
            if ( v41 != aStep[v40 - 1] )
            {
              v46 = 0;
              do
              {
                v47 = *(_BYTE *)(v63 + v46++);
                if ( v47 != aReset[v46 - 1] )
                {
                  v51 = 0;
                  do
                  {
                    v52 = *(_BYTE *)(v63 + v51++);
                    if ( v52 != aInfo[v51 - 1] )
                    {
                      v55 = 0;
                      do
                      {
                        v56 = *(_BYTE *)(v63 + v55++);
                        if ( v56 != aRelease[v55 - 1] )
                        {
                          v60 = 0;
                          while ( 1 )
                          {
                            v61 = *(_BYTE *)(v63 + v60++);
                            if ( v61 != aStats[v60 - 1] )
                              goto LABEL_149;
                            if ( v60 == 6 )
                            {
                              if ( v13 != 1 )
                                goto LABEL_149;
                              sub_1400022C0("stats live=%u slots=%d\n");
                              goto LABEL_146;
                            }
                          }
                        }
                      }
                      while ( v55 != 8 );
                      if ( v13 != 2 )
                        goto LABEL_149;
                      v57 = v64;
                      EndPtr = nullptr;
                      if ( v64 == nullptr )
                        goto LABEL_149;
                      if ( *v64 == 0 )
                        goto LABEL_149;
                      *_errno() = 0;
                      v58 = strtoll(v57, &EndPtr, 10);
                      if ( *_errno() == 34 || EndPtr == v57 || *EndPtr != 0 )
                        goto LABEL_149;
                      if ( v58 <= 0x3F )
                      {
                        v59 = (_DWORD *)*(&v67 + v58);
                        if ( v59 != nullptr )
                        {
                          *(&v67 + v58) = 0;
                          sub_140001580(v59, (__int64)&v67);
                          sub_1400022C0("release %lld freed=%d live=%u\n");
                          goto LABEL_146;
                        }
                      }
                      goto LABEL_148;
                    }
                  }
                  while ( v51 != 5 );
                  if ( v13 != 2 )
                    goto LABEL_149;
                  v53 = v64;
                  EndPtr = nullptr;
                  if ( v64 == nullptr )
                    goto LABEL_149;
                  if ( *v64 == 0 )
                    goto LABEL_149;
                  *_errno() = 0;
                  v54 = strtoll(v53, &EndPtr, 10);
                  if ( *_errno() == 34 || EndPtr == v53 || *EndPtr != 0 )
                    goto LABEL_149;
                  if ( v54 <= 0x3F && *(&v67 + v54) != 0 )
                  {
                    sub_1400022C0("%lld %s refs=%u\n");
                    goto LABEL_146;
                  }
                  goto LABEL_148;
                }
              }
              while ( v46 != 6 );
              if ( v13 != 2 )
                goto LABEL_149;
              v48 = v64;
              EndPtr = nullptr;
              if ( v64 == nullptr )
                goto LABEL_149;
              if ( *v64 == 0 )
                goto LABEL_149;
              *_errno() = 0;
              v49 = strtoll(v48, &EndPtr, 10);
              if ( *_errno() == 34 || EndPtr == v48 || *EndPtr != 0 )
                goto LABEL_149;
              if ( v49 <= 0x3F )
              {
                v50 = *(&v67 + v49);
                if ( v50 != 0 )
                {
                  sub_1400015C0(v50);
                  sub_1400022C0("%lld reset\n");
                  goto LABEL_146;
                }
              }
LABEL_148:
              v62 = "ERR handle";
              goto LABEL_150;
            }
          }
          while ( v40 != 5 );
          if ( v13 == 3 )
          {
            v42 = v64;
            EndPtr = nullptr;
            if ( v64 != nullptr && *v64 != 0 )
            {
              *_errno() = 0;
              v43 = strtoll(v42, &EndPtr, 10);
              if ( *_errno() != 34 && EndPtr != v42 && *EndPtr == 0 )
              {
                v44 = String;
                EndPtr = nullptr;
                if ( String != nullptr && *String != 0 )
                {
                  *_errno() = 0;
                  strtoll(v44, &EndPtr, 10);
                  if ( *_errno() != 34 && EndPtr != v44 && *EndPtr == 0 )
                  {
                    if ( v43 <= 0x3F )
                    {
                      v45 = *(&v67 + v43);
                      if ( v45 != 0 )
                      {
                        sub_1400015E0(v45);
                        sub_1400022C0("%lld step %lld\n");
                        goto LABEL_146;
                      }
                    }
                    goto LABEL_148;
                  }
                }
              }
            }
          }
          goto LABEL_149;
        }
      }
      while ( v19 != 4 );
      if ( v13 >= 2 )
      {
        v21 = 0;
        v22 = v64;
        do
        {
          v23 = v64[v21++];
          if ( v23 != aScale[v21 - 1] )
          {
            v24 = 0;
            while ( 1 )
            {
              v25 = v64[v24++];
              if ( v25 != aOffset[v24 - 1] )
                break;
              if ( v24 == 7 )
                goto LABEL_47;
            }
            v29 = 0;
            do
            {
              v30 = v64[v29++];
              if ( v30 != aAccum[v29 - 1] )
              {
                v31 = 0;
                while ( 1 )
                {
                  v32 = v64[v31++];
                  if ( v32 != aMix[v31 - 1] )
                    goto LABEL_149;
                  if ( v31 == 4 )
                  {
                    if ( v13 != 4 )
                      goto LABEL_149;
                    v33 = String;
                    EndPtr = nullptr;
                    if ( String == nullptr )
                      goto LABEL_149;
                    if ( *String == 0 )
                      goto LABEL_149;
                    *_errno() = 0;
                    v34 = strtoll(v33, &EndPtr, 10);
                    if ( *_errno() == 34 )
                      goto LABEL_149;
                    if ( EndPtr == v33 )
                      goto LABEL_149;
                    if ( *EndPtr != 0 )
                      goto LABEL_149;
                    v35 = v66;
                    EndPtr = nullptr;
                    if ( v66 == nullptr )
                      goto LABEL_149;
                    if ( *v66 == 0 )
                      goto LABEL_149;
                    *_errno() = 0;
                    v36 = strtoll(v35, &EndPtr, 10);
                    if ( *_errno() == 34 || EndPtr == v35 || *EndPtr != 0 )
                      goto LABEL_149;
                    if ( v34 <= 0x3F && v36 <= 0x3F )
                    {
                      v37 = (_DWORD *)*(&v67 + v34);
                      if ( v37 != nullptr )
                      {
                        v38 = (_DWORD *)*(&v67 + v36);
                        if ( v38 != nullptr )
                        {
                          v28 = sub_140001290(v37, v38);
                          goto LABEL_80;
                        }
                      }
                    }
                    goto LABEL_148;
                  }
                }
              }
            }
            while ( v29 != 6 );
            if ( v13 != 2 )
              goto LABEL_149;
            v28 = sub_1400011E0();
            goto LABEL_80;
          }
        }
        while ( v21 != 6 );
LABEL_47:
        if ( v13 != 3 )
          goto LABEL_149;
        v26 = String;
        EndPtr = nullptr;
        if ( String == nullptr )
          goto LABEL_149;
        if ( *String == 0 )
          goto LABEL_149;
        *_errno() = 0;
        v27 = strtoll(v26, &EndPtr, 10);
        if ( *_errno() == 34 || EndPtr == v26 || *EndPtr != 0 )
          goto LABEL_149;
        if ( *v22 == 115 )
          v28 = sub_140001470(v27);
        else
          v28 = sub_1400013B0(v27);
LABEL_80:
        if ( v28 == nullptr )
        {
LABEL_85:
          puts("ERR mem");
          v10 = 5;
          goto LABEL_151;
        }
        v39 = 0;
        while ( *(&v67 + v39) != 0 )
        {
          if ( ++v39 >= 64 )
            goto LABEL_84;
        }
        if ( v39 < 0 )
        {
LABEL_84:
          sub_140001580(v28, (__int64)&v67);
          goto LABEL_85;
        }
        *(&v67 + v39) = (__int64)v28;
        ++v68;
        sub_1400022C0("new %d %s\n");
        goto LABEL_146;
      }
LABEL_149:
      v62 = "ERR cmd";
LABEL_150:
      puts(v62);
      v10 = 2;
LABEL_151:
      v4 = i;
    }
    free(v4);
    return v10;
  }
  else
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140002230 sub_140002230 (size=137) ----
__int64 __fastcall sub_140002230(char *String, __int64 *a2)
{
  __int64 v4; // rsi
  char *EndPtr; // [rsp+30h] [rbp+8h] BYREF

  EndPtr = nullptr;
  if ( String == nullptr )
    return 0;
  if ( *String == 0 )
    return 0;
  *_errno() = 0;
  v4 = strtoll(String, &EndPtr, 10);
  if ( *_errno() == 34 || EndPtr == String || *EndPtr != 0 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140002320 sub_140002320 (size=173) ----
char *__fastcall sub_140002320(_QWORD *a1)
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

