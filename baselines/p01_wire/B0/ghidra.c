// ---- 0x140001000 FUN_140001000 (size=400) ----

longlong FUN_140001000(byte param_1,byte param_2,byte param_3,void *param_4,ulonglong param_5,
                      byte *param_6)

{
  ushort uVar1;
  longlong lVar2;
  byte local_20;
  ulonglong local_18;
  
  if ((((param_1 < 6) && (param_2 < 2)) && (param_3 < 2)) && (param_5 < 0x10001)) {
    if (param_5 < 0x100) {
      local_20 = 0;
    }
    else {
      local_20 = 0x20;
    }
    *param_6 = param_1 & 7 | (param_2 & 1) << 3 | (param_3 & 1) << 4 | local_20;
    lVar2 = FUN_140001520(param_5,(longlong)(param_6 + 1));
    local_18 = lVar2 + 1;
    if (param_5 != 0) {
      memcpy(param_6 + local_18,param_4,param_5);
      local_18 = local_18 + param_5;
    }
    uVar1 = FUN_140001460((longlong)param_6,local_18);
    param_6[local_18] = (byte)uVar1;
    param_6[local_18 + 1] = (byte)(uVar1 >> 8);
    lVar2 = local_18 + 2;
  }
  else {
    lVar2 = 0;
  }
  return lVar2;
}

// ---- 0x1400011A0 FUN_1400011a0 (size=689) ----

undefined8
FUN_1400011a0(byte *param_1,ulonglong param_2,longlong *param_3,byte *param_4,byte *param_5,
             void *param_6,ulonglong *param_7)

{
  byte bVar1;
  ulonglong _Size;
  ushort uVar2;
  uint uVar3;
  undefined8 uVar4;
  longlong lVar5;
  longlong lVar6;
  uint local_38;
  ulonglong local_28;
  uint local_20;
  uint local_1c;
  longlong local_18;
  
  local_28 = 0;
  if (param_2 == 0) {
    uVar4 = 3;
  }
  else {
    bVar1 = *param_1;
    if ((bVar1 & 0xc0) == 0) {
      if ((bVar1 & 7) < 6) {
        local_1c = (int)(uint)bVar1 >> 3 & 1;
        local_20 = (int)(uint)bVar1 >> 4 & 1;
        uVar3 = (int)(uint)bVar1 >> 5 & 1;
        if (param_2 < 2) {
          uVar4 = 3;
        }
        else {
          lVar5 = FUN_1400015a0((longlong)(param_1 + 1),param_2 - 1,&local_28);
          _Size = local_28;
          if (lVar5 == 0) {
            uVar4 = 1;
          }
          else if (local_28 < 0x10001) {
            local_38 = (uint)(0xff < local_28);
            if (local_38 == uVar3) {
              lVar6 = lVar5 + 1;
              if ((param_2 - lVar6 < local_28) || ((param_2 - lVar6) - local_28 < 2)) {
                uVar4 = 3;
              }
              else {
                local_18 = lVar5;
                uVar2 = FUN_140001460((longlong)param_1,lVar6 + local_28);
                if (uVar2 == CONCAT11(param_1[lVar6 + _Size + 1],param_1[lVar6 + _Size])) {
                  if (_Size != 0) {
                    memcpy(param_6,param_1 + lVar6,_Size);
                  }
                  *param_4 = bVar1 & 7;
                  *param_5 = (byte)local_1c | (byte)(local_20 << 1) | (byte)(uVar3 << 2);
                  *param_7 = _Size;
                  *param_3 = lVar5 + 3 + _Size;
                  uVar4 = 0;
                }
                else {
                  uVar4 = 4;
                }
              }
            }
            else {
              uVar4 = 1;
            }
          }
          else {
            uVar4 = 5;
          }
        }
      }
      else {
        uVar4 = 2;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  return uVar4;
}

// ---- 0x140001460 FUN_140001460 (size=179) ----

ushort FUN_140001460(longlong param_1,ulonglong param_2)

{
  undefined2 local_18;
  undefined4 local_14;
  undefined8 local_10;
  
  local_18 = 0xffff;
  for (local_10 = 0; local_10 < param_2; local_10 = local_10 + 1) {
    local_18 = local_18 ^ (ushort)*(byte *)(param_1 + local_10) << 8;
    for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
      if ((local_18 & 0x8000) == 0) {
        local_18 = local_18 << 1;
      }
      else {
        local_18 = local_18 << 1 ^ 0x8bb7;
      }
    }
  }
  return local_18;
}

// ---- 0x140001520 FUN_140001520 (size=121) ----

longlong FUN_140001520(ulonglong param_1,longlong param_2)

{
  undefined8 local_res8;
  undefined1 local_18;
  undefined8 local_10;
  
  local_10 = 0;
  local_res8 = param_1;
  do {
    local_18 = (byte)local_res8 & 0x7f;
    local_res8 = local_res8 >> 7;
    if (local_res8 != 0) {
      local_18 = local_18 | 0x80;
    }
    *(byte *)(param_2 + local_10) = local_18;
    local_10 = local_10 + 1;
  } while (local_res8 != 0);
  return local_10;
}

// ---- 0x1400015A0 FUN_1400015a0 (size=217) ----

longlong FUN_1400015a0(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  byte bVar2;
  ulonglong local_20;
  ulonglong local_18;
  
  local_18 = 0;
  bVar2 = 0;
  local_20 = 0;
  while( true ) {
    if ((param_2 <= local_20) || (4 < local_20)) {
      return 0;
    }
    bVar1 = *(byte *)(param_1 + local_20);
    local_18 = local_18 | (ulonglong)(bVar1 & 0x7f) << (bVar2 & 0x3f);
    if ((bVar1 & 0x80) == 0) break;
    bVar2 = bVar2 + 7;
    local_20 = local_20 + 1;
  }
  if ((local_20 != 0) && (bVar1 == 0)) {
    return 0;
  }
  *param_3 = local_18;
  return local_20 + 1;
}

// ---- 0x140001680 tohex (size=79) ----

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

// ---- 0x1400016E0 FUN_1400016e0 (size=274) ----

void * FUN_1400016e0(size_t *param_1)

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

// ---- 0x140001800 FUN_140001800 (size=1776) ----

undefined4 FUN_140001800(undefined8 param_1,undefined8 param_2,size_t param_3,FILE *param_4)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  void *_Memory;
  undefined8 uVar5;
  ulonglong uVar6;
  void *pvVar7;
  undefined4 local_108;
  ulonglong local_100;
  ulonglong local_f8;
  ulonglong local_f0;
  ulonglong local_e8;
  ulonglong local_e0;
  ulonglong local_d0;
  byte local_bc;
  byte local_b8;
  char *local_b0;
  byte *local_a8;
  void *local_a0;
  size_t local_98;
  ulong local_90;
  ulonglong local_88;
  ulonglong local_80;
  size_t local_78;
  longlong alStack_70 [6];
  char *apcStack_40 [8];
  
  local_98 = 0;
  local_f8 = 0;
  local_e8 = 0;
  _Memory = FUN_1400016e0(&local_98);
  local_a8 = (byte *)malloc(0x10008);
  local_a0 = malloc(0x10000);
  local_108 = 0;
  if (((_Memory == (void *)0x0) || (local_a8 == (byte *)0x0)) || (local_a0 == (void *)0x0)) {
    free(_Memory);
    free(local_a8);
    free(local_a0);
    puts(s_ERR_mem_140007000);
    local_108 = 3;
  }
  else {
    while (local_100 = local_f8, local_f8 < local_98) {
      local_88 = local_f8;
      local_e0 = 0;
      local_e8 = local_e8 + 1;
      for (; (local_f0 = local_f8, local_f8 < local_98 &&
             (*(char *)((longlong)_Memory + local_f8) != '\n')); local_f8 = local_f8 + 1) {
      }
      if (local_f8 < local_98) {
        local_f8 = local_f8 + 1;
      }
      if ((local_100 < local_f0) && (*(char *)((longlong)_Memory + (local_f0 - 1)) == '\r')) {
        local_f0 = local_f0 - 1;
      }
      if (local_f0 != local_100) {
        for (; (local_100 < local_f0 && (local_e0 < 6)); local_e0 = local_e0 + 1) {
          for (; (local_100 < local_f0 && (*(char *)((longlong)_Memory + local_100) == ' '));
              local_100 = local_100 + 1) {
          }
          if (local_f0 <= local_100) break;
          apcStack_40[local_e0] = (char *)((longlong)_Memory + local_100);
          alStack_70[local_e0] = 0;
          for (; (local_100 < local_f0 && (*(char *)((longlong)_Memory + local_100) != ' '));
              local_100 = local_100 + 1) {
            alStack_70[local_e0] = alStack_70[local_e0] + 1;
          }
        }
        if (local_e0 != 4) {
          FUN_1400022b0(s_ERR_line__lu_140007008,local_e8 & 0xffffffff,param_3,param_4);
          local_108 = 2;
          break;
        }
        apcStack_40[0][alStack_70[0]] = '\0';
        uVar5 = 10;
        uVar1 = strtoul(apcStack_40[0],&local_b0,10);
        if (((*local_b0 != '\0') || (alStack_70[0] == 0)) || (5 < uVar1)) {
          FUN_1400022b0(s_ERR_line__lu_140007018,local_e8 & 0xffffffff,uVar5,param_4);
          local_108 = 2;
          break;
        }
        local_80 = 0;
        apcStack_40[1][alStack_70[1]] = '\0';
        uVar5 = 10;
        local_90 = uVar1;
        uVar1 = strtoul(apcStack_40[1],&local_b0,10);
        if (((*local_b0 != '\0') || (alStack_70[1] == 0)) || (1 < uVar1)) {
          FUN_1400022b0(s_ERR_line__lu_140007028,local_e8 & 0xffffffff,uVar5,param_4);
          local_108 = 2;
          break;
        }
        apcStack_40[2][alStack_70[2]] = '\0';
        uVar5 = 10;
        uVar2 = strtoul(apcStack_40[2],&local_b0,10);
        if (((*local_b0 != '\0') || (alStack_70[2] == 0)) || (1 < uVar2)) {
          FUN_1400022b0(s_ERR_line__lu_140007038,local_e8 & 0xffffffff,uVar5,param_4);
          local_108 = 2;
          break;
        }
        if ((alStack_70[3] != 1) || (*apcStack_40[3] != '-')) {
          if (((ulonglong)alStack_70[3] % 2 != 0) || (0x10000 < (ulonglong)alStack_70[3] / 2)) {
            FUN_1400022b0(s_ERR_line__lu_140007048,local_e8 & 0xffffffff,uVar5,param_4);
            local_108 = 2;
            break;
          }
          local_80 = (ulonglong)alStack_70[3] / 2;
          for (local_d0 = 0; local_d0 < local_80; local_d0 = local_d0 + 1) {
            iVar3 = tohex((uint)(byte)apcStack_40[3][local_d0 * 2]);
            iVar4 = tohex((uint)(byte)apcStack_40[3][local_d0 * 2 + 1]);
            if ((iVar3 < 0) || (iVar4 < 0)) {
              FUN_1400022b0(s_ERR_line__lu_140007058,local_e8 & 0xffffffff,uVar5,param_4);
              local_108 = 2;
              goto LAB_140001ebd;
            }
            *(byte *)((longlong)local_a0 + local_d0) = (byte)(iVar3 << 4) | (byte)iVar4;
          }
        }
        local_bc = (byte)uVar2;
        uVar6 = (ulonglong)local_bc;
        local_b8 = (byte)uVar1;
        pvVar7 = local_a0;
        local_78 = FUN_140001000((byte)local_90,local_b8,local_bc,local_a0,local_80,local_a8);
        if (local_78 == 0) {
          FUN_1400022b0(s_ERR_line__lu_140007068,local_e8 & 0xffffffff,uVar6,pvVar7);
          local_108 = 2;
          break;
        }
        param_4 = (FILE *)__acrt_iob_func(1);
        param_3 = local_78;
        fwrite(local_a8,1,local_78,param_4);
      }
    }
LAB_140001ebd:
    free(_Memory);
    free(local_a8);
    free(local_a0);
  }
  return local_108;
}

// ---- 0x140001F00 FUN_140001f00 (size=634) ----

undefined4 FUN_140001f00(void)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  byte local_58;
  byte local_57 [3];
  int local_54;
  undefined4 local_50;
  undefined4 local_4c;
  char *local_48;
  ulonglong local_40;
  void *local_38;
  ulonglong local_30;
  ulonglong local_28;
  void *local_20;
  size_t local_18;
  longlong local_10 [2];
  
  local_18 = 0;
  local_40 = 0;
  local_20 = FUN_1400016e0(&local_18);
  local_38 = malloc(0x10000);
  local_4c = 0;
  if ((local_20 == (void *)0x0) || (local_38 == (void *)0x0)) {
    free(local_20);
    free(local_38);
    puts(s_ERR_mem_140007078);
    local_4c = 3;
  }
  else {
    for (; local_40 < local_18; local_40 = local_40 + local_10[0]) {
      local_10[0] = 0;
      local_30 = 0;
      local_57[0] = 0;
      local_58 = 0;
      uVar1 = FUN_1400011a0((byte *)((longlong)local_20 + local_40),local_18 - local_40,local_10,
                            local_57,&local_58,local_38,&local_30);
      local_54 = (int)uVar1;
      if (local_54 != 0) {
        local_48 = s_ERR_hdr_140007080;
        if (local_54 == 2) {
          local_48 = s_ERR_type_140007088;
        }
        local_50 = 2;
        if (local_54 == 3) {
          local_48 = s_ERR_trunc_140007098;
          local_50 = 4;
        }
        if (local_54 == 4) {
          local_48 = s_ERR_crc_1400070a8;
          local_50 = 3;
        }
        if (local_54 == 5) {
          local_48 = s_ERR_len_1400070b0;
          local_50 = 5;
        }
        puts(local_48);
        local_4c = local_50;
        break;
      }
      uVar2 = (ulonglong)local_58;
      uVar3 = local_30;
      FUN_1400022b0(s_type__u_flags__u_len__zu_data__1400070b8,(ulonglong)local_57[0],uVar2,local_30
                   );
      if (local_30 == 0) {
        putchar(0x2d);
      }
      else {
        for (local_28 = 0; local_28 < local_30; local_28 = local_28 + 1) {
          FUN_1400022b0(&DAT_1400070d8,(ulonglong)*(byte *)((longlong)local_38 + local_28),uVar2,
                        uVar3);
        }
      }
      putchar(10);
    }
    free(local_20);
    free(local_38);
  }
  return local_4c;
}

// ---- 0x140002180 FUN_140002180 (size=195) ----

undefined4 FUN_140002180(int param_1,longlong param_2,size_t param_3,FILE *param_4)

{
  int iVar1;
  undefined4 uVar2;
  FILE *pFVar3;
  char *_Str1;
  undefined *puVar4;
  
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  if (param_1 == 2) {
    puVar4 = &DAT_1400070e0;
    _Str1 = *(char **)(param_2 + 8);
    iVar1 = strcmp(_Str1,&DAT_1400070e0);
    if (iVar1 == 0) {
      uVar2 = FUN_140001800(_Str1,puVar4,param_3,param_4);
      return uVar2;
    }
  }
  if ((param_1 == 2) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_1400070e4), iVar1 == 0)) {
    uVar2 = FUN_140001f00();
    return uVar2;
  }
  puts(s_ERR_usage_1400070e8);
  return 2;
}

