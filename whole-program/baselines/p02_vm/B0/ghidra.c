// ---- 0x140001000 FUN_140001000 (size=2679) ----

undefined8 FUN_140001000(longlong param_1,ulonglong param_2,undefined *param_3,undefined8 param_4)

{
  char cVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  bool bVar5;
  uint local_a48;
  ulonglong local_a40;
  uint local_a38;
  ulonglong local_a20;
  int local_a18;
  uint local_a08;
  uint local_a04;
  ulonglong local_9e8;
  ulonglong local_9e0;
  ulonglong auStack_988 [16];
  ulonglong auStack_908 [256];
  uint auStack_108 [66];
  
  local_a48 = 0;
  local_a38 = 0;
  local_a40 = 0;
  for (local_a18 = 0; local_a18 < 0x10; local_a18 = local_a18 + 1) {
    auStack_988[local_a18] = 0;
  }
  do {
    if (param_2 <= local_a40) {
      return 1;
    }
    cVar1 = *(char *)(param_1 + local_a40);
    uVar4 = local_a40 + 1;
    switch(cVar1) {
    case '\0':
      return 0;
    case '\x01':
      if (param_2 < local_a40 + 2) {
        return 1;
      }
      if (0xff < local_a48) {
        return 2;
      }
      auStack_908[local_a48] = (ulonglong)*(byte *)(param_1 + uVar4);
      local_a48 = local_a48 + 1;
      local_a40 = local_a40 + 2;
      break;
    case '\x02':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      if (0xff < local_a48) {
        return 2;
      }
      auStack_908[local_a48] =
           (ulonglong)
           CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      local_a48 = local_a48 + 1;
      local_a40 = local_a40 + 3;
      break;
    case '\x03':
      if ((local_a48 == 0) || (0xff < local_a48)) {
        return 2;
      }
      auStack_908[local_a48] = auStack_908[local_a48 - 1];
      local_a48 = local_a48 + 1;
      local_a40 = uVar4;
      break;
    case '\x04':
      if (local_a48 == 0) {
        return 2;
      }
      local_a48 = local_a48 - 1;
      local_a40 = uVar4;
      break;
    case '\x05':
    case '\x06':
    case '\a':
    case '\b':
    case '\t':
    case '\v':
    case '\f':
    case '\r':
    case '\x0e':
    case '\x0f':
    case '\x11':
    case '\x12':
      if (local_a48 < 2) {
        return 2;
      }
      local_a20 = auStack_908[local_a48 - 1];
      local_9e0 = auStack_908[local_a48 - 2];
      switch(cVar1) {
      case '\x05':
        local_a20 = local_9e0 + local_a20;
        break;
      case '\x06':
        local_a20 = local_9e0 - local_a20;
        break;
      case '\a':
        local_a20 = local_9e0 * local_a20;
        break;
      case '\b':
        if (local_a20 == 0) {
          return 3;
        }
        local_a20 = local_9e0 / local_a20;
        break;
      case '\t':
        if (local_a20 == 0) {
          return 3;
        }
        local_a20 = local_9e0 % local_a20;
        break;
      default:
        local_a04 = (uint)(local_9e0 == local_a20);
        local_a20 = (ulonglong)(int)local_a04;
        break;
      case '\v':
        local_a20 = local_9e0 & local_a20;
        break;
      case '\f':
        local_a20 = local_9e0 | local_a20;
        break;
      case '\r':
        local_a20 = local_9e0 ^ local_a20;
        break;
      case '\x0e':
        if (local_a20 < 0x40) {
          local_9e8 = local_9e0 << ((byte)local_a20 & 0x3f);
        }
        else {
          local_9e8 = 0;
        }
        local_a20 = local_9e8;
        break;
      case '\x0f':
        if (local_a20 < 0x40) {
          local_9e0 = local_9e0 >> ((byte)local_a20 & 0x3f);
        }
        else {
          local_9e0 = 0;
        }
        local_a20 = local_9e0;
        break;
      case '\x11':
        local_a08 = (uint)(local_9e0 < local_a20);
        local_a20 = (ulonglong)(int)local_a08;
      }
      auStack_908[local_a48 - 2] = local_a20;
      local_a48 = local_a48 - 1;
      local_a40 = uVar4;
      break;
    case '\n':
      if (local_a48 == 0) {
        return 2;
      }
      auStack_908[local_a48 - 1] = -auStack_908[local_a48 - 1];
      local_a40 = uVar4;
      break;
    case '\x10':
      if (local_a48 == 0) {
        return 2;
      }
      auStack_908[local_a48 - 1] = ~auStack_908[local_a48 - 1];
      local_a40 = uVar4;
      break;
    case '\x13':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      local_a40 = (ulonglong)
                  CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      if (param_2 < local_a40) {
        return 1;
      }
      break;
    case '\x14':
    case '\x15':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      uVar4 = (ulonglong)
              CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      if (local_a48 == 0) {
        return 2;
      }
      local_a48 = local_a48 - 1;
      if (cVar1 == '\x14') {
        bVar5 = auStack_908[local_a48] != 0;
      }
      else {
        bVar5 = auStack_908[local_a48] == 0;
      }
      local_a40 = local_a40 + 3;
      if ((!bVar5) && (local_a40 = uVar4, param_2 < uVar4)) {
        return 1;
      }
      break;
    case '\x16':
      if (param_2 < local_a40 + 2) {
        return 1;
      }
      if (0xf < *(byte *)(param_1 + uVar4)) {
        return 5;
      }
      if (0xff < local_a48) {
        return 2;
      }
      auStack_908[local_a48] = auStack_988[(uint)*(byte *)(param_1 + uVar4)];
      local_a48 = local_a48 + 1;
      local_a40 = local_a40 + 2;
      break;
    case '\x17':
      if (param_2 < local_a40 + 2) {
        return 1;
      }
      if (0xf < *(byte *)(param_1 + uVar4)) {
        return 5;
      }
      if (local_a48 == 0) {
        return 2;
      }
      local_a48 = local_a48 - 1;
      auStack_988[(uint)*(byte *)(param_1 + uVar4)] = auStack_908[local_a48];
      local_a40 = local_a40 + 2;
      break;
    case '\x18':
      if (local_a48 == 0) {
        return 2;
      }
      if (param_3 != (undefined *)0x0) {
        (*(code *)param_3)(param_4);
      }
      local_a48 = local_a48 - 1;
      local_a40 = uVar4;
      break;
    case '\x19':
      if (param_2 < local_a40 + 3) {
        return 1;
      }
      uVar4 = (ulonglong)
              CONCAT11(*(undefined1 *)(param_1 + uVar4 + 1),*(undefined1 *)(param_1 + uVar4));
      local_a40._0_4_ = (int)local_a40 + 3;
      if (param_2 < uVar4) {
        return 1;
      }
      if (0x3f < local_a38) {
        return 4;
      }
      auStack_108[local_a38] = (uint)local_a40;
      local_a38 = local_a38 + 1;
      local_a40 = uVar4;
      break;
    case '\x1a':
      if (local_a38 == 0) {
        return 4;
      }
      local_a38 = local_a38 - 1;
      local_a40 = (ulonglong)auStack_108[local_a38];
      break;
    case '\x1b':
      if (local_a48 < 2) {
        return 2;
      }
      uVar2 = auStack_908[local_a48 - 1];
      auStack_908[local_a48 - 1] = auStack_908[local_a48 - 2];
      auStack_908[local_a48 - 2] = uVar2;
      local_a40 = uVar4;
      break;
    case '\x1c':
      if ((local_a48 < 2) || (0xff < local_a48)) {
        return 2;
      }
      auStack_908[local_a48] = auStack_908[local_a48 - 2];
      local_a48 = local_a48 + 1;
      local_a40 = uVar4;
      break;
    case '\x1d':
      if (local_a48 < 3) {
        return 2;
      }
      uVar2 = auStack_908[local_a48 - 3];
      uVar3 = auStack_908[local_a48 - 1];
      auStack_908[local_a48 - 3] = auStack_908[local_a48 - 2];
      auStack_908[local_a48 - 2] = uVar3;
      auStack_908[local_a48 - 1] = uVar2;
      local_a40 = uVar4;
      break;
    default:
      return 6;
    }
  } while( true );
}

// ---- 0x140001B30 FUN_140001b30 (size=2125) ----

uint FUN_140001b30(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4,
                  int *param_5,undefined4 *param_6)

{
  undefined1 uVar1;
  int iVar2;
  undefined8 uVar3;
  size_t sVar4;
  uint local_c08;
  int local_c04;
  int local_c00;
  byte *local_bf8;
  int local_bec;
  int local_be8;
  int local_be4;
  ulonglong local_be0;
  uint local_bd8 [2];
  ulonglong local_bd0;
  byte *local_bc8;
  longlong local_bc0;
  ulonglong local_bb8;
  ulonglong local_bb0;
  int local_ba8;
  int local_ba4;
  char *local_ba0;
  ulonglong local_b98;
  byte *local_b90;
  char local_b88 [256];
  char local_a88 [24];
  uint auStack_a70 [668];
  
  local_bec = 0;
  *param_5 = 0;
  *param_6 = 0;
  local_be8 = 0;
LAB_140001b83:
  if (1 < local_be8) {
    return local_c08;
  }
  local_bd0 = 0;
  local_c04 = 0;
  local_c08 = 0;
LAB_140001ba7:
  do {
    if (param_2 <= local_bd0) break;
    local_bb8 = 0;
    local_c00 = -1;
    local_be0 = 0;
    local_bd8[0] = 0;
    local_bc0 = 0;
    local_c04 = local_c04 + 1;
    for (; (local_bd0 < param_2 && (*(char *)(param_1 + local_bd0) != '\n'));
        local_bd0 = local_bd0 + 1) {
      if (0xff < local_bb8 + 1) {
        *param_5 = local_c04;
        return 0;
      }
      local_b88[local_bb8] = *(char *)(param_1 + local_bd0);
      local_bb8 = local_bb8 + 1;
    }
    if (local_bd0 < param_2) {
      local_bd0 = local_bd0 + 1;
    }
    local_b88[local_bb8] = '\0';
    for (local_bb0 = 0; local_bb0 < local_bb8; local_bb0 = local_bb0 + 1) {
      if ((local_b88[local_bb0] == ';') || (local_b88[local_bb0] == '#')) {
        local_b88[local_bb0] = '\0';
        break;
      }
    }
    local_bf8 = (byte *)FUN_1400025b0(local_b88);
    if (*local_bf8 != 0) {
      local_ba0 = strchr((char *)local_bf8,0x3a);
      if (local_ba0 != (char *)0x0) {
        *local_ba0 = '\0';
        uVar3 = FUN_140002390(local_bf8);
        if (((int)uVar3 == 0) || (sVar4 = strlen((char *)local_bf8), 0x17 < sVar4)) {
          *param_5 = local_c04;
          return 0;
        }
        if (local_be8 == 0) {
          if (0x5f < local_bec) {
            *param_5 = local_c04;
            return 0;
          }
          strcpy(local_a88 + (longlong)local_bec * 0x1c,(char *)local_bf8);
          auStack_a70[(longlong)local_bec * 7] = local_c08;
          local_bec = local_bec + 1;
        }
        local_bf8 = (byte *)FUN_1400025b0(local_ba0 + 1);
        if (*local_bf8 == 0) goto LAB_140001ba7;
      }
      local_b90 = local_bf8;
      for (; ((*local_bf8 != 0 && (*local_bf8 != 0x20)) && (*local_bf8 != 9));
          local_bf8 = local_bf8 + 1) {
      }
      if (*local_bf8 == 0) {
        local_bc8 = local_bf8;
      }
      else {
        *local_bf8 = 0;
        local_bc8 = (byte *)FUN_1400025b0((char *)(local_bf8 + 1));
      }
      if (*local_bc8 == 0) {
        local_bc8 = (byte *)0x0;
      }
      for (local_be4 = 0; local_be4 < 0x1e; local_be4 = local_be4 + 1) {
        iVar2 = strcmp((char *)local_b90,(&PTR_DAT_140005270)[(longlong)local_be4 * 2]);
        if (iVar2 == 0) {
          local_c00 = local_be4;
          break;
        }
      }
      if (local_c00 < 0) {
        *param_5 = local_c04;
        return 0;
      }
      iVar2 = *(int *)(&DAT_14000527c + (longlong)local_c00 * 0x10);
      if (iVar2 == 0) {
        if (local_bc8 != (byte *)0x0) {
          *param_5 = local_c04;
          return 0;
        }
        local_bc0 = 1;
      }
      else if ((iVar2 == 1) || (iVar2 == 2)) {
        if ((local_bc8 == (byte *)0x0) ||
           (uVar3 = FUN_140002470((char *)local_bc8,&local_be0), (int)uVar3 == 0)) {
          *param_5 = local_c04;
          return 0;
        }
        if ((*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 1) ||
           (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 2)) {
          local_b98 = 0xffff;
        }
        else if (iVar2 == 1) {
          local_b98 = 0xf;
        }
        else {
          local_b98 = 0xffff;
        }
        if (local_b98 < local_be0) {
          *param_5 = local_c04;
          return 0;
        }
        if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 1) {
          if (local_be0 < 0x100) {
            local_ba8 = 2;
          }
          else {
            local_ba8 = 3;
          }
          local_bc0 = (longlong)local_ba8;
        }
        else if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 2) {
          local_bc0 = 3;
        }
        else {
          if (iVar2 == 1) {
            local_ba4 = 2;
          }
          else {
            local_ba4 = 3;
          }
          local_bc0 = (longlong)local_ba4;
        }
      }
      else {
        if ((local_bc8 == (byte *)0x0) || (uVar3 = FUN_140002390(local_bc8), (int)uVar3 == 0)) {
          *param_5 = local_c04;
          return 0;
        }
        if (local_be8 == 1) {
          uVar3 = FUN_140002520((longlong)local_a88,local_bec,(char *)local_bc8,local_bd8);
          if ((int)uVar3 == 0) {
            *param_5 = local_c04;
            return 0;
          }
          if (0xffff < local_bd8[0]) {
            *param_5 = local_c04;
            return 0;
          }
        }
        local_bc0 = 3;
      }
      if (local_be8 == 1) {
        if (param_4 < (ulonglong)local_c08 + local_bc0) {
          *param_6 = 1;
          *param_5 = local_c04;
          return 0;
        }
        *(undefined *)(param_3 + (ulonglong)local_c08) =
             (&DAT_140005278)[(longlong)local_c00 * 0x10];
        uVar1 = (undefined1)(local_be0 >> 8);
        if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 1) {
          if (local_bc0 == 2) {
            *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
          }
          else {
            *(undefined1 *)(param_3 + (ulonglong)local_c08) = 2;
            *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
            *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 2)) = uVar1;
          }
        }
        else if (*(int *)(&DAT_140005278 + (longlong)local_c00 * 0x10) == 2) {
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 2)) = uVar1;
        }
        else if (iVar2 == 1) {
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
        }
        else if (iVar2 == 2) {
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 1)) = (undefined1)local_be0;
          *(undefined1 *)(param_3 + (ulonglong)(local_c08 + 2)) = uVar1;
        }
        else {
          *(char *)(param_3 + (ulonglong)(local_c08 + 1)) = (char)local_bd8[0];
          *(char *)(param_3 + (ulonglong)(local_c08 + 2)) = (char)(local_bd8[0] >> 8);
        }
      }
      local_c08 = local_c08 + (int)local_bc0;
      if (0xffff < local_c08) {
        *param_5 = local_c04;
        return 0;
      }
    }
  } while( true );
  local_be8 = local_be8 + 1;
  goto LAB_140001b83;
}

// ---- 0x140002390 FUN_140002390 (size=213) ----

undefined8 FUN_140002390(byte *param_1)

{
  int iVar1;
  undefined8 uVar2;
  longlong local_18;
  
  if (*param_1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = isalpha((uint)*param_1);
    if ((iVar1 == 0) && (*param_1 != 0x5f)) {
      uVar2 = 0;
    }
    else {
      for (local_18 = 1; param_1[local_18] != 0; local_18 = local_18 + 1) {
        iVar1 = isalnum((uint)param_1[local_18]);
        if ((iVar1 == 0) && (param_1[local_18] != 0x5f)) {
          return 0;
        }
      }
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140002470 FUN_140002470 (size=170) ----

undefined8 FUN_140002470(char *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  char *local_18 [3];
  
  local_18[0] = (char *)0x0;
  if (((*param_1 == '\0') || (*param_1 == '-')) || (*param_1 == '+')) {
    uVar1 = 0;
  }
  else {
    uVar1 = strtoull(param_1,local_18,0);
    if ((local_18[0] == param_1) || (*local_18[0] != '\0')) {
      uVar1 = 0;
    }
    else {
      *param_2 = uVar1;
      uVar1 = 1;
    }
  }
  return uVar1;
}

// ---- 0x140002520 FUN_140002520 (size=131) ----

undefined8 FUN_140002520(longlong param_1,int param_2,char *param_3,undefined4 *param_4)

{
  int iVar1;
  int local_18;
  
  local_18 = 0;
  while( true ) {
    if (param_2 <= local_18) {
      return 0;
    }
    iVar1 = strcmp((char *)(param_1 + (longlong)local_18 * 0x1c),param_3);
    if (iVar1 == 0) break;
    local_18 = local_18 + 1;
  }
  *param_4 = *(undefined4 *)(param_1 + 0x18 + (longlong)local_18 * 0x1c);
  return 1;
}

// ---- 0x1400025B0 FUN_1400025b0 (size=239) ----

char * FUN_1400025b0(char *param_1)

{
  size_t sVar1;
  char *local_res8;
  char *local_18;
  
  for (local_res8 = param_1;
      (((*local_res8 == ' ' || (*local_res8 == '\t')) || (*local_res8 == '\r')) ||
      (*local_res8 == '\n')); local_res8 = local_res8 + 1) {
  }
  sVar1 = strlen(local_res8);
  for (local_18 = local_res8 + sVar1;
      (local_res8 < local_18 &&
      (((local_18[-1] == ' ' || (local_18[-1] == '\t')) ||
       ((local_18[-1] == '\r' || (local_18[-1] == '\n')))))); local_18 = local_18 + -1) {
  }
  *local_18 = '\0';
  return local_res8;
}

// ---- 0x1400026A0 FUN_1400026a0 (size=274) ----

void * FUN_1400026a0(size_t *param_1)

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

// ---- 0x1400027C0 FUN_1400027c0 (size=37) ----

void FUN_1400027c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  FUN_140002bc0(s__llu_1400070a0,param_2,param_3,param_4);
  return;
}

// ---- 0x1400027F0 FUN_1400027f0 (size=875) ----

undefined4 FUN_1400027f0(int param_1,longlong param_2)

{
  int iVar1;
  uint uVar2;
  FILE *pFVar3;
  void *pvVar4;
  undefined4 extraout_var;
  undefined8 uVar5;
  undefined4 local_58;
  int local_50;
  uint local_4c;
  char *local_48;
  int local_40;
  void *local_38;
  void *local_30;
  void *local_28;
  size_t local_20;
  size_t local_18;
  size_t local_10 [2];
  
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  if ((param_1 == 2) && (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_1400070a8), iVar1 == 0)) {
    local_20 = 0;
    local_38 = FUN_1400026a0(&local_20);
    local_4c = 0;
    local_50 = 0;
    if (local_38 == (void *)0x0) {
      puts(s_ERR_mem_1400070b0);
      return 3;
    }
    pvVar4 = malloc(0x10000);
    local_30 = pvVar4;
    if (pvVar4 == (void *)0x0) {
      free(local_38);
      puts(s_ERR_mem_1400070b8);
      return 3;
    }
    uVar5 = 0x10000;
    uVar2 = FUN_140001b30((longlong)local_38,local_20,(longlong)pvVar4,0x10000,(int *)&local_4c,
                          &local_50);
    local_18 = CONCAT44(extraout_var,uVar2);
    if ((local_18 == 0) && ((local_4c != 0 || (local_50 != 0)))) {
      if (local_50 == 0) {
        FUN_140002bc0(s_ERR_asm__d_1400070c8,(ulonglong)local_4c,pvVar4,uVar5);
      }
      else {
        puts(s_ERR_big_1400070c0);
      }
      free(local_38);
      free(local_30);
      return 2;
    }
    pFVar3 = (FILE *)__acrt_iob_func(1);
    fwrite(local_30,1,local_18,pFVar3);
    free(local_38);
    free(local_30);
    return 0;
  }
  if ((param_1 != 2) || (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_1400070ac), iVar1 != 0)) {
    puts(s_ERR_usage_140007130);
    return 2;
  }
  local_10[0] = 0;
  local_28 = FUN_1400026a0(local_10);
  if (local_28 == (void *)0x0) {
    puts(s_ERR_mem_1400070d8);
    return 3;
  }
  uVar5 = FUN_140001000((longlong)local_28,local_10[0],FUN_1400027c0,0);
  local_40 = (int)uVar5;
  free(local_28);
  if (local_40 != 0) {
    if (local_40 == 1) {
      local_48 = s_ERR_ip_1400070e8;
      local_58 = 4;
    }
    else if (local_40 == 2) {
      local_48 = s_ERR_stack_1400070f0;
      local_58 = 5;
    }
    else if (local_40 == 3) {
      local_48 = s_ERR_div_140007100;
      local_58 = 6;
    }
    else if (local_40 == 4) {
      local_48 = s_ERR_call_140007108;
      local_58 = 5;
    }
    else if (local_40 == 5) {
      local_48 = s_ERR_local_140007118;
      local_58 = 2;
    }
    else {
      local_48 = s_ERR_op_140007124;
      local_58 = 2;
    }
    puts(local_48);
    return local_58;
  }
  return 0;
}

