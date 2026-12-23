// ---- 0x140001000 FUN_140001000 (size=1051) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001000(uint param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int *piVar3;
  undefined8 *puVar4;
  undefined4 uVar5;
  undefined1 auVar6 [12];
  undefined1 auVar7 [12];
  undefined1 auVar8 [12];
  undefined1 auVar9 [12];
  uint uVar10;
  int iVar11;
  longlong lVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  uint uVar16;
  ulonglong uVar17;
  longlong lVar18;
  int iVar19;
  longlong lVar20;
  int iVar21;
  longlong lVar22;
  longlong lVar23;
  int iVar24;
  ulonglong uVar25;
  double dVar26;
  undefined1 auVar27 [16];
  undefined1 auVar30 [16];
  undefined1 auVar33 [16];
  undefined1 auVar36 [16];
  double _X;
  int local_1074;
  int aiStack_1068 [512];
  int aiStack_868 [526];
  undefined8 uStack_30;
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  undefined1 auVar31 [16];
  undefined1 auVar32 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar37 [16];
  undefined1 auVar38 [16];
  undefined2 uVar39;
  
  uStack_30 = 0x140001020;
  uVar25 = (ulonglong)(int)param_1;
  uVar17 = 0;
  if (0 < (int)param_1 / 2) {
    do {
      _X = ((double)(int)uVar17 * -6.283185307179586) / (double)(int)param_1;
      dVar26 = cos(_X);
      iVar11 = llround(dVar26 * 32768.0);
      aiStack_868[uVar17] = iVar11;
      dVar26 = sin(_X);
      iVar11 = llround(dVar26 * 32768.0);
      aiStack_1068[uVar17] = iVar11;
      uVar16 = (int)uVar17 + 1;
      uVar17 = (ulonglong)uVar16;
    } while ((int)uVar16 < (int)param_1 / 2);
  }
  if ((int)param_1 < 1) {
LAB_1400011f1:
    if ((int)param_1 < 1) goto LAB_140001248;
  }
  else {
    iVar14 = 0;
    iVar24 = 0;
    iVar11 = iVar14;
    if (0xf < param_1) {
      uVar17 = (param_2 - 2) + uVar25 * 2;
      uVar1 = (param_4 - 4) + uVar25 * 4;
      iVar11 = iVar24;
      if ((((uVar17 < param_4) || (uVar1 < param_2)) &&
          ((uVar2 = (param_3 - 4) + uVar25 * 4, uVar2 < param_4 || (uVar1 < param_3)))) &&
         ((uVar17 < param_3 || (uVar2 < param_2)))) {
        do {
          lVar12 = (longlong)iVar14;
          iVar14 = iVar14 + 0x10;
          uVar17 = *(ulonglong *)(param_2 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar29._8_4_ = 0;
          auVar29._0_8_ = uVar17;
          auVar29._12_2_ = uVar39;
          auVar29._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar28._12_4_ = auVar29._12_4_;
          auVar28._8_2_ = 0;
          auVar28._0_8_ = uVar17;
          auVar28._10_2_ = uVar39;
          auVar27._10_6_ = auVar28._10_6_;
          auVar27._8_2_ = uVar39;
          auVar27._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar6._4_8_ = auVar27._8_8_;
          auVar6._2_2_ = uVar39;
          auVar6._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar6._0_4_ >> 0x10;
          piVar3[2] = auVar27._8_4_ >> 0x10;
          piVar3[3] = auVar28._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 8 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar32._8_4_ = 0;
          auVar32._0_8_ = uVar17;
          auVar32._12_2_ = uVar39;
          auVar32._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar31._12_4_ = auVar32._12_4_;
          auVar31._8_2_ = 0;
          auVar31._0_8_ = uVar17;
          auVar31._10_2_ = uVar39;
          auVar30._10_6_ = auVar31._10_6_;
          auVar30._8_2_ = uVar39;
          auVar30._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar7._4_8_ = auVar30._8_8_;
          auVar7._2_2_ = uVar39;
          auVar7._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + 0x10 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar7._0_4_ >> 0x10;
          piVar3[2] = auVar30._8_4_ >> 0x10;
          piVar3[3] = auVar31._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 0x10 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar35._8_4_ = 0;
          auVar35._0_8_ = uVar17;
          auVar35._12_2_ = uVar39;
          auVar35._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar34._12_4_ = auVar35._12_4_;
          auVar34._8_2_ = 0;
          auVar34._0_8_ = uVar17;
          auVar34._10_2_ = uVar39;
          auVar33._10_6_ = auVar34._10_6_;
          auVar33._8_2_ = uVar39;
          auVar33._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar8._4_8_ = auVar33._8_8_;
          auVar8._2_2_ = uVar39;
          auVar8._0_2_ = uVar39;
          piVar3 = (int *)(param_3 + 0x20 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar8._0_4_ >> 0x10;
          piVar3[2] = auVar33._8_4_ >> 0x10;
          piVar3[3] = auVar34._12_4_ >> 0x10;
          uVar17 = *(ulonglong *)(param_2 + 0x18 + lVar12 * 2);
          uVar39 = (undefined2)(uVar17 >> 0x30);
          auVar38._8_4_ = 0;
          auVar38._0_8_ = uVar17;
          auVar38._12_2_ = uVar39;
          auVar38._14_2_ = uVar39;
          uVar39 = (undefined2)(uVar17 >> 0x20);
          auVar37._12_4_ = auVar38._12_4_;
          auVar37._8_2_ = 0;
          auVar37._0_8_ = uVar17;
          auVar37._10_2_ = uVar39;
          auVar36._10_6_ = auVar37._10_6_;
          auVar36._8_2_ = uVar39;
          auVar36._0_8_ = uVar17;
          uVar39 = (undefined2)(uVar17 >> 0x10);
          auVar9._4_8_ = auVar36._8_8_;
          auVar9._2_2_ = uVar39;
          auVar9._0_2_ = uVar39;
          puVar4 = (undefined8 *)(param_4 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4 = (undefined8 *)(param_4 + 0x10 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          puVar4 = (undefined8 *)(param_4 + 0x20 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
          piVar3 = (int *)(param_3 + 0x30 + lVar12 * 4);
          *piVar3 = (int)(short)uVar17;
          piVar3[1] = auVar9._0_4_ >> 0x10;
          piVar3[2] = auVar36._8_4_ >> 0x10;
          piVar3[3] = auVar37._12_4_ >> 0x10;
          puVar4 = (undefined8 *)(param_4 + 0x30 + lVar12 * 4);
          *puVar4 = 0;
          puVar4[1] = 0;
        } while (iVar14 < (int)(param_1 & 0xfffffff0));
        iVar11 = iVar14;
        if ((int)param_1 <= iVar14) goto LAB_1400011f1;
      }
    }
    do {
      lVar12 = (longlong)iVar11;
      iVar11 = iVar11 + 1;
      *(int *)(param_3 + lVar12 * 4) = (int)*(short *)(param_2 + lVar12 * 2);
      *(undefined4 *)(param_4 + lVar12 * 4) = 0;
    } while (iVar11 < (int)param_1);
  }
  iVar11 = 0;
  uVar16 = 0;
  do {
    uVar10 = (int)param_1 >> 1;
    if (iVar11 < (int)uVar16) {
      lVar20 = (longlong)iVar11;
      lVar12 = (longlong)(int)uVar16;
      uVar5 = *(undefined4 *)(param_3 + lVar20 * 4);
      *(undefined4 *)(param_3 + lVar20 * 4) = *(undefined4 *)(param_3 + lVar12 * 4);
      *(undefined4 *)(param_3 + lVar12 * 4) = uVar5;
      uVar5 = *(undefined4 *)(param_4 + lVar20 * 4);
      *(undefined4 *)(param_4 + lVar20 * 4) = *(undefined4 *)(param_4 + lVar12 * 4);
      *(undefined4 *)(param_4 + lVar12 * 4) = uVar5;
    }
    while ((uVar10 != 0 && ((uVar16 & uVar10) != 0))) {
      uVar16 = uVar16 ^ uVar10;
      uVar10 = (int)uVar10 >> 1;
    }
    uVar16 = uVar16 ^ uVar10;
    iVar11 = iVar11 + 1;
  } while (iVar11 < (int)param_1);
LAB_140001248:
  local_1074 = 2;
  if (1 < (int)param_1) {
    do {
      iVar11 = (int)uVar25;
      iVar24 = local_1074 >> 1;
      uVar17 = uVar25 & 0xffffffff;
      iVar14 = 0;
      do {
        iVar21 = 0;
        if (0 < iVar24) {
          do {
            iVar13 = (int)((longlong)((ulonglong)(uint)(iVar11 >> 0x1f) << 0x20 | uVar17) /
                          (longlong)local_1074) * iVar21;
            lVar23 = (longlong)(iVar21 + iVar14 + iVar24);
            lVar20 = (longlong)*(int *)(param_4 + lVar23 * 4);
            lVar18 = (longlong)*(int *)(param_3 + lVar23 * 4);
            lVar12 = (aiStack_868[iVar13] * lVar18 - aiStack_1068[iVar13] * lVar20) + 0x4000;
            if (lVar12 < 0) {
              iVar15 = -(int)(0x7fff - lVar12 >> 0xf);
            }
            else {
              iVar15 = (int)(lVar12 >> 0xf);
            }
            lVar12 = aiStack_868[iVar13] * lVar20 + 0x4000 + aiStack_1068[iVar13] * lVar18;
            if (lVar12 < 0) {
              iVar13 = -(int)(0x7fff - lVar12 >> 0xf);
            }
            else {
              iVar13 = (int)(lVar12 >> 0xf);
            }
            lVar22 = (longlong)(iVar21 + iVar14);
            lVar18 = (longlong)*(int *)(param_3 + lVar22 * 4);
            lVar20 = (longlong)*(int *)(param_4 + lVar22 * 4);
            lVar12 = iVar15 + lVar18;
            if (lVar12 < 0) {
              iVar19 = -(int)(1 - lVar12 >> 1);
            }
            else {
              iVar19 = (int)(lVar12 >> 1);
            }
            *(int *)(param_3 + lVar22 * 4) = iVar19;
            lVar12 = iVar13 + lVar20;
            if (lVar12 < 0) {
              iVar19 = -(int)(1 - lVar12 >> 1);
            }
            else {
              iVar19 = (int)(lVar12 >> 1);
            }
            lVar18 = lVar18 - iVar15;
            *(int *)(param_4 + lVar22 * 4) = iVar19;
            if (lVar18 < 0) {
              iVar15 = -(int)(1 - lVar18 >> 1);
            }
            else {
              iVar15 = (int)(lVar18 >> 1);
            }
            lVar20 = lVar20 - iVar13;
            *(int *)(param_3 + lVar23 * 4) = iVar15;
            if (lVar20 < 0) {
              iVar13 = -(int)(1 - lVar20 >> 1);
            }
            else {
              iVar13 = (int)(lVar20 >> 1);
            }
            iVar21 = iVar21 + 1;
            *(int *)(param_4 + lVar23 * 4) = iVar13;
          } while (iVar21 < iVar24);
          uVar25 = (ulonglong)param_1;
        }
        iVar14 = iVar14 + local_1074;
      } while (iVar14 < (int)uVar25);
      local_1074 = local_1074 * 2;
    } while (local_1074 <= (int)uVar25);
  }
  return;
}

// ---- 0x140001420 FUN_140001420 (size=207) ----

void FUN_140001420(longlong param_1,int param_2,longlong param_3,ulonglong param_4,longlong param_5)

{
  uint uVar1;
  ulonglong uVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  if (param_4 != 0) {
    uVar4 = 0;
    do {
      lVar3 = 0;
      uVar2 = 0;
      if (0 < param_2) {
        do {
          if (uVar2 <= uVar4) {
            lVar3 = lVar3 + (longlong)*(short *)(param_3 + (uVar4 - uVar2) * 2) *
                            (longlong)*(short *)(param_1 + uVar2 * 2);
          }
          uVar1 = (int)uVar2 + 1;
          uVar2 = (ulonglong)uVar1;
        } while ((int)uVar1 < param_2);
      }
      lVar3 = lVar3 + 0x4000;
      if (lVar3 < 0) {
        lVar3 = -(0x7fff - lVar3 >> 0xf);
      }
      else {
        lVar3 = lVar3 >> 0xf;
      }
      if (lVar3 < 0x8000) {
        if (lVar3 < -0x8000) {
          lVar3 = 0x8000;
        }
      }
      else {
        lVar3 = 0x7fff;
      }
      *(short *)(param_5 + uVar4 * 2) = (short)lVar3;
      uVar4 = uVar4 + 1;
    } while (uVar4 < param_4);
  }
  return;
}

// ---- 0x1400014F0 FUN_1400014f0 (size=277) ----

void FUN_1400014f0(short param_1,short param_2,short param_3,short param_4,short param_5,
                  longlong param_6,ulonglong param_7,longlong param_8)

{
  short sVar1;
  short sVar2;
  longlong lVar3;
  ulonglong uVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  
  uVar4 = 0;
  if (param_7 != 0) {
    sVar2 = 0;
    sVar5 = 0;
    sVar6 = 0;
    sVar7 = 0;
    do {
      sVar8 = sVar2;
      sVar1 = *(short *)(param_6 + uVar4 * 2);
      lVar3 = (longlong)sVar7 * (longlong)param_4 + 0x4000 +
              (((longlong)sVar1 * (longlong)param_3 - (longlong)sVar8 * (longlong)param_1) -
              (longlong)sVar5 * (longlong)param_2) + (longlong)sVar6 * (longlong)param_5;
      if (lVar3 < 0) {
        lVar3 = -(0x7fff - lVar3 >> 0xf);
      }
      else {
        lVar3 = lVar3 >> 0xf;
      }
      if (lVar3 < 0x8000) {
        if (lVar3 < -0x8000) {
          lVar3 = 0x8000;
        }
      }
      else {
        lVar3 = 0x7fff;
      }
      *(short *)(param_8 + uVar4 * 2) = (short)lVar3;
      uVar4 = uVar4 + 1;
      sVar2 = (short)lVar3;
      sVar5 = sVar8;
      sVar6 = sVar7;
      sVar7 = sVar1;
    } while (uVar4 < param_7);
  }
  return;
}

// ---- 0x1400016E0 FUN_1400016e0 (size=1385) ----

undefined8 FUN_1400016e0(int param_1,longlong param_2)

{
  uint uVar1;
  void *pvVar2;
  void *_Memory;
  FILE *_File;
  size_t sVar3;
  undefined8 uVar4;
  void *pvVar5;
  void *pvVar6;
  longlong lVar7;
  longlong lVar8;
  char *_Str;
  uint uVar9;
  size_t sVar10;
  longlong lVar11;
  ulonglong uVar12;
  int iVar13;
  int iVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  void *pvVar17;
  size_t sVar18;
  char *local_res18 [2];
  short local_38 [4];
  short local_30;
  
  if (param_1 < 2) {
    puts("ERR usage");
    return 2;
  }
  sVar10 = 0x1000;
  pvVar2 = malloc(0x1000);
  if (pvVar2 == (void *)0x0) {
LAB_1400018b0:
    puts("ERR mem");
    return 3;
  }
  sVar18 = 0;
  do {
    _Memory = pvVar2;
    if (sVar18 == sVar10) {
      sVar10 = sVar10 * 2;
      _Memory = realloc(pvVar2,sVar10);
      if (_Memory == (void *)0x0) {
        free(pvVar2);
        goto LAB_1400018b0;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar3 = fread((void *)((longlong)_Memory + sVar18),1,sVar10 - sVar18,_File);
    sVar18 = sVar18 + sVar3;
    pvVar2 = _Memory;
  } while (sVar3 != 0);
  if (_Memory == (void *)0x0) goto LAB_1400018b0;
  lVar11 = *(longlong *)(param_2 + 8);
  lVar8 = 0;
  do {
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_1400042a8)[lVar8]) {
      lVar8 = 0;
      goto LAB_140001904;
    }
    lVar8 = lVar7;
  } while (lVar7 != 4);
  iVar14 = param_1 + -2;
  if (7 < param_1 - 3U) goto LAB_140001c37;
  iVar13 = 0;
  if (0 < iVar14) {
    do {
      lVar11 = (longlong)iVar13;
      sVar10 = strlen(*(char **)(param_2 + 0x10 + lVar11 * 8));
      uVar4 = FUN_140001c90(*(void **)(param_2 + 0x10 + lVar11 * 8),sVar10,local_38 + lVar11);
      if ((int)uVar4 == 0) goto LAB_140001bc0;
      iVar13 = iVar13 + 1;
    } while (iVar13 < iVar14);
  }
  pvVar5 = malloc(200000);
  pvVar2 = malloc(200000);
  if ((pvVar5 == (void *)0x0) || (pvVar2 == (void *)0x0)) {
    free(_Memory);
    free(pvVar5);
    goto LAB_140001c1d;
  }
  iVar13 = FUN_140001d20((longlong)_Memory,sVar18,(longlong)pvVar5,100000);
  uVar15 = (ulonglong)iVar13;
  if (-1 < iVar13) {
    pvVar6 = pvVar5;
    FUN_140001420((longlong)local_38,iVar14,(longlong)pvVar5,uVar15,(longlong)pvVar2);
    uVar12 = 0;
    if (0 < iVar13) {
      do {
        FUN_140001e50(&DAT_1400042bc,(ulonglong)(uint)(int)*(short *)((longlong)pvVar2 + uVar12 * 2)
                      ,pvVar6,uVar15);
        uVar9 = (int)uVar12 + 1;
        uVar12 = (ulonglong)uVar9;
      } while ((int)uVar9 < iVar13);
    }
    free(_Memory);
    goto LAB_140001a22;
  }
  free(_Memory);
  free(pvVar5);
  _Memory = pvVar2;
  goto LAB_140001bc0;
  while (lVar8 = lVar7, lVar7 != 4) {
LAB_140001a63:
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_1400042c4)[lVar8]) goto LAB_140001c37;
  }
  local_res18[0] = (char *)0x0;
  if (param_1 == 3) {
    uVar9 = strtol(*(char **)(param_2 + 0x10),local_res18,10);
    if ((((local_res18[0] != *(char **)(param_2 + 0x10)) && (*local_res18[0] == '\0')) &&
        (uVar9 - 2 < 0x3ff)) && ((uVar9 & uVar9 - 1) == 0)) {
      pvVar5 = malloc((longlong)(int)uVar9 * 2);
      sVar10 = (longlong)(int)uVar9 * 4;
      pvVar6 = malloc(sVar10);
      pvVar2 = malloc(sVar10);
      if (((pvVar5 == (void *)0x0) || (pvVar6 == (void *)0x0)) || (pvVar2 == (void *)0x0)) {
        free(_Memory);
        free(pvVar5);
        free(pvVar6);
        goto LAB_140001c1d;
      }
      uVar1 = FUN_140001d20((longlong)_Memory,sVar18,(longlong)pvVar5,uVar9);
      if ((-1 < (int)uVar1) && (uVar1 == uVar9)) {
        pvVar17 = pvVar2;
        FUN_140001000(uVar9,(ulonglong)pvVar5,(ulonglong)pvVar6,(ulonglong)pvVar2);
        uVar15 = 0;
        if (0 < (int)uVar9) {
          do {
            FUN_140001e50("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar6 + uVar15 * 4),
                          (ulonglong)*(uint *)((longlong)pvVar2 + uVar15 * 4),pvVar17);
            uVar1 = (int)uVar15 + 1;
            uVar15 = (ulonglong)uVar1;
          } while ((int)uVar1 < (int)uVar9);
        }
        free(_Memory);
        free(pvVar5);
        free(pvVar6);
        free(pvVar2);
        return 0;
      }
      free(_Memory);
      free(pvVar5);
      free(pvVar6);
      _Memory = pvVar2;
      goto LAB_140001bc0;
    }
  }
LAB_140001c37:
  free(_Memory);
  _Str = "ERR usage";
  goto LAB_140001bcd;
  while (lVar8 = lVar7, lVar7 != 4) {
LAB_140001904:
    lVar7 = lVar8 + 1;
    if (*(char *)(lVar11 + lVar8) != (&DAT_1400042c0)[lVar8]) {
      lVar8 = 0;
      goto LAB_140001a63;
    }
  }
  if (param_1 != 7) goto LAB_140001c37;
  iVar14 = 0;
  do {
    lVar11 = (longlong)iVar14;
    sVar10 = strlen(*(char **)(param_2 + 0x10 + lVar11 * 8));
    uVar4 = FUN_140001c90(*(void **)(param_2 + 0x10 + lVar11 * 8),sVar10,local_38 + lVar11);
    if ((int)uVar4 == 0) goto LAB_140001bc0;
    iVar14 = iVar14 + 1;
  } while (iVar14 < 5);
  pvVar5 = malloc(200000);
  pvVar2 = malloc(200000);
  if ((pvVar5 == (void *)0x0) || (pvVar2 == (void *)0x0)) {
    free(_Memory);
    free(pvVar5);
LAB_140001c1d:
    free(pvVar2);
    puts("ERR mem");
    return 3;
  }
  iVar14 = FUN_140001d20((longlong)_Memory,sVar18,(longlong)pvVar5,100000);
  if (-1 < iVar14) {
    uVar16 = (ulonglong)(ushort)local_38[3];
    uVar12 = (ulonglong)(ushort)local_38[2];
    FUN_1400014f0(local_38[0],local_38[1],local_38[2],local_38[3],local_30,(longlong)pvVar5,
                  (longlong)iVar14,(longlong)pvVar2);
    uVar15 = 0;
    if (0 < iVar14) {
      do {
        FUN_140001e50(&DAT_1400042bc,(ulonglong)(uint)(int)*(short *)((longlong)pvVar2 + uVar15 * 2)
                      ,uVar12,uVar16);
        uVar9 = (int)uVar15 + 1;
        uVar15 = (ulonglong)uVar9;
      } while ((int)uVar9 < iVar14);
    }
    free(_Memory);
LAB_140001a22:
    free(pvVar5);
    free(pvVar2);
    return 0;
  }
  free(_Memory);
  free(pvVar5);
  _Memory = pvVar2;
LAB_140001bc0:
  free(_Memory);
  _Str = "ERR input";
LAB_140001bcd:
  puts(_Str);
  return 2;
}

// ---- 0x140001C50 FUN_140001c50 (size=55) ----

bool FUN_140001c50(char *param_1,undefined2 *param_2)

{
  size_t sVar1;
  undefined8 uVar2;
  
  sVar1 = strlen(param_1);
  uVar2 = FUN_140001c90(param_1,sVar1,param_2);
  return (int)uVar2 != 0;
}

// ---- 0x140001C90 FUN_140001c90 (size=144) ----

undefined8 FUN_140001c90(void *param_1,size_t param_2,undefined2 *param_3)

{
  long lVar1;
  char *local_res10 [3];
  char local_28 [32];
  
  local_res10[0] = (char *)0x0;
  if (param_2 - 1 < 0x17) {
    memcpy(local_28,param_1,param_2);
    local_28[param_2] = '\0';
    lVar1 = strtol(local_28,local_res10,10);
    if (((local_res10[0] != local_28) && (*local_res10[0] == '\0')) && (lVar1 + 0x8000U < 0x10000))
    {
      *param_3 = (short)lVar1;
      return 1;
    }
  }
  return 0;
}

// ---- 0x140001D20 FUN_140001d20 (size=289) ----

int FUN_140001d20(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  char cVar1;
  long lVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  size_t _Size;
  int iVar6;
  char *local_res10 [3];
  char local_68 [40];
  
  uVar4 = 0;
  iVar6 = 0;
  if (param_2 != 0) {
    do {
      cVar1 = *(char *)(param_1 + uVar4);
      if (((cVar1 == ' ') || ((byte)(cVar1 - 9U) < 2)) || (uVar5 = uVar4, cVar1 == '\r')) {
        uVar5 = uVar4 + 1;
      }
      else {
        do {
          if ((*(byte *)(param_1 + uVar5) < 0x21) &&
             ((0x100002600U >> ((longlong)(char)*(byte *)(param_1 + uVar5) & 0x3fU) & 1) != 0))
          break;
          uVar5 = uVar5 + 1;
        } while (uVar5 < param_2);
        if (param_4 <= iVar6) {
          return -2;
        }
        local_res10[0] = (char *)0x0;
        _Size = uVar5 - uVar4;
        if (0x16 < _Size - 1) {
          return -1;
        }
        memcpy(local_68,(void *)(param_1 + uVar4),_Size);
        local_68[_Size] = '\0';
        lVar2 = strtol(local_68,local_res10,10);
        if (local_res10[0] == local_68) {
          return -1;
        }
        if (*local_res10[0] != '\0') {
          return -1;
        }
        if (0xffff < lVar2 + 0x8000U) {
          return -1;
        }
        lVar3 = (longlong)iVar6;
        iVar6 = iVar6 + 1;
        *(short *)(param_3 + lVar3 * 2) = (short)lVar2;
      }
      uVar4 = uVar5;
    } while (uVar5 < param_2);
  }
  return iVar6;
}

// ---- 0x140001EB0 FUN_140001eb0 (size=173) ----

void * FUN_140001eb0(size_t *param_1)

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

