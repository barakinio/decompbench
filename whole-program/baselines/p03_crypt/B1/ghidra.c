// ---- 0x140001000 FUN_140001000 (size=104) ----

void FUN_140001000(longlong param_1,int param_2,uint param_3,undefined8 *param_4)

{
  uint *puVar1;
  uint uVar2;
  ulonglong uVar3;
  uint uVar4;
  
  uVar3 = 0;
  param_4[1] = 0;
  *param_4 = 0;
  if (param_3 != 0) {
    do {
      uVar4 = (int)uVar3 + param_2;
      puVar1 = (uint *)((longlong)param_4 + (uVar3 >> 5) * 4);
      uVar2 = (int)uVar3 + 1;
      *puVar1 = *puVar1 | (*(uint *)(param_1 + (ulonglong)(uVar4 >> 5) * 4) >> ((byte)uVar4 & 0x1f)
                          & 1) << ((byte)uVar3 & 0x1f);
      uVar3 = (ulonglong)uVar2;
    } while (uVar2 < param_3);
  }
  return;
}

// ---- 0x140001070 FUN_140001070 (size=766) ----

undefined8 FUN_140001070(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  FUN_140001740(param_1,&local_48);
  uVar3 = (uint)((ulonglong)param_2 >> 0x20);
  local_c = uVar3 ^ local_c;
  uVar1 = ((local_c >> 0x19 | local_c << 7) ^ local_c) * -0x7a143595;
  uVar1 = (uVar1 >> 0xd ^ uVar1) * -0x3d4d51cb;
  uVar1 = uVar1 >> 0x10 ^ (uint)param_2 ^ uVar1;
  local_10 = uVar1 ^ local_10;
  uVar2 = ((local_10 >> 0x19 | local_10 << 7) ^ local_10) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_14 = uVar3 ^ local_14;
  uVar2 = ((local_14 >> 0x19 | local_14 << 7) ^ local_14) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_18 = uVar1 ^ local_18;
  uVar2 = ((local_18 >> 0x19 | local_18 << 7) ^ local_18) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_1c = uVar3 ^ local_1c;
  uVar2 = ((local_1c >> 0x19 | local_1c << 7) ^ local_1c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_20 = uVar1 ^ local_20;
  uVar2 = ((local_20 >> 0x19 | local_20 << 7) ^ local_20) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_24 = uVar3 ^ local_24;
  uVar2 = ((local_24 >> 0x19 | local_24 << 7) ^ local_24) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_28 = uVar1 ^ local_28;
  uVar2 = ((local_28 >> 0x19 | local_28 << 7) ^ local_28) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_2c = uVar3 ^ local_2c;
  uVar2 = ((local_2c >> 0x19 | local_2c << 7) ^ local_2c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_30 = uVar1 ^ local_30;
  uVar2 = ((local_30 >> 0x19 | local_30 << 7) ^ local_30) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_34 = uVar3 ^ local_34;
  uVar2 = ((local_34 >> 0x19 | local_34 << 7) ^ local_34) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_38 = uVar1 ^ local_38;
  uVar2 = ((local_38 >> 0x19 | local_38 << 7) ^ local_38) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_3c = uVar3 ^ local_3c;
  uVar2 = ((local_3c >> 0x19 | local_3c << 7) ^ local_3c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_40 = uVar1 ^ local_40;
  uVar2 = ((local_40 >> 0x19 | local_40 << 7) ^ local_40) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_44 = uVar3 ^ local_44;
  uVar2 = ((local_44 >> 0x19 | local_44 << 7) ^ local_44) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_48 = uVar1 ^ local_48;
  uVar2 = ((local_48 >> 0x19 | local_48 << 7) ^ local_48) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  return CONCAT44(uVar2 >> 0x10 ^ uVar2 ^ uVar3,uVar1);
}

// ---- 0x140001370 FUN_140001370 (size=755) ----

undefined8 FUN_140001370(longlong param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  FUN_140001740(param_1,&local_48);
  local_48 = (uint)param_2 ^ local_48;
  uVar1 = ((local_48 >> 0x19 | local_48 << 7) ^ local_48) * -0x7a143595;
  uVar1 = (uVar1 >> 0xd ^ uVar1) * -0x3d4d51cb;
  uVar1 = (uint)((ulonglong)param_2 >> 0x20) ^ uVar1 >> 0x10 ^ uVar1;
  local_44 = uVar1 ^ local_44;
  uVar2 = ((local_44 >> 0x19 | local_44 << 7) ^ local_44) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ (uint)param_2;
  local_40 = uVar3 ^ local_40;
  uVar2 = ((local_40 >> 0x19 | local_40 << 7) ^ local_40) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_3c = uVar1 ^ local_3c;
  uVar2 = ((local_3c >> 0x19 | local_3c << 7) ^ local_3c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_38 = uVar3 ^ local_38;
  uVar2 = ((local_38 >> 0x19 | local_38 << 7) ^ local_38) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_34 = uVar1 ^ local_34;
  uVar2 = ((local_34 >> 0x19 | local_34 << 7) ^ local_34) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_30 = uVar3 ^ local_30;
  uVar2 = ((local_30 >> 0x19 | local_30 << 7) ^ local_30) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_2c = uVar1 ^ local_2c;
  uVar2 = ((local_2c >> 0x19 | local_2c << 7) ^ local_2c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_28 = uVar3 ^ local_28;
  uVar2 = ((local_28 >> 0x19 | local_28 << 7) ^ local_28) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_24 = uVar1 ^ local_24;
  uVar2 = ((local_24 >> 0x19 | local_24 << 7) ^ local_24) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_20 = uVar3 ^ local_20;
  uVar2 = ((local_20 >> 0x19 | local_20 << 7) ^ local_20) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_1c = uVar1 ^ local_1c;
  uVar2 = ((local_1c >> 0x19 | local_1c << 7) ^ local_1c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_18 = uVar3 ^ local_18;
  uVar2 = ((local_18 >> 0x19 | local_18 << 7) ^ local_18) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_14 = uVar1 ^ local_14;
  uVar2 = ((local_14 >> 0x19 | local_14 << 7) ^ local_14) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar3 = uVar2 >> 0x10 ^ uVar2 ^ uVar3;
  local_10 = uVar3 ^ local_10;
  uVar2 = ((local_10 >> 0x19 | local_10 << 7) ^ local_10) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  uVar1 = uVar2 >> 0x10 ^ uVar2 ^ uVar1;
  local_c = uVar1 ^ local_c;
  uVar2 = ((local_c >> 0x19 | local_c << 7) ^ local_c) * -0x7a143595;
  uVar2 = (uVar2 >> 0xd ^ uVar2) * -0x3d4d51cb;
  return CONCAT44(uVar1,uVar2 >> 0x10 ^ uVar2 ^ uVar3);
}

// ---- 0x1400016A0 FUN_1400016a0 (size=151) ----

void FUN_1400016a0(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_18 = *param_1;
  uStack_10 = param_1[1];
  local_28 = 1;
  uStack_20 = 0;
  uVar2 = 0x7e;
  do {
    FUN_140002170((uint *)&local_28,(uint *)&local_28,(uint *)&local_28);
    if ((*(uint *)(param_2 + (uVar2 >> 5) * 4) >> ((byte)uVar2 & 0x1f) & 1) != 0) {
      FUN_140002170((uint *)&local_28,(uint *)&local_28,(uint *)&local_18);
    }
    uVar1 = (int)uVar2 - 1;
    uVar2 = (ulonglong)uVar1;
  } while (-1 < (int)uVar1);
  *param_3 = local_28;
  param_3[1] = uStack_20;
  return;
}

// ---- 0x140001740 FUN_140001740 (size=823) ----

void FUN_140001740(longlong param_1,uint *param_2)

{
  uint uVar1;
  ulonglong uVar2;
  
  uVar2 = (param_1 + 0x9e3779b97f4a7c15U >> 0x1e ^ param_1 + 0x9e3779b97f4a7c15U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  *param_2 = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x3c6ef372fe94f82aU >> 0x1e ^ param_1 + 0x3c6ef372fe94f82aU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[1] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xdaa66d2c7ddf743fU >> 0x1e ^ param_1 + 0xdaa66d2c7ddf743fU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[2] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x78dde6e5fd29f054U >> 0x1e ^ param_1 + 0x78dde6e5fd29f054U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[3] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x1715609f7c746c69U >> 0x1e ^ param_1 + 0x1715609f7c746c69U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[4] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xb54cda58fbbee87eU >> 0x1e ^ param_1 + 0xb54cda58fbbee87eU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[5] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x538454127b096493U >> 0x1e ^ param_1 + 0x538454127b096493U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[6] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xf1bbcdcbfa53e0a8U >> 0x1e ^ param_1 + 0xf1bbcdcbfa53e0a8U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[7] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x8ff34785799e5cbdU >> 0x1e ^ param_1 + 0x8ff34785799e5cbdU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[8] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x2e2ac13ef8e8d8d2U >> 0x1e ^ param_1 + 0x2e2ac13ef8e8d8d2U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[9] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xcc623af8783354e7U >> 0x1e ^ param_1 + 0xcc623af8783354e7U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[10] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x6a99b4b1f77dd0fcU >> 0x1e ^ param_1 + 0x6a99b4b1f77dd0fcU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xb] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x8d12e6b76c84d11U >> 0x1e ^ param_1 + 0x8d12e6b76c84d11U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xc] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xa708a824f612c926U >> 0x1e ^ param_1 + 0xa708a824f612c926U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xd] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0x454021de755d453bU >> 0x1e ^ param_1 + 0x454021de755d453bU) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xe] = uVar1 >> 0x1f ^ uVar1;
  uVar2 = (param_1 + 0xe3779b97f4a7c150U >> 0x1e ^ param_1 + 0xe3779b97f4a7c150U) *
          -0x40a7b892e31b1a47;
  uVar1 = (uint)((uVar2 >> 0x1b ^ uVar2) * -0x6b2fb644ecceee15 >> 0x20);
  param_2[0xf] = uVar1 >> 0x1f ^ uVar1;
  return;
}

// ---- 0x140001A80 FUN_140001a80 (size=250) ----

undefined8 FUN_140001a80(char *param_1,uint *param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  size_t sVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  uint uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  
  sVar4 = strlen(param_1);
  if (0x1f < sVar4 - 1) {
    return 0;
  }
  uVar5 = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[0] = 0;
  param_2[1] = 0;
  uVar6 = uVar5;
  uVar8 = uVar5;
  uVar9 = uVar5;
  uVar10 = uVar5;
  if (sVar4 != 0) {
    while( true ) {
      bVar1 = param_1[uVar5];
      if (bVar1 - 0x30 < 10) {
        uVar2 = bVar1 - 0x30;
      }
      else if (bVar1 - 0x61 < 6) {
        uVar2 = bVar1 - 0x57;
      }
      else {
        if (5 < bVar1 - 0x41) {
          return 0;
        }
        uVar2 = bVar1 - 0x37;
      }
      if ((int)uVar2 < 0) {
        return 0;
      }
      uVar2 = (uint)uVar8 << 4 | uVar2;
      uVar11 = (uint)uVar9 << 4 | (uint)uVar8 >> 0x1c;
      uVar7 = (uint)uVar10 << 4 | (uint)uVar9 >> 0x1c;
      uVar3 = (uint)uVar6 << 4 | (uint)uVar10 >> 0x1c;
      *param_2 = uVar2;
      param_2[1] = uVar11;
      param_2[2] = uVar7;
      param_2[3] = uVar3;
      if (0xfffffff < (uint)uVar6) {
        return 0;
      }
      uVar5 = uVar5 + 1;
      if (sVar4 <= uVar5) break;
      uVar6 = (ulonglong)uVar3;
      uVar8 = (ulonglong)uVar2;
      uVar9 = (ulonglong)uVar11;
      uVar10 = (ulonglong)uVar7;
    }
    if ((int)uVar3 < 0) {
      return 0;
    }
  }
  return 1;
}

// ---- 0x140001B80 FUN_140001b80 (size=1064) ----

void FUN_140001b80(longlong param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  sbyte sVar3;
  sbyte sVar4;
  sbyte sVar5;
  sbyte sVar6;
  sbyte sVar7;
  sbyte sVar8;
  sbyte sVar9;
  sbyte sVar10;
  uint uVar11;
  longlong lVar12;
  uint uVar13;
  ulonglong uVar14;
  
  iVar2 = 0;
  bVar1 = false;
  uVar14 = 0x1f;
  do {
    uVar13 = (uint)uVar14;
    sVar3 = (sbyte)((uVar13 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (uVar14 >> 3) * 4) >> sVar3 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar4 = (sbyte)((uVar13 - 1 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 1 >> 3) * 4) >> sVar4 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 1)) {
      lVar12 = (longlong)iVar2;
      bVar1 = true;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar5 = (sbyte)((uVar13 - 2 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 2 >> 3) * 4) >> sVar5 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 2)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar6 = (sbyte)((uVar13 - 3 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 3 >> 3) * 4) >> sVar6 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 3)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar7 = (sbyte)((uVar13 - 4 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 4 >> 3) * 4) >> sVar7 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 4)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar8 = (sbyte)((uVar13 + 3 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 5 >> 3) * 4) >> sVar8 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 5)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar9 = (sbyte)((uVar13 + 2 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 6 >> 3) * 4) >> sVar9 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 6)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    sVar10 = (sbyte)((uVar13 + 1 & 7) << 2);
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 7 >> 3) * 4) >> sVar10 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 7)) {
      lVar12 = (longlong)iVar2;
      bVar1 = true;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 8 >> 3) * 4) >> sVar3 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 8)) {
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      bVar1 = true;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 9 >> 3) * 4) >> sVar4 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 9)) {
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      bVar1 = true;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 10 >> 3) * 4) >> sVar5 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 10)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xb >> 3) * 4) >> sVar6 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xb)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xc >> 3) * 4) >> sVar7 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xc)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xd >> 3) * 4) >> sVar8 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xd)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xe >> 3) * 4) >> sVar9 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xe)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar11 = *(uint *)(param_1 + (ulonglong)(uVar13 - 0xf >> 3) * 4) >> sVar10 & 0xf;
    if (((uVar11 != 0) || (bVar1)) || (uVar13 == 0xf)) {
      bVar1 = true;
      lVar12 = (longlong)iVar2;
      iVar2 = iVar2 + 1;
      *(char *)(lVar12 + param_2) = "0123456789abcdef"[uVar11];
    }
    uVar14 = (ulonglong)(uVar13 - 0x10);
  } while (-1 < (int)(uVar13 - 0x10));
  *(undefined1 *)(iVar2 + param_2) = 0;
  return;
}

// ---- 0x140002040 FUN_140002040 (size=222) ----

void FUN_140002040(int *param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  int iVar5;
  ulonglong uVar6;
  int iVar7;
  ulonglong uVar8;
  
  uVar8 = (ulonglong)*param_2 + (ulonglong)*param_3;
  uVar6 = (ulonglong)param_2[1] + (ulonglong)param_3[1] + (uVar8 >> 0x20);
  uVar2 = (ulonglong)param_2[2] + (ulonglong)param_3[2] + (uVar6 >> 0x20);
  uVar1 = (int)(uVar2 >> 0x20) + param_2[3] + param_3[3];
  while (iVar3 = (int)uVar1 >> 0x1f, -iVar3 != 0) {
    uVar1 = uVar1 & 0x7fffffff;
    uVar4 = (uVar8 & 0xffffffff) + (ulonglong)(uint)-iVar3;
    uVar8 = uVar4 & 0xffffffff;
    if ((int)(uVar4 >> 0x20) != 0) {
      uVar4 = (uVar4 >> 0x20) + (uVar6 & 0xffffffff);
      uVar6 = uVar4 & 0xffffffff;
      if ((int)(uVar4 >> 0x20) != 0) {
        uVar4 = (uVar4 >> 0x20) + (uVar2 & 0xffffffff);
        uVar2 = uVar4 & 0xffffffff;
        iVar3 = (int)(uVar4 >> 0x20);
        if (iVar3 != 0) {
          uVar1 = uVar1 + iVar3;
        }
      }
    }
  }
  iVar5 = (int)uVar6;
  iVar3 = (int)uVar2;
  iVar7 = (int)uVar8;
  if ((((iVar7 == -1) && (iVar5 == -1)) && (iVar3 == -1)) && (uVar1 == 0x7fffffff)) {
    uVar1 = 0;
    iVar3 = 0;
    iVar5 = 0;
    iVar7 = 0;
  }
  param_1[2] = iVar3;
  *param_1 = iVar7;
  param_1[1] = iVar5;
  param_1[3] = uVar1;
  return;
}

// ---- 0x140002170 FUN_140002170 (size=1338) ----

void FUN_140002170(uint *param_1,uint *param_2,uint *param_3)

{
  uint *puVar1;
  ulonglong uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint uVar14;
  uint uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  ulonglong local_88;
  undefined8 local_80;
  ulonglong local_78;
  undefined8 local_70;
  uint local_68 [4];
  undefined8 local_58;
  undefined8 local_50;
  
  uVar12 = (ulonglong)*param_2;
  uVar7 = (ulonglong)*param_3;
  uVar17 = (ulonglong)param_3[1];
  uVar13 = (ulonglong)param_3[2];
  uVar18 = (ulonglong)param_3[3];
  uVar9 = *param_3 * uVar12;
  local_58._0_4_ = 0;
  local_58 = 0;
  local_68[0] = (uint)uVar9;
  uVar5 = 4;
  local_50 = 0;
  uVar16 = uVar17 * uVar12 + (uVar9 >> 0x20);
  local_68[1] = (uint)uVar16;
  uVar10 = param_3[2] * uVar12 + (uVar16 >> 0x20);
  local_68[2] = (uint)uVar10;
  uVar12 = uVar12 * uVar18 + (uVar10 >> 0x20);
  local_68[3] = (uint)uVar12;
  uVar9 = uVar12 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar10 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar10];
      local_68[uVar10] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar12 = (ulonglong)local_68[3];
    uVar10 = (ulonglong)local_68[2];
    uVar16 = (ulonglong)local_68[1];
  }
  uVar2 = (ulonglong)param_2[1];
  uVar9 = uVar7 * uVar2 + (uVar16 & 0xffffffff);
  local_68[1] = (int)uVar9;
  uVar10 = (uVar10 & 0xffffffff) + uVar17 * uVar2 + (uVar9 >> 0x20);
  local_68[2] = (int)uVar10;
  uVar12 = (uVar12 & 0xffffffff) + uVar13 * uVar2 + (uVar10 >> 0x20);
  local_68[3] = (int)uVar12;
  uVar5 = 5;
  uVar16 = (ulonglong)(uint)local_58 + uVar18 * uVar2 + (uVar12 >> 0x20);
  local_58 = CONCAT44(local_58._4_4_,(int)uVar16);
  uVar9 = uVar16 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar2];
      local_68[uVar2] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar16 = uVar16 & 0xffffffff;
    uVar12 = uVar12 & 0xffffffff;
    uVar10 = uVar10 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[2];
  uVar9 = uVar7 * uVar2 + (uVar10 & 0xffffffff);
  local_68[2] = (int)uVar9;
  uVar12 = (uVar12 & 0xffffffff) + uVar17 * uVar2 + (uVar9 >> 0x20);
  local_68[3] = (int)uVar12;
  uVar16 = (uVar16 & 0xffffffff) + uVar13 * uVar2 + (uVar12 >> 0x20);
  uVar5 = 6;
  uVar10 = (ulonglong)local_58._4_4_ + uVar18 * uVar2 + (uVar16 >> 0x20);
  local_58 = CONCAT44((int)uVar10,(int)uVar16);
  uVar9 = uVar10 >> 0x20;
  if (uVar9 != 0) {
    do {
      if (7 < uVar5) break;
      uVar2 = (ulonglong)uVar5;
      uVar5 = uVar5 + 1;
      uVar9 = uVar9 + local_68[uVar2];
      local_68[uVar2] = (uint)uVar9;
      uVar9 = uVar9 >> 0x20;
    } while (uVar9 != 0);
    uVar10 = uVar10 & 0xffffffff;
    uVar16 = uVar16 & 0xffffffff;
    uVar12 = uVar12 & 0xffffffff;
  }
  uVar2 = (ulonglong)param_2[3];
  uVar9 = (uVar12 & 0xffffffff) + uVar7 * uVar2;
  local_68[3] = (int)uVar9;
  uVar7 = uVar2 * uVar17 + (uVar9 >> 0x20) + (uVar16 & 0xffffffff);
  uVar9 = (uVar10 & 0xffffffff) + (uVar7 >> 0x20) + uVar13 * uVar2;
  local_58 = CONCAT44((int)uVar9,(int)uVar7);
  uVar9 = (uVar9 >> 0x20) + uVar18 * uVar2 + (local_50 & 0xffffffff);
  local_50 = CONCAT44(local_50._4_4_,(int)uVar9);
  for (uVar5 = 7; (uVar9 >> 0x20 != 0 && (uVar5 < 8)); uVar5 = uVar5 + 1) {
    uVar9 = (uVar9 >> 0x20) + (ulonglong)local_68[uVar5];
    local_68[uVar5] = (uint)uVar9;
  }
  uVar13 = 0;
  local_80 = 0;
  uVar5 = 0;
  local_88 = 0;
  uVar9 = uVar13;
  do {
    uVar7 = uVar9 >> 5;
    bVar3 = (byte)uVar9 & 0x1f;
    uVar6 = (int)uVar9 + 1;
    uVar9 = (ulonglong)uVar6;
    puVar1 = (uint *)((longlong)&local_88 + uVar7 * 4);
    *puVar1 = *puVar1 | (local_68[uVar7] >> bVar3 & 1) << bVar3;
  } while (uVar6 < 0x7f);
  local_70 = 0;
  local_78 = 0;
  uVar9 = uVar13;
  do {
    uVar6 = (int)uVar9 + 0x7f;
    puVar1 = (uint *)((longlong)&local_78 + (uVar9 >> 5) * 4);
    uVar8 = (int)uVar9 + 1;
    *puVar1 = *puVar1 | (local_68[uVar6 >> 5] >> ((byte)uVar6 & 0x1f) & 1) << ((byte)uVar9 & 0x1f);
    uVar9 = (ulonglong)uVar8;
  } while (uVar8 < 0x7f);
  uVar9 = (local_78 & 0xffffffff) + (local_88 & 0xffffffff);
  local_50._4_4_ = local_50._4_4_ >> 0x1e;
  uVar7 = (uVar9 >> 0x20) + (local_78 >> 0x20) + (local_88 >> 0x20);
  uVar10 = (uVar7 >> 0x20) + (local_70 & 0xffffffff) + (local_80 & 0xffffffff);
  uVar6 = (int)(uVar10 >> 0x20) + local_70._4_4_ + local_80._4_4_;
  while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
    uVar6 = uVar6 & 0x7fffffff;
    uVar12 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
    uVar9 = uVar12 & 0xffffffff;
    if ((int)(uVar12 >> 0x20) != 0) {
      uVar12 = (uVar12 >> 0x20) + (uVar7 & 0xffffffff);
      uVar7 = uVar12 & 0xffffffff;
      if ((int)(uVar12 >> 0x20) != 0) {
        uVar12 = (uVar12 >> 0x20) + (uVar10 & 0xffffffff);
        uVar10 = uVar12 & 0xffffffff;
        iVar4 = (int)(uVar12 >> 0x20);
        if (iVar4 != 0) {
          uVar6 = uVar6 + iVar4;
        }
      }
    }
  }
  if (((((int)uVar9 == -1) && ((int)uVar7 == -1)) && ((int)uVar10 == -1)) && (uVar6 == 0x7fffffff))
  {
    uVar9 = uVar13;
    uVar7 = uVar13;
    uVar10 = uVar13;
    uVar6 = uVar5;
  }
  uVar8 = (uint)uVar9;
  uVar11 = (uint)uVar7;
  uVar14 = (uint)uVar10;
  if (local_50._4_4_ != 0) {
    uVar9 = (uVar9 & 0xffffffff) + (ulonglong)local_50._4_4_;
    uVar13 = (uVar7 & 0xffffffff) + (uVar9 >> 0x20);
    uVar7 = (uVar10 & 0xffffffff) + (uVar13 >> 0x20);
    uVar6 = (int)(uVar7 >> 0x20) + uVar6;
    while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
      uVar6 = uVar6 & 0x7fffffff;
      uVar10 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar9 = uVar10 & 0xffffffff;
      if ((int)(uVar10 >> 0x20) != 0) {
        uVar10 = (uVar10 >> 0x20) + (uVar13 & 0xffffffff);
        uVar13 = uVar10 & 0xffffffff;
        if ((int)(uVar10 >> 0x20) != 0) {
          uVar10 = (uVar10 >> 0x20) + (uVar7 & 0xffffffff);
          uVar7 = uVar10 & 0xffffffff;
          iVar4 = (int)(uVar10 >> 0x20);
          if (iVar4 != 0) {
            uVar6 = uVar6 + iVar4;
          }
        }
      }
    }
    uVar14 = (uint)uVar7;
    uVar11 = (uint)uVar13;
    uVar8 = (uint)uVar9;
    uVar15 = 0;
    if (((uVar8 == 0xffffffff) && (uVar11 == 0xffffffff)) &&
       ((uVar14 == 0xffffffff && (uVar6 == 0x7fffffff)))) {
      uVar6 = uVar5;
      uVar8 = 0;
      uVar11 = uVar15;
      uVar14 = uVar15;
    }
    uVar9 = (ulonglong)uVar8 + (ulonglong)local_50._4_4_;
    uVar13 = (ulonglong)uVar11 + (uVar9 >> 0x20);
    uVar7 = (ulonglong)uVar14 + (uVar13 >> 0x20);
    uVar6 = (int)(uVar7 >> 0x20) + uVar6;
    while (iVar4 = (int)uVar6 >> 0x1f, -iVar4 != 0) {
      uVar6 = uVar6 & 0x7fffffff;
      uVar10 = (uVar9 & 0xffffffff) + (ulonglong)(uint)-iVar4;
      uVar9 = uVar10 & 0xffffffff;
      if ((int)(uVar10 >> 0x20) != 0) {
        uVar10 = (uVar10 >> 0x20) + (uVar13 & 0xffffffff);
        uVar13 = uVar10 & 0xffffffff;
        if ((int)(uVar10 >> 0x20) != 0) {
          uVar10 = (uVar10 >> 0x20) + (uVar7 & 0xffffffff);
          uVar7 = uVar10 & 0xffffffff;
          iVar4 = (int)(uVar10 >> 0x20);
          if (iVar4 != 0) {
            uVar6 = uVar6 + iVar4;
          }
        }
      }
    }
    uVar14 = (uint)uVar7;
    uVar11 = (uint)uVar13;
    uVar8 = (uint)uVar9;
    if (((uVar8 == 0xffffffff) && (uVar11 == 0xffffffff)) &&
       ((uVar14 == 0xffffffff && (uVar6 == 0x7fffffff)))) {
      uVar6 = uVar5;
      uVar8 = uVar15;
      uVar11 = uVar15;
      uVar14 = 0;
    }
  }
  *param_1 = uVar8;
  param_1[1] = uVar11;
  param_1[2] = uVar14;
  param_1[3] = uVar6;
  return;
}

// ---- 0x1400026C0 FUN_1400026c0 (size=854) ----

undefined8 FUN_1400026c0(int param_1,char *param_2)

{
  byte *pbVar1;
  byte bVar2;
  size_t sVar3;
  void *pvVar4;
  void *_Memory;
  FILE *pFVar5;
  size_t sVar6;
  undefined8 uVar7;
  int iVar8;
  ulonglong uVar9;
  size_t sVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong _Count;
  byte bVar18;
  
  sVar3 = strlen(param_2);
  if (0xf < sVar3 - 1) {
LAB_1400029fc:
    puts("ERR key");
    return 2;
  }
  uVar12 = 0;
  uVar13 = 0;
  if (sVar3 != 0) {
    do {
      bVar18 = param_2[uVar13];
      if (bVar18 - 0x30 < 10) {
        iVar8 = bVar18 - 0x30;
      }
      else if (bVar18 - 0x61 < 6) {
        iVar8 = bVar18 - 0x57;
      }
      else {
        if (5 < bVar18 - 0x41) goto LAB_1400029fc;
        iVar8 = bVar18 - 0x37;
      }
      if (iVar8 < 0) goto LAB_1400029fc;
      uVar13 = uVar13 + 1;
      uVar12 = uVar12 << 4 | (longlong)iVar8;
    } while (uVar13 < sVar3);
  }
  sVar3 = 0x1000;
  pvVar4 = malloc(0x1000);
  if (pvVar4 != (void *)0x0) {
    sVar10 = 0;
    do {
      _Memory = pvVar4;
      if (sVar10 == sVar3) {
        sVar3 = sVar3 * 2;
        _Memory = realloc(pvVar4,sVar3);
        if (_Memory == (void *)0x0) {
          free(pvVar4);
          goto LAB_1400027e6;
        }
      }
      pFVar5 = (FILE *)__acrt_iob_func(0);
      sVar6 = fread((void *)((longlong)_Memory + sVar10),1,sVar3 - sVar10,pFVar5);
      sVar10 = sVar10 + sVar6;
      pvVar4 = _Memory;
    } while (sVar6 != 0);
    if (_Memory != (void *)0x0) {
      if ((param_1 != 0) && ((sVar10 & 7) != 0)) {
        free(_Memory);
        puts("ERR len");
        return 3;
      }
      _Count = sVar10 + 7 & 0xfffffffffffffff8;
      uVar13 = _Count;
      if (_Count == 0) {
        uVar13 = 1;
      }
      pvVar4 = malloc(uVar13);
      if (pvVar4 == (void *)0x0) {
        free(_Memory);
        puts("ERR mem");
        return 3;
      }
      uVar13 = 0;
      if (_Count != 0) {
        do {
          pbVar1 = (byte *)((longlong)_Memory + uVar13);
          if (uVar13 < sVar10) {
            uVar9 = (ulonglong)*pbVar1;
          }
          else {
            uVar9 = 0;
          }
          if (uVar13 + 1 < sVar10) {
            bVar18 = pbVar1[1];
          }
          else {
            bVar18 = 0;
          }
          if (uVar13 + 2 < sVar10) {
            uVar11 = (ulonglong)pbVar1[2];
          }
          else {
            uVar11 = 0;
          }
          if (uVar13 + 3 < sVar10) {
            uVar17 = (ulonglong)pbVar1[3];
          }
          else {
            uVar17 = 0;
          }
          if (uVar13 + 4 < sVar10) {
            uVar16 = (ulonglong)pbVar1[4];
          }
          else {
            uVar16 = 0;
          }
          if (uVar13 + 5 < sVar10) {
            uVar15 = (ulonglong)pbVar1[5];
          }
          else {
            uVar15 = 0;
          }
          if (uVar13 + 6 < sVar10) {
            uVar14 = (ulonglong)pbVar1[6];
          }
          else {
            uVar14 = 0;
          }
          if (uVar13 + 7 < sVar10) {
            bVar2 = pbVar1[7];
          }
          else {
            bVar2 = 0;
          }
          uVar9 = (((((((ulonglong)bVar2 << 8 | uVar14) << 8 | uVar15) << 8 | uVar16) << 8 | uVar17)
                    << 8 | uVar11) << 8 | (ulonglong)bVar18) << 8 | uVar9;
          if (param_1 == 0) {
            uVar7 = FUN_140001370(uVar12,uVar9);
          }
          else {
            uVar7 = FUN_140001070(uVar12,uVar9);
          }
          *(char *)((longlong)pvVar4 + uVar13) = (char)uVar7;
          *(char *)((longlong)pvVar4 + uVar13 + 1) = (char)((ulonglong)uVar7 >> 8);
          *(char *)((longlong)pvVar4 + uVar13 + 2) = (char)((ulonglong)uVar7 >> 0x10);
          *(char *)((longlong)pvVar4 + uVar13 + 3) = (char)((ulonglong)uVar7 >> 0x18);
          *(char *)((longlong)pvVar4 + uVar13 + 4) = (char)((ulonglong)uVar7 >> 0x20);
          *(char *)((longlong)pvVar4 + uVar13 + 5) = (char)((ulonglong)uVar7 >> 0x28);
          *(char *)((longlong)pvVar4 + uVar13 + 6) = (char)((ulonglong)uVar7 >> 0x30);
          *(char *)((longlong)pvVar4 + uVar13 + 7) = (char)((ulonglong)uVar7 >> 0x38);
          uVar13 = uVar13 + 8;
        } while (uVar13 < _Count);
        pFVar5 = (FILE *)__acrt_iob_func(1);
        fwrite(pvVar4,1,_Count,pFVar5);
      }
      free(_Memory);
      free(pvVar4);
      return 0;
    }
  }
LAB_1400027e6:
  puts("ERR mem");
  return 3;
}

// ---- 0x140002AB0 FUN_140002ab0 (size=421) ----

undefined8 FUN_140002ab0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong lVar5;
  char *_Str;
  longlong lVar6;
  uint local_68 [4];
  uint local_58 [4];
  undefined8 local_48 [2];
  char local_38 [48];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if (param_1 == 3) {
    lVar3 = 0;
    lVar5 = lVar3;
    while (lVar6 = lVar5 + 1,
          *(char *)(*(longlong *)(param_2 + 8) + lVar5) == (&DAT_140004290)[lVar5]) {
      lVar5 = lVar6;
      if (lVar6 == 4) {
        uVar4 = FUN_1400026c0(0,*(char **)(param_2 + 0x10));
        return uVar4;
      }
    }
    while (lVar5 = lVar3 + 1,
          *(char *)(*(longlong *)(param_2 + 8) + lVar3) == (&DAT_140004294)[lVar3]) {
      lVar3 = lVar5;
      if (lVar5 == 4) {
        uVar4 = FUN_1400026c0(1,*(char **)(param_2 + 0x10));
        return uVar4;
      }
    }
  }
  else if (param_1 == 4) {
    lVar3 = 0;
    do {
      lVar5 = lVar3 + 1;
      if (*(char *)(*(longlong *)(param_2 + 8) + lVar3) != (&DAT_140004298)[lVar3])
      goto LAB_140002c32;
      lVar3 = lVar5;
    } while (lVar5 != 4);
    uVar4 = FUN_140001a80(*(char **)(param_2 + 0x10),local_58);
    if (((int)uVar4 != 0) &&
       (uVar4 = FUN_140001a80(*(char **)(param_2 + 0x18),local_68), (int)uVar4 != 0)) {
      FUN_1400016a0((undefined8 *)local_58,(longlong)local_68,local_48);
      FUN_140001b80((longlong)local_48,(longlong)local_38);
      puts(local_38);
      return 0;
    }
    _Str = "ERR hex";
    goto LAB_140002c39;
  }
LAB_140002c32:
  _Str = "ERR usage";
LAB_140002c39:
  puts(_Str);
  return 2;
}

// ---- 0x140002C60 FUN_140002c60 (size=165) ----

undefined8 FUN_140002c60(char *param_1,ulonglong *param_2)

{
  byte bVar1;
  size_t sVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  
  sVar2 = strlen(param_1);
  if (0xf < sVar2 - 1) {
    return 0;
  }
  uVar5 = 0;
  uVar4 = 0;
  if (sVar2 != 0) {
    do {
      bVar1 = param_1[uVar4];
      if (bVar1 - 0x30 < 10) {
        iVar3 = -0x30;
      }
      else if (bVar1 - 0x61 < 6) {
        iVar3 = -0x57;
      }
      else {
        if (5 < bVar1 - 0x41) {
          return 0;
        }
        iVar3 = -0x37;
      }
      if ((int)((uint)bVar1 + iVar3) < 0) {
        return 0;
      }
      uVar4 = uVar4 + 1;
      uVar5 = (ulonglong)bVar1 + (longlong)iVar3 | uVar5 << 4;
    } while (uVar4 < sVar2);
  }
  *param_2 = uVar5;
  return 1;
}

// ---- 0x140002D10 FUN_140002d10 (size=173) ----

void * FUN_140002d10(size_t *param_1)

{
  void *_Memory;
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t _NewSize;
  size_t sVar3;
  
  _NewSize = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory == (void *)0x0) {
    return (void *)0x0;
  }
  sVar3 = 0;
  do {
    pvVar1 = _Memory;
    if (sVar3 == _NewSize) {
      _NewSize = _NewSize * 2;
      pvVar1 = realloc(_Memory,_NewSize);
      if (pvVar1 == (void *)0x0) {
        free(_Memory);
        return (void *)0x0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar2 = fread((void *)((longlong)pvVar1 + sVar3),1,_NewSize - sVar3,_File);
    sVar3 = sVar3 + sVar2;
    _Memory = pvVar1;
  } while (sVar2 != 0);
  *param_1 = sVar3;
  return pvVar1;
}

