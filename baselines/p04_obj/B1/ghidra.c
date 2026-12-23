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

// ---- 0x140001060 FUN_140001060 (size=176) ----

void FUN_140001060(void *param_1,longlong param_2)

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
                    /* WARNING: Could not recover jumptable at 0x000140001109. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  free(param_1);
  return;
}

// ---- 0x140001110 FUN_140001110 (size=35) ----

void FUN_140001110(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))();
                    /* WARNING: Could not recover jumptable at 0x00014000112f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(longlong *)puVar1[1] + 0x10))();
  return;
}

// ---- 0x140001140 FUN_140001140 (size=67) ----

longlong FUN_140001140(longlong param_1,undefined8 param_2)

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

// ---- 0x140001190 FUN_140001190 (size=68) ----

void FUN_140001190(undefined8 param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    return;
  }
  puVar1[2] = param_2;
  *puVar1 = param_1;
  *(undefined4 *)(puVar1 + 1) = 1;
  return;
}

// ---- 0x1400011E0 FUN_1400011e0 (size=176) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_1400011e0(void)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = 0;
  _DAT_1400060e0 = "accum";
  _DAT_1400060e8 = &LAB_140001010;
  _DAT_1400060f0 = &LAB_140001000;
  _DAT_1400060f8 = FUN_140001020;
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    free(_Memory);
    return (undefined8 *)0x0;
  }
  *(undefined4 *)(puVar1 + 1) = 1;
  *puVar1 = &DAT_1400060e0;
  puVar1[2] = _Memory;
  return puVar1;
}

// ---- 0x140001290 FUN_140001290 (size=280) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001290(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  int iVar2;
  undefined8 *_Memory;
  undefined8 *puVar3;
  
  _Memory = (undefined8 *)malloc(0x10);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = param_1;
  _Memory[1] = param_2;
  _DAT_140006100 = &DAT_140004288;
  _DAT_140006108 = FUN_140001140;
  _DAT_140006110 = FUN_140001110;
  _DAT_140006118 = FUN_140001060;
  plVar1 = param_1 + 1;
  *(int *)plVar1 = (int)*plVar1 + 1;
  if ((int)*plVar1 == 0) {
    *(undefined4 *)(param_1 + 1) = 1;
  }
  plVar1 = param_2 + 1;
  *(int *)plVar1 = (int)*plVar1 + 1;
  if ((int)*plVar1 == 0) {
    *(undefined4 *)(param_2 + 1) = 1;
  }
  puVar3 = (undefined8 *)malloc(0x18);
  if (puVar3 == (undefined8 *)0x0) {
    if (((int)param_1[1] != 0) &&
       (iVar2 = (int)param_1[1] + -1, *(int *)(param_1 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*param_1 + 0x18))(param_1,0);
    }
    if (((int)param_2[1] != 0) &&
       (iVar2 = (int)param_2[1] + -1, *(int *)(param_2 + 1) = iVar2, iVar2 == 0)) {
      (**(code **)(*param_2 + 0x18))(param_2,0);
    }
    free(_Memory);
  }
  else {
    *(undefined4 *)(puVar3 + 1) = 1;
    *puVar3 = &DAT_140006100;
    puVar3[2] = _Memory;
  }
  return puVar3;
}

// ---- 0x1400013B0 FUN_1400013b0 (size=179) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_1400013b0(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = param_1;
  _DAT_1400060c0 = "offset";
  _DAT_1400060c8 = &LAB_1400015f0;
  _DAT_1400060d0 = &DAT_140001050;
  _DAT_1400060d8 = FUN_140001020;
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    free(_Memory);
    return (undefined8 *)0x0;
  }
  *(undefined4 *)(puVar1 + 1) = 1;
  *puVar1 = &DAT_1400060c0;
  puVar1[2] = _Memory;
  return puVar1;
}

// ---- 0x140001470 FUN_140001470 (size=179) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001470(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    return (undefined8 *)0x0;
  }
  *_Memory = param_1;
  _DAT_1400060a0 = "scale";
  _DAT_1400060a8 = &LAB_140001600;
  _DAT_1400060b0 = &DAT_140001050;
  _DAT_1400060b8 = FUN_140001020;
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    free(_Memory);
    return (undefined8 *)0x0;
  }
  *(undefined4 *)(puVar1 + 1) = 1;
  *puVar1 = &DAT_1400060a0;
  puVar1[2] = _Memory;
  return puVar1;
}

// ---- 0x140001530 FUN_140001530 (size=67) ----

void FUN_140001530(undefined8 *param_1)

{
  undefined8 *puVar1;
  longlong lVar2;
  
  lVar2 = 4;
  puVar1 = param_1;
  do {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1 = puVar1 + 0x10;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  *(undefined4 *)(param_1 + 0x40) = 0;
  return;
}

// ---- 0x140001580 FUN_140001580 (size=51) ----

void FUN_140001580(longlong *param_1,longlong param_2)

{
  int iVar1;
  
  if (((param_1 != (longlong *)0x0) && ((int)param_1[1] != 0)) &&
     (iVar1 = (int)param_1[1] + -1, *(int *)(param_1 + 1) = iVar1, iVar1 == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
                    /* WARNING: Could not recover jumptable at 0x0001400015ae. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x18))();
    return;
  }
  return;
}

// ---- 0x1400015C0 FUN_1400015c0 (size=7) ----

void FUN_1400015c0(longlong *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x0001400015c3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 0x10))();
  return;
}

// ---- 0x1400015E0 FUN_1400015e0 (size=7) ----

void FUN_1400015e0(longlong *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x0001400015e3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*param_1 + 8))();
  return;
}

// ---- 0x140001680 FUN_140001680 (size=2977) ----

size_t FUN_140001680(void)

{
  char *pcVar1;
  undefined8 *puVar2;
  char cVar3;
  void *_Memory;
  void *_Memory_00;
  FILE *_File;
  size_t sVar4;
  ulonglong uVar5;
  int *piVar6;
  undefined8 uVar7;
  longlong *plVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  longlong lVar12;
  longlong lVar13;
  ulonglong uVar14;
  int iVar15;
  size_t sVar16;
  char *pcVar17;
  ulonglong uVar18;
  size_t sVar19;
  size_t sVar20;
  char *local_res10;
  longlong local_288;
  char *local_280;
  char *local_278;
  char *local_270;
  longlong local_248 [64];
  uint local_48;
  
  sVar16 = 0x1000;
  _Memory = malloc(0x1000);
  if (_Memory != (void *)0x0) {
    sVar19 = 0;
    sVar20 = sVar19;
    do {
      _Memory_00 = _Memory;
      if (sVar20 == sVar16) {
        sVar16 = sVar16 * 2;
        _Memory_00 = realloc(_Memory,sVar16);
        if (_Memory_00 == (void *)0x0) {
          free(_Memory);
          goto LAB_14000176c;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar4 = fread((void *)((longlong)_Memory_00 + sVar20),1,sVar16 - sVar20,_File);
      sVar20 = sVar20 + sVar4;
      _Memory = _Memory_00;
    } while (sVar4 != 0);
    if (_Memory_00 != (void *)0x0) {
      FUN_140001530(local_248);
      uVar18 = sVar19;
      if (sVar20 == 0) {
LAB_1400021f5:
        free(_Memory_00);
        return sVar19;
      }
LAB_140001740:
      uVar9 = 0;
      pcVar17 = (char *)((longlong)_Memory_00 + uVar18);
      do {
        if (sVar20 <= uVar18) goto LAB_140001798;
        pcVar1 = (char *)((longlong)_Memory_00 + uVar18);
        uVar18 = uVar18 + 1;
      } while (*pcVar1 != '\n');
      *pcVar1 = '\0';
LAB_140001798:
      sVar16 = strlen(pcVar17);
      if ((sVar16 != 0) && (pcVar17[sVar16 - 1] == '\r')) {
        pcVar17[sVar16 - 1] = '\0';
      }
      uVar5 = uVar9;
      if (*pcVar17 != '\0') {
        do {
          if (pcVar17[uVar5] == '\r') {
            pcVar17[uVar5] = '\0';
          }
          uVar5 = uVar5 + 1;
        } while (pcVar17[uVar5] != '\0');
        uVar5 = uVar9;
        if (*pcVar17 == '\0') goto LAB_1400021c1;
        do {
          if (7 < uVar5) break;
          for (; (cVar3 = *pcVar17, cVar3 == ' ' || (cVar3 == '\t')); pcVar17 = pcVar17 + 1) {
          }
          if (cVar3 == '\0') break;
          (&local_288)[uVar5] = (longlong)pcVar17;
          uVar5 = uVar5 + 1;
          do {
            if ((cVar3 == ' ') || (cVar3 == '\t')) break;
            cVar3 = pcVar17[1];
            pcVar17 = pcVar17 + 1;
          } while (cVar3 != '\0');
          if (*pcVar17 == '\0') break;
          *pcVar17 = '\0';
          pcVar17 = pcVar17 + 1;
        } while (*pcVar17 != '\0');
        pcVar1 = local_278;
        pcVar17 = local_280;
        uVar11 = uVar9;
        if (uVar5 == 0) goto LAB_1400021c1;
        do {
          uVar10 = uVar11 + 1;
          uVar14 = uVar9;
          if (*(char *)(local_288 + uVar11) != (&DAT_140004298)[uVar11]) goto LAB_140001b20;
          uVar11 = uVar10;
        } while (uVar10 != 4);
        if (1 < uVar5) {
          do {
            uVar11 = uVar9 + 1;
            if (local_280[uVar9] != "scale"[uVar9]) {
              lVar13 = 0;
              goto LAB_140001890;
            }
            uVar9 = uVar11;
          } while (uVar11 != 6);
          goto LAB_1400018a7;
        }
        goto LAB_1400021db;
      }
      goto LAB_1400021c1;
    }
  }
LAB_14000176c:
  puts("ERR mem");
  return 3;
  while (uVar14 = uVar10, uVar10 != 5) {
LAB_140001b20:
    uVar10 = uVar14 + 1;
    uVar11 = uVar9;
    if (*(char *)(local_288 + uVar14) != (&DAT_1400042c4)[uVar14]) goto LAB_140001c60;
  }
  if (((uVar5 == 3) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10,10);
    piVar6 = _errno();
    pcVar1 = local_278;
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) &&
       ((*local_res10 == '\0' &&
        ((local_res10 = (char *)0x0, local_278 != (char *)0x0 && (*local_278 != '\0')))))) {
      piVar6 = _errno();
      *piVar6 = 0;
      strtoll(pcVar1,&local_res10,10);
      piVar6 = _errno();
      if ((*piVar6 != 0x22) && ((local_res10 != pcVar1 && (*local_res10 == '\0')))) {
        if ((uVar9 < 0x40) && ((longlong *)local_248[uVar9] != (longlong *)0x0)) {
          uVar7 = FUN_1400015e0((longlong *)local_248[uVar9]);
          FUN_1400022c0("%lld step %lld\n",uVar9,uVar7,_File);
          goto LAB_1400021c1;
        }
        goto LAB_1400021d2;
      }
    }
  }
  goto LAB_1400021db;
  while (uVar11 = uVar10, uVar10 != 6) {
LAB_140001c60:
    uVar10 = uVar11 + 1;
    uVar14 = uVar9;
    if (*(char *)(local_288 + uVar11) != "reset"[uVar11]) goto LAB_140001d30;
  }
  if (((uVar5 == 2) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    uVar7 = 10;
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) && (*local_res10 == '\0')) {
      if ((uVar9 < 0x40) && ((longlong *)local_248[uVar9] != (longlong *)0x0)) {
        FUN_1400015c0((longlong *)local_248[uVar9]);
        FUN_1400022c0("%lld reset\n",uVar9,uVar7,_File);
        goto LAB_1400021c1;
      }
LAB_1400021d2:
      pcVar17 = "ERR handle";
      goto LAB_1400021e2;
    }
  }
  goto LAB_1400021db;
  while (uVar14 = uVar10, uVar10 != 5) {
LAB_140001d30:
    uVar10 = uVar14 + 1;
    uVar11 = uVar9;
    if (*(char *)(local_288 + uVar14) != (&DAT_1400042f4)[uVar14]) goto LAB_140001e00;
  }
  if (((uVar5 == 2) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10,10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) && (*local_res10 == '\0')) {
      if ((uVar9 < 0x40) && (puVar2 = (undefined8 *)local_248[uVar9], puVar2 != (undefined8 *)0x0))
      {
        _File = (FILE *)(ulonglong)*(uint *)(puVar2 + 1);
        FUN_1400022c0("%lld %s refs=%u\n",uVar9,*(undefined8 *)*puVar2,_File);
        goto LAB_1400021c1;
      }
      goto LAB_1400021d2;
    }
  }
  goto LAB_1400021db;
  while (uVar11 = uVar14, uVar14 != 8) {
LAB_140001e00:
    uVar14 = uVar11 + 1;
    if (*(char *)(local_288 + uVar11) != "release"[uVar11]) goto LAB_140001ef0;
  }
  if (((uVar5 == 2) && (local_res10 = (char *)0x0, local_280 != (char *)0x0)) &&
     (*local_280 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar17,&local_res10,10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar17)) && (*local_res10 == '\0')) {
      if ((uVar9 < 0x40) && (plVar8 = (longlong *)local_248[uVar9], plVar8 != (longlong *)0x0)) {
        local_248[uVar9] = 0;
        lVar13 = plVar8[1];
        FUN_140001580(plVar8,(longlong)local_248);
        _File = (FILE *)(ulonglong)local_48;
        FUN_1400022c0("release %lld freed=%d live=%u\n",uVar9,(ulonglong)((int)lVar13 == 1),_File);
        goto LAB_1400021c1;
      }
      goto LAB_1400021d2;
    }
  }
  goto LAB_1400021db;
  while (uVar9 = uVar11, uVar11 != 6) {
LAB_140001ef0:
    uVar11 = uVar9 + 1;
    if (*(char *)(local_288 + uVar9) != "stats"[uVar9]) goto LAB_1400021db;
  }
  if (uVar5 == 1) {
    uVar9 = (ulonglong)(local_248[0] != 0);
    if (local_248[1] != 0) {
      uVar9 = (ulonglong)((local_248[0] != 0) + 1);
    }
    if (local_248[2] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[3] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[4] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[5] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[6] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[7] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[8] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[9] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[10] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xb] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xc] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xd] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xe] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0xf] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x10] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x11] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x12] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x13] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x14] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x15] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x16] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x17] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x18] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x19] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1a] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1b] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1c] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1d] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1e] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x1f] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x20] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x21] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x22] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x23] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x24] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x25] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x26] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x27] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x28] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x29] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2a] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2b] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2c] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2d] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2e] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x2f] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x30] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x31] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x32] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x33] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x34] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x35] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x36] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x37] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x38] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x39] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3a] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3b] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3c] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3d] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3e] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    if (local_248[0x3f] != 0) {
      uVar9 = (ulonglong)((int)uVar9 + 1);
    }
    FUN_1400022c0("stats live=%u slots=%d\n",(ulonglong)local_48,uVar9,_File);
    goto LAB_1400021c1;
  }
  goto LAB_1400021db;
  while (lVar13 = lVar12, lVar12 != 7) {
LAB_140001890:
    lVar12 = lVar13 + 1;
    if (local_280[lVar13] != "offset"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001940;
    }
  }
LAB_1400018a7:
  if (((uVar5 == 3) && (local_res10 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar7 = strtoll(pcVar1,&local_res10,10);
    piVar6 = _errno();
    if (((*piVar6 != 0x22) && (local_res10 != pcVar1)) && (*local_res10 == '\0')) {
      if (*pcVar17 == 's') {
        plVar8 = FUN_140001470(uVar7);
      }
      else {
        plVar8 = FUN_1400013b0(uVar7);
      }
      goto LAB_140001a95;
    }
  }
LAB_1400021db:
  pcVar17 = "ERR cmd";
LAB_1400021e2:
  puts(pcVar17);
  sVar19 = 2;
  goto LAB_1400021f5;
  while (lVar13 = lVar12, lVar12 != 6) {
LAB_140001940:
    lVar12 = lVar13 + 1;
    if (local_280[lVar13] != "accum"[lVar13]) {
      lVar13 = 0;
      goto LAB_140001970;
    }
  }
  if (uVar5 == 2) {
    plVar8 = FUN_1400011e0();
LAB_140001a95:
    if (plVar8 != (longlong *)0x0) {
      uVar9 = 0;
      while( true ) {
        iVar15 = (int)uVar9;
        if (local_248[iVar15] == 0) break;
        uVar9 = (ulonglong)(iVar15 + 1U);
        if (0x3f < (int)(iVar15 + 1U)) goto LAB_140001ac9;
      }
      if (-1 < iVar15) {
        local_248[iVar15] = (longlong)plVar8;
        local_48 = local_48 + 1;
        FUN_1400022c0("new %d %s\n",uVar9,*(undefined8 *)*plVar8,_File);
LAB_1400021c1:
        if (sVar20 <= uVar18) goto LAB_1400021f5;
        goto LAB_140001740;
      }
LAB_140001ac9:
      FUN_140001580(plVar8,(longlong)local_248);
    }
    puts("ERR mem");
    sVar19 = 5;
    goto LAB_1400021f5;
  }
  goto LAB_1400021db;
  while (lVar13 = lVar12, lVar12 != 4) {
LAB_140001970:
    lVar12 = lVar13 + 1;
    if (local_280[lVar13] != (&DAT_140004288)[lVar13]) goto LAB_1400021db;
  }
  if (((uVar5 == 4) && (local_res10 = (char *)0x0, local_278 != (char *)0x0)) &&
     (*local_278 != '\0')) {
    piVar6 = _errno();
    *piVar6 = 0;
    uVar9 = strtoll(pcVar1,&local_res10,10);
    piVar6 = _errno();
    pcVar17 = local_270;
    if (((*piVar6 != 0x22) && (local_res10 != pcVar1)) &&
       ((*local_res10 == '\0' &&
        ((local_res10 = (char *)0x0, local_270 != (char *)0x0 && (*local_270 != '\0')))))) {
      piVar6 = _errno();
      *piVar6 = 0;
      uVar5 = strtoll(pcVar17,&local_res10,10);
      piVar6 = _errno();
      if ((*piVar6 != 0x22) && ((local_res10 != pcVar17 && (*local_res10 == '\0')))) {
        if ((0x3f < uVar9) ||
           (((0x3f < uVar5 || ((longlong *)local_248[uVar9] == (longlong *)0x0)) ||
            ((longlong *)local_248[uVar5] == (longlong *)0x0)))) goto LAB_1400021d2;
        plVar8 = FUN_140001290((longlong *)local_248[uVar9],(longlong *)local_248[uVar5]);
        goto LAB_140001a95;
      }
    }
  }
  goto LAB_1400021db;
}

// ---- 0x140002230 FUN_140002230 (size=137) ----

undefined8 FUN_140002230(char *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 uVar2;
  char *local_res8;
  
  local_res8 = (char *)0x0;
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    piVar1 = _errno();
    *piVar1 = 0;
    uVar2 = strtoll(param_1,&local_res8,10);
    piVar1 = _errno();
    if ((*piVar1 != 0x22) && ((local_res8 != param_1 && (*local_res8 == '\0')))) {
      *param_2 = uVar2;
      return 1;
    }
  }
  return 0;
}

// ---- 0x140002320 FUN_140002320 (size=173) ----

void * FUN_140002320(size_t *param_1)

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

