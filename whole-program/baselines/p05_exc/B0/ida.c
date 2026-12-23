// ---- 0x140001000 sub_140001000 (size=301) ----
__int64 __fastcall sub_140001000(__int64 a1, __int64 a2, _DWORD *a3, _DWORD *a4, _QWORD *a5)
{
  __int64 v6; // [rsp+0h] [rbp-168h] BYREF
  __int64 v7; // [rsp+20h] [rbp-148h] BYREF
  __int64 v8; // [rsp+28h] [rbp-140h]
  __int64 v9; // [rsp+30h] [rbp-138h]
  int v10; // [rsp+38h] [rbp-130h]
  _BYTE v11[256]; // [rsp+40h] [rbp-128h] BYREF
  __int64 v12; // [rsp+140h] [rbp-28h]
  int v13; // [rsp+148h] [rbp-20h]
  unsigned int v14; // [rsp+14Ch] [rbp-1Ch]
  int v15; // [rsp+150h] [rbp-18h]

  v7 = a1;
  v8 = a2;
  v9 = 0;
  v10 = 0;
  v12 = 0;
  v13 = 0;
  v14 = 0;
  v15 = 0;
  if ( (unsigned int)_intrinsic_setjmp(v11, &v6) != 0 )
  {
    *a4 = v13;
    *a5 = v12;
    return v14;
  }
  else
  {
    v15 = sub_140001220(&v7);
    sub_1400011B0(&v7);
    if ( v9 != v8 )
      sub_140001140(&v7, aSyntax, 2, v9);
    *a3 = v15;
    *a4 = 0;
    *a5 = 0;
    return 0;
  }
}

// ---- 0x140001140 sub_140001140 (size=93) ----
void __fastcall __noreturn sub_140001140(__int64 a1, __int64 a2, int a3, int a4)
{
  *(_QWORD *)(a1 + 288) = a2;
  *(_DWORD *)(a1 + 300) = a3;
  *(_DWORD *)(a1 + 296) = a4;
  longjmp((_JBTYPE *)(a1 + 32), 1);
}

// ---- 0x1400011B0 sub_1400011B0 (size=101) ----
unsigned __int64 __fastcall sub_1400011B0(_QWORD *a1)
{
  unsigned __int64 result; // rax

  while ( 1 )
  {
    result = (unsigned __int64)a1;
    if ( a1[2] >= a1[1] )
      break;
    if ( *(_BYTE *)(*a1 + a1[2]) != 32 )
    {
      result = (unsigned int)*(char *)(*a1 + a1[2]);
      if ( (_DWORD)result != 9 )
        break;
    }
    ++a1[2];
  }
  return result;
}

// ---- 0x140001220 sub_140001220 (size=212) ----
__int64 __fastcall sub_140001220(_QWORD *a1)
{
  char v2; // [rsp+20h] [rbp-28h]
  unsigned int v3; // [rsp+24h] [rbp-24h]
  int v4; // [rsp+28h] [rbp-20h]

  v3 = sub_140001830(a1);
  while ( 1 )
  {
    sub_1400011B0(a1);
    if ( a1[2] >= a1[1] )
      break;
    v2 = *(_BYTE *)(*a1 + a1[2]);
    if ( v2 != 43 && v2 != 45 )
      break;
    ++a1[2];
    v4 = sub_140001830(a1);
    if ( v2 == 43 )
      v3 += v4;
    else
      v3 -= v4;
  }
  return v3;
}

// ---- 0x140001300 sub_140001300 (size=1316) ----
__int64 __fastcall sub_140001300(__int64 a1)
{
  _BYTE v2[4]; // [rsp+20h] [rbp-38h] BYREF
  unsigned int v3; // [rsp+24h] [rbp-34h]
  char v4; // [rsp+28h] [rbp-30h]
  unsigned int v5; // [rsp+2Ch] [rbp-2Ch]
  unsigned int v6; // [rsp+30h] [rbp-28h]
  int v7; // [rsp+34h] [rbp-24h]
  __int64 v8; // [rsp+38h] [rbp-20h]
  __int64 v9; // [rsp+40h] [rbp-18h]

  v7 = *(_DWORD *)(a1 + 24) + 1;
  *(_DWORD *)(a1 + 24) = v7;
  if ( v7 > 24 )
  {
    --*(_DWORD *)(a1 + 24);
    sub_140001140(a1, (__int64)aDepth, 4, *(_QWORD *)(a1 + 16));
  }
  sub_1400011B0((_QWORD *)a1);
  if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8) )
  {
    --*(_DWORD *)(a1 + 24);
    sub_140001140(a1, (__int64)aSyntax_0, 2, *(_QWORD *)(a1 + 16));
  }
  v4 = *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16));
  switch ( v4 )
  {
    case '(':
      ++*(_QWORD *)(a1 + 16);
      v3 = sub_140001220((_QWORD *)a1);
      sub_1400011B0((_QWORD *)a1);
      if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8) || *(_BYTE *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) != 41 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aSyntax_1, 2, *(_QWORD *)(a1 + 16));
      }
      ++*(_QWORD *)(a1 + 16);
      break;
    case '+':
      ++*(_QWORD *)(a1 + 16);
      v3 = sub_140001300(a1);
      break;
    case '-':
      ++*(_QWORD *)(a1 + 16);
      v3 = -(int)sub_140001300(a1);
      break;
    case '@':
      v5 = 0;
      v2[0] = 0;
      ++*(_QWORD *)(a1 + 16);
      sub_1400011B0((_QWORD *)a1);
      v8 = *(_QWORD *)(a1 + 16);
      if ( *(_QWORD *)(a1 + 16) >= *(_QWORD *)(a1 + 8)
        || *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) < 48
        || *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) > 57 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aSyntax_2, 2, *(_QWORD *)(a1 + 16));
      }
      while ( *(_QWORD *)(a1 + 16) < *(_QWORD *)(a1 + 8)
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) >= 48
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) <= 57 )
      {
        v5 = 10 * v5 + *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) - 48;
        if ( v5 > 0xFFFF )
        {
          --*(_DWORD *)(a1 + 24);
          sub_140001140(a1, (__int64)aRange, 6, v8);
        }
        ++*(_QWORD *)(a1 + 16);
      }
      if ( (unsigned int)sub_140001D30(v5, v2) == 0 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aFault, 5, v8);
      }
      v3 = v2[0];
      break;
    default:
      if ( *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) < 48 || *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) > 57 )
      {
        --*(_DWORD *)(a1 + 24);
        sub_140001140(a1, (__int64)aSyntax_3, 2, *(_QWORD *)(a1 + 16));
      }
      v6 = 0;
      v9 = *(_QWORD *)(a1 + 16);
      while ( *(_QWORD *)(a1 + 16) < *(_QWORD *)(a1 + 8)
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) >= 48
           && *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) <= 57 )
      {
        v6 = 10 * v6 + *(char *)(*(_QWORD *)a1 + *(_QWORD *)(a1 + 16)) - 48;
        if ( v6 > 0xFFFF )
        {
          --*(_DWORD *)(a1 + 24);
          sub_140001140(a1, (__int64)aRange_0, 6, v9);
        }
        ++*(_QWORD *)(a1 + 16);
      }
      v3 = v6;
      break;
  }
  --*(_DWORD *)(a1 + 24);
  return v3;
}

// ---- 0x140001830 sub_140001830 (size=339) ----
__int64 __fastcall sub_140001830(_QWORD *a1)
{
  char v2; // [rsp+20h] [rbp-28h]
  signed int v3; // [rsp+24h] [rbp-24h]
  int v4; // [rsp+28h] [rbp-20h]
  __int64 v5; // [rsp+30h] [rbp-18h]

  v3 = sub_140001300((__int64)a1);
  while ( 1 )
  {
    sub_1400011B0(a1);
    if ( a1[2] >= a1[1] )
      break;
    v2 = *(_BYTE *)(*a1 + a1[2]);
    if ( v2 != 42 && v2 != 47 && v2 != 37 )
      break;
    v5 = a1[2];
    a1[2] = v5 + 1;
    v4 = sub_140001300((__int64)a1);
    if ( v2 == 42 )
    {
      v3 *= v4;
    }
    else
    {
      if ( v4 == 0 )
        sub_140001140((__int64)a1, (__int64)aDiv0, 3, v5);
      if ( v2 == 47 )
      {
        if ( v3 == 0x80000000 && v4 == -1 )
          v3 = 0x80000000;
        else
          v3 /= v4;
      }
      else if ( v3 == 0x80000000 && v4 == -1 )
      {
        v3 = 0;
      }
      else
      {
        v3 %= v4;
      }
    }
  }
  return (unsigned int)v3;
}

// ---- 0x140001990 sub_140001990 (size=274) ----
char *__fastcall sub_140001990(_QWORD *a1)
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

// ---- 0x140001AB0 sub_140001AB0 (size=437) ----
__int64 sub_140001AB0()
{
  unsigned __int64 v1; // [rsp+30h] [rbp-58h]
  int v2; // [rsp+38h] [rbp-50h] BYREF
  int v3; // [rsp+3Ch] [rbp-4Ch] BYREF
  int v4; // [rsp+40h] [rbp-48h]
  unsigned int v5; // [rsp+44h] [rbp-44h]
  unsigned int v6; // [rsp+48h] [rbp-40h]
  unsigned __int64 v7; // [rsp+50h] [rbp-38h]
  void *Block; // [rsp+58h] [rbp-30h]
  unsigned __int64 v9; // [rsp+60h] [rbp-28h] BYREF
  unsigned __int64 v10; // [rsp+68h] [rbp-20h]
  const char *v11; // [rsp+70h] [rbp-18h] BYREF

  v9 = 0;
  v1 = 0;
  Block = sub_140001990(&v9);
  v6 = 0;
  v4 = 0;
  if ( Block != nullptr )
  {
    while ( v1 < v9 )
    {
      v10 = v1;
      v2 = 0;
      v3 = 0;
      v11 = nullptr;
      while ( v1 < v9 && *((_BYTE *)Block + v1) != 10 )
        ++v1;
      v7 = v1;
      if ( v1 < v9 )
        ++v1;
      if ( v7 > v10 && *((char *)Block + v7 - 1) == 13 )
        --v7;
      v5 = sub_140001000((__int64)Block + v10, v7 - v10, &v2, &v3, &v11);
      if ( v5 != 0 )
      {
        sub_140001CD0("ERR %s %ld\n", v11, v3);
        if ( v4 == 0 )
        {
          v4 = 1;
          v6 = v5;
        }
      }
      else
      {
        sub_140001CD0("%ld\n", v2);
      }
    }
    free(Block);
    return v6;
  }
  else
  {
    puts(Buffer);
    return 3;
  }
}

// ---- 0x140001D30 sub_140001D30 (size=83) ----
__int64 __fastcall sub_140001D30(unsigned int a1, _BYTE *a2)
{
  if ( a1 >= 0x40 )
    *a2 = MEMORY[0];
  else
    *a2 = (37 * a1 + 11) & 0x3F;
  return 1;
}

// ---- 0x140003A40 sub_140003A40 (size=13) ----
__int64 sub_140003A40()
{
  return 1;
}

