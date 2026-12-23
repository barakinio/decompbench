// ---- 0x140001070 FUN_140001070 (size=440) ----

undefined8 * FUN_140001070(undefined8 *param_1)

{
  undefined8 uVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  int iVar9;
  int iVar10;
  bool bVar11;
  
  iVar9 = DAT_140008708 + -1;
  *param_1 = DAT_140006f08;
  param_1[1] = DAT_140006f10;
  lVar7 = (longlong)iVar9;
  DAT_140008708 = iVar9;
  param_1[2] = DAT_140006f18;
  DAT_140006f08 = (&DAT_140006f08)[lVar7 * 3];
  DAT_140006f10 = (&DAT_140006f10)[lVar7 * 3];
  DAT_140006f18 = (&DAT_140006f18)[lVar7 * 3];
  iVar10 = 0;
  while( true ) {
    iVar2 = iVar10 * 2;
    iVar6 = iVar10;
    if (iVar2 + 1 < iVar9) {
      bVar11 = (ulonglong)(&DAT_140006f20)[(longlong)iVar2 * 3] <
               (ulonglong)(&DAT_140006f08)[(longlong)iVar10 * 3];
      if ((&DAT_140006f20)[(longlong)iVar2 * 3] == (&DAT_140006f08)[(longlong)iVar10 * 3]) {
        bVar11 = (ulonglong)(&DAT_140006f28)[(longlong)iVar2 * 3] <
                 (ulonglong)(&DAT_140006f10)[(longlong)iVar10 * 3];
      }
      if (bVar11) {
        iVar6 = iVar2 + 1;
      }
    }
    if (iVar2 + 2 < iVar9) {
      bVar11 = (ulonglong)(&DAT_140006f38)[(longlong)iVar2 * 3] <
               (ulonglong)(&DAT_140006f08)[(longlong)iVar6 * 3];
      if ((&DAT_140006f38)[(longlong)iVar2 * 3] == (&DAT_140006f08)[(longlong)iVar6 * 3]) {
        bVar11 = (ulonglong)(&DAT_140006f40)[(longlong)iVar2 * 3] <
                 (ulonglong)(&DAT_140006f10)[(longlong)iVar6 * 3];
      }
      if (bVar11) {
        iVar6 = iVar2 + 2;
      }
    }
    if (iVar6 == iVar10) break;
    lVar7 = (longlong)iVar10;
    lVar8 = (longlong)iVar6;
    uVar3 = (&DAT_140006f08)[lVar7 * 3];
    uVar4 = (&DAT_140006f10)[lVar7 * 3];
    uVar1 = (&DAT_140006f18)[lVar7 * 3];
    uVar5 = (&DAT_140006f10)[lVar8 * 3];
    (&DAT_140006f08)[lVar7 * 3] = (&DAT_140006f08)[lVar8 * 3];
    (&DAT_140006f10)[lVar7 * 3] = uVar5;
    (&DAT_140006f18)[lVar7 * 3] = (&DAT_140006f18)[lVar8 * 3];
    (&DAT_140006f08)[lVar8 * 3] = uVar3;
    (&DAT_140006f10)[lVar8 * 3] = uVar4;
    (&DAT_140006f18)[lVar8 * 3] = uVar1;
    iVar10 = iVar6;
  }
  return param_1;
}

// ---- 0x140001230 FUN_140001230 (size=247) ----

void FUN_140001230(undefined8 param_1,undefined8 param_2,undefined4 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  longlong lVar9;
  bool bVar10;
  undefined4 local_14;
  
  iVar5 = DAT_140008708;
  uVar8 = (ulonglong)DAT_140008708;
  DAT_140008708 = DAT_140008708 + 1;
  *(undefined4 *)((longlong)&DAT_140006f18 + uVar8 * 0x18 + 4) = local_14;
  (&DAT_140006f08)[uVar8 * 3] = param_1;
  (&DAT_140006f10)[uVar8 * 3] = param_2;
  *(undefined4 *)(&DAT_140006f18 + uVar8 * 3) = param_3;
  if (0 < iVar5) {
    do {
      uVar7 = uVar8 & 0xffffffff;
      uVar6 = ((int)uVar8 + -1) / 2;
      lVar9 = (longlong)(int)uVar6;
      bVar10 = (ulonglong)(&DAT_140006f08)[uVar7 * 3] < (ulonglong)(&DAT_140006f08)[lVar9 * 3];
      if ((&DAT_140006f08)[uVar7 * 3] == (&DAT_140006f08)[lVar9 * 3]) {
        bVar10 = (ulonglong)(&DAT_140006f10)[uVar7 * 3] < (ulonglong)(&DAT_140006f10)[lVar9 * 3];
      }
      if (!bVar10) {
        return;
      }
      uVar1 = (&DAT_140006f18)[uVar7 * 3];
      uVar8 = (ulonglong)uVar6;
      uVar2 = (&DAT_140006f10)[lVar9 * 3];
      uVar3 = (&DAT_140006f08)[uVar7 * 3];
      uVar4 = (&DAT_140006f10)[uVar7 * 3];
      (&DAT_140006f08)[uVar7 * 3] = (&DAT_140006f08)[lVar9 * 3];
      (&DAT_140006f10)[uVar7 * 3] = uVar2;
      (&DAT_140006f18)[uVar7 * 3] = (&DAT_140006f18)[lVar9 * 3];
      (&DAT_140006f08)[lVar9 * 3] = uVar3;
      (&DAT_140006f10)[lVar9 * 3] = uVar4;
      (&DAT_140006f18)[lVar9 * 3] = uVar1;
    } while (0 < (int)uVar6);
  }
  return;
}

// ---- 0x140001430 FUN_140001430 (size=300) ----

undefined8 FUN_140001430(char *param_1,uint param_2,int param_3,uint param_4,int param_5)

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
      if (DAT_1400066a0 < 0x20) {
        lVar3 = (longlong)DAT_1400066a0 * 0x30;
        *(undefined8 *)(&DAT_1400060a0 + lVar3) = 0;
        *(undefined8 *)(lVar3 + 0x1400060a8) = 0;
        *(undefined8 *)(&DAT_1400060b0 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400060b8 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400060c0 + lVar3) = 0;
        *(undefined8 *)(&DAT_1400060c8 + lVar3) = 0;
        memcpy(&DAT_1400060a0 + lVar3,param_1,sVar2 + 1);
        *(uint *)(&DAT_1400060b0 + lVar3) = param_2;
        *(int *)(&DAT_1400060b4 + lVar3) = param_3;
        *(uint *)(&DAT_1400060b8 + lVar3) = param_4;
        *(int *)(&DAT_1400060bc + lVar3) = param_5;
        *(undefined8 *)(&DAT_1400060c8 + lVar3) = 0;
        DAT_1400066a0 = DAT_1400066a0 + 1;
        return 1;
      }
      return 0xffffffff;
    }
  }
  return 0;
}

// ---- 0x140001560 FUN_140001560 (size=1556) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001560(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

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
  
  DAT_140008720 = FUN_140002210();
  if (DAT_140008720 == (undefined8 *)0x0) {
    return 0;
  }
  uVar15 = 0;
  _DAT_140006ea4 = 0;
  _DAT_140006ec4 = 0;
  _DAT_140006ee4 = 0;
  _DAT_140006eac = 0;
  _DAT_140006ecc = 0;
  _DAT_140006eec = 0;
  _DAT_140006eb4 = 0;
  _DAT_140006ed4 = 0;
  _DAT_140006ef4 = 0;
  _DAT_140006ebc = 0;
  _DAT_140006edc = 0;
  _DAT_140006efc = 0;
  DAT_140008708 = 0;
  DAT_140008710 = 0;
  DAT_140008718 = 0;
  uVar10 = uVar15;
  if (0 < DAT_1400066a0) {
    do {
      iVar14 = (int)uVar10;
      lVar13 = (longlong)iVar14;
      puVar9 = FUN_140002150(FUN_140001b80,lVar13);
      *(undefined8 **)(&DAT_1400060c8 + lVar13 * 0x30) = puVar9;
      if (puVar9 == (undefined8 *)0x0) {
        return 0;
      }
      lVar13 = (longlong)*(int *)(&DAT_1400060b0 + lVar13 * 0x30);
      param_3 = lVar13 * 4;
      iVar17 = *(int *)(&DAT_140006ec4 + param_3);
      *(int *)(&DAT_1400066a4 + (lVar13 * 0x40 + (longlong)iVar17) * 4) = iVar14;
      uVar11 = iVar17 + 1U & 0x8000003f;
      if ((int)uVar11 < 0) {
        uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)(&DAT_140006ec4 + param_3) = uVar11;
      (&DAT_140006ee4)[lVar13] = (&DAT_140006ee4)[lVar13] + 1;
      uVar10 = (ulonglong)(iVar14 + 1U);
      iVar17 = DAT_1400066a0;
      uVar1 = _DAT_140006ee4;
      uVar4 = _DAT_140006eec;
      uVar5 = _DAT_140006ef4;
      uVar6 = _DAT_140006efc;
      uVar11 = DAT_140008708;
      uVar7 = DAT_140008710;
    } while ((int)(iVar14 + 1U) < DAT_1400066a0);
    do {
      while( true ) {
        DAT_140008710 = uVar7;
        _DAT_140006ee4 = uVar1;
        _DAT_140006eec = uVar4;
        _DAT_140006ef4 = uVar5;
        _DAT_140006efc = uVar6;
        if (iVar17 < 1) goto LAB_140001b10;
        while ((_DAT_140006ee4 = uVar1, _DAT_140006eec = uVar4, _DAT_140006ef4 = uVar5,
               _DAT_140006efc = uVar6, 0 < (int)uVar11 && (DAT_140006f08 <= DAT_140008710))) {
          iVar14 = (int)DAT_140006f18;
          lVar16 = (longlong)(int)DAT_140006f18;
          uVar11 = uVar11 - 1;
          lVar13 = (longlong)(int)uVar11;
          DAT_140006f08 = (&DAT_140006f08)[lVar13 * 3];
          DAT_140006f10 = (&DAT_140006f10)[lVar13 * 3];
          DAT_140006f18 = (&DAT_140006f18)[lVar13 * 3];
          param_4 = uVar15;
          DAT_140008708 = uVar11;
          while( true ) {
            uVar3 = (uint)param_4;
            iVar2 = uVar3 * 2;
            uVar10 = param_4;
            if ((int)(iVar2 + 1U) < (int)uVar11) {
              bVar18 = (ulonglong)(&DAT_140006f20)[(longlong)iVar2 * 3] <
                       (&DAT_140006f08)[(longlong)(int)uVar3 * 3];
              if ((&DAT_140006f20)[(longlong)iVar2 * 3] ==
                  (&DAT_140006f08)[(longlong)(int)uVar3 * 3]) {
                bVar18 = (ulonglong)(&DAT_140006f28)[(longlong)iVar2 * 3] <
                         (ulonglong)(&DAT_140006f10)[(longlong)(int)uVar3 * 3];
              }
              if (bVar18) {
                uVar10 = (ulonglong)(iVar2 + 1U);
              }
            }
            uVar8 = (uint)uVar10;
            if ((int)(iVar2 + 2U) < (int)uVar11) {
              bVar18 = (ulonglong)(&DAT_140006f38)[(longlong)iVar2 * 3] <
                       (&DAT_140006f08)[(longlong)(int)uVar8 * 3];
              if ((&DAT_140006f38)[(longlong)iVar2 * 3] ==
                  (&DAT_140006f08)[(longlong)(int)uVar8 * 3]) {
                bVar18 = (ulonglong)(&DAT_140006f40)[(longlong)iVar2 * 3] <
                         (ulonglong)(&DAT_140006f10)[(longlong)(int)uVar8 * 3];
              }
              if (bVar18) {
                uVar8 = iVar2 + 2U;
              }
            }
            if (uVar8 == uVar3) break;
            lVar13 = (longlong)(int)uVar3;
            param_4 = (ulonglong)uVar8;
            lVar12 = (longlong)(int)uVar8;
            uVar4 = (&DAT_140006f08)[lVar13 * 3];
            uVar5 = (&DAT_140006f10)[lVar13 * 3];
            uVar1 = (&DAT_140006f18)[lVar13 * 3];
            uVar6 = (&DAT_140006f10)[lVar12 * 3];
            (&DAT_140006f08)[lVar13 * 3] = (&DAT_140006f08)[lVar12 * 3];
            (&DAT_140006f10)[lVar13 * 3] = uVar6;
            (&DAT_140006f18)[lVar13 * 3] = (&DAT_140006f18)[lVar12 * 3];
            (&DAT_140006f08)[lVar12 * 3] = uVar4;
            (&DAT_140006f10)[lVar12 * 3] = uVar5;
            (&DAT_140006f18)[lVar12 * 3] = uVar1;
          }
          lVar13 = (longlong)*(int *)(&DAT_1400060b0 + lVar16 * 0x30);
          param_3 = lVar13 * 4;
          iVar2 = *(int *)(&DAT_140006ec4 + param_3);
          *(int *)(&DAT_1400066a4 + (lVar13 * 0x40 + (longlong)iVar2) * 4) = iVar14;
          uVar11 = iVar2 + 1U & 0x8000003f;
          if ((int)uVar11 < 0) {
            uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
          }
          *(uint *)(&DAT_140006ec4 + param_3) = uVar11;
          (&DAT_140006ee4)[lVar13] = (&DAT_140006ee4)[lVar13] + 1;
          uVar11 = DAT_140008708;
          uVar1 = _DAT_140006ee4;
          uVar4 = _DAT_140006eec;
          uVar5 = _DAT_140006ef4;
          uVar6 = _DAT_140006efc;
        }
        DAT_140006f00 = (int)((ulonglong)uVar6 >> 0x20);
        uVar10 = 7;
        if (DAT_140006f00 < 1) break;
LAB_1400018f1:
        iVar14 = *(int *)(&DAT_1400066a4 +
                         (uVar10 * 0x40 + (longlong)(int)(&DAT_140006ea4)[uVar10]) * 4);
        uVar11 = (&DAT_140006ea4)[uVar10] + 1 & 0x8000003f;
        if ((int)uVar11 < 0) {
          uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
        }
        (&DAT_140006ea4)[uVar10] = uVar11;
        (&DAT_140006ee4)[uVar10] = (&DAT_140006ee4)[uVar10] + -1;
        lVar13 = (longlong)iVar14 * 0x30;
        *(undefined4 *)(&DAT_1400060c4 + lVar13) = 0;
        FUN_140002250(*(undefined8 **)(&DAT_1400060c8 + lVar13));
        param_3 = DAT_140008718;
        uVar11 = DAT_140008708;
        if (*(int *)(&DAT_1400060c0 + lVar13) == 0) {
          if (*(int *)(&DAT_1400060c4 + lVar13) == 0) {
            lVar13 = (longlong)*(int *)(&DAT_1400060b0 + lVar13);
            param_3 = lVar13 * 4;
            iVar2 = *(int *)(&DAT_140006ec4 + param_3);
            *(int *)(&DAT_1400066a4 + (lVar13 * 0x40 + (longlong)iVar2) * 4) = iVar14;
            uVar11 = iVar2 + 1U & 0x8000003f;
            if ((int)uVar11 < 0) {
              uVar11 = (uVar11 - 1 | 0xffffffc0) + 1;
            }
            *(uint *)(&DAT_140006ec4 + param_3) = uVar11;
            (&DAT_140006ee4)[lVar13] = (&DAT_140006ee4)[lVar13] + 1;
          }
          else {
            param_4 = (ulonglong)(int)DAT_140008708;
            DAT_140008718 = DAT_140008718 + 1;
            DAT_140008708 = DAT_140008708 + 1;
            (&DAT_140006f08)[param_4 * 3] =
                 (longlong)*(int *)(&DAT_1400060bc + lVar13) + DAT_140008710;
            (&DAT_140006f10)[param_4 * 3] = param_3;
            *(int *)(&DAT_140006f18 + param_4 * 3) = iVar14;
            *(undefined4 *)((longlong)&DAT_140006f18 + param_4 * 0x18 + 4) = local_34;
            while (0 < (int)uVar11) {
              uVar10 = param_4 & 0xffffffff;
              uVar11 = ((int)param_4 + -1) / 2;
              lVar13 = (longlong)(int)uVar11;
              param_3 = (&DAT_140006f08)[lVar13 * 3];
              param_4 = uVar10 * 0x18;
              bVar18 = (&DAT_140006f08)[uVar10 * 3] < param_3;
              if ((&DAT_140006f08)[uVar10 * 3] == param_3) {
                bVar18 = (ulonglong)(&DAT_140006f10)[uVar10 * 3] <
                         (ulonglong)(&DAT_140006f10)[lVar13 * 3];
              }
              if (!bVar18) break;
              uVar1 = (&DAT_140006f18)[uVar10 * 3];
              uVar4 = (&DAT_140006f08)[uVar10 * 3];
              uVar5 = (&DAT_140006f10)[uVar10 * 3];
              uVar6 = (&DAT_140006f10)[lVar13 * 3];
              (&DAT_140006f08)[uVar10 * 3] = (&DAT_140006f08)[lVar13 * 3];
              (&DAT_140006f10)[uVar10 * 3] = uVar6;
              (&DAT_140006f18)[uVar10 * 3] = (&DAT_140006f18)[lVar13 * 3];
              param_4 = (ulonglong)uVar11;
              (&DAT_140006f08)[lVar13 * 3] = uVar4;
              (&DAT_140006f10)[lVar13 * 3] = uVar5;
              (&DAT_140006f18)[lVar13 * 3] = uVar1;
            }
          }
        }
        else {
          param_3 = DAT_140008710;
          FUN_140001330("done %s %llu\n",&DAT_1400060a0 + lVar13,DAT_140008710,param_4);
          iVar17 = iVar17 + -1;
        }
        DAT_140008710 = DAT_140008710 + 1;
        uVar1 = _DAT_140006ee4;
        uVar4 = _DAT_140006eec;
        uVar5 = _DAT_140006ef4;
        uVar6 = _DAT_140006efc;
        uVar11 = DAT_140008708;
        uVar7 = DAT_140008710;
      }
      DAT_140006efc = (int)uVar6;
      uVar10 = 6;
      if (0 < DAT_140006efc) goto LAB_1400018f1;
      DAT_140006ef8 = (int)((ulonglong)uVar5 >> 0x20);
      uVar10 = 5;
      if (0 < DAT_140006ef8) goto LAB_1400018f1;
      DAT_140006ef4 = (int)uVar5;
      uVar10 = 4;
      if (0 < DAT_140006ef4) goto LAB_1400018f1;
      DAT_140006ef0 = (int)((ulonglong)uVar4 >> 0x20);
      uVar10 = 3;
      if (0 < DAT_140006ef0) goto LAB_1400018f1;
      DAT_140006eec = (int)uVar4;
      uVar10 = 2;
      if (0 < DAT_140006eec) goto LAB_1400018f1;
      DAT_140006ee8 = (int)((ulonglong)uVar1 >> 0x20);
      uVar10 = 1;
      if ((0 < DAT_140006ee8) || (DAT_140006ee4 = (int)uVar1, uVar10 = uVar15, 0 < DAT_140006ee4))
      goto LAB_1400018f1;
      uVar7 = DAT_140006f08;
    } while (uVar11 != 0);
  }
LAB_140001b10:
  FUN_140001330("ticks %llu\n",DAT_140008710,param_3,param_4);
  if (0 < DAT_1400066a0) {
    do {
      iVar14 = (int)uVar15;
      FUN_1400021e0(*(undefined8 **)(&DAT_1400060c8 + (longlong)iVar14 * 0x30));
      uVar15 = (ulonglong)(iVar14 + 1U);
      *(undefined8 *)(&DAT_1400060c8 + (longlong)iVar14 * 0x30) = 0;
    } while ((int)(iVar14 + 1U) < DAT_1400066a0);
  }
  return 1;
}

// ---- 0x140001B80 FUN_140001b80 (size=130) ----

void FUN_140001b80(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_1400060b4 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001330("run %s %d\n",&DAT_1400060a0 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_1400060c0 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_1400060b8 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_1400060b8 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_1400060c4 + lVar1) = 1;
      }
      FUN_140002250(DAT_140008720);
      uVar2 = *(uint *)(&DAT_1400060b4 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001C10 FUN_140001c10 (size=1021) ----

undefined8 FUN_140001c10(void)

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
          goto LAB_140001cfc;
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
            if (sVar16 <= uVar15) goto LAB_140001d27;
            pcVar9 = (char *)((longlong)_Memory_00 + uVar15);
            uVar15 = uVar15 + 1;
          } while (*pcVar9 != '\n');
          *pcVar9 = '\0';
LAB_140001d27:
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
                  if (*(char *)(local_78 + uVar10) != (&DAT_1400042b8)[uVar10]) goto LAB_140001fef;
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
                          uVar7 = FUN_140001430(local_70,uVar2,uVar3,uVar4,lVar5);
                          if (((int)uVar7 != 0) && (-1 < (int)uVar7)) goto LAB_140001f8e;
                        }
                      }
                    }
                  }
                }
              }
            }
LAB_140001fef:
            FUN_140001330("ERR task %d\n",sVar14,_Count,_File);
            uVar7 = 2;
            goto LAB_140001fbc;
          }
LAB_140001f8e:
        } while (uVar15 < sVar16);
      }
      uVar7 = 0;
      uVar8 = FUN_140001560(pcVar9,uVar11,_Count,(ulonglong)_File);
      if ((int)uVar8 == 0) {
        puts("ERR mem");
        uVar7 = 3;
      }
LAB_140001fbc:
      free(_Memory_00);
      return uVar7;
    }
  }
LAB_140001cfc:
  puts("ERR mem");
  return 3;
}

// ---- 0x140002010 FUN_140002010 (size=105) ----

undefined8 FUN_140002010(char *param_1,long *param_2)

{
  long lVar1;
  char *local_res8;
  
  local_res8 = (char *)0x0;
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    lVar1 = strtol(param_1,&local_res8,10);
    if ((local_res8 != param_1) && ((*local_res8 == '\0' && (-0x80000000 < lVar1)))) {
      *param_2 = lVar1;
      return 1;
    }
  }
  return 0;
}

// ---- 0x140002080 FUN_140002080 (size=173) ----

void * FUN_140002080(size_t *param_1)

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

// ---- 0x140002130 FUN_140002130 (size=31) ----

void FUN_140002130(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_140008728);
  } while( true );
}

// ---- 0x140002150 FUN_140002150 (size=130) ----

undefined8 * FUN_140002150(undefined8 param_1,undefined8 param_2)

{
  undefined8 *lpParameter;
  LPVOID pvVar1;
  
  lpParameter = (undefined8 *)malloc(0x20);
  if (lpParameter != (undefined8 *)0x0) {
    lpParameter[1] = param_1;
    lpParameter[2] = param_2;
    *(undefined4 *)(lpParameter + 3) = 0;
    pvVar1 = CreateFiber(0x10000,FUN_140002130,lpParameter);
    *lpParameter = pvVar1;
    if (pvVar1 != (LPVOID)0x0) {
      return lpParameter;
    }
    free(lpParameter);
  }
  return (undefined8 *)0x0;
}

// ---- 0x1400021E0 FUN_1400021e0 (size=48) ----

void FUN_1400021e0(undefined8 *param_1)

{
  if ((param_1 != (undefined8 *)0x0) && (*(int *)(param_1 + 3) == 0)) {
    if ((LPVOID)*param_1 != (LPVOID)0x0) {
      DeleteFiber((LPVOID)*param_1);
    }
    free(param_1);
  }
  return;
}

// ---- 0x140002210 FUN_140002210 (size=61) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140002210(void)

{
  if (DAT_140008728 == (LPVOID)0x0) {
    DAT_140008728 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_140008728 == (LPVOID)0x0) {
      return (undefined8 *)0x0;
    }
    _DAT_140008740 = 1;
  }
  return &DAT_140008728;
}

// ---- 0x140002250 FUN_140002250 (size=10) ----

void FUN_140002250(undefined8 *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x000140002253. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  SwitchToFiber((LPVOID)*param_1);
  return;
}

