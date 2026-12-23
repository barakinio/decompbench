// ---- 0x140001000 sub_140001000 (size=71) ----
__int64 __fastcall sub_140001000(__int64 a1)
{
  int i; // [rsp+0h] [rbp-18h]

  for ( i = 0; i < 64; ++i )
    *(_QWORD *)(a1 + 8LL * i) = 0;
  *(_DWORD *)(a1 + 512) = 0;
  return a1;
}

// ---- 0x140001050 sub_140001050 (size=158) ----
__int64 __fastcall sub_140001050(__int64 a1)
{
  _QWORD *Block; // [rsp+20h] [rbp-18h]
  __int64 v3; // [rsp+28h] [rbp-10h]

  Block = malloc(8u);
  if ( Block == nullptr )
    return 0;
  *Block = a1;
  qword_140007260 = (__int64)aScale;
  qword_140007268 = (__int64)sub_140001480;
  qword_140007270 = (__int64)sub_1400014C0;
  qword_140007278 = (__int64)sub_1400014D0;
  v3 = sub_140001730(&qword_140007260, Block);
  if ( v3 == 0 )
    free(Block);
  return v3;
}

// ---- 0x140001100 sub_140001100 (size=158) ----
__int64 __fastcall sub_140001100(__int64 a1)
{
  _QWORD *Block; // [rsp+20h] [rbp-18h]
  __int64 v3; // [rsp+28h] [rbp-10h]

  Block = malloc(8u);
  if ( Block == nullptr )
    return 0;
  *Block = a1;
  qword_140007280 = (__int64)aOffset;
  qword_140007288 = (__int64)sub_140001520;
  qword_140007290 = (__int64)sub_1400014C0;
  qword_140007298 = (__int64)sub_1400014D0;
  v3 = sub_140001730(&qword_140007280, Block);
  if ( v3 == 0 )
    free(Block);
  return v3;
}

// ---- 0x1400011B0 sub_1400011B0 (size=152) ----
__int64 sub_1400011B0()
{
  _QWORD *Block; // [rsp+20h] [rbp-18h]
  __int64 v2; // [rsp+28h] [rbp-10h]

  Block = malloc(8u);
  if ( Block == nullptr )
    return 0;
  *Block = 0;
  qword_1400072A0 = (__int64)aAccum;
  qword_1400072A8 = (__int64)sub_140001560;
  qword_1400072B0 = (__int64)sub_1400015A0;
  qword_1400072B8 = (__int64)sub_1400014D0;
  v2 = sub_140001730(&qword_1400072A0, Block);
  if ( v2 == 0 )
    free(Block);
  return v2;
}

// ---- 0x140001250 sub_140001250 (size=225) ----
__int64 __fastcall sub_140001250(__int64 a1, __int64 a2)
{
  _QWORD *Block; // [rsp+20h] [rbp-18h]
  __int64 v4; // [rsp+28h] [rbp-10h]

  Block = malloc(0x10u);
  if ( Block == nullptr )
    return 0;
  *Block = a1;
  Block[1] = a2;
  qword_1400072C0 = (__int64)aMix;
  qword_1400072C8 = (__int64)sub_1400015D0;
  qword_1400072D0 = (__int64)sub_140001650;
  qword_1400072D8 = (__int64)sub_1400016B0;
  sub_140001340(a1);
  sub_140001340(a2);
  v4 = sub_140001730(&qword_1400072C0, Block);
  if ( v4 == 0 )
  {
    sub_140001380(a1, 0);
    sub_140001380(a2, 0);
    free(Block);
  }
  return v4;
}

// ---- 0x140001340 sub_140001340 (size=47) ----
__int64 __fastcall sub_140001340(__int64 a1)
{
  __int64 result; // rax

  ++*(_DWORD *)(a1 + 8);
  result = a1;
  if ( *(_DWORD *)(a1 + 8) == 0 )
  {
    *(_DWORD *)(a1 + 8) = 1;
    return a1;
  }
  return result;
}

// ---- 0x140001380 sub_140001380 (size=139) ----
__int64 __fastcall sub_140001380(_DWORD *a1, __int64 a2)
{
  __int64 result; // rax

  if ( a1 != nullptr )
  {
    result = (__int64)a1;
    if ( a1[2] != 0 )
    {
      --a1[2];
      result = (__int64)a1;
      if ( a1[2] == 0 )
      {
        if ( a2 != 0 && *(_DWORD *)(a2 + 512) != 0 )
          --*(_DWORD *)(a2 + 512);
        return (*(__int64 (__fastcall **)(_DWORD *, __int64))(*(_QWORD *)a1 + 24LL))(a1, a2);
      }
    }
  }
  return result;
}

// ---- 0x140001420 sub_140001420 (size=40) ----
__int64 __fastcall sub_140001420(__int64 a1, __int64 a2)
{
  return (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)a1 + 8LL))(a1, a2);
}

// ---- 0x140001450 sub_140001450 (size=31) ----
__int64 __fastcall sub_140001450(__int64 a1)
{
  return (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)a1 + 16LL))(a1);
}

// ---- 0x140001480 sub_140001480 (size=48) ----
__int64 __fastcall sub_140001480(__int64 a1, __int64 a2)
{
  return **(_QWORD **)(a1 + 16) * a2;
}

// ---- 0x1400014C0 sub_1400014C0 (size=6) ----
void sub_1400014C0()
{
  ;
}

// ---- 0x1400014D0 sub_1400014D0 (size=59) ----
void __fastcall sub_1400014D0(void **a1)
{
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001520 sub_140001520 (size=50) ----
__int64 __fastcall sub_140001520(__int64 a1, __int64 a2)
{
  return **(_QWORD **)(a1 + 16) + a2;
}

// ---- 0x140001560 sub_140001560 (size=58) ----
__int64 __fastcall sub_140001560(__int64 a1, __int64 a2)
{
  __int64 v3; // [rsp+0h] [rbp-18h]

  v3 = *(_QWORD *)(a1 + 16);
  *(_QWORD *)v3 += a2;
  return *(_QWORD *)v3;
}

// ---- 0x1400015A0 sub_1400015A0 (size=38) ----
_QWORD *__fastcall sub_1400015A0(__int64 a1)
{
  _QWORD *result; // rax

  result = *(_QWORD **)(a1 + 16);
  *result = 0;
  return result;
}

// ---- 0x1400015D0 sub_1400015D0 (size=115) ----
__int64 __fastcall sub_1400015D0(__int64 a1, __int64 a2)
{
  _QWORD *v3; // [rsp+20h] [rbp-28h]
  __int64 v4; // [rsp+30h] [rbp-18h]

  v3 = *(_QWORD **)(a1 + 16);
  v4 = (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)*v3 + 8LL))(*v3, a2);
  return (*(__int64 (__fastcall **)(_QWORD, __int64))(*(_QWORD *)v3[1] + 8LL))(v3[1], a2) + v4;
}

// ---- 0x140001650 sub_140001650 (size=75) ----
__int64 __fastcall sub_140001650(__int64 a1)
{
  _QWORD *v2; // [rsp+20h] [rbp-18h]

  v2 = *(_QWORD **)(a1 + 16);
  (*(void (__fastcall **)(_QWORD))(*(_QWORD *)*v2 + 16LL))(*v2);
  return (*(__int64 (__fastcall **)(_QWORD))(*(_QWORD *)v2[1] + 16LL))(v2[1]);
}

// ---- 0x1400016B0 sub_1400016B0 (size=110) ----
void __fastcall sub_1400016B0(void **a1, __int64 a2)
{
  _DWORD **v2; // [rsp+20h] [rbp-18h]

  v2 = (_DWORD **)a1[2];
  sub_140001380(*v2, a2);
  sub_140001380(v2[1], a2);
  free(a1[2]);
  a1[2] = nullptr;
  free(a1);
}

// ---- 0x140001730 sub_140001730 (size=91) ----
_DWORD *__fastcall sub_140001730(__int64 a1, __int64 a2)
{
  _DWORD *v3; // [rsp+20h] [rbp-18h]

  v3 = malloc(0x18u);
  if ( v3 == nullptr )
    return nullptr;
  *(_QWORD *)v3 = a1;
  v3[2] = 1;
  *((_QWORD *)v3 + 2) = a2;
  return v3;
}

// ---- 0x140001790 sub_140001790 (size=148) ----
__int64 __fastcall sub_140001790(const char *a1, __int64 *a2)
{
  char *EndPtr; // [rsp+20h] [rbp-18h] BYREF
  __int64 v4; // [rsp+28h] [rbp-10h]

  EndPtr = nullptr;
  if ( a1 == nullptr || *a1 == 0 )
    return 0;
  *_errno() = 0;
  v4 = strtoll(a1, &EndPtr, 10);
  if ( *_errno() == 34 || EndPtr == a1 || *EndPtr != 0 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140001830 sub_140001830 (size=274) ----
char *__fastcall sub_140001830(_QWORD *a1)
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

// ---- 0x140001950 sub_140001950 (size=65) ----
__int64 __fastcall sub_140001950(__int64 a1)
{
  int i; // [rsp+0h] [rbp-18h]

  for ( i = 0; i < 64; ++i )
  {
    if ( *(_QWORD *)(a1 + 8LL * i) == 0 )
      return (unsigned int)i;
  }
  return 0xFFFFFFFFLL;
}

// ---- 0x1400019A0 sub_1400019A0 (size=2886) ----
__int64 sub_1400019A0()
{
  __int64 v1; // rax
  unsigned int v2; // [rsp+20h] [rbp-328h]
  char *v3; // [rsp+28h] [rbp-320h]
  unsigned __int64 v4; // [rsp+30h] [rbp-318h]
  unsigned __int64 v5; // [rsp+38h] [rbp-310h]
  char *Str; // [rsp+40h] [rbp-308h]
  int j; // [rsp+48h] [rbp-300h]
  int v8; // [rsp+4Ch] [rbp-2FCh]
  int v9; // [rsp+50h] [rbp-2F8h]
  const char ***v10; // [rsp+58h] [rbp-2F0h]
  unsigned __int64 v11; // [rsp+60h] [rbp-2E8h] BYREF
  unsigned __int64 v12; // [rsp+68h] [rbp-2E0h] BYREF
  int v13; // [rsp+70h] [rbp-2D8h]
  BOOL v14; // [rsp+74h] [rbp-2D4h]
  __int64 i; // [rsp+78h] [rbp-2D0h]
  unsigned __int64 v16; // [rsp+80h] [rbp-2C8h] BYREF
  unsigned __int64 v17; // [rsp+88h] [rbp-2C0h] BYREF
  void *Block; // [rsp+90h] [rbp-2B8h]
  unsigned __int64 v19; // [rsp+98h] [rbp-2B0h] BYREF
  unsigned __int64 v20; // [rsp+A0h] [rbp-2A8h] BYREF
  unsigned __int64 v21; // [rsp+A8h] [rbp-2A0h] BYREF
  BOOL v22; // [rsp+B0h] [rbp-298h]
  size_t v23; // [rsp+B8h] [rbp-290h]
  size_t v24; // [rsp+C0h] [rbp-288h]
  __int64 v25; // [rsp+C8h] [rbp-280h] BYREF
  __int64 v26; // [rsp+D0h] [rbp-278h]
  _DWORD *v27; // [rsp+D8h] [rbp-270h]
  char *Str1; // [rsp+E0h] [rbp-268h]
  const char *v29; // [rsp+E8h] [rbp-260h]
  const char *v30; // [rsp+F0h] [rbp-258h]
  const char *v31; // [rsp+F8h] [rbp-250h]
  __int64 v32[2]; // [rsp+120h] [rbp-228h] BYREF
  _QWORD v33[64]; // [rsp+130h] [rbp-218h] BYREF
  int v34; // [rsp+330h] [rbp-18h]

  v19 = 0;
  v5 = 0;
  Block = sub_140001830(&v19);
  v13 = 0;
  v2 = 0;
  if ( Block != nullptr )
  {
    sub_140001000((__int64)v33);
    while ( v5 < v19 )
    {
      v4 = 0;
      v32[1] = 0;
      ++v13;
      Str = (char *)Block + v5;
      while ( v5 < v19 && *((_BYTE *)Block + v5) != 10 )
        ++v5;
      if ( v5 < v19 )
        *((_BYTE *)Block + v5++) = 0;
      if ( strlen(Str) != 0 )
        v24 = strlen(Str) - 1;
      else
        v24 = 0;
      v23 = strlen(Str);
      if ( v23 != 0 && Str[v23 - 1] == 13 )
        Str[v23 - 1] = 0;
      for ( i = 0; Str[i] != 0; ++i )
      {
        if ( Str[i] == 13 )
          Str[i] = 0;
      }
      v3 = Str;
      while ( *v3 != 0 && v4 < 8 )
      {
        while ( *v3 == 32 || *v3 == 9 )
          ++v3;
        if ( *v3 == 0 )
          break;
        (&Str1)[v4++] = v3;
        while ( *v3 != 0 && *v3 != 32 && *v3 != 9 )
          ++v3;
        if ( *v3 != 0 )
          *v3++ = 0;
      }
      if ( v4 != 0 )
      {
        if ( strcmp(Str1, Str2) == 0 )
        {
          if ( v4 < 2 )
          {
            puts(aErrCmd);
            v2 = 2;
            break;
          }
          if ( strcmp(v29, aScale_0) == 0 || strcmp(v29, aOffset_0) == 0 )
          {
            if ( v4 != 3 || (unsigned int)sub_140001790(v30, &v25) == 0 )
            {
              puts(aErrCmd_0);
              v2 = 2;
              break;
            }
            if ( *v29 == 115 )
              v26 = sub_140001050(v25);
            else
              v26 = sub_140001100(v25);
            v10 = (const char ***)v26;
          }
          else if ( strcmp(v29, aAccum_0) == 0 )
          {
            if ( v4 != 2 )
            {
              puts(aErrCmd_1);
              v2 = 2;
              break;
            }
            v10 = (const char ***)sub_1400011B0();
          }
          else
          {
            if ( strcmp(v29, aMix_0) != 0 )
            {
              puts(aErrCmd_3);
              v2 = 2;
              break;
            }
            if ( v4 != 4
              || (unsigned int)sub_140001790(v30, (__int64 *)&v21) == 0
              || (unsigned int)sub_140001790(v31, (__int64 *)&v20) == 0 )
            {
              puts(aErrCmd_2);
              v2 = 2;
              break;
            }
            if ( v21 >= 0x40 || v20 >= 0x40 )
            {
              puts(aErrHandle);
              v2 = 2;
              break;
            }
            if ( v33[v21] == 0 || v33[v20] == 0 )
            {
              puts(aErrHandle_0);
              v2 = 2;
              break;
            }
            v10 = (const char ***)sub_140001250(v33[v21], v33[v20]);
          }
          if ( v10 == nullptr )
          {
            puts(aErrMem_0);
            v2 = 5;
            break;
          }
          v8 = sub_140001950((__int64)v33);
          if ( v8 < 0 )
          {
            sub_140001380(v10, (__int64)v33);
            puts(aErrMem_1);
            v2 = 5;
            break;
          }
          v33[v8] = v10;
          ++v34;
          sub_140002550("new %d %s\n", v8, **v10);
        }
        else if ( strcmp(Str1, aStep) == 0 )
        {
          if ( v4 != 3
            || (unsigned int)sub_140001790(v29, (__int64 *)&v16) == 0
            || (unsigned int)sub_140001790(v30, v32) == 0 )
          {
            puts(aErrCmd_4);
            v2 = 2;
            break;
          }
          if ( v16 >= 0x40 || v33[v16] == 0 )
          {
            puts(aErrHandle_1);
            v2 = 2;
            break;
          }
          v1 = sub_140001420(v33[v16], v32[0]);
          sub_140002550("%lld step %lld\n", v16, v1);
        }
        else if ( strcmp(Str1, aReset) == 0 )
        {
          if ( v4 != 2 || (unsigned int)sub_140001790(v29, (__int64 *)&v17) == 0 )
          {
            puts(aErrCmd_5);
            v2 = 2;
            break;
          }
          if ( v17 >= 0x40 || v33[v17] == 0 )
          {
            puts(aErrHandle_2);
            v2 = 2;
            break;
          }
          sub_140001450(v33[v17]);
          sub_140002550("%lld reset\n", v17);
        }
        else if ( strcmp(Str1, aInfo) == 0 )
        {
          if ( v4 != 2 || (unsigned int)sub_140001790(v29, (__int64 *)&v11) == 0 )
          {
            puts(aErrCmd_6);
            v2 = 2;
            break;
          }
          if ( v11 >= 0x40 || v33[v11] == 0 )
          {
            puts(aErrHandle_3);
            v2 = 2;
            break;
          }
          sub_140002550("%lld %s refs=%u\n", v11, **(const char ***)v33[v11], *(_DWORD *)(v33[v11] + 8LL));
        }
        else if ( strcmp(Str1, aRelease) == 0 )
        {
          if ( v4 != 2 || (unsigned int)sub_140001790(v29, (__int64 *)&v12) == 0 )
          {
            puts(aErrCmd_7);
            v2 = 2;
            break;
          }
          if ( v12 >= 0x40 || v33[v12] == 0 )
          {
            puts(aErrHandle_4);
            v2 = 2;
            break;
          }
          v27 = (_DWORD *)v33[v12];
          v33[v12] = 0;
          v14 = v27[2] == 1;
          v22 = v14;
          sub_140001380(v27, (__int64)v33);
          sub_140002550("release %lld freed=%d live=%u\n", v12, v22, v34);
        }
        else
        {
          if ( strcmp(Str1, aStats) != 0 )
          {
            puts(aErrCmd_9);
            v2 = 2;
            break;
          }
          v9 = 0;
          if ( v4 != 1 )
          {
            puts(aErrCmd_8);
            v2 = 2;
            break;
          }
          for ( j = 0; j < 64; ++j )
          {
            if ( v33[j] != 0 )
              ++v9;
          }
          sub_140002550("stats live=%u slots=%d\n", v34, v9);
        }
      }
    }
    free(Block);
    return v2;
  }
  else
  {
    puts(Buffer);
    return 3;
  }
}

