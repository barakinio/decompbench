// ---- 0x140001000 FUN_140001000 (size=316) ----

undefined8 FUN_140001000(uint param_1,uint param_2,longlong *param_3)

{
  byte bVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  uint uVar5;
  ulonglong uVar6;
  
  if ((0xff < param_1) || (0xc < param_2)) {
    return 0;
  }
  uVar6 = 0;
  do {
    uVar5 = (uint)uVar6;
    if ((&DAT_1400050ac)[uVar6 * 0x70] == '\0') goto LAB_1400010a0;
    if ((&DAT_14000511c)[uVar6 * 0x70] == '\0') {
      uVar5 = uVar5 + 1;
      break;
    }
    if ((&DAT_14000518c)[uVar6 * 0x70] == '\0') {
      uVar5 = uVar5 + 2;
      break;
    }
    if ((&DAT_1400051fc)[uVar6 * 0x70] == '\0') {
      uVar5 = uVar5 + 3;
      break;
    }
    uVar5 = uVar5 + 4;
    uVar6 = (ulonglong)uVar5;
  } while ((int)uVar5 < 0x200);
  if (uVar5 == 0x200) {
    return 0xffffffff;
  }
LAB_1400010a0:
  lVar2 = (longlong)(int)uVar5 * 0x70;
  bVar1 = 0;
  plVar4 = (longlong *)(&DAT_1400050a0 + lVar2);
  *plVar4 = 0;
  *(undefined8 *)(lVar2 + 0x1400050a8) = 0;
  *(undefined8 *)(&DAT_1400050b0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050b8) = 0;
  *(undefined8 *)(&DAT_1400050c0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050c8) = 0;
  *(undefined8 *)(&DAT_1400050d0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050d8) = 0;
  *(undefined8 *)(&DAT_1400050e0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050e8) = 0;
  *(undefined8 *)(&DAT_1400050f0 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x1400050f8) = 0;
  *(undefined8 *)(&DAT_140005100 + lVar2) = 0;
  *(undefined8 *)(lVar2 + 0x140005108) = 0;
  (&DAT_1400050ac)[lVar2] = 1;
  (&DAT_1400050ae)[lVar2] = (char)param_2;
  if (2 < (int)param_2) {
    bVar1 = (6 < (int)param_2) + 1;
  }
  DAT_1400138a0 = DAT_1400138a0 + 1;
  lVar3 = DAT_1400138b8 + 1;
  (&DAT_1400050af)[lVar2] = bVar1;
  DAT_1400138b8 = lVar3;
  *plVar4 = lVar3;
  DAT_1400138a8 = DAT_1400138a8 + (&DAT_140003260)[bVar1];
  (&DAT_1400130a0)[(int)param_1] = plVar4;
  if (param_3 != (longlong *)0x0) {
    *param_3 = lVar3;
  }
  return 1;
}

// ---- 0x140001140 FUN_140001140 (size=599) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001140(int *param_1,int *param_2)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  int iVar7;
  int iVar8;
  longlong local_1008 [511];
  undefined8 uStack_10;
  
  uStack_10 = 0x140001155;
  uVar5 = 0;
  iVar7 = 0;
  iVar8 = 0;
  lVar6 = 0;
  do {
    lVar2 = (&DAT_1400130a0)[lVar6];
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
      local_1008[uVar5] = lVar2;
      uVar5 = (ulonglong)((int)uVar5 + 1);
      iVar7 = iVar7 + 1;
      *(undefined1 *)(lVar2 + 0xd) = 1;
    }
    lVar2 = (&DAT_1400130a8)[lVar6];
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
      local_1008[uVar5] = lVar2;
      uVar5 = (ulonglong)((int)uVar5 + 1);
      iVar7 = iVar7 + 1;
      *(undefined1 *)(lVar2 + 0xd) = 1;
    }
    lVar6 = lVar6 + 2;
  } while (lVar6 != 0x100);
  iVar4 = (int)uVar5;
  iVar3 = DAT_1400138a0;
  lVar6 = DAT_1400138a8;
  while (DAT_1400138a0 = iVar3, DAT_1400138a8 = lVar6, iVar4 != 0) {
    uVar5 = (ulonglong)((int)uVar5 - 1);
    iVar3 = 0;
    lVar6 = local_1008[uVar5];
    if (*(char *)(lVar6 + 0xe) != '\0') {
      do {
        lVar2 = *(longlong *)(lVar6 + 0x10 + (longlong)iVar3 * 8);
        if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
          local_1008[uVar5] = lVar2;
          uVar5 = (ulonglong)((int)uVar5 + 1);
          iVar7 = iVar7 + 1;
          *(undefined1 *)(lVar2 + 0xd) = 1;
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 < (int)(uint)*(byte *)(lVar6 + 0xe));
    }
    iVar3 = DAT_1400138a0;
    lVar6 = DAT_1400138a8;
    iVar4 = (int)uVar5;
  }
  lVar2 = 0;
  do {
    lVar1 = lVar2 * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003260)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar1 = (lVar2 + 1) * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003260)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar1 = (lVar2 + 2) * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003260)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar1 = (lVar2 + 3) * 0x70;
    if ((&DAT_1400050ac)[lVar1] != '\0') {
      if ((&DAT_1400050ad)[lVar1] == '\0') {
        iVar3 = iVar3 + -1;
        (&DAT_1400050ac)[lVar1] = 0;
        iVar8 = iVar8 + 1;
        lVar6 = lVar6 - (&DAT_140003260)[(byte)(&DAT_1400050af)[lVar1]];
        DAT_1400138a0 = iVar3;
        DAT_1400138a8 = lVar6;
      }
      else {
        (&DAT_1400050ad)[lVar1] = 0;
      }
    }
    lVar2 = lVar2 + 4;
  } while (lVar2 != 0x200);
  *param_1 = iVar7;
  *param_2 = iVar8;
  return;
}

// ---- 0x1400013A0 FUN_1400013a0 (size=42) ----

undefined8 FUN_1400013a0(uint param_1)

{
  if ((param_1 < 0x100) && ((&DAT_1400130a0)[(int)param_1] != 0)) {
    (&DAT_1400130a0)[(int)param_1] = 0;
    return 1;
  }
  return 0;
}

// ---- 0x1400013D0 FUN_1400013d0 (size=41) ----

undefined8 FUN_1400013d0(uint param_1,undefined4 *param_2)

{
  if ((param_1 < 0x100) && ((&DAT_1400130a0)[(int)param_1] != 0)) {
    *param_2 = *(undefined4 *)((&DAT_1400130a0)[(int)param_1] + 8);
    return 1;
  }
  return 0;
}

// ---- 0x140001400 FUN_140001400 (size=78) ----

void FUN_140001400(void)

{
  memset(&DAT_1400050a0,0,0xe000);
  memset(&DAT_1400130a0,0,0x800);
  DAT_1400138a0 = 0;
  DAT_1400138a8 = 0;
  DAT_1400138b0 = 0;
  DAT_1400138b8 = 0;
  return;
}

// ---- 0x140001450 FUN_140001450 (size=127) ----

undefined8 FUN_140001450(uint param_1,int param_2,uint param_3)

{
  longlong lVar1;
  
  if ((0xff < param_1) || (lVar1 = (&DAT_1400130a0)[(int)param_1], lVar1 == 0)) {
    return 0;
  }
  if ((-1 < param_2) && (param_2 < (int)(uint)*(byte *)(lVar1 + 0xe))) {
    if (param_3 == 0xffffffff) {
      DAT_1400138b0 = DAT_1400138b0 + 1;
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) = 0;
      return 1;
    }
    if ((param_3 < 0x100) && ((&DAT_1400130a0)[(int)param_3] != 0)) {
      DAT_1400138b0 = DAT_1400138b0 + 1;
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) = (&DAT_1400130a0)[(int)param_3];
      return 1;
    }
    return 0xfffffffe;
  }
  return 0xffffffff;
}

// ---- 0x1400014D0 FUN_1400014d0 (size=39) ----

undefined8 FUN_1400014d0(uint param_1,undefined4 param_2)

{
  if ((param_1 < 0x100) && ((&DAT_1400130a0)[(int)param_1] != 0)) {
    *(undefined4 *)((&DAT_1400130a0)[(int)param_1] + 8) = param_2;
    return 1;
  }
  return 0;
}

// ---- 0x140001500 FUN_140001500 (size=29) ----

void FUN_140001500(undefined4 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  *param_1 = DAT_1400138a0;
  *param_2 = DAT_1400138a8;
  *param_3 = DAT_1400138b0;
  return;
}

// ---- 0x140001570 FUN_140001570 (size=1804) ----

size_t FUN_140001570(void)

{
  char *pcVar1;
  FILE *pFVar2;
  FILE *pFVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  void *pvVar8;
  void *pvVar9;
  FILE *_File;
  size_t sVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  size_t sVar18;
  char *pcVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  size_t sVar22;
  size_t sVar23;
  undefined8 local_res8;
  FILE *local_res10;
  ulonglong local_res18;
  void *local_res20;
  undefined8 local_98;
  undefined8 local_90;
  longlong local_88;
  FILE *local_80;
  FILE *local_78;
  FILE *local_70;
  
  sVar18 = 0x1000;
  pvVar8 = malloc(0x1000);
  if (pvVar8 == (void *)0x0) {
LAB_14000164c:
    puts("ERR mem");
    return 3;
  }
  sVar22 = 0;
  sVar23 = sVar22;
  do {
    pvVar9 = pvVar8;
    if (sVar23 == sVar18) {
      sVar18 = sVar18 * 2;
      pvVar9 = realloc(pvVar8,sVar18);
      if (pvVar9 == (void *)0x0) {
        free(pvVar8);
        goto LAB_14000164c;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    sVar10 = fread((void *)((longlong)pvVar9 + sVar23),1,sVar18 - sVar23,_File);
    sVar23 = sVar23 + sVar10;
    pvVar8 = pvVar9;
  } while (sVar10 != 0);
  if (pvVar9 == (void *)0x0) goto LAB_14000164c;
  FUN_140001400();
  uVar21 = sVar22;
  if (sVar23 == 0) {
LAB_140001c51:
    free(pvVar8);
    return sVar22;
  }
LAB_140001622:
  local_res20 = pvVar8;
  uVar13 = 0;
  pcVar19 = (char *)((longlong)local_res20 + uVar21);
  do {
    if (sVar23 <= uVar21) goto LAB_140001674;
    pcVar1 = (char *)((longlong)pvVar9 + uVar21);
    uVar21 = uVar21 + 1;
  } while (*pcVar1 != '\n');
  *pcVar1 = '\0';
LAB_140001674:
  sVar18 = strlen(pcVar19);
  if ((sVar18 != 0) && (pcVar19[sVar18 - 1] == '\r')) {
    pcVar19[sVar18 - 1] = '\0';
  }
  uVar20 = uVar13;
  if (*pcVar19 == '\0') goto LAB_140001bfd;
  do {
    if (7 < uVar20) break;
    for (; (cVar4 = *pcVar19, cVar4 == ' ' || (cVar4 == '\t')); pcVar19 = pcVar19 + 1) {
    }
    if (cVar4 == '\0') break;
    (&local_88)[uVar20] = (longlong)pcVar19;
    uVar20 = uVar20 + 1;
    do {
      if ((cVar4 == ' ') || (cVar4 == '\t')) break;
      cVar4 = pcVar19[1];
      pcVar19 = pcVar19 + 1;
    } while (cVar4 != '\0');
    if (*pcVar19 == '\0') break;
    *pcVar19 = '\0';
    pcVar19 = pcVar19 + 1;
  } while (*pcVar19 != '\0');
  pFVar2 = local_80;
  uVar17 = uVar13;
  if (uVar20 == 0) goto LAB_140001bfd;
  do {
    uVar15 = uVar17 + 1;
    uVar16 = uVar13;
    if (*(char *)(local_88 + uVar17) != (&DAT_140003280)[uVar17]) goto LAB_1400017f0;
    uVar17 = uVar15;
  } while (uVar15 != 4);
  local_res10 = (FILE *)0x0;
  if ((((uVar20 == 3) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
      ((*(char *)&local_80->_ptr != '\0' &&
       ((((uVar11 = strtoll(local_80,&local_res8,10), pFVar3 = local_78, local_res8 != pFVar2 &&
          (*(char *)&local_res8->_ptr == '\0')) &&
         (local_res8 = (FILE *)0x0, local_78 != (FILE *)0x0)) &&
        ((*(char *)&local_78->_ptr != '\0' &&
         (uVar5 = strtoll(local_78,&local_res8,10), local_res8 != pFVar3)))))))) &&
     (*(char *)&local_res8->_ptr == '\0')) {
    uVar12 = FUN_140001000((uint)uVar11,uVar5,(longlong *)&local_res10);
    if ((int)uVar12 == 0) goto LAB_140001c32;
    if (-1 < (int)uVar12) {
      FUN_140001cf0("new %lld id=%llu\n",uVar11,local_res10,_File);
      goto LAB_140001bfd;
    }
    puts("ERR oom");
    sVar22 = 5;
    pvVar8 = local_res20;
    goto LAB_140001c51;
  }
  goto LAB_140001c32;
  while (uVar16 = uVar15, uVar15 != 4) {
LAB_1400017f0:
    uVar15 = uVar16 + 1;
    uVar17 = uVar13;
    if (*(char *)(local_88 + uVar16) != (&DAT_1400032ac)[uVar16]) goto LAB_1400018d0;
  }
  if ((((((uVar20 == 3) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
        ((*(char *)&local_80->_ptr != '\0' &&
         (((uVar5 = strtoll(local_80,&local_res8,10), pFVar3 = local_78, local_res8 != pFVar2 &&
           (*(char *)&local_res8->_ptr == '\0')) &&
          (local_res8 = (FILE *)0x0, local_78 != (FILE *)0x0)))))) &&
       ((*(char *)&local_78->_ptr != '\0' &&
        (uVar13 = strtoll(local_78,&local_res8,10), local_res8 != pFVar3)))) &&
      (*(char *)&local_res8->_ptr == '\0')) && (uVar13 < 0x100000000)) {
    uVar11 = FUN_1400014d0(uVar5,(int)uVar13);
    if ((int)uVar11 != 0) goto LAB_140001bfd;
    goto LAB_1400018ba;
  }
  goto LAB_140001c32;
  while (uVar17 = uVar15, uVar15 != 4) {
LAB_1400018d0:
    uVar15 = uVar17 + 1;
    uVar16 = uVar13;
    if (*(char *)(local_88 + uVar17) != (&DAT_1400032bc)[uVar17]) goto LAB_140001970;
  }
  local_res8 = (FILE *)((ulonglong)local_res8 & 0xffffffff00000000);
  if ((((uVar20 == 2) && (local_res10 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
      (*(char *)&local_80->_ptr != '\0')) &&
     ((uVar11 = strtoll(local_80,&local_res10,10), local_res10 != pFVar2 &&
      (*(char *)&local_res10->_ptr == '\0')))) {
    uVar12 = FUN_1400013d0((uint)uVar11,(undefined4 *)&local_res8);
    if ((int)uVar12 != 0) {
      FUN_140001cf0("get %lld %u\n",uVar11,(ulonglong)local_res8 & 0xffffffff,_File);
      goto LAB_140001bfd;
    }
    goto LAB_1400018ba;
  }
  goto LAB_140001c32;
  while (uVar16 = uVar15, uVar15 != 5) {
LAB_140001970:
    uVar15 = uVar16 + 1;
    uVar17 = uVar13;
    if (*(char *)(local_88 + uVar16) != (&DAT_1400032d0)[uVar16]) goto LAB_140001aa0;
  }
  if (((((uVar20 == 4) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
       ((*(char *)&local_80->_ptr != '\0' &&
        ((((uVar5 = strtoll(local_80,&local_res8,10), pFVar3 = local_78, local_res8 != pFVar2 &&
           (*(char *)&local_res8->_ptr == '\0')) &&
          (local_res8 = (FILE *)0x0, local_78 != (FILE *)0x0)) &&
         ((*(char *)&local_78->_ptr != '\0' &&
          (iVar6 = strtoll(local_78,&local_res8,10), pFVar2 = local_70, local_res8 != pFVar3))))))))
      && ((*(char *)&local_res8->_ptr == '\0' &&
          ((local_res8 = (FILE *)0x0, local_70 != (FILE *)0x0 && (*(char *)&local_70->_ptr != '\0'))
          )))) &&
     ((uVar7 = strtoll(local_70,&local_res8,10), local_res8 != pFVar2 &&
      (*(char *)&local_res8->_ptr == '\0')))) {
    uVar11 = FUN_140001450(uVar5,iVar6,uVar7);
    iVar6 = (int)uVar11;
    if (iVar6 != 0) {
      if (iVar6 == -1) {
        pcVar19 = "ERR child";
      }
      else {
        if (iVar6 != -2) goto LAB_140001bfd;
        pcVar19 = "ERR target";
      }
      goto LAB_140001c39;
    }
LAB_1400018ba:
    pcVar19 = "ERR slot";
    goto LAB_140001c39;
  }
  goto LAB_140001c32;
  while (uVar17 = uVar15, uVar15 != 5) {
LAB_140001aa0:
    uVar15 = uVar17 + 1;
    uVar16 = uVar13;
    if (*(char *)(local_88 + uVar17) != (&DAT_1400032f4)[uVar17]) goto LAB_140001b31;
  }
  if (((uVar20 == 2) && (local_res8 = (FILE *)0x0, local_80 != (FILE *)0x0)) &&
     (*(char *)&local_80->_ptr != '\0')) {
    uVar12 = 10;
    uVar11 = strtoll(local_80,&local_res8);
    if ((local_res8 != pFVar2) && (*(char *)&local_res8->_ptr == '\0')) {
      uVar14 = FUN_1400013a0((uint)uVar11);
      if ((int)uVar14 != 0) {
        FUN_140001cf0("drop %lld\n",uVar11,uVar12,_File);
        goto LAB_140001bfd;
      }
      goto LAB_1400018ba;
    }
  }
  goto LAB_140001c32;
  while (uVar16 = uVar17, uVar17 != 8) {
LAB_140001b31:
    uVar17 = uVar16 + 1;
    if (*(char *)(local_88 + uVar16) != "collect"[uVar16]) goto LAB_140001bb0;
  }
  local_res18 = local_res18 & 0xffffffff00000000;
  local_res10 = (FILE *)((ulonglong)local_res10 & 0xffffffff00000000);
  local_res8 = (FILE *)((ulonglong)local_res8._4_4_ << 0x20);
  local_98 = 0;
  local_90 = 0;
  if (uVar20 == 1) {
    FUN_140001140((int *)&local_res18,(int *)&local_res10);
    FUN_140001500((undefined4 *)&local_res8,&local_98,&local_90);
    _File = (FILE *)((ulonglong)local_res8 & 0xffffffff);
    FUN_140001cf0("collect marked=%u freed=%u live=%u bytes=%llu\n",local_res18 & 0xffffffff,
                  (ulonglong)local_res10 & 0xffffffff,_File);
    goto LAB_140001bfd;
  }
  goto LAB_140001c32;
  while (uVar13 = uVar17, uVar17 != 5) {
LAB_140001bb0:
    uVar17 = uVar13 + 1;
    if (*(char *)(local_88 + uVar13) != (&DAT_140003348)[uVar13]) goto LAB_140001c32;
  }
  local_res8 = (FILE *)((ulonglong)local_res8._4_4_ << 0x20);
  local_res18 = 0;
  local_res10 = (FILE *)0x0;
  if (uVar20 == 1) {
    FUN_140001500((undefined4 *)&local_res8,&local_res18,&local_res10);
    _File = local_res10;
    FUN_140001cf0("stat live=%u bytes=%llu barriers=%llu\n",(ulonglong)local_res8 & 0xffffffff,
                  local_res18,local_res10);
LAB_140001bfd:
    pvVar8 = local_res20;
    if (sVar23 <= uVar21) goto LAB_140001c51;
    goto LAB_140001622;
  }
LAB_140001c32:
  pcVar19 = "ERR cmd";
LAB_140001c39:
  puts(pcVar19);
  sVar22 = 2;
  pvVar8 = local_res20;
  goto LAB_140001c51;
}

// ---- 0x140001C80 FUN_140001c80 (size=99) ----

undefined8 FUN_140001c80(char *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  char *local_res8;
  
  local_res8 = (char *)0x0;
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    uVar1 = strtoll(param_1,&local_res8,10);
    if ((local_res8 != param_1) && (*local_res8 == '\0')) {
      *param_2 = uVar1;
      return 1;
    }
  }
  return 0;
}

// ---- 0x140001D50 FUN_140001d50 (size=173) ----

void * FUN_140001d50(size_t *param_1)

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

