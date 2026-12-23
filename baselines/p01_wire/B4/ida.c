// ---- 0x140001000 sub_140001000 (size=188) ----
__int16 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2)
{
  unsigned __int64 v2; // r9
  __int16 result; // ax
  bool v4; // sf
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 v7; // ax
  __int16 v8; // ax
  __int16 v9; // ax
  __int16 v10; // ax
  __int16 v11; // ax

  v2 = 0;
  for ( result = -1; v2 < a2; ++v2 )
  {
    v4 = ((result ^ (*(unsigned __int8 *)(a1 + v2) << 8)) & 0x8000u) != 0;
    v5 = 2 * (result ^ (*(unsigned __int8 *)(a1 + v2) << 8));
    if ( v4 )
      v5 ^= 0x8BB7u;
    if ( v5 >= 0 )
      v6 = 2 * v5;
    else
      v6 = (2 * v5) ^ 0x8BB7;
    if ( v6 >= 0 )
      v7 = 2 * v6;
    else
      v7 = (2 * v6) ^ 0x8BB7;
    if ( v7 >= 0 )
      v8 = 2 * v7;
    else
      v8 = (2 * v7) ^ 0x8BB7;
    if ( v8 >= 0 )
      v9 = 2 * v8;
    else
      v9 = (2 * v8) ^ 0x8BB7;
    if ( v9 >= 0 )
      v10 = 2 * v9;
    else
      v10 = (2 * v9) ^ 0x8BB7;
    if ( v10 >= 0 )
      v11 = 2 * v10;
    else
      v11 = (2 * v10) ^ 0x8BB7;
    if ( v11 >= 0 )
      result = 2 * v11;
    else
      result = (2 * v11) ^ 0x8BB7;
  }
  return result;
}

// ---- 0x140001130 main (size=2349) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  size_t v12; // rdi
  char *v13; // rbx
  unsigned __int64 v14; // r15
  char *v15; // rax
  FILE *v16; // rax
  size_t v17; // rax
  _BYTE *v18; // r12
  void *v19; // rax
  void *v20; // rdi
  unsigned __int64 v21; // rcx
  __int64 v22; // rbp
  int v23; // esi
  unsigned __int64 v24; // rax
  unsigned __int64 v25; // r13
  bool v26; // zf
  unsigned __int64 v27; // r8
  __int64 v29; // rdx
  char *v30; // rcx
  __int64 v31; // rdi
  unsigned int v32; // eax
  unsigned __int8 v33; // r14
  char *v34; // rcx
  __int64 v35; // rdi
  unsigned int v36; // eax
  unsigned __int8 v37; // bp
  char *v38; // rcx
  __int64 v39; // rdi
  unsigned int v40; // eax
  char v41; // r9
  _BYTE *v42; // r10
  size_t v43; // rsi
  const void *v44; // r11
  size_t v45; // r8
  int v46; // ecx
  int v47; // ecx
  int v48; // edx
  int v49; // edx
  char v50; // al
  char v51; // r9
  size_t v52; // r8
  __int64 v53; // r9
  char v54; // al
  char v55; // cl
  unsigned __int64 v56; // rdi
  __int16 v57; // ax
  unsigned __int64 v58; // rdi
  size_t v59; // rdi
  FILE *v60; // rax
  int v61; // edx
  __int64 v62; // rcx
  char v63; // al
  size_t v64; // rdi
  char *v65; // rsi
  unsigned __int64 v66; // rbp
  char *v67; // rax
  FILE *v68; // rax
  size_t v69; // rax
  unsigned __int8 *v70; // r12
  unsigned __int64 v71; // rax
  int v72; // ebx
  unsigned __int64 v73; // r8
  char *v74; // r9
  char v75; // al
  char v76; // r13
  size_t v77; // rdi
  char v78; // cl
  unsigned __int64 v79; // rdx
  char v80; // r9
  unsigned __int64 v81; // r11
  size_t v82; // r8
  unsigned __int64 v83; // r14
  __int16 v84; // ax
  __int64 v85; // r11
  __int64 v86; // rcx
  char v87; // bl
  BOOL v88; // r13d
  BOOL v89; // ebx
  unsigned __int64 v90; // r14
  size_t i; // rbx
  int v92; // r14d
  const char *v93; // rcx
  void *Src; // [rsp+20h] [rbp-E8h]
  unsigned int Srca; // [rsp+20h] [rbp-E8h]
  __int64 j; // [rsp+28h] [rbp-E0h]
  BOOL v97; // [rsp+28h] [rbp-E0h]
  unsigned __int64 v98; // [rsp+38h] [rbp-D0h]
  __int64 v99; // [rsp+48h] [rbp-C0h]
  __int64 v100; // [rsp+50h] [rbp-B8h]
  __int64 v101; // [rsp+58h] [rbp-B0h]
  unsigned __int64 v102; // [rsp+60h] [rbp-A8h]
  char *String; // [rsp+78h] [rbp-90h]
  char *v104; // [rsp+80h] [rbp-88h]
  char *v105; // [rsp+88h] [rbp-80h]
  _BYTE *v106; // [rsp+90h] [rbp-78h]
  char *EndPtr; // [rsp+A8h] [rbp-60h] BYREF

  v5 = _acrt_iob_func(0);
  v6 = fileno(v5);
  setmode(v6, 0x8000);
  v7 = _acrt_iob_func(1u);
  v8 = fileno(v7);
  setmode(v8, 0x8000);
  if ( argc != 2 )
    goto LABEL_142;
  v9 = argv[1];
  v10 = 0;
  do
  {
    v11 = v9[v10++];
    if ( v11 != aEnc[v10 - 1] )
    {
      v62 = 0;
      while ( 1 )
      {
        v63 = v9[v62++];
        if ( v63 != aDec[v62 - 1] )
          break;
        if ( v62 == 4 )
        {
          v64 = 4096;
          v65 = (char *)malloc(0x1000u);
          if ( v65 != nullptr )
          {
            v66 = 0;
            while ( 1 )
            {
              if ( v66 == v64 )
              {
                v64 *= 2LL;
                v67 = (char *)realloc(v65, v64);
                if ( v67 == nullptr )
                {
                  free(v65);
                  break;
                }
                v65 = v67;
              }
              v68 = _acrt_iob_func(0);
              v69 = fread(&v65[v66], 1u, v64 - v66, v68);
              v66 += v69;
              if ( v69 == 0 )
              {
                v70 = (unsigned __int8 *)malloc(0x10000u);
                if ( v70 != nullptr )
                {
                  v71 = 0;
                  v72 = 0;
                  v98 = 0;
                  if ( v66 != 0 )
                  {
                    while ( 1 )
                    {
                      v73 = v66 - v71;
                      if ( v66 == v71 )
                      {
LABEL_134:
                        v92 = 3;
                        goto LABEL_135;
                      }
                      v74 = &v65[v71];
                      v75 = v65[v71];
                      EndPtr = v74;
                      if ( (v75 & 0xC0) != 0 )
                        goto LABEL_133;
                      v76 = v75;
                      Srca = v75 & 7;
                      if ( Srca >= 6 )
                      {
                        v72 = 2;
                        puts("ERR type");
                        goto LABEL_129;
                      }
                      v97 = (v75 & 0x20) != 0;
                      if ( v73 < 2 )
                        goto LABEL_134;
                      v77 = 0;
                      v78 = 0;
                      v79 = 0;
                      while ( 1 )
                      {
                        if ( v79 >= 5 )
                          goto LABEL_133;
                        v80 = v74[v79 + 1];
                        v77 |= (unsigned __int64)(v80 & 0x7F) << v78;
                        if ( v80 >= 0 )
                          break;
                        if ( ++v79 >= v73 - 1 )
                          goto LABEL_133;
                        v74 = EndPtr;
                        v78 += 7;
                      }
                      if ( v79 != 0 && v80 == 0 )
                      {
LABEL_133:
                        v92 = 1;
                        goto LABEL_135;
                      }
                      if ( v77 > 0x10000 )
                      {
                        v92 = 5;
                        goto LABEL_135;
                      }
                      if ( v77 >= 0x100 != ((v75 & 0x20) != 0) )
                        goto LABEL_133;
                      v81 = v79 + 2;
                      v82 = v73 - (v79 + 2);
                      if ( v82 < v77 || v82 - v77 < 2 )
                        goto LABEL_134;
                      v83 = v81 + v77;
                      v84 = sub_140001000((__int64)EndPtr, v81 + v77);
                      if ( v84 != *(_WORD *)(v83 + v86) )
                        break;
                      v87 = v76;
                      v88 = (v76 & 0x10) != 0;
                      v89 = (v87 & 8) != 0;
                      if ( v77 != 0 )
                        memcpy(v70, &EndPtr[v85], v77);
                      v90 = v83 + 2;
                      sub_1400010D0("type=%u flags=%u len=%zu data=", Srca, v89 | (2 * (v88 | (2 * v97))), v77);
                      if ( v77 != 0 )
                      {
                        for ( i = 0; i < v77; ++i )
                          sub_1400010D0("%02x", v70[i]);
                      }
                      else
                      {
                        putchar(45);
                      }
                      putchar(10);
                      v71 = v90 + v98;
                      v98 = v71;
                      if ( v71 >= v66 )
                      {
                        v72 = 0;
                        goto LABEL_129;
                      }
                    }
                    v92 = 4;
LABEL_135:
                    v93 = "ERR hdr";
                    v72 = 2;
                    if ( v92 == 3 )
                    {
                      v72 = 4;
                      puts("ERR trunc");
                    }
                    else if ( v92 == 4 )
                    {
                      v72 = 3;
                      puts("ERR crc");
                    }
                    else
                    {
                      if ( v92 == 5 )
                      {
                        v93 = "ERR len";
                        v72 = 5;
                      }
                      puts(v93);
                    }
                  }
LABEL_129:
                  free(v65);
                  free(v70);
                  return v72;
                }
LABEL_113:
                free(v65);
                free(v70);
                puts("ERR mem");
                return 3;
              }
            }
          }
          v65 = nullptr;
          v70 = (unsigned __int8 *)malloc(0x10000u);
          goto LABEL_113;
        }
      }
LABEL_142:
      puts("ERR usage");
      return 2;
    }
  }
  while ( v10 != 4 );
  v12 = 4096;
  v13 = (char *)malloc(0x1000u);
  if ( v13 == nullptr )
  {
LABEL_29:
    v13 = nullptr;
    v18 = malloc(0x10008u);
    v20 = malloc(0x10000u);
LABEL_30:
    free(v13);
    free(v18);
    free(v20);
    puts("ERR mem");
    return 3;
  }
  v14 = 0;
  while ( 2 )
  {
    if ( v14 == v12 )
    {
      v12 *= 2LL;
      v15 = (char *)realloc(v13, v12);
      if ( v15 == nullptr )
      {
        free(v13);
        goto LABEL_29;
      }
      v13 = v15;
    }
    v16 = _acrt_iob_func(0);
    v17 = fread(&v13[v14], 1u, v12 - v14, v16);
    v14 += v17;
    if ( v17 != 0 )
      continue;
    break;
  }
  v18 = malloc(0x10008u);
  v19 = malloc(0x10000u);
  Src = v19;
  v20 = v19;
  if ( v18 == nullptr || v19 == nullptr )
    goto LABEL_30;
  v21 = 0;
  v22 = 0;
  v23 = 0;
  if ( v14 == 0 )
    goto LABEL_90;
  while ( 2 )
  {
    ++v22;
    v24 = v21;
    for ( j = v22; v21 < v14; ++v21 )
    {
      if ( v13[v21] == 10 )
        break;
    }
    v25 = v21 + 1;
    if ( v21 >= v14 )
      v25 = v21;
    v26 = v21 == v24;
    if ( v21 <= v24 )
    {
LABEL_22:
      if ( !v26 )
        goto LABEL_23;
    }
    else
    {
      if ( v13[v21 - 1] == 13 )
      {
        v26 = --v21 == v24;
        goto LABEL_22;
      }
LABEL_23:
      v27 = 0;
      if ( v24 >= v21 )
        goto LABEL_87;
      do
      {
        if ( v27 >= 6 )
          break;
        while ( v13[v24] == 32 )
        {
          if ( ++v24 >= v21 )
            goto LABEL_35;
        }
        (&String)[v27] = &v13[v24];
        v29 = 0;
        *(&v99 + v27) = 0;
        do
        {
          if ( v13[v24] == 32 )
            break;
          ++v29;
          ++v24;
          *(&v99 + v27) = v29;
        }
        while ( v24 < v21 );
        ++v27;
      }
      while ( v24 < v21 );
LABEL_35:
      if ( v27 != 4
        || (v30 = String, v31 = v99, String[v99] = 0, v32 = strtoul(v30, &EndPtr, 10), v33 = v32, *EndPtr != 0)
        || v31 == 0
        || v32 > 5 )
      {
LABEL_87:
        v61 = v22;
        goto LABEL_86;
      }
      v34 = v104;
      v35 = v100;
      v104[v100] = 0;
      v36 = strtoul(v34, &EndPtr, 10);
      v37 = v36;
      if ( *EndPtr != 0 )
        goto LABEL_85;
      if ( v35 == 0 )
        goto LABEL_85;
      if ( v36 > 1 )
        goto LABEL_85;
      v38 = v105;
      v39 = v101;
      v105[v101] = 0;
      v40 = strtoul(v38, &EndPtr, 10);
      v41 = v40;
      if ( *EndPtr != 0 || v39 == 0 || v40 > 1 )
        goto LABEL_85;
      v42 = v106;
      if ( v102 == 1 && (v43 = 0, *v106 == 45) )
      {
        v44 = Src;
      }
      else
      {
        if ( (v102 & 1) != 0 )
          goto LABEL_85;
        v43 = v102 >> 1;
        if ( v102 >> 1 > 0x10000 )
          goto LABEL_85;
        v44 = Src;
        if ( v43 != 0 )
        {
          v45 = 0;
          while ( 1 )
          {
            v46 = (unsigned __int8)v42[2 * v45];
            if ( (unsigned int)(v46 - 48) > 9 )
            {
              if ( (unsigned int)(v46 - 97) > 5 )
                v47 = (unsigned int)(v46 - 65) > 5 ? -1 : v46 - 55;
              else
                v47 = v46 - 87;
            }
            else
            {
              v47 = v46 - 48;
            }
            v48 = (unsigned __int8)v42[2 * v45 + 1];
            if ( (unsigned int)(v48 - 48) > 9 )
            {
              if ( (unsigned int)(v48 - 97) > 5 )
                v49 = (unsigned int)(v48 - 65) > 5 ? -1 : v48 - 55;
              else
                v49 = v48 - 87;
            }
            else
            {
              v49 = v48 - 48;
            }
            if ( v47 < 0 || v49 < 0 )
              break;
            *((_BYTE *)Src + v45++) = v49 | (16 * v47);
            if ( v45 >= v43 )
              goto LABEL_70;
          }
LABEL_85:
          v61 = j;
LABEL_86:
          sub_1400010D0("ERR line %lu\n", v61);
          v23 = 2;
          goto LABEL_89;
        }
      }
LABEL_70:
      if ( v33 >= 6u || v37 > 1u || v43 > 0x10000 )
        goto LABEL_85;
      v50 = 0;
      v51 = 8 * (v37 & 1 | (2 * (v41 & 1)));
      v52 = v43;
      if ( v43 >= 0x100 )
        v50 = 32;
      *v18 = v33 & 7 | v50 | v51;
      v53 = 0;
      do
      {
        ++v53;
        v54 = v52 & 0x7F;
        v52 >>= 7;
        v55 = v54 | 0x80;
        if ( v52 == 0 )
          v55 = v54;
        v18[v53] = v55;
      }
      while ( v52 != 0 );
      v56 = v53 + 1;
      if ( v43 != 0 )
      {
        memcpy(&v18[v56], v44, v43);
        v56 += v43;
      }
      v57 = sub_140001000((__int64)v18, v56);
      v18[v56] = v57;
      v58 = v56 + 1;
      v18[v58] = HIBYTE(v57);
      v59 = v58 + 1;
      if ( v59 == 0 )
        goto LABEL_85;
      v60 = _acrt_iob_func(1u);
      fwrite(v18, 1u, v59, v60);
      v22 = j;
    }
    if ( v25 < v14 )
    {
      v21 = v25;
      continue;
    }
    break;
  }
  v23 = 0;
LABEL_89:
  v20 = Src;
LABEL_90:
  free(v13);
  free(v18);
  free(v20);
  return v23;
}

