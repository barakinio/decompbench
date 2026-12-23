// ---- 0x140001000 FUN_140001000 (size=244) ----

longlong FUN_140001000(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  int local_24;
  ulonglong local_20;
  ulonglong local_18;
  
  local_18 = 0;
  local_24 = 0;
  local_20 = 0;
  while( true ) {
    if ((param_2 <= local_20) || (9 < local_20)) {
      return 0;
    }
    bVar1 = *(byte *)(param_1 + local_20);
    if ((local_24 == 0x3f) && (1 < (bVar1 & 0x7f))) break;
    local_18 = local_18 | (ulonglong)(bVar1 & 0x7f) << ((byte)local_24 & 0x3f);
    if ((bVar1 & 0x80) == 0) {
      if ((local_20 != 0) && (bVar1 == 0)) {
        return 0;
      }
      *param_3 = local_18;
      return local_20 + 1;
    }
    local_24 = local_24 + 7;
    local_20 = local_20 + 1;
  }
  return 0;
}

// ---- 0x140001100 FUN_140001100 (size=133) ----

ulonglong FUN_140001100(longlong param_1,ulonglong param_2)

{
  undefined8 local_18;
  undefined8 local_10;
  
  local_18 = 0x9e3779b97f4a7c15;
  for (local_10 = 0; local_10 < param_2; local_10 = local_10 + 1) {
    local_18 = (local_18 ^ *(byte *)(param_1 + local_10)) * 0x100000001b3;
  }
  return local_18;
}

// ---- 0x140001190 tohex (size=79) ----

/* Library Function - Single Match
    tohex
   
   Library: Visual Studio 2019 Release */

int tohex(int param_1)

{
  int iVar1;
  
  if ((param_1 < 0x30) || (0x39 < param_1)) {
    if ((param_1 < 0x61) || (0x66 < param_1)) {
      if ((param_1 < 0x41) || (0x46 < param_1)) {
        iVar1 = -1;
      }
      else {
        iVar1 = param_1 + -0x37;
      }
    }
    else {
      iVar1 = param_1 + -0x57;
    }
  }
  else {
    iVar1 = param_1 + -0x30;
  }
  return iVar1;
}

// ---- 0x1400011F0 FUN_1400011f0 (size=419) ----

undefined8 FUN_1400011f0(int param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  char *_Str;
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  size_t sVar4;
  ulonglong uVar5;
  ulonglong local_58;
  ulonglong local_30;
  longlong local_28;
  byte local_20 [32];
  
  local_30 = 0;
  if (param_1 == 2) {
    _Str = *(char **)(param_2 + 8);
    sVar4 = strlen(_Str);
    if (((sVar4 == 0) || (sVar4 % 2 != 0)) || (0x28 < sVar4)) {
      puts(s_ERR_hex_140006010);
      uVar3 = 2;
    }
    else {
      uVar5 = sVar4 / 2;
      for (local_58 = 0; local_58 < uVar5; local_58 = local_58 + 1) {
        iVar1 = tohex((uint)(byte)_Str[local_58 * 2]);
        iVar2 = tohex((uint)(byte)_Str[local_58 * 2 + 1]);
        if ((iVar1 < 0) || (iVar2 < 0)) {
          puts(s_ERR_hex_140006018);
          return 2;
        }
        local_20[local_58] = (byte)(iVar1 << 4) | (byte)iVar2;
      }
      local_28 = FUN_140001000((longlong)local_20,uVar5,&local_30);
      if (local_28 == 0) {
        puts(s_ERR_varint_140006020);
        uVar3 = 3;
      }
      else {
        uVar5 = FUN_140001100((longlong)local_20,uVar5);
        FUN_140001400(s__llu__016llx_140006030,local_30,uVar5,param_4);
        uVar3 = 0;
      }
    }
  }
  else {
    puts(s_ERR_usage_140006000);
    uVar3 = 2;
  }
  return uVar3;
}

