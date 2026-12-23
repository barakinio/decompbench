// ---- 0x140001000 sub_140001000 (size=316) ----
__int64 __fastcall sub_140001000(unsigned int a1, int a2, __int64 *a3)
{
  __int64 v3; // r11
  unsigned int v5; // r9d
  unsigned __int8 v7; // al
  char *v8; // rdx
  __int64 v9; // rcx

  v3 = (int)a1;
  if ( a1 > 0xFF || (unsigned int)a2 > 0xC )
    return 0;
  v5 = 0;
  while ( *((_BYTE *)&unk_1400050AC + 112 * v5) != 0 )
  {
    if ( byte_14000511C[112 * v5] == 0 )
    {
      ++v5;
LABEL_13:
      if ( v5 == 512 )
        return 0xFFFFFFFFLL;
      break;
    }
    if ( byte_14000511C[112 * v5 + 112] == 0 )
    {
      v5 += 2;
      goto LABEL_13;
    }
    if ( byte_14000511C[112 * v5 + 224] == 0 )
    {
      v5 += 3;
      goto LABEL_13;
    }
    v5 += 4;
    if ( (int)v5 >= 512 )
      goto LABEL_13;
  }
  v7 = 0;
  v8 = (char *)&unk_1400050A0 + 112 * (int)v5;
  *(_OWORD *)v8 = 0;
  *((_OWORD *)v8 + 1) = 0;
  *((_OWORD *)v8 + 2) = 0;
  *((_OWORD *)v8 + 3) = 0;
  *((_OWORD *)v8 + 4) = 0;
  *((_OWORD *)v8 + 5) = 0;
  *((_OWORD *)v8 + 6) = 0;
  v8[12] = 1;
  v8[14] = a2;
  if ( a2 > 2 )
    v7 = (a2 > 6) + 1;
  ++dword_1400138A0;
  v9 = qword_1400138B8 + 1;
  v8[15] = v7;
  qword_1400138B8 = v9;
  *(_QWORD *)v8 = v9;
  qword_1400138A8 += qword_140003260[v7];
  qword_1400130A0[v3] = (__int64)v8;
  if ( a3 != nullptr )
    *a3 = v9;
  return 1;
}

// ---- 0x140001140 sub_140001140 (size=599) ----
__int64 __fastcall sub_140001140(_DWORD *a1, _DWORD *a2)
{
  __int64 v2; // r8
  int v3; // r10d
  int v4; // r11d
  __int64 i; // r9
  __int64 v8; // rdx
  __int64 v9; // rcx
  int v10; // edx
  __int64 v11; // r9
  __int64 v12; // rax
  int v13; // edx
  __int64 v14; // rcx
  __int64 v15; // r8
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // r9
  __int64 v19; // rax
  __int64 v20; // r9
  __int64 v21; // rax
  __int64 result; // rax
  __int64 v23; // r9
  _QWORD v24[512]; // [rsp+0h] [rbp-1008h]

  v2 = 0;
  v3 = 0;
  v4 = 0;
  for ( i = 0; i != 256; i += 2 )
  {
    v8 = qword_1400130A0[i];
    if ( v8 != 0 && *(_BYTE *)(v8 + 13) == 0 )
    {
      v24[v2] = v8;
      v2 = (unsigned int)(v2 + 1);
      ++v3;
      *(_BYTE *)(v8 + 13) = 1;
    }
    v9 = qword_1400130A8[i];
    if ( v9 != 0 && *(_BYTE *)(v9 + 13) == 0 )
    {
      v24[v2] = v9;
      v2 = (unsigned int)(v2 + 1);
      ++v3;
      *(_BYTE *)(v9 + 13) = 1;
    }
  }
  while ( (_DWORD)v2 != 0 )
  {
    v2 = (unsigned int)(v2 - 1);
    v10 = 0;
    v11 = v24[v2];
    if ( *(_BYTE *)(v11 + 14) != 0 )
    {
      do
      {
        v12 = *(_QWORD *)(v11 + 8LL * v10 + 16);
        if ( v12 != 0 && *(_BYTE *)(v12 + 13) == 0 )
        {
          v24[v2] = v12;
          v2 = (unsigned int)(v2 + 1);
          ++v3;
          *(_BYTE *)(v12 + 13) = 1;
        }
        ++v10;
      }
      while ( v10 < *(unsigned __int8 *)(v11 + 14) );
    }
  }
  v13 = dword_1400138A0;
  v14 = 0;
  v15 = qword_1400138A8;
  do
  {
    v16 = 112 * v14;
    if ( *((_BYTE *)&unk_1400050AC + 112 * v14) != 0 )
    {
      if ( byte_1400050AD[112 * v14] != 0 )
      {
        byte_1400050AD[112 * v14] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v16) = 0;
        v17 = byte_1400050AF[v16];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003260[v17];
        qword_1400138A8 = v15;
      }
    }
    v18 = 112 * (v14 + 1);
    if ( *((_BYTE *)&unk_1400050AC + v18) != 0 )
    {
      if ( byte_1400050AD[v18] != 0 )
      {
        byte_1400050AD[v18] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v18) = 0;
        v19 = byte_1400050AF[v18];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003260[v19];
        qword_1400138A8 = v15;
      }
    }
    v20 = 112 * (v14 + 2);
    if ( *((_BYTE *)&unk_1400050AC + v20) != 0 )
    {
      if ( byte_1400050AD[v20] != 0 )
      {
        byte_1400050AD[v20] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v20) = 0;
        v21 = byte_1400050AF[v20];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003260[v21];
        qword_1400138A8 = v15;
      }
    }
    result = v14 + 3;
    v23 = 112 * (v14 + 3);
    if ( *((_BYTE *)&unk_1400050AC + v23) != 0 )
    {
      if ( byte_1400050AD[v23] != 0 )
      {
        byte_1400050AD[v23] = 0;
      }
      else
      {
        --v13;
        *((_BYTE *)&unk_1400050AC + v23) = 0;
        result = byte_1400050AF[v23];
        ++v4;
        dword_1400138A0 = v13;
        v15 -= qword_140003260[result];
        qword_1400138A8 = v15;
      }
    }
    v14 += 4;
  }
  while ( v14 != 512 );
  *a1 = v3;
  *a2 = v4;
  return result;
}

// ---- 0x1400013A0 sub_1400013A0 (size=42) ----
__int64 __fastcall sub_1400013A0(unsigned int a1)
{
  if ( a1 > 0xFF || qword_1400130A0[a1] == 0 )
    return 0;
  qword_1400130A0[a1] = 0;
  return 1;
}

// ---- 0x1400013D0 sub_1400013D0 (size=41) ----
__int64 __fastcall sub_1400013D0(unsigned int a1, _DWORD *a2)
{
  __int64 v2; // rax

  if ( a1 > 0xFF )
    return 0;
  v2 = qword_1400130A0[a1];
  if ( v2 == 0 )
    return 0;
  *a2 = *(_DWORD *)(v2 + 8);
  return 1;
}

// ---- 0x140001400 sub_140001400 (size=78) ----
__int64 sub_140001400()
{
  memset(&unk_1400050A0, 0, 0xE000u);
  memset(qword_1400130A0, 0, 0x800u);
  dword_1400138A0 = 0;
  qword_1400138A8 = 0;
  qword_1400138B0 = 0;
  qword_1400138B8 = 0;
  return 0;
}

// ---- 0x140001450 sub_140001450 (size=127) ----
__int64 __fastcall sub_140001450(unsigned int a1, int a2, unsigned int a3)
{
  __int64 v3; // rcx
  __int64 v5; // r8

  if ( a1 > 0xFF )
    return 0;
  v3 = qword_1400130A0[a1];
  if ( v3 == 0 )
    return 0;
  if ( a2 < 0 || a2 >= *(unsigned __int8 *)(v3 + 14) )
    return 0xFFFFFFFFLL;
  if ( a3 == -1 )
  {
    ++qword_1400138B0;
    *(_QWORD *)(v3 + 8LL * a2 + 16) = 0;
    return 1;
  }
  else if ( a3 <= 0xFF && (v5 = qword_1400130A0[a3]) != 0 )
  {
    ++qword_1400138B0;
    *(_QWORD *)(v3 + 8LL * a2 + 16) = v5;
    return 1;
  }
  else
  {
    return 4294967294LL;
  }
}

// ---- 0x1400014D0 sub_1400014D0 (size=39) ----
__int64 __fastcall sub_1400014D0(unsigned int a1, int a2)
{
  __int64 v2; // rcx

  if ( a1 > 0xFF )
    return 0;
  v2 = qword_1400130A0[a1];
  if ( v2 == 0 )
    return 0;
  *(_DWORD *)(v2 + 8) = a2;
  return 1;
}

// ---- 0x140001500 sub_140001500 (size=29) ----
__int64 __fastcall sub_140001500(_DWORD *a1, _QWORD *a2, _QWORD *a3)
{
  __int64 result; // rax

  *a1 = dword_1400138A0;
  *a2 = qword_1400138A8;
  result = qword_1400138B0;
  *a3 = qword_1400138B0;
  return result;
}

// ---- 0x140001570 main (size=1804) ----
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
  unsigned __int64 v13; // rdi
  char *v14; // rax
  size_t v16; // rax
  char v17; // al
  __int64 v18; // rcx
  char v19; // al
  char *v20; // rbx
  unsigned int v21; // edi
  char *v22; // rbx
  int v23; // eax
  int v24; // eax
  __int64 v25; // rcx
  char v26; // al
  char *v27; // rbx
  unsigned int v28; // edi
  char *v29; // rbx
  unsigned __int64 v30; // rax
  const char *v31; // rcx
  __int64 v32; // rcx
  char v33; // al
  char *v34; // rbx
  unsigned int v35; // eax
  __int64 v36; // rcx
  char v37; // al
  char *v38; // rbx
  unsigned int v39; // esi
  char *v40; // rbx
  int v41; // edi
  char *v42; // rbx
  unsigned int v43; // eax
  int v44; // eax
  __int64 v45; // rcx
  char v46; // al
  char *v47; // rbx
  unsigned int v48; // eax
  __int64 v49; // rcx
  char v50; // al
  __int64 v51; // rcx
  char v52; // al
  __int64 v53; // [rsp+30h] [rbp-39h] BYREF
  __int64 v54; // [rsp+38h] [rbp-31h] BYREF
  __int64 v55; // [rsp+40h] [rbp-29h]
  char *String; // [rsp+48h] [rbp-21h]
  char *v57; // [rsp+50h] [rbp-19h]
  char *v58; // [rsp+58h] [rbp-11h]
  char *EndPtr; // [rsp+D0h] [rbp+67h] BYREF
  char *v60; // [rsp+D8h] [rbp+6Fh] BYREF
  __int64 v61; // [rsp+E0h] [rbp+77h] BYREF
  char *i; // [rsp+E8h] [rbp+7Fh]

  v3 = 4096;
  v4 = (char *)malloc(0x1000u);
  if ( v4 == nullptr )
    goto LABEL_14;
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
LABEL_14:
        puts("ERR mem");
        return 3;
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
  sub_140001400();
  if ( v5 == 0 )
    goto LABEL_120;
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
    if ( *v12 != 0 )
    {
      do
      {
        if ( v13 >= 8 )
          break;
        while ( 1 )
        {
          v17 = *v12;
          if ( *v12 != 32 && v17 != 9 )
            break;
          ++v12;
        }
        if ( v17 == 0 )
          break;
        *(&v55 + v13++) = (__int64)v12;
        do
        {
          if ( v17 == 32 )
            break;
          if ( v17 == 9 )
            break;
          v17 = *++v12;
        }
        while ( v17 != 0 );
        if ( *v12 == 0 )
          break;
        *v12++ = 0;
      }
      while ( *v12 != 0 );
      if ( v13 != 0 )
        break;
    }
LABEL_112:
    if ( v9 >= v5 )
      goto LABEL_119;
  }
  v18 = 0;
  while ( 2 )
  {
    v19 = *(_BYTE *)(v55 + v18++);
    if ( v19 != aNew[v18 - 1] )
    {
      v25 = 0;
      do
      {
        v26 = *(_BYTE *)(v55 + v25++);
        if ( v26 != aSet[v25 - 1] )
        {
          v32 = 0;
          do
          {
            v33 = *(_BYTE *)(v55 + v32++);
            if ( v33 != aGet[v32 - 1] )
            {
              v36 = 0;
              do
              {
                v37 = *(_BYTE *)(v55 + v36++);
                if ( v37 != aLink[v36 - 1] )
                {
                  v45 = 0;
                  do
                  {
                    v46 = *(_BYTE *)(v55 + v45++);
                    if ( v46 != aDrop[v45 - 1] )
                    {
                      v49 = 0;
                      do
                      {
                        v50 = *(_BYTE *)(v55 + v49++);
                        if ( v50 != aCollect[v49 - 1] )
                        {
                          v51 = 0;
                          while ( 1 )
                          {
                            v52 = *(_BYTE *)(v55 + v51++);
                            if ( v52 != aStat[v51 - 1] )
                              goto LABEL_117;
                            if ( v51 == 5 )
                            {
                              LODWORD(EndPtr) = 0;
                              v61 = 0;
                              v60 = nullptr;
                              if ( v13 != 1 )
                                goto LABEL_117;
                              sub_140001500(&EndPtr, &v61, &v60);
                              sub_140001CF0("stat live=%u bytes=%llu barriers=%llu\n");
                              goto LABEL_112;
                            }
                          }
                        }
                      }
                      while ( v49 != 8 );
                      LODWORD(v61) = 0;
                      LODWORD(v60) = 0;
                      LODWORD(EndPtr) = 0;
                      v53 = 0;
                      v54 = 0;
                      if ( v13 != 1 )
                        goto LABEL_117;
                      sub_140001140(&v61, &v60);
                      sub_140001500(&EndPtr, &v53, &v54);
                      sub_140001CF0("collect marked=%u freed=%u live=%u bytes=%llu\n");
                      goto LABEL_112;
                    }
                  }
                  while ( v45 != 5 );
                  if ( v13 != 2 )
                    goto LABEL_117;
                  v47 = String;
                  EndPtr = nullptr;
                  if ( String == nullptr )
                    goto LABEL_117;
                  if ( *String == 0 )
                    goto LABEL_117;
                  v48 = strtoll(String, &EndPtr, 10);
                  if ( EndPtr == v47 || *EndPtr != 0 )
                    goto LABEL_117;
                  if ( (unsigned int)sub_1400013A0(v48) == 0 )
                    goto LABEL_61;
                  sub_140001CF0("drop %lld\n");
                  goto LABEL_112;
                }
              }
              while ( v36 != 5 );
              if ( v13 != 4 )
                goto LABEL_117;
              v38 = String;
              EndPtr = nullptr;
              if ( String == nullptr )
                goto LABEL_117;
              if ( *String == 0 )
                goto LABEL_117;
              v39 = strtoll(String, &EndPtr, 10);
              if ( EndPtr == v38 )
                goto LABEL_117;
              if ( *EndPtr != 0 )
                goto LABEL_117;
              v40 = v57;
              EndPtr = nullptr;
              if ( v57 == nullptr )
                goto LABEL_117;
              if ( *v57 == 0 )
                goto LABEL_117;
              v41 = strtoll(v57, &EndPtr, 10);
              if ( EndPtr == v40 )
                goto LABEL_117;
              if ( *EndPtr != 0 )
                goto LABEL_117;
              v42 = v58;
              EndPtr = nullptr;
              if ( v58 == nullptr )
                goto LABEL_117;
              if ( *v58 == 0 )
                goto LABEL_117;
              v43 = strtoll(v58, &EndPtr, 10);
              if ( EndPtr == v42 || *EndPtr != 0 )
                goto LABEL_117;
              v44 = sub_140001450(v39, v41, v43);
              switch ( v44 )
              {
                case 0:
                  goto LABEL_61;
                case -2:
                  v31 = "ERR target";
                  break;
                case -1:
                  v31 = "ERR child";
                  break;
                default:
                  goto LABEL_112;
              }
              goto LABEL_118;
            }
          }
          while ( v32 != 4 );
          LODWORD(EndPtr) = 0;
          if ( v13 != 2 )
            goto LABEL_117;
          v34 = String;
          v60 = nullptr;
          if ( String == nullptr )
            goto LABEL_117;
          if ( *String == 0 )
            goto LABEL_117;
          v35 = strtoll(String, &v60, 10);
          if ( v60 == v34 || *v60 != 0 )
            goto LABEL_117;
          if ( (unsigned int)sub_1400013D0(v35, &EndPtr) == 0 )
            goto LABEL_61;
          sub_140001CF0("get %lld %u\n");
          goto LABEL_112;
        }
      }
      while ( v25 != 4 );
      if ( v13 != 3 )
        goto LABEL_117;
      v27 = String;
      EndPtr = nullptr;
      if ( String == nullptr )
        goto LABEL_117;
      if ( *String == 0 )
        goto LABEL_117;
      v28 = strtoll(String, &EndPtr, 10);
      if ( EndPtr == v27 )
        goto LABEL_117;
      if ( *EndPtr != 0 )
        goto LABEL_117;
      v29 = v57;
      EndPtr = nullptr;
      if ( v57 == nullptr )
        goto LABEL_117;
      if ( *v57 == 0 )
        goto LABEL_117;
      v30 = strtoll(v57, &EndPtr, 10);
      if ( EndPtr == v29 || *EndPtr != 0 || v30 > 0xFFFFFFFF )
        goto LABEL_117;
      if ( (unsigned int)sub_1400014D0(v28, v30) != 0 )
        goto LABEL_112;
LABEL_61:
      v31 = "ERR slot";
      goto LABEL_118;
    }
    if ( v18 != 4 )
      continue;
    break;
  }
  v60 = nullptr;
  if ( v13 != 3
    || (v20 = String, EndPtr = nullptr, String == nullptr)
    || *String == 0
    || (v21 = strtoll(String, &EndPtr, 10), EndPtr == v20)
    || *EndPtr != 0
    || (v22 = v57, EndPtr = nullptr, v57 == nullptr)
    || *v57 == 0
    || (v23 = strtoll(v57, &EndPtr, 10), EndPtr == v22)
    || *EndPtr != 0
    || (v24 = sub_140001000(v21, v23, (__int64 *)&v60)) == 0 )
  {
LABEL_117:
    v31 = "ERR cmd";
LABEL_118:
    puts(v31);
    v10 = 2;
    goto LABEL_119;
  }
  if ( v24 >= 0 )
  {
    sub_140001CF0("new %lld id=%llu\n");
    goto LABEL_112;
  }
  puts("ERR oom");
  v10 = 5;
LABEL_119:
  v4 = i;
LABEL_120:
  free(v4);
  return v10;
}

// ---- 0x140001C80 sub_140001C80 (size=99) ----
__int64 __fastcall sub_140001C80(const char *a1, __int64 *a2)
{
  __int64 v4; // rax
  char *EndPtr; // [rsp+30h] [rbp+8h] BYREF

  EndPtr = nullptr;
  if ( a1 == nullptr )
    return 0;
  if ( *a1 == 0 )
    return 0;
  v4 = strtoll(a1, &EndPtr, 10);
  if ( EndPtr == a1 || *EndPtr != 0 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140001D50 sub_140001D50 (size=173) ----
char *__fastcall sub_140001D50(_QWORD *a1)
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

