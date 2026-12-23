// ---- 0x140001070 main (size=2836) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rbx
  char *v4; // rdi
  __int64 v5; // r14
  unsigned __int64 v6; // r12
  char *v7; // rax
  FILE *v8; // rax
  size_t v9; // rax
  int v10; // r15d
  unsigned __int64 v11; // r13
  int v12; // esi
  char *v13; // rcx
  char *v14; // rdx
  unsigned __int64 v15; // rdi
  const char *v16; // rbx
  char *v17; // rax
  size_t v19; // rax
  char v20; // al
  __int64 v21; // rcx
  char v22; // al
  char *v23; // rbx
  __int64 v24; // rdi
  char *v25; // rbx
  unsigned int v26; // eax
  int v27; // r8d
  unsigned int v28; // ecx
  unsigned __int8 v29; // al
  char *v30; // rdx
  __int64 v31; // r8
  __int64 v32; // rcx
  char v33; // al
  char *v34; // rbx
  unsigned int v35; // edi
  char *v36; // rbx
  unsigned __int64 v37; // rdx
  __int64 v38; // rcx
  __int64 v39; // rcx
  char v40; // al
  char *v41; // rbx
  __int64 v42; // rax
  __int64 v43; // r8
  __int64 v44; // rcx
  char v45; // al
  char *v46; // rbx
  unsigned int v47; // esi
  char *v48; // rbx
  int v49; // edi
  char *v50; // rbx
  unsigned int v51; // r8d
  __int64 v52; // rdx
  __int64 v53; // r8
  __int64 v54; // rcx
  __int64 v55; // rcx
  char v56; // al
  char *v57; // rbx
  __int64 v58; // rax
  __int64 v59; // rcx
  char v60; // al
  __int64 v61; // r8
  int v62; // r10d
  int v63; // r11d
  __int64 j; // rdx
  __int64 v65; // rcx
  __int64 v66; // rcx
  int v67; // edx
  __int64 v68; // r9
  __int64 v69; // rcx
  __int64 k; // rdx
  __int64 v71; // rax
  __int64 v72; // rax
  __int64 v73; // rcx
  __int64 v74; // rax
  __int64 v75; // rcx
  __int64 v76; // rax
  __int64 v77; // rcx
  __int64 v78; // rax
  __int64 v79; // rcx
  char v80; // al
  const char *v81; // rcx
  __int64 v82; // [rsp+30h] [rbp-D0h]
  char *String; // [rsp+38h] [rbp-C8h]
  char *v84; // [rsp+40h] [rbp-C0h]
  char *v85; // [rsp+48h] [rbp-B8h]
  _QWORD v86[512]; // [rsp+70h] [rbp-90h]
  char *i; // [rsp+10B0h] [rbp+FB0h]
  char *v88; // [rsp+10B8h] [rbp+FB8h]
  char *EndPtr; // [rsp+10C0h] [rbp+FC0h] BYREF

  v3 = 4096;
  v88 = (char *)malloc(0x1000u);
  v4 = v88;
  if ( v88 != nullptr )
  {
    v5 = 0;
    v6 = 0;
    do
    {
      if ( v6 == v3 )
      {
        v3 *= 2LL;
        v7 = (char *)realloc(v4, v3);
        if ( v7 == nullptr )
        {
          free(v4);
          goto LABEL_15;
        }
        v4 = v7;
        v88 = v7;
      }
      v8 = _acrt_iob_func(0);
      v9 = fread(&v4[v6], 1u, v3 - v6, v8);
      v6 += v9;
    }
    while ( v9 != 0 );
    if ( v4 == nullptr )
      goto LABEL_15;
    v10 = 0;
    v11 = 0;
    memset(byte_140004920, 0, sizeof(byte_140004920));
    memset(qword_140004120, 0, sizeof(qword_140004120));
    v12 = 0;
    qword_140012928 = 0;
    dword_140012938 = 0;
    qword_140012920 = 0;
    qword_140012930 = 0;
    if ( v6 != 0 )
    {
      v13 = v88;
      v14 = v88;
      for ( i = v88; ; v14 = i )
      {
        v15 = 0;
        v16 = &v14[v11];
        if ( v11 < v6 )
        {
          while ( 1 )
          {
            v17 = &v13[v11++];
            if ( *v17 == 10 )
              break;
            if ( v11 >= v6 )
              goto LABEL_17;
          }
          *v17 = 0;
          i = v14;
          v88 = v13;
        }
LABEL_17:
        v19 = strlen(v16);
        if ( v19 != 0 && v16[v19 - 1] == 13 )
          v16[v19 - 1] = 0;
        if ( *v16 != 0 )
        {
          do
          {
            if ( v15 >= 8 )
              break;
            while ( 1 )
            {
              v20 = *v16;
              if ( *v16 != 32 && v20 != 9 )
                break;
              ++v16;
            }
            if ( v20 == 0 )
              break;
            *(&v82 + v15++) = (__int64)v16;
            do
            {
              if ( v20 == 32 )
                break;
              if ( v20 == 9 )
                break;
              v20 = *++v16;
            }
            while ( v20 != 0 );
            if ( *v16 == 0 )
              break;
            *v16++ = 0;
          }
          while ( *v16 != 0 );
          if ( v15 != 0 )
            break;
        }
LABEL_169:
        if ( v11 >= v6 )
          goto LABEL_177;
        v13 = v88;
      }
      v21 = 0;
      do
      {
        v22 = *(_BYTE *)(v82 + v21++);
        if ( v22 != aNew[v21 - 1] )
        {
          v32 = 0;
          do
          {
            v33 = *(_BYTE *)(v82 + v32++);
            if ( v33 != aSet[v32 - 1] )
            {
              v39 = 0;
              do
              {
                v40 = *(_BYTE *)(v82 + v39++);
                if ( v40 != aGet[v39 - 1] )
                {
                  v44 = 0;
                  do
                  {
                    v45 = *(_BYTE *)(v82 + v44++);
                    if ( v45 != aLink[v44 - 1] )
                    {
                      v55 = 0;
                      do
                      {
                        v56 = *(_BYTE *)(v82 + v55++);
                        if ( v56 != aDrop[v55 - 1] )
                        {
                          v59 = 0;
                          do
                          {
                            v60 = *(_BYTE *)(v82 + v59++);
                            if ( v60 != aCollect[v59 - 1] )
                            {
                              v79 = 0;
                              while ( 1 )
                              {
                                v80 = *(_BYTE *)(v82 + v79++);
                                if ( v80 != aStat[v79 - 1] )
                                  goto LABEL_175;
                                if ( v79 == 5 )
                                {
                                  if ( v15 != 1 )
                                    goto LABEL_175;
                                  sub_140001010("stat live=%u bytes=%llu barriers=%llu\n", v12, v5, qword_140012920);
                                  goto LABEL_168;
                                }
                              }
                            }
                          }
                          while ( v59 != 8 );
                          if ( v15 != 1 )
                            goto LABEL_175;
                          v61 = 0;
                          v62 = 0;
                          v63 = 0;
                          for ( j = 0; j != 256; j += 2 )
                          {
                            v65 = qword_140004120[j];
                            if ( v65 != 0 && *(_BYTE *)(v65 + 13) == 0 )
                            {
                              v86[v61] = v65;
                              v61 = (unsigned int)(v61 + 1);
                              ++v62;
                              *(_BYTE *)(v65 + 13) = 1;
                            }
                            v66 = qword_140004120[j + 1];
                            if ( v66 != 0 && *(_BYTE *)(v66 + 13) == 0 )
                            {
                              v86[v61] = v66;
                              v61 = (unsigned int)(v61 + 1);
                              ++v62;
                              *(_BYTE *)(v66 + 13) = 1;
                            }
                          }
                          while ( (_DWORD)v61 != 0 )
                          {
                            v61 = (unsigned int)(v61 - 1);
                            v67 = 0;
                            v68 = v86[v61];
                            if ( *(_BYTE *)(v68 + 14) != 0 )
                            {
                              do
                              {
                                v69 = *(_QWORD *)(v68 + 8LL * v67 + 16);
                                if ( v69 != 0 && *(_BYTE *)(v69 + 13) == 0 )
                                {
                                  v86[v61] = v69;
                                  v61 = (unsigned int)(v61 + 1);
                                  ++v62;
                                  *(_BYTE *)(v69 + 13) = 1;
                                }
                                ++v67;
                              }
                              while ( v67 < *(unsigned __int8 *)(v68 + 14) );
                            }
                          }
                          for ( k = 0; k != 512; k += 4 )
                          {
                            v71 = 112 * k;
                            if ( byte_140004920[112 * k + 12] != 0 )
                            {
                              if ( byte_140004920[v71 + 13] != 0 )
                              {
                                byte_140004920[v71 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v71 + 12] = 0;
                                v72 = byte_140004920[v71 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v72];
                                qword_140012928 = v5;
                              }
                            }
                            v73 = 112 * (k + 1);
                            if ( byte_140004920[v73 + 12] != 0 )
                            {
                              if ( byte_140004920[v73 + 13] != 0 )
                              {
                                byte_140004920[v73 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v73 + 12] = 0;
                                v74 = byte_140004920[v73 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v74];
                                qword_140012928 = v5;
                              }
                            }
                            v75 = 112 * (k + 2);
                            if ( byte_140004920[v75 + 12] != 0 )
                            {
                              if ( byte_140004920[v75 + 13] != 0 )
                              {
                                byte_140004920[v75 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v75 + 12] = 0;
                                v76 = byte_140004920[v75 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v76];
                                qword_140012928 = v5;
                              }
                            }
                            v77 = 112 * (k + 3);
                            if ( byte_140004920[v77 + 12] != 0 )
                            {
                              if ( byte_140004920[v77 + 13] != 0 )
                              {
                                byte_140004920[v77 + 13] = 0;
                              }
                              else
                              {
                                --v12;
                                byte_140004920[v77 + 12] = 0;
                                v78 = byte_140004920[v77 + 15];
                                ++v63;
                                dword_140012938 = v12;
                                v5 -= qword_140003250[v78];
                                qword_140012928 = v5;
                              }
                            }
                          }
                          v10 = 0;
                          sub_140001010("collect marked=%u freed=%u live=%u bytes=%llu\n", v62, v63, v12, v5);
                          goto LABEL_168;
                        }
                      }
                      while ( v55 != 5 );
                      if ( v15 != 2 )
                        goto LABEL_175;
                      v57 = String;
                      EndPtr = nullptr;
                      if ( String == nullptr )
                        goto LABEL_175;
                      if ( *String == 0 )
                        goto LABEL_175;
                      v58 = strtoll(String, &EndPtr, 10);
                      if ( EndPtr == v57 || *EndPtr != 0 )
                        goto LABEL_175;
                      if ( (unsigned int)v58 <= 0xFF && qword_140004120[(int)v58] != 0 )
                      {
                        qword_140004120[(int)v58] = 0;
                        sub_140001010("drop %lld\n", v58);
                        goto LABEL_168;
                      }
                      goto LABEL_172;
                    }
                  }
                  while ( v44 != 5 );
                  if ( v15 != 4 )
                    goto LABEL_175;
                  v46 = String;
                  EndPtr = nullptr;
                  if ( String == nullptr )
                    goto LABEL_175;
                  if ( *String == 0 )
                    goto LABEL_175;
                  v47 = strtoll(String, &EndPtr, 10);
                  if ( EndPtr == v46 )
                    goto LABEL_175;
                  if ( *EndPtr != 0 )
                    goto LABEL_175;
                  v48 = v84;
                  EndPtr = nullptr;
                  if ( v84 == nullptr )
                    goto LABEL_175;
                  if ( *v84 == 0 )
                    goto LABEL_175;
                  v49 = strtoll(v84, &EndPtr, 10);
                  if ( EndPtr == v48 )
                    goto LABEL_175;
                  if ( *EndPtr != 0 )
                    goto LABEL_175;
                  v50 = v85;
                  EndPtr = nullptr;
                  if ( v85 == nullptr )
                    goto LABEL_175;
                  if ( *v85 == 0 )
                    goto LABEL_175;
                  v51 = strtoll(v85, &EndPtr, 10);
                  if ( EndPtr == v50 || *EndPtr != 0 )
                    goto LABEL_175;
                  if ( v47 > 0xFF )
                    goto LABEL_172;
                  v52 = qword_140004120[v47];
                  if ( v52 == 0 )
                    goto LABEL_172;
                  if ( v49 < 0 || v49 >= *(unsigned __int8 *)(v52 + 14) )
                  {
                    v81 = "ERR child";
                  }
                  else
                  {
                    if ( v51 == -1 )
                    {
                      v53 = qword_140012920 + 1;
                      v54 = 0;
LABEL_113:
                      *(_QWORD *)(8LL * v49 + v52 + 16) = v54;
                      qword_140012920 = v53;
                      goto LABEL_168;
                    }
                    if ( v51 <= 0xFF )
                    {
                      v54 = qword_140004120[v51];
                      if ( v54 != 0 )
                      {
                        v53 = qword_140012920 + 1;
                        goto LABEL_113;
                      }
                    }
                    v81 = "ERR target";
                  }
                  goto LABEL_176;
                }
              }
              while ( v39 != 4 );
              if ( v15 != 2 )
                goto LABEL_175;
              v41 = String;
              EndPtr = nullptr;
              if ( String == nullptr )
                goto LABEL_175;
              if ( *String == 0 )
                goto LABEL_175;
              v42 = strtoll(String, &EndPtr, 10);
              if ( EndPtr == v41 || *EndPtr != 0 )
                goto LABEL_175;
              if ( (unsigned int)v42 <= 0xFF )
              {
                v43 = qword_140004120[(int)v42];
                if ( v43 != 0 )
                {
                  sub_140001010("get %lld %u\n", v42, *(_DWORD *)(v43 + 8));
                  goto LABEL_168;
                }
              }
LABEL_172:
              v81 = "ERR slot";
              goto LABEL_176;
            }
          }
          while ( v32 != 4 );
          if ( v15 == 3 )
          {
            v34 = String;
            EndPtr = nullptr;
            if ( String != nullptr && *String != 0 )
            {
              v35 = strtoll(String, &EndPtr, 10);
              if ( EndPtr != v34 && *EndPtr == 0 )
              {
                v36 = v84;
                EndPtr = nullptr;
                if ( v84 != nullptr && *v84 != 0 )
                {
                  v37 = strtoll(v84, &EndPtr, 10);
                  if ( EndPtr != v36 && *EndPtr == 0 && v37 <= 0xFFFFFFFF )
                  {
                    if ( v35 <= 0xFF )
                    {
                      v38 = qword_140004120[v35];
                      if ( v38 != 0 )
                      {
                        *(_DWORD *)(v38 + 8) = v37;
                        goto LABEL_168;
                      }
                    }
                    goto LABEL_172;
                  }
                }
              }
            }
          }
          goto LABEL_175;
        }
      }
      while ( v21 != 4 );
      if ( v15 == 3 )
      {
        v23 = String;
        EndPtr = nullptr;
        if ( String != nullptr && *String != 0 )
        {
          v24 = strtoll(String, &EndPtr, 10);
          if ( EndPtr != v23 && *EndPtr == 0 )
          {
            v25 = v84;
            EndPtr = nullptr;
            if ( v84 != nullptr && *v84 != 0 )
            {
              v26 = strtoll(v84, &EndPtr, 10);
              v27 = v26;
              if ( EndPtr != v25 && *EndPtr == 0 && (unsigned int)v24 <= 0xFF && v26 <= 0xC )
              {
                v28 = 0;
                while ( byte_140004920[112 * v28 + 12] != 0 )
                {
                  if ( byte_140004920[112 * v28 + 124] == 0 )
                  {
                    ++v28;
LABEL_57:
                    if ( v28 == 512 )
                    {
                      puts("ERR oom");
                      v10 = 5;
                      goto LABEL_177;
                    }
                    break;
                  }
                  if ( byte_140004920[112 * v28 + 236] == 0 )
                  {
                    v28 += 2;
                    goto LABEL_57;
                  }
                  if ( byte_140004920[112 * v28 + 348] == 0 )
                  {
                    v28 += 3;
                    goto LABEL_57;
                  }
                  v28 += 4;
                  if ( (int)v28 >= 512 )
                    goto LABEL_57;
                }
                v29 = 0;
                v30 = (char *)&byte_140004920[112 * v28];
                *(_OWORD *)v30 = 0;
                *((_OWORD *)v30 + 1) = 0;
                *((_OWORD *)v30 + 2) = 0;
                *((_OWORD *)v30 + 3) = 0;
                *((_OWORD *)v30 + 4) = 0;
                *((_OWORD *)v30 + 5) = 0;
                *((_OWORD *)v30 + 6) = 0;
                v30[12] = 1;
                v30[14] = v27;
                if ( v27 > 2 )
                  v29 = (v27 > 6) + 1;
                ++dword_140012938;
                v31 = qword_140012930 + 1;
                v30[15] = v29;
                *(_QWORD *)v30 = v31;
                qword_140012930 = v31;
                qword_140012928 += qword_140003250[v29];
                qword_140004120[(int)v24] = v30;
                sub_140001010("new %lld id=%llu\n", v24, v31);
LABEL_168:
                v12 = dword_140012938;
                v5 = qword_140012928;
                goto LABEL_169;
              }
            }
          }
        }
      }
LABEL_175:
      v81 = "ERR cmd";
LABEL_176:
      puts(v81);
      v10 = 2;
LABEL_177:
      v4 = i;
    }
    free(v4);
    return v10;
  }
  else
  {
LABEL_15:
    puts("ERR mem");
    return 3;
  }
}

