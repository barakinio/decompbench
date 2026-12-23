// ---- 0x140001000 FUN_140001000 (size=53) ----

ulonglong FUN_140001000(longlong param_1,ulonglong param_2)

{
  byte *pbVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  uVar2 = 0x9e3779b97f4a7c15;
  if (param_2 != 0) {
    do {
      pbVar1 = (byte *)(param_1 + uVar3);
      uVar3 = uVar3 + 1;
      uVar2 = (uVar2 ^ *pbVar1) * 0x100000001b3;
    } while (uVar3 < param_2);
  }
  return uVar2;
}

// ---- 0x140001040 FUN_140001040 (size=133) ----

longlong FUN_140001040(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  
  uVar4 = 0;
  iVar3 = 0;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      if (9 < uVar2) {
        return 0;
      }
      bVar1 = *(byte *)(param_1 + uVar2);
      if ((iVar3 == 0x3f) && (1 < (bVar1 & 0x7f))) {
        return 0;
      }
      uVar4 = uVar4 | (ulonglong)(bVar1 & 0x7f) << ((byte)iVar3 & 0x3f);
      if (-1 < (char)bVar1) {
        if ((uVar2 != 0) && (bVar1 == 0)) {
          return 0;
        }
        *param_3 = uVar4;
        return uVar2 + 1;
      }
      iVar3 = iVar3 + 7;
      uVar2 = uVar2 + 1;
    } while (uVar2 < param_2);
  }
  return 0;
}

// ---- 0x1400010E0 FUN_1400010e0 (size=388) ----

undefined8 FUN_1400010e0(int param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  byte bVar1;
  char *_Str;
  size_t sVar2;
  longlong lVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong local_res18 [2];
  byte local_28 [32];
  
  local_res18[0] = 0;
  if (param_1 != 2) {
    puts("ERR usage");
    return 2;
  }
  _Str = *(char **)(param_2 + 8);
  sVar2 = strlen(_Str);
  if (((sVar2 != 0) && ((sVar2 & 1) == 0)) && (sVar2 < 0x29)) {
    uVar6 = sVar2 >> 1;
    uVar7 = 0;
    if (uVar6 != 0) {
      do {
        bVar1 = _Str[uVar7 * 2];
        if (bVar1 - 0x30 < 10) {
          iVar4 = bVar1 - 0x30;
        }
        else if (bVar1 - 0x61 < 6) {
          iVar4 = bVar1 - 0x57;
        }
        else if (bVar1 - 0x41 < 6) {
          iVar4 = bVar1 - 0x37;
        }
        else {
          iVar4 = -1;
        }
        bVar1 = _Str[uVar7 * 2 + 1];
        if (bVar1 - 0x30 < 10) {
          iVar5 = bVar1 - 0x30;
        }
        else if (bVar1 - 0x61 < 6) {
          iVar5 = bVar1 - 0x57;
        }
        else if (bVar1 - 0x41 < 6) {
          iVar5 = bVar1 - 0x37;
        }
        else {
          iVar5 = -1;
        }
        if ((iVar4 < 0) || (iVar5 < 0)) goto LAB_140001243;
        local_28[uVar7] = (char)iVar4 << 4 | (byte)iVar5;
        uVar7 = uVar7 + 1;
      } while (uVar7 < uVar6);
    }
    lVar3 = FUN_140001040((longlong)local_28,uVar6,local_res18);
    if (lVar3 == 0) {
      puts("ERR varint");
      return 3;
    }
    uVar6 = FUN_140001000((longlong)local_28,uVar6);
    FUN_140001270("%llu %016llx\n",local_res18[0],uVar6,param_4);
    return 0;
  }
LAB_140001243:
  puts("ERR hex");
  return 2;
}

