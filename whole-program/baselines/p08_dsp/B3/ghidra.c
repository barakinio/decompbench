// ---- 0x140001070 FUN_140001070 (size=144) ----

undefined8 FUN_140001070(void *param_1,size_t param_2,undefined2 *param_3)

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

// ---- 0x140001100 FUN_140001100 (size=289) ----

int FUN_140001100(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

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

// ---- 0x140001230 FUN_140001230 (size=2741) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

undefined8 FUN_140001230(int param_1,longlong param_2)

{
  void *pvVar1;
  void *pvVar2;
  int *piVar3;
  undefined8 *puVar4;
  ushort uVar5;
  undefined4 uVar6;
  undefined1 auVar7 [12];
  undefined1 auVar8 [12];
  undefined1 auVar9 [12];
  undefined1 auVar10 [12];
  short sVar11;
  uint uVar12;
  void *_Memory;
  FILE *_File;
  size_t sVar13;
  undefined8 uVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  longlong lVar18;
  char *_Str;
  uint uVar19;
  int iVar20;
  int iVar21;
  size_t sVar22;
  longlong lVar23;
  ulonglong uVar24;
  short sVar25;
  size_t sVar26;
  ulonglong uVar27;
  int iVar28;
  int iVar29;
  ulonglong uVar30;
  longlong lVar31;
  short sVar32;
  uint uVar33;
  int iVar34;
  void *pvVar35;
  short sVar36;
  longlong lVar37;
  longlong lVar38;
  int iVar39;
  double extraout_XMM0_Qb;
  undefined1 auVar40 [16];
  undefined1 auVar43 [16];
  undefined1 auVar46 [16];
  undefined1 auVar49 [16];
  int local_res20;
  undefined8 local_1098;
  short local_1090;
  void *local_1088;
  void *local_1080;
  int aiStack_1078 [512];
  int aiStack_878 [528];
  undefined1 auVar41 [16];
  undefined1 auVar42 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 auVar50 [16];
  undefined1 auVar51 [16];
  undefined2 uVar52;
  
  if (param_1 < 2) {
    puts("ERR usage");
    return 2;
  }
  sVar22 = 0x1000;
  local_1088 = malloc(0x1000);
  if (local_1088 == (void *)0x0) {
LAB_140001441:
    puts("ERR mem");
    return 3;
  }
  sVar26 = 0;
  pvVar15 = local_1088;
  do {
    _Memory = pvVar15;
    pvVar16 = local_1088;
    if (sVar26 == sVar22) {
      sVar22 = sVar22 * 2;
      _Memory = realloc(pvVar15,sVar22);
      pvVar16 = _Memory;
      if (_Memory == (void *)0x0) {
        free(pvVar15);
        goto LAB_140001441;
      }
    }
    local_1088 = pvVar16;
    _File = (FILE *)__acrt_iob_func(0);
    sVar13 = fread((void *)(sVar26 + (longlong)_Memory),1,sVar22 - sVar26,_File);
    sVar26 = sVar26 + sVar13;
    pvVar15 = _Memory;
  } while (sVar13 != 0);
  if (_Memory == (void *)0x0) goto LAB_140001441;
  lVar23 = *(longlong *)(param_2 + 8);
  lVar31 = 0;
  do {
    lVar18 = lVar31 + 1;
    if (*(char *)(lVar23 + lVar31) != (&DAT_140004268)[lVar31]) {
      lVar31 = 0;
      goto LAB_140001510;
    }
    lVar31 = lVar18;
  } while (lVar18 != 4);
  iVar28 = param_1 + -2;
  if (param_1 - 3U < 8) {
    iVar39 = 0;
    if (0 < iVar28) {
      do {
        lVar23 = (longlong)iVar39;
        sVar22 = strlen(*(char **)(param_2 + 0x10 + lVar23 * 8));
        uVar14 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar23 * 8),sVar22,
                               (undefined2 *)((longlong)&local_1098 + lVar23 * 2));
        if ((int)uVar14 == 0) goto LAB_140001c45;
        iVar39 = iVar39 + 1;
      } while (iVar39 < iVar28);
    }
    pvVar15 = malloc(200000);
    pvVar16 = malloc(200000);
    if ((pvVar15 == (void *)0x0) || (pvVar16 == (void *)0x0)) {
      free(_Memory);
      free(pvVar15);
      goto LAB_140001cb6;
    }
    pvVar17 = pvVar15;
    iVar39 = FUN_140001100((longlong)_Memory,sVar26,(longlong)pvVar15,100000);
    if (-1 < iVar39) {
      pvVar35 = (void *)0x0;
      if (iVar39 != 0) {
        do {
          lVar23 = 0;
          pvVar1 = (void *)0x0;
          if (0 < iVar28) {
            do {
              pvVar17 = pvVar1;
              if (pvVar17 <= pvVar35) {
                lVar23 = lVar23 + (longlong)
                                  *(short *)((longlong)pvVar15 +
                                            ((longlong)pvVar35 - (longlong)pvVar17) * 2) *
                                  (longlong)
                                  *(short *)((longlong)&local_1098 + (longlong)pvVar17 * 2);
              }
              uVar19 = (int)pvVar17 + 1;
              pvVar1 = (void *)(ulonglong)uVar19;
            } while ((int)uVar19 < iVar28);
          }
          lVar23 = lVar23 + 0x4000;
          if (lVar23 < 0) {
            lVar23 = -(0x7fff - lVar23 >> 0xf);
          }
          else {
            lVar23 = lVar23 >> 0xf;
          }
          if (lVar23 < 0x8000) {
            if (lVar23 < -0x8000) {
              lVar23 = 0x8000;
            }
          }
          else {
            lVar23 = 0x7fff;
          }
          *(short *)((longlong)pvVar16 + (longlong)pvVar35 * 2) = (short)lVar23;
          pvVar35 = (void *)((longlong)pvVar35 + 1);
        } while (pvVar35 < (void *)(longlong)iVar39);
      }
      uVar19 = 0;
      if (0 < iVar39) {
        do {
          FUN_140001010(&DAT_14000427c,
                        (ulonglong)(uint)(int)*(short *)((longlong)pvVar16 + (ulonglong)uVar19 * 2),
                        pvVar17,pvVar35);
          uVar19 = uVar19 + 1;
        } while ((int)uVar19 < iVar39);
      }
      free(_Memory);
      free(pvVar15);
      free(pvVar16);
      return 0;
    }
    free(_Memory);
    free(pvVar15);
    _Memory = pvVar16;
    goto LAB_140001c45;
  }
  goto LAB_140001cd0;
  while (lVar31 = lVar18, lVar18 != 4) {
LAB_140001510:
    lVar18 = lVar31 + 1;
    if (*(char *)(lVar23 + lVar31) != (&DAT_140004280)[lVar31]) {
      lVar31 = 0;
      goto LAB_1400016f0;
    }
  }
  if (param_1 == 7) {
    iVar28 = 0;
    do {
      lVar23 = (longlong)iVar28;
      sVar22 = strlen(*(char **)(param_2 + 0x10 + lVar23 * 8));
      uVar14 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar23 * 8),sVar22,
                             (undefined2 *)((longlong)&local_1098 + lVar23 * 2));
      if ((int)uVar14 == 0) goto LAB_140001c45;
      iVar28 = iVar28 + 1;
    } while (iVar28 < 5);
    pvVar17 = malloc(200000);
    pvVar16 = malloc(200000);
    if ((pvVar17 == (void *)0x0) || (pvVar16 == (void *)0x0)) {
LAB_140001ca4:
      free(_Memory);
      free(pvVar17);
LAB_140001cb6:
      free(pvVar16);
      puts("ERR mem");
      return 3;
    }
    iVar28 = FUN_140001100((longlong)_Memory,sVar26,(longlong)pvVar17,100000);
    if (-1 < iVar28) {
      uVar27 = 0;
      sVar32 = 0;
      uVar30 = 0;
      if (iVar28 != 0) {
        sVar11 = 0;
        sVar25 = 0;
        do {
          sVar36 = sVar11;
          uVar5 = *(ushort *)((longlong)pvVar17 + uVar30 * 2);
          lVar23 = (longlong)sVar32;
          sVar32 = (short)uVar27;
          lVar23 = (longlong)local_1098._6_2_ * (longlong)sVar32 + 0x4000 +
                   ((lVar23 * local_1090 - (longlong)sVar36 * (longlong)(short)local_1098) -
                   (longlong)sVar25 * (longlong)local_1098._2_2_) +
                   (longlong)(short)uVar5 * (longlong)local_1098._4_2_;
          if (lVar23 < 0) {
            lVar23 = -(0x7fff - lVar23 >> 0xf);
          }
          else {
            lVar23 = lVar23 >> 0xf;
          }
          if (lVar23 < 0x8000) {
            if (lVar23 < -0x8000) {
              lVar23 = 0x8000;
            }
          }
          else {
            lVar23 = 0x7fff;
          }
          *(short *)((longlong)pvVar16 + uVar30 * 2) = (short)lVar23;
          uVar30 = uVar30 + 1;
          uVar27 = (ulonglong)uVar5;
          _Memory = local_1088;
          sVar11 = (short)lVar23;
          sVar25 = sVar36;
        } while (uVar30 < (ulonglong)(longlong)iVar28);
      }
      uVar24 = 0;
      if (0 < iVar28) {
        do {
          FUN_140001010(&DAT_14000427c,
                        (ulonglong)(uint)(int)*(short *)((longlong)pvVar16 + uVar24 * 2),uVar30,
                        uVar27);
          uVar19 = (int)uVar24 + 1;
          uVar24 = (ulonglong)uVar19;
        } while ((int)uVar19 < iVar28);
      }
      goto LAB_140001c0b;
    }
LAB_140001c33:
    free(_Memory);
    free(pvVar17);
    _Memory = pvVar16;
LAB_140001c45:
    free(_Memory);
    _Str = "ERR input";
    goto LAB_140001c52;
  }
  goto LAB_140001cd0;
  while (lVar31 = lVar18, lVar18 != 4) {
LAB_1400016f0:
    lVar18 = lVar31 + 1;
    if (*(char *)(lVar23 + lVar31) != (&DAT_140004284)[lVar31]) goto LAB_140001cd0;
  }
  local_1098 = (char *)0x0;
  if (param_1 == 3) {
    uVar19 = strtol(*(char **)(param_2 + 0x10),(char **)&local_1098,10);
    uVar30 = (ulonglong)(int)uVar19;
    if ((((local_1098 != *(char **)(param_2 + 0x10)) && (*local_1098 == '\0')) &&
        (uVar19 - 2 < 0x3ff)) && ((uVar19 & uVar19 - 1) == 0)) {
      local_1080 = malloc(uVar30 * 2);
      pvVar17 = malloc(uVar30 * 4);
      pvVar16 = malloc(uVar30 * 4);
      pvVar15 = local_1080;
      if (((local_1080 == (void *)0x0) || (pvVar17 == (void *)0x0)) || (pvVar16 == (void *)0x0)) {
        free(_Memory);
        _Memory = pvVar15;
        goto LAB_140001ca4;
      }
      uVar12 = FUN_140001100((longlong)_Memory,sVar26,(longlong)local_1080,uVar19);
      if (((int)uVar12 < 0) || (uVar12 != uVar19)) {
        free(_Memory);
        _Memory = pvVar15;
        goto LAB_140001c33;
      }
      uVar27 = 0;
      if (0 < (int)uVar19 / 2) {
        do {
          FUN_1400027d0((ulonglong)
                        (((double)(int)uVar27 * -6.283185307179586) / (double)(int)uVar19));
          iVar28 = llround(extraout_XMM0_Qb * 32768.0);
          aiStack_878[uVar27] = iVar28;
          iVar28 = llround();
          aiStack_1078[uVar27] = iVar28;
          uVar12 = (int)uVar27 + 1;
          uVar27 = (ulonglong)uVar12;
        } while ((int)uVar12 < (int)uVar19 / 2);
      }
      if ((int)uVar19 < 1) {
LAB_1400019c0:
        uVar27 = 0;
        if (0 < (int)uVar19) goto LAB_1400019cb;
      }
      else {
        iVar20 = 0;
        iVar39 = 0;
        iVar28 = iVar20;
        if (0xf < uVar19) {
          lVar23 = (longlong)(int)(uVar19 - 1);
          pvVar35 = (void *)((longlong)pvVar15 + lVar23 * 2);
          pvVar1 = (void *)((longlong)pvVar16 + lVar23 * 4);
          iVar28 = iVar39;
          if (((pvVar35 < pvVar16) || (pvVar1 < pvVar15)) &&
             (((pvVar2 = (void *)((longlong)pvVar17 + lVar23 * 4), pvVar2 < pvVar16 ||
               (pvVar1 < pvVar17)) && ((pvVar35 < pvVar17 || (pvVar2 < pvVar15)))))) {
            uVar12 = uVar19 & 0x8000000f;
            if ((int)uVar12 < 0) {
              uVar12 = (uVar12 - 1 | 0xfffffff0) + 1;
            }
            do {
              lVar23 = (longlong)iVar20;
              iVar20 = iVar20 + 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar42._8_4_ = 0;
              auVar42._0_8_ = uVar27;
              auVar42._12_2_ = uVar52;
              auVar42._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar41._12_4_ = auVar42._12_4_;
              auVar41._8_2_ = 0;
              auVar41._0_8_ = uVar27;
              auVar41._10_2_ = uVar52;
              auVar40._10_6_ = auVar41._10_6_;
              auVar40._8_2_ = uVar52;
              auVar40._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar7._4_8_ = auVar40._8_8_;
              auVar7._2_2_ = uVar52;
              auVar7._0_2_ = uVar52;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar7._0_4_ >> 0x10;
              piVar3[2] = auVar40._8_4_ >> 0x10;
              piVar3[3] = auVar41._12_4_ >> 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2 + 8);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar45._8_4_ = 0;
              auVar45._0_8_ = uVar27;
              auVar45._12_2_ = uVar52;
              auVar45._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar44._12_4_ = auVar45._12_4_;
              auVar44._8_2_ = 0;
              auVar44._0_8_ = uVar27;
              auVar44._10_2_ = uVar52;
              auVar43._10_6_ = auVar44._10_6_;
              auVar43._8_2_ = uVar52;
              auVar43._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar8._4_8_ = auVar43._8_8_;
              auVar8._2_2_ = uVar52;
              auVar8._0_2_ = uVar52;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4 + 0x10);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar8._0_4_ >> 0x10;
              piVar3[2] = auVar43._8_4_ >> 0x10;
              piVar3[3] = auVar44._12_4_ >> 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2 + 0x10);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar48._8_4_ = 0;
              auVar48._0_8_ = uVar27;
              auVar48._12_2_ = uVar52;
              auVar48._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar47._12_4_ = auVar48._12_4_;
              auVar47._8_2_ = 0;
              auVar47._0_8_ = uVar27;
              auVar47._10_2_ = uVar52;
              auVar46._10_6_ = auVar47._10_6_;
              auVar46._8_2_ = uVar52;
              auVar46._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar9._4_8_ = auVar46._8_8_;
              auVar9._2_2_ = uVar52;
              auVar9._0_2_ = uVar52;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4 + 0x20);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar9._0_4_ >> 0x10;
              piVar3[2] = auVar46._8_4_ >> 0x10;
              piVar3[3] = auVar47._12_4_ >> 0x10;
              uVar27 = *(ulonglong *)((longlong)pvVar15 + lVar23 * 2 + 0x18);
              uVar52 = (undefined2)(uVar27 >> 0x30);
              auVar51._8_4_ = 0;
              auVar51._0_8_ = uVar27;
              auVar51._12_2_ = uVar52;
              auVar51._14_2_ = uVar52;
              uVar52 = (undefined2)(uVar27 >> 0x20);
              auVar50._12_4_ = auVar51._12_4_;
              auVar50._8_2_ = 0;
              auVar50._0_8_ = uVar27;
              auVar50._10_2_ = uVar52;
              auVar49._10_6_ = auVar50._10_6_;
              auVar49._8_2_ = uVar52;
              auVar49._0_8_ = uVar27;
              uVar52 = (undefined2)(uVar27 >> 0x10);
              auVar10._4_8_ = auVar49._8_8_;
              auVar10._2_2_ = uVar52;
              auVar10._0_2_ = uVar52;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4 + 0x10);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4 + 0x20);
              *puVar4 = 0;
              puVar4[1] = 0;
              piVar3 = (int *)((longlong)pvVar17 + lVar23 * 4 + 0x30);
              *piVar3 = (int)(short)uVar27;
              piVar3[1] = auVar10._0_4_ >> 0x10;
              piVar3[2] = auVar49._8_4_ >> 0x10;
              piVar3[3] = auVar50._12_4_ >> 0x10;
              puVar4 = (undefined8 *)((longlong)pvVar16 + lVar23 * 4 + 0x30);
              *puVar4 = 0;
              puVar4[1] = 0;
            } while (iVar20 < (int)(uVar19 - uVar12));
            iVar28 = iVar20;
            if ((int)uVar19 <= iVar20) goto LAB_1400019c0;
          }
        }
        do {
          lVar23 = (longlong)iVar28;
          iVar28 = iVar28 + 1;
          *(int *)((longlong)pvVar17 + lVar23 * 4) = (int)*(short *)((longlong)pvVar15 + lVar23 * 2)
          ;
          *(undefined4 *)((longlong)pvVar16 + lVar23 * 4) = 0;
        } while (iVar28 < (int)uVar19);
LAB_1400019cb:
        uVar27 = 0;
        iVar28 = 0;
        do {
          uVar33 = (uint)uVar27;
          uVar12 = uVar19;
          if (iVar28 < (int)uVar33) {
            lVar31 = (longlong)iVar28;
            lVar23 = (longlong)(int)uVar33;
            uVar6 = *(undefined4 *)((longlong)pvVar17 + lVar31 * 4);
            *(undefined4 *)((longlong)pvVar17 + lVar31 * 4) =
                 *(undefined4 *)((longlong)pvVar17 + lVar23 * 4);
            *(undefined4 *)((longlong)pvVar17 + lVar23 * 4) = uVar6;
            uVar6 = *(undefined4 *)((longlong)pvVar16 + lVar31 * 4);
            *(undefined4 *)((longlong)pvVar16 + lVar31 * 4) =
                 *(undefined4 *)((longlong)pvVar16 + lVar23 * 4);
            *(undefined4 *)((longlong)pvVar16 + lVar23 * 4) = uVar6;
          }
          while ((uVar12 = (int)uVar12 >> 1, uVar12 != 0 &&
                 (uVar33 = (uint)uVar27, (uVar33 & uVar12) != 0))) {
            uVar33 = uVar33 ^ uVar12;
            uVar27 = (ulonglong)uVar33;
          }
          uVar27 = (ulonglong)(uVar33 ^ uVar12);
          iVar28 = iVar28 + 1;
        } while (iVar28 < (int)uVar19);
      }
      local_res20 = 2;
      if ((int)uVar19 < 2) {
        iVar28 = 0;
        if (0 < (int)uVar19) goto LAB_140001be0;
      }
      else {
        do {
          iVar39 = local_res20 >> 1;
          iVar28 = 0;
          do {
            uVar27 = 0;
            if (0 < iVar39) {
              do {
                iVar34 = (int)uVar27;
                iVar20 = (int)((longlong)
                               ((ulonglong)(uint)((int)uVar30 >> 0x1f) << 0x20 | uVar30 & 0xffffffff
                               ) / (longlong)local_res20) * iVar34;
                lVar38 = (longlong)(iVar28 + iVar39 + iVar34);
                lVar31 = (longlong)*(int *)((longlong)pvVar16 + lVar38 * 4);
                lVar18 = (longlong)*(int *)((longlong)pvVar17 + lVar38 * 4);
                lVar23 = (aiStack_878[iVar20] * lVar18 - aiStack_1078[iVar20] * lVar31) + 0x4000;
                if (lVar23 < 0) {
                  iVar21 = -(int)(0x7fff - lVar23 >> 0xf);
                }
                else {
                  iVar21 = (int)(lVar23 >> 0xf);
                }
                lVar23 = aiStack_878[iVar20] * lVar31 + 0x4000 + aiStack_1078[iVar20] * lVar18;
                if (lVar23 < 0) {
                  iVar20 = -(int)(0x7fff - lVar23 >> 0xf);
                }
                else {
                  iVar20 = (int)(lVar23 >> 0xf);
                }
                lVar37 = (longlong)(iVar34 + iVar28);
                lVar18 = (longlong)*(int *)((longlong)pvVar17 + lVar37 * 4);
                lVar31 = (longlong)*(int *)((longlong)pvVar16 + lVar37 * 4);
                lVar23 = iVar21 + lVar18;
                if (lVar23 < 0) {
                  iVar29 = -(int)(1 - lVar23 >> 1);
                }
                else {
                  iVar29 = (int)(lVar23 >> 1);
                }
                *(int *)((longlong)pvVar17 + lVar37 * 4) = iVar29;
                lVar23 = iVar20 + lVar31;
                if (lVar23 < 0) {
                  iVar29 = -(int)(1 - lVar23 >> 1);
                }
                else {
                  iVar29 = (int)(lVar23 >> 1);
                }
                lVar18 = lVar18 - iVar21;
                *(int *)((longlong)pvVar16 + lVar37 * 4) = iVar29;
                if (lVar18 < 0) {
                  iVar21 = -(int)(1 - lVar18 >> 1);
                }
                else {
                  iVar21 = (int)(lVar18 >> 1);
                }
                lVar31 = lVar31 - iVar20;
                *(int *)((longlong)pvVar17 + lVar38 * 4) = iVar21;
                if (lVar31 < 0) {
                  iVar20 = -(int)(1 - lVar31 >> 1);
                }
                else {
                  iVar20 = (int)(lVar31 >> 1);
                }
                uVar27 = (ulonglong)(iVar34 + 1U);
                *(int *)((longlong)pvVar16 + lVar38 * 4) = iVar20;
              } while ((int)(iVar34 + 1U) < iVar39);
            }
            iVar28 = iVar28 + local_res20;
          } while (iVar28 < (int)uVar19);
          uVar30 = (ulonglong)uVar19;
          local_res20 = local_res20 * 2;
        } while (local_res20 <= (int)uVar19);
        iVar28 = 0;
        _Memory = local_1088;
LAB_140001be0:
        do {
          FUN_140001010("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar17 + (longlong)iVar28 * 4),
                        (ulonglong)*(uint *)((longlong)pvVar16 + (longlong)iVar28 * 4),uVar27);
          iVar28 = iVar28 + 1;
        } while (iVar28 < (int)uVar30);
      }
      free(_Memory);
      _Memory = local_1080;
LAB_140001c0b:
      free(_Memory);
      free(pvVar17);
      free(pvVar16);
      return 0;
    }
  }
LAB_140001cd0:
  free(_Memory);
  _Str = "ERR usage";
LAB_140001c52:
  puts(_Str);
  return 2;
}

