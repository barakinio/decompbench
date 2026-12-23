// ---- 0x140001070 FUN_140001070 (size=300) ----

undefined8 FUN_140001070(char *param_1,uint param_2,int param_3,uint param_4,int param_5)

{
  byte bVar1;
  size_t sVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  sVar2 = strlen(param_1);
  if (sVar2 - 1 < 0xf) {
    uVar4 = 0;
    if (sVar2 != 0) {
      do {
        if (0x19 < (byte)(param_1[uVar4] + 0x9fU)) {
          bVar1 = param_1[uVar4] - 0x30;
          if (0x2f < bVar1) {
            return 0;
          }
          if ((0x87fffffe03ffU >> ((ulonglong)bVar1 & 0x3f) & 1) == 0) {
            return 0;
          }
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < sVar2);
    }
    if ((((param_2 < 8) && (param_3 - 1U < 1000)) && (param_4 < 0x3e9)) && (param_5 - 1U < 1000)) {
      if (DAT_1400056a0 < 0x20) {
        lVar3 = (longlong)DAT_1400056a0 * 0x30;
        *(undefined8 *)(&DAT_1400050a0 + lVar3) = 0;
        *(undefined8 *)(lVar3 + 0x1400050a8) = 0;
        *(undefined8 *)(&DAT_1400050b0 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400050b8 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400050c0 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400050c8 + lVar3) = 0;
        memcpy(&DAT_1400050a0 + lVar3,param_1,sVar2 + 1);
        *(uint *)(&DAT_1400050b0 + lVar3) = param_2;
        *(int *)(&DAT_1400050b4 + lVar3) = param_3;
        *(uint *)(&DAT_1400050b8 + lVar3) = param_4;
        *(int *)(&DAT_1400050bc + lVar3) = param_5;
        *(undefined8 *)(&DAT_1400050c8 + lVar3) = 0;
        DAT_1400056a0 = DAT_1400056a0 + 1;
        return 1;
      }
      return 0xffffffff;
    }
  }
  return 0;
}

// ---- 0x1400011A0 FUN_1400011a0 (size=1556) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1400011a0(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  undefined8 uVar1;
  int iVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  uint uVar8;
  undefined8 *puVar9;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  int iVar14;
  ulonglong uVar15;
  longlong lVar16;
  int iVar17;
  bool bVar18;
  undefined4 local_34;
  ulonglong uVar10;
  
  DAT_140007720 = FUN_140001d30();
  if (DAT_140007720 == (undefined8 *)0x0) {
    return 0;
  }
  uVar15 = 0;
  _DAT_140005ea4 = 0;
  _DAT_140005ec4 = 0;
  _DAT_140005ee4 = 0;
  _DAT_140005eac = 0;
  _DAT_140005ecc = 0;
  _DAT_140005eec = 0;
  _DAT_140005eb4 = 0;
  _DAT_140005ed4 = 0;
  _DAT_140005ef4 = 0;
  _DAT_140005ebc = 0;
  _DAT_140005edc = 0;
  _DAT_140005efc = 0;
  DAT_140007708 = 0;
  DAT_140007710 = 0;
  DAT_140007718 = 0;
  uVar10 = uVar15;
  if (0 < DAT_1400056a0) {
    do {
      iVar14 = (int)uVar10;
      lVar13 = (longlong)iVar14;
      puVar9 = FUN_140001c70(FUN_1400017c0,lVar13);
      *(undefined8 **)(&DAT_1400050c8 + lVar13 * 0x30) = puVar9;
      if (puVar9 == (undefined8 *)0x0) {
        return 0;
      }
      lVar13 = (longlong)*(int *)(&DAT_1400050b0 + lVar13 * 0x30);
      param_3 = lVar13 * 4;
      iVar17 = *(int *)(&DAT_140005ec4 + param_3);
      *(int *)(&DAT_1400056a4 + (lVar13 * 0x40 + (longlong)iVar17) * 4) = iVar14;
      uVar11 = iVar17 + 1U & 0x8000003f;
      if ((int)uVar11 < 0) {
        uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)(&DAT_140005ec4 + param_3) = uVar11;
      (&DAT_140005ee4)[lVar13] = (&DAT_140005ee4)[lVar13] + 1;
      uVar10 = (ulonglong)(iVar14 + 1U);
      iVar17 = DAT_1400056a0;
      uVar1 = _DAT_140005ee4;
      uVar4 = _DAT_140005eec;
      uVar5 = _DAT_140005ef4;
      uVar6 = _DAT_140005efc;
      uVar11 = DAT_140007708;
      uVar7 = DAT_140007710;
    } while ((int)(iVar14 + 1U) < DAT_1400056a0);
    do {
      while( true ) {
        DAT_140007710 = uVar7;
        _DAT_140005ee4 = uVar1;
        _DAT_140005eec = uVar4;
        _DAT_140005ef4 = uVar5;
        _DAT_140005efc = uVar6;
        if (iVar17 < 1) goto LAB_140001750;
        while ((_DAT_140005ee4 = uVar1, _DAT_140005eec = uVar4, _DAT_140005ef4 = uVar5,
               _DAT_140005efc = uVar6, 0 < (int)uVar11 && (DAT_140005f08 <= DAT_140007710))) {
          iVar14 = DAT_140005f18;
          lVar16 = (longlong)DAT_140005f18;
          uVar11 = uVar11 - 1;
          lVar13 = (longlong)(int)uVar11;
          DAT_140005f08 = (&DAT_140005f08)[lVar13 * 3];
          _DAT_140005f10 = *(undefined8 *)(&DAT_140005f10 + lVar13 * 0x18);
          _DAT_140005f18 = *(undefined8 *)(&DAT_140005f18 + lVar13 * 6);
          param_4 = uVar15;
          DAT_140007708 = uVar11;
          while( true ) {
            uVar3 = (uint)param_4;
            iVar2 = uVar3 * 2;
            uVar10 = param_4;
            if ((int)(iVar2 + 1U) < (int)uVar11) {
              bVar18 = (ulonglong)(&DAT_140005f20)[(longlong)iVar2 * 3] <
                       (&DAT_140005f08)[(longlong)(int)uVar3 * 3];
              if ((&DAT_140005f20)[(longlong)iVar2 * 3] ==
                  (&DAT_140005f08)[(longlong)(int)uVar3 * 3]) {
                bVar18 = (ulonglong)(&DAT_140005f28)[(longlong)iVar2 * 3] <
                         *(ulonglong *)(&DAT_140005f10 + (longlong)(int)uVar3 * 0x18);
              }
              if (bVar18) {
                uVar10 = (ulonglong)(iVar2 + 1U);
              }
            }
            uVar8 = (uint)uVar10;
            if ((int)(iVar2 + 2U) < (int)uVar11) {
              bVar18 = (ulonglong)(&DAT_140005f38)[(longlong)iVar2 * 3] <
                       (&DAT_140005f08)[(longlong)(int)uVar8 * 3];
              if ((&DAT_140005f38)[(longlong)iVar2 * 3] ==
                  (&DAT_140005f08)[(longlong)(int)uVar8 * 3]) {
                bVar18 = (ulonglong)(&DAT_140005f40)[(longlong)iVar2 * 3] <
                         *(ulonglong *)(&DAT_140005f10 + (longlong)(int)uVar8 * 0x18);
              }
              if (bVar18) {
                uVar8 = iVar2 + 2U;
              }
            }
            if (uVar8 == uVar3) break;
            lVar13 = (longlong)(int)uVar3;
            param_4 = (ulonglong)uVar8;
            lVar12 = (longlong)(int)uVar8;
            uVar4 = (&DAT_140005f08)[lVar13 * 3];
            uVar5 = *(undefined8 *)(&DAT_140005f10 + lVar13 * 0x18);
            uVar1 = *(undefined8 *)(&DAT_140005f18 + lVar13 * 6);
            uVar6 = *(undefined8 *)(&DAT_140005f10 + lVar12 * 0x18);
            (&DAT_140005f08)[lVar13 * 3] = (&DAT_140005f08)[lVar12 * 3];
            *(undefined8 *)(&DAT_140005f10 + lVar13 * 0x18) = uVar6;
            *(undefined8 *)(&DAT_140005f18 + lVar13 * 6) =
                 *(undefined8 *)(&DAT_140005f18 + lVar12 * 6);
            (&DAT_140005f08)[lVar12 * 3] = uVar4;
            *(undefined8 *)(&DAT_140005f10 + lVar12 * 0x18) = uVar5;
            *(undefined8 *)(&DAT_140005f18 + lVar12 * 6) = uVar1;
          }
          lVar13 = (longlong)*(int *)(&DAT_1400050b0 + lVar16 * 0x30);
          param_3 = lVar13 * 4;
          iVar2 = *(int *)(&DAT_140005ec4 + param_3);
          *(int *)(&DAT_1400056a4 + (lVar13 * 0x40 + (longlong)iVar2) * 4) = iVar14;
          uVar11 = iVar2 + 1U & 0x8000003f;
          if ((int)uVar11 < 0) {
            uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
          }
          *(uint *)(&DAT_140005ec4 + param_3) = uVar11;
          (&DAT_140005ee4)[lVar13] = (&DAT_140005ee4)[lVar13] + 1;
          uVar11 = DAT_140007708;
          uVar1 = _DAT_140005ee4;
          uVar4 = _DAT_140005eec;
          uVar5 = _DAT_140005ef4;
          uVar6 = _DAT_140005efc;
        }
        DAT_140005f00 = (int)((ulonglong)uVar6 >> 0x20);
        uVar10 = 7;
        if (DAT_140005f00 < 1) break;
LAB_140001531:
        iVar14 = *(int *)(&DAT_1400056a4 +
                         (uVar10 * 0x40 + (longlong)(int)(&DAT_140005ea4)[uVar10]) * 4);
        uVar11 = (&DAT_140005ea4)[uVar10] + 1 & 0x8000003f;
        if ((int)uVar11 < 0) {
          uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
        }
        (&DAT_140005ea4)[uVar10] = uVar11;
        (&DAT_140005ee4)[uVar10] = (&DAT_140005ee4)[uVar10] + -1;
        lVar13 = (longlong)iVar14 * 0x30;
        *(undefined4 *)(&DAT_1400050c4 + lVar13) = 0;
        FUN_140001d70(*(undefined8 **)(&DAT_1400050c8 + lVar13));
        param_3 = DAT_140007718;
        uVar11 = DAT_140007708;
        if (*(int *)(&DAT_1400050c0 + lVar13) == 0) {
          if (*(int *)(&DAT_1400050c4 + lVar13) == 0) {
            lVar13 = (longlong)*(int *)(&DAT_1400050b0 + lVar13);
            param_3 = lVar13 * 4;
            iVar2 = *(int *)(&DAT_140005ec4 + param_3);
            *(int *)(&DAT_1400056a4 + (lVar13 * 0x40 + (longlong)iVar2) * 4) = iVar14;
            uVar11 = iVar2 + 1U & 0x8000003f;
            if ((int)uVar11 < 0) {
              uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
            }
            *(uint *)(&DAT_140005ec4 + param_3) = uVar11;
            (&DAT_140005ee4)[lVar13] = (&DAT_140005ee4)[lVar13] + 1;
          }
          else {
            param_4 = (ulonglong)(int)DAT_140007708;
            DAT_140007718 = DAT_140007718 + 1;
            DAT_140007708 = DAT_140007708 + 1;
            (&DAT_140005f08)[param_4 * 3] =
                 (longlong)*(int *)(&DAT_1400050bc + lVar13) + DAT_140007710;
            *(ulonglong *)(&DAT_140005f10 + param_4 * 0x18) = param_3;
            (&DAT_140005f18)[param_4 * 6] = iVar14;
            *(undefined4 *)(&DAT_140005f1c + param_4 * 0x18) = local_34;
            while (0 < (int)uVar11) {
              uVar10 = param_4 & 0xffffffff;
              uVar11 = ((int)param_4 + -1) / 2;
              lVar16 = (longlong)(int)uVar11;
              lVar13 = lVar16 * 0x18;
              param_3 = (&DAT_140005f08)[lVar16 * 3];
              param_4 = uVar10 * 0x18;
              bVar18 = (&DAT_140005f08)[uVar10 * 3] < param_3;
              if ((&DAT_140005f08)[uVar10 * 3] == param_3) {
                bVar18 = *(ulonglong *)(&DAT_140005f10 + param_4) <
                         *(ulonglong *)(&DAT_140005f10 + lVar13);
              }
              if (!bVar18) break;
              uVar1 = *(undefined8 *)(&DAT_140005f18 + uVar10 * 6);
              uVar4 = (&DAT_140005f08)[uVar10 * 3];
              uVar5 = *(undefined8 *)(&DAT_140005f10 + param_4);
              uVar6 = *(undefined8 *)(&DAT_140005f10 + lVar13);
              (&DAT_140005f08)[uVar10 * 3] = (&DAT_140005f08)[lVar16 * 3];
              *(undefined8 *)(&DAT_140005f10 + param_4) = uVar6;
              *(undefined8 *)(&DAT_140005f18 + uVar10 * 6) =
                   *(undefined8 *)(&DAT_140005f18 + lVar16 * 6);
              param_4 = (ulonglong)uVar11;
              (&DAT_140005f08)[lVar16 * 3] = uVar4;
              *(undefined8 *)(&DAT_140005f10 + lVar13) = uVar5;
              *(undefined8 *)(&DAT_140005f18 + lVar16 * 6) = uVar1;
            }
          }
        }
        else {
          param_3 = DAT_140007710;
          FUN_140001010("done %s %llu\n",&DAT_1400050a0 + lVar13,DAT_140007710,param_4);
          iVar17 = iVar17 + -1;
        }
        DAT_140007710 = DAT_140007710 + 1;
        uVar1 = _DAT_140005ee4;
        uVar4 = _DAT_140005eec;
        uVar5 = _DAT_140005ef4;
        uVar6 = _DAT_140005efc;
        uVar11 = DAT_140007708;
        uVar7 = DAT_140007710;
      }
      DAT_140005efc = (int)uVar6;
      uVar10 = 6;
      if (0 < DAT_140005efc) goto LAB_140001531;
      DAT_140005ef8 = (int)((ulonglong)uVar5 >> 0x20);
      uVar10 = 5;
      if (0 < DAT_140005ef8) goto LAB_140001531;
      DAT_140005ef4 = (int)uVar5;
      uVar10 = 4;
      if (0 < DAT_140005ef4) goto LAB_140001531;
      DAT_140005ef0 = (int)((ulonglong)uVar4 >> 0x20);
      uVar10 = 3;
      if (0 < DAT_140005ef0) goto LAB_140001531;
      DAT_140005eec = (int)uVar4;
      uVar10 = 2;
      if (0 < DAT_140005eec) goto LAB_140001531;
      DAT_140005ee8 = (int)((ulonglong)uVar1 >> 0x20);
      uVar10 = 1;
      if ((0 < DAT_140005ee8) || (DAT_140005ee4 = (int)uVar1, uVar10 = uVar15, 0 < DAT_140005ee4))
      goto LAB_140001531;
      uVar7 = DAT_140005f08;
    } while (uVar11 != 0);
  }
LAB_140001750:
  FUN_140001010("ticks %llu\n",DAT_140007710,param_3,param_4);
  if (0 < DAT_1400056a0) {
    do {
      iVar14 = (int)uVar15;
      FUN_140001d00(*(undefined8 **)(&DAT_1400050c8 + (longlong)iVar14 * 0x30));
      uVar15 = (ulonglong)(iVar14 + 1U);
      *(undefined8 *)(&DAT_1400050c8 + (longlong)iVar14 * 0x30) = 0;
    } while ((int)(iVar14 + 1U) < DAT_1400056a0);
  }
  return 1;
}

// ---- 0x1400017C0 FUN_1400017c0 (size=130) ----

void FUN_1400017c0(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_1400050b4 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001010("run %s %d\n",&DAT_1400050a0 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_1400050c0 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_1400050b8 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_1400050b8 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_1400050c4 + lVar1) = 1;
      }
      FUN_140001d70(DAT_140007720);
      uVar2 = *(uint *)(&DAT_1400050b4 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001850 FUN_140001850 (size=1021) ----

undefined8 FUN_140001850(void)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  long lVar5;
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  char *pcVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  size_t sVar12;
  char *pcVar13;
  size_t sVar14;
  ulonglong _Count;
  ulonglong uVar15;
  size_t sVar16;
  char *local_res10;
  longlong local_78;
  char *local_70;
  char *local_68;
  char *local_60;
  char *local_58;
  char *local_50;
  
  sVar12 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    sVar14 = 0;
    sVar16 = sVar14;
    do {
      _Memory_00 = _Memory;
      if (sVar16 == sVar12) {
        sVar12 = sVar12 * 2;
        _Memory_00 = realloc(_Memory,sVar12);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_14000193c;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      pcVar9 = (char *)((longlong)_Memory_00 + sVar16);
      _Count = sVar12 - sVar16;
      uVar11 = 1;
      sVar6 = fread(pcVar9,1,_Count,_File);
      sVar16 = sVar16 + sVar6;
      _Memory = _Memory_00;
    } while (sVar6 != 0);
    if (_Memory_00 != (void *)0x0) {
      uVar15 = sVar14;
      if (sVar16 != 0) {
        do {
          uVar10 = 0;
          sVar14 = (size_t)((int)sVar14 + 1);
          pcVar13 = (char *)((longlong)_Memory_00 + uVar15);
          do {
            if (sVar16 <= uVar15) goto LAB_140001967;
            pcVar9 = (char *)((longlong)_Memory_00 + uVar15);
            uVar15 = uVar15 + 1;
          } while (*pcVar9 != '\n');
          *pcVar9 = '\0';
LAB_140001967:
          sVar12 = strlen(pcVar13);
          pcVar9 = pcVar13;
          if ((sVar12 != 0) && (pcVar13[sVar12 - 1] == '\r')) {
            pcVar13[sVar12 - 1] = '\0';
          }
          for (; (cVar1 = *pcVar9, cVar1 == ' ' || (cVar1 == '\t')); pcVar9 = pcVar9 + 1) {
          }
          if ((cVar1 != '\0') && (cVar1 != '#')) {
            uVar11 = uVar10;
            if (*pcVar13 != '\0') {
              do {
                if (7 < uVar11) break;
                for (; (cVar1 = *pcVar13, cVar1 == ' ' || (cVar1 == '\t')); pcVar13 = pcVar13 + 1) {
                }
                if (cVar1 == '\0') break;
                (&local_78)[uVar11] = (longlong)pcVar13;
                uVar11 = uVar11 + 1;
                do {
                  if ((cVar1 == ' ') || (cVar1 == '\t')) break;
                  cVar1 = pcVar13[1];
                  pcVar13 = pcVar13 + 1;
                } while (cVar1 != '\0');
                if (*pcVar13 == '\0') break;
                *pcVar13 = '\0';
                pcVar13 = pcVar13 + 1;
              } while (*pcVar13 != '\0');
              pcVar9 = local_68;
              if (uVar11 == 6) {
                do {
                  uVar11 = uVar10 + 1;
                  if (*(char *)(local_78 + uVar10) != (&DAT_140003288)[uVar10]) goto LAB_140001c2f;
                  uVar10 = uVar11;
                } while (uVar11 != 5);
                local_res10 = (char *)0x0;
                if ((local_68 != (char *)0x0) && (*local_68 != '\0')) {
                  _Count = 10;
                  uVar2 = strtol(local_68,&local_res10,10);
                  pcVar13 = local_60;
                  uVar11 = (ulonglong)uVar2;
                  if ((local_res10 != pcVar9) &&
                     ((((*local_res10 == '\0' && (-0x80000000 < (int)uVar2)) &&
                       (local_res10 = (char *)0x0, local_60 != (char *)0x0)) && (*local_60 != '\0'))
                     )) {
                    _Count = 10;
                    uVar3 = strtol(local_60,&local_res10,10);
                    pcVar9 = local_58;
                    if ((((local_res10 != pcVar13) && (*local_res10 == '\0')) &&
                        (-0x80000000 < (int)uVar3)) &&
                       ((local_res10 = (char *)0x0, local_58 != (char *)0x0 && (*local_58 != '\0')))
                       ) {
                      _Count = 10;
                      uVar4 = strtol(local_58,&local_res10,10);
                      pcVar13 = local_50;
                      if (((local_res10 != pcVar9) &&
                          (((*local_res10 == '\0' && (-0x80000000 < (int)uVar4)) &&
                           (local_res10 = (char *)0x0, local_50 != (char *)0x0)))) &&
                         (*local_50 != '\0')) {
                        _Count = 10;
                        lVar5 = strtol(local_50,&local_res10,10);
                        if (((local_res10 != pcVar13) && (*local_res10 == '\0')) &&
                           (-0x80000000 < lVar5)) {
                          _File = (FILE *)(ulonglong)uVar4;
                          _Count = (ulonglong)uVar3;
                          pcVar9 = local_70;
                          uVar7 = FUN_140001070(local_70,uVar2,uVar3,uVar4,lVar5);
                          if (((int)uVar7 != 0) && (-1 < (int)uVar7)) goto LAB_140001bce;
                        }
                      }
                    }
                  }
                }
              }
            }
LAB_140001c2f:
            FUN_140001010("ERR task %d\n",sVar14,_Count,_File);
            uVar7 = 2;
            goto LAB_140001bfc;
          }
LAB_140001bce:
        } while (uVar15 < sVar16);
      }
      uVar7 = 0;
      uVar8 = FUN_1400011a0(pcVar9,uVar11,_Count,(ulonglong)_File);
      if ((int)uVar8 == 0) {
        puts("ERR mem");
        uVar7 = 3;
      }
LAB_140001bfc:
      free(_Memory_00);
      return uVar7;
    }
  }
LAB_14000193c:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001C50 FUN_140001c50 (size=31) ----

void FUN_140001c50(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_140007728);
  } while( true );
}

// ---- 0x140001C70 FUN_140001c70 (size=130) ----

undefined8 * FUN_140001c70(undefined8 param_1,undefined8 param_2)

{
  undefined8 *lpParameter;
  LPVOID pvVar1;
  
  lpParameter = (undefined8 *)malloc(0x20);
  if (lpParameter != (undefined8 *)0x0) {
    lpParameter[1] = param_1;
    lpParameter[2] = param_2;
    *(undefined4 *)(lpParameter + 3) = 0;
    pvVar1 = CreateFiber(0x10000,FUN_140001c50,lpParameter);
    *lpParameter = pvVar1;
    if (pvVar1 != (LPVOID)0x0) {
      return lpParameter;
    }
    free(lpParameter);
  }
  return (undefined8 *)0x0;
}

// ---- 0x140001D00 FUN_140001d00 (size=48) ----

void FUN_140001d00(undefined8 *param_1)

{
  if ((param_1 != (undefined8 *)0x0) && (*(int *)(param_1 + 3) == 0)) {
    if ((LPVOID)*param_1 != (LPVOID)0x0) {
      DeleteFiber((LPVOID)*param_1);
    }
    free(param_1);
  }
  return;
}

// ---- 0x140001D30 FUN_140001d30 (size=61) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001d30(void)

{
  if (DAT_140007728 == (LPVOID)0x0) {
    DAT_140007728 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_140007728 == (LPVOID)0x0) {
      return (undefined8 *)0x0;
    }
    _DAT_140007740 = 1;
  }
  return &DAT_140007728;
}

// ---- 0x140001D70 FUN_140001d70 (size=10) ----

void FUN_140001d70(undefined8 *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x000140001d73. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SwitchToFiber((LPVOID)*param_1);
  return;
}

