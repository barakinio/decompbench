// ---- 0x140001000 FUN_140001000 (size=12) ----

longlong FUN_140001000(longlong param_1,longlong param_2)

{
  return param_2 * **(longlong **)(param_1 + 0x10);
}

// ---- 0x140001010 _guard_check_icall (size=3) ----

void _guard_check_icall(void)

{
  return;
}

// ---- 0x140001020 FUN_140001020 (size=42) ----

void FUN_140001020(void *param_1)

{
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
                    /* WARNING: Could not recover jumptable at 0x000140001043. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001050 FUN_140001050 (size=11) ----

longlong FUN_140001050(longlong param_1,longlong param_2)

{
  return **(longlong **)(param_1 + 0x10) + param_2;
}

// ---- 0x140001060 FUN_140001060 (size=11) ----

longlong FUN_140001060(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  *plVar1 = *plVar1 + param_2;
  return *plVar1;
}

// ---- 0x140001070 FUN_140001070 (size=12) ----

void FUN_140001070(longlong param_1)

{
  **(undefined8 **)(param_1 + 0x10) = 0;
  return;
}

// ---- 0x140001080 FUN_140001080 (size=80) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

longlong FUN_140001080(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  lVar3 = (**(code **)(*(longlong *)*puVar1 + 8))();
  plVar2 = (longlong *)puVar1[1];
  lVar4 = (**(code **)(*plVar2 + 8))(plVar2,param_2);
  return lVar4 + lVar3;
}

// ---- 0x1400010D0 FUN_1400010d0 (size=49) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_1400010d0(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))();
                    /* WARNING: Could not recover jumptable at 0x000140002c50. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)puVar1[1] + 0x10))();
  return;
}

// ---- 0x140001110 FUN_140001110 (size=190) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001110(void *param_1,longlong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  int iVar3;
  
  plVar1 = *(longlong **)((longlong)param_1 + 0x10);
  plVar2 = (longlong *)*plVar1;
  if (((plVar2 != (longlong *)0x0) && ((int)plVar2[1] != 0)) &&
     (iVar3 = (int)plVar2[1] + -1, *(int *)(plVar2 + 1) = iVar3, iVar3 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*plVar2 + 0x18))();
  }
  plVar1 = (longlong *)plVar1[1];
  if (((plVar1 != (longlong *)0x0) && ((int)plVar1[1] != 0)) &&
     (iVar3 = (int)plVar1[1] + -1, *(int *)(plVar1 + 1) = iVar3, iVar3 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*plVar1 + 0x18))(plVar1,param_2);
  }
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
                    /* WARNING: Could not recover jumptable at 0x0001400011c7. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001240 FUN_140001240 (size=3723) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001240(void)

{
  char *pcVar1;
  longlong *plVar2;
  char cVar3;
  int iVar4;
  void *pvVar5;
  void *pvVar6;
  FILE *_File;
  size_t sVar7;
  longlong *plVar8;
  int *piVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  longlong *_Memory;
  longlong lVar13;
  longlong lVar14;
  size_t sVar15;
  char *pcVar16;
  ulonglong uVar17;
  size_t sVar18;
  ulonglong uVar19;
  undefined1 auStack_2c8 [32];
  void *local_2a8;
  ulonglong local_2a0;
  longlong local_298;
  char *local_290;
  char *local_288;
  char *local_280;
  char *local_258 [2];
  longlong local_248 [64];
  uint local_48;
  ulonglong local_38;
  
  local_38 = DAT_140005000 ^ (ulonglong)auStack_2c8;
  sVar15 = 0x1000;
  pvVar5 = malloc(0x1000);
  if (pvVar5 != (void *)0x0) {
    sVar18 = 0;
    do {
      pvVar6 = pvVar5;
      if (sVar18 == sVar15) {
        sVar15 = sVar15 * 2;
        pvVar6 = realloc(pvVar5,sVar15);
        if (pvVar6 == (void *)0x0) {
          free(pvVar5);
          goto LAB_140001381;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)(sVar18 + (longlong)pvVar6),1,sVar15 - sVar18,_File);
      sVar18 = sVar18 + sVar7;
      pvVar5 = pvVar6;
    } while (sVar7 != 0);
    if (pvVar6 != (void *)0x0) {
      plVar8 = local_248;
      uVar19 = 0;
      local_2a0 = 0;
      lVar13 = 4;
      do {
        *plVar8 = 0;
        plVar8[1] = 0;
        plVar8[2] = 0;
        plVar8[3] = 0;
        plVar8[4] = 0;
        plVar8[5] = 0;
        plVar8[6] = 0;
        plVar8[7] = 0;
        plVar8[8] = 0;
        plVar8[9] = 0;
        plVar8[10] = 0;
        plVar8[0xb] = 0;
        plVar8[0xc] = 0;
        plVar8[0xd] = 0;
        plVar8[0xe] = 0;
        plVar8[0xf] = 0;
        plVar8 = plVar8 + 0x10;
        lVar13 = lVar13 + -1;
      } while (lVar13 != 0);
      local_48 = 0;
      local_2a8 = pvVar6;
      if (sVar18 != 0) {
LAB_140001354:
        uVar17 = 0;
        pcVar16 = (char *)((longlong)pvVar5 + uVar19);
        do {
          if (sVar18 <= uVar19) goto LAB_1400013be;
          pcVar1 = (char *)(uVar19 + (longlong)pvVar6);
          uVar19 = uVar19 + 1;
          local_2a0 = uVar19;
        } while (*pcVar1 != '\n');
        *pcVar1 = '\0';
        local_2a8 = pvVar5;
LAB_1400013be:
        sVar15 = strlen(pcVar16);
        if ((sVar15 != 0) && (pcVar16[sVar15 - 1] == '\r')) {
          pcVar16[sVar15 - 1] = '\0';
        }
        lVar13 = 0;
        cVar3 = *pcVar16;
        while (cVar3 != '\0') {
          if (pcVar16[lVar13] == '\r') {
            pcVar16[lVar13] = '\0';
          }
          lVar13 = lVar13 + 1;
          cVar3 = pcVar16[lVar13];
        }
        if (*pcVar16 != '\0') {
          do {
            if (7 < uVar17) break;
            for (; (cVar3 = *pcVar16, cVar3 == ' ' || (cVar3 == '\t')); pcVar16 = pcVar16 + 1) {
            }
            if (cVar3 == '\0') break;
            (&local_298)[uVar17] = (longlong)pcVar16;
            uVar17 = uVar17 + 1;
            do {
              if ((cVar3 == ' ') || (cVar3 == '\t')) break;
              cVar3 = pcVar16[1];
              pcVar16 = pcVar16 + 1;
            } while (cVar3 != '\0');
            if (*pcVar16 == '\0') break;
            *pcVar16 = '\0';
            pcVar16 = pcVar16 + 1;
          } while (*pcVar16 != '\0');
          pcVar1 = local_288;
          pcVar16 = local_290;
          if (uVar17 == 0) goto LAB_140002079;
          lVar13 = 0;
          do {
            lVar14 = lVar13 + 1;
            if (*(char *)(local_298 + lVar13) != (&DAT_1400032b8)[lVar13]) {
              lVar13 = 0;
              goto LAB_1400019c0;
            }
            lVar13 = lVar14;
          } while (lVar14 != 4);
          if (1 < uVar17) {
            lVar13 = 0;
            do {
              lVar14 = lVar13 + 1;
              if (local_290[lVar13] != "scale"[lVar13]) {
                lVar13 = 0;
                goto LAB_1400014b0;
              }
              lVar13 = lVar14;
            } while (lVar14 != 6);
            goto LAB_1400014c7;
          }
          goto LAB_14000208d;
        }
        goto LAB_140002079;
      }
LAB_1400020a8:
      free(local_2a8);
      goto LAB_140001393;
    }
  }
LAB_140001381:
  puts("ERR mem");
LAB_140001393:
  FUN_1400020e0(local_38 ^ (ulonglong)auStack_2c8);
  return;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_1400019c0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != (&DAT_1400032e4)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001af3;
    }
  }
  if (((uVar17 == 3) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258,10);
    piVar9 = _errno();
    pcVar1 = local_288;
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) &&
       ((*local_258[0] == '\0' &&
        ((local_258[0] = (char *)0x0, local_288 != (char *)0x0 && (*local_288 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar10 = strtoll(pcVar1,local_258,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_258[0] != pcVar1 && (*local_258[0] == '\0')))) {
        if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0))
        {
          uVar10 = (**(code **)(*plVar8 + 8))(plVar8,uVar10);
          FUN_1400011e0("%lld step %lld\n",uVar17,uVar10,_File);
          pvVar5 = local_2a8;
          goto LAB_140002079;
        }
        goto LAB_140002084;
      }
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001af3:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != "reset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001bc0;
    }
  }
  if (((uVar17 == 2) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    uVar10 = 10;
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) && (*local_258[0] == '\0')) {
      if ((uVar17 < 0x40) && ((longlong *)local_248[uVar17] != (longlong *)0x0)) {
        (**(code **)(*(longlong *)local_248[uVar17] + 0x10))();
        FUN_1400011e0("%lld reset\n",uVar17,uVar10,_File);
        pvVar5 = local_2a8;
        goto LAB_140002079;
      }
LAB_140002084:
      pcVar16 = "ERR handle";
      goto LAB_140002094;
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_140001bc0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != (&DAT_140003314)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001c90;
    }
  }
  if (((uVar17 == 2) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) && (*local_258[0] == '\0')) {
      if ((uVar17 < 0x40) &&
         (puVar11 = (undefined8 *)local_248[uVar17], puVar11 != (undefined8 *)0x0)) {
        _File = (FILE *)(ulonglong)*(uint *)(puVar11 + 1);
        FUN_1400011e0("%lld %s refs=%u\n",uVar17,*(undefined8 *)*puVar11,_File);
        pvVar5 = local_2a8;
        goto LAB_140002079;
      }
      goto LAB_140002084;
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 8) {
LAB_140001c90:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != "release"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001da0;
    }
  }
  if (((uVar17 == 2) && (local_258[0] = (char *)0x0, local_290 != (char *)0x0)) &&
     (*local_290 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,local_258,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar16)) && (*local_258[0] == '\0')) {
      if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0)) {
        local_248[uVar17] = 0;
        iVar4 = (int)plVar8[1];
        if ((iVar4 != 0) && (*(int *)(plVar8 + 1) = iVar4 + -1, iVar4 + -1 == 0)) {
          if (local_48 != 0) {
            local_48 = local_48 - 1;
          }
          (**(code **)(*plVar8 + 0x18))(plVar8,local_248);
        }
        _File = (FILE *)(ulonglong)local_48;
        FUN_1400011e0("release %lld freed=%d live=%u\n",uVar17,(ulonglong)(iVar4 == 1),_File);
        pvVar5 = local_2a8;
        goto LAB_140002079;
      }
      goto LAB_140002084;
    }
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001da0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_298 + lVar13) != "stats"[lVar13]) goto LAB_14000208d;
  }
  if (uVar17 == 1) {
    uVar17 = (ulonglong)(local_248[0] != 0);
    if (local_248[1] != 0) {
      uVar17 = (ulonglong)((local_248[0] != 0) + 1);
    }
    if (local_248[2] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[3] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[4] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[5] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[6] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[7] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[8] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[9] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[10] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xb] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xc] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xd] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xe] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0xf] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x10] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x11] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x12] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x13] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x14] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x15] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x16] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x17] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x18] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x19] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x1f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x20] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x21] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x22] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x23] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x24] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x25] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x26] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x27] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x28] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x29] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x2f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x30] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x31] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x32] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x33] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x34] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x35] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x36] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x37] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x38] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x39] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3a] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3b] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3c] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3d] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3e] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    if (local_248[0x3f] != 0) {
      uVar17 = (ulonglong)((int)uVar17 + 1);
    }
    FUN_1400011e0("stats live=%u slots=%d\n",(ulonglong)local_48,uVar17,_File);
    goto LAB_140002079;
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 7) {
LAB_1400014b0:
    lVar14 = lVar13 + 1;
    if (local_290[lVar13] != "offset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001660;
    }
  }
LAB_1400014c7:
  if (((uVar17 == 3) && (local_258[0] = (char *)0x0, local_288 != (char *)0x0)) &&
     (*local_288 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar10 = strtoll(pcVar1,local_258,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar1)) && (*local_258[0] == '\0')) {
      if (*pcVar16 == 's') {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_1400050f8 = "scale";
          _DAT_140005100 = FUN_140001000;
          _DAT_140005108 = _guard_check_icall;
          _DAT_140005110 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_1400050f8;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      else {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_140005158 = "offset";
          _DAT_140005160 = FUN_140001050;
          _DAT_140005168 = _guard_check_icall;
          _DAT_140005170 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140005158;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      goto LAB_140001914;
    }
  }
LAB_14000208d:
  pcVar16 = "ERR cmd";
LAB_140002094:
  puts(pcVar16);
  goto LAB_1400020a8;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001660:
    lVar14 = lVar13 + 1;
    if (local_290[lVar13] != "accum"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001713;
    }
  }
  if (uVar17 == 2) {
    puVar11 = (undefined8 *)malloc(8);
    if (puVar11 == (undefined8 *)0x0) {
      plVar12 = (longlong *)0x0;
    }
    else {
      *puVar11 = 0;
      _DAT_140005138 = "accum";
      _DAT_140005140 = FUN_140001060;
      _DAT_140005148 = FUN_140001070;
      _DAT_140005150 = FUN_140001020;
      plVar12 = (longlong *)malloc(0x18);
      if (plVar12 == (longlong *)0x0) {
        free(puVar11);
      }
      else {
        *(undefined4 *)(plVar12 + 1) = 1;
        *plVar12 = (longlong)&DAT_140005138;
        plVar12[2] = (longlong)puVar11;
      }
    }
LAB_140001914:
    if (plVar12 != (longlong *)0x0) {
      uVar17 = 0;
      while( true ) {
        iVar4 = (int)uVar17;
        if (local_248[iVar4] == 0) break;
        uVar17 = (ulonglong)(iVar4 + 1U);
        if (0x3f < (int)(iVar4 + 1U)) goto LAB_140001938;
      }
      if (-1 < iVar4) {
        local_248[iVar4] = (longlong)plVar12;
        local_48 = local_48 + 1;
        FUN_1400011e0("new %d %s\n",uVar17,*(undefined8 *)*plVar12,_File);
        pvVar5 = local_2a8;
LAB_140002079:
        if (sVar18 <= uVar19) goto LAB_1400020a8;
        goto LAB_140001354;
      }
LAB_140001938:
      if (((int)plVar12[1] != 0) &&
         (iVar4 = (int)plVar12[1] + -1, *(int *)(plVar12 + 1) = iVar4, iVar4 == 0)) {
        if (local_48 != 0) {
          local_48 = local_48 - 1;
        }
        (**(code **)(*plVar12 + 0x18))(plVar12,local_248);
      }
    }
    puts("ERR mem");
    goto LAB_1400020a8;
  }
  goto LAB_14000208d;
  while (lVar13 = lVar14, lVar14 != 4) {
LAB_140001713:
    lVar14 = lVar13 + 1;
    if (local_290[lVar13] != (&DAT_1400032a8)[lVar13]) goto LAB_14000208d;
  }
  if (((uVar17 == 4) && (local_258[0] = (char *)0x0, local_288 != (char *)0x0)) &&
     (*local_288 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar19 = strtoll(pcVar1,local_258,10);
    piVar9 = _errno();
    pcVar16 = local_280;
    if (((*piVar9 != 0x22) && (local_258[0] != pcVar1)) &&
       ((*local_258[0] == '\0' &&
        ((local_258[0] = (char *)0x0, local_280 != (char *)0x0 && (*local_280 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar17 = strtoll(pcVar16,local_258,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_258[0] != pcVar16 && (*local_258[0] == '\0')))) {
        if ((0x3f < uVar19) ||
           (((0x3f < uVar17 || (plVar8 = (longlong *)local_248[uVar19], plVar8 == (longlong *)0x0))
            || (plVar2 = (longlong *)local_248[uVar17], plVar2 == (longlong *)0x0))))
        goto LAB_140002084;
        _Memory = (longlong *)malloc(0x10);
        if (_Memory == (longlong *)0x0) {
          plVar12 = (longlong *)0x0;
          uVar19 = local_2a0;
        }
        else {
          *_Memory = (longlong)plVar8;
          _Memory[1] = (longlong)plVar2;
          _DAT_140005118 = &DAT_1400032a8;
          _DAT_140005120 = FUN_140001080;
          _DAT_140005128 = FUN_1400010d0;
          _DAT_140005130 = FUN_140001110;
          plVar12 = plVar8 + 1;
          *(int *)plVar12 = (int)*plVar12 + 1;
          if ((int)*plVar12 == 0) {
            *(undefined4 *)(plVar8 + 1) = 1;
          }
          plVar12 = plVar2 + 1;
          *(int *)plVar12 = (int)*plVar12 + 1;
          if ((int)*plVar12 == 0) {
            *(undefined4 *)(plVar2 + 1) = 1;
          }
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            if (((int)plVar8[1] != 0) &&
               (iVar4 = (int)plVar8[1] + -1, *(int *)(plVar8 + 1) = iVar4, iVar4 == 0)) {
              (**(code **)(*plVar8 + 0x18))(plVar8);
            }
            if (((int)plVar2[1] != 0) &&
               (iVar4 = (int)plVar2[1] + -1, *(int *)(plVar2 + 1) = iVar4, iVar4 == 0)) {
              (**(code **)(*plVar2 + 0x18))(plVar2);
            }
            free(_Memory);
            uVar19 = local_2a0;
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140005118;
            plVar12[2] = (longlong)_Memory;
            uVar19 = local_2a0;
          }
        }
        goto LAB_140001914;
      }
    }
  }
  goto LAB_14000208d;
}

