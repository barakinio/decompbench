// ---- 0x140001000 FUN_140001000 (size=155) ----

undefined8 FUN_140001000(ulonglong param_1,undefined8 param_2)

{
  uint uVar1;
  uint local_res10;
  int local_58;
  uint local_54;
  uint local_50;
  uint local_48 [18];
  
  local_50 = (uint)((ulonglong)param_2 >> 0x20);
  local_res10 = (uint)param_2;
  local_54 = local_res10;
  FUN_1400014f0(param_1,(longlong)local_48);
  for (local_58 = 0; local_58 < 0x10; local_58 = local_58 + 1) {
    uVar1 = FUN_140001550(local_54,local_48[local_58]);
    uVar1 = local_50 ^ uVar1;
    local_50 = local_54;
    local_54 = uVar1;
  }
  return CONCAT44(local_50,local_54);
}

// ---- 0x1400010B0 FUN_1400010b0 (size=169) ----

undefined8 FUN_1400010b0(ulonglong param_1,undefined8 param_2)

{
  uint uVar1;
  uint local_res10;
  int local_68;
  uint local_64;
  uint local_60;
  uint local_48 [18];
  
  local_res10 = (uint)param_2;
  local_60 = local_res10;
  FUN_1400014f0(param_1,(longlong)local_48);
  local_64 = (uint)((ulonglong)param_2 >> 0x20);
  for (local_68 = 0xf; -1 < local_68; local_68 = local_68 + -1) {
    uVar1 = FUN_140001550(local_64,local_48[local_68]);
    uVar1 = local_60 ^ uVar1;
    local_60 = local_64;
    local_64 = uVar1;
  }
  return CONCAT44(local_64,local_60);
}

// ---- 0x140001160 FUN_140001160 (size=201) ----

void FUN_140001160(undefined1 *param_1,longlong param_2,undefined1 *param_3)

{
  longlong lVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  uint local_48;
  undefined4 local_40 [4];
  undefined1 local_30 [32];
  
  FUN_1400015e0(local_40);
  local_40[0] = 1;
  puVar3 = local_30;
  for (lVar1 = 0x10; lVar1 != 0; lVar1 = lVar1 + -1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  for (local_48 = 0x7e; -1 < (int)local_48; local_48 = local_48 - 1) {
    FUN_140001990((undefined1 *)local_40,(longlong)local_40,(longlong)local_40);
    if ((*(uint *)(param_2 + (ulonglong)(local_48 >> 5) * 4) >> ((byte)local_48 & 0x1f) & 1) != 0) {
      FUN_140001990((undefined1 *)local_40,(longlong)local_40,(longlong)local_30);
    }
  }
  puVar2 = local_40;
  for (lVar1 = 0x10; lVar1 != 0; lVar1 = lVar1 + -1) {
    *param_3 = *(undefined1 *)puVar2;
    puVar2 = (undefined4 *)((longlong)puVar2 + 1);
    param_3 = param_3 + 1;
  }
  return;
}

// ---- 0x140001230 FUN_140001230 (size=296) ----

undefined8 FUN_140001230(char *param_1,undefined4 *param_2)

{
  uint uVar1;
  size_t sVar2;
  undefined8 uVar3;
  uint local_28;
  uint local_24;
  ulonglong local_18;
  
  sVar2 = strlen(param_1);
  if ((sVar2 == 0) || (0x20 < sVar2)) {
    uVar3 = 0;
  }
  else {
    FUN_1400015e0(param_2);
    for (local_18 = 0; local_18 < sVar2; local_18 = local_18 + 1) {
      local_24 = tohex((uint)(byte)param_1[local_18]);
      if ((int)local_24 < 0) {
        return 0;
      }
      for (local_28 = 0; local_28 < 4; local_28 = local_28 + 1) {
        uVar1 = param_2[local_28] << 4 | local_24;
        local_24 = (uint)param_2[local_28] >> 0x1c;
        param_2[local_28] = uVar1;
      }
      if (local_24 != 0) {
        return 0;
      }
    }
    if ((int)param_2[3] < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}

// ---- 0x140001360 FUN_140001360 (size=175) ----

void FUN_140001360(longlong param_1,longlong param_2)

{
  bool bVar1;
  uint uVar2;
  uint local_18;
  int local_14;
  
  local_14 = 0;
  bVar1 = false;
  for (local_18 = 0x1f; -1 < (int)local_18; local_18 = local_18 - 1) {
    uVar2 = *(uint *)(param_1 + (ulonglong)(local_18 >> 3) * 4) >> (sbyte)((local_18 & 7) << 2) &
            0xf;
    if (((uVar2 != 0) || (bVar1)) || (local_18 == 0)) {
      *(char *)(param_2 + local_14) = "0123456789abcdef"[uVar2];
      local_14 = local_14 + 1;
      bVar1 = true;
    }
  }
  *(undefined1 *)(param_2 + local_14) = 0;
  return;
}

// ---- 0x140001420 FUN_140001420 (size=41) ----

uint FUN_140001420(uint param_1,byte param_2)

{
  return param_1 << (param_2 & 0x1f) | param_1 >> (0x20 - param_2 & 0x1f);
}

// ---- 0x140001450 FUN_140001450 (size=145) ----

ulonglong FUN_140001450(ulonglong *param_1)

{
  ulonglong uVar1;
  
  *param_1 = *param_1 + 0x9e3779b97f4a7c15;
  uVar1 = (*param_1 ^ *param_1 >> 0x1e) * -0x40a7b892e31b1a47;
  uVar1 = (uVar1 ^ uVar1 >> 0x1b) * -0x6b2fb644ecceee15;
  return uVar1 ^ uVar1 >> 0x1f;
}

// ---- 0x1400014F0 FUN_1400014f0 (size=85) ----

void FUN_1400014f0(ulonglong param_1,longlong param_2)

{
  ulonglong uVar1;
  int local_18;
  ulonglong local_10 [2];
  
  local_10[0] = param_1;
  for (local_18 = 0; local_18 < 0x10; local_18 = local_18 + 1) {
    uVar1 = FUN_140001450(local_10);
    *(int *)(param_2 + (longlong)local_18 * 4) = (int)(uVar1 >> 0x20);
  }
  return;
}

// ---- 0x140001550 FUN_140001550 (size=125) ----

uint FUN_140001550(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = FUN_140001420(param_1 ^ param_2,7);
  uVar1 = (param_1 ^ param_2 ^ uVar1) * -0x7a143595;
  uVar1 = (uVar1 ^ uVar1 >> 0xd) * -0x3d4d51cb;
  return uVar1 ^ uVar1 >> 0x10;
}

// ---- 0x1400015E0 FUN_1400015e0 (size=90) ----

void FUN_1400015e0(undefined4 *param_1)

{
  param_1[3] = 0;
  param_1[2] = 0;
  param_1[1] = 0;
  *param_1 = 0;
  return;
}

// ---- 0x140001640 FUN_140001640 (size=108) ----

bool FUN_140001640(int *param_1)

{
  return ((*param_1 == 0 && param_1[1] == 0) && param_1[2] == 0) && param_1[3] == 0;
}

// ---- 0x1400016C0 FUN_1400016c0 (size=116) ----

undefined4 FUN_1400016c0(int *param_1)

{
  undefined4 local_18;
  
  if ((((*param_1 == -1) && (param_1[1] == -1)) && (param_1[2] == -1)) && (param_1[3] == 0x7fffffff)
     ) {
    local_18 = 1;
  }
  else {
    local_18 = 0;
  }
  return local_18;
}

// ---- 0x140001740 FUN_140001740 (size=380) ----

void FUN_140001740(undefined1 *param_1,longlong param_2,longlong param_3)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  uint *puVar4;
  uint local_48;
  uint local_44;
  uint local_38;
  uint local_30 [8];
  
  local_44 = 0;
  for (local_48 = 0; local_48 < 4; local_48 = local_48 + 1) {
    lVar3 = (ulonglong)*(uint *)(param_2 + (ulonglong)local_48 * 4) +
            (ulonglong)*(uint *)(param_3 + (ulonglong)local_48 * 4) + (ulonglong)local_44;
    local_38 = (uint)lVar3;
    local_30[local_48] = local_38;
    local_44 = (uint)((ulonglong)lVar3 >> 0x20);
  }
  while (iVar2 = (int)local_30[3] >> 0x1f, -iVar2 != 0) {
    local_30[3] = local_30[3] & 0x7fffffff;
    lVar3 = (ulonglong)local_30[0] + (ulonglong)(uint)-iVar2;
    local_38 = (uint)lVar3;
    local_30[0] = local_38;
    local_48 = 1;
    for (local_44 = (uint)((ulonglong)lVar3 >> 0x20); (local_48 < 4 && (local_44 != 0));
        local_44 = (uint)((ulonglong)uVar1 + (ulonglong)local_44 >> 0x20)) {
      uVar1 = local_30[local_48];
      local_38 = (uint)((ulonglong)uVar1 + (ulonglong)local_44);
      local_30[local_48] = local_38;
      local_48 = local_48 + 1;
    }
  }
  iVar2 = FUN_1400016c0((int *)local_30);
  if (iVar2 != 0) {
    FUN_1400015e0(local_30);
  }
  puVar4 = local_30;
  for (lVar3 = 0x10; lVar3 != 0; lVar3 = lVar3 + -1) {
    *param_1 = (char)*puVar4;
    puVar4 = (uint *)((longlong)puVar4 + 1);
    param_1 = param_1 + 1;
  }
  return;
}

// ---- 0x1400018D0 FUN_1400018d0 (size=171) ----

void FUN_1400018d0(longlong param_1,int param_2,uint param_3,undefined4 *param_4)

{
  uint local_18;
  
  FUN_1400015e0(param_4);
  for (local_18 = 0; local_18 < param_3; local_18 = local_18 + 1) {
    param_4[local_18 >> 5] =
         param_4[local_18 >> 5] |
         (*(uint *)(param_1 + (ulonglong)(param_2 + local_18 >> 5) * 4) >>
          ((byte)(param_2 + local_18) & 0x1f) & 1) << ((byte)local_18 & 0x1f);
  }
  return;
}

// ---- 0x140001990 FUN_140001990 (size=533) ----

void FUN_140001990(undefined1 *param_1,longlong param_2,longlong param_3)

{
  uint uVar1;
  bool bVar2;
  longlong lVar3;
  undefined7 extraout_var;
  undefined1 *puVar4;
  uint local_b8;
  uint local_b4;
  uint local_b0;
  uint local_ac;
  ulonglong local_a8;
  uint local_a0;
  uint local_98;
  int local_90 [4];
  undefined1 local_80 [16];
  uint local_70 [8];
  undefined4 local_50 [4];
  undefined4 local_40 [4];
  undefined1 local_30 [32];
  
  for (local_b8 = 0; local_b8 < 8; local_b8 = local_b8 + 1) {
    local_70[local_b8] = 0;
  }
  for (local_b8 = 0; local_b8 < 4; local_b8 = local_b8 + 1) {
    local_ac = 0;
    for (local_b4 = 0; local_b4 < 4; local_b4 = local_b4 + 1) {
      lVar3 = (ulonglong)local_70[local_b8 + local_b4] +
              (ulonglong)*(uint *)(param_2 + (ulonglong)local_b8 * 4) *
              (ulonglong)*(uint *)(param_3 + (ulonglong)local_b4 * 4) + (ulonglong)local_ac;
      local_a0 = (uint)lVar3;
      local_70[local_b8 + local_b4] = local_a0;
      local_ac = (uint)((ulonglong)lVar3 >> 0x20);
    }
    local_a8 = (ulonglong)local_ac;
    for (local_b0 = local_b8 + 4; (local_a8 != 0 && (local_b0 < 8)); local_b0 = local_b0 + 1) {
      uVar1 = local_70[local_b0];
      local_98 = (uint)(uVar1 + local_a8);
      local_70[local_b0] = local_98;
      local_a8 = uVar1 + local_a8 >> 0x20;
    }
  }
  FUN_1400018d0((longlong)local_70,0,0x7f,local_40);
  FUN_1400018d0((longlong)local_70,0x7f,0x7f,local_50);
  FUN_1400018d0((longlong)local_70,0xfe,2,local_90);
  FUN_140001740(local_80,(longlong)local_40,(longlong)local_50);
  bVar2 = FUN_140001640(local_90);
  if ((int)CONCAT71(extraout_var,bVar2) == 0) {
    FUN_140001740(local_30,(longlong)local_80,(longlong)local_90);
    FUN_140001740(local_80,(longlong)local_30,(longlong)local_90);
  }
  puVar4 = local_80;
  for (lVar3 = 0x10; lVar3 != 0; lVar3 = lVar3 + -1) {
    *param_1 = *puVar4;
    puVar4 = puVar4 + 1;
    param_1 = param_1 + 1;
  }
  return;
}

// ---- 0x140001BB0 tohex (size=79) ----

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

// ---- 0x140001C00 tohex (size=79) ----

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

// ---- 0x140001C60 FUN_140001c60 (size=182) ----

undefined8 FUN_140001c60(char *param_1,ulonglong *param_2)

{
  int iVar1;
  size_t sVar2;
  undefined8 uVar3;
  ulonglong local_20;
  ulonglong local_10;
  
  sVar2 = strlen(param_1);
  local_10 = 0;
  if ((sVar2 == 0) || (0x10 < sVar2)) {
    uVar3 = 0;
  }
  else {
    for (local_20 = 0; local_20 < sVar2; local_20 = local_20 + 1) {
      iVar1 = tohex((uint)(byte)param_1[local_20]);
      if (iVar1 < 0) {
        return 0;
      }
      local_10 = local_10 << 4 | (longlong)iVar1;
    }
    *param_2 = local_10;
    uVar3 = 1;
  }
  return uVar3;
}

// ---- 0x140001D20 FUN_140001d20 (size=274) ----

void * FUN_140001d20(size_t *param_1)

{
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t local_38;
  size_t local_30;
  void *local_28;
  
  local_38 = 0x1000;
  local_30 = 0;
  local_28 = malloc(0x1000);
  if (local_28 == (void *)0x0) {
    local_28 = (void *)0x0;
  }
  else {
    do {
      pvVar1 = local_28;
      if (local_30 == local_38) {
        local_38 = local_38 << 1;
        pvVar1 = realloc(local_28,local_38);
        if (pvVar1 == (void *)0x0) {
          free(local_28);
          return (void *)0x0;
        }
      }
      local_28 = pvVar1;
      _File = (FILE *)__acrt_iob_func(0);
      sVar2 = fread((void *)((longlong)local_28 + local_30),1,local_38 - local_30,_File);
      local_30 = local_30 + sVar2;
    } while (sVar2 != 0);
    *param_1 = local_30;
  }
  return local_28;
}

// ---- 0x140001E40 FUN_140001e40 (size=83) ----

ulonglong FUN_140001e40(longlong param_1)

{
  undefined4 local_18;
  undefined8 local_10;
  
  local_10 = 0;
  for (local_18 = 7; -1 < local_18; local_18 = local_18 + -1) {
    local_10 = local_10 << 8 | (ulonglong)*(byte *)(param_1 + local_18);
  }
  return local_10;
}

// ---- 0x140001EA0 FUN_140001ea0 (size=81) ----

void FUN_140001ea0(longlong param_1,ulonglong param_2)

{
  undefined8 local_res10;
  undefined4 local_18;
  
  local_res10 = param_2;
  for (local_18 = 0; local_18 < 8; local_18 = local_18 + 1) {
    *(char *)(param_1 + local_18) = (char)local_res10;
    local_res10 = local_res10 >> 8;
  }
  return;
}

// ---- 0x140001F00 FUN_140001f00 (size=655) ----

undefined8 FUN_140001f00(int param_1,char *param_2)

{
  undefined1 uVar1;
  undefined8 uVar2;
  void *_Memory;
  ulonglong uVar3;
  ulonglong _Count;
  FILE *_File;
  ulonglong local_68;
  ulonglong local_60;
  size_t local_40;
  ulonglong local_38;
  void *local_30;
  ulonglong local_28;
  size_t local_20;
  ulonglong local_18;
  undefined1 local_10 [16];
  
  local_28 = 0;
  local_40 = 0;
  local_60 = 0;
  uVar2 = FUN_140001c60(param_2,&local_28);
  if ((int)uVar2 == 0) {
    puts(s_ERR_key_140007000);
    uVar2 = 2;
  }
  else {
    _Memory = FUN_140001d20(&local_40);
    if (_Memory == (void *)0x0) {
      puts(s_ERR_mem_140007008);
      uVar2 = 3;
    }
    else if ((param_1 == 0) || (local_40 % 8 == 0)) {
      uVar3 = (local_40 + 7) / 8;
      _Count = uVar3 << 3;
      local_20 = _Count;
      if (uVar3 == 0) {
        local_20 = 1;
      }
      local_30 = malloc(local_20);
      if (local_30 == (void *)0x0) {
        free(_Memory);
        puts(s_ERR_mem_140007018);
        uVar2 = 3;
      }
      else {
        for (; local_60 < _Count; local_60 = local_60 + 8) {
          for (local_68 = 0; local_68 < 8; local_68 = local_68 + 1) {
            if (local_60 + local_68 < local_40) {
              uVar1 = *(undefined1 *)((longlong)_Memory + local_60 + local_68);
            }
            else {
              uVar1 = 0;
            }
            local_10[local_68] = uVar1;
          }
          local_38 = FUN_140001e40((longlong)local_10);
          if (param_1 == 0) {
            local_18 = FUN_140001000(local_28,local_38);
          }
          else {
            local_18 = FUN_1400010b0(local_28,local_38);
          }
          local_38 = local_18;
          FUN_140001ea0((longlong)local_30 + local_60,local_18);
        }
        if (uVar3 != 0) {
          _File = (FILE *)__acrt_iob_func(1);
          fwrite(local_30,1,_Count,_File);
        }
        free(_Memory);
        free(local_30);
        uVar2 = 0;
      }
    }
    else {
      free(_Memory);
      puts(s_ERR_len_140007010);
      uVar2 = 3;
    }
  }
  return uVar2;
}

// ---- 0x1400021A0 FUN_1400021a0 (size=463) ----

undefined8 FUN_1400021a0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  undefined8 uVar3;
  undefined4 local_68 [4];
  undefined4 local_58 [4];
  undefined1 local_48 [16];
  char local_38 [56];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if ((param_1 == 3) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007020), iVar1 == 0)) {
    uVar3 = FUN_140001f00(0,*(char **)(param_2 + 0x10));
    return uVar3;
  }
  if ((param_1 == 3) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007024), iVar1 == 0)) {
    uVar3 = FUN_140001f00(1,*(char **)(param_2 + 0x10));
    return uVar3;
  }
  if ((param_1 != 4) || (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007028), iVar1 != 0)) {
    puts(s_ERR_usage_140007038);
    return 2;
  }
  uVar3 = FUN_140001230(*(char **)(param_2 + 0x10),local_58);
  if (((int)uVar3 != 0) &&
     (uVar3 = FUN_140001230(*(char **)(param_2 + 0x18),local_68), (int)uVar3 != 0)) {
    FUN_140001160((undefined1 *)local_58,(longlong)local_68,local_48);
    FUN_140001360((longlong)local_48,(longlong)local_38);
    puts(local_38);
    return 0;
  }
  puts(s_ERR_hex_140007030);
  return 2;
}

