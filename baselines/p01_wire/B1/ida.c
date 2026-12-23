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

// ---- 0x1400010C0 sub_1400010C0 (size=451) ----
__int64 __fastcall sub_1400010C0(char *a1, unsigned __int64 a2, _QWORD *a3, _BYTE *a4, _BYTE *a5, void *a6, size_t *a7)
{
  char v9; // al
  char v10; // bp
  unsigned int v11; // r12d
  size_t v13; // rbx
  unsigned __int64 v14; // r9
  char v15; // cl
  unsigned __int64 v16; // rdx
  char v17; // r8
  unsigned __int64 v18; // rdx
  BOOL v19; // edi
  unsigned __int64 v20; // r15
  size_t v21; // r10
  bool v22; // r14
  bool v23; // bp

  if ( a2 != 0 )
  {
    v9 = *a1;
    if ( (*a1 & 0xC0) != 0 )
      return 1;
    v10 = *a1;
    v11 = v9 & 7;
    if ( v11 >= 6 )
      return 2;
    if ( a2 >= 2 )
    {
      v13 = 0;
      v14 = a2 - 1;
      v15 = 0;
      v16 = 0;
      if ( a2 != 1 )
      {
        while ( v16 < 5 )
        {
          v17 = a1[v16 + 1];
          v13 |= (unsigned __int64)(v17 & 0x7F) << v15;
          if ( v17 >= 0 )
          {
            if ( v16 != 0 && v17 == 0 )
              return 1;
            v18 = v16 + 1;
            if ( v18 == 0 )
              return 1;
            if ( v13 > 0x10000 )
              return 5;
            v19 = (v9 & 0x20) != 0;
            if ( v13 >= 0x100 != v19 )
              return 1;
            v20 = v18 + 1;
            v21 = a2 - (v18 + 1);
            if ( v21 < v13 || v21 - v13 < 2 )
              return 3;
            if ( sub_140001000((__int64)a1, v20 + v13) != *(_WORD *)&a1[v20 + v13] )
              return 4;
            v22 = (v10 & 8) != 0;
            v23 = (v10 & 0x10) != 0;
            if ( v13 != 0 )
              memcpy(a6, &a1[v20], v13);
            *a4 = v11;
            *a5 = v22 | (2 * (v23 | (2 * v19)));
            *a7 = v13;
            *a3 = v20 + v13 + 2;
            return 0;
          }
          v15 += 7;
          if ( ++v16 >= v14 )
            return 1;
        }
      }
      return 1;
    }
  }
  return 3;
}

// ---- 0x140001290 sub_140001290 (size=246) ----
unsigned __int64 __fastcall sub_140001290(
        unsigned __int8 a1,
        unsigned __int8 a2,
        unsigned __int8 a3,
        const void *a4,
        size_t Size,
        _BYTE *a6)
{
  char v7; // al
  char v8; // r8
  char v9; // r8
  size_t v10; // rax
  __int64 v11; // r9
  char v12; // cl
  char v13; // dl
  unsigned __int64 v14; // rbx

  if ( a1 >= 6u || a2 > 1u || a3 > 1u || Size > 0x10000 )
    return 0;
  v7 = 0;
  v8 = 8 * (a2 & 1 | (2 * a3));
  if ( Size >= 0x100 )
    v7 = 32;
  v9 = v7 | v8;
  v10 = Size;
  *a6 = a1 & 7 | v9;
  v11 = 0;
  do
  {
    ++v11;
    v12 = v10 & 0x7F;
    v10 >>= 7;
    v13 = v12 | 0x80;
    if ( v10 == 0 )
      v13 = v12;
    a6[v11] = v13;
  }
  while ( v10 != 0 );
  v14 = v11 + 1;
  if ( Size != 0 )
  {
    memcpy(&a6[v14], a4, Size);
    v14 += Size;
  }
  *(_WORD *)&a6[v14] = sub_140001000((__int64)a6, v14);
  return v14 + 2;
}

// ---- 0x140001390 sub_140001390 (size=101) ----
unsigned __int64 __fastcall sub_140001390(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  __int64 v4; // r9
  char v5; // cl
  unsigned __int64 v6; // rax
  char v8; // r8

  v4 = 0;
  v5 = 0;
  v6 = 0;
  if ( a2 != 0 )
  {
    while ( v6 < 5 )
    {
      v8 = *(_BYTE *)(a1 + v6);
      v4 |= (unsigned __int64)(v8 & 0x7F) << v5;
      if ( v8 >= 0 )
      {
        if ( v6 == 0 || v8 != 0 )
        {
          *a3 = v4;
          return v6 + 1;
        }
        return 0;
      }
      v5 += 7;
      if ( ++v6 >= a2 )
        return 0;
    }
  }
  return 0;
}

// ---- 0x140001490 sub_140001490 (size=526) ----
__int64 sub_140001490()
{
  char *v0; // r15
  void *v1; // rax
  void *v2; // rdi
  unsigned int v3; // ebp
  unsigned __int64 v4; // rsi
  unsigned __int64 v5; // r14
  int v6; // eax
  unsigned __int64 v7; // rbx
  const char *v8; // rcx
  __int64 v10; // [rsp+80h] [rbp+8h] BYREF
  int v11; // [rsp+88h] [rbp+10h] BYREF
  __int64 v12; // [rsp+90h] [rbp+18h] BYREF
  __int64 v13; // [rsp+98h] [rbp+20h] BYREF

  v10 = 0;
  v0 = (char *)sub_140001E00(&v10);
  v1 = malloc(0x10000u);
  v2 = v1;
  if ( v0 != nullptr && v1 != nullptr )
  {
    v3 = 0;
    v4 = 0;
    v5 = v10;
    if ( v10 != 0 )
    {
      while ( 1 )
      {
        v13 = 0;
        v12 = 0;
        LOBYTE(v11) = 0;
        LOBYTE(v10) = 0;
        v6 = sub_1400010C0(&v0[v4], v5 - v4, &v13, &v11, &v10, v2, (size_t *)&v12);
        if ( v6 != 0 )
          break;
        sub_140001DA0("type=%u flags=%u len=%zu data=");
        if ( v12 != 0 )
        {
          v7 = 0;
          do
          {
            sub_140001DA0("%02x");
            ++v7;
          }
          while ( v7 < v12 );
        }
        else
        {
          putchar(45);
        }
        putchar(10);
        v4 += v13;
        if ( v4 >= v5 )
          goto LABEL_21;
      }
      v8 = "ERR type";
      if ( v6 != 2 )
        v8 = "ERR hdr";
      switch ( v6 )
      {
        case 3:
          v8 = "ERR trunc";
          v3 = 4;
          break;
        case 4:
          v8 = "ERR crc";
          v3 = 3;
          break;
        case 5:
          v8 = "ERR len";
          v3 = 5;
          break;
        default:
          v3 = 2;
          break;
      }
      puts(v8);
    }
LABEL_21:
    free(v0);
    free(v2);
    return v3;
  }
  else
  {
    free(v0);
    free(v2);
    puts("ERR mem");
    return 3;
  }
}

// ---- 0x1400016A0 sub_1400016A0 (size=1006) ----
__int64 sub_1400016A0()
{
  char *v0; // rdi
  void *v1; // rbp
  void *v2; // rax
  void *v3; // rbx
  unsigned __int64 v4; // rsi
  unsigned int v5; // r12d
  __int64 v6; // r13
  char *v7; // r15
  unsigned __int64 i; // rax
  unsigned __int64 v9; // rdx
  bool v10; // zf
  unsigned __int64 v11; // r8
  __int64 v12; // rcx
  char *v13; // rcx
  __int64 v14; // rbx
  unsigned int v15; // eax
  unsigned __int8 v16; // r14
  char *v17; // rcx
  __int64 v18; // rbx
  unsigned int v19; // eax
  unsigned __int8 v20; // bp
  char *v21; // rcx
  __int64 v22; // rbx
  unsigned int v23; // eax
  _BYTE *v24; // r10
  size_t v25; // r9
  size_t v26; // r8
  int v27; // ecx
  int v28; // edx
  int v29; // ecx
  int v30; // ecx
  unsigned __int8 v31; // dl
  void *v32; // rbp
  size_t v33; // rbx
  FILE *v34; // rax
  __int64 v36; // [rsp+30h] [rbp-98h]
  __int64 v37; // [rsp+38h] [rbp-90h]
  __int64 v38; // [rsp+40h] [rbp-88h]
  unsigned __int64 v39; // [rsp+48h] [rbp-80h]
  char *String; // [rsp+60h] [rbp-68h]
  char *v41; // [rsp+68h] [rbp-60h]
  char *v42; // [rsp+70h] [rbp-58h]
  _BYTE *v43; // [rsp+78h] [rbp-50h]
  char *EndPtr; // [rsp+D0h] [rbp+8h] BYREF
  void *Block; // [rsp+D8h] [rbp+10h]
  void *Buffer; // [rsp+E0h] [rbp+18h]

  EndPtr = nullptr;
  v0 = (char *)sub_140001E00(&EndPtr);
  Buffer = malloc(0x10008u);
  v1 = Buffer;
  v2 = malloc(0x10000u);
  Block = v2;
  v3 = v2;
  if ( v0 == nullptr || v1 == nullptr || v2 == nullptr )
  {
    free(v0);
    free(v1);
    free(v3);
    puts("ERR mem");
    return 3;
  }
  v4 = 0;
  v5 = 0;
  v6 = 0;
  v7 = EndPtr;
  if ( EndPtr == nullptr )
    goto LABEL_60;
  while ( 1 )
  {
    ++v6;
    for ( i = v4; v4 < (unsigned __int64)v7; ++v4 )
    {
      if ( v0[v4] == 10 )
        break;
    }
    v9 = v4;
    if ( v4 < (unsigned __int64)v7 )
      ++v4;
    v10 = v9 == i;
    if ( v9 > i )
    {
      if ( v0[v9 - 1] != 13 )
        goto LABEL_14;
      v10 = --v9 == i;
    }
    if ( v10 )
      goto LABEL_57;
LABEL_14:
    v11 = 0;
    if ( i >= v9 )
      goto LABEL_59;
    do
    {
      if ( v11 >= 6 )
        break;
      while ( v0[i] == 32 )
      {
        if ( ++i >= v9 )
          goto LABEL_23;
      }
      (&String)[v11] = &v0[i];
      v12 = 0;
      *(&v36 + v11) = 0;
      do
      {
        if ( v0[i] == 32 )
          break;
        ++v12;
        ++i;
        *(&v36 + v11) = v12;
      }
      while ( i < v9 );
      ++v11;
    }
    while ( i < v9 );
LABEL_23:
    if ( v11 != 4 )
      goto LABEL_59;
    v13 = String;
    v14 = v36;
    String[v36] = 0;
    v15 = strtoul(v13, &EndPtr, 10);
    v16 = v15;
    if ( *EndPtr != 0 )
      goto LABEL_59;
    if ( v14 == 0 )
      goto LABEL_59;
    if ( v15 > 5 )
      goto LABEL_59;
    v17 = v41;
    v18 = v37;
    v41[v37] = 0;
    v19 = strtoul(v17, &EndPtr, 10);
    v20 = v19;
    if ( *EndPtr != 0 )
      goto LABEL_59;
    if ( v18 == 0 )
      goto LABEL_59;
    if ( v19 > 1 )
      goto LABEL_59;
    v21 = v42;
    v22 = v38;
    v42[v38] = 0;
    v23 = strtoul(v21, &EndPtr, 10);
    if ( *EndPtr != 0 || v22 == 0 || v23 > 1 )
      goto LABEL_59;
    v24 = v43;
    if ( v39 != 1 || (v25 = 0, *v43 != 45) )
    {
      if ( (v39 & 1) != 0 )
        goto LABEL_59;
      v25 = v39 >> 1;
      if ( v39 >> 1 > 0x10000 )
        goto LABEL_59;
      if ( v25 != 0 )
        break;
    }
LABEL_55:
    v31 = v20;
    v32 = Buffer;
    v33 = sub_140001290(v16, v31, v23, Block, v25, Buffer);
    if ( v33 == 0 )
      goto LABEL_59;
    v34 = __acrt_iob_func(1u);
    fwrite(v32, 1u, v33, v34);
LABEL_57:
    if ( v4 >= (unsigned __int64)v7 )
      goto LABEL_60;
  }
  v26 = 0;
  while ( 1 )
  {
    v27 = (unsigned __int8)v24[2 * v26];
    if ( (unsigned int)(v27 - 48) > 9 )
    {
      if ( (unsigned int)(v27 - 97) > 5 )
      {
        v28 = v27 - 55;
        if ( (unsigned int)(v27 - 65) > 5 )
          v28 = -1;
      }
      else
      {
        v28 = v27 - 87;
      }
    }
    else
    {
      v28 = v27 - 48;
    }
    v29 = (unsigned __int8)v24[2 * v26 + 1];
    if ( (unsigned int)(v29 - 48) > 9 )
    {
      if ( (unsigned int)(v29 - 97) > 5 )
        v30 = (unsigned int)(v29 - 65) > 5 ? -1 : v29 - 55;
      else
        v30 = v29 - 87;
    }
    else
    {
      v30 = v29 - 48;
    }
    if ( v28 < 0 || v30 < 0 )
      break;
    *((_BYTE *)Block + v26++) = v30 | (16 * v28);
    if ( v26 >= v25 )
      goto LABEL_55;
  }
LABEL_59:
  sub_140001DA0("ERR line %lu\n");
  v5 = 2;
LABEL_60:
  free(v0);
  free(Buffer);
  free(Block);
  return v5;
}

// ---- 0x140001AC0 main (size=732) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  FILE *v5; // rax
  int v6; // eax
  FILE *v7; // rax
  int v8; // eax
  const char *v9; // rdx
  __int64 v10; // rcx
  char v11; // al
  __int64 v13; // rcx
  char v14; // al
  char *v15; // r15
  void *v16; // rax
  void *v17; // rdi
  int v18; // esi
  unsigned __int64 v19; // rbp
  unsigned __int64 v20; // r14
  int v21; // eax
  unsigned __int64 v22; // rbx
  const char *v23; // rcx
  int v24[2]; // [rsp+40h] [rbp-48h] BYREF
  __int64 v25; // [rsp+90h] [rbp+8h] BYREF
  unsigned __int64 v26; // [rsp+A0h] [rbp+18h] BYREF
  __int64 v27; // [rsp+A8h] [rbp+20h] BYREF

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
    while ( 1 )
    {
      v11 = v9[v10++];
      if ( v11 != aEnc[v10 - 1] )
        break;
      if ( v10 == 4 )
        return sub_1400016A0();
    }
    v13 = 0;
    while ( 1 )
    {
      v14 = v9[v13++];
      if ( v14 != aDec[v13 - 1] )
        break;
      if ( v13 == 4 )
      {
        v26 = 0;
        v15 = (char *)sub_140001E00(&v26);
        v16 = malloc(0x10000u);
        v17 = v16;
        if ( v15 != nullptr && v16 != nullptr )
        {
          v18 = 0;
          v19 = 0;
          v20 = v26;
          if ( v26 != 0 )
          {
            while ( 1 )
            {
              *(_QWORD *)v24 = 0;
              v27 = 0;
              LOBYTE(v26) = 0;
              LOBYTE(v25) = 0;
              v21 = sub_1400010C0(&v15[v19], v20 - v19, v24, &v26, &v25, v17, (size_t *)&v27);
              if ( v21 != 0 )
                break;
              sub_140001DA0("type=%u flags=%u len=%zu data=");
              if ( v27 != 0 )
              {
                v22 = 0;
                do
                {
                  sub_140001DA0("%02x");
                  ++v22;
                }
                while ( v22 < v27 );
              }
              else
              {
                putchar(45);
              }
              putchar(10);
              v19 += *(_QWORD *)v24;
              if ( v19 >= v20 )
                goto LABEL_29;
            }
            v23 = "ERR type";
            if ( v21 != 2 )
              v23 = "ERR hdr";
            switch ( v21 )
            {
              case 3:
                v23 = "ERR trunc";
                v18 = 4;
                break;
              case 4:
                v23 = "ERR crc";
                v18 = 3;
                break;
              case 5:
                v23 = "ERR len";
                v18 = 5;
                break;
              default:
                v18 = 2;
                break;
            }
            puts(v23);
          }
LABEL_29:
          free(v15);
          free(v17);
          return v18;
        }
        else
        {
          free(v15);
          free(v17);
          puts("ERR mem");
          return 3;
        }
      }
    }
  }
  puts("ERR usage");
  return 2;
}

// ---- 0x140001E00 sub_140001E00 (size=173) ----
char *__fastcall sub_140001E00(_QWORD *a1)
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

