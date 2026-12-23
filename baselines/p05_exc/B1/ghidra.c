// ---- 0x140001000 FUN_140001000 (size=344) ----

ulonglong FUN_140001000(longlong param_1,ulonglong param_2,int *param_3,undefined4 *param_4,
                       undefined8 *param_5)

{
  char cVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  undefined1 auStack_178 [32];
  longlong local_158;
  ulonglong local_150;
  ulonglong local_148;
  undefined4 local_140;
  undefined1 local_138 [256];
  undefined8 local_38;
  ulonglong local_30;
  int local_28;
  
  local_148 = 0;
  local_140 = 0;
  local_38 = 0;
  local_30 = 0;
  local_28 = 0;
  local_158 = param_1;
  local_150 = param_2;
  iVar4 = __intrinsic_setjmp(local_138,auStack_178);
  if (iVar4 == 0) {
    uVar5 = FUN_140001510(&local_158);
    uVar5 = uVar5 & 0xffffffff;
    while (iVar4 = (int)uVar5, local_148 < local_150) {
      do {
        if ((*(char *)(local_148 + local_158) != ' ') && (*(char *)(local_148 + local_158) != '\t'))
        break;
        local_148 = local_148 + 1;
      } while (local_148 < local_150);
      if ((local_150 <= local_148) ||
         (cVar1 = *(char *)(local_148 + local_158), (cVar1 - 0x2bU & 0xfd) != 0)) break;
      local_148 = local_148 + 1;
      uVar5 = FUN_140001510(&local_158);
      iVar3 = (int)uVar5;
      if (cVar1 != '+') {
        iVar3 = -(int)uVar5;
      }
      uVar5 = (ulonglong)(uint)(iVar4 + iVar3);
    }
    for (; (local_148 < local_150 &&
           ((*(char *)(local_148 + local_158) == ' ' || (*(char *)(local_148 + local_158) == '\t')))
           ); local_148 = local_148 + 1) {
    }
    if (local_148 != local_150) {
      local_28 = iVar4;
      FUN_1400014e0((longlong)&local_158,"syntax",2,(int)local_148);
      pcVar2 = (code *)swi(3);
      uVar5 = (*pcVar2)();
      return uVar5;
    }
    *param_3 = iVar4;
    *param_4 = 0;
    *param_5 = 0;
    local_30 = 0;
  }
  else {
    *param_4 = (undefined4)local_30;
    *param_5 = local_38;
    local_30 = local_30 >> 0x20;
  }
  return local_30;
}

// ---- 0x140001160 FUN_140001160 (size=138) ----

int FUN_140001160(longlong *param_1)

{
  char cVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  
  uVar4 = FUN_140001510(param_1);
  uVar4 = uVar4 & 0xffffffff;
  while( true ) {
    uVar5 = param_1[2];
    uVar2 = param_1[1];
    iVar6 = (int)uVar4;
    if (uVar2 <= uVar5) {
      return iVar6;
    }
    while ((cVar1 = *(char *)(*param_1 + uVar5), cVar1 == ' ' || (cVar1 == '\t'))) {
      uVar5 = uVar5 + 1;
      param_1[2] = uVar5;
      if (uVar2 <= uVar5) {
        return iVar6;
      }
    }
    if (uVar2 <= uVar5) break;
    cVar1 = *(char *)(uVar5 + *param_1);
    if ((cVar1 - 0x2bU & 0xfd) != 0) {
      return iVar6;
    }
    param_1[2] = uVar5 + 1;
    uVar4 = FUN_140001510(param_1);
    iVar3 = (int)uVar4;
    if (cVar1 != '+') {
      iVar3 = -(int)uVar4;
    }
    uVar4 = (ulonglong)(uint)(iVar6 + iVar3);
  }
  return iVar6;
}

// ---- 0x1400011F0 FUN_1400011f0 (size=751) ----

ulonglong FUN_1400011f0(longlong *param_1)

{
  char cVar1;
  int iVar2;
  ulonglong uVar3;
  code *pcVar4;
  uint uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined4 uVar9;
  byte local_res8 [8];
  
  iVar2 = (int)param_1[3];
  *(int *)(param_1 + 3) = iVar2 + 1;
  uVar7 = param_1[2];
  if (0x18 < iVar2 + 1) {
    *(int *)(param_1 + 3) = iVar2;
    FUN_1400014e0((longlong)param_1,"depth",4,(int)uVar7);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  uVar3 = param_1[1];
  if (uVar7 < uVar3) {
    do {
      cVar1 = *(char *)(*param_1 + uVar7);
      if ((cVar1 != ' ') && (cVar1 != '\t')) {
        if (uVar7 < uVar3) {
          if (cVar1 == '(') {
            param_1[2] = uVar7 + 1;
            uVar5 = FUN_140001160(param_1);
            uVar7 = param_1[2];
            uVar3 = param_1[1];
            if (uVar3 <= uVar7) goto LAB_1400014c6;
            goto LAB_1400013c0;
          }
          if (cVar1 == '+') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_1400011f0(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return uVar7;
          }
          if (cVar1 == '-') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_1400011f0(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return (ulonglong)(uint)-(int)uVar7;
          }
          if (cVar1 != '@') {
            uVar9 = (undefined4)uVar7;
            if (9 < (byte)(cVar1 - 0x30U)) {
              *(int *)(param_1 + 3) = iVar2;
              FUN_1400014e0((longlong)param_1,"syntax",2,uVar9);
              pcVar4 = (code *)swi(3);
              uVar7 = (*pcVar4)();
              return uVar7;
            }
            uVar5 = 0;
            while (cVar1 = *(char *)(uVar7 + *param_1), (byte)(cVar1 - 0x30U) < 10) {
              uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
              if (0xffff < uVar5) {
                *(int *)(param_1 + 3) = iVar2;
                FUN_1400014e0((longlong)param_1,"range",6,uVar9);
                pcVar4 = (code *)swi(3);
                uVar7 = (*pcVar4)();
                return uVar7;
              }
              uVar7 = uVar7 + 1;
              param_1[2] = uVar7;
              if (uVar3 <= uVar7) {
                *(int *)(param_1 + 3) = (int)param_1[3] + -1;
                return (ulonglong)uVar5;
              }
            }
            goto LAB_1400013fb;
          }
          local_res8[0] = 0;
          param_1[2] = uVar7 + 1;
          plVar8 = param_1;
          FUN_140001600(param_1);
          uVar7 = param_1[2];
          uVar9 = (undefined4)uVar7;
          if (((ulonglong)param_1[1] <= uVar7) || (9 < (byte)(*(char *)(uVar7 + *param_1) - 0x30U)))
          {
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            FUN_1400014e0((longlong)plVar8,"syntax",2,uVar9);
            pcVar4 = (code *)swi(3);
            uVar7 = (*pcVar4)();
            return uVar7;
          }
          uVar5 = 0;
          goto LAB_140001302;
        }
        break;
      }
      uVar7 = uVar7 + 1;
      param_1[2] = uVar7;
    } while (uVar7 < uVar3);
  }
  *(int *)(param_1 + 3) = iVar2;
  FUN_1400014e0((longlong)param_1,"syntax",2,(int)uVar7);
  pcVar4 = (code *)swi(3);
  uVar7 = (*pcVar4)();
  return uVar7;
LAB_1400013c0:
  cVar1 = *(char *)(*param_1 + uVar7);
  if ((cVar1 != ' ') && (cVar1 != '\t')) {
    if ((uVar7 < uVar3) && (*(char *)(uVar7 + *param_1) == ')')) {
      param_1[2] = uVar7 + 1;
LAB_1400013fb:
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      return (ulonglong)uVar5;
    }
    goto LAB_1400014c6;
  }
  uVar7 = uVar7 + 1;
  param_1[2] = uVar7;
  if (uVar3 <= uVar7) {
LAB_1400014c6:
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_1400014e0((longlong)param_1,"syntax",2,(int)uVar7);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  goto LAB_1400013c0;
  while( true ) {
    uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
    if (0xffff < uVar5) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_1400014e0((longlong)param_1,"range",6,uVar9);
      pcVar4 = (code *)swi(3);
      uVar7 = (*pcVar4)();
      return uVar7;
    }
    uVar7 = uVar7 + 1;
    param_1[2] = uVar7;
    if ((ulonglong)param_1[1] <= uVar7) break;
LAB_140001302:
    cVar1 = *(char *)(uVar7 + *param_1);
    if (9 < (byte)(cVar1 - 0x30U)) break;
  }
  uVar6 = FUN_140001930(uVar5,local_res8);
  if ((int)uVar6 == 0) {
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_1400014e0((longlong)param_1,"fault",5,uVar9);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + -1;
  return (ulonglong)local_res8[0];
}

// ---- 0x1400014E0 FUN_1400014e0 (size=39) ----

void FUN_1400014e0(longlong param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined8 *)(param_1 + 0x120) = param_2;
  *(undefined4 *)(param_1 + 300) = param_3;
  *(undefined4 *)(param_1 + 0x128) = param_4;
                    /* WARNING: Subroutine does not return */
  longjmp((_JBTYPE *)(param_1 + 0x20),1);
}

// ---- 0x140001510 FUN_140001510 (size=238) ----

ulonglong FUN_140001510(longlong *param_1)

{
  char cVar1;
  byte bVar2;
  code *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  ulonglong uVar7;
  int iVar8;
  
  uVar4 = FUN_1400011f0(param_1);
  do {
    uVar4 = uVar4 & 0xffffffff;
    do {
      while( true ) {
        while( true ) {
          uVar7 = param_1[2];
          uVar5 = param_1[1];
          iVar8 = (int)uVar4;
          if (uVar5 <= uVar7) {
            return uVar4;
          }
          while ((cVar1 = *(char *)(*param_1 + uVar7), cVar1 == ' ' || (cVar1 == '\t'))) {
            uVar7 = uVar7 + 1;
            param_1[2] = uVar7;
            if (uVar5 <= uVar7) {
              return uVar4;
            }
          }
          if (uVar5 <= uVar7) {
            return uVar4;
          }
          bVar2 = *(byte *)(uVar7 + *param_1);
          if (0x2f < bVar2) {
            return uVar4;
          }
          if ((0x842000000000U >> ((longlong)(char)bVar2 & 0x3fU) & 1) == 0) {
            return uVar4;
          }
          param_1[2] = uVar7 + 1;
          uVar5 = FUN_1400011f0(param_1);
          iVar6 = (int)uVar5;
          if (bVar2 != 0x2a) break;
          uVar4 = (ulonglong)(uint)(iVar8 * iVar6);
        }
        if (iVar6 == 0) {
          FUN_1400014e0((longlong)param_1,&DAT_140003270,3,(int)uVar7);
          pcVar3 = (code *)swi(3);
          uVar4 = (*pcVar3)();
          return uVar4;
        }
        if (bVar2 == 0x2f) break;
        if ((iVar8 == -0x80000000) && (iVar6 == -1)) {
          uVar4 = 0;
        }
        else {
          uVar4 = (longlong)iVar8 % (longlong)iVar6 & 0xffffffff;
        }
      }
    } while ((iVar8 == -0x80000000) && (iVar6 == -1));
    uVar4 = (longlong)iVar8 / (longlong)iVar6 & 0xffffffff;
  } while( true );
}

// ---- 0x140001600 FUN_140001600 (size=44) ----

void FUN_140001600(longlong *param_1)

{
  ulonglong uVar1;
  
  uVar1 = param_1[2];
  if (uVar1 < (ulonglong)param_1[1]) {
    do {
      if ((*(char *)(*param_1 + uVar1) != ' ') && (*(char *)(*param_1 + uVar1) != '\t')) {
        return;
      }
      uVar1 = uVar1 + 1;
      param_1[2] = uVar1;
    } while (uVar1 < (ulonglong)param_1[1]);
  }
  return;
}

// ---- 0x140001680 FUN_140001680 (size=416) ----

size_t FUN_140001680(void)

{
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  size_t sVar4;
  size_t sVar5;
  ulonglong uVar6;
  uint *puVar7;
  uint *puVar8;
  uint local_res8 [2];
  uint local_res10 [2];
  undefined8 local_res18 [2];
  
  sVar5 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    uVar2 = 0;
    sVar4 = uVar2;
    do {
      _Memory_00 = _Memory;
      if (sVar4 == sVar5) {
        sVar5 = sVar5 * 2;
        _Memory_00 = realloc(_Memory,sVar5);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_1400017ac;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar1 = fread((void *)((longlong)_Memory_00 + sVar4),1,sVar5 - sVar4,_File);
      sVar4 = sVar4 + sVar1;
      _Memory = _Memory_00;
    } while (sVar1 != 0);
    if (_Memory_00 != (void *)0x0) {
      sVar5 = uVar2;
      sVar1 = uVar2;
      if (sVar4 != 0) {
        do {
          local_res8[0] = 0;
          local_res10[0] = 0;
          local_res18[0] = 0;
          for (uVar3 = uVar2; (uVar3 < sVar4 && (*(char *)((longlong)_Memory_00 + uVar3) != '\n'));
              uVar3 = uVar3 + 1) {
          }
          uVar6 = uVar3 + 1;
          if (sVar4 <= uVar3) {
            uVar6 = uVar3;
          }
          if ((uVar2 < uVar3) && (*(char *)((longlong)_Memory_00 + (uVar3 - 1)) == '\r')) {
            uVar3 = uVar3 - 1;
          }
          puVar8 = local_res10;
          puVar7 = local_res8;
          uVar2 = FUN_140001000((longlong)_Memory_00 + uVar2,uVar3 - uVar2,(int *)puVar7,puVar8,
                                local_res18);
          if ((int)uVar2 == 0) {
            FUN_140001820(&DAT_140003280,(ulonglong)local_res8[0],puVar7,puVar8);
          }
          else {
            FUN_140001820("ERR %s %ld\n",local_res18[0],(ulonglong)local_res10[0],puVar8);
            if ((int)sVar5 == 0) {
              sVar5 = 1;
              sVar1 = uVar2 & 0xffffffff;
            }
          }
          uVar2 = uVar6;
        } while (uVar6 < sVar4);
      }
      free(_Memory_00);
      return sVar1;
    }
  }
LAB_1400017ac:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001880 FUN_140001880 (size=173) ----

void * FUN_140001880(size_t *param_1)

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

// ---- 0x140001930 FUN_140001930 (size=37) ----

undefined8 FUN_140001930(uint param_1,byte *param_2)

{
  if (param_1 < 0x40) {
    *param_2 = (char)param_1 * -0x1b + 0xbU & 0x3f;
  }
  else {
    *param_2 = bRam0000000000000000;
  }
  return 1;
}

