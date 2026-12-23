// ---- 0x140001070 sub_140001070 (size=130) ----
void __fastcall __noreturn sub_140001070(int a1)
{
  char *v1; // rbx
  int v2; // esi
  int v3; // edi
  int v4; // ecx

  v1 = (char *)&unk_140004120 + 48 * a1;
  v2 = *((_DWORD *)v1 + 5);
  if ( v2 > 0 )
  {
    v3 = 0;
    do
    {
      sub_140001010("run %s %d\n", v1, v3++);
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
      SwitchToFiber(*(LPVOID *)qword_1400067A0);
      v2 = *((_DWORD *)v1 + 5);
    }
    while ( v3 < v2 );
  }
  while ( 1 )
    ;
}

// ---- 0x140001100 main (size=3055) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // rsi
  unsigned __int64 v5; // r13
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // rdi
  int v10; // eax
  char *v11; // rbp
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
  unsigned int v24; // r12d
  char *v25; // rbx
  int v26; // eax
  int v27; // r15d
  char *v28; // rbx
  int v29; // eax
  unsigned int v30; // r14d
  char *v31; // rbx
  int v32; // eax
  int v33; // ebp
  char *v34; // rsi
  size_t v35; // rax
  __int64 v36; // r8
  char v37; // dl
  unsigned __int8 v38; // dl
  __int64 v39; // rcx
  _OWORD *v40; // rbx
  int v41; // r12d
  int v42; // r11d
  int v43; // edi
  _QWORD *v44; // rbx
  __int64 v45; // r14
  LPVOID Fiber; // rax
  __int64 v47; // rdx
  __int64 v48; // r8
  __int64 v49; // rcx
  int v50; // r15d
  __int64 v51; // r14
  int v52; // r11d
  int v53; // r9d
  int v54; // r8d
  int v55; // eax
  __int64 v56; // rsi
  unsigned __int64 v57; // rdi
  unsigned __int64 v58; // rcx
  int v59; // edx
  bool v60; // cf
  __int64 v61; // rdi
  unsigned __int64 v62; // r10
  __int64 v63; // r8
  int v64; // edx
  unsigned __int64 v65; // rcx
  bool v66; // cf
  __int64 v67; // rcx
  char *v68; // r8
  __int64 v69; // rdx
  __int128 v70; // xmm2
  __int64 v71; // xmm3_8
  __int64 v72; // rdx
  __int64 v73; // r8
  __int64 v74; // rcx
  __int64 v75; // rdx
  __int64 v76; // r8
  __int64 v77; // rcx
  __int64 v78; // rdi
  char *v79; // rbx
  LPVOID *v80; // rcx
  int v81; // r9d
  __int64 v82; // r8
  __int64 v83; // rcx
  __int64 v84; // rdx
  int v85; // r11d
  __int64 v86; // r10
  unsigned __int64 v87; // r8
  __int64 v88; // r9
  int v89; // ecx
  unsigned __int64 v90; // rdx
  bool v91; // cf
  __int64 v92; // xmm3_8
  __int128 v93; // xmm2
  __int64 v94; // rdx
  __int64 v95; // r8
  __int64 v96; // rcx
  int j; // edi
  __int64 v98; // rsi
  __int64 v99; // rbx
  int v100; // [rsp+34h] [rbp-94h]
  __int64 v101; // [rsp+40h] [rbp-88h]
  char *Str; // [rsp+48h] [rbp-80h]
  char *String; // [rsp+50h] [rbp-78h]
  char *v104; // [rsp+58h] [rbp-70h]
  char *v105; // [rsp+60h] [rbp-68h]
  char *v106; // [rsp+68h] [rbp-60h]
  int v107; // [rsp+D0h] [rbp+8h]
  char *Block; // [rsp+D8h] [rbp+10h]
  char *v109; // [rsp+E0h] [rbp+18h]
  char *EndPtr; // [rsp+E8h] [rbp+20h] BYREF

  v3 = 4096;
  v109 = (char *)malloc(0x1000u);
  v4 = v109;
  if ( v109 == nullptr )
  {
LABEL_14:
    puts("ERR mem");
    return 3;
  }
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
      v109 = v6;
    }
    v7 = _acrt_iob_func(0);
    v8 = fread(&v4[v5], 1u, v3 - v5, v7);
    v5 += v8;
  }
  while ( v8 != 0 );
  if ( v4 == nullptr )
    goto LABEL_14;
  v9 = 0;
  v10 = 0;
  v11 = v4;
  Block = v4;
  if ( v5 != 0 )
  {
    while ( 1 )
    {
      v12 = &v11[v9];
      v107 = v10 + 1;
      if ( v9 < v5 )
      {
        while ( 1 )
        {
          v13 = &v4[v9++];
          if ( *v13 == 10 )
            break;
          if ( v9 >= v5 )
            goto LABEL_16;
        }
        *v13 = 0;
        Block = v11;
        v109 = v4;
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
LABEL_75:
      if ( v9 >= v5 )
        goto LABEL_78;
      v10 = v107;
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
        *(&v101 + v18++) = (__int64)v12;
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
          v21 = *(_BYTE *)(v101 + v20++);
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
                v25 = v104;
                EndPtr = nullptr;
                if ( v104 != nullptr && *v104 != 0 )
                {
                  v26 = strtol(v104, &EndPtr, 10);
                  v27 = v26;
                  if ( EndPtr != v25 && *EndPtr == 0 && v26 != 0x80000000 )
                  {
                    v28 = v105;
                    EndPtr = nullptr;
                    if ( v105 != nullptr && *v105 != 0 )
                    {
                      v29 = strtol(v105, &EndPtr, 10);
                      v30 = v29;
                      if ( EndPtr != v28 && *EndPtr == 0 && v29 != 0x80000000 )
                      {
                        v31 = v106;
                        EndPtr = nullptr;
                        if ( v106 != nullptr && *v106 != 0 )
                        {
                          v32 = strtol(v106, &EndPtr, 10);
                          v33 = v32;
                          if ( EndPtr != v31 && *EndPtr == 0 && v32 != 0x80000000 )
                          {
                            v34 = Str;
                            v35 = strlen(Str);
                            if ( v35 - 1 <= 0xE )
                            {
                              v36 = 0;
                              while ( 1 )
                              {
                                v37 = Str[v36];
                                if ( (unsigned __int8)(v37 - 97) > 0x19u )
                                {
                                  v38 = v37 - 48;
                                  if ( v38 > 0x2Fu )
                                    break;
                                  v39 = 0x87FFFFFE03FFLL;
                                  if ( !_bittest64(&v39, v38) )
                                    break;
                                }
                                if ( ++v36 >= v35 )
                                {
                                  if ( v24 < 8
                                    && v27 >= 1
                                    && v27 <= 1000
                                    && v30 <= 0x3E8
                                    && v33 >= 1
                                    && v33 <= 1000
                                    && dword_140004720 < 32 )
                                  {
                                    v40 = (_OWORD *)((char *)&unk_140004120 + 48 * dword_140004720);
                                    *v40 = 0;
                                    v40[1] = 0;
                                    v40[2] = 0;
                                    memcpy(v40, v34, v35 + 1);
                                    v4 = v109;
                                    *((_DWORD *)v40 + 6) = v30;
                                    *((_DWORD *)v40 + 5) = v27;
                                    *((_DWORD *)v40 + 7) = v33;
                                    v11 = Block;
                                    *((_QWORD *)v40 + 5) = 0;
                                    *((_DWORD *)v40 + 4) = v24;
                                    ++dword_140004720;
                                    goto LABEL_75;
                                  }
                                  goto LABEL_77;
                                }
                              }
                            }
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
LABEL_77:
    sub_140001010("ERR task %d\n", v107);
    v41 = 2;
    goto LABEL_138;
  }
LABEL_78:
  if ( lpFiber != nullptr )
    goto LABEL_82;
  lpFiber = ConvertThreadToFiber(nullptr);
  if ( lpFiber != nullptr )
  {
    dword_1400067C0 = 1;
LABEL_82:
    v42 = 0;
    qword_140004F24 = 0;
    v43 = 0;
    qword_140004F44 = 0;
    qword_1400067A0 = (__int64)&lpFiber;
    qword_140004F64 = 0;
    qword_140004F2C = 0;
    qword_140004F4C = 0;
    qword_140004F6C = 0;
    qword_140004F34 = 0;
    qword_140004F54 = 0;
    qword_140004F74 = 0;
    qword_140004F3C = 0;
    qword_140004F5C = 0;
    qword_140004F7C = 0;
    dword_140006788 = 0;
    qword_140006790 = 0;
    qword_140006798 = 0;
    if ( dword_140004720 <= 0 )
      goto LABEL_87;
    do
    {
      v44 = malloc(0x20u);
      v45 = 48LL * v43;
      if ( v44 == nullptr )
        goto LABEL_104;
      v44[1] = sub_140001070;
      v44[2] = v43;
      *((_DWORD *)v44 + 6) = 0;
      Fiber = CreateFiber(0x10000u, StartAddress, v44);
      *v44 = Fiber;
      if ( Fiber == nullptr )
      {
        free(v44);
LABEL_104:
        *(_QWORD *)((char *)&unk_140004120 + v45 + 40) = 0;
        goto LABEL_105;
      }
      v47 = *((int *)&unk_140004120 + 12 * v43 + 4);
      *(_QWORD *)((char *)&unk_140004120 + v45 + 40) = v44;
      Block = v11;
      v48 = 4 * v47;
      v49 = *((int *)&unk_140004120 + v47 + 905);
      *((_DWORD *)&unk_140004120 + 64 * v47 + v49 + 385) = v43;
      *(_DWORD *)((char *)&unk_140004120 + v48 + 3620) = ((int)v49 + 1) % 64;
      ++v43;
      ++*(_DWORD *)((char *)&unk_140004120 + v48 + 3652);
    }
    while ( v43 < dword_140004720 );
    v42 = dword_140006788;
    Block = v11;
LABEL_87:
    v50 = dword_140004720;
    v41 = 0;
    if ( dword_140004720 > 0 )
    {
      while ( 2 )
      {
        if ( v42 > 0 )
        {
          do
          {
            if ( qword_140004F88 > (unsigned __int64)qword_140006790 )
              break;
            v51 = dword_140004F98;
            v52 = v42 - 1;
            v53 = 0;
            dword_140006788 = v52;
            qword_140004F88 = *((_QWORD *)&unk_140004120 + 3 * v52 + 461);
            unk_140004F90 = *(_OWORD *)((char *)&unk_140004120 + 24 * v52 + 3696);
            while ( 1 )
            {
              v54 = 2 * v53;
              v55 = v53;
              if ( 2 * v53 + 1 < v52 )
              {
                v56 = 24LL * v53;
                v57 = *(_QWORD *)((char *)&unk_140004120 + v56 + 3688);
                v58 = *((_QWORD *)&unk_140004120 + 3 * v54 + 464);
                v59 = 0;
                v60 = v58 < v57;
                if ( v58 == v57 )
                  v60 = *((_QWORD *)&unk_140004120 + 3 * v54 + 465) < *(_QWORD *)((char *)&unk_140004120 + v56 + 3696);
                LOBYTE(v59) = v60;
                if ( v59 != 0 )
                  v55 = 2 * v53 + 1;
              }
              if ( 2 * v53 + 2 < v52 )
              {
                v61 = 24LL * v55;
                v62 = *(_QWORD *)((char *)&unk_140004120 + v61 + 3688);
                v63 = 24LL * v54;
                v64 = 0;
                v65 = *(_QWORD *)((char *)&unk_140004120 + v63 + 3736);
                v66 = v65 < v62;
                if ( v65 == v62 )
                  v66 = *(_QWORD *)((char *)&unk_140004120 + v63 + 3744) < *(_QWORD *)((char *)&unk_140004120
                                                                                     + v61
                                                                                     + 3696);
                LOBYTE(v64) = v66;
                if ( v64 != 0 )
                  v55 = 2 * v53 + 2;
              }
              if ( v55 == v53 )
                break;
              v67 = v53;
              v53 = v55;
              v68 = (char *)&unk_140004120 + 24 * v67;
              v69 = 3LL * v55;
              v70 = *(_OWORD *)(v68 + 3688);
              v71 = *((_QWORD *)v68 + 463);
              *(_OWORD *)(v68 + 3688) = *(_OWORD *)((char *)&unk_140004120 + 24 * v55 + 3688);
              *((_QWORD *)v68 + 463) = *((_QWORD *)&unk_140004120 + 3 * v55 + 463);
              *(_OWORD *)((char *)&unk_140004120 + 8 * v69 + 3688) = v70;
              *((_QWORD *)&unk_140004120 + v69 + 463) = v71;
            }
            v72 = *((int *)&unk_140004120 + 12 * v51 + 4);
            v73 = 4 * v72;
            v74 = *((int *)&unk_140004120 + v72 + 905);
            *((_DWORD *)&unk_140004120 + 64 * v72 + v74 + 385) = v51;
            *(_DWORD *)((char *)&unk_140004120 + v73 + 3620) = ((int)v74 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_140004120 + v73 + 3652);
            v42 = dword_140006788;
          }
          while ( dword_140006788 > 0 );
          v11 = Block;
        }
        v75 = 7;
        if ( SHIDWORD(qword_140004F7C) > 0
          || (v75 = 6, (int)qword_140004F7C > 0)
          || (v75 = 5, SHIDWORD(qword_140004F74) > 0)
          || (v75 = 4, (int)qword_140004F74 > 0)
          || (v75 = 3, SHIDWORD(qword_140004F6C) > 0)
          || (v75 = 2, (int)qword_140004F6C > 0)
          || (v75 = 1, SHIDWORD(qword_140004F64) > 0) )
        {
LABEL_117:
          v76 = 4 * v75;
          v77 = *((int *)&unk_140004120 + v75 + 897);
          v78 = *((int *)&unk_140004120 + 64 * v75 + v77 + 385);
          *(_DWORD *)((char *)&unk_140004120 + v76 + 3588) = ((int)v77 + 1) % 64;
          --*(_DWORD *)((char *)&unk_140004120 + v76 + 3652);
          v79 = (char *)&unk_140004120 + 48 * v78;
          v80 = *((LPVOID **)v79 + 5);
          *((_DWORD *)v79 + 9) = 0;
          SwitchToFiber(*v80);
          if ( *((_DWORD *)v79 + 8) != 0 )
          {
            sub_140001010("done %s %llu\n", (const char *)&unk_140004120 + 48 * v78, qword_140006790);
            --v50;
          }
          else if ( *((_DWORD *)v79 + 9) != 0 )
          {
            v81 = dword_140006788;
            v82 = qword_140006798;
            v83 = 3LL * dword_140006788;
            ++qword_140006798;
            v84 = qword_140006790 + *((int *)v79 + 7);
            ++dword_140006788;
            *((_QWORD *)&unk_140004120 + v83 + 461) = v84;
            *((_QWORD *)&unk_140004120 + v83 + 462) = v82;
            *((_DWORD *)&unk_140004120 + 2 * v83 + 926) = v78;
            *((_DWORD *)&unk_140004120 + 2 * v83 + 927) = v100;
            if ( v81 > 0 )
            {
              do
              {
                v85 = (v81 - 1) / 2;
                v86 = 24LL * v85;
                v87 = *(_QWORD *)((char *)&unk_140004120 + v86 + 3688);
                v88 = 24LL * (unsigned int)v81;
                v89 = 0;
                v90 = *(_QWORD *)((char *)&unk_140004120 + v88 + 3688);
                v91 = v90 < v87;
                if ( v90 == v87 )
                  v91 = *(_QWORD *)((char *)&unk_140004120 + v88 + 3696) < *(_QWORD *)((char *)&unk_140004120
                                                                                     + v86
                                                                                     + 3696);
                LOBYTE(v89) = v91;
                if ( v89 == 0 )
                  break;
                v92 = *(_QWORD *)((char *)&unk_140004120 + v88 + 3704);
                v93 = *(_OWORD *)((char *)&unk_140004120 + v88 + 3688);
                *(_OWORD *)((char *)&unk_140004120 + v88 + 3688) = *(_OWORD *)((char *)&unk_140004120 + v86 + 3688);
                *(_QWORD *)((char *)&unk_140004120 + v88 + 3704) = *(_QWORD *)((char *)&unk_140004120 + v86 + 3704);
                v81 = v85;
                *(_OWORD *)((char *)&unk_140004120 + v86 + 3688) = v93;
                *(_QWORD *)((char *)&unk_140004120 + v86 + 3704) = v92;
              }
              while ( v85 > 0 );
            }
          }
          else
          {
            v94 = *((int *)v79 + 4);
            v95 = 4 * v94;
            v96 = *((int *)&unk_140004120 + v94 + 905);
            *((_DWORD *)&unk_140004120 + 64 * v94 + v96 + 385) = v78;
            *(_DWORD *)((char *)&unk_140004120 + v95 + 3620) = ((int)v96 + 1) % 64;
            ++*(_DWORD *)((char *)&unk_140004120 + v95 + 3652);
          }
          ++qword_140006790;
          v42 = dword_140006788;
        }
        else
        {
          if ( (int)qword_140004F64 > 0 )
          {
            v75 = 0;
            goto LABEL_117;
          }
          Block = v11;
          if ( v42 == 0 )
            break;
          qword_140006790 = qword_140004F88;
          Block = v11;
        }
        if ( v50 <= 0 )
          break;
        continue;
      }
    }
    sub_140001010("ticks %llu\n", qword_140006790);
    for ( j = 0; j < dword_140004720; *((_QWORD *)&unk_140004120 + v98 + 5) = 0 )
    {
      v98 = 6LL * j;
      v99 = *((_QWORD *)&unk_140004120 + 6 * j + 5);
      if ( v99 != 0 && *(_DWORD *)(v99 + 24) == 0 )
      {
        if ( *(_QWORD *)v99 != 0 )
          DeleteFiber(*(LPVOID *)v99);
        free((void *)v99);
      }
      ++j;
    }
    goto LABEL_138;
  }
  qword_1400067A0 = 0;
LABEL_105:
  puts("ERR mem");
  v41 = 3;
LABEL_138:
  free(Block);
  return v41;
}

// ---- 0x140001CF0 StartAddress (size=31) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

