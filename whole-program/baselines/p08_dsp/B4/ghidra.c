// ---- 0x140001070 FUN_140001070 (size=163) ----

void FUN_140001070(void *param_1,size_t param_2,undefined2 *param_3)

{
  long lVar1;
  undefined1 auStack_58 [32];
  char *local_38;
  char local_30 [24];
  ulonglong local_18;
  
  local_18 = DAT_140006000 ^ (ulonglong)auStack_58;
  local_38 = (char *)0x0;
  if (param_2 - 1 < 0x17) {
    memcpy(local_30,param_1,param_2);
    local_30[param_2] = '\0';
    lVar1 = strtol(local_30,&local_38,10);
    if (((local_38 != local_30) && (*local_38 == '\0')) && (lVar1 + 0x8000U < 0x10000)) {
      *param_3 = (short)lVar1;
    }
  }
  FUN_140001dc0(local_18 ^ (ulonglong)auStack_58);
  return;
}

// ---- 0x140001120 FUN_140001120 (size=308) ----

void FUN_140001120(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  char cVar1;
  long lVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  size_t _Size;
  int iVar6;
  undefined1 auStack_88 [32];
  char *local_68;
  char local_60 [24];
  ulonglong local_48;
  
  local_48 = DAT_140006000 ^ (ulonglong)auStack_88;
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
        if (param_4 <= iVar6) break;
        local_68 = (char *)0x0;
        _Size = uVar5 - uVar4;
        if (0x16 < _Size - 1) break;
        memcpy(local_60,(void *)(param_1 + uVar4),_Size);
        local_60[_Size] = '\0';
        lVar2 = strtol(local_60,&local_68,10);
        if (((local_68 == local_60) || (*local_68 != '\0')) || (0xffff < lVar2 + 0x8000U)) break;
        lVar3 = (longlong)iVar6;
        iVar6 = iVar6 + 1;
        *(short *)(param_3 + lVar3 * 2) = (short)lVar2;
      }
      uVar4 = uVar5;
    } while (uVar5 < param_2);
  }
  FUN_140001dc0(local_48 ^ (ulonglong)auStack_88);
  return;
}

// ---- 0x140001260 FUN_140001260 (size=2891) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001260(int param_1,longlong param_2)

{
  void *pvVar1;
  void *pvVar2;
  int *piVar3;
  undefined8 *puVar4;
  ushort uVar5;
  undefined4 uVar6;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [12];
  undefined1 auVar11 [12];
  undefined1 auVar12 [12];
  undefined1 auVar13 [12];
  short sVar14;
  int iVar15;
  uint uVar16;
  void *pvVar17;
  FILE *_File;
  size_t sVar18;
  void *pvVar19;
  void *_Memory;
  int iVar20;
  int iVar21;
  longlong lVar22;
  char *_Str;
  uint uVar23;
  size_t sVar24;
  longlong lVar25;
  short sVar26;
  size_t sVar27;
  ulonglong uVar28;
  int iVar29;
  int iVar30;
  void *pvVar31;
  ulonglong uVar32;
  longlong lVar33;
  ulonglong uVar34;
  short sVar35;
  uint uVar36;
  void *pvVar37;
  short sVar38;
  longlong lVar39;
  longlong lVar40;
  short sVar41;
  int iVar42;
  double extraout_XMM0_Qb;
  undefined1 auVar43 [16];
  undefined1 auVar46 [16];
  undefined1 auVar49 [16];
  undefined1 auVar52 [16];
  undefined1 auStack_10c8 [32];
  int local_10a8;
  uint local_10a4;
  undefined8 local_10a0;
  short local_1098;
  void *local_1090;
  int aiStack_1088 [512];
  int aiStack_888 [512];
  char *local_88;
  ulonglong local_80 [2];
  ulonglong local_70;
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 auVar50 [16];
  undefined1 auVar51 [16];
  undefined1 auVar53 [16];
  undefined1 auVar54 [16];
  undefined2 uVar55;
  
  local_70 = DAT_140006000 ^ (ulonglong)auStack_10c8;
  if (param_1 < 2) {
    puts("ERR usage");
    goto LAB_140001cfd;
  }
  sVar24 = 0x1000;
  local_1090 = malloc(0x1000);
  if (local_1090 != (void *)0x0) {
    sVar27 = 0;
    pvVar19 = local_1090;
    do {
      pvVar17 = pvVar19;
      pvVar31 = local_1090;
      if (sVar27 == sVar24) {
        sVar24 = sVar24 * 2;
        pvVar17 = realloc(pvVar19,sVar24);
        pvVar31 = pvVar17;
        if (pvVar17 == (void *)0x0) {
          free(pvVar19);
          goto LAB_140001484;
        }
      }
      local_1090 = pvVar31;
      _File = (FILE *)__acrt_iob_func(0);
      sVar18 = fread((void *)(sVar27 + (longlong)pvVar17),1,sVar24 - sVar27,_File);
      sVar27 = sVar27 + sVar18;
      pvVar19 = pvVar17;
    } while (sVar18 != 0);
    if (pvVar17 != (void *)0x0) {
      lVar25 = *(longlong *)(param_2 + 8);
      lVar33 = 0;
      do {
        lVar22 = lVar33 + 1;
        if (*(char *)(lVar25 + lVar33) != (&DAT_140004298)[lVar33]) {
          lVar33 = 0;
          goto LAB_140001560;
        }
        lVar33 = lVar22;
      } while (lVar22 != 4);
      iVar29 = param_1 + -2;
      if (7 < param_1 - 3U) goto LAB_140001d8b;
      iVar42 = 0;
      if (0 < iVar29) {
        do {
          lVar25 = (longlong)iVar42;
          sVar24 = strlen(*(char **)(param_2 + 0x10 + lVar25 * 8));
          iVar15 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar25 * 8),sVar24,
                                 (undefined2 *)((longlong)local_80 + lVar25 * 2));
          if (iVar15 == 0) goto LAB_140001759;
          iVar42 = iVar42 + 1;
        } while (iVar42 < iVar29);
      }
      pvVar19 = malloc(200000);
      _Memory = malloc(200000);
      if ((pvVar19 == (void *)0x0) || (_Memory == (void *)0x0)) {
        free(pvVar17);
        free(pvVar19);
        goto LAB_140001d6e;
      }
      pvVar31 = pvVar19;
      iVar42 = FUN_140001120((longlong)pvVar17,sVar27,(longlong)pvVar19,100000);
      if (iVar42 < 0) {
        free(pvVar17);
        free(pvVar19);
        free(_Memory);
        _Str = "ERR input";
        goto LAB_140001d9b;
      }
      pvVar37 = (void *)0x0;
      if (iVar42 != 0) {
        do {
          lVar25 = 0;
          pvVar1 = (void *)0x0;
          if (0 < iVar29) {
            do {
              pvVar31 = pvVar1;
              if (pvVar31 <= pvVar37) {
                lVar25 = lVar25 + (longlong)
                                  *(short *)((longlong)pvVar19 +
                                            ((longlong)pvVar37 - (longlong)pvVar31) * 2) *
                                  (longlong)*(short *)((longlong)local_80 + (longlong)pvVar31 * 2);
              }
              uVar23 = (int)pvVar31 + 1;
              pvVar1 = (void *)(ulonglong)uVar23;
            } while ((int)uVar23 < iVar29);
          }
          lVar25 = lVar25 + 0x4000;
          if (lVar25 < 0) {
            lVar25 = -(0x7fff - lVar25 >> 0xf);
          }
          else {
            lVar25 = lVar25 >> 0xf;
          }
          if (lVar25 < 0x8000) {
            if (lVar25 < -0x8000) {
              lVar25 = 0x8000;
            }
          }
          else {
            lVar25 = 0x7fff;
          }
          *(short *)((longlong)_Memory + (longlong)pvVar37 * 2) = (short)lVar25;
          pvVar37 = (void *)((longlong)pvVar37 + 1);
        } while (pvVar37 < (void *)(longlong)iVar42);
      }
      uVar23 = 0;
      if (0 < iVar42) {
        do {
          FUN_140001010(&DAT_1400042ac,
                        (ulonglong)(uint)(int)*(short *)((longlong)_Memory + (ulonglong)uVar23 * 2),
                        pvVar31,pvVar37);
          uVar23 = uVar23 + 1;
        } while ((int)uVar23 < iVar42);
      }
      free(pvVar17);
      free(pvVar19);
      goto LAB_140001ccd;
    }
  }
LAB_140001484:
  puts("ERR mem");
  goto LAB_140001cfd;
  while (lVar33 = lVar22, lVar22 != 4) {
LAB_140001560:
    lVar22 = lVar33 + 1;
    if (*(char *)(lVar25 + lVar33) != (&DAT_1400042b0)[lVar33]) {
      lVar33 = 0;
      goto LAB_140001780;
    }
  }
  if (param_1 != 7) goto LAB_140001d8b;
  iVar29 = 0;
  do {
    lVar25 = (longlong)iVar29;
    sVar24 = strlen(*(char **)(param_2 + 0x10 + lVar25 * 8));
    iVar42 = FUN_140001070(*(void **)(param_2 + 0x10 + lVar25 * 8),sVar24,
                           (undefined2 *)((longlong)&local_10a0 + lVar25 * 2));
    if (iVar42 == 0) goto LAB_140001759;
    iVar29 = iVar29 + 1;
  } while (iVar29 < 5);
  pvVar19 = malloc(200000);
  _Memory = malloc(200000);
  if ((pvVar19 == (void *)0x0) || (_Memory == (void *)0x0)) {
LAB_140001d5c:
    free(pvVar17);
    free(pvVar19);
LAB_140001d6e:
    free(_Memory);
    puts("ERR mem");
    goto LAB_140001cfd;
  }
  iVar29 = FUN_140001120((longlong)pvVar17,sVar27,(longlong)pvVar19,100000);
  if (iVar29 < 0) {
    free(pvVar17);
    free(pvVar19);
    free(_Memory);
    _Str = "ERR input";
    goto LAB_140001d9b;
  }
  uVar28 = 0;
  uVar32 = 0;
  if (iVar29 != 0) {
    local_80[0] = (ulonglong)local_10a0._4_2_;
    local_88 = (char *)(longlong)local_10a0._2_2_;
    sVar14 = 0;
    sVar41 = 0;
    sVar26 = 0;
    do {
      sVar38 = sVar14;
      uVar5 = *(ushort *)((longlong)pvVar19 + uVar32 * 2);
      sVar35 = (short)uVar28;
      lVar25 = (longlong)local_1098 * (longlong)sVar26 +
               (((longlong)(short)uVar5 * local_80[0] -
                (longlong)sVar38 * (longlong)(short)local_10a0) -
               (longlong)sVar41 * (longlong)local_88) +
               (longlong)sVar35 * (longlong)local_10a0._6_2_ + 0x4000;
      if (lVar25 < 0) {
        lVar25 = -(0x7fff - lVar25 >> 0xf);
      }
      else {
        lVar25 = lVar25 >> 0xf;
      }
      if (lVar25 < 0x8000) {
        if (lVar25 < -0x8000) {
          lVar25 = 0x8000;
        }
      }
      else {
        lVar25 = 0x7fff;
      }
      *(short *)((longlong)_Memory + uVar32 * 2) = (short)lVar25;
      uVar32 = uVar32 + 1;
      uVar28 = (ulonglong)uVar5;
      sVar14 = (short)lVar25;
      sVar41 = sVar38;
      sVar26 = sVar35;
    } while (uVar32 < (ulonglong)(longlong)iVar29);
  }
  uVar34 = 0;
  pvVar17 = local_1090;
  if (0 < iVar29) {
    do {
      FUN_140001010(&DAT_1400042ac,(ulonglong)(uint)(int)*(short *)((longlong)_Memory + uVar34 * 2),
                    uVar32,uVar28);
      uVar23 = (int)uVar34 + 1;
      uVar34 = (ulonglong)uVar23;
      pvVar17 = local_1090;
    } while ((int)uVar23 < iVar29);
  }
LAB_140001cbb:
  free(pvVar17);
  free(pvVar19);
LAB_140001ccd:
  free(_Memory);
  goto LAB_140001cfd;
LAB_140001759:
  free(pvVar17);
  _Str = "ERR input";
  goto LAB_140001d9b;
  while (lVar33 = lVar22, lVar22 != 4) {
LAB_140001780:
    lVar22 = lVar33 + 1;
    if (*(char *)(lVar25 + lVar33) != (&DAT_1400042b4)[lVar33]) goto LAB_140001d8b;
  }
  local_88 = (char *)0x0;
  if (param_1 == 3) {
    uVar23 = strtol(*(char **)(param_2 + 0x10),&local_88,10);
    uVar32 = (ulonglong)(int)uVar23;
    local_10a4 = uVar23;
    if ((((local_88 != *(char **)(param_2 + 0x10)) && (*local_88 == '\0')) && (uVar23 - 2 < 0x3ff))
       && ((uVar23 & uVar23 - 1) == 0)) {
      local_80[0] = 2;
      auVar7._8_8_ = 0;
      auVar7._0_8_ = uVar32;
      sVar24 = SUB168(ZEXT816(2) * auVar7,0);
      if (SUB168(ZEXT816(2) * auVar7,8) != 0) {
        sVar24 = 0xffffffffffffffff;
      }
      local_10a0 = malloc(sVar24);
      auVar8._8_8_ = 0;
      auVar8._0_8_ = uVar32;
      sVar24 = SUB168(ZEXT816(4) * auVar8,0);
      if (SUB168(ZEXT816(4) * auVar8,8) != 0) {
        sVar24 = 0xffffffffffffffff;
      }
      pvVar19 = malloc(sVar24);
      auVar9._8_8_ = 0;
      auVar9._0_8_ = uVar32;
      sVar24 = SUB168(ZEXT816(4) * auVar9,0);
      if (SUB168(ZEXT816(4) * auVar9,8) != 0) {
        sVar24 = 0xffffffffffffffff;
      }
      _Memory = malloc(sVar24);
      pvVar31 = local_10a0;
      if (((local_10a0 == (void *)0x0) || (pvVar19 == (void *)0x0)) || (_Memory == (void *)0x0)) {
        free(pvVar17);
        pvVar17 = pvVar31;
        goto LAB_140001d5c;
      }
      uVar16 = FUN_140001120((longlong)pvVar17,sVar27,(longlong)local_10a0,uVar23);
      if (((int)uVar16 < 0) || (uVar16 != uVar23)) {
        free(pvVar17);
        free(pvVar31);
        free(pvVar19);
        free(_Memory);
        puts("ERR input");
        goto LAB_140001cfd;
      }
      uVar28 = 0;
      if (0 < (int)uVar23 / 2) {
        do {
          FUN_140002990((ulonglong)
                        (((double)(int)uVar28 * -6.283185307179586) / (double)(int)uVar23));
          iVar29 = llround(extraout_XMM0_Qb * 32768.0);
          aiStack_888[uVar28] = iVar29;
          iVar29 = llround();
          aiStack_1088[uVar28] = iVar29;
          uVar16 = (int)uVar28 + 1;
          uVar28 = (ulonglong)uVar16;
        } while ((int)uVar16 < (int)uVar23 / 2);
      }
      if ((int)uVar23 < 1) {
LAB_140001a80:
        uVar28 = 0;
        if (0 < (int)uVar23) goto LAB_140001a8b;
      }
      else {
        iVar15 = 0;
        iVar42 = 0;
        iVar29 = iVar15;
        if (0xf < uVar23) {
          lVar25 = (longlong)(int)(uVar23 - 1);
          pvVar37 = (void *)((longlong)pvVar31 + lVar25 * 2);
          pvVar1 = (void *)((longlong)_Memory + lVar25 * 4);
          iVar29 = iVar42;
          if (((pvVar37 < _Memory) || (pvVar1 < pvVar31)) &&
             (((pvVar2 = (void *)((longlong)pvVar19 + lVar25 * 4), pvVar2 < _Memory ||
               (pvVar1 < pvVar19)) && ((pvVar37 < pvVar19 || (pvVar2 < pvVar31)))))) {
            uVar16 = uVar23 & 0x8000000f;
            if ((int)uVar16 < 0) {
              uVar16 = (uVar16 - 1 | 0xfffffff0) + 1;
            }
            do {
              lVar25 = (longlong)iVar15;
              iVar15 = iVar15 + 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar45._8_4_ = 0;
              auVar45._0_8_ = uVar28;
              auVar45._12_2_ = uVar55;
              auVar45._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar44._12_4_ = auVar45._12_4_;
              auVar44._8_2_ = 0;
              auVar44._0_8_ = uVar28;
              auVar44._10_2_ = uVar55;
              auVar43._10_6_ = auVar44._10_6_;
              auVar43._8_2_ = uVar55;
              auVar43._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar10._4_8_ = auVar43._8_8_;
              auVar10._2_2_ = uVar55;
              auVar10._0_2_ = uVar55;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar10._0_4_ >> 0x10;
              piVar3[2] = auVar43._8_4_ >> 0x10;
              piVar3[3] = auVar44._12_4_ >> 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2 + 8);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar48._8_4_ = 0;
              auVar48._0_8_ = uVar28;
              auVar48._12_2_ = uVar55;
              auVar48._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar47._12_4_ = auVar48._12_4_;
              auVar47._8_2_ = 0;
              auVar47._0_8_ = uVar28;
              auVar47._10_2_ = uVar55;
              auVar46._10_6_ = auVar47._10_6_;
              auVar46._8_2_ = uVar55;
              auVar46._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar11._4_8_ = auVar46._8_8_;
              auVar11._2_2_ = uVar55;
              auVar11._0_2_ = uVar55;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4 + 0x10);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar11._0_4_ >> 0x10;
              piVar3[2] = auVar46._8_4_ >> 0x10;
              piVar3[3] = auVar47._12_4_ >> 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2 + 0x10);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar51._8_4_ = 0;
              auVar51._0_8_ = uVar28;
              auVar51._12_2_ = uVar55;
              auVar51._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar50._12_4_ = auVar51._12_4_;
              auVar50._8_2_ = 0;
              auVar50._0_8_ = uVar28;
              auVar50._10_2_ = uVar55;
              auVar49._10_6_ = auVar50._10_6_;
              auVar49._8_2_ = uVar55;
              auVar49._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar12._4_8_ = auVar49._8_8_;
              auVar12._2_2_ = uVar55;
              auVar12._0_2_ = uVar55;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4 + 0x20);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar12._0_4_ >> 0x10;
              piVar3[2] = auVar49._8_4_ >> 0x10;
              piVar3[3] = auVar50._12_4_ >> 0x10;
              uVar28 = *(ulonglong *)((longlong)pvVar31 + lVar25 * 2 + 0x18);
              uVar55 = (undefined2)(uVar28 >> 0x30);
              auVar54._8_4_ = 0;
              auVar54._0_8_ = uVar28;
              auVar54._12_2_ = uVar55;
              auVar54._14_2_ = uVar55;
              uVar55 = (undefined2)(uVar28 >> 0x20);
              auVar53._12_4_ = auVar54._12_4_;
              auVar53._8_2_ = 0;
              auVar53._0_8_ = uVar28;
              auVar53._10_2_ = uVar55;
              auVar52._10_6_ = auVar53._10_6_;
              auVar52._8_2_ = uVar55;
              auVar52._0_8_ = uVar28;
              uVar55 = (undefined2)(uVar28 >> 0x10);
              auVar13._4_8_ = auVar52._8_8_;
              auVar13._2_2_ = uVar55;
              auVar13._0_2_ = uVar55;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4 + 0x10);
              *puVar4 = 0;
              puVar4[1] = 0;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4 + 0x20);
              *puVar4 = 0;
              puVar4[1] = 0;
              piVar3 = (int *)((longlong)pvVar19 + lVar25 * 4 + 0x30);
              *piVar3 = (int)(short)uVar28;
              piVar3[1] = auVar13._0_4_ >> 0x10;
              piVar3[2] = auVar52._8_4_ >> 0x10;
              piVar3[3] = auVar53._12_4_ >> 0x10;
              puVar4 = (undefined8 *)((longlong)_Memory + lVar25 * 4 + 0x30);
              *puVar4 = 0;
              puVar4[1] = 0;
            } while (iVar15 < (int)(uVar23 - uVar16));
            iVar29 = iVar15;
            if ((int)uVar23 <= iVar15) goto LAB_140001a80;
          }
        }
        do {
          lVar25 = (longlong)iVar29;
          iVar29 = iVar29 + 1;
          *(int *)((longlong)pvVar19 + lVar25 * 4) = (int)*(short *)((longlong)pvVar31 + lVar25 * 2)
          ;
          *(undefined4 *)((longlong)_Memory + lVar25 * 4) = 0;
        } while (iVar29 < (int)uVar23);
LAB_140001a8b:
        uVar28 = 0;
        iVar29 = 0;
        do {
          uVar36 = (uint)uVar28;
          uVar16 = uVar23;
          if (iVar29 < (int)uVar36) {
            lVar33 = (longlong)iVar29;
            lVar25 = (longlong)(int)uVar36;
            uVar6 = *(undefined4 *)((longlong)pvVar19 + lVar33 * 4);
            *(undefined4 *)((longlong)pvVar19 + lVar33 * 4) =
                 *(undefined4 *)((longlong)pvVar19 + lVar25 * 4);
            *(undefined4 *)((longlong)pvVar19 + lVar25 * 4) = uVar6;
            uVar6 = *(undefined4 *)((longlong)_Memory + lVar33 * 4);
            *(undefined4 *)((longlong)_Memory + lVar33 * 4) =
                 *(undefined4 *)((longlong)_Memory + lVar25 * 4);
            *(undefined4 *)((longlong)_Memory + lVar25 * 4) = uVar6;
          }
          while ((uVar16 = (int)uVar16 >> 1, uVar16 != 0 &&
                 (uVar36 = (uint)uVar28, (uVar36 & uVar16) != 0))) {
            uVar36 = uVar36 ^ uVar16;
            uVar28 = (ulonglong)uVar36;
          }
          uVar28 = (ulonglong)(uVar36 ^ uVar16);
          iVar29 = iVar29 + 1;
        } while (iVar29 < (int)uVar23);
      }
      if ((int)uVar23 < 2) {
        iVar29 = 0;
        if (0 < (int)uVar23) goto LAB_140001c90;
      }
      else {
        uVar34 = 2;
        do {
          iVar42 = (int)uVar34 >> 1;
          iVar29 = 0;
          local_10a8 = (int)((longlong)
                             ((ulonglong)(uint)((int)uVar32 >> 0x1f) << 0x20 | uVar32 & 0xffffffff)
                            / (longlong)(int)uVar34);
          do {
            uVar28 = 0;
            if (0 < iVar42) {
              do {
                iVar15 = (int)uVar28;
                lVar40 = (longlong)(iVar29 + iVar42 + iVar15);
                lVar33 = (longlong)*(int *)((longlong)_Memory + lVar40 * 4);
                lVar22 = (longlong)*(int *)((longlong)pvVar19 + lVar40 * 4);
                lVar25 = (aiStack_888[local_10a8 * iVar15] * lVar22 -
                         aiStack_1088[local_10a8 * iVar15] * lVar33) + 0x4000;
                if (lVar25 < 0) {
                  iVar21 = -(int)(0x7fff - lVar25 >> 0xf);
                }
                else {
                  iVar21 = (int)(lVar25 >> 0xf);
                }
                lVar25 = aiStack_888[local_10a8 * iVar15] * lVar33 + 0x4000 +
                         aiStack_1088[local_10a8 * iVar15] * lVar22;
                if (lVar25 < 0) {
                  iVar20 = -(int)(0x7fff - lVar25 >> 0xf);
                }
                else {
                  iVar20 = (int)(lVar25 >> 0xf);
                }
                lVar39 = (longlong)(iVar15 + iVar29);
                lVar22 = (longlong)*(int *)((longlong)pvVar19 + lVar39 * 4);
                lVar33 = (longlong)*(int *)((longlong)_Memory + lVar39 * 4);
                lVar25 = iVar21 + lVar22;
                if (lVar25 < 0) {
                  iVar30 = -(int)(1 - lVar25 >> 1);
                }
                else {
                  iVar30 = (int)(lVar25 >> 1);
                }
                *(int *)((longlong)pvVar19 + lVar39 * 4) = iVar30;
                lVar25 = iVar20 + lVar33;
                if (lVar25 < 0) {
                  iVar30 = -(int)(1 - lVar25 >> 1);
                }
                else {
                  iVar30 = (int)(lVar25 >> 1);
                }
                lVar22 = lVar22 - iVar21;
                *(int *)((longlong)_Memory + lVar39 * 4) = iVar30;
                if (lVar22 < 0) {
                  iVar21 = -(int)(1 - lVar22 >> 1);
                }
                else {
                  iVar21 = (int)(lVar22 >> 1);
                }
                lVar33 = lVar33 - iVar20;
                *(int *)((longlong)pvVar19 + lVar40 * 4) = iVar21;
                if (lVar33 < 0) {
                  iVar21 = -(int)(1 - lVar33 >> 1);
                }
                else {
                  iVar21 = (int)(lVar33 >> 1);
                }
                uVar28 = (ulonglong)(iVar15 + 1U);
                *(int *)((longlong)_Memory + lVar40 * 4) = iVar21;
                uVar34 = local_80[0];
              } while ((int)(iVar15 + 1U) < iVar42);
            }
            iVar29 = iVar29 + (int)uVar34;
          } while (iVar29 < (int)local_10a4);
          uVar32 = (ulonglong)local_10a4;
          uVar23 = (int)uVar34 * 2;
          uVar34 = (ulonglong)uVar23;
          local_80[0] = uVar34;
        } while ((int)uVar23 <= (int)local_10a4);
        iVar29 = 0;
        pvVar17 = local_1090;
LAB_140001c90:
        do {
          FUN_140001010("%d %d\n",(ulonglong)*(uint *)((longlong)pvVar19 + (longlong)iVar29 * 4),
                        (ulonglong)*(uint *)((longlong)_Memory + (longlong)iVar29 * 4),uVar28);
          iVar29 = iVar29 + 1;
        } while (iVar29 < (int)uVar32);
      }
      free(pvVar17);
      pvVar17 = local_10a0;
      goto LAB_140001cbb;
    }
  }
LAB_140001d8b:
  free(pvVar17);
  _Str = "ERR usage";
LAB_140001d9b:
  puts(_Str);
LAB_140001cfd:
  FUN_140001dc0(local_70 ^ (ulonglong)auStack_10c8);
  return;
}

