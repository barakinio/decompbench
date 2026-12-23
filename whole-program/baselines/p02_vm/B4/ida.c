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

// ---- 0x140001120 main (size=3628) ----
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
  unsigned __int64 v24; // rax
  char v25; // dl
  char *i; // rbx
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
  const char *j; // rsi
  size_t v42; // rax
  char *v43; // rcx
  unsigned __int8 v44; // al
  char *v45; // rdx
  char v46; // al
  char *v47; // rdi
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
  unsigned int v63; // r11d
  _BYTE *v64; // rdi
  int v65; // ecx
  __int64 v66; // rax
  __int64 v67; // rdx
  __int64 v68; // rax
  FILE *v69; // rax
  __int64 v70; // rcx
  char v71; // al
  char *v72; // r14
  char *v73; // r15
  __int64 v74; // rbx
  __int64 v75; // r12
  unsigned __int64 v76; // rdi
  __int64 v77; // rcx
  unsigned __int64 v78; // r8
  char *v79; // rax
  unsigned __int64 v80; // r9
  __int64 v81; // rax
  unsigned __int64 v82; // r8
  char **v83; // r10
  char *v84; // r8
  int v85; // eax
  char *v86; // rdx
  __int64 v87; // rcx
  __int64 v88; // rcx
  int v89; // ecx
  __int64 v90; // rax
  char *v91; // r8
  __int64 v92; // rax
  __int64 v93; // rax
  char *v94; // r9
  unsigned int v95; // [rsp+24h] [rbp-DCh]
  char *v96; // [rsp+28h] [rbp-D8h]
  int v97; // [rsp+30h] [rbp-D0h]
  int v98; // [rsp+34h] [rbp-CCh]
  __int64 v99; // [rsp+38h] [rbp-C8h] BYREF
  void *Buffer; // [rsp+40h] [rbp-C0h]
  unsigned __int64 v101; // [rsp+48h] [rbp-B8h]
  _QWORD v102[48]; // [rsp+50h] [rbp-B0h] BYREF
  char *EndPtr[338]; // [rsp+1D0h] [rbp+D0h] BYREF
  char Str[256]; // [rsp+C60h] [rbp+B60h] BYREF

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc != 2 )
  {
LABEL_223:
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
      v70 = 0;
      do
      {
        v71 = v9[v70++];
        if ( v71 != aRun[v70 - 1] )
          goto LABEL_223;
      }
      while ( v70 != 4 );
      EndPtr[0] = nullptr;
      v72 = sub_140001070(EndPtr);
      if ( v72 != nullptr )
      {
        v73 = EndPtr[0];
        v74 = 0;
        v75 = 0;
        v76 = 0;
        memset(v102, 0, 128);
        if ( EndPtr[0] != nullptr )
        {
          while ( 2 )
          {
            v77 = (unsigned __int8)v72[v76];
            v78 = ++v76;
            switch ( v77 )
            {
              case 0LL:
                free(v72);
                return 0;
              case 1LL:
                if ( ++v76 > (unsigned __int64)v73 )
                  break;
                if ( (unsigned int)v74 >= 0x100 )
                  goto LABEL_220;
                EndPtr[v74 + 2] = (char *)(unsigned __int8)v72[v78];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 2LL:
                if ( v76 + 2 > (unsigned __int64)v73 )
                  break;
                if ( (unsigned int)v74 >= 0x100 )
                  goto LABEL_220;
                v79 = &v72[v76];
                v76 += 2LL;
                EndPtr[v74 + 2] = (char *)((unsigned __int8)*v79 | ((unsigned __int64)(unsigned __int8)v79[1] << 8));
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 3LL:
                if ( (unsigned int)(v74 - 1) > 0xFE )
                  goto LABEL_220;
                EndPtr[v74 + 2] = EndPtr[(unsigned int)(v74 - 1) + 2];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 4LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                goto LABEL_215;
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
                if ( (unsigned int)v74 < 2 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                v80 = (unsigned __int64)EndPtr[v74 + 2];
                v81 = (unsigned int)(v74 - 1);
                v82 = (unsigned __int64)EndPtr[v81 + 2];
                v83 = &EndPtr[v81 + 2];
                switch ( (int)v77 )
                {
                  case 5:
                    *v83 = (char *)(v80 + v82);
                    goto LABEL_215;
                  case 6:
                    *v83 = (char *)(v82 - v80);
                    goto LABEL_215;
                  case 7:
                    *v83 = (char *)(v80 * v82);
                    goto LABEL_215;
                  case 8:
                    if ( v80 == 0 )
                      goto LABEL_217;
                    *v83 = (char *)(v82 / v80);
                    goto LABEL_215;
                  case 9:
                    if ( v80 == 0 )
                    {
LABEL_217:
                      free(v72);
                      puts("ERR div");
                      return 6;
                    }
                    *v83 = (char *)(v82 % v80);
                    break;
                  case 11:
                    *v83 = (char *)(v80 & v82);
                    goto LABEL_215;
                  case 12:
                    *v83 = (char *)(v80 | v82);
                    goto LABEL_215;
                  case 13:
                    *v83 = (char *)(v80 ^ v82);
                    goto LABEL_215;
                  case 14:
                    if ( v80 < 0x40 )
                      *v83 = (char *)(v82 << v80);
                    else
                      *v83 = nullptr;
                    goto LABEL_215;
                  case 15:
                    if ( v80 < 0x40 )
                      *v83 = (char *)(v82 >> v80);
                    else
                      *v83 = nullptr;
                    goto LABEL_215;
                  case 17:
                    *v83 = (char *)(v82 < v80);
                    goto LABEL_215;
                  default:
                    *v83 = (char *)(v82 == v80);
                    goto LABEL_215;
                }
                goto LABEL_215;
              case 10LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                EndPtr[(unsigned int)(v74 - 1) + 2] = (char *)-(__int64)EndPtr[(unsigned int)(v74 - 1) + 2];
                goto LABEL_215;
              case 16LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                EndPtr[(unsigned int)(v74 - 1) + 2] = (char *)~(unsigned __int64)EndPtr[(unsigned int)(v74 - 1) + 2];
                goto LABEL_215;
              case 19LL:
                if ( v76 + 2 > (unsigned __int64)v73 )
                  break;
                v76 = *(unsigned __int16 *)&v72[v76];
                if ( v76 > (unsigned __int64)v73 )
                  break;
                goto LABEL_215;
              case 20LL:
              case 21LL:
                if ( v76 + 2 > (unsigned __int64)v73 )
                  break;
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                v84 = &v72[v76];
                v76 += 2LL;
                v85 = 0;
                v86 = EndPtr[v74 + 2];
                if ( (_BYTE)v77 == 20 )
                  LOBYTE(v85) = v86 == nullptr;
                else
                  LOBYTE(v85) = v86 != nullptr;
                if ( v85 == 0 )
                  goto LABEL_215;
                v76 = *(unsigned __int16 *)v84;
                if ( v76 <= (unsigned __int64)v73 )
                  goto LABEL_215;
                break;
              case 22LL:
                if ( v76 + 1 > (unsigned __int64)v73 )
                  break;
                v87 = (unsigned __int8)v72[v76];
                if ( (unsigned __int8)v87 >= 0x10u )
                  goto LABEL_218;
                if ( (unsigned int)v74 >= 0x100 )
                  goto LABEL_220;
                ++v76;
                EndPtr[v74 + 2] = (char *)v102[v87];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 23LL:
                if ( v76 + 1 > (unsigned __int64)v73 )
                  break;
                v88 = (unsigned __int8)v72[v76];
                if ( (unsigned __int8)v88 >= 0x10u )
                {
LABEL_218:
                  free(v72);
                  puts("ERR local");
                  return 2;
                }
                if ( (_DWORD)v74 == 0 )
                {
LABEL_220:
                  free(v72);
                  puts("ERR stack");
                  return 5;
                }
                v74 = (unsigned int)(v74 - 1);
                ++v76;
                v102[v88] = EndPtr[(unsigned int)v74 + 2];
LABEL_215:
                if ( v76 >= (unsigned __int64)v73 )
                  break;
                continue;
              case 24LL:
                if ( (_DWORD)v74 == 0 )
                  goto LABEL_220;
                v74 = (unsigned int)(v74 - 1);
                sub_140001010("%llu\n", EndPtr[(unsigned int)v74 + 2]);
                goto LABEL_215;
              case 25LL:
                if ( v76 + 2 > (unsigned __int64)v73 || *(unsigned __int16 *)&v72[v76] > (unsigned __int64)v73 )
                  goto LABEL_184;
                if ( (unsigned int)v75 >= 0x40 )
                {
LABEL_219:
                  free(v72);
                  puts("ERR call");
                  return 5;
                }
                v89 = v76 + 2;
                v76 = *(unsigned __int16 *)&v72[v76];
                *((_DWORD *)&v102[16] + v75) = v89;
                v75 = (unsigned int)(v75 + 1);
                goto LABEL_215;
              case 26LL:
                if ( (_DWORD)v75 == 0 )
                  goto LABEL_219;
                v75 = (unsigned int)(v75 - 1);
                v76 = *((unsigned int *)&v102[16] + (unsigned int)v75);
                goto LABEL_215;
              case 27LL:
                if ( (unsigned int)v74 < 2 )
                  goto LABEL_220;
                v90 = (unsigned int)(v74 - 1);
                v91 = EndPtr[v90 + 2];
                EndPtr[v90 + 2] = EndPtr[(unsigned int)(v74 - 2) + 2];
                EndPtr[(unsigned int)(v74 - 2) + 2] = v91;
                goto LABEL_215;
              case 28LL:
                v92 = (unsigned int)(v74 - 2);
                if ( (unsigned int)v92 > 0xFD )
                  goto LABEL_220;
                EndPtr[v74 + 2] = EndPtr[v92 + 2];
                v74 = (unsigned int)(v74 + 1);
                goto LABEL_215;
              case 29LL:
                if ( (unsigned int)v74 < 3 )
                  goto LABEL_220;
                v93 = (unsigned int)(v74 - 3);
                v94 = EndPtr[v93 + 2];
                EndPtr[v93 + 2] = EndPtr[(unsigned int)(v74 - 2) + 2];
                EndPtr[(unsigned int)(v74 - 2) + 2] = EndPtr[(unsigned int)(v74 - 1) + 2];
                EndPtr[(unsigned int)(v74 - 1) + 2] = v94;
                goto LABEL_215;
              default:
                free(v72);
                puts("ERR op");
                return 2;
            }
            break;
          }
        }
LABEL_184:
        free(v72);
        puts("ERR ip");
        return 4;
      }
LABEL_8:
      puts("ERR mem");
      return 3;
    }
  }
  while ( v10 != 4 );
  v99 = 0;
  v96 = sub_140001070(&v99);
  v12 = v96;
  if ( v96 == nullptr )
    goto LABEL_8;
  Buffer = malloc(0x10000u);
  if ( Buffer == nullptr )
  {
    free(v96);
    goto LABEL_8;
  }
  v14 = v99;
  v15 = 0;
  v101 = v99;
  v16 = 0;
  v97 = 0;
  v98 = 0;
  v17 = 0x100002600LL;
  while ( 1 )
  {
    v18 = 0;
    v19 = 0;
    v20 = 0;
    v95 = 0;
    if ( v14 != 0 )
      break;
LABEL_134:
    v98 = ++v16;
    if ( v16 >= 2 )
    {
      v50 = v18;
      goto LABEL_136;
    }
  }
  while ( 2 )
  {
    v21 = 0;
    for ( LODWORD(v99) = v20 + 1; v19 < v14; Str[v21++] = v22 )
    {
      v22 = v12[v19];
      if ( v22 == 10 )
        break;
      if ( v21 + 1 >= 0x100 )
        goto LABEL_76;
      ++v19;
    }
    v23 = v19 + 1;
    if ( v19 >= v14 )
      v23 = v19;
    v19 = v23;
    if ( v21 >= 0x100 )
LABEL_225:
      _report_rangecheckfailure();
    v24 = 0;
    Str[v21] = 0;
    if ( v21 != 0 )
    {
      while ( 1 )
      {
        v25 = Str[v24];
        if ( v25 == 59 || v25 == 35 )
          break;
        if ( ++v24 >= v21 )
          goto LABEL_25;
      }
      if ( v24 >= 0x100 )
        goto LABEL_225;
      Str[v24] = 0;
    }
LABEL_25:
    for ( i = Str; (unsigned __int8)*i <= 0x20u && _bittest64(&v17, (unsigned __int8)*i); ++i )
      ;
    v27 = strlen(i);
    v28 = &i[v27];
    if ( &i[v27] > i )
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
      while ( v30 > i );
    }
    *v28 = 0;
    if ( *i == 0 )
      goto LABEL_132;
    v31 = strchr(i, 58);
    v32 = v31;
    if ( v31 == nullptr )
      goto LABEL_55;
    *v31 = 0;
    v33 = (unsigned __int8)*i;
    if ( (_BYTE)v33 == 0 || isalpha(v33) == 0 && *i != 95 )
      goto LABEL_75;
    v34 = 1;
    if ( i[1] == 0 )
    {
LABEL_42:
      if ( strlen(i) >= 0x18 )
        goto LABEL_75;
      if ( v16 == 0 )
      {
        if ( v15 >= 96 )
          goto LABEL_75;
        v35 = 28LL * v15;
        strcpy((char *)&EndPtr[2] + v35, i);
        v97 = ++v15;
        *(_DWORD *)((char *)&EndPtr[5] + v35) = v95;
      }
      i = v32 + 1;
      v17 = 0x100002600LL;
      while ( (unsigned __int8)*i <= 0x20u && _bittest64(&v17, (unsigned __int8)*i) )
        ++i;
      v36 = strlen(i);
      v37 = &i[v36];
      if ( &i[v36] > i )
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
        while ( v39 > i );
      }
      *v37 = 0;
      if ( *i != 0 )
      {
LABEL_55:
        v40 = *i;
        for ( j = i; v40 != 0; v40 = *++i )
        {
          if ( v40 == 32 )
            break;
          if ( v40 == 9 )
            break;
        }
        if ( *i != 0 )
        {
          *i++ = 0;
          while ( (unsigned __int8)*i <= 0x20u && _bittest64(&v17, (unsigned __int8)*i) )
            ++i;
          v42 = strlen(i);
          v43 = &i[v42];
          if ( &i[v42] > i )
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
            while ( v45 > i );
          }
          *v43 = 0;
          v46 = *i;
        }
        else
        {
          v46 = 0;
        }
        v47 = nullptr;
        if ( v46 != 0 )
          v47 = i;
        v48 = 0;
        while ( 1 )
        {
          v49 = 2LL * v48;
          if ( strcmp(j, (&off_140003350)[2 * v48]) == 0 )
            break;
          if ( ++v48 >= 30 )
            goto LABEL_75;
        }
        if ( v48 < 0 )
          goto LABEL_75;
        v52 = dword_14000335C[4 * v48];
        LOWORD(v53) = 0;
        LOWORD(v54) = 0;
        if ( v52 == 0 )
        {
          if ( v47 != nullptr )
            goto LABEL_75;
          v55 = 1;
          goto LABEL_115;
        }
        if ( (unsigned int)(v52 - 1) > 1 )
        {
          if ( v47 == nullptr || *v47 == 0 || isalpha((unsigned __int8)*v47) == 0 && *v47 != 95 )
            goto LABEL_75;
          v56 = 1;
          if ( v47[1] != 0 )
          {
            while ( isalnum((unsigned __int8)v47[v56]) != 0 || v47[v56] == 95 )
            {
              if ( v47[++v56] == 0 )
                goto LABEL_93;
            }
            goto LABEL_75;
          }
LABEL_93:
          if ( v98 == 1 )
          {
            v57 = 0;
            if ( v97 <= 0 )
              goto LABEL_75;
            while ( strcmp((const char *)&EndPtr[2] + 28 * v57, v47) != 0 )
            {
              if ( ++v57 >= v97 )
                goto LABEL_75;
            }
            v54 = *((_DWORD *)&EndPtr[5] + 7 * v57);
            if ( v54 > 0xFFFF )
              goto LABEL_75;
          }
          v55 = 3;
          goto LABEL_115;
        }
        if ( v47 == nullptr
          || (v58 = *v47, EndPtr[0] = nullptr, v58 <= 0x2Du) && (v59 = 0x280000000001LL, _bittest64(&v59, v58))
          || (v53 = strtoull(v47, EndPtr, 0), EndPtr[0] == v47)
          || *EndPtr[0] != 0 )
        {
          v12 = v96;
          v50 = 0;
          v51 = 0;
          goto LABEL_77;
        }
        v60 = 0xFFFF;
        v61 = dword_140003358[4 * v48];
        if ( (unsigned int)(v61 - 1) > 1 && v52 == 1 )
          v60 = 15;
        if ( v53 > v60 )
          goto LABEL_75;
        if ( v61 == 1 )
        {
          v62 = v53 > 0xFF;
        }
        else
        {
          if ( v61 == 2 )
          {
            v55 = 3;
LABEL_115:
            if ( v98 == 1 )
            {
              v63 = v95;
              if ( (unsigned __int64)v95 + v55 > 0x10000 )
              {
                v12 = v96;
                v50 = 0;
                v51 = 1;
                goto LABEL_77;
              }
              v64 = Buffer;
              *((_BYTE *)Buffer + v95) = dword_140003358[2 * v49];
              v65 = dword_140003358[2 * v49];
              v66 = v95 + 1;
              v67 = v66;
              if ( v65 == 1 )
              {
                if ( v55 != 2 )
                {
                  v64[v95] = 2;
                  v64[v95 + 2] = BYTE1(v53);
                }
                v64[v66] = v53;
              }
              else if ( v65 == 2 )
              {
                v64[v66] = v53;
                v64[v95 + 2] = BYTE1(v53);
              }
              else if ( v52 == 1 )
              {
                v64[v66] = v53;
              }
              else
              {
                v68 = v95 + 2;
                if ( v52 == 2 )
                {
                  v64[v67] = v53;
                  v64[v68] = BYTE1(v53);
                }
                else
                {
                  v64[v67] = v54;
                  v64[v68] = BYTE1(v54);
                }
              }
            }
            else
            {
              v63 = v95;
            }
            v12 = v96;
            v18 = v55 + v63;
            v95 = v18;
            if ( v18 > 0xFFFF )
              goto LABEL_76;
            v15 = v97;
            v16 = v98;
            v17 = 0x100002600LL;
            goto LABEL_133;
          }
          v62 = v52 != 1;
        }
        v55 = v62 + 2;
        goto LABEL_115;
      }
      v12 = v96;
LABEL_132:
      v18 = v95;
LABEL_133:
      v14 = v101;
      v20 = v99;
      if ( v19 >= v101 )
        goto LABEL_134;
      continue;
    }
    break;
  }
  while ( isalnum((unsigned __int8)i[v34]) != 0 || i[v34] == 95 )
  {
    if ( i[++v34] == 0 )
      goto LABEL_42;
  }
LABEL_75:
  v12 = v96;
LABEL_76:
  v50 = 0;
  v51 = 0;
LABEL_77:
  if ( (_DWORD)v99 != 0 )
  {
    if ( v51 != 0 )
LABEL_79:
      puts("ERR big");
    else
      sub_140001010("ERR asm %d\n", v99);
    free(v12);
    free(Buffer);
    return 2;
  }
  if ( v51 != 0 )
    goto LABEL_79;
LABEL_136:
  v69 = _acrt_iob_func(1u);
  fwrite(Buffer, 1u, v50, v69);
  free(v12);
  free(Buffer);
  return 0;
}

