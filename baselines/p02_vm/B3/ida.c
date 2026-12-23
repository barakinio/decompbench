// ---- 0x140001070 sub_140001070 (size=173) ----
char *__fastcall sub_140001070(_QWORD *a1)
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
      v7 = _acrt_iob_func(0);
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

// ---- 0x140001120 main (size=3572) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  char *v12; // rsi
  unsigned __int64 v14; // r8
  int v15; // r14d
  int v16; // r15d
  __int64 v17; // rdi
  unsigned int v18; // r11d
  unsigned __int64 v19; // r12
  int v20; // eax
  unsigned __int64 v21; // rcx
  char v22; // dl
  unsigned __int64 v23; // rax
  __int64 v24; // rax
  char v25; // dl
  char *j; // rbx
  size_t v27; // rax
  char *v28; // rcx
  unsigned __int8 v29; // al
  char *v30; // rdx
  char *v31; // rax
  char *v32; // rsi
  int v33; // ecx
  __int64 v34; // rdi
  __int64 v35; // rdi
  size_t v36; // rax
  char *v37; // rcx
  unsigned __int8 v38; // al
  char *v39; // rdx
  char v40; // al
  const char *k; // rsi
  size_t v42; // rax
  char *v43; // rcx
  unsigned __int8 v44; // al
  char *v45; // rdx
  char v46; // al
  const char *v47; // rdi
  int v48; // ebx
  __int64 v49; // r15
  size_t v50; // rbx
  int v51; // r9d
  int v52; // r13d
  unsigned __int64 v53; // r14
  unsigned int v54; // esi
  __int64 v55; // r8
  __int64 v56; // rbx
  int v57; // ebx
  unsigned __int8 v58; // al
  __int64 v59; // rcx
  unsigned __int64 v60; // rax
  int v61; // edx
  _BOOL8 v62; // r8
  __int64 v63; // r11
  int v64; // ecx
  __int64 v65; // rax
  __int64 v66; // rdx
  __int64 v67; // rax
  FILE *v68; // rax
  __int64 v69; // rcx
  char v70; // al
  char *v71; // r14
  unsigned __int64 v72; // r15
  __int64 v73; // rbx
  __int64 v74; // r12
  unsigned __int64 v75; // rdi
  __int64 v76; // rcx
  unsigned __int64 v77; // r8
  char *v78; // rax
  unsigned __int64 v79; // r9
  __int64 v80; // rax
  unsigned __int64 v81; // r8
  char *v82; // r10
  char *v83; // r8
  int v84; // eax
  __int64 v85; // rdx
  __int64 v86; // rcx
  __int64 v87; // rcx
  int v88; // ecx
  __int64 v89; // rax
  __int64 v90; // r8
  __int64 v91; // rax
  __int64 v92; // rax
  __int64 v93; // r9
  char *v94; // [rsp+20h] [rbp-E0h]
  int v95; // [rsp+28h] [rbp-D8h]
  int i; // [rsp+2Ch] [rbp-D4h]
  _BYTE *Buffer; // [rsp+30h] [rbp-D0h]
  char *EndPtr; // [rsp+38h] [rbp-C8h] BYREF
  unsigned __int64 v99; // [rsp+40h] [rbp-C0h]
  _QWORD v100[16]; // [rsp+50h] [rbp-B0h] BYREF
  char Str[3248]; // [rsp+D0h] [rbp-30h] BYREF
  unsigned __int64 v102; // [rsp+DA0h] [rbp+CA0h] BYREF
  int v103; // [rsp+DA8h] [rbp+CA8h]

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc != 2 )
  {
LABEL_221:
    puts("ERR usage");
    return 2;
  }
  v9 = argv[1];
  v10 = 0;
  do
  {
    v11 = v9[v10++];
    if ( v11 != aAsm[v10 - 1] )
    {
      v69 = 0;
      do
      {
        v70 = v9[v69++];
        if ( v70 != aRun[v69 - 1] )
          goto LABEL_221;
      }
      while ( v69 != 4 );
      v102 = 0;
      v71 = sub_140001070(&v102);
      if ( v71 != nullptr )
      {
        v72 = v102;
        v73 = 0;
        v74 = 0;
        v75 = 0;
        memset(v100, 0, sizeof(v100));
        if ( v102 != 0 )
        {
          while ( 2 )
          {
            v76 = (unsigned __int8)v71[v75];
            v77 = ++v75;
            switch ( v76 )
            {
              case 0LL:
                free(v71);
                return 0;
              case 1LL:
                if ( ++v75 > v72 )
                  break;
                if ( (unsigned int)v73 >= 0x100 )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * v73 + 256] = (unsigned __int8)v71[v77];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 2LL:
                if ( v75 + 2 > v72 )
                  break;
                if ( (unsigned int)v73 >= 0x100 )
                  goto LABEL_218;
                v78 = &v71[v75];
                v75 += 2LL;
                *(_QWORD *)&Str[8 * v73 + 256] = (unsigned __int8)*v78
                                               | ((unsigned __int64)(unsigned __int8)v78[1] << 8);
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 3LL:
                if ( (unsigned int)(v73 - 1) > 0xFE )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * v73 + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 4LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                goto LABEL_213;
              case 5LL:
              case 6LL:
              case 7LL:
              case 8LL:
              case 9LL:
              case 11LL:
              case 12LL:
              case 13LL:
              case 14LL:
              case 15LL:
              case 17LL:
              case 18LL:
                if ( (unsigned int)v73 < 2 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                v79 = *(_QWORD *)&Str[8 * v73 + 256];
                v80 = (unsigned int)(v73 - 1);
                v81 = *(_QWORD *)&Str[8 * v80 + 256];
                v82 = &Str[8 * v80 + 256];
                switch ( (int)v76 )
                {
                  case 5:
                    *(_QWORD *)v82 = v79 + v81;
                    goto LABEL_213;
                  case 6:
                    *(_QWORD *)v82 = v81 - v79;
                    goto LABEL_213;
                  case 7:
                    *(_QWORD *)v82 = v79 * v81;
                    goto LABEL_213;
                  case 8:
                    if ( v79 == 0 )
                      goto LABEL_215;
                    *(_QWORD *)v82 = v81 / v79;
                    goto LABEL_213;
                  case 9:
                    if ( v79 == 0 )
                    {
LABEL_215:
                      free(v71);
                      puts("ERR div");
                      return 6;
                    }
                    *(_QWORD *)v82 = v81 % v79;
                    break;
                  case 11:
                    *(_QWORD *)v82 = v79 & v81;
                    goto LABEL_213;
                  case 12:
                    *(_QWORD *)v82 = v79 | v81;
                    goto LABEL_213;
                  case 13:
                    *(_QWORD *)v82 = v79 ^ v81;
                    goto LABEL_213;
                  case 14:
                    if ( v79 < 0x40 )
                      *(_QWORD *)v82 = v81 << v79;
                    else
                      *(_QWORD *)v82 = 0;
                    goto LABEL_213;
                  case 15:
                    if ( v79 < 0x40 )
                      *(_QWORD *)v82 = v81 >> v79;
                    else
                      *(_QWORD *)v82 = 0;
                    goto LABEL_213;
                  case 17:
                    *(_QWORD *)v82 = v81 < v79;
                    goto LABEL_213;
                  default:
                    *(_QWORD *)v82 = v81 == v79;
                    goto LABEL_213;
                }
                goto LABEL_213;
              case 10LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256] = -*(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                goto LABEL_213;
              case 16LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256] = ~*(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                goto LABEL_213;
              case 19LL:
                if ( v75 + 2 > v72 )
                  break;
                v75 = *(unsigned __int16 *)&v71[v75];
                if ( v75 > v72 )
                  break;
                goto LABEL_213;
              case 20LL:
              case 21LL:
                if ( v75 + 2 > v72 )
                  break;
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                v83 = &v71[v75];
                v75 += 2LL;
                v84 = 0;
                v85 = *(_QWORD *)&Str[8 * v73 + 256];
                if ( (_BYTE)v76 == 20 )
                  LOBYTE(v84) = v85 == 0;
                else
                  LOBYTE(v84) = v85 != 0;
                if ( v84 == 0 )
                  goto LABEL_213;
                v75 = *(unsigned __int16 *)v83;
                if ( v75 <= v72 )
                  goto LABEL_213;
                break;
              case 22LL:
                if ( v75 + 1 > v72 )
                  break;
                v86 = (unsigned __int8)v71[v75];
                if ( (unsigned __int8)v86 >= 0x10u )
                  goto LABEL_216;
                if ( (unsigned int)v73 >= 0x100 )
                  goto LABEL_218;
                ++v75;
                *(_QWORD *)&Str[8 * v73 + 256] = v100[v86];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 23LL:
                if ( v75 + 1 > v72 )
                  break;
                v87 = (unsigned __int8)v71[v75];
                if ( (unsigned __int8)v87 >= 0x10u )
                {
LABEL_216:
                  free(v71);
                  puts("ERR local");
                  return 2;
                }
                if ( (_DWORD)v73 == 0 )
                {
LABEL_218:
                  free(v71);
                  puts("ERR stack");
                  return 5;
                }
                v73 = (unsigned int)(v73 - 1);
                ++v75;
                v100[v87] = *(_QWORD *)&Str[8 * (unsigned int)v73 + 256];
LABEL_213:
                if ( v75 >= v72 )
                  break;
                continue;
              case 24LL:
                if ( (_DWORD)v73 == 0 )
                  goto LABEL_218;
                v73 = (unsigned int)(v73 - 1);
                sub_140001010("%llu\n", *(_QWORD *)&Str[8 * (unsigned int)v73 + 256]);
                goto LABEL_213;
              case 25LL:
                if ( v75 + 2 > v72 || *(unsigned __int16 *)&v71[v75] > v72 )
                  goto LABEL_182;
                if ( (unsigned int)v74 >= 0x40 )
                {
LABEL_217:
                  free(v71);
                  puts("ERR call");
                  return 5;
                }
                v88 = v75 + 2;
                v75 = *(unsigned __int16 *)&v71[v75];
                *(_DWORD *)&Str[4 * v74 + 2944] = v88;
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_213;
              case 26LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_217;
                v74 = (unsigned int)(v74 - 1);
                v75 = *(unsigned int *)&Str[4 * (unsigned int)v74 + 2944];
                goto LABEL_213;
              case 27LL:
                if ( (unsigned int)v73 < 2 )
                  goto LABEL_218;
                v89 = (unsigned int)(v73 - 1);
                v90 = *(_QWORD *)&Str[8 * v89 + 256];
                *(_QWORD *)&Str[8 * v89 + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256];
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256] = v90;
                goto LABEL_213;
              case 28LL:
                v91 = (unsigned int)(v73 - 2);
                if ( (unsigned int)v91 > 0xFD )
                  goto LABEL_218;
                *(_QWORD *)&Str[8 * v73 + 256] = *(_QWORD *)&Str[8 * v91 + 256];
                v73 = (unsigned int)(v73 + 1);
                goto LABEL_213;
              case 29LL:
                if ( (unsigned int)v73 < 3 )
                  goto LABEL_218;
                v92 = (unsigned int)(v73 - 3);
                v93 = *(_QWORD *)&Str[8 * v92 + 256];
                *(_QWORD *)&Str[8 * v92 + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256];
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 2) + 256] = *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256];
                *(_QWORD *)&Str[8 * (unsigned int)(v73 - 1) + 256] = v93;
                goto LABEL_213;
              default:
                free(v71);
                puts("ERR op");
                return 2;
            }
            break;
          }
        }
LABEL_182:
        free(v71);
        puts("ERR ip");
        return 4;
      }
LABEL_8:
      puts("ERR mem");
      return 3;
    }
  }
  while ( v10 != 4 );
  v102 = 0;
  v94 = sub_140001070(&v102);
  v12 = v94;
  if ( v94 == nullptr )
    goto LABEL_8;
  Buffer = malloc(0x10000u);
  if ( Buffer == nullptr )
  {
    free(v94);
    goto LABEL_8;
  }
  v14 = v102;
  v15 = 0;
  v99 = v102;
  v16 = 0;
  v103 = 0;
  v95 = 0;
  v17 = 0x100002600LL;
  while ( 1 )
  {
    v18 = 0;
    v19 = 0;
    v20 = 0;
    LODWORD(v102) = 0;
    if ( v14 != 0 )
      break;
LABEL_132:
    v95 = ++v16;
    if ( v16 >= 2 )
    {
      v50 = v18;
      goto LABEL_134;
    }
  }
  while ( 2 )
  {
    v21 = 0;
    for ( i = v20 + 1; v19 < v14; Str[v21++] = v22 )
    {
      v22 = v12[v19];
      if ( v22 == 10 )
        break;
      if ( v21 + 1 >= 0x100 )
        goto LABEL_74;
      ++v19;
    }
    Str[v21] = 0;
    v23 = v19 + 1;
    if ( v19 >= v14 )
      v23 = v19;
    v19 = v23;
    v24 = 0;
    if ( v21 != 0 )
    {
      while ( 1 )
      {
        v25 = Str[v24];
        if ( v25 == 59 || v25 == 35 )
          break;
        if ( ++v24 >= v21 )
          goto LABEL_23;
      }
      Str[v24] = 0;
    }
LABEL_23:
    for ( j = Str; (unsigned __int8)*j <= 0x20u && _bittest64(&v17, (unsigned __int8)*j); ++j )
      ;
    v27 = strlen(j);
    v28 = &j[v27];
    if ( &j[v27] > j )
    {
      do
      {
        v29 = *(v28 - 1);
        v30 = v28 - 1;
        if ( v29 > 0x20u )
          break;
        if ( !_bittest64(&v17, v29) )
          break;
        --v28;
      }
      while ( v30 > j );
    }
    *v28 = 0;
    if ( *j == 0 )
      goto LABEL_130;
    v31 = strchr(j, 58);
    v32 = v31;
    if ( v31 != nullptr )
    {
      *v31 = 0;
      v33 = (unsigned __int8)*j;
      if ( (_BYTE)v33 == 0 || isalpha(v33) == 0 && *j != 95 )
        goto LABEL_73;
      v34 = 1;
      if ( j[1] != 0 )
      {
        while ( isalnum((unsigned __int8)j[v34]) != 0 || j[v34] == 95 )
        {
          if ( j[++v34] == 0 )
            goto LABEL_40;
        }
        goto LABEL_73;
      }
LABEL_40:
      if ( strlen(j) >= 0x18 )
        goto LABEL_73;
      if ( v16 == 0 )
      {
        if ( v15 >= 96 )
          goto LABEL_73;
        v35 = 28LL * v15;
        strcpy(&Str[v35 + 256], j);
        v103 = ++v15;
        *(_DWORD *)&Str[v35 + 280] = v102;
      }
      j = v32 + 1;
      v17 = 0x100002600LL;
      while ( (unsigned __int8)*j <= 0x20u && _bittest64(&v17, (unsigned __int8)*j) )
        ++j;
      v36 = strlen(j);
      v37 = &j[v36];
      if ( &j[v36] > j )
      {
        do
        {
          v38 = *(v37 - 1);
          v39 = v37 - 1;
          if ( v38 > 0x20u )
            break;
          if ( !_bittest64(&v17, v38) )
            break;
          --v37;
        }
        while ( v39 > j );
      }
      *v37 = 0;
      if ( *j == 0 )
      {
        v12 = v94;
LABEL_130:
        v18 = v102;
        goto LABEL_131;
      }
    }
    v40 = *j;
    for ( k = j; v40 != 0; v40 = *++j )
    {
      if ( v40 == 32 )
        break;
      if ( v40 == 9 )
        break;
    }
    if ( *j != 0 )
    {
      *j++ = 0;
      while ( (unsigned __int8)*j <= 0x20u && _bittest64(&v17, (unsigned __int8)*j) )
        ++j;
      v42 = strlen(j);
      v43 = &j[v42];
      if ( &j[v42] > j )
      {
        do
        {
          v44 = *(v43 - 1);
          v45 = v43 - 1;
          if ( v44 > 0x20u )
            break;
          if ( !_bittest64(&v17, v44) )
            break;
          --v43;
        }
        while ( v45 > j );
      }
      *v43 = 0;
      v46 = *j;
    }
    else
    {
      v46 = 0;
    }
    v47 = nullptr;
    if ( v46 != 0 )
      v47 = j;
    v48 = 0;
    while ( 1 )
    {
      v49 = 2LL * v48;
      if ( strcmp(k, (&off_140003320)[2 * v48]) == 0 )
        break;
      if ( ++v48 >= 30 )
        goto LABEL_73;
    }
    if ( v48 < 0 )
      goto LABEL_73;
    v52 = dword_14000332C[4 * v48];
    LOWORD(v53) = 0;
    LOWORD(v54) = 0;
    if ( v52 == 0 )
    {
      if ( v47 != nullptr )
        goto LABEL_73;
      v55 = 1;
      goto LABEL_113;
    }
    if ( (unsigned int)(v52 - 1) > 1 )
    {
      if ( v47 == nullptr || *v47 == 0 || isalpha(*(unsigned __int8 *)v47) == 0 && *v47 != 95 )
        goto LABEL_73;
      v56 = 1;
      if ( v47[1] != 0 )
      {
        while ( isalnum((unsigned __int8)v47[v56]) != 0 || v47[v56] == 95 )
        {
          if ( v47[++v56] == 0 )
            goto LABEL_91;
        }
LABEL_73:
        v12 = v94;
LABEL_74:
        v50 = 0;
        v51 = 0;
        goto LABEL_75;
      }
LABEL_91:
      if ( v95 == 1 )
      {
        v57 = 0;
        if ( v103 <= 0 )
          goto LABEL_73;
        while ( strcmp(&Str[28 * v57 + 256], v47) != 0 )
        {
          if ( ++v57 >= v103 )
            goto LABEL_73;
        }
        v54 = *(_DWORD *)&Str[28 * v57 + 280];
        if ( v54 > 0xFFFF )
          goto LABEL_73;
      }
      v55 = 3;
      goto LABEL_113;
    }
    if ( v47 != nullptr )
    {
      v58 = *v47;
      EndPtr = nullptr;
      if ( v58 > 0x2Du || (v59 = 0x280000000001LL, !_bittest64(&v59, v58)) )
      {
        v53 = strtoull(v47, &EndPtr, 0);
        if ( EndPtr != v47 && *EndPtr == 0 )
        {
          v60 = 0xFFFF;
          v61 = dword_140003328[4 * v48];
          if ( (unsigned int)(v61 - 1) > 1 && v52 == 1 )
            v60 = 15;
          if ( v53 > v60 )
            goto LABEL_73;
          if ( v61 == 1 )
          {
            v62 = v53 > 0xFF;
          }
          else
          {
            if ( v61 == 2 )
            {
              v55 = 3;
              goto LABEL_113;
            }
            v62 = v52 != 1;
          }
          v55 = v62 + 2;
LABEL_113:
          if ( v95 == 1 )
          {
            v63 = (unsigned int)v102;
            if ( (unsigned __int64)(unsigned int)v102 + v55 > 0x10000 )
            {
              v12 = v94;
              v50 = 0;
              v51 = 1;
              goto LABEL_75;
            }
            Buffer[(unsigned int)v102] = dword_140003328[2 * v49];
            v64 = dword_140003328[2 * v49];
            v65 = (unsigned int)(v63 + 1);
            v66 = v65;
            if ( v64 == 1 )
            {
              if ( v55 != 2 )
              {
                Buffer[v63] = 2;
                Buffer[(unsigned int)(v63 + 2)] = BYTE1(v53);
              }
              Buffer[v65] = v53;
            }
            else if ( v64 == 2 )
            {
              Buffer[v65] = v53;
              Buffer[(unsigned int)(v63 + 2)] = BYTE1(v53);
            }
            else if ( v52 == 1 )
            {
              Buffer[v65] = v53;
            }
            else
            {
              v67 = (unsigned int)(v63 + 2);
              if ( v52 == 2 )
              {
                Buffer[v66] = v53;
                Buffer[v67] = BYTE1(v53);
              }
              else
              {
                Buffer[v66] = v54;
                Buffer[v67] = BYTE1(v54);
              }
            }
          }
          else
          {
            LODWORD(v63) = v102;
          }
          v12 = v94;
          v18 = v55 + v63;
          LODWORD(v102) = v18;
          if ( v18 > 0xFFFF )
            goto LABEL_74;
          v15 = v103;
          v16 = v95;
          v17 = 0x100002600LL;
LABEL_131:
          v14 = v99;
          v20 = i;
          if ( v19 >= v99 )
            goto LABEL_132;
          continue;
        }
      }
    }
    break;
  }
  v12 = v94;
  v50 = 0;
  v51 = 0;
LABEL_75:
  if ( i != 0 )
  {
    if ( v51 != 0 )
LABEL_77:
      puts("ERR big");
    else
      sub_140001010("ERR asm %d\n", i);
    free(v12);
    free(Buffer);
    return 2;
  }
  if ( v51 != 0 )
    goto LABEL_77;
LABEL_134:
  v68 = _acrt_iob_func(1u);
  fwrite(Buffer, 1u, v50, v68);
  free(v12);
  free(Buffer);
  return 0;
}

