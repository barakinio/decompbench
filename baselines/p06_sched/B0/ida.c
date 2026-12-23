// ---- 0x140001000 sub_140001000 (size=518) ----
__int64 __fastcall sub_140001000(const char *a1, unsigned int a2, int a3, unsigned int a4, int a5)
{
  char v6; // [rsp+20h] [rbp-38h]
  char *v8; // [rsp+30h] [rbp-28h]
  size_t i; // [rsp+38h] [rbp-20h]
  size_t v10; // [rsp+40h] [rbp-18h]

  v10 = strlen(a1);
  if ( v10 == 0 || v10 >= 0x10 )
    return 0;
  for ( i = 0; i < v10; ++i )
  {
    v6 = a1[i];
    if ( (v6 < 97 || v6 > 122) && (v6 < 65 || v6 > 90) && (v6 < 48 || v6 > 57) && v6 != 95 )
      return 0;
  }
  if ( a2 >= 8 )
    return 0;
  if ( a3 < 1 || a3 > 1000 )
    return 0;
  if ( a4 > 0x3E8 )
    return 0;
  if ( a5 < 1 || a5 > 1000 )
    return 0;
  if ( dword_140007720 >= 32 )
    return 0xFFFFFFFFLL;
  v8 = (char *)&unk_140007120 + 48 * dword_140007720;
  memset(v8, 0, 0x30u);
  memcpy(v8, a1, v10 + 1);
  *((_DWORD *)v8 + 4) = a2;
  *((_DWORD *)v8 + 5) = a3;
  *((_DWORD *)v8 + 6) = a4;
  *((_DWORD *)v8 + 7) = a5;
  *((_QWORD *)v8 + 5) = 0;
  ++dword_140007720;
  return 1;
}

// ---- 0x140001210 sub_140001210 (size=887) ----
__int64 sub_140001210()
{
  int j; // [rsp+20h] [rbp-68h]
  int k; // [rsp+20h] [rbp-68h]
  int m; // [rsp+20h] [rbp-68h]
  int i; // [rsp+24h] [rbp-64h]
  int v5; // [rsp+24h] [rbp-64h]
  int v6; // [rsp+28h] [rbp-60h]
  unsigned int v7; // [rsp+2Ch] [rbp-5Ch]
  char *v8; // [rsp+30h] [rbp-58h]
  __int64 v9; // [rsp+38h] [rbp-50h]
  _DWORD v10[6]; // [rsp+40h] [rbp-48h]
  _BYTE v11[48]; // [rsp+58h] [rbp-30h] BYREF

  qword_1400097A0 = sub_1400021F0();
  if ( qword_1400097A0 == 0 )
    return 0;
  for ( i = 0; i < 8; ++i )
  {
    dword_140007F24[i] = 0;
    dword_140007F44[i] = 0;
    dword_140007F64[i] = 0;
  }
  dword_140009788 = 0;
  qword_140009790 = 0;
  qword_140009798 = 0;
  for ( j = 0; j < dword_140007720; ++j )
  {
    *((_QWORD *)&unk_140007120 + 6 * j + 5) = sub_140002240(sub_140001A80, j);
    if ( *((_QWORD *)&unk_140007120 + 6 * j + 5) == 0 )
      return 0;
    sub_140001590(*((unsigned int *)&unk_140007120 + 12 * j + 4), (unsigned int)j);
  }
  v6 = dword_140007720;
  while ( v6 > 0 )
  {
    while ( dword_140009788 > 0 && unk_140007F88 <= (unsigned __int64)qword_140009790 )
    {
      qmemcpy(v10, (const void *)sub_140001890(v11), sizeof(v10));
      sub_140001590(*((unsigned int *)&unk_140007120 + 12 * v10[4] + 4), v10[4]);
    }
    v5 = -1;
    for ( k = 7; k >= 0; --k )
    {
      if ( dword_140007F64[k] > 0 )
      {
        v5 = k;
        break;
      }
    }
    if ( v5 >= 0 )
    {
      v7 = sub_140001620((unsigned int)v5);
      v8 = (char *)&unk_140007120 + 48 * (int)v7;
      *((_DWORD *)v8 + 9) = 0;
      sub_1400022E0(*((_QWORD *)v8 + 5));
      if ( *((_DWORD *)v8 + 8) != 0 )
      {
        sub_140001BD0("done %s %llu\n", v8, qword_140009790);
        --v6;
      }
      else if ( *((_DWORD *)v8 + 9) != 0 )
      {
        v9 = qword_140009798++;
        sub_140001730(*((int *)v8 + 7) + qword_140009790, v9, v7);
      }
      else
      {
        sub_140001590(*((unsigned int *)v8 + 4), v7);
      }
      ++qword_140009790;
    }
    else
    {
      if ( dword_140009788 == 0 )
        break;
      qword_140009790 = unk_140007F88;
    }
  }
  sub_140001BD0("ticks %llu\n", qword_140009790);
  for ( m = 0; m < dword_140007720; ++m )
  {
    sub_140002310(*((_QWORD *)&unk_140007120 + 6 * m + 5));
    *((_QWORD *)&unk_140007120 + 6 * m + 5) = 0;
  }
  return 1;
}

// ---- 0x140001590 sub_140001590 (size=134) ----
__int64 __fastcall sub_140001590(int a1, int a2)
{
  __int64 result; // rax
  int v3; // [rsp+0h] [rbp-18h]

  v3 = dword_140007F44[a1];
  dword_140007724[64 * (__int64)a1 + v3] = a2;
  dword_140007F44[a1] = (v3 + 1) % 64;
  result = (unsigned int)(dword_140007F64[a1] + 1);
  dword_140007F64[a1] = result;
  return result;
}

// ---- 0x140001620 sub_140001620 (size=134) ----
__int64 __fastcall sub_140001620(int a1)
{
  int v2; // [rsp+0h] [rbp-18h]
  unsigned int v3; // [rsp+4h] [rbp-14h]

  v2 = dword_140007F24[a1];
  v3 = dword_140007724[64 * (__int64)a1 + v2];
  dword_140007F24[a1] = (v2 + 1) % 64;
  --dword_140007F64[a1];
  return v3;
}

// ---- 0x1400016B0 sub_1400016B0 (size=118) ----
_BOOL8 __fastcall sub_1400016B0(_QWORD *a1, _QWORD *a2)
{
  if ( *a1 == *a2 )
    return a1[1] < a2[1];
  else
    return *a1 < *a2;
}

// ---- 0x140001730 sub_140001730 (size=340) ----
__int64 __fastcall sub_140001730(__int64 a1, __int64 a2, int a3)
{
  __int64 result; // rax
  int v4; // [rsp+20h] [rbp-58h]
  unsigned int v5; // [rsp+24h] [rbp-54h]
  _QWORD v6[3]; // [rsp+28h] [rbp-50h]
  _BYTE v7[24]; // [rsp+40h] [rbp-38h]

  v4 = dword_140009788++;
  v6[0] = a1;
  v6[1] = a2;
  LODWORD(v6[2]) = a3;
  result = 24LL * v4;
  qmemcpy((char *)qword_140007F88 + result, v6, 24);
  while ( v4 > 0 )
  {
    v5 = (v4 - 1) / 2;
    result = sub_1400016B0(&qword_140007F88[3 * v4], &qword_140007F88[3 * (int)v5]);
    if ( (_DWORD)result == 0 )
      break;
    qmemcpy(v7, &qword_140007F88[3 * v4], sizeof(v7));
    qmemcpy(&qword_140007F88[3 * v4], &qword_140007F88[3 * (int)v5], 24);
    qmemcpy(&qword_140007F88[3 * (int)v5], v7, 24);
    result = v5;
    v4 = (v4 - 1) / 2;
  }
  return result;
}

// ---- 0x140001890 sub_140001890 (size=486) ----
void *__fastcall sub_140001890(void *a1)
{
  int v2; // [rsp+20h] [rbp-68h]
  int i; // [rsp+24h] [rbp-64h]
  int v4; // [rsp+28h] [rbp-60h]
  int v5; // [rsp+2Ch] [rbp-5Ch]
  int v6; // [rsp+30h] [rbp-58h]
  _BYTE v7[24]; // [rsp+38h] [rbp-50h]
  _BYTE v8[24]; // [rsp+50h] [rbp-38h]

  qmemcpy(v8, qword_140007F88, sizeof(v8));
  v5 = --dword_140009788;
  qmemcpy(qword_140007F88, &qword_140007F88[3 * dword_140009788], 24);
  for ( i = 0; ; i = v2 )
  {
    v4 = 2 * i + 1;
    v6 = 2 * i + 2;
    v2 = i;
    if ( v4 < v5 && sub_1400016B0(&qword_140007F88[3 * v4], &qword_140007F88[3 * i]) )
      v2 = 2 * i + 1;
    if ( v6 < v5 && sub_1400016B0(&qword_140007F88[3 * v6], &qword_140007F88[3 * v2]) )
      v2 = 2 * i + 2;
    if ( v2 == i )
      break;
    qmemcpy(v7, &qword_140007F88[3 * i], sizeof(v7));
    qmemcpy(&qword_140007F88[3 * i], &qword_140007F88[3 * v2], 24);
    qmemcpy(&qword_140007F88[3 * v2], v7, 24);
  }
  qmemcpy(a1, v8, 24);
  return a1;
}

// ---- 0x140001A80 sub_140001A80 (size=239) ----
void __fastcall __noreturn sub_140001A80(int a1)
{
  int i; // [rsp+20h] [rbp-28h]
  BOOL v2; // [rsp+2Ch] [rbp-1Ch]
  char *v3; // [rsp+30h] [rbp-18h]

  v3 = (char *)&unk_140007120 + 48 * a1;
  for ( i = 0; i < *((_DWORD *)v3 + 5); ++i )
  {
    v2 = i + 1 == *((_DWORD *)v3 + 5);
    sub_140001BD0("run %s %d\n", v3, i);
    if ( v2 )
    {
      *((_DWORD *)v3 + 8) = 1;
    }
    else if ( *((int *)v3 + 6) > 0 && (i + 1) % *((_DWORD *)v3 + 6) == 0 )
    {
      *((_DWORD *)v3 + 9) = 1;
    }
    sub_1400022E0(qword_1400097A0);
  }
  while ( 1 )
    ;
}

// ---- 0x140001C30 sub_140001C30 (size=274) ----
char *__fastcall sub_140001C30(_QWORD *a1)
{
  FILE *v2; // rax
  size_t Size; // [rsp+20h] [rbp-38h]
  __int64 v4; // [rsp+28h] [rbp-30h]
  char *Block; // [rsp+30h] [rbp-28h]
  char *v6; // [rsp+38h] [rbp-20h]
  size_t v7; // [rsp+40h] [rbp-18h]

  Size = 4096;
  v4 = 0;
  Block = (char *)malloc(0x1000u);
  if ( Block == nullptr )
    return nullptr;
  do
  {
    if ( v4 == Size )
    {
      Size *= 2LL;
      v6 = (char *)realloc(Block, Size);
      if ( v6 == nullptr )
      {
        free(Block);
        return nullptr;
      }
      Block = v6;
    }
    v2 = __acrt_iob_func(0);
    v7 = fread(&Block[v4], 1u, Size - v4, v2);
    v4 += v7;
  }
  while ( v7 != 0 );
  *a1 = v4;
  return Block;
}

// ---- 0x140001D50 sub_140001D50 (size=142) ----
__int64 __fastcall sub_140001D50(const char *a1, int *a2)
{
  int v3; // [rsp+20h] [rbp-18h]
  char *EndPtr; // [rsp+28h] [rbp-10h] BYREF

  EndPtr = nullptr;
  if ( a1 == nullptr || *a1 == 0 )
    return 0;
  v3 = strtol(a1, &EndPtr, 10);
  if ( EndPtr == a1 || *EndPtr != 0 || v3 == 0x80000000 )
    return 0;
  *a2 = v3;
  return 1;
}

// ---- 0x140001DF0 sub_140001DF0 (size=1009) ----
__int64 sub_140001DF0()
{
  char *i; // [rsp+30h] [rbp-A8h]
  char *v2; // [rsp+30h] [rbp-A8h]
  int v3; // [rsp+38h] [rbp-A0h]
  unsigned int v4; // [rsp+3Ch] [rbp-9Ch]
  unsigned __int64 v5; // [rsp+40h] [rbp-98h]
  int v6; // [rsp+48h] [rbp-90h]
  char *Str; // [rsp+50h] [rbp-88h]
  unsigned __int64 v8; // [rsp+58h] [rbp-80h]
  char *Block; // [rsp+60h] [rbp-78h]
  unsigned __int64 v10; // [rsp+68h] [rbp-70h] BYREF
  int v11; // [rsp+70h] [rbp-68h] BYREF
  unsigned int v12; // [rsp+74h] [rbp-64h] BYREF
  int v13; // [rsp+78h] [rbp-60h] BYREF
  unsigned int v14; // [rsp+7Ch] [rbp-5Ch] BYREF
  size_t v15; // [rsp+80h] [rbp-58h]
  char *Str1[9]; // [rsp+90h] [rbp-48h]

  v10 = 0;
  v5 = 0;
  Block = sub_140001C30(&v10);
  v3 = 0;
  v4 = 0;
  if ( Block != nullptr )
  {
    while ( v5 < v10 )
    {
      v8 = 0;
      ++v3;
      Str = &Block[v5];
      while ( v5 < v10 && Block[v5] != 10 )
        ++v5;
      if ( v5 < v10 )
        Block[v5++] = 0;
      v15 = strlen(Str);
      if ( v15 != 0 && Str[v15 - 1] == 13 )
        Str[v15 - 1] = 0;
      for ( i = Str; *i == 32 || *i == 9; ++i )
        ;
      if ( *i != 0 && *i != 35 )
      {
        v2 = Str;
        while ( *v2 != 0 && v8 < 8 )
        {
          while ( *v2 == 32 || *v2 == 9 )
            ++v2;
          if ( *v2 == 0 )
            break;
          Str1[v8++] = v2;
          while ( *v2 != 0 && *v2 != 32 && *v2 != 9 )
            ++v2;
          if ( *v2 != 0 )
            *v2++ = 0;
        }
        if ( v8 != 6 || strcmp(Str1[0], Str2) != 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
        if ( (unsigned int)sub_140001D50(Str1[2], (int *)&v14) == 0
          || (unsigned int)sub_140001D50(Str1[3], &v13) == 0
          || (unsigned int)sub_140001D50(Str1[4], (int *)&v12) == 0
          || (unsigned int)sub_140001D50(Str1[5], &v11) == 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
        v6 = sub_140001000(Str1[1], v14, v13, v12, v11);
        if ( v6 == 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
        if ( v6 < 0 )
        {
          sub_140001BD0("ERR task %d\n", v3);
          v4 = 2;
          goto LABEL_50;
        }
      }
    }
    if ( (unsigned int)sub_140001210() == 0 )
    {
      puts(aErrMem_0);
      v4 = 3;
    }
LABEL_50:
    free(Block);
    return v4;
  }
  else
  {
    puts(Buffer);
    return 3;
  }
}

// ---- 0x1400021F0 sub_1400021F0 (size=65) ----
LPVOID *sub_1400021F0()
{
  if ( lpFiber == nullptr )
  {
    lpFiber = ConvertThreadToFiber(nullptr);
    if ( lpFiber == nullptr )
      return nullptr;
    dword_1400097C0 = 1;
  }
  return &lpFiber;
}

// ---- 0x140002240 sub_140002240 (size=149) ----
_QWORD *__fastcall sub_140002240(__int64 a1, __int64 a2)
{
  _QWORD *lpParameter; // [rsp+20h] [rbp-18h]

  lpParameter = malloc(0x20u);
  if ( lpParameter == nullptr )
    return nullptr;
  lpParameter[1] = a1;
  lpParameter[2] = a2;
  *((_DWORD *)lpParameter + 6) = 0;
  *lpParameter = CreateFiber(0x10000u, StartAddress, lpParameter);
  if ( *lpParameter != 0 )
    return lpParameter;
  free(lpParameter);
  return nullptr;
}

// ---- 0x1400022E0 sub_1400022E0 (size=29) ----
void __fastcall sub_1400022E0(LPVOID *a1)
{
  SwitchToFiber(*a1);
}

// ---- 0x140002310 sub_140002310 (size=71) ----
void __fastcall sub_140002310(__int64 a1)
{
  if ( a1 != 0 && *(_DWORD *)(a1 + 24) == 0 )
  {
    if ( *(_QWORD *)a1 != 0 )
      DeleteFiber(*(LPVOID *)a1);
    free((void *)a1);
  }
}

// ---- 0x140002360 StartAddress (size=58) ----
void __fastcall __noreturn StartAddress(void (__fastcall **lpFiberParameter)(_QWORD))
{
  lpFiberParameter[1](lpFiberParameter[2]);
  while ( 1 )
    SwitchToFiber(lpFiber);
}

