// ---- 0x140001000 FUN_140001000 (size=518) ----

undefined8 FUN_140001000(char *param_1,int param_2,int param_3,int param_4,int param_5)

{
  char cVar1;
  bool bVar2;
  size_t sVar3;
  undefined8 uVar4;
  longlong lVar5;
  ulonglong local_20;
  
  sVar3 = strlen(param_1);
  if ((sVar3 == 0) || (0xf < sVar3)) {
    uVar4 = 0;
  }
  else {
    for (local_20 = 0; local_20 < sVar3; local_20 = local_20 + 1) {
      cVar1 = param_1[local_20];
      if ((((cVar1 < 'a') || ('z' < cVar1)) && ((cVar1 < 'A' || ('Z' < cVar1)))) &&
         (((cVar1 < '0' || ('9' < cVar1)) && (cVar1 != '_')))) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
      }
      if (!bVar2) {
        return 0;
      }
    }
    if ((param_2 < 0) || (7 < param_2)) {
      uVar4 = 0;
    }
    else if ((param_3 < 1) || (1000 < param_3)) {
      uVar4 = 0;
    }
    else if ((param_4 < 0) || (1000 < param_4)) {
      uVar4 = 0;
    }
    else if ((param_5 < 1) || (1000 < param_5)) {
      uVar4 = 0;
    }
    else if (DAT_140007720 < 0x20) {
      lVar5 = (longlong)DAT_140007720 * 0x30;
      memset(&DAT_140007120 + lVar5,0,0x30);
      memcpy(&DAT_140007120 + lVar5,param_1,sVar3 + 1);
      *(int *)(&DAT_140007130 + lVar5) = param_2;
      *(int *)(&DAT_140007134 + lVar5) = param_3;
      *(int *)(&DAT_140007138 + lVar5) = param_4;
      *(int *)(&DAT_14000713c + lVar5) = param_5;
      *(undefined8 *)(&DAT_140007148 + lVar5) = 0;
      DAT_140007720 = DAT_140007720 + 1;
      uVar4 = 1;
    }
    else {
      uVar4 = 0xffffffff;
    }
  }
  return uVar4;
}

// ---- 0x140001210 FUN_140001210 (size=887) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001210(undefined8 param_1,undefined8 param_2,ulonglong param_3,undefined8 param_4)

{
  uint uVar1;
  longlong *plVar2;
  undefined1 *puVar3;
  longlong lVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined1 *puVar7;
  int local_68;
  int local_64;
  int local_60;
  undefined1 local_48 [16];
  int local_38;
  undefined1 local_30 [32];
  
  DAT_1400097a0 = FUN_1400021f0();
  if (DAT_1400097a0 == (undefined8 *)0x0) {
    uVar5 = 0;
  }
  else {
    for (local_64 = 0; local_64 < 8; local_64 = local_64 + 1) {
      *(undefined4 *)(&DAT_140007f24 + (longlong)local_64 * 4) = 0;
      *(undefined4 *)(&DAT_140007f44 + (longlong)local_64 * 4) = 0;
      *(undefined4 *)(&DAT_140007f64 + (longlong)local_64 * 4) = 0;
    }
    DAT_140009788 = 0;
    DAT_140009790 = 0;
    DAT_140009798 = 0;
    for (local_68 = 0; local_68 < DAT_140007720; local_68 = local_68 + 1) {
      plVar2 = FUN_140002240(0x140001a80,(longlong)local_68);
      *(longlong **)(&DAT_140007148 + (longlong)local_68 * 0x30) = plVar2;
      if (*(longlong *)(&DAT_140007148 + (longlong)local_68 * 0x30) == 0) {
        return 0;
      }
      FUN_140001590(*(int *)(&DAT_140007130 + (longlong)local_68 * 0x30),local_68);
    }
    local_60 = DAT_140007720;
    while (0 < local_60) {
      while ((0 < DAT_140009788 && (_DAT_140007f88 <= DAT_140009790))) {
        puVar3 = FUN_140001890(local_30);
        puVar7 = local_48;
        for (lVar6 = 0x18; lVar6 != 0; lVar6 = lVar6 + -1) {
          *puVar7 = *puVar3;
          puVar3 = puVar3 + 1;
          puVar7 = puVar7 + 1;
        }
        FUN_140001590(*(int *)(&DAT_140007130 + (longlong)local_38 * 0x30),local_38);
      }
      local_64 = -1;
      for (local_68 = 7; -1 < local_68; local_68 = local_68 + -1) {
        if (0 < *(int *)(&DAT_140007f64 + (longlong)local_68 * 4)) {
          local_64 = local_68;
          break;
        }
      }
      if (local_64 < 0) {
        if (DAT_140009788 == 0) break;
        DAT_140009790 = _DAT_140007f88;
      }
      else {
        uVar1 = FUN_140001620(local_64);
        lVar4 = (longlong)(int)uVar1 * 0x30;
        *(undefined4 *)(&DAT_140007144 + lVar4) = 0;
        FUN_1400022e0(*(undefined8 **)(&DAT_140007148 + lVar4));
        lVar6 = DAT_140009798;
        if (*(int *)(&DAT_140007140 + lVar4) == 0) {
          if (*(int *)(&DAT_140007144 + lVar4) == 0) {
            FUN_140001590(*(int *)(&DAT_140007130 + lVar4),uVar1);
          }
          else {
            DAT_140009798 = DAT_140009798 + 1;
            param_3 = (ulonglong)uVar1;
            FUN_140001730(DAT_140009790 + (longlong)*(int *)(&DAT_14000713c + lVar4),lVar6,uVar1);
          }
        }
        else {
          param_3 = DAT_140009790;
          FUN_140001bd0(s_done__s__llu_140007010,&DAT_140007120 + lVar4,DAT_140009790,param_4);
          local_60 = local_60 + -1;
        }
        DAT_140009790 = DAT_140009790 + 1;
      }
    }
    FUN_140001bd0(s_ticks__llu_140007020,DAT_140009790,param_3,param_4);
    for (local_68 = 0; local_68 < DAT_140007720; local_68 = local_68 + 1) {
      FUN_140002310(*(longlong **)(&DAT_140007148 + (longlong)local_68 * 0x30));
      *(undefined8 *)(&DAT_140007148 + (longlong)local_68 * 0x30) = 0;
    }
    uVar5 = 1;
  }
  return uVar5;
}

// ---- 0x140001590 FUN_140001590 (size=134) ----

void FUN_140001590(int param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = *(int *)(&DAT_140007f44 + (longlong)param_1 * 4);
  *(undefined4 *)(&DAT_140007724 + (longlong)iVar1 * 4 + (longlong)param_1 * 0x100) = param_2;
  iVar1 = iVar1 + 1;
  uVar2 = iVar1 >> 0x1f & 0x3f;
  *(uint *)(&DAT_140007f44 + (longlong)param_1 * 4) = (iVar1 + uVar2 & 0x3f) - uVar2;
  *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) =
       *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) + 1;
  return;
}

// ---- 0x140001620 FUN_140001620 (size=134) ----

undefined4 FUN_140001620(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = *(undefined4 *)
           (&DAT_140007724 +
           (longlong)*(int *)(&DAT_140007f24 + (longlong)param_1 * 4) * 4 +
           (longlong)param_1 * 0x100);
  iVar2 = *(int *)(&DAT_140007f24 + (longlong)param_1 * 4) + 1;
  uVar3 = iVar2 >> 0x1f & 0x3f;
  *(uint *)(&DAT_140007f24 + (longlong)param_1 * 4) = (iVar2 + uVar3 & 0x3f) - uVar3;
  *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) =
       *(int *)(&DAT_140007f64 + (longlong)param_1 * 4) + -1;
  return uVar1;
}

// ---- 0x1400016B0 FUN_1400016b0 (size=118) ----

bool FUN_1400016b0(ulonglong *param_1,ulonglong *param_2)

{
  bool bVar1;
  
  if (*param_1 == *param_2) {
    bVar1 = param_2[1] <= param_1[1];
  }
  else {
    bVar1 = *param_2 <= *param_1;
  }
  return !bVar1;
}

// ---- 0x140001730 FUN_140001730 (size=340) ----

void FUN_140001730(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  bool bVar1;
  int iVar2;
  undefined7 extraout_var;
  longlong lVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  int local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined4 local_40;
  undefined1 local_38 [40];
  
  local_58 = DAT_140009788;
  local_50 = param_1;
  local_48 = param_2;
  local_40 = param_3;
  puVar4 = &local_50;
  puVar5 = &DAT_140007f88 + (longlong)DAT_140009788 * 0x18;
  DAT_140009788 = DAT_140009788 + 1;
  for (lVar3 = 0x18; lVar3 != 0; lVar3 = lVar3 + -1) {
    *puVar5 = *(undefined1 *)puVar4;
    puVar4 = (undefined8 *)((longlong)puVar4 + 1);
    puVar5 = puVar5 + 1;
  }
  while( true ) {
    if (local_58 < 1) {
      return;
    }
    iVar2 = (local_58 + -1) / 2;
    bVar1 = FUN_1400016b0((ulonglong *)(&DAT_140007f88 + (longlong)local_58 * 0x18),
                          (ulonglong *)(&DAT_140007f88 + (longlong)iVar2 * 0x18));
    if ((int)CONCAT71(extraout_var,bVar1) == 0) break;
    puVar5 = &DAT_140007f88 + (longlong)local_58 * 0x18;
    puVar6 = local_38;
    for (lVar3 = 0x18; lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    puVar5 = &DAT_140007f88 + (longlong)iVar2 * 0x18;
    puVar6 = &DAT_140007f88 + (longlong)local_58 * 0x18;
    for (lVar3 = 0x18; lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
    puVar5 = local_38;
    puVar6 = &DAT_140007f88 + (longlong)iVar2 * 0x18;
    for (lVar3 = 0x18; local_58 = iVar2, lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar6 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar6 = puVar6 + 1;
    }
  }
  return;
}

// ---- 0x140001890 FUN_140001890 (size=486) ----

undefined1 * FUN_140001890(undefined1 *param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  int local_68;
  int local_64;
  undefined1 local_50 [24];
  undefined1 local_38 [40];
  
  puVar6 = &DAT_140007f88;
  puVar7 = local_38;
  for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  iVar4 = DAT_140009788 + -1;
  puVar6 = &DAT_140007f88 + (longlong)iVar4 * 0x18;
  puVar7 = &DAT_140007f88;
  DAT_140009788 = iVar4;
  for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  local_64 = 0;
  while( true ) {
    iVar1 = local_64 * 2 + 1;
    iVar2 = local_64 * 2 + 2;
    local_68 = local_64;
    if (iVar1 < iVar4) {
      bVar3 = FUN_1400016b0((ulonglong *)(&DAT_140007f88 + (longlong)iVar1 * 0x18),
                            (ulonglong *)(&DAT_140007f88 + (longlong)local_64 * 0x18));
      if ((int)CONCAT71(extraout_var,bVar3) != 0) {
        local_68 = iVar1;
      }
    }
    if (iVar2 < iVar4) {
      bVar3 = FUN_1400016b0((ulonglong *)(&DAT_140007f88 + (longlong)iVar2 * 0x18),
                            (ulonglong *)(&DAT_140007f88 + (longlong)local_68 * 0x18));
      if ((int)CONCAT71(extraout_var_00,bVar3) != 0) {
        local_68 = iVar2;
      }
    }
    if (local_68 == local_64) break;
    puVar6 = &DAT_140007f88 + (longlong)local_64 * 0x18;
    puVar7 = local_50;
    for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    puVar6 = &DAT_140007f88 + (longlong)local_68 * 0x18;
    puVar7 = &DAT_140007f88 + (longlong)local_64 * 0x18;
    for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    puVar6 = local_50;
    puVar7 = &DAT_140007f88 + (longlong)local_68 * 0x18;
    for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    local_64 = local_68;
  }
  puVar6 = local_38;
  puVar7 = param_1;
  for (lVar5 = 0x18; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar7 = *puVar6;
    puVar6 = puVar6 + 1;
    puVar7 = puVar7 + 1;
  }
  return param_1;
}

// ---- 0x140001A80 FUN_140001a80 (size=234) ----

void FUN_140001a80(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  longlong lVar2;
  uint local_28;
  
  lVar2 = (longlong)param_1 * 0x30;
  for (local_28 = 0; (int)local_28 < *(int *)(&DAT_140007134 + lVar2); local_28 = local_28 + 1) {
    iVar1 = *(int *)(&DAT_140007134 + lVar2);
    FUN_140001bd0(s_run__s__d_140007000,&DAT_140007120 + lVar2,(ulonglong)local_28,param_4);
    if (local_28 + 1 == iVar1) {
      *(undefined4 *)(&DAT_140007140 + lVar2) = 1;
    }
    else if ((0 < *(int *)(&DAT_140007138 + lVar2)) &&
            ((int)(local_28 + 1) % *(int *)(&DAT_140007138 + lVar2) == 0)) {
      *(undefined4 *)(&DAT_140007144 + lVar2) = 1;
    }
    FUN_1400022e0(DAT_1400097a0);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001C30 FUN_140001c30 (size=274) ----

void * FUN_140001c30(size_t *param_1)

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

// ---- 0x140001D50 FUN_140001d50 (size=142) ----

undefined8 FUN_140001d50(char *param_1,long *param_2)

{
  long lVar1;
  undefined8 uVar2;
  char *local_10 [2];
  
  local_10[0] = (char *)0x0;
  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar2 = 0;
  }
  else {
    lVar1 = strtol(param_1,local_10,10);
    if ((local_10[0] == param_1) ||
       (((*local_10[0] != '\0' || (lVar1 < -0x7fffffff)) || (0x7fffffff < lVar1)))) {
      uVar2 = 0;
    }
    else {
      *param_2 = lVar1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140001DF0 FUN_140001df0 (size=1009) ----

undefined4 FUN_140001df0(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  size_t sVar1;
  int iVar2;
  void *_Memory;
  undefined8 uVar3;
  size_t *_Str;
  size_t *psVar4;
  size_t *local_a8;
  uint local_a0;
  undefined4 local_9c;
  ulonglong local_98;
  ulonglong local_80;
  size_t local_70;
  int local_68;
  uint local_64;
  uint local_60;
  uint local_5c;
  size_t local_58;
  char *apcStack_48 [9];
  
  local_70 = 0;
  local_98 = 0;
  psVar4 = &local_70;
  _Memory = FUN_140001c30(psVar4);
  local_a0 = 0;
  local_9c = 0;
  if (_Memory == (void *)0x0) {
    puts(s_ERR_mem_140007030);
    local_9c = 3;
  }
  else {
    do {
      do {
        if (local_70 <= local_98) {
          uVar3 = FUN_140001210(psVar4,param_2,param_3,param_4);
          if ((int)uVar3 == 0) {
            puts(s_ERR_mem_140007080);
            local_9c = 3;
          }
          goto LAB_1400021ca;
        }
        local_80 = 0;
        local_a0 = local_a0 + 1;
        _Str = (size_t *)((longlong)_Memory + local_98);
        for (; (local_98 < local_70 && (*(char *)((longlong)_Memory + local_98) != '\n'));
            local_98 = local_98 + 1) {
        }
        if (local_98 < local_70) {
          *(undefined1 *)((longlong)_Memory + local_98) = 0;
          local_98 = local_98 + 1;
        }
        psVar4 = _Str;
        local_58 = strlen((char *)_Str);
        local_a8 = _Str;
        if ((local_58 != 0) &&
           (psVar4 = (size_t *)((longlong)_Str + local_58), *(char *)((longlong)psVar4 + -1) == '\r'
           )) {
          psVar4 = (size_t *)((longlong)_Str + local_58);
          *(undefined1 *)((longlong)psVar4 + -1) = 0;
        }
        for (; ((char)*local_a8 == ' ' || ((char)*local_a8 == '\t'));
            local_a8 = (size_t *)((longlong)local_a8 + 1)) {
        }
      } while (((char)*local_a8 == '\0') || (sVar1 = *local_a8, local_a8 = _Str, (char)sVar1 == '#')
              );
      while (((char)*local_a8 != '\0' && (local_80 < 8))) {
        for (; ((char)*local_a8 == ' ' || ((char)*local_a8 == '\t'));
            local_a8 = (size_t *)((longlong)local_a8 + 1)) {
        }
        if ((char)*local_a8 == '\0') break;
        apcStack_48[local_80] = (char *)local_a8;
        local_80 = local_80 + 1;
        for (; (((char)*local_a8 != '\0' && ((char)*local_a8 != ' ')) && ((char)*local_a8 != '\t'));
            local_a8 = (size_t *)((longlong)local_a8 + 1)) {
        }
        if ((char)*local_a8 != '\0') {
          *(undefined1 *)local_a8 = 0;
          local_a8 = (size_t *)((longlong)local_a8 + 1);
        }
      }
      if ((local_80 != 6) || (iVar2 = strcmp(apcStack_48[0],&DAT_140007038), iVar2 != 0)) {
        FUN_140001bd0(s_ERR_task__d_140007040,(ulonglong)local_a0,param_3,param_4);
        local_9c = 2;
        goto LAB_1400021ca;
      }
      uVar3 = FUN_140001d50(apcStack_48[2],(long *)&local_5c);
      if (((((int)uVar3 == 0) ||
           (uVar3 = FUN_140001d50(apcStack_48[3],(long *)&local_60), (int)uVar3 == 0)) ||
          (uVar3 = FUN_140001d50(apcStack_48[4],(long *)&local_64), (int)uVar3 == 0)) ||
         (uVar3 = FUN_140001d50(apcStack_48[5],&local_68), (int)uVar3 == 0)) {
        FUN_140001bd0(s_ERR_task__d_140007050,(ulonglong)local_a0,param_3,param_4);
        local_9c = 2;
        goto LAB_1400021ca;
      }
      param_4 = (ulonglong)local_64;
      param_3 = (ulonglong)local_60;
      param_2 = (ulonglong)local_5c;
      psVar4 = (size_t *)apcStack_48[1];
      uVar3 = FUN_140001000(apcStack_48[1],local_5c,local_60,local_64,local_68);
      if ((int)uVar3 == 0) {
        FUN_140001bd0(s_ERR_task__d_140007060,(ulonglong)local_a0,param_3,param_4);
        local_9c = 2;
        goto LAB_1400021ca;
      }
    } while (-1 < (int)uVar3);
    FUN_140001bd0(s_ERR_task__d_140007070,(ulonglong)local_a0,param_3,param_4);
    local_9c = 2;
LAB_1400021ca:
    free(_Memory);
  }
  return local_9c;
}

// ---- 0x1400021F0 FUN_1400021f0 (size=65) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_1400021f0(void)

{
  if (DAT_1400097a8 == (LPVOID)0x0) {
    DAT_1400097a8 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_1400097a8 == (LPVOID)0x0) {
      return (undefined8 *)0x0;
    }
    _DAT_1400097c0 = 1;
  }
  return &DAT_1400097a8;
}

// ---- 0x140002240 FUN_140002240 (size=149) ----

longlong * FUN_140002240(longlong param_1,longlong param_2)

{
  longlong *lpParameter;
  LPVOID pvVar1;
  
  lpParameter = (longlong *)malloc(0x20);
  if (lpParameter == (longlong *)0x0) {
    lpParameter = (longlong *)0x0;
  }
  else {
    lpParameter[1] = param_1;
    lpParameter[2] = param_2;
    *(undefined4 *)(lpParameter + 3) = 0;
    pvVar1 = CreateFiber(0x10000,FUN_140002360,lpParameter);
    *lpParameter = (longlong)pvVar1;
    if (*lpParameter == 0) {
      free(lpParameter);
      lpParameter = (longlong *)0x0;
    }
  }
  return lpParameter;
}

// ---- 0x1400022E0 FUN_1400022e0 (size=29) ----

void FUN_1400022e0(undefined8 *param_1)

{
  SwitchToFiber((LPVOID)*param_1);
  return;
}

// ---- 0x140002310 FUN_140002310 (size=71) ----

void FUN_140002310(longlong *param_1)

{
  if ((param_1 != (longlong *)0x0) && ((int)param_1[3] == 0)) {
    if (*param_1 != 0) {
      DeleteFiber((LPVOID)*param_1);
    }
    free(param_1);
  }
  return;
}

// ---- 0x140002360 FUN_140002360 (size=53) ----

void FUN_140002360(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_1400097a8);
  } while( true );
}

