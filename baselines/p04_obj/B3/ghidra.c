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

// ---- 0x140001080 FUN_140001080 (size=67) ----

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

// ---- 0x1400010D0 FUN_1400010d0 (size=35) ----

void FUN_1400010d0(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))();
                    /* WARNING: Could not recover jumptable at 0x0001400010ef. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)puVar1[1] + 0x10))();
  return;
}

// ---- 0x140001100 FUN_140001100 (size=176) ----

void FUN_140001100(void *param_1,longlong param_2)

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
                    /* WARNING: Could not recover jumptable at 0x0001400011a9. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001220 FUN_140001220 (size=3711) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001220(void)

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
  undefined8 uVar20;
  char *local_res8;
  void *local_res10;
  ulonglong local_res18;
  longlong local_288;
  char *local_280;
  char *local_278;
  char *local_270;
  longlong local_248 [64];
  uint local_48;
  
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
          goto LAB_140001353;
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
      local_res18 = 0;
      uVar20 = 0;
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
      local_res10 = pvVar6;
      if (sVar18 == 0) {
LAB_140002070:
        free(local_res10);
        return uVar20;
      }
LAB_140001324:
      uVar17 = 0;
      pcVar16 = (char *)((longlong)pvVar5 + uVar19);
      do {
        if (sVar18 <= uVar19) goto LAB_140001385;
        pcVar1 = (char *)(uVar19 + (longlong)pvVar6);
        uVar19 = uVar19 + 1;
        local_res18 = uVar19;
      } while (*pcVar1 != '\n');
      *pcVar1 = '\0';
      local_res10 = pvVar5;
LAB_140001385:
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
          (&local_288)[uVar17] = (longlong)pcVar16;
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
        pcVar1 = local_278;
        pcVar16 = local_280;
        if (uVar17 == 0) goto LAB_140002041;
        lVar13 = 0;
        do {
          lVar14 = lVar13 + 1;
          if (*(char *)(local_288 + lVar13) != (&DAT_140003278)[lVar13]) {
            lVar13 = 0;
            goto LAB_140001984;
          }
          lVar13 = lVar14;
        } while (lVar14 != 4);
        if (1 < uVar17) {
          lVar13 = 0;
          do {
            lVar14 = lVar13 + 1;
            if (local_280[lVar13] != "scale"[lVar13]) {
              lVar13 = 0;
              goto LAB_140001470;
            }
            lVar13 = lVar14;
          } while (lVar14 != 6);
          goto LAB_140001487;
        }
        goto LAB_140002055;
      }
      goto LAB_140002041;
    }
  }
LAB_140001353:
  puts("ERR mem");
  return 3;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_140001984:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != (&DAT_1400032a4)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001ac0;
    }
  }
  if (((uVar17 == 3) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8,10);
    piVar9 = _errno();
    pcVar1 = local_278;
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) &&
       ((*local_res8 == '\0' &&
        ((local_res8 = (char *)0x0, local_278 != (char *)0x0 && (*local_278 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar10 = strtoll(pcVar1,&local_res8,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_res8 != pcVar1 && (*local_res8 == '\0')))) {
        if ((uVar17 < 0x40) && (plVar8 = (longlong *)local_248[uVar17], plVar8 != (longlong *)0x0))
        {
          uVar10 = (**(code **)(*plVar8 + 8))(plVar8,uVar10);
          FUN_1400011c0("%lld step %lld\n",uVar17,uVar10,_File);
          pvVar5 = local_res10;
          goto LAB_140002041;
        }
        goto LAB_14000204c;
      }
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001ac0:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != "reset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001b90;
    }
  }
  if (((uVar17 == 2) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    uVar10 = 10;
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) && (*local_res8 == '\0')) {
      if ((uVar17 < 0x40) && ((longlong *)local_248[uVar17] != (longlong *)0x0)) {
        (**(code **)(*(longlong *)local_248[uVar17] + 0x10))();
        FUN_1400011c0("%lld reset\n",uVar17,uVar10,_File);
        pvVar5 = local_res10;
        goto LAB_140002041;
      }
LAB_14000204c:
      pcVar16 = "ERR handle";
      goto LAB_14000205c;
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 5) {
LAB_140001b90:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != (&DAT_1400032d4)[lVar13]) {
      lVar13 = 0;
      goto LAB_140001c60;
    }
  }
  if (((uVar17 == 2) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) && (*local_res8 == '\0')) {
      if ((uVar17 < 0x40) &&
         (puVar11 = (undefined8 *)local_248[uVar17], puVar11 != (undefined8 *)0x0)) {
        _File = (FILE *)(ulonglong)*(uint *)(puVar11 + 1);
        FUN_1400011c0("%lld %s refs=%u\n",uVar17,*(undefined8 *)*puVar11,_File);
        pvVar5 = local_res10;
        goto LAB_140002041;
      }
      goto LAB_14000204c;
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 8) {
LAB_140001c60:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != "release"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001d70;
    }
  }
  if (((uVar17 == 2) && (local_res8 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar17 = strtoll(pcVar16,&local_res8,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar16)) && (*local_res8 == '\0')) {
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
        FUN_1400011c0("release %lld freed=%d live=%u\n",uVar17,(ulonglong)(iVar4 == 1),_File);
        pvVar5 = local_res10;
        goto LAB_140002041;
      }
      goto LAB_14000204c;
    }
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001d70:
    lVar14 = lVar13 + 1;
    if (*(char *)(local_288 + lVar13) != "stats"[lVar13]) goto LAB_140002055;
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
    FUN_1400011c0("stats live=%u slots=%d\n",(ulonglong)local_48,uVar17,_File);
    goto LAB_140002041;
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 7) {
LAB_140001470:
    lVar14 = lVar13 + 1;
    if (local_280[lVar13] != "offset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001630;
    }
  }
LAB_140001487:
  if (((uVar17 == 3) && (local_res8 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar10 = strtoll(pcVar1,&local_res8,10);
    piVar9 = _errno();
    if (((*piVar9 != 0x22) && (local_res8 != pcVar1)) && (*local_res8 == '\0')) {
      if (*pcVar16 == 's') {
        puVar11 = (undefined8 *)malloc(8);
        if (puVar11 == (undefined8 *)0x0) {
          plVar12 = (longlong *)0x0;
        }
        else {
          *puVar11 = uVar10;
          _DAT_140004118 = "scale";
          _DAT_140004120 = &LAB_140001000;
          _DAT_140004128 = _guard_check_icall;
          _DAT_140004130 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140004118;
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
          _DAT_140004178 = "offset";
          _DAT_140004180 = &LAB_140001050;
          _DAT_140004188 = _guard_check_icall;
          _DAT_140004190 = FUN_140001020;
          plVar12 = (longlong *)malloc(0x18);
          if (plVar12 == (longlong *)0x0) {
            free(puVar11);
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140004178;
            plVar12[2] = (longlong)puVar11;
          }
        }
      }
      goto LAB_1400018e4;
    }
  }
LAB_140002055:
  pcVar16 = "ERR cmd";
LAB_14000205c:
  puts(pcVar16);
  uVar20 = 2;
  goto LAB_140002070;
  while (lVar13 = lVar14, lVar14 != 6) {
LAB_140001630:
    lVar14 = lVar13 + 1;
    if (local_280[lVar13] != "accum"[lVar13]) {
      lVar13 = 0;
      goto LAB_1400016e3;
    }
  }
  if (uVar17 == 2) {
    puVar11 = (undefined8 *)malloc(8);
    if (puVar11 == (undefined8 *)0x0) {
      plVar12 = (longlong *)0x0;
    }
    else {
      *puVar11 = 0;
      _DAT_140004158 = "accum";
      _DAT_140004160 = &LAB_140001060;
      _DAT_140004168 = &LAB_140001070;
      _DAT_140004170 = FUN_140001020;
      plVar12 = (longlong *)malloc(0x18);
      if (plVar12 == (longlong *)0x0) {
        free(puVar11);
      }
      else {
        *(undefined4 *)(plVar12 + 1) = 1;
        *plVar12 = (longlong)&DAT_140004158;
        plVar12[2] = (longlong)puVar11;
      }
    }
LAB_1400018e4:
    if (plVar12 != (longlong *)0x0) {
      uVar17 = 0;
      while( true ) {
        iVar4 = (int)uVar17;
        if (local_248[iVar4] == 0) break;
        uVar17 = (ulonglong)(iVar4 + 1U);
        if (0x3f < (int)(iVar4 + 1U)) goto LAB_140001909;
      }
      if (-1 < iVar4) {
        local_248[iVar4] = (longlong)plVar12;
        local_48 = local_48 + 1;
        FUN_1400011c0("new %d %s\n",uVar17,*(undefined8 *)*plVar12,_File);
        pvVar5 = local_res10;
LAB_140002041:
        if (sVar18 <= uVar19) goto LAB_140002070;
        goto LAB_140001324;
      }
LAB_140001909:
      if (((int)plVar12[1] != 0) &&
         (iVar4 = (int)plVar12[1] + -1, *(int *)(plVar12 + 1) = iVar4, iVar4 == 0)) {
        if (local_48 != 0) {
          local_48 = local_48 - 1;
        }
        (**(code **)(*plVar12 + 0x18))(plVar12,local_248);
      }
    }
    puts("ERR mem");
    uVar20 = 5;
    goto LAB_140002070;
  }
  goto LAB_140002055;
  while (lVar13 = lVar14, lVar14 != 4) {
LAB_1400016e3:
    lVar14 = lVar13 + 1;
    if (local_280[lVar13] != (&DAT_140003268)[lVar13]) goto LAB_140002055;
  }
  if (((uVar17 == 4) && (local_res8 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar9 = _errno();
    *piVar9 = 0;
    uVar19 = strtoll(pcVar1,&local_res8,10);
    piVar9 = _errno();
    pcVar16 = local_270;
    if (((*piVar9 != 0x22) && (local_res8 != pcVar1)) &&
       ((*local_res8 == '\0' &&
        ((local_res8 = (char *)0x0, local_270 != (char *)0x0 && (*local_270 != '\0')))))) {
      piVar9 = _errno();
      *piVar9 = 0;
      uVar17 = strtoll(pcVar16,&local_res8,10);
      piVar9 = _errno();
      if ((*piVar9 != 0x22) && ((local_res8 != pcVar16 && (*local_res8 == '\0')))) {
        if ((0x3f < uVar19) ||
           (((0x3f < uVar17 || (plVar8 = (longlong *)local_248[uVar19], plVar8 == (longlong *)0x0))
            || (plVar2 = (longlong *)local_248[uVar17], plVar2 == (longlong *)0x0))))
        goto LAB_14000204c;
        _Memory = (longlong *)malloc(0x10);
        if (_Memory == (longlong *)0x0) {
          plVar12 = (longlong *)0x0;
          uVar19 = local_res18;
        }
        else {
          *_Memory = (longlong)plVar8;
          _Memory[1] = (longlong)plVar2;
          _DAT_140004138 = &DAT_140003268;
          _DAT_140004140 = FUN_140001080;
          _DAT_140004148 = FUN_1400010d0;
          _DAT_140004150 = FUN_140001100;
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
            uVar19 = local_res18;
          }
          else {
            *(undefined4 *)(plVar12 + 1) = 1;
            *plVar12 = (longlong)&DAT_140004138;
            plVar12[2] = (longlong)_Memory;
            uVar19 = local_res18;
          }
        }
        goto LAB_1400018e4;
      }
    }
  }
  goto LAB_140002055;
}

