// ---- 0x140001000 sub_140001000 (size=101) ----
__int64 __fastcall sub_140001000(__int64 a1, int a2, const char *a3, _DWORD *a4)
{
  unsigned int v4; // ebx

  v4 = 0;
  if ( a2 <= 0 )
    return 0;
  while ( strcmp((const char *)(a1 + 28LL * v4), a3) != 0 )
  {
    if ( (int)++v4 >= a2 )
      return 0;
  }
  *a4 = *(_DWORD *)(a1 + 28LL * v4 + 24);
  return 1;
}

// ---- 0x140001070 sub_140001070 (size=106) ----
__int64 __fastcall sub_140001070(unsigned __int8 *a1)
{
  __int64 v2; // rbx

  if ( *a1 != 0 && (isalpha(*a1) != 0 || *a1 == 95) )
  {
    v2 = 1;
    if ( a1[1] == 0 )
      return 1;
    while ( isalnum(a1[v2]) != 0 || a1[v2] == 95 )
    {
      if ( a1[++v2] == 0 )
        return 1;
    }
  }
  return 0;
}

// ---- 0x1400010E0 sub_1400010E0 (size=113) ----
__int64 __fastcall sub_1400010E0(char *String, unsigned __int64 *a2)
{
  unsigned __int8 v2; // al
  __int64 v5; // rcx
  unsigned __int64 v6; // rax
  char *EndPtr; // [rsp+30h] [rbp+8h] BYREF

  v2 = *String;
  EndPtr = nullptr;
  if ( v2 <= 0x2Du )
  {
    v5 = 0x280000000001LL;
    if ( _bittest64(&v5, v2) )
      return 0;
  }
  v6 = strtoull(String, &EndPtr, 0);
  if ( EndPtr == String || *EndPtr != 0 )
    return 0;
  *a2 = v6;
  return 1;
}

// ---- 0x140001160 sub_140001160 (size=125) ----
char *__fastcall sub_140001160(char *Str)
{
  __int64 v2; // rdi
  size_t v3; // rax
  char *v4; // rcx
  unsigned __int8 v5; // al
  char *v6; // rdx

  v2 = 0x100002600LL;
  while ( (unsigned __int8)*Str <= 0x20u && _bittest64(&v2, (unsigned __int8)*Str) )
    ++Str;
  v3 = strlen(Str);
  v4 = &Str[v3];
  if ( &Str[v3] > Str )
  {
    while ( 1 )
    {
      v5 = *(v4 - 1);
      v6 = v4 - 1;
      if ( v5 > 0x20u || !_bittest64(&v2, v5) )
        break;
      --v4;
      if ( v6 <= Str )
      {
        *v6 = 0;
        return Str;
      }
    }
  }
  *v4 = 0;
  return Str;
}

// ---- 0x1400011E0 sub_1400011E0 (size=1577) ----
__int64 __fastcall sub_1400011E0(
        __int64 a1,
        unsigned __int64 a2,
        __int64 a3,
        unsigned __int64 a4,
        _DWORD *a5,
        _DWORD *a6)
{
  int v6; // r12d
  __int64 v7; // rax
  int v8; // ebp
  unsigned __int64 v9; // r8
  __int64 v10; // r14
  unsigned int v11; // r11d
  unsigned __int64 v12; // r13
  int v13; // edx
  unsigned __int64 v14; // rcx
  char v15; // dl
  unsigned __int64 v16; // rax
  __int64 v17; // rax
  char v18; // dl
  char *j; // rbx
  size_t v20; // rax
  char *v21; // rcx
  unsigned __int8 v22; // al
  char *v23; // rdx
  char *v24; // rax
  char *v25; // rsi
  int v26; // ecx
  __int64 v27; // rdi
  __int64 v28; // rdi
  size_t v29; // rax
  char *v30; // rcx
  unsigned __int8 v31; // al
  char *v32; // rdx
  char v33; // al
  const char *k; // rsi
  size_t v35; // rax
  char *v36; // rcx
  unsigned __int8 v37; // al
  char *v38; // rdx
  char v39; // al
  const char *v40; // rdi
  int v41; // ebx
  __int64 v42; // r14
  int v44; // r15d
  unsigned __int64 v45; // rbp
  unsigned int v46; // esi
  __int64 v47; // r8
  __int64 v48; // rbx
  int v49; // ebx
  unsigned __int8 v50; // al
  __int64 v51; // rcx
  unsigned __int64 v52; // rax
  int v53; // edx
  _BOOL8 v54; // r8
  unsigned int v55; // r11d
  int v56; // ecx
  __int64 v57; // rax
  __int64 v58; // rdx
  __int64 v59; // rax
  unsigned int v60; // [rsp+20h] [rbp-BE8h]
  int v61; // [rsp+24h] [rbp-BE4h]
  int i; // [rsp+28h] [rbp-BE0h]
  char *EndPtr; // [rsp+30h] [rbp-BD8h] BYREF
  char Str[3016]; // [rsp+40h] [rbp-BC8h] BYREF

  v6 = 0;
  v7 = a1;
  v8 = 0;
  v9 = a2;
  v61 = 0;
  v10 = 0x100002600LL;
  *a5 = 0;
  *a6 = 0;
  while ( 1 )
  {
    v11 = 0;
    v12 = 0;
    v13 = 0;
    v60 = 0;
    if ( v9 != 0 )
      break;
LABEL_119:
    v61 = ++v8;
    if ( v8 >= 2 )
      return v11;
  }
  while ( 1 )
  {
    v14 = 0;
    for ( i = v13 + 1; v12 < v9; v7 = a1 )
    {
      v15 = *(_BYTE *)(v7 + v12);
      if ( v15 == 10 )
        break;
      if ( v14 + 1 >= 0x100 )
        goto LABEL_122;
      ++v12;
      Str[v14++] = v15;
    }
    Str[v14] = 0;
    v16 = v12 + 1;
    if ( v12 >= v9 )
      v16 = v12;
    v12 = v16;
    v17 = 0;
    if ( v14 != 0 )
    {
      while ( 1 )
      {
        v18 = Str[v17];
        if ( v18 == 59 || v18 == 35 )
          break;
        if ( ++v17 >= v14 )
          goto LABEL_15;
      }
      Str[v17] = 0;
    }
LABEL_15:
    for ( j = Str; (unsigned __int8)*j <= 0x20u && _bittest64(&v10, (unsigned __int8)*j); ++j )
      ;
    v20 = strlen(j);
    v21 = &j[v20];
    if ( &j[v20] > j )
    {
      do
      {
        v22 = *(v21 - 1);
        v23 = v21 - 1;
        if ( v22 > 0x20u )
          break;
        if ( !_bittest64(&v10, v22) )
          break;
        --v21;
      }
      while ( v23 > j );
    }
    *v21 = 0;
    if ( *j == 0 )
    {
LABEL_117:
      v11 = v60;
      goto LABEL_118;
    }
    v24 = strchr(j, 58);
    v25 = v24;
    if ( v24 != nullptr )
      break;
LABEL_45:
    v33 = *j;
    for ( k = j; v33 != 0; v33 = *++j )
    {
      if ( v33 == 32 )
        break;
      if ( v33 == 9 )
        break;
    }
    if ( *j != 0 )
    {
      *j++ = 0;
      while ( (unsigned __int8)*j <= 0x20u && _bittest64(&v10, (unsigned __int8)*j) )
        ++j;
      v35 = strlen(j);
      v36 = &j[v35];
      if ( &j[v35] > j )
      {
        do
        {
          v37 = *(v36 - 1);
          v38 = v36 - 1;
          if ( v37 > 0x20u )
            break;
          if ( !_bittest64(&v10, v37) )
            break;
          --v36;
        }
        while ( v38 > j );
      }
      *v36 = 0;
      v39 = *j;
    }
    else
    {
      v39 = 0;
    }
    v40 = nullptr;
    if ( v39 != 0 )
      v40 = j;
    v41 = 0;
    while ( 1 )
    {
      v42 = 2LL * v41;
      if ( strcmp(k, (&off_1400042A0)[2 * v41]) == 0 )
        break;
      if ( ++v41 >= 30 )
      {
        *a5 = i;
        return 0;
      }
    }
    if ( v41 < 0 )
      goto LABEL_122;
    v44 = *((_DWORD *)&off_1400042A0 + 4 * v41 + 3);
    LOWORD(v45) = 0;
    LOWORD(v46) = 0;
    if ( v44 == 0 )
    {
      if ( v40 != nullptr )
        goto LABEL_122;
      v47 = 1;
      goto LABEL_101;
    }
    if ( (unsigned int)(v44 - 1) > 1 )
    {
      if ( v40 == nullptr || *v40 == 0 || isalpha(*(unsigned __int8 *)v40) == 0 && *v40 != 95 )
        goto LABEL_122;
      v48 = 1;
      if ( v40[1] != 0 )
      {
        while ( isalnum((unsigned __int8)v40[v48]) != 0 || v40[v48] == 95 )
        {
          if ( v40[++v48] == 0 )
            goto LABEL_79;
        }
        goto LABEL_122;
      }
LABEL_79:
      if ( v61 == 1 )
      {
        v49 = 0;
        if ( v6 <= 0 )
          goto LABEL_122;
        while ( strcmp(&Str[28 * v49 + 256], v40) != 0 )
        {
          if ( ++v49 >= v6 )
          {
            *a5 = i;
            return 0;
          }
        }
        v46 = *(_DWORD *)&Str[28 * v49 + 280];
        if ( v46 > 0xFFFF )
          goto LABEL_122;
      }
      v47 = 3;
      goto LABEL_101;
    }
    if ( v40 == nullptr )
      goto LABEL_122;
    v50 = *v40;
    EndPtr = nullptr;
    if ( v50 <= 0x2Du )
    {
      v51 = 0x280000000001LL;
      if ( _bittest64(&v51, v50) )
        goto LABEL_122;
    }
    v45 = strtoull(v40, &EndPtr, 0);
    if ( EndPtr == v40 || *EndPtr != 0 )
      goto LABEL_122;
    v52 = 0xFFFF;
    v53 = (int)(&off_1400042A0)[2 * v41 + 1];
    if ( (unsigned int)(v53 - 1) > 1 && v44 == 1 )
      v52 = 15;
    if ( v45 > v52 )
      goto LABEL_122;
    if ( v53 == 1 )
    {
      v54 = v45 > 0xFF;
LABEL_100:
      v47 = v54 + 2;
      goto LABEL_101;
    }
    if ( v53 != 2 )
    {
      v54 = v44 != 1;
      goto LABEL_100;
    }
    v47 = 3;
LABEL_101:
    if ( v61 == 1 )
    {
      v55 = v60;
      if ( v47 + (unsigned __int64)v60 > a4 )
      {
        *a6 = 1;
        goto LABEL_122;
      }
      *(_BYTE *)(v60 + a3) = (&off_1400042A0)[v42 + 1];
      v56 = (int)(&off_1400042A0)[v42 + 1];
      v57 = v60 + 1;
      v58 = v57;
      if ( v56 == 1 )
      {
        if ( v47 != 2 )
        {
          *(_BYTE *)(v60 + a3) = 2;
          *(_BYTE *)(v60 + 2 + a3) = BYTE1(v45);
        }
        *(_BYTE *)(a3 + v57) = v45;
      }
      else if ( v56 == 2 )
      {
        *(_BYTE *)(v57 + a3) = v45;
        *(_BYTE *)(v60 + 2 + a3) = BYTE1(v45);
      }
      else if ( v44 == 1 )
      {
        *(_BYTE *)(a3 + v57) = v45;
      }
      else
      {
        v59 = v60 + 2;
        if ( v44 == 2 )
        {
          *(_BYTE *)(a3 + v58) = v45;
          *(_BYTE *)(v59 + a3) = BYTE1(v45);
        }
        else
        {
          *(_BYTE *)(a3 + v58) = v46;
          *(_BYTE *)(v59 + a3) = BYTE1(v46);
        }
      }
    }
    else
    {
      v55 = v60;
    }
    v11 = v47 + v55;
    v60 = v11;
    if ( v11 > 0xFFFF )
      goto LABEL_122;
    v8 = v61;
    v10 = 0x100002600LL;
LABEL_118:
    v9 = a2;
    v7 = a1;
    v13 = i;
    if ( v12 >= a2 )
      goto LABEL_119;
  }
  *v24 = 0;
  v26 = (unsigned __int8)*j;
  if ( (_BYTE)v26 == 0 || isalpha(v26) == 0 && *j != 95 )
    goto LABEL_122;
  v27 = 1;
  if ( j[1] == 0 )
  {
LABEL_32:
    if ( strlen(j) >= 0x18 )
      goto LABEL_122;
    if ( v8 == 0 )
    {
      if ( v6 >= 96 )
        goto LABEL_122;
      v28 = 28LL * v6;
      strcpy(&Str[v28 + 256], j);
      ++v6;
      *(_DWORD *)&Str[v28 + 280] = v60;
    }
    for ( j = v25 + 1; (unsigned __int8)*j <= 0x20u && _bittest64(&v10, (unsigned __int8)*j); ++j )
      ;
    v29 = strlen(j);
    v30 = &j[v29];
    if ( &j[v29] > j )
    {
      do
      {
        v31 = *(v30 - 1);
        v32 = v30 - 1;
        if ( v31 > 0x20u )
          break;
        if ( !_bittest64(&v10, v31) )
          break;
        --v30;
      }
      while ( v32 > j );
    }
    *v30 = 0;
    if ( *j == 0 )
      goto LABEL_117;
    goto LABEL_45;
  }
  while ( isalnum((unsigned __int8)j[v27]) != 0 || j[v27] == 95 )
  {
    if ( j[++v27] == 0 )
      goto LABEL_32;
  }
LABEL_122:
  *a5 = i;
  return 0;
}

// ---- 0x140001810 sub_140001810 (size=1384) ----
__int64 __fastcall sub_140001810(
        __int64 a1,
        unsigned __int64 a2,
        void (__fastcall *a3)(__int64, _QWORD, unsigned __int64),
        __int64 a4)
{
  __int64 v4; // rbx
  __int64 v5; // r15
  unsigned __int64 v6; // rdi
  __int64 v11; // rcx
  unsigned __int64 v12; // r8
  unsigned __int16 *v13; // rax
  unsigned __int64 v14; // r9
  __int64 v15; // rax
  unsigned __int64 v16; // r8
  unsigned __int64 *v17; // r10
  unsigned __int64 v18; // rax
  unsigned __int64 v19; // r8
  unsigned __int64 v20; // rax
  unsigned __int64 v21; // r8
  unsigned __int16 *v23; // r8
  int v24; // eax
  __int64 v25; // rdx
  __int64 v26; // rcx
  __int64 v27; // rcx
  int v28; // ecx
  __int64 v29; // rax
  __int64 v30; // r8
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // r9
  _QWORD v34[312]; // [rsp+20h] [rbp-E0h] BYREF

  v4 = 0;
  v5 = 0;
  v6 = 0;
  memset(v34, 0, 128);
  if ( a2 != 0 )
  {
    while ( 1 )
    {
      v11 = *(unsigned __int8 *)(v6 + a1);
      v12 = ++v6;
      switch ( v11 )
      {
        case 0LL:
          return 0;
        case 1LL:
          if ( ++v6 > a2 )
            return 1;
          if ( (unsigned int)v4 >= 0x100 )
            return 2;
          v34[v4 + 16] = *(unsigned __int8 *)(v12 + a1);
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 2LL:
          if ( v6 + 2 > a2 )
            return 1;
          if ( (unsigned int)v4 >= 0x100 )
            return 2;
          v13 = (unsigned __int16 *)(v6 + a1);
          v6 += 2LL;
          v34[v4 + 16] = *v13;
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 3LL:
          if ( (unsigned int)(v4 - 1) > 0xFE )
            return 2;
          v34[v4 + 16] = v34[(unsigned int)(v4 - 1) + 16];
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 4LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          goto LABEL_72;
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
          if ( (unsigned int)v4 < 2 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          v14 = v34[v4 + 16];
          v15 = (unsigned int)(v4 - 1);
          v16 = v34[v15 + 16];
          v17 = &v34[v15 + 16];
          switch ( (int)v11 )
          {
            case 5:
              *v17 = v14 + v16;
              goto LABEL_72;
            case 6:
              *v17 = v16 - v14;
              goto LABEL_72;
            case 7:
              *v17 = v14 * v16;
              goto LABEL_72;
            case 8:
              if ( v14 == 0 )
                return 3;
              *v17 = v16 / v14;
              goto LABEL_72;
            case 9:
              if ( v14 == 0 )
                return 3;
              *v17 = v16 % v14;
              break;
            case 11:
              *v17 = v14 & v16;
              goto LABEL_72;
            case 12:
              *v17 = v14 | v16;
              goto LABEL_72;
            case 13:
              *v17 = v14 ^ v16;
              goto LABEL_72;
            case 14:
              v18 = v16 << v14;
              v19 = 0;
              if ( v14 < 0x40 )
                v19 = v18;
              *v17 = v19;
              goto LABEL_72;
            case 15:
              v20 = v16 >> v14;
              v21 = 0;
              if ( v14 < 0x40 )
                v21 = v20;
              *v17 = v21;
              goto LABEL_72;
            case 17:
              *v17 = v16 < v14;
              goto LABEL_72;
            default:
              *v17 = v16 == v14;
              goto LABEL_72;
          }
          goto LABEL_72;
        case 10LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v34[(unsigned int)(v4 - 1) + 16] = -v34[(unsigned int)(v4 - 1) + 16];
          goto LABEL_72;
        case 16LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v34[(unsigned int)(v4 - 1) + 16] = ~v34[(unsigned int)(v4 - 1) + 16];
          goto LABEL_72;
        case 19LL:
          if ( v6 + 2 > a2 )
            return 1;
          v6 = *(unsigned __int16 *)(v6 + a1);
          if ( v6 > a2 )
            return 1;
          goto LABEL_72;
        case 20LL:
        case 21LL:
          if ( v6 + 2 > a2 )
            return 1;
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          v23 = (unsigned __int16 *)(v6 + a1);
          v6 += 2LL;
          v24 = 0;
          v25 = v34[v4 + 16];
          if ( (_BYTE)v11 == 20 )
            LOBYTE(v24) = v25 == 0;
          else
            LOBYTE(v24) = v25 != 0;
          if ( v24 == 0 )
            goto LABEL_72;
          v6 = *v23;
          if ( v6 <= a2 )
            goto LABEL_72;
          return 1;
        case 22LL:
          if ( v6 + 1 > a2 )
            return 1;
          v26 = *(unsigned __int8 *)(v6 + a1);
          if ( (unsigned __int8)v26 >= 0x10u )
            return 5;
          if ( (unsigned int)v4 >= 0x100 )
            return 2;
          ++v6;
          v34[v4 + 16] = v34[v26];
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 23LL:
          if ( v6 + 1 > a2 )
            return 1;
          v27 = *(unsigned __int8 *)(v6 + a1);
          if ( (unsigned __int8)v27 >= 0x10u )
            return 5;
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          ++v6;
          v34[v27] = v34[(unsigned int)v4 + 16];
LABEL_72:
          if ( v6 >= a2 )
            return 1;
          break;
        case 24LL:
          if ( (_DWORD)v4 == 0 )
            return 2;
          v4 = (unsigned int)(v4 - 1);
          if ( a3 != nullptr )
            a3(a4, v34[v4 + 16], v6);
          goto LABEL_72;
        case 25LL:
          if ( v6 + 2 > a2 || *(unsigned __int16 *)(v6 + a1) > a2 )
            return 1;
          if ( (unsigned int)v5 >= 0x40 )
            return 4;
          v28 = v6 + 2;
          v6 = *(unsigned __int16 *)(v6 + a1);
          *((_DWORD *)&v34[272] + v5) = v28;
          v5 = (unsigned int)(v5 + 1);
          goto LABEL_72;
        case 26LL:
          if ( (_DWORD)v5 == 0 )
            return 4;
          v5 = (unsigned int)(v5 - 1);
          v6 = *((unsigned int *)&v34[272] + (unsigned int)v5);
          goto LABEL_72;
        case 27LL:
          if ( (unsigned int)v4 < 2 )
            return 2;
          v29 = (unsigned int)(v4 - 1);
          v30 = v34[v29 + 16];
          v34[v29 + 16] = v34[(unsigned int)(v4 - 2) + 16];
          v34[(unsigned int)(v4 - 2) + 16] = v30;
          goto LABEL_72;
        case 28LL:
          v31 = (unsigned int)(v4 - 2);
          if ( (unsigned int)v31 > 0xFD )
            return 2;
          v34[v4 + 16] = v34[v31 + 16];
          v4 = (unsigned int)(v4 + 1);
          goto LABEL_72;
        case 29LL:
          if ( (unsigned int)v4 < 3 )
            return 2;
          v32 = (unsigned int)(v4 - 3);
          v33 = v34[v32 + 16];
          v34[v32 + 16] = v34[(unsigned int)(v4 - 2) + 16];
          v34[(unsigned int)(v4 - 2) + 16] = v34[(unsigned int)(v4 - 1) + 16];
          v34[(unsigned int)(v4 - 1) + 16] = v33;
          goto LABEL_72;
        default:
          return 6;
      }
    }
  }
  return 1;
}

// ---- 0x140001DD0 main (size=721) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  __int64 v12; // rax
  void *v13; // rbx
  void *v14; // rdi
  size_t v16; // rsi
  FILE *v17; // rax
  __int64 v18; // rcx
  char v19; // al
  __int64 v20; // rax
  void *v21; // rsi
  int v22; // edi
  int v23; // edi
  int v24; // edi
  int v25; // edi
  int v26; // edi
  int v27; // [rsp+50h] [rbp+8h] BYREF
  unsigned __int64 v28; // [rsp+60h] [rbp+18h] BYREF
  unsigned __int64 v29; // [rsp+68h] [rbp+20h] BYREF

  v5 = __acrt_iob_func(0);
  v6 = _fileno(v5);
  _setmode(v6, 0x8000);
  v7 = __acrt_iob_func(1u);
  v8 = _fileno(v7);
  _setmode(v8, 0x8000);
  if ( argc == 2 )
  {
    v9 = argv[1];
    v10 = 0;
    do
    {
      v11 = v9[v10++];
      if ( v11 != aAsm[v10 - 1] )
      {
        v18 = 0;
        while ( 1 )
        {
          v19 = v9[v18++];
          if ( v19 != aRun[v18 - 1] )
            goto LABEL_35;
          if ( v18 == 4 )
          {
            v28 = 0;
            v20 = sub_140002120(&v28, v9, "run");
            v21 = (void *)v20;
            if ( v20 == 0 )
              goto LABEL_8;
            v22 = sub_140001810(v20, v28, (void (__fastcall *)(__int64, _QWORD, unsigned __int64))sub_140002110, 0);
            free(v21);
            if ( v22 != 0 )
            {
              v23 = v22 - 1;
              if ( v23 != 0 )
              {
                v24 = v23 - 1;
                if ( v24 != 0 )
                {
                  v25 = v24 - 1;
                  if ( v25 != 0 )
                  {
                    v26 = v25 - 1;
                    if ( v26 != 0 )
                    {
                      if ( v26 == 1 )
                        puts("ERR local");
                      else
                        puts("ERR op");
                      return 2;
                    }
                    else
                    {
                      puts("ERR call");
                      return 5;
                    }
                  }
                  else
                  {
                    puts("ERR div");
                    return 6;
                  }
                }
                else
                {
                  puts("ERR stack");
                  return 5;
                }
              }
              else
              {
                puts("ERR ip");
                return 4;
              }
            }
            return 0;
          }
        }
      }
    }
    while ( v10 != 4 );
    v29 = 0;
    v12 = sub_140002120(&v29, v9, "asm");
    LODWORD(v28) = 0;
    v13 = (void *)v12;
    v27 = 0;
    if ( v12 == 0 )
    {
LABEL_8:
      puts("ERR mem");
      return 3;
    }
    v14 = malloc(0x10000u);
    if ( v14 == nullptr )
    {
      free(v13);
      goto LABEL_8;
    }
    v16 = sub_1400011E0((__int64)v13, v29, (__int64)v14, 0x10000u, &v28, &v27);
    if ( v16 == 0 )
    {
      if ( (_DWORD)v28 != 0 )
      {
        if ( v27 != 0 )
          goto LABEL_15;
        sub_1400020B0("ERR asm %d\n");
      }
      else
      {
        if ( v27 == 0 )
          goto LABEL_12;
LABEL_15:
        puts("ERR big");
      }
      free(v13);
      free(v14);
      return 2;
    }
LABEL_12:
    v17 = __acrt_iob_func(1u);
    fwrite(v14, 1u, v16, v17);
    free(v13);
    free(v14);
    return 0;
  }
  else
  {
LABEL_35:
    puts("ERR usage");
    return 2;
  }
}

// ---- 0x140002110 sub_140002110 (size=12) ----
int __fastcall sub_140002110(__int64 a1, __int64 a2)
{
  return sub_1400020B0("%llu\n", a2);
}

// ---- 0x140002120 sub_140002120 (size=173) ----
char *__fastcall sub_140002120(_QWORD *a1)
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

