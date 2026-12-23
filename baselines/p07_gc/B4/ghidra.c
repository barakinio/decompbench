// ---- 0x140001070 FUN_140001070 (size=2836) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001070(void)

{
  char *pcVar1;
  void *pvVar2;
  char cVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  void *_Memory;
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
  void *_Memory_00;
  ulonglong uVar16;
  undefined8 uVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  size_t sVar20;
  ulonglong uVar21;
  size_t sVar22;
  undefined1 auStack_10b8 [32];
  size_t local_1098;
  void *local_1088;
  void *local_1080;
  longlong local_1078;
  char *local_1070;
  char *local_1068;
  char *local_1060;
  longlong alStack_1038 [512];
  char *local_38;
  ulonglong local_30;
  
  local_30 = DAT_140005000 ^ (ulonglong)auStack_10b8;
  sVar13 = 0x1000;
  local_1080 = malloc(0x1000);
  if (local_1080 != (void *)0x0) {
    sVar22 = 0;
    _Memory_00 = local_1080;
    sVar20 = sVar22;
    do {
      _Memory = _Memory_00;
      pvVar2 = local_1080;
      if (sVar20 == sVar13) {
        sVar13 = sVar13 * 2;
        _Memory = realloc(_Memory_00,sVar13);
        pvVar2 = _Memory;
        if (_Memory == (void *)0x0) {
          free(_Memory_00);
          goto LAB_1400011bc;
        }
      }
      local_1080 = pvVar2;
      _File = (FILE *)__acrt_iob_func(0);
      sVar7 = fread((void *)((longlong)_Memory + sVar20),1,sVar13 - sVar20,_File);
      sVar20 = sVar20 + sVar7;
      _Memory_00 = _Memory;
    } while (sVar7 != 0);
    if (_Memory != (void *)0x0) {
      uVar21 = 0;
      memset(&DAT_140005900,0,0xe000);
      memset(&DAT_140005100,0,0x800);
      pFVar15 = (FILE *)0x0;
      DAT_140013908 = 0;
      DAT_140013918 = 0;
      DAT_140013900 = (FILE *)0x0;
      DAT_140013910 = 0;
      if (sVar20 != 0) {
        local_1088 = local_1080;
LAB_140001191:
        uVar16 = 0;
        pcVar14 = (char *)((longlong)local_1088 + uVar21);
        do {
          if (sVar20 <= uVar21) goto LAB_1400011f9;
          pcVar1 = (char *)((longlong)local_1080 + uVar21);
          uVar21 = uVar21 + 1;
        } while (*pcVar1 != '\n');
        *pcVar1 = '\0';
LAB_1400011f9:
        sVar13 = strlen(pcVar14);
        if ((sVar13 != 0) && (pcVar14[sVar13 - 1] == '\r')) {
          pcVar14[sVar13 - 1] = '\0';
        }
        if (*pcVar14 == '\0') goto LAB_140001aff;
        do {
          if (7 < uVar16) break;
          for (; (cVar3 = *pcVar14, cVar3 == ' ' || (cVar3 == '\t')); pcVar14 = pcVar14 + 1) {
          }
          if (cVar3 == '\0') break;
          (&local_1078)[uVar16] = (longlong)pcVar14;
          uVar16 = uVar16 + 1;
          do {
            if ((cVar3 == ' ') || (cVar3 == '\t')) break;
            cVar3 = pcVar14[1];
            pcVar14 = pcVar14 + 1;
          } while (cVar3 != '\0');
          if (*pcVar14 == '\0') break;
          *pcVar14 = '\0';
          pcVar14 = pcVar14 + 1;
        } while (*pcVar14 != '\0');
        pcVar14 = local_1070;
        if (uVar16 == 0) goto LAB_140001aff;
        lVar11 = 0;
        do {
          lVar10 = lVar11 + 1;
          if (*(char *)(local_1078 + lVar11) != (&DAT_140003290)[lVar11]) {
            lVar11 = 0;
            goto LAB_140001470;
          }
          lVar11 = lVar10;
        } while (lVar10 != 4);
        if (uVar16 != 3) goto LAB_140001b43;
        uVar16 = 0;
        local_38 = (char *)0x0;
        if (((((local_1070 == (char *)0x0) || (*local_1070 == '\0')) ||
             (uVar8 = strtoll(local_1070,&local_38,10), pcVar1 = local_1068, local_38 == pcVar14))
            || ((*local_38 != '\0' || (local_38 = (char *)0x0, local_1068 == (char *)0x0)))) ||
           ((((*local_1068 == '\0' ||
              ((uVar5 = strtoll(local_1068,&local_38,10), local_38 == pcVar1 || (*local_38 != '\0'))
              )) || (0xff < (uint)uVar8)) || (0xc < uVar5)))) goto LAB_140001b43;
        do {
          uVar9 = (uint)uVar16;
          if ((&DAT_14000590c)[uVar16 * 0x70] == '\0') goto LAB_1400013c9;
          if ((&DAT_14000597c)[uVar16 * 0x70] == '\0') {
            uVar9 = uVar9 + 1;
            break;
          }
          if ((&DAT_1400059ec)[uVar16 * 0x70] == '\0') {
            uVar9 = uVar9 + 2;
            break;
          }
          if ((&DAT_140005a5c)[uVar16 * 0x70] == '\0') {
            uVar9 = uVar9 + 3;
            break;
          }
          uVar9 = uVar9 + 4;
          uVar16 = (ulonglong)uVar9;
        } while ((int)uVar9 < 0x200);
        if (uVar9 != 0x200) {
LAB_1400013c9:
          lVar11 = (longlong)(int)uVar9 * 0x70;
          bVar4 = 0;
          plVar12 = (longlong *)(&DAT_140005900 + lVar11);
          *plVar12 = 0;
          *(undefined8 *)(lVar11 + 0x140005908) = 0;
          *(undefined8 *)(&DAT_140005910 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005918) = 0;
          *(undefined8 *)(&DAT_140005920 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005928) = 0;
          *(undefined8 *)(&DAT_140005930 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005938) = 0;
          *(undefined8 *)(&DAT_140005940 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005948) = 0;
          *(undefined8 *)(&DAT_140005950 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005958) = 0;
          *(undefined8 *)(&DAT_140005960 + lVar11) = 0;
          *(undefined8 *)(lVar11 + 0x140005968) = 0;
          (&DAT_14000590c)[lVar11] = 1;
          (&DAT_14000590e)[lVar11] = (char)uVar5;
          if (2 < (int)uVar5) {
            bVar4 = (6 < (int)uVar5) + 1;
          }
          DAT_140013918 = DAT_140013918 + 1;
          lVar10 = DAT_140013910 + 1;
          (&DAT_14000590f)[lVar11] = bVar4;
          *plVar12 = lVar10;
          DAT_140013908 = DAT_140013908 + (&DAT_140003270)[bVar4];
          DAT_140013910 = lVar10;
          (&DAT_140005100)[(int)(uint)uVar8] = plVar12;
          FUN_140001010("new %lld id=%llu\n",uVar8,lVar10,_File);
          goto LAB_140001af2;
        }
        puts("ERR oom");
        _Memory = local_1088;
      }
LAB_140001b5b:
      free(_Memory);
      goto LAB_1400011ce;
    }
  }
LAB_1400011bc:
  puts("ERR mem");
LAB_1400011ce:
  FUN_140001ba0(local_30 ^ (ulonglong)auStack_10b8);
  return;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001470:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032bc)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001580;
    }
  }
  if ((((uVar16 == 3) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
      ((*local_1070 != '\0' &&
       (((uVar5 = strtoll(local_1070,&local_38,10), pcVar1 = local_1068, local_38 != pcVar14 &&
         (*local_38 == '\0')) && (local_38 = (char *)0x0, local_1068 != (char *)0x0)))))) &&
     (((*local_1068 != '\0' && (uVar16 = strtoll(local_1068,&local_38,10), local_38 != pcVar1)) &&
      ((*local_38 == '\0' && (uVar16 < 0x100000000)))))) {
    if ((uVar5 < 0x100) && ((&DAT_140005100)[(int)uVar5] != 0)) {
      *(int *)((&DAT_140005100)[(int)uVar5] + 8) = (int)uVar16;
      goto LAB_140001af2;
    }
    goto LAB_140001b28;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 4) {
LAB_140001580:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032cc)[lVar11]) {
      lVar11 = 0;
      goto LAB_140001640;
    }
  }
  if ((((uVar16 == 2) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
      (*local_1070 != '\0')) &&
     ((uVar8 = strtoll(local_1070,&local_38,10), local_38 != pcVar14 && (*local_38 == '\0')))) {
    if (((uint)uVar8 < 0x100) && ((&DAT_140005100)[(int)(uint)uVar8] != 0)) {
      FUN_140001010("get %lld %u\n",uVar8,
                    (ulonglong)*(uint *)((&DAT_140005100)[(int)(uint)uVar8] + 8),_File);
      goto LAB_140001af2;
    }
    goto LAB_140001b28;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001640:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_1400032e0)[lVar11]) {
      lVar11 = 0;
      goto LAB_1400017f0;
    }
  }
  if (((((uVar16 == 4) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
       ((*local_1070 != '\0' &&
        ((((uVar5 = strtoll(local_1070,&local_38,10), pcVar1 = local_1068, local_38 != pcVar14 &&
           (*local_38 == '\0')) && (local_38 = (char *)0x0, local_1068 != (char *)0x0)) &&
         ((*local_1068 != '\0' &&
          (iVar6 = strtoll(local_1068,&local_38,10), pcVar14 = local_1060, local_38 != pcVar1)))))))
       ) && ((*local_38 == '\0' &&
             ((local_38 = (char *)0x0, local_1060 != (char *)0x0 && (*local_1060 != '\0')))))) &&
     ((uVar9 = strtoll(local_1060,&local_38,10), local_38 != pcVar14 && (*local_38 == '\0')))) {
    if ((uVar5 < 0x100) && (lVar11 = (&DAT_140005100)[(int)uVar5], lVar11 != 0)) {
      if ((-1 < iVar6) && (iVar6 < (int)(uint)*(byte *)(lVar11 + 0xe))) {
        if (uVar9 == 0xffffffff) {
          lVar10 = 0;
        }
        else if ((0xff < uVar9) || (lVar10 = (&DAT_140005100)[(int)uVar9], lVar10 == 0)) {
          pcVar14 = "ERR target";
          goto LAB_140001b4a;
        }
        DAT_140013900 = (FILE *)((longlong)&DAT_140013900->_ptr + 1);
        *(longlong *)((longlong)iVar6 * 8 + 0x10 + lVar11) = lVar10;
        _File = (FILE *)0x8;
        goto LAB_140001af2;
      }
      pcVar14 = "ERR child";
      goto LAB_140001b4a;
    }
LAB_140001b28:
    pcVar14 = "ERR slot";
    goto LAB_140001b4a;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_1400017f0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_140003304)[lVar11]) {
      lVar11 = 0;
      goto LAB_1400018a2;
    }
  }
  if (((uVar16 == 2) && (local_38 = (char *)0x0, local_1070 != (char *)0x0)) &&
     (*local_1070 != '\0')) {
    uVar17 = 10;
    uVar8 = strtoll(local_1070,&local_38);
    if ((local_38 != pcVar14) && (*local_38 == '\0')) {
      uVar5 = (uint)uVar8;
      if ((uVar5 < 0x100) && ((&DAT_140005100)[(int)uVar5] != 0)) {
        (&DAT_140005100)[(int)uVar5] = 0;
        FUN_140001010("drop %lld\n",uVar8,uVar17,_File);
        goto LAB_140001af2;
      }
      goto LAB_140001b28;
    }
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 8) {
LAB_1400018a2:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != "collect"[lVar11]) {
      lVar11 = 0;
      goto LAB_140001ac0;
    }
  }
  if (uVar16 == 1) {
    uVar16 = 0;
    uVar18 = 0;
    uVar19 = 0;
    lVar11 = 0;
    do {
      lVar10 = (&DAT_140005100)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar10 = (&DAT_140005108)[lVar11];
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
        alStack_1038[uVar16] = lVar10;
        uVar16 = (ulonglong)((int)uVar16 + 1);
        uVar18 = (ulonglong)((int)uVar18 + 1);
        *(undefined1 *)(lVar10 + 0xd) = 1;
      }
      lVar11 = lVar11 + 2;
    } while (lVar11 != 0x100);
    iVar6 = (int)uVar16;
    while (iVar6 != 0) {
      uVar16 = (ulonglong)((int)uVar16 - 1);
      iVar6 = 0;
      lVar11 = alStack_1038[uVar16];
      if (*(char *)(lVar11 + 0xe) != '\0') {
        do {
          lVar10 = *(longlong *)(lVar11 + 0x10 + (longlong)iVar6 * 8);
          if ((lVar10 != 0) && (*(char *)(lVar10 + 0xd) == '\0')) {
            alStack_1038[uVar16] = lVar10;
            uVar16 = (ulonglong)((int)uVar16 + 1);
            uVar18 = (ulonglong)((int)uVar18 + 1);
            *(undefined1 *)(lVar10 + 0xd) = 1;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < (int)(uint)*(byte *)(lVar11 + 0xe));
      }
      iVar6 = (int)uVar16;
    }
    lVar11 = 0;
    do {
      lVar10 = lVar11 * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 1) * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 2) * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar10 = (lVar11 + 3) * 0x70;
      if ((&DAT_14000590c)[lVar10] != '\0') {
        if ((&DAT_14000590d)[lVar10] == '\0') {
          DAT_140013918 = (int)pFVar15 - 1;
          pFVar15 = (FILE *)(ulonglong)DAT_140013918;
          (&DAT_14000590c)[lVar10] = 0;
          uVar19 = (ulonglong)((int)uVar19 + 1);
          sVar22 = sVar22 - (&DAT_140003270)[(byte)(&DAT_14000590f)[lVar10]];
          DAT_140013908 = sVar22;
        }
        else {
          (&DAT_14000590d)[lVar10] = 0;
        }
      }
      lVar11 = lVar11 + 4;
    } while (lVar11 != 0x200);
    local_1098 = sVar22;
    FUN_140001010("collect marked=%u freed=%u live=%u bytes=%llu\n",uVar18,uVar19,pFVar15);
    _File = pFVar15;
    goto LAB_140001af2;
  }
  goto LAB_140001b43;
  while (lVar11 = lVar10, lVar10 != 5) {
LAB_140001ac0:
    lVar10 = lVar11 + 1;
    if (*(char *)(local_1078 + lVar11) != (&DAT_140003358)[lVar11]) goto LAB_140001b43;
  }
  if (uVar16 == 1) {
    _File = DAT_140013900;
    FUN_140001010("stat live=%u bytes=%llu barriers=%llu\n",pFVar15,sVar22,DAT_140013900);
LAB_140001af2:
    pFVar15 = (FILE *)(ulonglong)DAT_140013918;
    sVar22 = DAT_140013908;
LAB_140001aff:
    _Memory = local_1088;
    if (sVar20 <= uVar21) goto LAB_140001b5b;
    goto LAB_140001191;
  }
LAB_140001b43:
  pcVar14 = "ERR cmd";
LAB_140001b4a:
  puts(pcVar14);
  _Memory = local_1088;
  goto LAB_140001b5b;
}

