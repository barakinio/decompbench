// ---- 0x140001070 main (size=480) ----
int __fastcall main(int argc, const char **argv, const char **envp)
{
  const char *v4; // rbx
  size_t v5; // rax
  size_t v6; // r9
  size_t v7; // r8
  int v8; // ecx
  int v9; // ecx
  int v10; // edx
  int v11; // edx
  __int64 v12; // r10
  int v13; // ecx
  unsigned __int64 v14; // rdx
  char v15; // r8
  size_t v16; // rcx
  __int64 v17; // r8
  __int64 v18; // rax
  _BYTE v19[24]; // [rsp+28h] [rbp-30h]

  if ( argc != 2 )
  {
    puts("ERR usage");
    return 2;
  }
  v4 = argv[1];
  v5 = strlen(v4);
  if ( v5 != 0 && (v5 & 1) == 0 && v5 <= 0x28 )
  {
    v6 = v5 >> 1;
    v7 = 0;
    if ( v5 >> 1 == 0 )
    {
LABEL_30:
      puts("ERR varint");
      return 3;
    }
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
      v19[v7++] = v11 | (16 * v9);
      if ( v7 >= v6 )
      {
        v12 = 0;
        v13 = 0;
        v14 = 0;
        while ( v14 < 0xA )
        {
          v15 = v19[v14];
          if ( v13 == 63 && (v15 & 0x7Fu) > 1 )
            break;
          v12 |= (unsigned __int64)(v15 & 0x7F) << v13;
          if ( v15 >= 0 )
          {
            if ( v14 == 0 || v15 != 0 )
            {
              v16 = 0;
              v17 = 0x9E3779B97F4A7C15uLL;
              do
              {
                v18 = (unsigned __int8)v19[v16++];
                v17 = 0x100000001B3LL * (v18 ^ v17);
              }
              while ( v16 < v6 );
              sub_140001010("%llu %016llx\n", v12, v17);
              return 0;
            }
            goto LABEL_30;
          }
          v13 += 7;
          if ( ++v14 >= v6 )
            goto LABEL_30;
        }
        goto LABEL_30;
      }
    }
  }
  puts("ERR hex");
  return 2;
}

