// ---- 0x140001070 FUN_140001070 (size=130) ----

void FUN_140001070(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_140004134 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001010("run %s %d\n",&DAT_140004120 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_140004140 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_140004138 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_140004138 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_140004144 + lVar1) = 1;
      }
      SwitchToFiber((LPVOID)*DAT_1400067a0);
      uVar2 = *(uint *)(&DAT_140004134 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001100 FUN_140001100 (size=3055) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001100(void)

{
  int *piVar1;
  undefined8 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  char *pcVar9;
  FILE *pFVar10;
  char cVar11;
  uint uVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  uint uVar17;
  void *_Memory;
  FILE *_File;
  size_t sVar18;
  longlong lVar19;
  size_t sVar20;
  undefined8 *puVar21;
  LPVOID pvVar22;
  char *pcVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  longlong lVar26;
  byte bVar27;
  size_t sVar28;
  char *pcVar29;
  longlong lVar30;
  void *pvVar31;
  int iVar32;
  ulonglong uVar33;
  FILE *pFVar34;
  undefined8 uVar35;
  size_t sVar36;
  bool bVar37;
  void *local_res18;
  char *local_res20;
  undefined4 local_94;
  longlong local_88;
  char *local_80;
  char *local_78;
  char *local_70;
  char *local_68;
  char *local_60;
  
  sVar28 = 0x1000;
  local_res18 = malloc(0x1000);
  if (local_res18 == (void *)0x0) {
LAB_1400011fe:
    puts("ERR mem");
    return 3;
  }
  sVar20 = 0;
  pvVar31 = local_res18;
  sVar36 = sVar20;
  do {
    _Memory = pvVar31;
    if (sVar36 == sVar28) {
      sVar28 = sVar28 * 2;
      _Memory = realloc(pvVar31,sVar28);
      local_res18 = _Memory;
      if (_Memory == (void *)0x0) {
        free(pvVar31);
        goto LAB_1400011fe;
      }
    }
    _File = (FILE *)__acrt_iob_func(0);
    pFVar34 = (FILE *)(sVar28 - sVar36);
    sVar18 = fread((void *)((longlong)_Memory + sVar36),1,(size_t)pFVar34,_File);
    sVar36 = sVar36 + sVar18;
    pvVar31 = _Memory;
  } while (sVar18 != 0);
  if (_Memory == (void *)0x0) goto LAB_1400011fe;
  uVar33 = sVar20;
  if (sVar36 != 0) {
    do {
      uVar25 = 0;
      uVar12 = (int)sVar20 + 1;
      pcVar29 = (char *)(uVar33 + (longlong)_Memory);
      do {
        if (sVar36 <= uVar33) goto LAB_140001231;
        pcVar23 = (char *)((longlong)pvVar31 + uVar33);
        uVar33 = uVar33 + 1;
      } while (*pcVar23 != '\n');
      *pcVar23 = '\0';
      local_res18 = pvVar31;
LAB_140001231:
      sVar28 = strlen(pcVar29);
      pcVar23 = pcVar29;
      if ((sVar28 != 0) && (pcVar29[sVar28 - 1] == '\r')) {
        pcVar29[sVar28 - 1] = '\0';
      }
      for (; (cVar11 = *pcVar23, cVar11 == ' ' || (cVar11 == '\t')); pcVar23 = pcVar23 + 1) {
      }
      if ((cVar11 != '\0') && (cVar11 != '#')) {
        uVar24 = uVar25;
        if (*pcVar29 != '\0') {
          do {
            if (7 < uVar24) break;
            for (; (cVar11 = *pcVar29, cVar11 == ' ' || (cVar11 == '\t')); pcVar29 = pcVar29 + 1) {
            }
            if (cVar11 == '\0') break;
            (&local_88)[uVar24] = (longlong)pcVar29;
            uVar24 = uVar24 + 1;
            do {
              if ((cVar11 == ' ') || (cVar11 == '\t')) break;
              cVar11 = pcVar29[1];
              pcVar29 = pcVar29 + 1;
            } while (cVar11 != '\0');
            if (*pcVar29 == '\0') break;
            *pcVar29 = '\0';
            pcVar29 = pcVar29 + 1;
          } while (*pcVar29 != '\0');
          pcVar29 = local_78;
          if (uVar24 == 6) {
            do {
              uVar24 = uVar25 + 1;
              if (*(char *)(local_88 + uVar25) != (&DAT_140003298)[uVar25]) goto LAB_1400015a5;
              uVar25 = uVar24;
            } while (uVar24 != 5);
            local_res20 = (char *)0x0;
            if ((local_78 != (char *)0x0) && (*local_78 != '\0')) {
              pFVar34 = (FILE *)0xa;
              lVar13 = strtol(local_78,&local_res20,10);
              pcVar23 = local_70;
              if ((local_res20 != pcVar29) &&
                 ((((*local_res20 == '\0' && (-0x80000000 < lVar13)) &&
                   (local_res20 = (char *)0x0, local_70 != (char *)0x0)) && (*local_70 != '\0')))) {
                pFVar34 = (FILE *)0xa;
                lVar14 = strtol(local_70,&local_res20,10);
                pcVar29 = local_68;
                if ((((local_res20 != pcVar23) && (*local_res20 == '\0')) && (-0x80000000 < lVar14))
                   && ((local_res20 = (char *)0x0, local_68 != (char *)0x0 && (*local_68 != '\0'))))
                {
                  pFVar34 = (FILE *)0xa;
                  lVar15 = strtol(local_68,&local_res20,10);
                  pcVar23 = local_60;
                  if (((local_res20 != pcVar29) &&
                      (((*local_res20 == '\0' && (-0x80000000 < lVar15)) &&
                       (local_res20 = (char *)0x0, local_60 != (char *)0x0)))) &&
                     (*local_60 != '\0')) {
                    pFVar34 = (FILE *)0xa;
                    lVar16 = strtol(local_60,&local_res20,10);
                    pcVar29 = local_80;
                    if (((local_res20 != pcVar23) && (*local_res20 == '\0')) &&
                       ((-0x80000000 < lVar16 &&
                        (_File = (FILE *)strlen(local_80),
                        (undefined1 *)((longlong)&_File[-1]._tmpfname + 7U) < (undefined1 *)0xf))))
                    {
                      pFVar34 = (FILE *)0x0;
                      if (_File != (FILE *)0x0) {
                        do {
                          cVar11 = pcVar29[(longlong)pFVar34];
                          if ((0x19 < (byte)(cVar11 + 0x9fU)) &&
                             ((bVar27 = cVar11 - 0x30, 0x2f < bVar27 ||
                              ((0x87fffffe03ffU >> ((ulonglong)bVar27 & 0x3f) & 1) == 0))))
                          goto LAB_1400015a5;
                          pFVar34 = (FILE *)((longlong)&pFVar34->_ptr + 1);
                        } while (pFVar34 < _File);
                      }
                      if (((((-1 < lVar13) && (lVar13 < 8)) && (0 < lVar14)) &&
                          (((lVar14 < 0x3e9 && (-1 < lVar15)) &&
                           ((lVar15 < 0x3e9 && ((0 < lVar16 && (lVar16 < 0x3e9)))))))) &&
                         (lVar19 = (longlong)DAT_140004720, DAT_140004720 < 0x20)) {
                        lVar30 = lVar19 * 0x30;
                        pFVar34 = (FILE *)((longlong)&_File->_ptr + 1);
                        *(undefined8 *)(&DAT_140004120 + lVar30) = 0;
                        *(undefined8 *)(lVar30 + 0x140004128) = 0;
                        *(undefined8 *)(&DAT_140004130 + lVar19 * 0xc) = 0;
                        *(undefined8 *)(&DAT_140004138 + lVar30) = 0;
                        *(undefined8 *)(&DAT_140004140 + lVar30) = 0;
                        (&DAT_140004148)[lVar19 * 6] = 0;
                        memcpy(&DAT_140004120 + lVar30,pcVar29,(size_t)pFVar34);
                        *(long *)(&DAT_140004138 + lVar30) = lVar15;
                        *(long *)(&DAT_140004134 + lVar30) = lVar14;
                        *(long *)(&DAT_14000413c + lVar30) = lVar16;
                        (&DAT_140004148)[lVar19 * 6] = 0;
                        (&DAT_140004130)[lVar19 * 0xc] = lVar13;
                        DAT_140004720 = DAT_140004720 + 1;
                        pvVar31 = local_res18;
                        goto LAB_140001594;
                      }
                    }
                  }
                }
              }
            }
          }
        }
LAB_1400015a5:
        FUN_140001010("ERR task %d\n",(ulonglong)uVar12,pFVar34,_File);
        uVar35 = 2;
        goto LAB_140001cb0;
      }
LAB_140001594:
      if (sVar36 <= uVar33) break;
      sVar20 = (size_t)uVar12;
    } while( true );
  }
  if (DAT_1400067a8 == (LPVOID)0x0) {
    DAT_1400067a8 = ConvertThreadToFiber((LPVOID)0x0);
    if (DAT_1400067a8 == (LPVOID)0x0) {
      DAT_1400067a0 = (undefined8 *)0x0;
LAB_140001934:
      puts("ERR mem");
      uVar35 = 3;
      goto LAB_140001cb0;
    }
    _DAT_1400067c0 = 1;
  }
  _DAT_140004f24 = 0;
  iVar32 = 0;
  _DAT_140004f44 = 0;
  DAT_1400067a0 = &DAT_1400067a8;
  _DAT_140004f64 = 0;
  _DAT_140004f2c = 0;
  _DAT_140004f4c = 0;
  _DAT_140004f6c = 0;
  _DAT_140004f34 = 0;
  _DAT_140004f54 = 0;
  _DAT_140004f74 = 0;
  _DAT_140004f3c = 0;
  _DAT_140004f5c = 0;
  _DAT_140004f7c = 0;
  DAT_140006788 = 0;
  DAT_140006790 = (FILE *)0x0;
  DAT_140006798 = (FILE *)0x0;
  if (0 < DAT_140004720) {
    do {
      puVar21 = (undefined8 *)malloc(0x20);
      lVar19 = (longlong)iVar32;
      if (puVar21 == (undefined8 *)0x0) {
LAB_14000192f:
        (&DAT_140004148)[lVar19 * 6] = 0;
        goto LAB_140001934;
      }
      puVar21[1] = FUN_140001070;
      puVar21[2] = lVar19;
      *(undefined4 *)(puVar21 + 3) = 0;
      pvVar22 = CreateFiber(0x10000,FUN_140001cf0,puVar21);
      *puVar21 = pvVar22;
      if (pvVar22 == (LPVOID)0x0) {
        free(puVar21);
        goto LAB_14000192f;
      }
      iVar3 = (&DAT_140004130)[lVar19 * 0xc];
      (&DAT_140004148)[lVar19 * 6] = puVar21;
      pFVar34 = (FILE *)((longlong)iVar3 * 4);
      iVar4 = *(int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
      (&DAT_140004724)[(longlong)iVar3 * 0x40 + (longlong)iVar4] = iVar32;
      uVar12 = iVar4 + 1U & 0x8000003f;
      if ((int)uVar12 < 0) {
        uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
      }
      *(uint *)((longlong)&pFVar34[0x6aaac51]._base + 4) = uVar12;
      iVar32 = iVar32 + 1;
      piVar1 = (int *)((longlong)&pFVar34[0x6aaac52]._ptr + 4);
      *piVar1 = *piVar1 + 1;
    } while (iVar32 < DAT_140004720);
  }
  uVar35 = 0;
  iVar32 = DAT_140004720;
  uVar2 = _DAT_140004f64;
  uVar6 = _DAT_140004f6c;
  uVar7 = _DAT_140004f74;
  uVar8 = _DAT_140004f7c;
  uVar12 = DAT_140006788;
  pFVar10 = DAT_140006790;
  do {
    while( true ) {
      DAT_140006790 = pFVar10;
      _DAT_140004f64 = uVar2;
      _DAT_140004f6c = uVar6;
      _DAT_140004f74 = uVar7;
      _DAT_140004f7c = uVar8;
      if (iVar32 < 1) goto LAB_140001c4e;
      while ((_DAT_140004f64 = uVar2, _DAT_140004f6c = uVar6, _DAT_140004f74 = uVar7,
             _DAT_140004f7c = uVar8, 0 < (int)uVar12 && (DAT_140004f88 <= DAT_140006790))) {
        iVar3 = DAT_140004f98;
        lVar30 = (longlong)DAT_140004f98;
        uVar12 = uVar12 - 1;
        lVar19 = (longlong)(int)uVar12;
        _File = (FILE *)0x0;
        DAT_140004f88 = (&DAT_140004f88)[lVar19 * 3];
        DAT_140004f90 = (&DAT_140004f90)[lVar19 * 3];
        _DAT_140004f98 = *(undefined8 *)(&DAT_140004f98 + lVar19 * 6);
        DAT_140006788 = uVar12;
        while( true ) {
          uVar5 = (uint)_File;
          iVar4 = uVar5 * 2;
          pFVar34 = _File;
          if ((int)(iVar4 + 1U) < (int)uVar12) {
            bVar37 = (ulonglong)(&DAT_140004fa0)[(longlong)iVar4 * 3] <
                     (&DAT_140004f88)[(longlong)(int)uVar5 * 3];
            if ((FILE *)(&DAT_140004fa0)[(longlong)iVar4 * 3] ==
                (&DAT_140004f88)[(longlong)(int)uVar5 * 3]) {
              bVar37 = (ulonglong)(&DAT_140004fa8)[(longlong)iVar4 * 3] <
                       (ulonglong)(&DAT_140004f90)[(longlong)(int)uVar5 * 3];
            }
            if (bVar37) {
              pFVar34 = (FILE *)(ulonglong)(iVar4 + 1U);
            }
          }
          uVar17 = (uint)pFVar34;
          if ((int)(iVar4 + 2U) < (int)uVar12) {
            bVar37 = (ulonglong)(&DAT_140004fb8)[(longlong)iVar4 * 3] <
                     (&DAT_140004f88)[(longlong)(int)uVar17 * 3];
            if ((FILE *)(&DAT_140004fb8)[(longlong)iVar4 * 3] ==
                (&DAT_140004f88)[(longlong)(int)uVar17 * 3]) {
              bVar37 = (ulonglong)(&DAT_140004fc0)[(longlong)iVar4 * 3] <
                       (ulonglong)(&DAT_140004f90)[(longlong)(int)uVar17 * 3];
            }
            if (bVar37) {
              uVar17 = iVar4 + 2U;
            }
          }
          if (uVar17 == uVar5) break;
          lVar19 = (longlong)(int)uVar5;
          _File = (FILE *)(ulonglong)uVar17;
          lVar26 = (longlong)(int)uVar17;
          uVar6 = (&DAT_140004f90)[lVar26 * 3];
          uVar7 = (&DAT_140004f88)[lVar19 * 3];
          uVar8 = (&DAT_140004f90)[lVar19 * 3];
          uVar2 = *(undefined8 *)(&DAT_140004f98 + lVar19 * 6);
          (&DAT_140004f88)[lVar19 * 3] = (&DAT_140004f88)[lVar26 * 3];
          (&DAT_140004f90)[lVar19 * 3] = uVar6;
          *(undefined8 *)(&DAT_140004f98 + lVar19 * 6) =
               *(undefined8 *)(&DAT_140004f98 + lVar26 * 6);
          (&DAT_140004f88)[lVar26 * 3] = (FILE *)uVar7;
          (&DAT_140004f90)[lVar26 * 3] = uVar8;
          *(undefined8 *)(&DAT_140004f98 + lVar26 * 6) = uVar2;
        }
        pFVar34 = (FILE *)((longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 4);
        iVar4 = *(int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
        (&DAT_140004724)[(longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] =
             iVar3;
        uVar12 = iVar4 + 1U & 0x8000003f;
        if ((int)uVar12 < 0) {
          uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
        }
        *(uint *)((longlong)&pFVar34[0x6aaac51]._base + 4) = uVar12;
        piVar1 = (int *)((longlong)&pFVar34[0x6aaac52]._ptr + 4);
        *piVar1 = *piVar1 + 1;
        uVar2 = _DAT_140004f64;
        uVar6 = _DAT_140004f6c;
        uVar7 = _DAT_140004f74;
        uVar8 = _DAT_140004f7c;
        uVar12 = DAT_140006788;
      }
      DAT_140004f80 = (int)((ulonglong)uVar8 >> 0x20);
      lVar19 = 7;
      if (DAT_140004f80 < 1) break;
LAB_140001a21:
      iVar3 = (&DAT_140004724)[lVar19 * 0x40 + (longlong)(int)(&DAT_140004f24)[lVar19]];
      lVar30 = (longlong)iVar3;
      uVar12 = (&DAT_140004f24)[lVar19] + 1 & 0x8000003f;
      if ((int)uVar12 < 0) {
        uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
      }
      (&DAT_140004f24)[lVar19] = uVar12;
      (&DAT_140004f64)[lVar19] = (&DAT_140004f64)[lVar19] + -1;
      lVar19 = lVar30 * 0x30;
      puVar21 = (undefined8 *)(&DAT_140004148)[lVar30 * 6];
      *(undefined4 *)(&DAT_140004144 + lVar19) = 0;
      SwitchToFiber((LPVOID)*puVar21);
      pFVar34 = DAT_140006798;
      uVar12 = DAT_140006788;
      if (*(int *)(&DAT_140004140 + lVar19) == 0) {
        if (*(int *)(&DAT_140004144 + lVar19) == 0) {
          pFVar34 = (FILE *)((longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 4);
          iVar4 = *(int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
          (&DAT_140004724)[(longlong)(int)(&DAT_140004130)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] =
               iVar3;
          uVar12 = iVar4 + 1U & 0x8000003f;
          if ((int)uVar12 < 0) {
            uVar12 = (uVar12 - 1 | 0xffffffc0) + 1;
          }
          *(uint *)((longlong)&pFVar34[0x6aaac51]._base + 4) = uVar12;
          piVar1 = (int *)((longlong)&pFVar34[0x6aaac52]._ptr + 4);
          *piVar1 = *piVar1 + 1;
        }
        else {
          _File = (FILE *)(longlong)(int)DAT_140006788;
          DAT_140006798 = (FILE *)((longlong)&DAT_140006798->_ptr + 1);
          DAT_140006788 = DAT_140006788 + 1;
          (&DAT_140004f88)[(longlong)_File * 3] =
               (FILE *)((longlong)&DAT_140006790->_ptr + (longlong)*(int *)(&DAT_14000413c + lVar19)
                       );
          (&DAT_140004f90)[(longlong)_File * 3] = pFVar34;
          (&DAT_140004f98)[(longlong)_File * 6] = iVar3;
          *(undefined4 *)(&DAT_140004f9c + (longlong)_File * 0x18) = local_94;
          while (0 < (int)uVar12) {
            uVar12 = ((int)_File + -1) / 2;
            lVar19 = (longlong)(int)uVar12;
            pFVar34 = (&DAT_140004f88)[lVar19 * 3];
            _File = (FILE *)(((ulonglong)_File & 0xffffffff) * 0x18);
            bVar37 = (FILE *)_File[0x6aaac52]._tmpfname < pFVar34;
            if ((FILE *)_File[0x6aaac52]._tmpfname == pFVar34) {
              bVar37 = _File[0x6aaac53]._ptr < (char *)(&DAT_140004f90)[lVar19 * 3];
            }
            if (!bVar37) break;
            uVar2 = *(undefined8 *)&_File[0x6aaac53]._cnt;
            pcVar29 = _File[0x6aaac52]._tmpfname;
            pcVar23 = _File[0x6aaac53]._ptr;
            pcVar9 = (char *)(&DAT_140004f90)[lVar19 * 3];
            _File[0x6aaac52]._tmpfname = (char *)(&DAT_140004f88)[lVar19 * 3];
            _File[0x6aaac53]._ptr = pcVar9;
            *(undefined8 *)&_File[0x6aaac53]._cnt = *(undefined8 *)(&DAT_140004f98 + lVar19 * 6);
            _File = (FILE *)(ulonglong)uVar12;
            (&DAT_140004f88)[lVar19 * 3] = (FILE *)pcVar29;
            (&DAT_140004f90)[lVar19 * 3] = pcVar23;
            *(undefined8 *)(&DAT_140004f98 + lVar19 * 6) = uVar2;
          }
        }
      }
      else {
        pFVar34 = DAT_140006790;
        FUN_140001010("done %s %llu\n",&DAT_140004120 + lVar19,DAT_140006790,_File);
        iVar32 = iVar32 + -1;
      }
      DAT_140006790 = (FILE *)((longlong)&DAT_140006790->_ptr + 1);
      uVar2 = _DAT_140004f64;
      uVar6 = _DAT_140004f6c;
      uVar7 = _DAT_140004f74;
      uVar8 = _DAT_140004f7c;
      uVar12 = DAT_140006788;
      pFVar10 = DAT_140006790;
    }
    DAT_140004f7c = (int)uVar8;
    lVar19 = 6;
    if (0 < DAT_140004f7c) goto LAB_140001a21;
    DAT_140004f78 = (int)((ulonglong)uVar7 >> 0x20);
    lVar19 = 5;
    if (0 < DAT_140004f78) goto LAB_140001a21;
    DAT_140004f74 = (int)uVar7;
    lVar19 = 4;
    if (0 < DAT_140004f74) goto LAB_140001a21;
    DAT_140004f70 = (int)((ulonglong)uVar6 >> 0x20);
    lVar19 = 3;
    if (0 < DAT_140004f70) goto LAB_140001a21;
    DAT_140004f6c = (int)uVar6;
    lVar19 = 2;
    if (0 < DAT_140004f6c) goto LAB_140001a21;
    DAT_140004f68 = (int)((ulonglong)uVar2 >> 0x20);
    lVar19 = 1;
    if (0 < DAT_140004f68) goto LAB_140001a21;
    DAT_140004f64 = (int)uVar2;
    if (0 < DAT_140004f64) {
      lVar19 = 0;
      goto LAB_140001a21;
    }
    pFVar10 = DAT_140004f88;
  } while (uVar12 != 0);
LAB_140001c4e:
  FUN_140001010("ticks %llu\n",DAT_140006790,pFVar34,_File);
  iVar32 = 0;
  if (0 < DAT_140004720) {
    do {
      lVar19 = (longlong)iVar32;
      puVar21 = (undefined8 *)(&DAT_140004148)[lVar19 * 6];
      if ((puVar21 != (undefined8 *)0x0) && (*(int *)(puVar21 + 3) == 0)) {
        if ((LPVOID)*puVar21 != (LPVOID)0x0) {
          DeleteFiber((LPVOID)*puVar21);
        }
        free(puVar21);
      }
      iVar32 = iVar32 + 1;
      (&DAT_140004148)[lVar19 * 6] = 0;
    } while (iVar32 < DAT_140004720);
  }
LAB_140001cb0:
  free(_Memory);
  return uVar35;
}

// ---- 0x140001CF0 FUN_140001cf0 (size=31) ----

void FUN_140001cf0(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_1400067a8);
  } while( true );
}

