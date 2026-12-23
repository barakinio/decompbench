// ---- 0x140001070 sub_140001070 (size=440) ----
__int64 __fastcall sub_140001070(__int64 a1)
{
  __int64 v1; // xmm1_8
  int v2; // ebx
  int v4; // r9d
  int v5; // r8d
  int v6; // eax
  __int64 v7; // rsi
  unsigned __int64 v8; // rdi
  unsigned __int64 v9; // rcx
  int v10; // edx
  bool v11; // cf
  __int64 v12; // rdi
  unsigned __int64 v13; // r10
  __int64 v14; // r8
  int v15; // edx
  unsigned __int64 v16; // rcx
  bool v17; // cf
  __int64 v18; // rcx
  char *v19; // r8
  __int128 v20; // xmm2
  __int64 v21; // xmm3_8
  __int64 v22; // rdx

  v1 = qword_140006F18;
  v2 = dword_140008708 - 1;
  *(_OWORD *)a1 = xmmword_140006F08;
  dword_140008708 = v2;
  v4 = 0;
  *(_QWORD *)(a1 + 16) = v1;
  xmmword_140006F08 = *(_OWORD *)((char *)&unk_1400060A0 + 24 * v2 + 3688);
  qword_140006F18 = *((_QWORD *)&unk_1400060A0 + 3 * v2 + 463);
  while ( 1 )
  {
    v5 = 2 * v4;
    v6 = v4;
    if ( 2 * v4 + 1 < v2 )
    {
      v7 = 24LL * v4;
      v8 = *(_QWORD *)((char *)&unk_1400060A0 + v7 + 3688);
      v9 = *((_QWORD *)&unk_1400060A0 + 3 * v5 + 464);
      v10 = 0;
      v11 = v9 < v8;
      if ( v9 == v8 )
        v11 = *((_QWORD *)&unk_1400060A0 + 3 * v5 + 465) < *(_QWORD *)((char *)&unk_1400060A0 + v7 + 3696);
      LOBYTE(v10) = v11;
      if ( v10 != 0 )
        v6 = 2 * v4 + 1;
    }
    if ( 2 * v4 + 2 < v2 )
    {
      v12 = 24LL * v6;
      v13 = *(_QWORD *)((char *)&unk_1400060A0 + v12 + 3688);
      v14 = 24LL * v5;
      v15 = 0;
      v16 = *(_QWORD *)((char *)&unk_1400060A0 + v14 + 3736);
      v17 = v16 < v13;
      if ( v16 == v13 )
        v17 = *(_QWORD *)((char *)&unk_1400060A0 + v14 + 3744) < *(_QWORD *)((char *)&unk_1400060A0 + v12 + 3696);
      LOBYTE(v15) = v17;
      if ( v15 != 0 )
        v6 = 2 * v4 + 2;
    }
    if ( v6 == v4 )
      break;
    v18 = v4;
    v4 = v6;
    v19 = (char *)&unk_1400060A0 + 24 * v18;
    v20 = *(_OWORD *)(v19 + 3688);
    v21 = *((_QWORD *)v19 + 463);
    v22 = 3LL * v6;
    *(_OWORD *)(v19 + 3688) = *(_OWORD *)((char *)&unk_1400060A0 + 24 * v6 + 3688);
    *((_QWORD *)v19 + 463) = *((_QWORD *)&unk_1400060A0 + 3 * v6 + 463);
    *(_OWORD *)((char *)&unk_1400060A0 + 8 * v22 + 3688) = v20;
    *((_QWORD *)&unk_1400060A0 + v22 + 463) = v21;
  }
  return a1;
}

// ---- 0x140001230 sub_140001230 (size=247) ----
char __fastcall sub_140001230(__int64 a1, __int64 a2, int a3)
{
  unsigned int v3; // r10d
  __int64 v4; // r9
  int v5; // eax
  __int64 v6; // r11
  __int64 v7; // r9
  unsigned __int64 v8; // r8
  __int64 v9; // rdx
  unsigned __int64 v10; // rcx
  bool v11; // cf
  __int64 v12; // xmm3_8
  __int128 v13; // xmm2
  int v15; // [rsp+14h] [rbp-14h]

  v3 = dword_140008708;
  v4 = 3LL * dword_140008708++;
  LOBYTE(v5) = v15;
  *((_DWORD *)&unk_1400060A0 + 2 * v4 + 927) = v15;
  *((_QWORD *)&unk_1400060A0 + v4 + 461) = a1;
  *((_QWORD *)&unk_1400060A0 + v4 + 462) = a2;
  *((_DWORD *)&unk_1400060A0 + 2 * v4 + 926) = a3;
  if ( (int)v3 > 0 )
  {
    do
    {
      v6 = (int)(v3 - 1) / 2;
      v5 = 0;
      v7 = 24 * v6;
      v8 = *((_QWORD *)&unk_1400060A0 + 3 * v6 + 461);
      v9 = 3LL * v3;
      v10 = *((_QWORD *)&unk_1400060A0 + 3 * v3 + 461);
      v11 = v10 < v8;
      if ( v10 == v8 )
        v11 = *((_QWORD *)&unk_1400060A0 + 3 * v3 + 462) < *(_QWORD *)((char *)&unk_1400060A0 + v7 + 3696);
      LOBYTE(v5) = v11;
      if ( v5 == 0 )
        break;
      v12 = *((_QWORD *)&unk_1400060A0 + 3 * v3 + 463);
      v3 = (int)(v3 - 1) / 2;
      v13 = *(_OWORD *)((char *)&unk_1400060A0 + 8 * v9 + 3688);
      *(_OWORD *)((char *)&unk_1400060A0 + 8 * v9 + 3688) = *(_OWORD *)((char *)&unk_1400060A0 + v7 + 3688);
      *((_QWORD *)&unk_1400060A0 + v9 + 463) = *(_QWORD *)((char *)&unk_1400060A0 + v7 + 3704);
      *(_OWORD *)((char *)&unk_1400060A0 + v7 + 3688) = v13;
      *(_QWORD *)((char *)&unk_1400060A0 + v7 + 3704) = v12;
    }
    while ( (int)v6 > 0 );
  }
  return v5;
}

// ---- 0x140001430 sub_140001430 (size=300) ----
__int64 __fastcall sub_140001430(const char *Src, unsigned int a2, int a3, unsigned int a4, int a5)
{
  size_t v9; // r8
  __int64 v10; // r9
  __int64 v11; // rdx
  char v12; // al
  unsigned __int8 v13; // al
  _OWORD *v15; // rbx

  v9 = strlen(Src);
  if ( v9 - 1 <= 0xE )
  {
    v10 = 0;
    v11 = 0x87FFFFFE03FFLL;
    while ( 1 )
    {
      v12 = Src[v10];
      if ( (unsigned __int8)(v12 - 97) > 0x19u )
      {
        v13 = v12 - 48;
        if ( v13 > 0x2Fu || !_bittest64(&v11, v13) )
          break;
      }
      if ( ++v10 >= v9 )
      {
        if ( a2 <= 7 && (unsigned int)(a3 - 1) <= 0x3E7 && a4 <= 0x3E8 && (unsigned int)(a5 - 1) <= 0x3E7 )
        {
          if ( dword_1400066A0 >= 32 )
            return 0xFFFFFFFFLL;
          v15 = (_OWORD *)((char *)&unk_1400060A0 + 48 * dword_1400066A0);
          *v15 = 0;
          v15[1] = 0;
          v15[2] = 0;
          memcpy(v15, Src, v9 + 1);
          *((_DWORD *)v15 + 4) = a2;
          *((_DWORD *)v15 + 5) = a3;
          *((_DWORD *)v15 + 6) = a4;
          *((_DWORD *)v15 + 7) = a5;
          *((_QWORD *)v15 + 5) = 0;
          ++dword_1400066A0;
          return 1;
        }
        return 0;
      }
    }
  }
  return 0;
}

// ---- 0x140001560 sub_140001560 (size=1556) ----
__int64 sub_140001560()
{
  int v0; // edi
  __int64 v1; // rax
  __int64 v2; // rdx
  __int64 v3; // r8
  __int64 v4; // rcx
  int v5; // r15d
  int v6; // r11d
  __int64 v7; // r14
  int v8; // r11d
  int v9; // r9d
  int v10; // r8d
  int v11; // eax
  __int64 v12; // rsi
  unsigned __int64 v13; // rdi
  __int64 v14; // rbp
  int v15; // edx
  bool v16; // cf
  __int64 v17; // rdi
  unsigned __int64 v18; // r10
  __int64 v19; // r8
  int v20; // edx
  bool v21; // cf
  __int64 v22; // rcx
  char *v23; // r8
  __int128 v24; // xmm2
  __int64 v25; // xmm3_8
  __int64 v26; // rdx
  __int64 v27; // rdx
  __int64 v28; // r8
  __int64 v29; // rcx
  __int64 v30; // rdx
  __int64 v31; // r8
  __int64 v32; // rcx
  __int64 v33; // rdi
  char *v34; // rbx
  __int64 v35; // rcx
  int v36; // r9d
  __int64 v37; // r8
  __int64 v38; // rcx
  __int64 v39; // rdx
  int v40; // r11d
  __int64 v41; // r10
  unsigned __int64 v42; // r8
  __int64 v43; // r9
  int v44; // ecx
  bool v45; // cf
  __int64 v46; // xmm3_8
  __int128 v47; // xmm2
  __int64 v48; // rdx
  __int64 v49; // r8
  __int64 v50; // rcx
  int i; // edi
  __int64 v52; // rbx
  int v54; // [rsp+34h] [rbp-34h]

  qword_140008720 = sub_140002210();
  if ( qword_140008720 == 0 )
    return 0;
  qword_140006EA4 = 0;
  qword_140006EC4 = 0;
  v0 = 0;
  qword_140006EE4 = 0;
  qword_140006EAC = 0;
  qword_140006ECC = 0;
  qword_140006EEC = 0;
  qword_140006EB4 = 0;
  qword_140006ED4 = 0;
  qword_140006EF4 = 0;
  qword_140006EBC = 0;
  qword_140006EDC = 0;
  qword_140006EFC = 0;
  dword_140008708 = 0;
  qword_140008710 = 0;
  qword_140008718 = 0;
  if ( dword_1400066A0 > 0 )
  {
    do
    {
      v1 = sub_140002150(sub_140001B80, v0);
      *((_QWORD *)&unk_1400060A0 + 6 * v0 + 5) = v1;
      if ( v1 == 0 )
        return 0;
      v2 = *((int *)&unk_1400060A0 + 12 * v0 + 4);
      v3 = 4 * v2;
      v4 = *((int *)&unk_1400060A0 + v2 + 905);
      *((_DWORD *)&unk_1400060A0 + 64 * v2 + v4 + 385) = v0;
      *(_DWORD *)((char *)&unk_1400060A0 + v3 + 3620) = ((int)v4 + 1) % 64;
      ++v0;
      ++*(_DWORD *)((char *)&unk_1400060A0 + v3 + 3652);
      v5 = dword_1400066A0;
    }
    while ( v0 < dword_1400066A0 );
    v6 = dword_140008708;
    if ( dword_1400066A0 > 0 )
    {
      do
      {
        if ( v6 > 0 )
        {
          do
          {
            if ( (unsigned __int64)xmmword_140006F08 > qword_140008710 )
              break;
            v7 = (int)qword_140006F18;
            v8 = v6 - 1;
            v9 = 0;
            dword_140008708 = v8;
            *(_QWORD *)&xmmword_140006F08 = *((_QWORD *)&unk_1400060A0 + 3 * v8 + 461);
            *(__int128 *)((char *)&xmmword_140006F08 + 8) = *(_OWORD *)((char *)&unk_1400060A0 + 24 * v8 + 3696);
            while ( 1 )
            {
              v10 = 2 * v9;
              v11 = v9;
              if ( 2 * v9 + 1 < v8 )
              {
                v12 = 24LL * v9;
                v13 = *(_QWORD *)((char *)&unk_1400060A0 + v12 + 3688);
                v14 = 24LL * v10;
                v15 = 0;
                v16 = *(_QWORD *)((char *)&unk_1400060A0 + v14 + 3712) < v13;
                if ( *(_QWORD *)((char *)&unk_1400060A0 + v14 + 3712) == v13 )
                  v16 = *(_QWORD *)((char *)&unk_1400060A0 + v14 + 3720) < *(_QWORD *)((char *)&unk_1400060A0
                                                                                     + v12
                                                                                     + 3696);
                LOBYTE(v15) = v16;
                if ( v15 != 0 )
                  v11 = 2 * v9 + 1;
              }
              if ( 2 * v9 + 2 < v8 )
              {
                v17 = 24LL * v11;
                v18 = *(_QWORD *)((char *)&unk_1400060A0 + v17 + 3688);
                v19 = 24LL * v10;
                v20 = 0;
                v21 = *(_QWORD *)((char *)&unk_1400060A0 + v19 + 3736) < v18;
                if ( *(_QWORD *)((char *)&unk_1400060A0 + v19 + 3736) == v18 )
                  v21 = *(_QWORD *)((char *)&unk_1400060A0 + v19 + 3744) < *(_QWORD *)((char *)&unk_1400060A0
                                                                                     + v17
                                                                                     + 3696);
                LOBYTE(v20) = v21;
                if ( v20 != 0 )
                  v11 = 2 * v9 + 2;
              }
              if ( v11 == v9 )
                break;
              v22 = v9;
              v9 = v11;
              v23 = (char *)&unk_1400060A0 + 24 * v22;
              v24 = *(_OWORD *)(v23 + 3688);
              v25 = *((_QWORD *)v23 + 463);
              v26 = 3LL * v11;
              *(_OWORD *)(v23 + 3688) = *(_OWORD *)((char *)&unk_1400060A0 + 24 * v11 + 3688);
              *((_QWORD *)v23 + 463) = *((_QWORD *)&unk_1400060A0 + 3 * v11 + 463);
              *(_OWORD *)((char *)&unk_1400060A0 + 8 * v26 + 3688) = v24;
              *((_QWORD *)&unk_1400060A0 + v26 + 463) = v25;
            }
            v27 = *((int *)&unk_1400060A0 + 12 * v7 + 4);
            v28 = 4 * v27;
            v29 = *((int *)&unk_1400060A0 + v27 + 905);
            *((_DWORD *)&unk_1400060A0 + 64 * v27 + v29 + 385) = v7;
            *(_DWORD *)((char *)&unk_1400060A0 + v28 + 3620) = ((int)v29 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_1400060A0 + v28 + 3652);
            v6 = dword_140008708;
          }
          while ( dword_140008708 > 0 );
        }
        v30 = 7;
        if ( SHIDWORD(qword_140006EFC) <= 0 )
        {
          v30 = 6;
          if ( (int)qword_140006EFC <= 0 )
          {
            v30 = 5;
            if ( SHIDWORD(qword_140006EF4) <= 0 )
            {
              v30 = 4;
              if ( (int)qword_140006EF4 <= 0 )
              {
                v30 = 3;
                if ( SHIDWORD(qword_140006EEC) <= 0 )
                {
                  v30 = 2;
                  if ( (int)qword_140006EEC <= 0 )
                  {
                    v30 = 1;
                    if ( SHIDWORD(qword_140006EE4) <= 0 )
                    {
                      if ( (int)qword_140006EE4 <= 0 )
                      {
                        if ( v6 == 0 )
                          break;
                        qword_140008710 = xmmword_140006F08;
                        continue;
                      }
                      v30 = 0;
                    }
                  }
                }
              }
            }
          }
        }
        v31 = 4 * v30;
        v32 = *((int *)&unk_1400060A0 + v30 + 897);
        v33 = *((int *)&unk_1400060A0 + 64 * v30 + v32 + 385);
        *(_DWORD *)((char *)&unk_1400060A0 + v31 + 3588) = ((int)v32 + 1) % 64;
        --*(_DWORD *)((char *)&unk_1400060A0 + v31 + 3652);
        v34 = (char *)&unk_1400060A0 + 48 * v33;
        v35 = *((_QWORD *)v34 + 5);
        *((_DWORD *)v34 + 9) = 0;
        sub_140002250(v35);
        if ( *((_DWORD *)v34 + 8) != 0 )
        {
          sub_140001330("done %s %llu\n", (const char *)&unk_1400060A0 + 48 * v33, qword_140008710);
          --v5;
        }
        else if ( *((_DWORD *)v34 + 9) != 0 )
        {
          v36 = dword_140008708;
          v37 = qword_140008718;
          v38 = 3LL * dword_140008708;
          ++qword_140008718;
          v39 = qword_140008710 + *((int *)v34 + 7);
          ++dword_140008708;
          *((_QWORD *)&unk_1400060A0 + v38 + 461) = v39;
          *((_QWORD *)&unk_1400060A0 + v38 + 462) = v37;
          *((_DWORD *)&unk_1400060A0 + 2 * v38 + 926) = v33;
          *((_DWORD *)&unk_1400060A0 + 2 * v38 + 927) = v54;
          if ( v36 > 0 )
          {
            do
            {
              v40 = (v36 - 1) / 2;
              v41 = 24LL * v40;
              v42 = *(_QWORD *)((char *)&unk_1400060A0 + v41 + 3688);
              v43 = 24LL * (unsigned int)v36;
              v44 = 0;
              v45 = *(_QWORD *)((char *)&unk_1400060A0 + v43 + 3688) < v42;
              if ( *(_QWORD *)((char *)&unk_1400060A0 + v43 + 3688) == v42 )
                v45 = *(_QWORD *)((char *)&unk_1400060A0 + v43 + 3696) < *(_QWORD *)((char *)&unk_1400060A0 + v41 + 3696);
              LOBYTE(v44) = v45;
              if ( v44 == 0 )
                break;
              v46 = *(_QWORD *)((char *)&unk_1400060A0 + v43 + 3704);
              v47 = *(_OWORD *)((char *)&unk_1400060A0 + v43 + 3688);
              *(_OWORD *)((char *)&unk_1400060A0 + v43 + 3688) = *(_OWORD *)((char *)&unk_1400060A0 + v41 + 3688);
              *(_QWORD *)((char *)&unk_1400060A0 + v43 + 3704) = *(_QWORD *)((char *)&unk_1400060A0 + v41 + 3704);
              v36 = v40;
              *(_OWORD *)((char *)&unk_1400060A0 + v41 + 3688) = v47;
              *(_QWORD *)((char *)&unk_1400060A0 + v41 + 3704) = v46;
            }
            while ( v40 > 0 );
          }
        }
        else
        {
          v48 = *((int *)v34 + 4);
          v49 = 4 * v48;
          v50 = *((int *)&unk_1400060A0 + v48 + 905);
          *((_DWORD *)&unk_1400060A0 + 64 * v48 + v50 + 385) = v33;
          *(_DWORD *)((char *)&unk_1400060A0 + v49 + 3620) = ((int)v50 + 1) % 64;
          ++*(_DWORD *)((char *)&unk_1400060A0 + v49 + 3652);
        }
        ++qword_140008710;
        v6 = dword_140008708;
      }
      while ( v5 > 0 );
    }
  }
  sub_140001330("ticks %llu\n", qword_140008710);
  for ( i = 0; i < dword_1400066A0; *((_QWORD *)&unk_1400060A0 + v52 + 5) = 0 )
  {
    v52 = 6LL * i;
    sub_1400021E0(*((void **)&unk_1400060A0 + 6 * i++ + 5));
  }
  return 1;
}

// ---- 0x140001B80 sub_140001B80 (size=130) ----
void __fastcall __noreturn sub_140001B80(int a1)
{
  char *v1; // rbx
  int v2; // esi
  int v3; // edi
  int v4; // ecx

  v1 = (char *)&unk_1400060A0 + 48 * a1;
  v2 = *((_DWORD *)v1 + 5);
  if ( v2 > 0 )
  {
    v3 = 0;
    do
    {
      sub_140001330("run %s %d\n", v1, v3++);
      if ( v3 == v2 )
      {
        *((_DWORD *)v1 + 8) = 1;
      }
      else
      {
        v4 = *((_DWORD *)v1 + 6);
        if ( v4 > 0 && v3 % v4 == 0 )
          *((_DWORD *)v1 + 9) = 1;
      }
      sub_140002250(qword_140008720);
      v2 = *((_DWORD *)v1 + 5);
    }
    while ( v3 < v2 );
  }
  while ( 1 )
    ;
}

// ---- 0x140001C10 main (size=1021) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // r12
  unsigned __int64 v5; // r15
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  int v9; // r13d
  unsigned __int64 v10; // r14
  char *v11; // rdi
  const char *v12; // rbx
  char *v13; // rax
  size_t v15; // rax
  const char *i; // rcx
  char v17; // al
  unsigned __int64 v18; // rcx
  char v19; // al
  __int64 v20; // rcx
  char v21; // al
  char *v22; // rbx
  int v23; // eax
  unsigned int v24; // ebp
  char *v25; // rbx
  int v26; // eax
  int v27; // esi
  char *v28; // rbx
  int v29; // eax
  unsigned int v30; // edi
  char *v31; // rbx
  int v32; // eax
  int v33; // ebx
  _QWORD v34[2]; // [rsp+30h] [rbp-78h]
  char *String; // [rsp+40h] [rbp-68h]
  char *v36; // [rsp+48h] [rbp-60h]
  char *v37; // [rsp+50h] [rbp-58h]
  char *v38; // [rsp+58h] [rbp-50h]
  char *v39; // [rsp+B0h] [rbp+8h]
  char *EndPtr; // [rsp+B8h] [rbp+10h] BYREF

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
    if ( v5 != 0 )
    {
      v11 = v4;
      v39 = v4;
      while ( 1 )
      {
        ++v9;
        v12 = &v11[v10];
        if ( v10 < v5 )
        {
          while ( 1 )
          {
            v13 = &v4[v10++];
            if ( *v13 == 10 )
              break;
            if ( v10 >= v5 )
              goto LABEL_16;
          }
          *v13 = 0;
          v39 = v11;
        }
LABEL_16:
        v15 = strlen(v12);
        if ( v15 != 0 && v12[v15 - 1] == 13 )
          v12[v15 - 1] = 0;
        for ( i = v12; ; ++i )
        {
          v17 = *i;
          if ( *i != 32 && v17 != 9 )
            break;
        }
        if ( v17 != 0 && v17 != 35 )
          break;
LABEL_63:
        if ( v10 >= v5 )
        {
          v4 = v39;
          goto LABEL_65;
        }
      }
      v18 = 0;
      if ( *v12 != 0 )
      {
        do
        {
          if ( v18 >= 8 )
            break;
          while ( 1 )
          {
            v19 = *v12;
            if ( *v12 != 32 && v19 != 9 )
              break;
            ++v12;
          }
          if ( v19 == 0 )
            break;
          v34[v18++] = v12;
          do
          {
            if ( v19 == 32 )
              break;
            if ( v19 == 9 )
              break;
            v19 = *++v12;
          }
          while ( v19 != 0 );
          if ( *v12 == 0 )
            break;
          *v12++ = 0;
        }
        while ( *v12 != 0 );
        if ( v18 == 6 )
        {
          v20 = 0;
          while ( 1 )
          {
            v21 = *(_BYTE *)(v34[0] + v20++);
            if ( v21 != aTask[v20 - 1] )
              break;
            if ( v20 == 5 )
            {
              v22 = String;
              EndPtr = nullptr;
              if ( String != nullptr && *String != 0 )
              {
                v23 = strtol(String, &EndPtr, 10);
                v24 = v23;
                if ( EndPtr != v22 && *EndPtr == 0 && v23 != 0x80000000 )
                {
                  v25 = v36;
                  EndPtr = nullptr;
                  if ( v36 != nullptr && *v36 != 0 )
                  {
                    v26 = strtol(v36, &EndPtr, 10);
                    v27 = v26;
                    if ( EndPtr != v25 && *EndPtr == 0 && v26 != 0x80000000 )
                    {
                      v28 = v37;
                      EndPtr = nullptr;
                      if ( v37 != nullptr && *v37 != 0 )
                      {
                        v29 = strtol(v37, &EndPtr, 10);
                        v30 = v29;
                        if ( EndPtr != v28 && *EndPtr == 0 && v29 != 0x80000000 )
                        {
                          v31 = v38;
                          EndPtr = nullptr;
                          if ( v38 != nullptr && *v38 != 0 )
                          {
                            v32 = strtol(v38, &EndPtr, 10);
                            if ( EndPtr != v31
                              && *EndPtr == 0
                              && v32 != 0x80000000
                              && (int)sub_140001430((const char *)v34[1], v24, v27, v30, v32) > 0 )
                            {
                              v11 = v39;
                              goto LABEL_63;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
              break;
            }
          }
        }
      }
      sub_140001330("ERR task %d\n", v9);
      v4 = v39;
      v33 = 2;
    }
    else
    {
LABEL_65:
      v33 = 0;
      if ( (unsigned int)sub_140001560() == 0 )
      {
        puts("ERR mem");
        v33 = 3;
      }
    }
    free(v4);
    return v33;
  }
  else
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140002010 sub_140002010 (size=105) ----
__int64 __fastcall sub_140002010(const char *a1, int *a2)
{
  int v4; // eax
  char *EndPtr; // [rsp+30h] [rbp+8h] BYREF

  EndPtr = nullptr;
  if ( a1 == nullptr )
    return 0;
  if ( *a1 == 0 )
    return 0;
  v4 = strtol(a1, &EndPtr, 10);
  if ( EndPtr == a1 || *EndPtr != 0 || v4 == 0x80000000 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140002080 sub_140002080 (size=173) ----
char *__fastcall sub_140002080(_QWORD *a1)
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

// ---- 0x140002130 StartAddress (size=31) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

// ---- 0x140002150 sub_140002150 (size=130) ----
_QWORD *__fastcall sub_140002150(__int64 a1, __int64 a2)
{
  _QWORD *v4; // rax
  _QWORD *v5; // rbx
  LPVOID Fiber; // rax

  v4 = malloc(0x20u);
  v5 = v4;
  if ( v4 == nullptr )
    return nullptr;
  v4[1] = a1;
  v4[2] = a2;
  *((_DWORD *)v4 + 6) = 0;
  Fiber = CreateFiber(0x10000u, (LPFIBER_START_ROUTINE)StartAddress, v4);
  *v5 = Fiber;
  if ( Fiber == nullptr )
  {
    free(v5);
    return nullptr;
  }
  return v5;
}

// ---- 0x1400021E0 sub_1400021E0 (size=48) ----
void __fastcall sub_1400021E0(void **Block)
{
  void *v2; // rcx

  if ( Block != nullptr && *((_DWORD *)Block + 6) == 0 )
  {
    v2 = *Block;
    if ( v2 != nullptr )
      DeleteFiber(v2);
    free(Block);
  }
}

// ---- 0x140002210 sub_140002210 (size=61) ----
LPVOID *sub_140002210()
{
  LPVOID *result; // rax

  if ( lpFiber == nullptr )
  {
    result = (LPVOID *)ConvertThreadToFiber(nullptr);
    lpFiber = result;
    if ( result == nullptr )
      return result;
    dword_140008740 = 1;
  }
  return &lpFiber;
}

// ---- 0x140002250 sub_140002250 (size=10) ----
void __fastcall sub_140002250(LPVOID *a1)
{
  SwitchToFiber(*a1);
}

