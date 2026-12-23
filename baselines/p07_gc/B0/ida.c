// ---- 0x140001000 sub_140001000 (size=92) ----
void *sub_140001000()
{
  void *result; // rax

  memset(&unk_140006220, 0, 0xE000u);
  result = memset(&unk_140014220, 0, 0x800u);
  dword_140014A20 = 0;
  qword_140014A28 = 0;
  qword_140014A30 = 0;
  qword_140014A38 = 0;
  return result;
}

// ---- 0x140001070 sub_140001070 (size=405) ----
__int64 __fastcall sub_140001070(unsigned int a1, int a2, _QWORD *a3)
{
  int i; // [rsp+20h] [rbp-28h]
  char v5; // [rsp+24h] [rbp-24h]
  char v6; // [rsp+28h] [rbp-20h]
  char *v7; // [rsp+30h] [rbp-18h]

  if ( a1 >= 0x100 || (unsigned int)a2 > 0xC )
    return 0;
  for ( i = 0; i < 512 && byte_140006220[112 * i + 12] != 0; ++i )
    ;
  if ( i == 512 )
    return 0xFFFFFFFFLL;
  v7 = &byte_140006220[112 * i];
  memset(v7, 0, 0x70u);
  v7[12] = 1;
  v7[14] = a2;
  if ( a2 > 2 )
  {
    if ( a2 > 6 )
      v5 = 2;
    else
      v5 = 1;
    v6 = v5;
  }
  else
  {
    v6 = 0;
  }
  v7[15] = v6;
  *(_QWORD *)v7 = ++qword_140014A38;
  ++dword_140014A20;
  qword_140014A28 += qword_140004240[(unsigned __int8)v7[15]];
  qword_140014220[a1] = v7;
  if ( a3 != nullptr )
    *a3 = *(_QWORD *)v7;
  return 1;
}

// ---- 0x140001210 sub_140001210 (size=77) ----
__int64 __fastcall sub_140001210(unsigned int a1, int a2)
{
  if ( a1 >= 0x100 || qword_140014220[a1] == 0 )
    return 0;
  *(_DWORD *)(qword_140014220[a1] + 8LL) = a2;
  return 1;
}

// ---- 0x140001270 sub_140001270 (size=81) ----
__int64 __fastcall sub_140001270(unsigned int a1, _DWORD *a2)
{
  if ( a1 >= 0x100 || qword_140014220[a1] == 0 )
    return 0;
  *a2 = *(_DWORD *)(qword_140014220[a1] + 8LL);
  return 1;
}

// ---- 0x1400012D0 sub_1400012D0 (size=260) ----
__int64 __fastcall sub_1400012D0(unsigned int a1, int a2, unsigned int a3)
{
  __int64 v4; // [rsp+0h] [rbp-18h]

  if ( a1 >= 0x100 || qword_140014220[a1] == 0 )
    return 0;
  v4 = qword_140014220[a1];
  if ( a2 < 0 || a2 >= *(unsigned __int8 *)(v4 + 14) )
    return 0xFFFFFFFFLL;
  if ( a3 == -1 )
  {
    *(_QWORD *)(v4 + 8LL * a2 + 16) = 0;
    ++qword_140014A30;
    return 1;
  }
  else if ( a3 < 0x100 && qword_140014220[a3] != 0 )
  {
    *(_QWORD *)(v4 + 8LL * a2 + 16) = qword_140014220[a3];
    ++qword_140014A30;
    return 1;
  }
  else
  {
    return 4294967294LL;
  }
}

// ---- 0x1400013E0 sub_1400013E0 (size=70) ----
__int64 __fastcall sub_1400013E0(unsigned int a1)
{
  if ( a1 >= 0x100 || qword_140014220[a1] == 0 )
    return 0;
  qword_140014220[a1] = 0;
  return 1;
}

// ---- 0x140001430 sub_140001430 (size=528) ----
_DWORD *__fastcall sub_140001430(_DWORD *a1, _DWORD *a2)
{
  int v3; // [rsp+0h] [rbp-1048h]
  int i; // [rsp+4h] [rbp-1044h]
  int k; // [rsp+4h] [rbp-1044h]
  int v6; // [rsp+8h] [rbp-1040h]
  int j; // [rsp+Ch] [rbp-103Ch]
  int v8; // [rsp+10h] [rbp-1038h]
  _BYTE *v9; // [rsp+18h] [rbp-1030h]
  __int64 v10; // [rsp+20h] [rbp-1028h]
  __int64 v11; // [rsp+28h] [rbp-1020h]
  __int64 v12; // [rsp+30h] [rbp-1018h]
  _QWORD v13[513]; // [rsp+40h] [rbp-1008h]

  v3 = 0;
  v6 = 0;
  v8 = 0;
  for ( i = 0; i < 256; ++i )
  {
    v10 = qword_140014220[i];
    if ( v10 != 0 && *(_BYTE *)(v10 + 13) == 0 )
    {
      *(_BYTE *)(v10 + 13) = 1;
      v13[v3++] = v10;
      ++v6;
    }
  }
  while ( v3 != 0 )
  {
    v12 = v13[--v3];
    for ( j = 0; j < *(unsigned __int8 *)(v12 + 14); ++j )
    {
      v11 = *(_QWORD *)(v12 + 8LL * j + 16);
      if ( v11 != 0 && *(_BYTE *)(v11 + 13) == 0 )
      {
        *(_BYTE *)(v11 + 13) = 1;
        v13[v3++] = v11;
        ++v6;
      }
    }
  }
  for ( k = 0; k < 512; ++k )
  {
    v9 = &byte_140006220[112 * k];
    if ( v9[12] != 0 )
    {
      if ( v9[13] != 0 )
      {
        v9[13] = 0;
      }
      else
      {
        v9[12] = 0;
        ++v8;
        --dword_140014A20;
        qword_140014A28 -= qword_140004240[(unsigned __int8)v9[15]];
      }
    }
  }
  *a1 = v6;
  *a2 = v8;
  return a2;
}

// ---- 0x140001650 sub_140001650 (size=59) ----
_QWORD *__fastcall sub_140001650(_DWORD *a1, _QWORD *a2, _QWORD *a3)
{
  *a1 = dword_140014A20;
  *a2 = qword_140014A28;
  *a3 = qword_140014A30;
  return a3;
}

// ---- 0x140001690 sub_140001690 (size=274) ----
char *__fastcall sub_140001690(_QWORD *a1)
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

// ---- 0x1400017B0 sub_1400017B0 (size=125) ----
__int64 __fastcall sub_1400017B0(const char *a1, __int64 *a2)
{
  char *EndPtr; // [rsp+20h] [rbp-18h] BYREF
  __int64 v4; // [rsp+28h] [rbp-10h]

  EndPtr = nullptr;
  if ( a1 == nullptr || *a1 == 0 )
    return 0;
  v4 = strtoll(a1, &EndPtr, 10);
  if ( EndPtr == a1 || *EndPtr != 0 )
    return 0;
  *a2 = v4;
  return 1;
}

// ---- 0x140001840 sub_140001840 (size=2134) ----
__int64 sub_140001840()
{
  int v1; // eax
  unsigned int v2; // [rsp+30h] [rbp-118h]
  char *v3; // [rsp+38h] [rbp-110h]
  unsigned __int64 v4; // [rsp+40h] [rbp-108h]
  unsigned __int64 v5; // [rsp+48h] [rbp-100h]
  int v6; // [rsp+50h] [rbp-F8h]
  int v7; // [rsp+54h] [rbp-F4h] BYREF
  int v8; // [rsp+58h] [rbp-F0h] BYREF
  int v9; // [rsp+5Ch] [rbp-ECh] BYREF
  int v10; // [rsp+60h] [rbp-E8h] BYREF
  int v11; // [rsp+64h] [rbp-E4h] BYREF
  void *Block; // [rsp+68h] [rbp-E0h]
  unsigned __int64 v13; // [rsp+70h] [rbp-D8h] BYREF
  char *Str; // [rsp+78h] [rbp-D0h]
  size_t v15; // [rsp+80h] [rbp-C8h]
  unsigned __int64 v16; // [rsp+88h] [rbp-C0h] BYREF
  __int64 v17; // [rsp+90h] [rbp-B8h]
  __int64 v18; // [rsp+98h] [rbp-B0h] BYREF
  __int64 v19; // [rsp+A0h] [rbp-A8h] BYREF
  __int64 v20; // [rsp+A8h] [rbp-A0h] BYREF
  __int64 v21; // [rsp+B0h] [rbp-98h] BYREF
  __int64 v22; // [rsp+B8h] [rbp-90h] BYREF
  __int64 v23; // [rsp+C0h] [rbp-88h] BYREF
  __int64 v24; // [rsp+C8h] [rbp-80h] BYREF
  char *Str1; // [rsp+D0h] [rbp-78h]
  const char *v26; // [rsp+D8h] [rbp-70h]
  const char *v27; // [rsp+E0h] [rbp-68h]
  const char *v28; // [rsp+E8h] [rbp-60h]
  __int64 v29; // [rsp+110h] [rbp-38h] BYREF
  __int64 v30; // [rsp+118h] [rbp-30h] BYREF
  __int64 v31; // [rsp+120h] [rbp-28h] BYREF
  __int64 v32; // [rsp+128h] [rbp-20h] BYREF
  __int64 v33; // [rsp+130h] [rbp-18h] BYREF
  __int64 v34; // [rsp+138h] [rbp-10h] BYREF

  v13 = 0;
  v5 = 0;
  Block = sub_140001690(&v13);
  v2 = 0;
  if ( Block != nullptr )
  {
    sub_140001000();
    while ( v5 < v13 )
    {
      v4 = 0;
      Str = (char *)Block + v5;
      while ( v5 < v13 && *((_BYTE *)Block + v5) != 10 )
        ++v5;
      if ( v5 < v13 )
        *((_BYTE *)Block + v5++) = 0;
      v15 = strlen(Str);
      if ( v15 != 0 && Str[v15 - 1] == 13 )
        Str[v15 - 1] = 0;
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
          v18 = 0;
          if ( v4 != 3 || (unsigned int)sub_1400017B0(v26, &v19) == 0 || (unsigned int)sub_1400017B0(v27, &v29) == 0 )
          {
            puts(aErrCmd);
            v2 = 2;
            break;
          }
          v1 = sub_140001070(v19, v29, &v18);
          v17 = v1;
          if ( v1 == 0 )
          {
            puts(aErrCmd_0);
            v2 = 2;
            break;
          }
          if ( v17 < 0 )
          {
            puts(aErrOom);
            v2 = 5;
            break;
          }
          sub_140002100("new %lld id=%llu\n", v19, v18);
        }
        else if ( strcmp(Str1, aSet) == 0 )
        {
          if ( v4 != 3
            || (unsigned int)sub_1400017B0(v26, &v30) == 0
            || (unsigned int)sub_1400017B0(v27, (__int64 *)&v16) == 0
            || v16 >= 0x100000000LL )
          {
            puts(aErrCmd_1);
            v2 = 2;
            break;
          }
          if ( (unsigned int)sub_140001210(v30, v16) == 0 )
          {
            puts(aErrSlot);
            v2 = 2;
            break;
          }
        }
        else if ( strcmp(Str1, aGet) == 0 )
        {
          v7 = 0;
          if ( v4 != 2 || (unsigned int)sub_1400017B0(v26, &v20) == 0 )
          {
            puts(aErrCmd_2);
            v2 = 2;
            break;
          }
          if ( (unsigned int)sub_140001270(v20, &v7) == 0 )
          {
            puts(aErrSlot_0);
            v2 = 2;
            break;
          }
          sub_140002100("get %lld %u\n", v20, v7);
        }
        else if ( strcmp(Str1, aLink) == 0 )
        {
          if ( v4 != 4
            || (unsigned int)sub_1400017B0(v26, &v33) == 0
            || (unsigned int)sub_1400017B0(v27, &v32) == 0
            || (unsigned int)sub_1400017B0(v28, &v31) == 0 )
          {
            puts(aErrCmd_3);
            v2 = 2;
            break;
          }
          v6 = sub_1400012D0(v33, v32, v31);
          switch ( v6 )
          {
            case 0:
              puts(aErrSlot_1);
              v2 = 2;
              goto LABEL_85;
            case -1:
              puts(aErrChild);
              v2 = 2;
              goto LABEL_85;
            case -2:
              puts(aErrTarget);
              v2 = 2;
              goto LABEL_85;
            default:
              break;
          }
        }
        else if ( strcmp(Str1, aDrop) == 0 )
        {
          if ( v4 != 2 || (unsigned int)sub_1400017B0(v26, &v21) == 0 )
          {
            puts(aErrCmd_4);
            v2 = 2;
            break;
          }
          if ( (unsigned int)sub_1400013E0(v21) == 0 )
          {
            puts(aErrSlot_2);
            v2 = 2;
            break;
          }
          sub_140002100("drop %lld\n", v21);
        }
        else if ( strcmp(Str1, aCollect) == 0 )
        {
          v10 = 0;
          v9 = 0;
          v8 = 0;
          v22 = 0;
          v34 = 0;
          if ( v4 != 1 )
          {
            puts(aErrCmd_5);
            v2 = 2;
            break;
          }
          sub_140001430(&v10, &v9);
          sub_140001650(&v8, &v22, &v34);
          sub_140002100("collect marked=%u freed=%u live=%u bytes=%llu\n", v10, v9, v8, v22);
        }
        else
        {
          if ( strcmp(Str1, aStat) != 0 )
          {
            puts(aErrCmd_7);
            v2 = 2;
            break;
          }
          v11 = 0;
          v24 = 0;
          v23 = 0;
          if ( v4 != 1 )
          {
            puts(aErrCmd_6);
            v2 = 2;
            break;
          }
          sub_140001650(&v11, &v24, &v23);
          sub_140002100("stat live=%u bytes=%llu barriers=%llu\n", v11, v24, v23);
        }
      }
    }
LABEL_85:
    free(Block);
    return v2;
  }
  else
  {
    puts(Buffer);
    return 3;
  }
}

