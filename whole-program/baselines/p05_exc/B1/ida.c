// ---- 0x140001000 sub_140001000 (size=344) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, _DWORD *a3, _DWORD *a4, _QWORD *a5)
{
  int v6; // edi
  unsigned __int64 v7; // r9
  char v8; // cl
  char v9; // bl
  int v10; // eax
  int v11; // ecx
  int v12; // ecx
  bool v13; // zf
  char v14; // al
  __int64 v15; // [rsp+0h] [rbp-100h] BYREF
  __int64 v16; // [rsp+20h] [rbp-E0h] BYREF
  unsigned __int64 v17; // [rsp+28h] [rbp-D8h]
  unsigned __int64 v18; // [rsp+30h] [rbp-D0h]
  int v19; // [rsp+38h] [rbp-C8h]
  _BYTE v20[256]; // [rsp+40h] [rbp-C0h] BYREF
  __int64 v21; // [rsp+140h] [rbp+40h]
  __int64 v22; // [rsp+148h] [rbp+48h]
  int v23; // [rsp+150h] [rbp+50h]

  v16 = a1;
  v17 = a2;
  v18 = 0;
  v19 = 0;
  v21 = 0;
  v22 = 0;
  v23 = 0;
  if ( (unsigned int)_intrinsic_setjmp(v20, &v15) != 0 )
  {
    *a4 = v22;
    *a5 = v21;
    return HIDWORD(v22);
  }
  else
  {
    v6 = sub_140001510(&v16);
    while ( 1 )
    {
      v7 = v18;
      if ( v18 >= v17 )
        break;
      do
      {
        v8 = *(_BYTE *)(v7 + v16);
        if ( v8 != 32 && v8 != 9 )
          break;
        v18 = ++v7;
      }
      while ( v7 < v17 );
      if ( v7 >= v17 )
        break;
      v9 = *(_BYTE *)(v7 + v16);
      if ( ((v9 - 43) & 0xFD) != 0 )
        break;
      v18 = v7 + 1;
      v10 = sub_140001510(&v16);
      v11 = v6;
      v6 += v10;
      v12 = v11 - v10;
      if ( v9 != 43 )
        v6 = v12;
    }
    v23 = v6;
    v13 = v7 == v17;
    if ( v7 < v17 )
    {
      do
      {
        v14 = *(_BYTE *)(v7 + v16);
        if ( v14 != 32 && v14 != 9 )
          break;
        v18 = ++v7;
      }
      while ( v7 < v17 );
      v13 = v7 == v17;
    }
    if ( !v13 )
      sub_1400014E0(&v16, "syntax", 2);
    *a3 = v6;
    *a4 = 0;
    *a5 = 0;
    return 0;
  }
}

// ---- 0x140001160 sub_140001160 (size=138) ----
__int64 __fastcall sub_140001160(__int64 *a1)
{
  unsigned int v2; // esi
  unsigned __int64 v3; // rdx
  unsigned __int64 v4; // rcx
  __int64 v5; // r8
  char v6; // al
  char v8; // di
  int v9; // eax
  unsigned int v10; // ecx
  unsigned int v11; // ecx

  v2 = sub_140001510(a1);
  while ( 1 )
  {
    v3 = a1[2];
    v4 = a1[1];
    if ( v3 >= v4 )
      break;
    v5 = *a1;
    while ( 1 )
    {
      v6 = *(_BYTE *)(v5 + v3);
      if ( v6 != 32 && v6 != 9 )
        break;
      a1[2] = ++v3;
      if ( v3 >= v4 )
        return v2;
    }
    if ( v3 >= v4 )
      break;
    v8 = *(_BYTE *)(v3 + v5);
    if ( ((v8 - 43) & 0xFD) != 0 )
      break;
    a1[2] = v3 + 1;
    v9 = sub_140001510(a1);
    v10 = v2;
    v2 += v9;
    v11 = v10 - v9;
    if ( v8 != 43 )
      v2 = v11;
  }
  return v2;
}

// ---- 0x1400011F0 sub_1400011F0 (size=751) ----
__int64 __fastcall sub_1400011F0(__int64 a1)
{
  int v1; // edi
  unsigned __int64 v3; // rcx
  unsigned __int64 v4; // r10
  __int64 v5; // rdx
  char v6; // al
  unsigned __int64 v7; // r9
  __int64 v8; // r11
  unsigned int v9; // ecx
  unsigned __int64 v10; // rdx
  __int64 result; // rax
  __int64 v12; // rcx
  unsigned __int64 v13; // rdi
  unsigned __int64 v14; // r10
  __int64 v15; // r9
  __int64 v16; // rcx
  unsigned __int64 v17; // rdx
  unsigned int v18; // ecx
  int v19; // eax
  unsigned int v20; // eax
  unsigned __int64 v21; // r9
  unsigned __int64 v22; // rdx
  __int64 v23; // r8
  char v24; // al
  unsigned __int8 v25; // [rsp+30h] [rbp+8h] BYREF

  v1 = *(_DWORD *)(a1 + 24);
  *(_DWORD *)(a1 + 24) = v1 + 1;
  v3 = *(_QWORD *)(a1 + 16);
  if ( v1 + 1 > 24 )
  {
    *(_DWORD *)(a1 + 24) = v1;
    sub_1400014E0(a1, "depth", 4);
  }
  v4 = *(_QWORD *)(a1 + 8);
  if ( v3 >= v4 )
    goto LABEL_39;
  v5 = *(_QWORD *)a1;
  while ( 1 )
  {
    v6 = *(_BYTE *)(v5 + v3);
    if ( v6 != 32 )
    {
      v7 = v3;
      if ( v6 != 9 )
        break;
    }
    *(_QWORD *)(a1 + 16) = ++v3;
    if ( v3 >= v4 )
      goto LABEL_39;
  }
  if ( v3 >= v4 )
  {
LABEL_39:
    *(_DWORD *)(a1 + 24) = v1;
    sub_1400014E0(a1, "syntax", 2);
  }
  v8 = v5;
  switch ( v6 )
  {
    case '(':
      *(_QWORD *)(a1 + 16) = v3 + 1;
      v20 = sub_140001160((__int64 *)a1);
      v21 = *(_QWORD *)(a1 + 16);
      v9 = v20;
      v22 = *(_QWORD *)(a1 + 8);
      if ( v21 >= v22 )
        goto LABEL_46;
      v23 = *(_QWORD *)a1;
      while ( 1 )
      {
        v24 = *(_BYTE *)(v23 + v21);
        if ( v24 != 32 && v24 != 9 )
          break;
        *(_QWORD *)(a1 + 16) = ++v21;
        if ( v21 >= v22 )
          goto LABEL_46;
      }
      if ( v21 >= v22 || *(_BYTE *)(v21 + v23) != 41 )
      {
LABEL_46:
        --*(_DWORD *)(a1 + 24);
        sub_1400014E0(a1, "syntax", 2);
      }
      *(_QWORD *)(a1 + 16) = v21 + 1;
      goto LABEL_38;
    case '+':
      *(_QWORD *)(a1 + 16) = v3 + 1;
      result = sub_1400011F0(a1);
      --*(_DWORD *)(a1 + 24);
      return result;
    case '-':
      *(_QWORD *)(a1 + 16) = v3 + 1;
      v19 = sub_1400011F0(a1);
      --*(_DWORD *)(a1 + 24);
      return (unsigned int)-v19;
    default:
      break;
  }
  if ( v6 != 64 )
  {
    if ( (unsigned __int8)(v6 - 48) > 9u )
    {
      *(_DWORD *)(a1 + 24) = v1;
      sub_1400014E0(a1, "syntax", 2);
    }
    v9 = 0;
    v10 = v7;
    while ( (unsigned __int8)(*(_BYTE *)(v10 + v8) - 48) <= 9u )
    {
      v9 = *(char *)(v10 + v8) + 2 * (5 * v9 - 24);
      if ( v9 > 0xFFFF )
      {
        *(_DWORD *)(a1 + 24) = v1;
        sub_1400014E0(a1, "range", 6);
      }
      *(_QWORD *)(a1 + 16) = ++v10;
      if ( v10 >= v4 )
      {
        --*(_DWORD *)(a1 + 24);
        return v9;
      }
    }
LABEL_38:
    --*(_DWORD *)(a1 + 24);
    return v9;
  }
  v25 = 0;
  *(_QWORD *)(a1 + 16) = v3 + 1;
  sub_140001600(a1);
  v13 = *(_QWORD *)(a1 + 16);
  v14 = *(_QWORD *)(a1 + 8);
  if ( v13 >= v14 || (v15 = *(_QWORD *)a1, (unsigned __int8)(*(_BYTE *)(v13 + *(_QWORD *)a1) - 48) > 9u) )
  {
    --*(_DWORD *)(a1 + 24);
    sub_1400014E0(v12, "syntax", 2);
  }
  v16 = 0;
  v17 = *(_QWORD *)(a1 + 16);
  do
  {
    if ( (unsigned __int8)(*(_BYTE *)(v17 + v15) - 48) > 9u )
      break;
    v16 = (unsigned int)(*(char *)(v17 + v15) + 2 * (5 * v16 - 24));
    if ( (unsigned int)v16 > 0xFFFF )
    {
      --*(_DWORD *)(a1 + 24);
      sub_1400014E0(a1, "range", 6);
    }
    *(_QWORD *)(a1 + 16) = ++v17;
  }
  while ( v17 < v14 );
  if ( (unsigned int)sub_140001930(v16, &v25) == 0 )
  {
    --*(_DWORD *)(a1 + 24);
    sub_1400014E0(a1, "fault", 5);
  }
  v18 = v25;
  --*(_DWORD *)(a1 + 24);
  return v18;
}

// ---- 0x1400014E0 sub_1400014E0 (size=40) ----
void __fastcall __noreturn sub_1400014E0(__int64 a1, __int64 a2, int a3, int a4)
{
  *(_QWORD *)(a1 + 288) = a2;
  *(_DWORD *)(a1 + 300) = a3;
  *(_DWORD *)(a1 + 296) = a4;
  longjmp((_JBTYPE *)(a1 + 32), 1);
}

// ---- 0x140001510 sub_140001510 (size=238) ----
__int64 __fastcall sub_140001510(__int64 *a1)
{
  unsigned int v2; // eax
  __int64 v3; // r14
  unsigned int v4; // edi
  unsigned __int64 v5; // rbx
  unsigned __int64 v6; // rcx
  __int64 v7; // rdx
  char v8; // al
  unsigned __int8 v10; // bp
  int v11; // ecx

  v2 = sub_1400011F0((__int64)a1);
  v3 = 0x842000000000LL;
LABEL_2:
  v4 = v2;
  while ( 1 )
  {
    v5 = a1[2];
    v6 = a1[1];
    if ( v5 >= v6 )
      return v4;
    v7 = *a1;
    while ( 1 )
    {
      v8 = *(_BYTE *)(v7 + v5);
      if ( v8 != 32 && v8 != 9 )
        break;
      a1[2] = ++v5;
      if ( v5 >= v6 )
        return v4;
    }
    if ( v5 >= v6 )
      return v4;
    v10 = *(_BYTE *)(v5 + v7);
    if ( v10 > 0x2Fu || !_bittest64(&v3, v10) )
      return v4;
    a1[2] = v5 + 1;
    v11 = sub_1400011F0((__int64)a1);
    if ( v10 == 42 )
    {
      v4 *= v11;
    }
    else
    {
      if ( v11 == 0 )
        sub_1400014E0((__int64)a1, (__int64)"div0", 3, v5);
      if ( v10 == 47 )
      {
        if ( v4 != 0x80000000 || v11 != -1 )
        {
          v2 = (int)v4 / v11;
          goto LABEL_2;
        }
      }
      else if ( v4 == 0x80000000 && v11 == -1 )
      {
        v4 = 0;
      }
      else
      {
        v4 = (int)v4 % v11;
      }
    }
  }
}

// ---- 0x140001600 sub_140001600 (size=44) ----
unsigned __int64 __fastcall sub_140001600(__int64 *a1)
{
  unsigned __int64 result; // rax
  unsigned __int64 v2; // r8
  __int64 v3; // r9
  char v4; // dl

  result = a1[2];
  v2 = a1[1];
  if ( result < v2 )
  {
    v3 = *a1;
    do
    {
      v4 = *(_BYTE *)(v3 + result);
      if ( v4 != 32 && v4 != 9 )
        break;
      a1[2] = ++result;
    }
    while ( result < v2 );
  }
  return result;
}

// ---- 0x140001680 main (size=416) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  size_t v3; // rsi
  char *v4; // rdi
  unsigned __int64 v5; // rbx
  char *v6; // rax
  FILE *v7; // rax
  size_t v8; // rax
  unsigned __int64 v9; // rdx
  int v10; // r15d
  int v11; // r14d
  unsigned __int64 v12; // rax
  unsigned __int64 v13; // rsi
  int v14; // ebp
  int v16; // [rsp+70h] [rbp+8h] BYREF
  int v17; // [rsp+78h] [rbp+10h] BYREF
  __int64 i; // [rsp+80h] [rbp+18h] BYREF

  v3 = 4096;
  v4 = (char *)malloc(0x1000u);
  if ( v4 != nullptr )
  {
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
          goto LABEL_20;
        }
        v4 = v6;
      }
      v7 = __acrt_iob_func(0);
      v8 = fread(&v4[v5], 1u, v3 - v5, v7);
      v5 += v8;
    }
    while ( v8 != 0 );
    if ( v4 == nullptr )
      goto LABEL_20;
    v9 = 0;
    v10 = 0;
    v11 = 0;
    if ( v5 != 0 )
    {
      do
      {
        v16 = 0;
        v12 = v9;
        v17 = 0;
        for ( i = 0; v9 < v5; ++v9 )
        {
          if ( v4[v9] == 10 )
            break;
        }
        v13 = v9 + 1;
        if ( v9 >= v5 )
          v13 = v9;
        if ( v9 > v12 && v4[v9 - 1] == 13 )
          --v9;
        v14 = sub_140001000((__int64)&v4[v12], v9 - v12, &v16, &v17, &i);
        if ( v14 != 0 )
        {
          sub_140001820("ERR %s %ld\n");
          if ( v11 == 0 )
          {
            v11 = 1;
            v10 = v14;
          }
        }
        else
        {
          sub_140001820("%ld\n");
        }
        v9 = v13;
      }
      while ( v13 < v5 );
    }
    free(v4);
    return v10;
  }
  else
  {
LABEL_20:
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x140001880 sub_140001880 (size=173) ----
char *__fastcall sub_140001880(_QWORD *a1)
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

// ---- 0x140001930 sub_140001930 (size=40) ----
__int64 __fastcall sub_140001930(unsigned int a1, _BYTE *a2)
{
  if ( a1 >= 0x40 )
    *a2 = MEMORY[0];
  else
    *a2 = (11 - 27 * a1) & 0x3F;
  return 1;
}

