// ---- 0x140001000 FUN_140001000 (size=301) ----

undefined4
FUN_140001000(longlong param_1,longlong param_2,uint *param_3,undefined4 *param_4,
             undefined8 *param_5)

{
  int iVar1;
  undefined1 auStack_168 [32];
  longlong local_148;
  longlong local_140;
  longlong local_138;
  undefined4 local_130;
  undefined1 local_128 [256];
  undefined8 local_28;
  undefined4 local_20;
  undefined4 local_1c;
  uint local_18;
  
  local_138 = 0;
  local_130 = 0;
  local_28 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_148 = param_1;
  local_140 = param_2;
  iVar1 = __intrinsic_setjmp(local_128,auStack_168);
  if (iVar1 == 0) {
    local_18 = FUN_140001220(&local_148);
    FUN_1400011b0(&local_148);
    if (local_138 != local_140) {
      FUN_140001140((longlong)&local_148,s_syntax_140006048,2,(int)local_138);
    }
    *param_3 = local_18;
    *param_4 = 0;
    *param_5 = 0;
    local_1c = 0;
  }
  else {
    *param_4 = local_20;
    *param_5 = local_28;
  }
  return local_1c;
}

// ---- 0x140001140 FUN_140001140 (size=93) ----

void FUN_140001140(longlong param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined8 *)(param_1 + 0x120) = param_2;
  *(undefined4 *)(param_1 + 300) = param_3;
  *(undefined4 *)(param_1 + 0x128) = param_4;
                    /* WARNING: Subroutine does not return */
  longjmp((_JBTYPE *)(param_1 + 0x20),1);
}

// ---- 0x1400011B0 FUN_1400011b0 (size=101) ----

void FUN_1400011b0(longlong *param_1)

{
  while (((ulonglong)param_1[2] < (ulonglong)param_1[1] &&
         ((*(char *)(*param_1 + param_1[2]) == ' ' || (*(char *)(*param_1 + param_1[2]) == '\t')))))
  {
    param_1[2] = param_1[2] + 1;
  }
  return;
}

// ---- 0x140001220 FUN_140001220 (size=212) ----

uint FUN_140001220(longlong *param_1)

{
  char cVar1;
  uint uVar2;
  uint local_24;
  
  local_24 = FUN_140001830(param_1);
  while ((FUN_1400011b0(param_1), (ulonglong)param_1[2] < (ulonglong)param_1[1] &&
         ((cVar1 = *(char *)(*param_1 + param_1[2]), cVar1 == '+' || (cVar1 == '-'))))) {
    param_1[2] = param_1[2] + 1;
    uVar2 = FUN_140001830(param_1);
    if (cVar1 != '+') {
      uVar2 = -uVar2;
    }
    local_24 = local_24 + uVar2;
  }
  return local_24;
}

// ---- 0x140001300 FUN_140001300 (size=1316) ----

uint FUN_140001300(longlong *param_1)

{
  undefined8 uVar1;
  byte local_38 [4];
  uint local_34;
  char local_30;
  uint local_2c;
  uint local_28;
  int local_24;
  longlong local_20;
  longlong local_18;
  
  local_24 = (int)param_1[3] + 1;
  *(int *)(param_1 + 3) = local_24;
  if (0x18 < local_24) {
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_140001140((longlong)param_1,s_depth_140006000,4,(int)param_1[2]);
  }
  FUN_1400011b0(param_1);
  if ((ulonglong)param_1[1] <= (ulonglong)param_1[2]) {
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_140001140((longlong)param_1,s_syntax_140006008,2,(int)param_1[2]);
  }
  local_30 = *(char *)(*param_1 + param_1[2]);
  if (local_30 == '(') {
    param_1[2] = param_1[2] + 1;
    local_34 = FUN_140001220(param_1);
    FUN_1400011b0(param_1);
    if (((ulonglong)param_1[1] <= (ulonglong)param_1[2]) ||
       (*(char *)(*param_1 + param_1[2]) != ')')) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_140001140((longlong)param_1,s_syntax_140006010,2,(int)param_1[2]);
    }
    param_1[2] = param_1[2] + 1;
  }
  else if (local_30 == '+') {
    param_1[2] = param_1[2] + 1;
    local_34 = FUN_140001300(param_1);
  }
  else if (local_30 == '-') {
    param_1[2] = param_1[2] + 1;
    local_34 = FUN_140001300(param_1);
    local_34 = -local_34;
  }
  else if (local_30 == '@') {
    local_2c = 0;
    local_38[0] = 0;
    param_1[2] = param_1[2] + 1;
    FUN_1400011b0(param_1);
    local_20 = param_1[2];
    if ((((ulonglong)param_1[1] <= (ulonglong)param_1[2]) ||
        (*(char *)(*param_1 + param_1[2]) < '0')) || ('9' < *(char *)(*param_1 + param_1[2]))) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_140001140((longlong)param_1,s_syntax_140006018,2,(int)param_1[2]);
    }
    while ((((ulonglong)param_1[2] < (ulonglong)param_1[1] &&
            ('/' < *(char *)(*param_1 + param_1[2]))) && (*(char *)(*param_1 + param_1[2]) < ':')))
    {
      local_2c = local_2c * 10 + -0x30 + (int)*(char *)(*param_1 + param_1[2]);
      if (0xffff < local_2c) {
        *(int *)(param_1 + 3) = (int)param_1[3] + -1;
        FUN_140001140((longlong)param_1,s_range_140006020,6,(int)local_20);
      }
      param_1[2] = param_1[2] + 1;
    }
    uVar1 = FUN_140001d30(local_2c,local_38);
    if ((int)uVar1 == 0) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_140001140((longlong)param_1,s_fault_140006028,5,(int)local_20);
    }
    local_34 = (uint)local_38[0];
  }
  else {
    if ((*(char *)(*param_1 + param_1[2]) < '0') || ('9' < *(char *)(*param_1 + param_1[2]))) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_140001140((longlong)param_1,s_syntax_140006030,2,(int)param_1[2]);
    }
    local_28 = 0;
    local_18 = param_1[2];
    while ((((ulonglong)param_1[2] < (ulonglong)param_1[1] &&
            ('/' < *(char *)(*param_1 + param_1[2]))) && (*(char *)(*param_1 + param_1[2]) < ':')))
    {
      local_28 = local_28 * 10 + -0x30 + (int)*(char *)(*param_1 + param_1[2]);
      if (0xffff < local_28) {
        *(int *)(param_1 + 3) = (int)param_1[3] + -1;
        FUN_140001140((longlong)param_1,s_range_140006038,6,(int)local_18);
      }
      param_1[2] = param_1[2] + 1;
    }
    local_34 = local_28;
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + -1;
  return local_34;
}

// ---- 0x140001830 FUN_140001830 (size=339) ----

uint FUN_140001830(longlong *param_1)

{
  char cVar1;
  longlong lVar2;
  uint uVar3;
  uint local_24;
  
  local_24 = FUN_140001300(param_1);
  while ((FUN_1400011b0(param_1), (ulonglong)param_1[2] < (ulonglong)param_1[1] &&
         (((cVar1 = *(char *)(*param_1 + param_1[2]), cVar1 == '*' || (cVar1 == '/')) ||
          (cVar1 == '%'))))) {
    lVar2 = param_1[2];
    param_1[2] = param_1[2] + 1;
    uVar3 = FUN_140001300(param_1);
    if (cVar1 == '*') {
      local_24 = local_24 * uVar3;
    }
    else {
      if (uVar3 == 0) {
        FUN_140001140((longlong)param_1,&DAT_140006040,3,(int)lVar2);
      }
      if (cVar1 == '/') {
        if ((local_24 == 0x80000000) && (uVar3 == 0xffffffff)) {
          local_24 = 0x80000000;
        }
        else {
          local_24 = (int)local_24 / (int)uVar3;
        }
      }
      else if ((local_24 == 0x80000000) && (uVar3 == 0xffffffff)) {
        local_24 = 0;
      }
      else {
        local_24 = (int)local_24 % (int)uVar3;
      }
    }
  }
  return local_24;
}

// ---- 0x140001990 FUN_140001990 (size=274) ----

void * FUN_140001990(size_t *param_1)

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

// ---- 0x140001AB0 FUN_140001ab0 (size=437) ----

int FUN_140001ab0(void)

{
  ulonglong uVar1;
  uint *puVar2;
  uint *puVar3;
  ulonglong local_58;
  uint local_50;
  uint local_4c;
  int local_48;
  int local_44;
  int local_40;
  ulonglong local_38;
  void *local_30;
  size_t local_28;
  ulonglong local_20;
  undefined8 local_18 [3];
  
  local_28 = 0;
  local_58 = 0;
  local_30 = FUN_140001990(&local_28);
  local_40 = 0;
  local_48 = 0;
  if (local_30 == (void *)0x0) {
    puts(s_ERR_mem_140006050);
    local_40 = 3;
  }
  else {
    while (uVar1 = local_58, local_58 < local_28) {
      local_20 = local_58;
      local_50 = 0;
      local_4c = 0;
      local_18[0] = 0;
      for (; (local_38 = local_58, local_58 < local_28 &&
             (*(char *)((longlong)local_30 + local_58) != '\n')); local_58 = local_58 + 1) {
      }
      if (local_58 < local_28) {
        local_58 = local_58 + 1;
      }
      if ((uVar1 < local_38) && (*(char *)((longlong)local_30 + (local_38 - 1)) == '\r')) {
        local_38 = local_38 - 1;
      }
      puVar3 = &local_4c;
      puVar2 = &local_50;
      local_44 = FUN_140001000((longlong)local_30 + uVar1,local_38 - uVar1,puVar2,puVar3,local_18);
      if (local_44 == 0) {
        FUN_140001cd0(&DAT_140006058,(ulonglong)local_50,puVar2,puVar3);
      }
      else {
        FUN_140001cd0(s_ERR__s__ld_140006060,local_18[0],(ulonglong)local_4c,puVar3);
        if (local_48 == 0) {
          local_48 = 1;
          local_40 = local_44;
        }
      }
    }
    free(local_30);
  }
  return local_40;
}

// ---- 0x140001D30 FUN_140001d30 (size=79) ----

undefined8 FUN_140001d30(uint param_1,byte *param_2)

{
  if (param_1 < 0x40) {
    *param_2 = (char)param_1 * '%' + 0xbU & 0x3f;
  }
  else {
    *param_2 = bRam0000000000000000;
  }
  return 1;
}

// ---- 0x140003A40 FUN_140003a40 (size=12) ----

undefined8 FUN_140003a40(void)

{
  return 1;
}

