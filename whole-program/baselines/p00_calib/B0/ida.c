// ---- 0x140001000 sub_140001000 (size=244) ----
unsigned __int64 __fastcall sub_140001000(__int64 a1, unsigned __int64 a2, _QWORD *a3)
{
  char v4; // [rsp+0h] [rbp-28h]
  int v5; // [rsp+4h] [rbp-24h]
  unsigned __int64 i; // [rsp+8h] [rbp-20h]
  __int64 v7; // [rsp+10h] [rbp-18h]

  v7 = 0;
  v5 = 0;
  for ( i = 0; ; ++i )
  {
    if ( i >= a2 || i >= 0xA )
      return 0;
    v4 = *(_BYTE *)(i + a1);
    if ( v5 == 63 && (v4 & 0x7Fu) > 1 )
      return 0;
    v7 |= (unsigned __int64)(v4 & 0x7F) << v5;
    if ( (v4 & 0x80) == 0 )
      break;
    v5 += 7;
  }
  if ( i != 0 && v4 == 0 )
    return 0;
  *a3 = v7;
  return i + 1;
}

// ---- 0x140001100 sub_140001100 (size=133) ----
__int64 __fastcall sub_140001100(__int64 a1, unsigned __int64 a2)
{
  __int64 v3; // [rsp+0h] [rbp-18h]
  unsigned __int64 i; // [rsp+8h] [rbp-10h]

  v3 = 0x9E3779B97F4A7C15uLL;
  for ( i = 0; i < a2; ++i )
    v3 = 0x100000001B3LL * (*(unsigned __int8 *)(i + a1) ^ (unsigned __int64)v3);
  return v3;
}

// ---- 0x140001190 sub_140001190 (size=79) ----
__int64 __fastcall sub_140001190(int a1)
{
  if ( a1 >= 48 && a1 <= 57 )
    return (unsigned int)(a1 - 48);
  if ( a1 >= 97 && a1 <= 102 )
    return (unsigned int)(a1 - 87);
  if ( a1 < 65 || a1 > 70 )
    return 0xFFFFFFFFLL;
  return (unsigned int)(a1 - 55);
}

// ---- 0x1400011F0 sub_1400011F0 (size=419) ----
__int64 __fastcall sub_1400011F0(int a1, __int64 a2)
{
  __int64 v3; // rax
  unsigned __int64 i; // [rsp+20h] [rbp-58h]
  int v5; // [rsp+28h] [rbp-50h]
  int v6; // [rsp+2Ch] [rbp-4Ch]
  size_t v7; // [rsp+30h] [rbp-48h]
  char *Str; // [rsp+38h] [rbp-40h]
  unsigned __int64 v9; // [rsp+40h] [rbp-38h]
  __int64 v10; // [rsp+48h] [rbp-30h] BYREF
  unsigned __int64 v11; // [rsp+50h] [rbp-28h]
  _BYTE v12[32]; // [rsp+58h] [rbp-20h] BYREF

  v10 = 0;
  if ( a1 == 2 )
  {
    Str = *(char **)(a2 + 8);
    v7 = strlen(Str);
    if ( v7 != 0 && v7 % 2 == 0 && v7 <= 0x28 )
    {
      v9 = v7 / 2;
      for ( i = 0; i < v9; ++i )
      {
        v5 = sub_140001190((unsigned __int8)Str[2 * i]);
        v6 = sub_140001190((unsigned __int8)Str[2 * i + 1]);
        if ( v5 < 0 || v6 < 0 )
        {
          puts(aErrHex_0);
          return 2;
        }
        v12[i] = v6 | (16 * v5);
      }
      v11 = sub_140001000((__int64)v12, v9, &v10);
      if ( v11 != 0 )
      {
        v3 = sub_140001100((__int64)v12, v9);
        sub_140001400("%llu %016llx\n", v10, v3);
        return 0;
      }
      else
      {
        puts(aErrVarint);
        return 3;
      }
    }
    else
    {
      puts(aErrHex);
      return 2;
    }
  }
  else
  {
    puts(Buffer);
    return 2;
  }
}

