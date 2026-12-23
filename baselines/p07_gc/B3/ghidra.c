// ---- 0x140001070 FUN_140001070 (size=2836) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

undefined8 FUN_140001070(void)

{
  char *pcVar1;
  char cVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  void *pvVar6;
  FILE *_File;
  size_t sVar7;
  undefined8 uVar8;
  uint uVar9;
  longlong lVar10;
  longlong lVar11;
  longlong *plVar12;
  size_t sVar13;
  char *pcVar14;
  FILE *pFVar15;
  void *_Memory;
  ulonglong uVar16;
  undefined8 uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  size_t sVar20;
  ulonglong uVar21;
  size_t sVar22;
  void *local_res10;
  char *local_res18;
  longlong local_1078;
  char *local_1070;
  char *local_1068;
  char *local_1060;
  longlong alStack_1038 [512];
  
  sVar13 = 0x1000;
  local_res10 = malloc(0x1000);
  if (local_res10 != (void *)0x0) {
    sVar22 = 0;
    _Memory = local_res10;
    sVar20 = sVar22;
    do {
      pvVar6 = _Memory;
      if (sVar20 == sVar13) {
        sVar13 = sVar13 * 2;
        pvVar6 = realloc(_Memory,sVar13);
        local_res10 = pvVar6;
        if (pvVar6 == (void *)0x0) {
          free(_Memory);
          goto LAB_1400011bc;
        }
      }
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)((longlong)pvVar6 + sVar20),1,sVar13 - sVar20,_File);
      sVar20 = sVar20 + sVar7;
      _Memory = pvVar6;
    } while (sVar7 != 0);
    if (pvVar6 != (void *)0x0) {
      uVar8 = 0;
      uVar21 = 0;
      memset(&DAT_140004920,0,0xe000);
      memset(&DAT_140004120,0,0x800);
      pFVar15 = (FILE *)0x0;
      DAT_140012928 = 0;
      DAT_140012938 = 0;
      DAT_140012920 = (FILE *)0x0;
      DAT_140012930 = 0;
      if (sVar20 == 0) {
LAB_140001b51:
        free(pvVar6);
        return uVar8;
      }
LAB_140001190:
      uVar16 = 0;
      pcVar14 = (char *)((longlong)local_res10 + uVar21);
      do {
        if (sVar20 <= uVar21) goto LAB_1400011ee;
        pcVar1 = (char *)((longlong)local_res10 + uVar21);
        uVar21 = uVar21 + 1;
      } while (*pcVar1 != '\n');
      *pcVar1 = '\0';
LAB_1400011ee:
      sVar13 = strlen(pcVar14);
      if ((sVar13 != 0) && (pcVar14[sVar13 - 1] == '\r')) {
        pcVar14[sVar13 - 1] = '\0';
      }
      pvVar6 = local_res10;
      if (*pcVar14 == '\0') goto LAB_140001aef;
      do {
        if (7 < uVar16) break;
        for (; (cVar2 = *pcVar14, cVar2 == ' ' || (cVar2 == '\t')); pcVar14 = pcVar14 + 1) {
        }
        if (cVar2 == '\0') break;
        (&local_1078)[uVar16] = (longlong)pcVar14;
        uVar16 = uVar16 + 1;
        do {
          if ((cVar2 == ' ') || (cVar2 == '\t')) break;
          cVar2 = pcVar14[1];
          pcVar14 = pcVar14 + 1;
        } while (cVar2 != '\0');
        if (*pcVar14 == '\0') break;
        *pcVar14 = '\0';
        pcVar14 = pcVar14 + 1;
      } while (*pcVar14 != '\0');
      pcVar14 = local_1070;
      if (uVar16 == 0) goto LAB_140001aef;
      lVar11 = 0;
      do {
        lVar10 = lVar11 + 1;
        if (*(char *)(local_1078 + lVar11) != (&DAT_140003270)[lVar11]) {
          lVar11 = 0;
          goto LAB_140001460;
        }
        lVar11 = lVar10;
      } while (lVar10 != 4);
      if (uVar16 != 3) goto LAB_140001b37;
      uVar16 = 0;
      local_res18 = (char *)0x0;
      if (((((local_1070 == (char *)0x0) || (*local_1070 == '\0')) ||
           (uVar8 = strtoll(local_1070,&local_res18,10), pcVar1 = local_1068, local_res18 == pcVar14
           )) || ((*local_res18 != '\0' || (local_res18 = (char *)0x0, local_1068 == (char *)0x0))))
         || ((((*local_1068 == '\0' ||
               ((uVar4 = strtoll(local_1068,&local_res18,10), local_res18 == pcVar1 ||
                (*local_res18 != '\0')))) || (0xff < (uint)uVar8)) || (0xc < uVar4))))
      goto LAB_140001b37;
      do {
        uVar9 = (uint)uVar16;
        if ((&DAT_14000492c)[uVar16 * 0x70] == '\0') goto LAB_1400013b9;
        if ((&DAT_14000499c)[uVar16 * 0x70] == '\0') {
          uVar9 = uVar9 + 1;
          break;
        }
        if ((&DAT_140004a0c)[uVar16 * 0x70] == '\0') {
          uVar9 = uVar9 + 2;
          break;
        }
        if ((&DAT_140004a7c)[uVar16 * 0x70] == '\0') {
          uVar9 = uVar9 + 3;
          break;
        }
        uVar9 = uVar9 + 4;
        uVar16 = (ulonglong)uVar9;
      } while ((int)uVar9 < 0x200);
      if (uVar9 != 0x200) {
LAB_1400013b9:
        lVar11 = (longlong)(int)uVar9 * 0x70;
        bVar3 = 0;
        plVar12 = (longlong *)(&DAT_140004920 + lVar11);
        *plVar12 = 0;
        *(undefined8 *)(lVar11 + 0x140004928) = 0;
        *(undefined8 *)(&DAT_140004930 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004938) = 0;
        *(undefined8 *)(&DAT_140004940 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004948) = 0;
        *(undefined8 *)(&DAT_140004950 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004958) = 0;
        *(undefined8 *)(&DAT_140004960 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004968) = 0;
        *(undefined8 *)(&DAT_140004970 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004978) = 0;
        *(undefined8 *)(&DAT_140004980 + lVar11) = 0;
        *(undefined8 *)(lVar11 + 0x140004988) = 0;
        (&DAT_14000492c)[lVar11] = 1;
        (&DAT_14000492e)[lVar11] = (char)uVar4;
        if (2 < (int)uVar4) {
          bVar3 = (6 < (int)uVar4) + 1;
        }
        DAT_140012938 = DAT_140012938 + 1;
        lVar10 = DAT_140012930 + 1;
        (&DAT_14000492f)[lVar11] = bVar3;
        *plVar12 = lVar10;
        DAT_140012928 = DAT_140012928 + (&DAT_140003250)[bVar3];
        DAT_140012930 = lVar10;
        (&DAT_140004120)[(int)(uint)uVar8] = plVar12;
        FUN_140001010("new %lld id=%llu\n",uVar8,lVar10,_File);
        goto LAB_140001ae2;
      }
      puts("ERR oom");
      uVar8 = 5;
      goto LAB_140001b51;
    }
  }
LAB_1400011bc:
  puts("ERR mem");
  return 3;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001460:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_14000329c)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001570;
    }
  }
  if ((((uVar16 == 3) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
      ((*local_1070 != '\0' &&
       (((uVar4 = strtoll(local_1070,&local_res18,10), pcVar1 = local_1068, local_res18 != pcVar14
         && (*local_res18 == '\0')) && (local_res18 = (char *)0x0, local_1068 != (char *)0x0))))))
     && (((*local_1068 != '\0' &&
          (uVar16 = strtoll(local_1068,&local_res18,10), local_res18 != pcVar1)) &&
         ((*local_res18 == '\0' && (uVar16 < 0x100000000)))))) {
    if ((uVar4 < 0x100) && ((&DAT_140004120)[(int)uVar4] != 0)) {
      *(int *)((&DAT_140004120)[(int)uVar4] + 8) = (int)uVar16;
      goto LAB_140001ae2;
    }
    goto LAB_140001b1c;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001570:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032ac)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001630;
    }
  }
  if ((((uVar16 == 2) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
      (*local_1070 != '\0')) &&
     ((uVar8 = strtoll(local_1070,&local_res18,10), local_res18 != pcVar14 && (*local_res18 == '\0')
      ))) {
    if (((uint)uVar8 < 0x100) && ((&DAT_140004120)[(int)(uint)uVar8] != 0)) {
      FUN_140001010("get %lld %u\n",uVar8,
                    (ulonglong)*(uint *)((&DAT_140004120)[(int)(uint)uVar8] + 8),_File);
      goto LAB_140001ae2;
    }
    goto LAB_140001b1c;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001630:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032c0)[lVar11]) {
      lVar11 = 0;
      goto LAB_1400017e0;
    }
  }
  if (((((uVar16 == 4) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
       ((*local_1070 != '\0' &&
        ((((uVar4 = strtoll(local_1070,&local_res18,10), pcVar1 = local_1068, local_res18 != pcVar14
           && (*local_res18 == '\0')) && (local_res18 = (char *)0x0, local_1068 != (char *)0x0)) &&
         ((*local_1068 != '\0' &&
          (iVar5 = strtoll(local_1068,&local_res18,10), pcVar14 = local_1060, local_res18 != pcVar1)
          ))))))) &&
      ((*local_res18 == '\0' &&
       ((local_res18 = (char *)0x0, local_1060 != (char *)0x0 && (*local_1060 != '\0')))))) &&
     ((uVar9 = strtoll(local_1060,&local_res18,10), local_res18 != pcVar14 && (*local_res18 == '\0')
      ))) {
    if ((uVar4 < 0x100) && (lVar11 = (&DAT_140004120)[(int)uVar4], lVar11 != 0)) {
      if ((-1 < iVar5) && (iVar5 < (int)(uint)*(byte *)(lVar11 + 0xe))) {
        if (uVar9 == 0xffffffff) {
          lVar10 = 0;
        }
        else if ((0xff < uVar9) || (lVar10 = (&DAT_140004120)[(int)uVar9], lVar10 == 0)) {
          pcVar14 = "ERR target";
          goto LAB_140001b3e;
        }
        DAT_140012920 = (FILE *)((longlong)&DAT_140012920->_ptr + 1);
        *(longlong *)((longlong)iVar5 * 8 + 0x10 + lVar11) = lVar10;
        _File = (FILE *)0x8;
        goto LAB_140001ae2;
      }
      pcVar14 = "ERR child";
      goto LAB_140001b3e;
    }
LAB_140001b1c:
    pcVar14 = "ERR slot";
    goto LAB_140001b3e;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_1400017e0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032e4)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001892;
    }
  }
  if (((uVar16 == 2) && (local_res18 = (char *)0x0, local_1070 != (char *)0x0)) &&
     (*local_1070 != '\0')) {
    uVar17 = 10;
    uVar8 = strtoll(local_1070,&local_res18);
    if ((local_res18 != pcVar14) && (*local_res18 == '\0')) {
      uVar4 = (uint)uVar8;
      if ((uVar4 < 0x100) && ((&DAT_140004120)[(int)uVar4] != 0)) {
        (&DAT_140004120)[(int)uVar4] = 0;
        FUN_140001010("drop %lld\n",uVar8,uVar17,_File);
        goto LAB_140001ae2;
      }
      goto LAB_140001b1c;
    }
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 8) {
LAB_140001892:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != "collect"[lVar11]) {
      lVar11 = 0;
      goto LAB_140001ab0;
    }
  }
  if (uVar16 == 1) {
    uVar16 = 0;
    uVar18 = 0;
    uVar19 = 0;
    lVar11 = 0;
    do {
      lVar10 = (&DAT_140004120)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar10 = (&DAT_140004128)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar11 = lVar11 + 2;
    } while (lVar11 != 0x100);
    iVar5 = (int)uVar16;
    while (iVar5 != 0) {
      uVar16 = (ulonglong)((int)uVar16 - 1);
      iVar5 = 0;
      lVar11 = alStack_1038[uVar16];
      if (*(char *)(lVar11 + 0xe) != '\0') {
        do {
          lVar10 = *(longlong *)(lVar11 + 0x10 + (longlong)iVar5 * 8);
          if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
            alStack_1038[uVar16] = lVar10;
            uVar16 = (ulonglong)((int)uVar16 + 1);
            uVar18 = (ulonglong)((int)uVar18 + 1);
            *(undefined1 *)(lVar10 + 0xd) = 1;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < (int)(uint)*(byte *)(lVar11 + 0xe));
      }
      iVar5 = (int)uVar16;
    }
    lVar11 = 0;
    do {
      lVar10 = lVar11 * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 1) * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 2) * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 3) * 0x70;
      if ((&DAT_14000492c)[lVar10] != '\0') {
        if ((&DAT_14000492d)[lVar10] == '\0') {
          DAT_140012938 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140012938;
          (&DAT_14000492c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003250)[(byte)(&DAT_14000492f)[lVar10]];
          DAT_140012928 = sVar22;
        }
        else {
          (&DAT_14000492d)[lVar10] = 0;
        }
      }
      lVar11 = lVar11 + 4;
    } while (lVar11 != 0x200);
    FUN_140001010("collect marked=%u freed=%u live=%u bytes=%llu\n",uVar18,uVar19,pFVar15);
    _File = pFVar15;
    goto LAB_140001ae2;
  }
  goto LAB_140001b37;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001ab0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_140003338)[lVar11]) goto LAB_140001b37;
  }
  if (uVar16 == 1) {
    _File = DAT_140012920;
    FUN_140001010("stat live=%u bytes=%llu barriers=%llu\n",pFVar15,sVar22,DAT_140012920);
LAB_140001ae2:
    pFVar15 = (FILE *)(ulonglong)DAT_140012938;
    sVar22 = DAT_140012928;
LAB_140001aef:
    uVar8 = 0;
    if (sVar20 <= uVar21) goto LAB_140001b51;
    goto LAB_140001190;
  }
LAB_140001b37:
  pcVar14 = "ERR cmd";
LAB_140001b3e:
  puts(pcVar14);
  uVar8 = 2;
  goto LAB_140001b51;
}

