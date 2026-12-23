// ---- 0x140001000 sub_140001000 (size=53) ----
__int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2)
{
  unsigned __int64 v2; // r9
  __int64 result; // rax
  __int64 v4; // r8

  v2 = 0;
  for ( result = 0x9E3779B97F4A7C15uLL; v2 < a2; result = 0x100000001B3LL * (v4 ^ result) )
    v4 = *(unsigned __int8 *)(a1 + v2++);
  return result;
}

// ---- 0x140001040 sub_140001040 (size=133) ----
unsigned __int64 __fastcall sub_140001040(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  __int64 v3; // r10
  int v4; // r9d
  unsigned __int64 i; // rax
  char v7; // r8

  v3 = 0;
  v4 = 0;
  for ( i = 0; i < a2; ++i )
  {
    if ( i >= 0xA )
      break;
    v7 = *(_BYTE *)(a1 + i);
    if ( v4 == 63 && (v7 & 0x7Fu) > 1 )
      break;
    v3 |= (unsigned __int64)(v7 & 0x7F) << v4;
    if ( v7 >= 0 )
    {
      if ( i == 0 || v7 != 0 )
      {
        *a3 = v3;
        return i + 1;
      }
      return 0;
    }
    v4 += 7;
  }
  return 0;
}

// ---- 0x140001150 main (size=388) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rdi
  size_t v5; // rax
  unsigned __int64 v6; // rbx
  unsigned __int64 v7; // r8
  int v8; // ecx
  int v9; // ecx
  int v10; // edx
  int v11; // edx
  _BYTE v12[32]; // [rsp+20h] [rbp-28h] BYREF
  __int64 v13; // [rsp+60h] [rbp+18h] BYREF

  v13 = 0;
  if ( argc != 2 )
  {
    puts("ERR usage");
    return 2;
  }
  v4 = argv[1];
  v5 = strlen(v4);
  if ( v5 == 0 || (v5 & 1) != 0 || v5 > 0x28 )
    goto LABEL_27;
  v6 = v5 >> 1;
  v7 = 0;
  if ( v5 >> 1 != 0 )
  {
    while ( 1 )
    {
      v8 = (unsigned __int8)v4[2 * v7];
      if ( (unsigned int)(v8 - 48) > 9 )
      {
        if ( (unsigned int)(v8 - 97) > 5 )
          v9 = (unsigned int)(v8 - 65) > 5 ? -1 : v8 - 55;
        else
          v9 = v8 - 87;
      }
      else
      {
        v9 = v8 - 48;
      }
      v10 = (unsigned __int8)v4[2 * v7 + 1];
      if ( (unsigned int)(v10 - 48) > 9 )
      {
        if ( (unsigned int)(v10 - 97) > 5 )
          v11 = (unsigned int)(v10 - 65) > 5 ? -1 : v10 - 55;
        else
          v11 = v10 - 87;
      }
      else
      {
        v11 = v10 - 48;
      }
      if ( v9 < 0 || v11 < 0 )
        break;
      v12[v7++] = v11 | (16 * v9);
      if ( v7 >= v6 )
        goto LABEL_24;
    }
LABEL_27:
    puts("ERR hex");
    return 2;
  }
LABEL_24:
  if ( sub_140001040((__int64)v12, v6, &v13) != 0 )
  {
    sub_140001000((__int64)v12, v6);
    sub_1400012E0("%llu %016llx\n");
    return 0;
  }
  else
  {
    puts("ERR varint");
    return 3;
  }
}

