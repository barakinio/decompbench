// ---- 0x140001000 FUN_140001000 (size=40) ----

void FUN_140001000(longlong param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined8 *)(param_1 + 0x120) = param_2;
  *(undefined4 *)(param_1 + 300) = param_3;
  *(undefined4 *)(param_1 + 0x128) = param_4;
                    /* WARNING: Subroutine does not return */
  longjmp((_JBTYPE *)(param_1 + 0x20),1);
}

// ---- 0x140001030 FUN_140001030 (size=44) ----

void FUN_140001030(longlong *param_1)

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

// ---- 0x140001060 FUN_140001060 (size=751) ----

ulonglong FUN_140001060(longlong *param_1)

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
    FUN_140001000((longlong)param_1,"depth",4,(int)uVar7);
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
            uVar5 = FUN_140001440(param_1);
            uVar7 = param_1[2];
            uVar3 = param_1[1];
            if (uVar3 <= uVar7) goto LAB_140001336;
            goto LAB_140001230;
          }
          if (cVar1 == '+') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_140001060(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return uVar7;
          }
          if (cVar1 == '-') {
            param_1[2] = uVar7 + 1;
            uVar7 = FUN_140001060(param_1);
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            return (ulonglong)(uint)-(int)uVar7;
          }
          if (cVar1 != '@') {
            uVar9 = (undefined4)uVar7;
            if (9 < (byte)(cVar1 - 0x30U)) {
              *(int *)(param_1 + 3) = iVar2;
              FUN_140001000((longlong)param_1,"syntax",2,uVar9);
              pcVar4 = (code *)swi(3);
              uVar7 = (*pcVar4)();
              return uVar7;
            }
            uVar5 = 0;
            while (cVar1 = *(char *)(uVar7 + *param_1), (byte)(cVar1 - 0x30U) < 10) {
              uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
              if (0xffff < uVar5) {
                *(int *)(param_1 + 3) = iVar2;
                FUN_140001000((longlong)param_1,"range",6,uVar9);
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
            goto LAB_14000126b;
          }
          local_res8[0] = 0;
          param_1[2] = uVar7 + 1;
          plVar8 = param_1;
          FUN_140001030(param_1);
          uVar7 = param_1[2];
          uVar9 = (undefined4)uVar7;
          if (((ulonglong)param_1[1] <= uVar7) || (9 < (byte)(*(char *)(uVar7 + *param_1) - 0x30U)))
          {
            *(int *)(param_1 + 3) = (int)param_1[3] + -1;
            FUN_140001000((longlong)plVar8,"syntax",2,uVar9);
            pcVar4 = (code *)swi(3);
            uVar7 = (*pcVar4)();
            return uVar7;
          }
          uVar5 = 0;
          goto LAB_140001172;
        }
        break;
      }
      uVar7 = uVar7 + 1;
      param_1[2] = uVar7;
    } while (uVar7 < uVar3);
  }
  *(int *)(param_1 + 3) = iVar2;
  FUN_140001000((longlong)param_1,"syntax",2,(int)uVar7);
  pcVar4 = (code *)swi(3);
  uVar7 = (*pcVar4)();
  return uVar7;
LAB_140001230:
  cVar1 = *(char *)(*param_1 + uVar7);
  if ((cVar1 != ' ') && (cVar1 != '\t')) {
    if ((uVar7 < uVar3) && (*(char *)(uVar7 + *param_1) == ')')) {
      param_1[2] = uVar7 + 1;
LAB_14000126b:
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      return (ulonglong)uVar5;
    }
    goto LAB_140001336;
  }
  uVar7 = uVar7 + 1;
  param_1[2] = uVar7;
  if (uVar3 <= uVar7) {
LAB_140001336:
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_140001000((longlong)param_1,"syntax",2,(int)uVar7);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  goto LAB_140001230;
  while( true ) {
    uVar5 = (int)cVar1 + (uVar5 * 5 + -0x18) * 2;
    if (0xffff < uVar5) {
      *(int *)(param_1 + 3) = (int)param_1[3] + -1;
      FUN_140001000((longlong)param_1,"range",6,uVar9);
      pcVar4 = (code *)swi(3);
      uVar7 = (*pcVar4)();
      return uVar7;
    }
    uVar7 = uVar7 + 1;
    param_1[2] = uVar7;
    if ((ulonglong)param_1[1] <= uVar7) break;
LAB_140001172:
    cVar1 = *(char *)(uVar7 + *param_1);
    if (9 < (byte)(cVar1 - 0x30U)) break;
  }
  uVar6 = FUN_140001860(uVar5,local_res8);
  if ((int)uVar6 == 0) {
    *(int *)(param_1 + 3) = (int)param_1[3] + -1;
    FUN_140001000((longlong)param_1,"fault",5,uVar9);
    pcVar4 = (code *)swi(3);
    uVar7 = (*pcVar4)();
    return uVar7;
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + -1;
  return (ulonglong)local_res8[0];
}

// ---- 0x140001350 FUN_140001350 (size=238) ----

ulonglong FUN_140001350(longlong *param_1)

{
  char cVar1;
  byte bVar2;
  code *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  ulonglong uVar7;
  int iVar8;
  
  uVar4 = FUN_140001060(param_1);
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
          uVar5 = FUN_140001060(param_1);
          iVar6 = (int)uVar5;
          if (bVar2 != 0x2a) break;
          uVar4 = (ulonglong)(uint)(iVar8 * iVar6);
        }
        if (iVar6 == 0) {
          FUN_140001000((longlong)param_1,&DAT_140003280,3,(int)uVar7);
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

// ---- 0x140001440 FUN_140001440 (size=138) ----

int FUN_140001440(longlong *param_1)

{
  char cVar1;
  ulonglong uVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  
  uVar4 = FUN_140001350(param_1);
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
    uVar4 = FUN_140001350(param_1);
    iVar3 = (int)uVar4;
    if (cVar1 != '+') {
      iVar3 = -(int)uVar4;
    }
    uVar4 = (ulonglong)(uint)(iVar6 + iVar3);
  }
  return iVar6;
}

// ---- 0x1400014D0 FUN_1400014d0 (size=378) ----

void FUN_1400014d0(longlong param_1,ulonglong param_2,int *param_3,undefined4 *param_4,
                  undefined8 *param_5)

{
  char cVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  undefined1 auStack_1b8 [32];
  undefined4 *local_198;
  undefined8 *local_190;
  int *local_188;
  longlong local_178;
  ulonglong local_170;
  ulonglong local_168;
  undefined4 local_160;
  undefined1 local_158 [256];
  undefined8 local_58;
  undefined8 local_50;
  int local_48;
  ulonglong local_38;
  
  local_38 = DAT_140004000 ^ (ulonglong)auStack_1b8;
  local_190 = param_5;
  local_168 = 0;
  local_160 = 0;
  local_58 = 0;
  local_50 = 0;
  local_48 = 0;
  local_198 = param_4;
  local_188 = param_3;
  local_178 = param_1;
  local_170 = param_2;
  iVar4 = __intrinsic_setjmp(local_158,auStack_1b8);
  if (iVar4 == 0) {
    uVar5 = FUN_140001350(&local_178);
    uVar5 = uVar5 & 0xffffffff;
    while (iVar4 = (int)uVar5, local_168 < local_170) {
      do {
        if ((*(char *)(local_168 + local_178) != ' ') && (*(char *)(local_168 + local_178) != '\t'))
        break;
        local_168 = local_168 + 1;
      } while (local_168 < local_170);
      if ((local_170 <= local_168) ||
         (cVar1 = *(char *)(local_168 + local_178), (cVar1 - 0x2bU & 0xfd) != 0)) break;
      local_168 = local_168 + 1;
      uVar5 = FUN_140001350(&local_178);
      iVar3 = (int)uVar5;
      if (cVar1 != '+') {
        iVar3 = -(int)uVar5;
      }
      uVar5 = (ulonglong)(uint)(iVar4 + iVar3);
    }
    for (; (local_168 < local_170 &&
           ((*(char *)(local_168 + local_178) == ' ' || (*(char *)(local_168 + local_178) == '\t')))
           ); local_168 = local_168 + 1) {
    }
    local_48 = iVar4;
    if (local_168 != local_170) {
      FUN_140001000((longlong)&local_178,"syntax",2,(int)local_168);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    *local_188 = iVar4;
    *local_198 = 0;
    *local_190 = 0;
  }
  else {
    *local_198 = (undefined4)local_50;
    *local_190 = local_58;
  }
  FUN_1400018a0(local_38 ^ (ulonglong)auStack_1b8);
  return;
}

// ---- 0x1400016C0 FUN_1400016c0 (size=416) ----

size_t FUN_1400016c0(void)

{
  uint uVar1;
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  size_t sVar5;
  size_t sVar6;
  ulonglong uVar7;
  uint *puVar8;
  uint *puVar9;
  uint local_res8 [2];
  uint local_res10 [2];
  undefined8 local_res18 [2];
  
  sVar6 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    uVar3 = 0;
    sVar5 = uVar3;
    do {
      _Memory_00 = _Memory;
      if (sVar5 == sVar6) {
        sVar6 = sVar6 * 2;
        _Memory_00 = realloc(_Memory,sVar6);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_1400017ec;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar2 = fread((void *)((longlong)_Memory_00 + sVar5),1,sVar6 - sVar5,_File);
      sVar5 = sVar5 + sVar2;
      _Memory = _Memory_00;
    } while (sVar2 != 0);
    if (_Memory_00 != (void *)0x0) {
      sVar6 = uVar3;
      sVar2 = uVar3;
      if (sVar5 != 0) {
        do {
          local_res8[0] = 0;
          local_res10[0] = 0;
          local_res18[0] = 0;
          for (uVar4 = uVar3; (uVar4 < sVar5 && (*(char *)((longlong)_Memory_00 + uVar4) != '\n'));
              uVar4 = uVar4 + 1) {
          }
          uVar7 = uVar4 + 1;
          if (sVar5 <= uVar4) {
            uVar7 = uVar4;
          }
          if ((uVar3 < uVar4) && (*(char *)((longlong)_Memory_00 + (uVar4 - 1)) == '\r')) {
            uVar4 = uVar4 - 1;
          }
          puVar9 = local_res10;
          puVar8 = local_res8;
          uVar1 = FUN_1400014d0((longlong)_Memory_00 + uVar3,uVar4 - uVar3,(int *)puVar8,puVar9,
                                local_res18);
          if (uVar1 == 0) {
            FUN_140001660(&DAT_140003290,(ulonglong)local_res8[0],puVar8,puVar9);
          }
          else {
            FUN_140001660("ERR %s %ld\n",local_res18[0],(ulonglong)local_res10[0],puVar9);
            if ((int)sVar6 == 0) {
              sVar6 = 1;
              sVar2 = (size_t)uVar1;
            }
          }
          uVar3 = uVar7;
        } while (uVar7 < sVar5);
      }
      free(_Memory_00);
      return sVar2;
    }
  }
LAB_1400017ec:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001860 FUN_140001860 (size=37) ----

undefined8 FUN_140001860(uint param_1,byte *param_2)

{
  if (param_1 < 0x40) {
    *param_2 = (char)param_1 * -0x1b + 0xbU & 0x3f;
  }
  else {
    *param_2 = bRam0000000000000000;
  }
  return 1;
}

