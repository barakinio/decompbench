// ---- 0x140001070 FUN_140001070 (size=130) ----

void FUN_140001070(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  
  lVar1 = (longlong)param_1 * 0x30;
  uVar2 = *(uint *)(&DAT_140004114 + lVar1);
  if (0 < (int)uVar2) {
    uVar3 = 0;
    do {
      FUN_140001010("run %s %d\n",&DAT_140004100 + lVar1,(ulonglong)uVar3,param_4);
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar2) {
        *(undefined4 *)(&DAT_140004120 + lVar1) = 1;
      }
      else if ((0 < *(int *)(&DAT_140004118 + lVar1)) &&
              ((int)uVar3 % *(int *)(&DAT_140004118 + lVar1) == 0)) {
        *(undefined4 *)(&DAT_140004124 + lVar1) = 1;
      }
      SwitchToFiber((LPVOID)*DAT_140006780);
      uVar2 = *(uint *)(&DAT_140004114 + lVar1);
    } while ((int)uVar3 < (int)uVar2);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

// ---- 0x140001100 FUN_140001100 (size=3011) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001100(void)

{
  int *piVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  void *pvVar8;
  FILE *pFVar9;
  char cVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  uint uVar15;
  void *pvVar16;
  FILE *_File;
  size_t sVar17;
  longlong lVar18;
  size_t sVar19;
  undefined8 *puVar20;
  LPVOID pvVar21;
  uint uVar22;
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
  size_t sVar35;
  int iVar36;
  bool bVar37;
  undefined1 auStack_d8 [32];
  uint local_b8;
  void *local_b0;
  void *local_a8;
  longlong local_98;
  char *local_90;
  char *local_88;
  char *local_80;
  char *local_78;
  char *local_70;
  undefined4 local_44;
  char *local_40;
  ulonglong local_38;
  
  local_38 = DAT_140004000 ^ (ulonglong)auStack_d8;
  sVar28 = 0x1000;
  local_a8 = malloc(0x1000);
  if (local_a8 != (void *)0x0) {
    sVar19 = 0;
    pvVar31 = local_a8;
    sVar35 = sVar19;
    do {
      pvVar16 = pvVar31;
      pvVar8 = local_a8;
      if (sVar35 == sVar28) {
        sVar28 = sVar28 * 2;
        pvVar16 = realloc(pvVar31,sVar28);
        pvVar8 = pvVar16;
        if (pvVar16 == (void *)0x0) {
          free(pvVar31);
          goto LAB_14000120c;
        }
      }
      local_a8 = pvVar8;
      _File = (FILE *)__acrt_iob_func(0);
      pFVar34 = (FILE *)(sVar28 - sVar35);
      sVar17 = fread((void *)((longlong)pvVar16 + sVar35),1,(size_t)pFVar34,_File);
      sVar35 = sVar35 + sVar17;
      pvVar31 = pvVar16;
    } while (sVar17 != 0);
    if (pvVar16 != (void *)0x0) {
      uVar33 = sVar19;
      local_b0 = pvVar16;
      if (sVar35 != 0) {
        do {
          uVar25 = 0;
          local_b8 = (int)sVar19 + 1;
          pcVar29 = (char *)(uVar33 + (longlong)pvVar16);
          do {
            if (sVar35 <= uVar33) goto LAB_140001249;
            pcVar23 = (char *)((longlong)pvVar31 + uVar33);
            uVar33 = uVar33 + 1;
          } while (*pcVar23 != '\n');
          *pcVar23 = '\0';
          local_b0 = pvVar16;
          local_a8 = pvVar31;
LAB_140001249:
          sVar28 = strlen(pcVar29);
          pcVar23 = pcVar29;
          if ((sVar28 != 0) && (pcVar29[sVar28 - 1] == '\r')) {
            pcVar29[sVar28 - 1] = '\0';
          }
          for (; (cVar10 = *pcVar23, cVar10 == ' ' || (cVar10 == '\t')); pcVar23 = pcVar23 + 1) {
          }
          if ((cVar10 != '\0') && (cVar10 != '#')) {
            uVar24 = uVar25;
            if (*pcVar29 != '\0') {
              do {
                if (7 < uVar24) break;
                for (; (cVar10 = *pcVar29, cVar10 == ' ' || (cVar10 == '\t')); pcVar29 = pcVar29 + 1
                    ) {
                }
                if (cVar10 == '\0') break;
                (&local_98)[uVar24] = (longlong)pcVar29;
                uVar24 = uVar24 + 1;
                do {
                  if ((cVar10 == ' ') || (cVar10 == '\t')) break;
                  cVar10 = pcVar29[1];
                  pcVar29 = pcVar29 + 1;
                } while (cVar10 != '\0');
                if (*pcVar29 == '\0') break;
                *pcVar29 = '\0';
                pcVar29 = pcVar29 + 1;
              } while (*pcVar29 != '\0');
              pcVar29 = local_88;
              if (uVar24 == 6) {
                do {
                  uVar24 = uVar25 + 1;
                  if (*(char *)(local_98 + uVar25) != (&DAT_1400032c8)[uVar25]) goto LAB_1400015a8;
                  uVar25 = uVar24;
                } while (uVar24 != 5);
                local_40 = (char *)0x0;
                if ((local_88 != (char *)0x0) && (*local_88 != '\0')) {
                  pFVar34 = (FILE *)0xa;
                  lVar11 = strtol(local_88,&local_40,10);
                  pcVar23 = local_80;
                  if ((local_40 != pcVar29) &&
                     ((((*local_40 == '\0' && (-0x80000000 < lVar11)) &&
                       (local_40 = (char *)0x0, local_80 != (char *)0x0)) && (*local_80 != '\0'))))
                  {
                    pFVar34 = (FILE *)0xa;
                    lVar12 = strtol(local_80,&local_40,10);
                    pcVar29 = local_78;
                    if ((((local_40 != pcVar23) && (*local_40 == '\0')) && (-0x80000000 < lVar12))
                       && ((local_40 = (char *)0x0, local_78 != (char *)0x0 && (*local_78 != '\0')))
                       ) {
                      pFVar34 = (FILE *)0xa;
                      lVar13 = strtol(local_78,&local_40,10);
                      pcVar23 = local_70;
                      if (((local_40 != pcVar29) &&
                          (((*local_40 == '\0' && (-0x80000000 < lVar13)) &&
                           (local_40 = (char *)0x0, local_70 != (char *)0x0)))) &&
                         (*local_70 != '\0')) {
                        pFVar34 = (FILE *)0xa;
                        lVar14 = strtol(local_70,&local_40,10);
                        pcVar29 = local_90;
                        if (((local_40 != pcVar23) && (*local_40 == '\0')) &&
                           ((-0x80000000 < lVar14 &&
                            (_File = (FILE *)strlen(local_90),
                            (undefined1 *)((longlong)&_File[-1]._tmpfname + 7U) < (undefined1 *)0xf)
                            ))) {
                          pFVar34 = (FILE *)0x0;
                          if (_File != (FILE *)0x0) {
                            do {
                              cVar10 = pcVar29[(longlong)pFVar34];
                              if ((0x19 < (byte)(cVar10 + 0x9fU)) &&
                                 ((bVar27 = cVar10 - 0x30, 0x2f < bVar27 ||
                                  ((0x87fffffe03ffU >> ((ulonglong)bVar27 & 0x3f) & 1) == 0))))
                              goto LAB_1400015a8;
                              pFVar34 = (FILE *)((longlong)&pFVar34->_ptr + 1);
                            } while (pFVar34 < _File);
                          }
                          if (((((-1 < lVar11) && (lVar11 < 8)) && (0 < lVar12)) &&
                              (((lVar12 < 0x3e9 && (-1 < lVar13)) &&
                               ((lVar13 < 0x3e9 && ((0 < lVar14 && (lVar14 < 0x3e9)))))))) &&
                             (lVar18 = (longlong)DAT_140004700, DAT_140004700 < 0x20)) {
                            lVar30 = lVar18 * 0x30;
                            pFVar34 = (FILE *)((longlong)&_File->_ptr + 1);
                            *(undefined8 *)(&DAT_140004100 + lVar30) = 0;
                            *(undefined8 *)(lVar30 + 0x140004108) = 0;
                            *(undefined8 *)(&DAT_140004110 + lVar18 * 0xc) = 0;
                            *(undefined8 *)(&DAT_140004118 + lVar30) = 0;
                            *(undefined8 *)(&DAT_140004120 + lVar30) = 0;
                            (&DAT_140004128)[lVar18 * 6] = 0;
                            memcpy(&DAT_140004100 + lVar30,pcVar29,(size_t)pFVar34);
                            *(long *)(&DAT_140004118 + lVar30) = lVar13;
                            *(long *)(&DAT_140004114 + lVar30) = lVar12;
                            *(long *)(&DAT_14000411c + lVar30) = lVar14;
                            (&DAT_140004128)[lVar18 * 6] = 0;
                            (&DAT_140004110)[lVar18 * 0xc] = lVar11;
                            DAT_140004700 = DAT_140004700 + 1;
                            pvVar16 = local_b0;
                            pvVar31 = local_a8;
                            goto LAB_14000159a;
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
LAB_1400015a8:
            FUN_140001010("ERR task %d\n",(ulonglong)local_b8,pFVar34,_File);
            goto LAB_140001c90;
          }
LAB_14000159a:
          if (sVar35 <= uVar33) break;
          sVar19 = (size_t)local_b8;
        } while( true );
      }
      if (DAT_140006788 == (LPVOID)0x0) {
        DAT_140006788 = ConvertThreadToFiber((LPVOID)0x0);
        if (DAT_140006788 != (LPVOID)0x0) {
          _DAT_1400067a0 = 1;
          goto LAB_1400015f7;
        }
        DAT_140006780 = (undefined8 *)0x0;
LAB_140001924:
        puts("ERR mem");
      }
      else {
LAB_1400015f7:
        _DAT_140004f04 = 0;
        iVar32 = 0;
        _DAT_140004f24 = 0;
        DAT_140006780 = &DAT_140006788;
        _DAT_140004f44 = 0;
        _DAT_140004f0c = 0;
        _DAT_140004f2c = 0;
        _DAT_140004f4c = 0;
        _DAT_140004f14 = 0;
        _DAT_140004f34 = 0;
        _DAT_140004f54 = 0;
        _DAT_140004f1c = 0;
        _DAT_140004f3c = 0;
        _DAT_140004f5c = 0;
        DAT_140006768 = 0;
        DAT_140006770 = (FILE *)0x0;
        DAT_140006778 = (FILE *)0x0;
        iVar36 = DAT_140004700;
        uVar2 = _DAT_140004f44;
        uVar3 = _DAT_140004f4c;
        uVar6 = _DAT_140004f54;
        uVar7 = _DAT_140004f5c;
        uVar22 = DAT_140006768;
        pFVar9 = DAT_140006770;
        if (0 < DAT_140004700) {
          do {
            puVar20 = (undefined8 *)malloc(0x20);
            lVar18 = (longlong)iVar32;
            if (puVar20 == (undefined8 *)0x0) {
LAB_14000191f:
              (&DAT_140004128)[lVar18 * 6] = 0;
              goto LAB_140001924;
            }
            puVar20[1] = FUN_140001070;
            puVar20[2] = lVar18;
            *(undefined4 *)(puVar20 + 3) = 0;
            pvVar21 = CreateFiber(0x10000,FUN_140001cd0,puVar20);
            *puVar20 = pvVar21;
            if (pvVar21 == (LPVOID)0x0) {
              free(puVar20);
              goto LAB_14000191f;
            }
            iVar36 = (&DAT_140004110)[lVar18 * 0xc];
            (&DAT_140004128)[lVar18 * 6] = puVar20;
            pFVar34 = (FILE *)((longlong)iVar36 * 4);
            iVar4 = pFVar34[0x6aaac50]._bufsiz;
            (&DAT_140004704)[(longlong)iVar36 * 0x40 + (longlong)iVar4] = iVar32;
            uVar22 = iVar4 + 1U & 0x8000003f;
            if ((int)uVar22 < 0) {
              uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
            }
            pFVar34[0x6aaac50]._bufsiz = uVar22;
            iVar32 = iVar32 + 1;
            piVar1 = (int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
            *piVar1 = *piVar1 + 1;
            local_b0 = pvVar16;
            iVar36 = DAT_140004700;
            uVar2 = _DAT_140004f44;
            uVar3 = _DAT_140004f4c;
            uVar6 = _DAT_140004f54;
            uVar7 = _DAT_140004f5c;
            uVar22 = DAT_140006768;
            pFVar9 = DAT_140006770;
          } while (iVar32 < DAT_140004700);
        }
        do {
          while( true ) {
            DAT_140006770 = pFVar9;
            _DAT_140004f44 = uVar2;
            _DAT_140004f4c = uVar3;
            _DAT_140004f54 = uVar6;
            _DAT_140004f5c = uVar7;
            if (iVar36 < 1) goto LAB_140001c2e;
            while ((_DAT_140004f44 = uVar2, _DAT_140004f4c = uVar3, _DAT_140004f54 = uVar6,
                   _DAT_140004f5c = uVar7, 0 < (int)uVar22 &&
                   (pvVar16 = local_b0, DAT_140004f68 <= DAT_140006770))) {
              iVar32 = DAT_140004f78;
              lVar30 = (longlong)DAT_140004f78;
              uVar22 = uVar22 - 1;
              lVar18 = (longlong)(int)uVar22;
              _File = (FILE *)0x0;
              DAT_140004f68 = (&DAT_140004f68)[lVar18 * 3];
              DAT_140004f70 = (&DAT_140004f70)[lVar18 * 3];
              _DAT_140004f78 = *(undefined8 *)(&DAT_140004f78 + lVar18 * 6);
              DAT_140006768 = uVar22;
              while( true ) {
                uVar5 = (uint)_File;
                iVar4 = uVar5 * 2;
                pFVar34 = _File;
                if ((int)(iVar4 + 1U) < (int)uVar22) {
                  bVar37 = (ulonglong)(&DAT_140004f80)[(longlong)iVar4 * 3] <
                           (&DAT_140004f68)[(longlong)(int)uVar5 * 3];
                  if ((FILE *)(&DAT_140004f80)[(longlong)iVar4 * 3] ==
                      (&DAT_140004f68)[(longlong)(int)uVar5 * 3]) {
                    bVar37 = (ulonglong)(&DAT_140004f88)[(longlong)iVar4 * 3] <
                             (ulonglong)(&DAT_140004f70)[(longlong)(int)uVar5 * 3];
                  }
                  if (bVar37) {
                    pFVar34 = (FILE *)(ulonglong)(iVar4 + 1U);
                  }
                }
                uVar15 = (uint)pFVar34;
                if ((int)(iVar4 + 2U) < (int)uVar22) {
                  bVar37 = (ulonglong)(&DAT_140004f98)[(longlong)iVar4 * 3] <
                           (&DAT_140004f68)[(longlong)(int)uVar15 * 3];
                  if ((FILE *)(&DAT_140004f98)[(longlong)iVar4 * 3] ==
                      (&DAT_140004f68)[(longlong)(int)uVar15 * 3]) {
                    bVar37 = (ulonglong)(&DAT_140004fa0)[(longlong)iVar4 * 3] <
                             (ulonglong)(&DAT_140004f70)[(longlong)(int)uVar15 * 3];
                  }
                  if (bVar37) {
                    uVar15 = iVar4 + 2U;
                  }
                }
                if (uVar15 == uVar5) break;
                lVar18 = (longlong)(int)uVar5;
                _File = (FILE *)(ulonglong)uVar15;
                lVar26 = (longlong)(int)uVar15;
                uVar3 = (&DAT_140004f70)[lVar26 * 3];
                uVar6 = (&DAT_140004f68)[lVar18 * 3];
                uVar7 = (&DAT_140004f70)[lVar18 * 3];
                uVar2 = *(undefined8 *)(&DAT_140004f78 + lVar18 * 6);
                (&DAT_140004f68)[lVar18 * 3] = (&DAT_140004f68)[lVar26 * 3];
                (&DAT_140004f70)[lVar18 * 3] = uVar3;
                *(undefined8 *)(&DAT_140004f78 + lVar18 * 6) =
                     *(undefined8 *)(&DAT_140004f78 + lVar26 * 6);
                (&DAT_140004f68)[lVar26 * 3] = (FILE *)uVar6;
                (&DAT_140004f70)[lVar26 * 3] = uVar7;
                *(undefined8 *)(&DAT_140004f78 + lVar26 * 6) = uVar2;
              }
              pFVar34 = (FILE *)((longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 4);
              iVar4 = pFVar34[0x6aaac50]._bufsiz;
              (&DAT_140004704)
              [(longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] = iVar32;
              uVar22 = iVar4 + 1U & 0x8000003f;
              if ((int)uVar22 < 0) {
                uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
              }
              pFVar34[0x6aaac50]._bufsiz = uVar22;
              piVar1 = (int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
              *piVar1 = *piVar1 + 1;
              uVar2 = _DAT_140004f44;
              uVar3 = _DAT_140004f4c;
              uVar6 = _DAT_140004f54;
              uVar7 = _DAT_140004f5c;
              uVar22 = DAT_140006768;
            }
            DAT_140004f60 = (int)((ulonglong)uVar7 >> 0x20);
            lVar18 = 7;
            if (DAT_140004f60 < 1) break;
LAB_140001a0e:
            iVar32 = (&DAT_140004704)[lVar18 * 0x40 + (longlong)(int)(&DAT_140004f04)[lVar18]];
            lVar30 = (longlong)iVar32;
            uVar22 = (&DAT_140004f04)[lVar18] + 1 & 0x8000003f;
            if ((int)uVar22 < 0) {
              uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
            }
            (&DAT_140004f04)[lVar18] = uVar22;
            (&DAT_140004f44)[lVar18] = (&DAT_140004f44)[lVar18] + -1;
            lVar18 = lVar30 * 0x30;
            puVar20 = (undefined8 *)(&DAT_140004128)[lVar30 * 6];
            *(undefined4 *)(&DAT_140004124 + lVar18) = 0;
            SwitchToFiber((LPVOID)*puVar20);
            pFVar34 = DAT_140006778;
            uVar22 = DAT_140006768;
            if (*(int *)(&DAT_140004120 + lVar18) == 0) {
              if (*(int *)(&DAT_140004124 + lVar18) == 0) {
                pFVar34 = (FILE *)((longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 4);
                iVar4 = pFVar34[0x6aaac50]._bufsiz;
                (&DAT_140004704)
                [(longlong)(int)(&DAT_140004110)[lVar30 * 0xc] * 0x40 + (longlong)iVar4] = iVar32;
                uVar22 = iVar4 + 1U & 0x8000003f;
                if ((int)uVar22 < 0) {
                  uVar22 = (uVar22 - 1 | 0xffffffc0) + 1;
                }
                pFVar34[0x6aaac50]._bufsiz = uVar22;
                piVar1 = (int *)((longlong)&pFVar34[0x6aaac51]._base + 4);
                *piVar1 = *piVar1 + 1;
              }
              else {
                _File = (FILE *)(longlong)(int)DAT_140006768;
                DAT_140006778 = (FILE *)((longlong)&DAT_140006778->_ptr + 1);
                DAT_140006768 = DAT_140006768 + 1;
                (&DAT_140004f68)[(longlong)_File * 3] =
                     (FILE *)((longlong)&DAT_140006770->_ptr +
                             (longlong)*(int *)(&DAT_14000411c + lVar18));
                (&DAT_140004f70)[(longlong)_File * 3] = pFVar34;
                (&DAT_140004f78)[(longlong)_File * 6] = iVar32;
                *(undefined4 *)(&DAT_140004f7c + (longlong)_File * 0x18) = local_44;
                while (0 < (int)uVar22) {
                  uVar22 = ((int)_File + -1) / 2;
                  lVar18 = (longlong)(int)uVar22;
                  pFVar34 = (&DAT_140004f68)[lVar18 * 3];
                  _File = (FILE *)(((ulonglong)_File & 0xffffffff) * 0x18);
                  bVar37 = *(FILE **)&_File[0x6aaac52]._cnt < pFVar34;
                  if (*(FILE **)&_File[0x6aaac52]._cnt == pFVar34) {
                    bVar37 = _File[0x6aaac52]._base < (char *)(&DAT_140004f70)[lVar18 * 3];
                  }
                  if (!bVar37) break;
                  uVar2 = *(undefined8 *)&_File[0x6aaac52]._flag;
                  uVar6 = *(undefined8 *)&_File[0x6aaac52]._cnt;
                  pcVar29 = _File[0x6aaac52]._base;
                  pcVar23 = (char *)(&DAT_140004f70)[lVar18 * 3];
                  *(FILE **)&_File[0x6aaac52]._cnt = (&DAT_140004f68)[lVar18 * 3];
                  _File[0x6aaac52]._base = pcVar23;
                  uVar3 = *(undefined8 *)(&DAT_140004f78 + lVar18 * 6);
                  _File[0x15556fd]._cnt = (int)uVar3;
                  *(int *)&_File[0x15556fd].field_0xc = (int)((ulonglong)uVar3 >> 0x20);
                  _File = (FILE *)(ulonglong)uVar22;
                  (&DAT_140004f68)[lVar18 * 3] = (FILE *)uVar6;
                  (&DAT_140004f70)[lVar18 * 3] = pcVar29;
                  *(undefined8 *)(&DAT_140004f78 + lVar18 * 6) = uVar2;
                }
              }
            }
            else {
              pFVar34 = DAT_140006770;
              FUN_140001010("done %s %llu\n",&DAT_140004100 + lVar18,DAT_140006770,_File);
              iVar36 = iVar36 + -1;
            }
            DAT_140006770 = (FILE *)((longlong)&DAT_140006770->_ptr + 1);
            uVar2 = _DAT_140004f44;
            uVar3 = _DAT_140004f4c;
            uVar6 = _DAT_140004f54;
            uVar7 = _DAT_140004f5c;
            uVar22 = DAT_140006768;
            pFVar9 = DAT_140006770;
          }
          DAT_140004f5c = (int)uVar7;
          lVar18 = 6;
          if (0 < DAT_140004f5c) goto LAB_140001a0e;
          DAT_140004f58 = (int)((ulonglong)uVar6 >> 0x20);
          lVar18 = 5;
          if (0 < DAT_140004f58) goto LAB_140001a0e;
          DAT_140004f54 = (int)uVar6;
          lVar18 = 4;
          if (0 < DAT_140004f54) goto LAB_140001a0e;
          DAT_140004f50 = (int)((ulonglong)uVar3 >> 0x20);
          lVar18 = 3;
          if (0 < DAT_140004f50) goto LAB_140001a0e;
          DAT_140004f4c = (int)uVar3;
          lVar18 = 2;
          if (0 < DAT_140004f4c) goto LAB_140001a0e;
          DAT_140004f48 = (int)((ulonglong)uVar2 >> 0x20);
          lVar18 = 1;
          if (0 < DAT_140004f48) goto LAB_140001a0e;
          DAT_140004f44 = (int)uVar2;
          if (0 < DAT_140004f44) {
            lVar18 = 0;
            goto LAB_140001a0e;
          }
          local_b0 = pvVar16;
          pFVar9 = DAT_140004f68;
        } while (uVar22 != 0);
LAB_140001c2e:
        FUN_140001010("ticks %llu\n",DAT_140006770,pFVar34,_File);
        iVar36 = 0;
        if (0 < DAT_140004700) {
          do {
            lVar18 = (longlong)iVar36;
            puVar20 = (undefined8 *)(&DAT_140004128)[lVar18 * 6];
            if ((puVar20 != (undefined8 *)0x0) && (*(int *)(puVar20 + 3) == 0)) {
              if ((LPVOID)*puVar20 != (LPVOID)0x0) {
                DeleteFiber((LPVOID)*puVar20);
              }
              free(puVar20);
            }
            iVar36 = iVar36 + 1;
            (&DAT_140004128)[lVar18 * 6] = 0;
          } while (iVar36 < DAT_140004700);
        }
      }
LAB_140001c90:
      free(local_b0);
      goto LAB_14000121e;
    }
  }
LAB_14000120c:
  puts("ERR mem");
LAB_14000121e:
  FUN_140001d10(local_38 ^ (ulonglong)auStack_d8);
  return;
}

// ---- 0x140001CD0 FUN_140001cd0 (size=33) ----

/* WARNING: Function: _guard_dispatch_icall replaced with injection: guard_dispatch_icall */

void FUN_140001cd0(longlong param_1)

{
  (**(code **)(param_1 + 8))(*(undefined8 *)(param_1 + 0x10));
  do {
    SwitchToFiber(DAT_140006788);
  } while( true );
}

