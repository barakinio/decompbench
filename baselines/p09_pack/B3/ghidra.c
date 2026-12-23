// ---- 0x140001000 FUN_140001000 (size=870) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001000(longlong param_1,int param_2,void *param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  uint uVar7;
  longlong lVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  ulonglong local_3c28 [256];
  int aiStack_3428 [256];
  ulonglong uStack_3028;
  int aiStack_3020 [3068];
  undefined8 uStack_30;
  
  uStack_30 = 0x140001019;
  iVar9 = 0;
  memset(param_3,0,0x100);
  memset(local_3c28,0,0x800);
  uVar5 = 0;
  if (0 < param_2) {
    do {
      pbVar1 = (byte *)(uVar5 + param_1);
      uVar7 = (int)uVar5 + 1;
      uVar5 = (ulonglong)uVar7;
      local_3c28[*pbVar1] = local_3c28[*pbVar1] + 1;
    } while ((int)uVar7 < param_2);
  }
  lVar8 = 0;
  do {
    iVar11 = iVar9 + 1;
    if (local_3c28[lVar8] == 0) {
      iVar11 = iVar9;
    }
    iVar9 = iVar11 + 1;
    if (local_3c28[lVar8 + 1] == 0) {
      iVar9 = iVar11;
    }
    iVar11 = iVar9 + 1;
    if (local_3c28[lVar8 + 2] == 0) {
      iVar11 = iVar9;
    }
    iVar9 = iVar11 + 1;
    if (local_3c28[lVar8 + 3] == 0) {
      iVar9 = iVar11;
    }
    lVar8 = lVar8 + 4;
  } while (lVar8 != 0x100);
  if (iVar9 != 0) {
    if (iVar9 == 1) {
      uVar5 = 0;
      do {
        if (local_3c28[uVar5] != 0) {
          *(undefined1 *)(uVar5 + (longlong)param_3) = 1;
          return;
        }
        uVar7 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar7;
      } while ((int)uVar7 < 0x100);
      return;
    }
    iVar11 = 0;
    iVar9 = 0;
    iVar10 = 0;
    lVar8 = 0;
    do {
      uVar5 = local_3c28[lVar8];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      uVar5 = local_3c28[lVar8 + 1];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8 + 1] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      uVar5 = local_3c28[lVar8 + 2];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8 + 2] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      uVar5 = local_3c28[lVar8 + 3];
      if (uVar5 != 0) {
        lVar6 = (longlong)iVar11;
        aiStack_3428[lVar8 + 3] = iVar11;
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 + 1;
        (&uStack_3028)[lVar6 * 3] = uVar5;
        (aiStack_3020 + lVar6 * 6)[0] = -1;
        (aiStack_3020 + lVar6 * 6)[1] = -1;
        aiStack_3020[lVar6 * 6 + 2] = -1;
      }
      lVar8 = lVar8 + 4;
    } while (lVar8 != 0x100);
    for (; 1 < iVar9; iVar9 = iVar9 + -1) {
      uVar5 = 0;
      iVar13 = -1;
      iVar12 = -1;
      if (0 < iVar11) {
        do {
          iVar4 = (int)uVar5;
          iVar2 = iVar13;
          iVar3 = iVar12;
          if ((((aiStack_3020[uVar5 * 6 + 2] == -1) && (iVar2 = iVar4, iVar3 = iVar13, -1 < iVar13))
              && ((&uStack_3028)[(longlong)iVar13 * 3] <= (&uStack_3028)[uVar5 * 3])) &&
             ((iVar12 < 0 ||
              (iVar2 = iVar13, iVar3 = iVar12,
              (&uStack_3028)[uVar5 * 3] < (&uStack_3028)[(longlong)iVar12 * 3])))) {
            iVar2 = iVar13;
            iVar3 = iVar4;
          }
          iVar12 = iVar3;
          iVar13 = iVar2;
          uVar5 = (ulonglong)(iVar4 + 1U);
        } while ((int)(iVar4 + 1U) < iVar11);
      }
      lVar8 = (longlong)iVar11;
      (&uStack_3028)[lVar8 * 3] =
           (&uStack_3028)[(longlong)iVar12 * 3] + (&uStack_3028)[(longlong)iVar13 * 3];
      aiStack_3020[lVar8 * 6] = iVar13;
      aiStack_3020[lVar8 * 6 + 1] = iVar12;
      aiStack_3020[lVar8 * 6 + 2] = -1;
      aiStack_3020[(longlong)iVar13 * 6 + 2] = iVar11;
      aiStack_3020[(longlong)iVar12 * 6 + 2] = iVar11;
      iVar11 = iVar11 + 1;
    }
    lVar8 = 0;
    do {
      if (local_3c28[lVar8] != 0) {
        lVar6 = (longlong)aiStack_3428[lVar8];
        iVar11 = 0;
        iVar9 = aiStack_3020[lVar6 * 6 + 2];
        while (iVar9 != -1) {
          iVar11 = iVar11 + 1;
          lVar6 = (longlong)aiStack_3020[(longlong)(int)lVar6 * 6 + 2];
          iVar9 = aiStack_3020[lVar6 * 6 + 2];
        }
        *(char *)((longlong)param_3 + lVar8) = (char)iVar11;
        if (iVar10 < iVar11) {
          iVar10 = iVar11;
        }
      }
      lVar8 = lVar8 + 1;
    } while (lVar8 != 0x100);
    if (0xf < iVar10) {
      lVar8 = 0;
      do {
        if (local_3c28[lVar8] != 0) {
          *(undefined1 *)((longlong)param_3 + lVar8) = 8;
        }
        lVar8 = lVar8 + 1;
      } while (lVar8 != 0x100);
    }
  }
  return;
}

// ---- 0x140001370 FUN_140001370 (size=4725) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_140001370(int param_1,longlong param_2)

{
  char cVar1;
  byte bVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  int iVar10;
  FILE *pFVar11;
  char *_Memory;
  size_t sVar12;
  void *_Memory_00;
  undefined4 *_Memory_01;
  undefined8 *puVar13;
  longlong lVar14;
  int iVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  byte *pbVar18;
  char *pcVar19;
  uint uVar20;
  ulonglong uVar21;
  longlong lVar22;
  size_t sVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  undefined4 *_Count;
  uint uVar26;
  uint uVar27;
  byte bVar28;
  uint uVar29;
  ulonglong uVar30;
  ulonglong uVar31;
  int iVar32;
  ulonglong uVar33;
  int iVar34;
  uint uVar35;
  ulonglong uVar36;
  size_t sVar37;
  bool bVar38;
  bool bVar39;
  uint local_res8;
  char *local_628;
  ulonglong local_620;
  int local_608 [16];
  ulonglong local_5c8;
  undefined8 local_5c0;
  uint local_5b8 [32];
  byte local_538 [256];
  uint auStack_438 [256];
  
  if ((param_1 != 2) ||
     (((pcVar19 = *(char **)(param_2 + 8), *pcVar19 != 'c' || (pcVar19[1] != '\0')) &&
      ((*pcVar19 != 'd' || (pcVar19[1] != '\0')))))) {
    puts("ERR usage");
    return 2;
  }
  pFVar11 = (FILE *)__acrt_iob_func(0);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  pFVar11 = (FILE *)__acrt_iob_func(1);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  cVar1 = **(char **)(param_2 + 8);
  local_628 = (char *)malloc(0x1000);
  if (local_628 == (char *)0x0) {
LAB_140001522:
    puts("ERR mem");
                    /* WARNING: Read-only address (ram,0x000140004290) is written */
                    /* WARNING: Read-only address (ram,0x0001400042a0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042b0) is written */
    return 3;
  }
  uVar25 = 0;
  sVar23 = 0x1000;
  sVar37 = uVar25;
  pcVar19 = local_628;
  do {
    _Memory = pcVar19;
    if (sVar37 == sVar23) {
      sVar23 = sVar23 * 2;
      _Memory = (char *)realloc(pcVar19,sVar23);
      local_628 = _Memory;
      if (_Memory == (char *)0x0) {
        free(pcVar19);
        goto LAB_140001522;
      }
    }
    pFVar11 = (FILE *)__acrt_iob_func(0);
    sVar12 = fread(_Memory + sVar37,1,sVar23 - sVar37,pFVar11);
    sVar37 = sVar37 + sVar12;
    pcVar19 = _Memory;
  } while (sVar12 != 0);
  if (_Memory == (char *)0x0) goto LAB_140001522;
  iVar10 = 4;
  if (cVar1 == 'c') {
    if (0x1000000 < sVar37) {
      free(_Memory);
      puts("ERR len");
      return 3;
    }
    sVar23 = (sVar37 + 7 >> 3) + 8 + sVar37;
    local_5c0 = sVar23;
    _Memory_00 = malloc(sVar23);
    if (_Memory_00 == (void *)0x0) {
      iVar10 = 5;
    }
    else {
      uVar30 = 0;
      local_620 = 0;
      iVar10 = 0;
      local_res8 = 0;
      uVar24 = 0;
      if (sVar37 != 0) {
        do {
          local_5c8 = 0x1000;
          if (uVar25 < 0x1000) {
            local_5c8 = uVar25;
          }
          uVar33 = sVar37 - uVar25;
          if (uVar33 < 0x13) {
            if (2 < uVar33) goto LAB_1400015de;
LAB_1400016e9:
            uVar33 = uVar24;
            if (iVar10 == 0) {
              if (uVar24 < sVar23) {
                uVar33 = uVar24 + 1;
                local_res8 = 0;
                uVar30 = uVar24;
                local_620 = uVar24;
                goto LAB_140001704;
              }
            }
            else {
LAB_140001704:
              if (uVar33 < sVar23) {
                uVar21 = 1;
                local_res8 = local_res8 | 0x80U >> ((byte)iVar10 & 0x1f);
                *(char *)(uVar33 + (longlong)_Memory_00) = local_628[uVar25];
                goto LAB_14000172f;
              }
            }
LAB_14000179a:
            uVar24 = 0;
            FUN_140001000((longlong)_Memory_00,0,local_538);
            sVar23 = 0x10c;
            goto LAB_1400017b9;
          }
          uVar33 = 0x12;
LAB_1400015de:
          uVar36 = 0;
          uVar16 = 0;
          uVar31 = 1;
          uVar30 = local_620;
          if (local_5c8 == 0) goto LAB_1400016e9;
          do {
            uVar21 = 0;
            uVar17 = uVar31;
            if (uVar33 != 0) {
              do {
                if (local_628[uVar21 + (uVar25 - uVar31)] != local_628[uVar21 + uVar25]) break;
                uVar21 = uVar21 + 1;
              } while (uVar21 < uVar33);
              if ((uVar36 < uVar21) && (uVar21 == uVar33)) break;
            }
            if (uVar21 <= uVar36) {
              uVar17 = uVar16;
            }
            uVar31 = uVar31 + 1;
            if (uVar21 <= uVar36) {
              uVar21 = uVar36;
            }
            uVar16 = uVar17;
            uVar36 = uVar21;
          } while (uVar31 <= local_5c8);
          sVar23 = local_5c0;
          if (uVar21 < 3) goto LAB_1400016e9;
          uVar33 = uVar24;
          if (iVar10 == 0) {
            if (local_5c0 <= uVar24) {
              uVar24 = 0;
              FUN_140001000((longlong)_Memory_00,0,local_538);
              sVar23 = 0x10c;
              goto LAB_1400017b9;
            }
            local_res8 = 0;
            uVar33 = uVar24 + 1;
            local_620 = uVar24;
          }
          if (local_5c0 < uVar33 + 2) goto LAB_14000179a;
          iVar15 = (int)uVar17 + -1;
          *(char *)(uVar33 + (longlong)_Memory_00) = (char)iVar15;
          uVar33 = uVar33 + 1;
          *(byte *)(uVar33 + (longlong)_Memory_00) =
               (byte)((uint)iVar15 >> 8) & 0xf | ((char)uVar21 + -3) * '\x10';
          uVar30 = local_620;
LAB_14000172f:
          iVar10 = iVar10 + 1;
          uVar24 = uVar33 + 1;
          uVar25 = uVar25 + uVar21;
          if (iVar10 == 8) {
            iVar10 = 0;
            *(char *)(uVar30 + (longlong)_Memory_00) = (char)local_res8;
          }
        } while (uVar25 < sVar37);
        if (iVar10 != 0) {
          *(char *)(uVar30 + (longlong)_Memory_00) = (char)local_res8;
        }
      }
      FUN_140001000((longlong)_Memory_00,(int)uVar24,local_538);
      if (uVar24 == 0) {
        sVar23 = 0x10c;
      }
      else {
        sVar23 = uVar24 * 2 + 0x10e;
      }
LAB_1400017b9:
      _Memory_01 = (undefined4 *)malloc(sVar23);
      if (_Memory_01 != (undefined4 *)0x0) {
        *(char *)(_Memory_01 + 1) = (char)sVar37;
        *_Memory_01 = 0x31484244;
        lVar22 = 2;
        *(char *)(_Memory_01 + 2) = (char)uVar24;
        *(char *)((longlong)_Memory_01 + 5) = (char)(sVar37 >> 8);
        *(char *)((longlong)_Memory_01 + 6) = (char)(sVar37 >> 0x10);
        *(char *)((longlong)_Memory_01 + 9) = (char)(uVar24 >> 8);
        *(char *)((longlong)_Memory_01 + 10) = (char)(uVar24 >> 0x10);
        *(char *)((longlong)_Memory_01 + 0xb) = (char)(uVar24 >> 0x18);
        *(char *)((longlong)_Memory_01 + 7) = (char)(sVar37 >> 0x18);
        puVar13 = (undefined8 *)(_Memory_01 + 3);
        pbVar18 = local_538;
        do {
          uVar6 = *(undefined8 *)(pbVar18 + 8);
          uVar7 = *(undefined8 *)(pbVar18 + 0x10);
          uVar8 = *(undefined8 *)(pbVar18 + 0x18);
          *puVar13 = *(undefined8 *)pbVar18;
          puVar13[1] = uVar6;
          uVar6 = *(undefined8 *)(pbVar18 + 0x20);
          uVar9 = *(undefined8 *)(pbVar18 + 0x28);
          puVar13[2] = uVar7;
          puVar13[3] = uVar8;
          uVar7 = *(undefined8 *)(pbVar18 + 0x30);
          uVar8 = *(undefined8 *)(pbVar18 + 0x38);
          puVar13[4] = uVar6;
          puVar13[5] = uVar9;
          uVar6 = *(undefined8 *)(pbVar18 + 0x40);
          uVar9 = *(undefined8 *)(pbVar18 + 0x48);
          puVar13[6] = uVar7;
          puVar13[7] = uVar8;
          uVar7 = *(undefined8 *)(pbVar18 + 0x50);
          uVar8 = *(undefined8 *)(pbVar18 + 0x58);
          puVar13[8] = uVar6;
          puVar13[9] = uVar9;
          uVar6 = *(undefined8 *)(pbVar18 + 0x60);
          uVar9 = *(undefined8 *)(pbVar18 + 0x68);
          puVar13[10] = uVar7;
          puVar13[0xb] = uVar8;
          uVar7 = *(undefined8 *)(pbVar18 + 0x70);
          uVar8 = *(undefined8 *)(pbVar18 + 0x78);
          puVar13[0xc] = uVar6;
          puVar13[0xd] = uVar9;
          puVar13[0xe] = uVar7;
          puVar13[0xf] = uVar8;
          lVar22 = lVar22 + -1;
          puVar13 = puVar13 + 0x10;
          pbVar18 = pbVar18 + 0x80;
        } while (lVar22 != 0);
        lVar22 = 0;
        if (uVar24 != 0) {
          local_5b8[0] = 0;
          local_608[0] = 0;
          local_608[1] = 0;
          local_608[2] = 0;
          local_608[3] = 0;
          lVar22 = 0;
          local_608[4] = 0;
          local_608[5] = 0;
          local_608[6] = 0;
          local_608[7] = 0;
          local_608[8] = 0;
          local_608[9] = 0;
          local_608[10] = 0;
          local_608[0xb] = 0;
          local_608[0xc] = 0;
          local_608[0xd] = 0;
          local_608[0xe] = 0;
          local_608[0xf] = 0;
          do {
            if (local_538[lVar22] != 0) {
              local_608[local_538[lVar22]] = local_608[local_538[lVar22]] + 1;
            }
            if (local_538[lVar22 + 1] != 0) {
              local_608[local_538[lVar22 + 1]] = local_608[local_538[lVar22 + 1]] + 1;
            }
            if (local_538[lVar22 + 2] != 0) {
              local_608[local_538[lVar22 + 2]] = local_608[local_538[lVar22 + 2]] + 1;
            }
            if (local_538[lVar22 + 3] != 0) {
              local_608[local_538[lVar22 + 3]] = local_608[local_538[lVar22 + 3]] + 1;
            }
            lVar22 = lVar22 + 4;
          } while (lVar22 != 0x100);
          local_5b8[1] = local_608[0] * 2;
          local_5b8[2] = (local_608[0] * 2 + local_608[1]) * 2;
          local_5b8[3] = (local_5b8[2] + local_608[2]) * 2;
          local_5b8[4] = (local_5b8[3] + local_608[3]) * 2;
          local_5b8[5] = (local_5b8[4] + local_608[4]) * 2;
          local_5b8[6] = (local_5b8[5] + local_608[5]) * 2;
          local_5b8[7] = (local_5b8[6] + local_608[6]) * 2;
          local_5b8[8] = (local_5b8[7] + local_608[7]) * 2;
          local_5b8[9] = (local_5b8[8] + local_608[8]) * 2;
          local_5b8[10] = (local_5b8[9] + local_608[9]) * 2;
          local_5b8[0xb] = (local_5b8[10] + local_608[10]) * 2;
          local_5b8[0xc] = (local_5b8[0xb] + local_608[0xb]) * 2;
          local_5b8[0xd] = (local_5b8[0xc] + local_608[0xc]) * 2;
          local_5b8[0xe] = (local_5b8[0xd] + local_608[0xd]) * 2;
          local_5b8[0xf] = (local_5b8[0xe] + local_608[0xe]) * 2;
          lVar22 = 0;
          do {
            bVar28 = local_538[lVar22];
            if (bVar28 == 0) {
              uVar26 = 0;
            }
            else {
              uVar26 = local_5b8[bVar28];
              local_5b8[bVar28] = uVar26 + 1;
            }
            auStack_438[lVar22] = uVar26;
            lVar22 = lVar22 + 1;
          } while (lVar22 != 0x100);
          lVar22 = 0;
          iVar10 = 0;
          uVar25 = 0;
          if (uVar24 != 0) {
            do {
              uVar29 = (uint)local_538[*(byte *)((longlong)_Memory_00 + uVar25)];
              uVar26 = auStack_438[*(byte *)((longlong)_Memory_00 + uVar25)];
              while (uVar29 = uVar29 - 1, -1 < (int)uVar29) {
                if (iVar10 == 0) {
                  *(undefined1 *)(lVar22 + 0x10c + (longlong)_Memory_01) = 0;
                }
                if ((uVar26 >> ((byte)uVar29 & 0x1f) & 1) != 0) {
                  pbVar18 = (byte *)(lVar22 + 0x10c + (longlong)_Memory_01);
                  *pbVar18 = *pbVar18 | (byte)(0x80 >> ((byte)iVar10 & 0x1f));
                }
                iVar15 = iVar10 + 1;
                lVar14 = lVar22 + 1;
                if (iVar10 != 7) {
                  lVar14 = lVar22;
                }
                bVar38 = iVar10 != 7;
                lVar22 = lVar14;
                iVar10 = 0;
                if (bVar38) {
                  iVar10 = iVar15;
                }
              }
              uVar25 = uVar25 + 1;
            } while (uVar25 < uVar24);
          }
          lVar22 = (ulonglong)(iVar10 != 0) + lVar22;
        }
        free(_Memory_00);
        _Count = (undefined4 *)(lVar22 + 0x10c);
        iVar10 = 0;
        goto LAB_1400024ba;
      }
LAB_1400017cd:
      free(_Memory_00);
      iVar10 = 5;
    }
  }
  else {
    local_628 = _Memory;
    if (sVar37 < 4) {
      iVar10 = 2;
    }
    else if ((((*_Memory == 'D') && (_Memory[1] == 'B')) && (_Memory[2] == 'H')) &&
            (_Memory[3] == '1')) {
      if (sVar37 < 0x10c) {
        iVar10 = 2;
      }
      else {
        uVar26 = *(uint *)(_Memory + 4);
        if (uVar26 < 0x1000001) {
          uVar29 = *(uint *)(_Memory + 8);
          if (((ulonglong)uVar26 + 7 >> 3) + (ulonglong)uVar26 * 2 < (ulonglong)uVar29) {
            iVar10 = 3;
          }
          else {
            iVar15 = 0;
            bVar28 = 0;
            local_5b8[0] = 0;
            local_5b8[1] = 0;
            local_5b8[2] = 0;
            local_5b8[3] = 0;
            uVar25 = 0;
            local_5b8[4] = 0;
            local_5b8[5] = 0;
            local_5b8[6] = 0;
            local_5b8[7] = 0;
            local_5b8[8] = 0;
            local_5b8[9] = 0;
            local_5b8[10] = 0;
            local_5b8[0xb] = 0;
            local_5b8[0xc] = 0;
            local_5b8[0xd] = 0;
            local_5b8[0xe] = 0;
            local_5b8[0xf] = 0;
            local_608[0] = 0;
            local_608[1] = 0;
            local_608[2] = 0;
            local_608[3] = 0;
            local_608[4] = 0;
            local_608[5] = 0;
            local_608[6] = 0;
            local_608[7] = 0;
            local_608[8] = 0;
            local_608[9] = 0;
            local_608[10] = 0;
            local_608[0xb] = 0;
            local_608[0xc] = 0;
            local_608[0xd] = 0;
            local_608[0xe] = 0;
            local_608[0xf] = 0;
            local_5b8[0x10] = 0;
            local_5b8[0x11] = 0;
            local_5b8[0x12] = 0;
            local_5b8[0x13] = 0;
            local_5b8[0x14] = 0;
            local_5b8[0x15] = 0;
            local_5b8[0x16] = 0;
            local_5b8[0x17] = 0;
            local_5b8[0x18] = 0;
            local_5b8[0x19] = 0;
            local_5b8[0x1a] = 0;
            local_5b8[0x1b] = 0;
            local_5b8[0x1c] = 0;
            local_5b8[0x1d] = 0;
            local_5b8[0x1e] = 0;
            local_5b8[0x1f] = 0;
            do {
              bVar2 = _Memory[uVar25 + 0xc];
              if (0xf < bVar2) {
                iVar10 = 4;
                goto LAB_1400024b7;
              }
              if (bVar2 != 0) {
                local_5b8[bVar2] = local_5b8[bVar2] + 1;
                iVar15 = iVar15 + 1;
                bVar28 = bVar2;
              }
              uVar20 = (int)uVar25 + 1;
              uVar25 = (ulonglong)uVar20;
            } while ((int)uVar20 < 0x100);
            if (iVar15 == 0) {
              if (uVar29 == 0) {
                if (sVar37 == 0x10c) {
                  _Memory_00 = (void *)0x0;
LAB_140001ed0:
                  _Memory_01 = (undefined4 *)0x0;
                  if ((uVar26 != 0) &&
                     (_Memory_01 = (undefined4 *)malloc((ulonglong)uVar26),
                     _Memory_01 == (undefined4 *)0x0)) goto LAB_1400017cd;
                  uVar25 = 0;
                  uVar24 = 0;
                  bVar38 = false;
                  uVar30 = uVar25;
                  if (uVar29 == 0) {
LAB_1400023b6:
                    bVar39 = (uint)uVar30 == uVar29;
LAB_1400023b9:
                    if ((bVar39) && ((uint)uVar24 == uVar26)) {
                      free(_Memory_00);
                      _Count = (undefined4 *)(ulonglong)uVar26;
                      iVar10 = 0;
                      goto LAB_1400024ba;
                    }
                  }
                  else {
                    do {
                      if (bVar38) goto LAB_14000247e;
                      iVar10 = (int)uVar25;
                      uVar30 = (ulonglong)(iVar10 + 1U);
                      if (iVar10 + 1U < uVar29) {
                        bVar28 = *(byte *)(uVar25 + (longlong)_Memory_00);
                        iVar15 = 0;
                        uVar20 = (uint)uVar24;
                        if ((char)bVar28 < '\0') {
                          iVar15 = 0;
                          if (uVar26 <= uVar20) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar20 + 1);
                          uVar30 = (ulonglong)(iVar10 + 2);
LAB_140001fb7:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 1;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 0x40) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002056;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002056:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 2;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 0x20) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_1400020f6;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_1400020f6:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 3;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 0x10) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002196;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002196:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 4;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 8) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002236;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002236:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          uVar27 = (uint)uVar24;
                          iVar15 = 5;
                          if ((bVar28 & 4) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              iVar15 = 5;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_1400022d6;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_1400022d6:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 6;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 2) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar2 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_140002376;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
LAB_140002376:
                          uVar20 = (uint)uVar30;
                          bVar39 = uVar20 == uVar29;
                          if (uVar29 <= uVar20) goto LAB_1400023b9;
                          iVar15 = 7;
                          uVar27 = (uint)uVar24;
                          if ((bVar28 & 1) == 0) {
                            if (uVar20 + 2 <= uVar29) {
                              pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                              bVar28 = *(byte *)((ulonglong)(uVar20 + 1) + (longlong)_Memory_00);
                              uVar30 = (ulonglong)(uVar20 + 2);
                              uVar20 = ((bVar28 & 0xf) << 8 | (uint)*pbVar18) + 1;
                              if ((uVar20 <= uVar27) &&
                                 (uVar35 = (bVar28 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                uVar27 = 0;
                                if (uVar35 != 0) {
                                  do {
                                    uVar27 = uVar27 + 1;
                                    *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                         *(undefined1 *)
                                          ((ulonglong)((int)uVar24 - uVar20) + (longlong)_Memory_01)
                                    ;
                                    uVar24 = (ulonglong)((int)uVar24 + 1);
                                  } while (uVar27 < uVar35);
                                }
                                goto LAB_1400023a5;
                              }
                            }
                            goto LAB_14000245b;
                          }
                          if (uVar26 <= uVar27) goto LAB_14000245b;
                          *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                               *(undefined1 *)(uVar30 + (longlong)_Memory_00);
                          uVar24 = (ulonglong)(uVar27 + 1);
                          uVar30 = (ulonglong)(uVar20 + 1);
                        }
                        else {
                          if (iVar10 + 3U <= uVar29) {
                            pbVar18 = (byte *)(uVar30 + (longlong)_Memory_00);
                            bVar2 = *(byte *)((ulonglong)(iVar10 + 2) + (longlong)_Memory_00);
                            uVar30 = (ulonglong)(iVar10 + 3U);
                            uVar27 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                            if ((uVar27 <= uVar20) &&
                               (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar20 <= uVar26)) {
                              uVar20 = 0;
                              if (uVar35 != 0) {
                                do {
                                  uVar20 = uVar20 + 1;
                                  *(undefined1 *)(uVar24 + (longlong)_Memory_01) =
                                       *(undefined1 *)
                                        ((ulonglong)((int)uVar24 - uVar27) + (longlong)_Memory_01);
                                  uVar24 = (ulonglong)((int)uVar24 + 1);
                                } while (uVar20 < uVar35);
                              }
                              goto LAB_140001fb7;
                            }
                          }
LAB_14000245b:
                          bVar38 = true;
                          if (iVar15 == 0) goto LAB_14000246e;
                        }
                      }
                      else {
LAB_14000246e:
                        bVar38 = true;
                      }
LAB_1400023a5:
                      uVar25 = uVar30;
                    } while ((uint)uVar30 < uVar29);
                    if (!bVar38) goto LAB_1400023b6;
                  }
LAB_14000247e:
                  free(_Memory_00);
                  free(_Memory_01);
                  iVar10 = 3;
                }
                else {
                  iVar10 = 3;
                }
              }
            }
            else if (uVar29 == 0) {
              iVar10 = 4;
            }
            else if (iVar15 == 1) {
              if (bVar28 == 1) {
LAB_140001d01:
                iVar10 = 0;
                uVar20 = 1;
                uVar27 = 0;
                do {
                  uVar25 = (ulonglong)uVar20;
                  iVar10 = (iVar10 + *(int *)((longlong)&local_5c0 + uVar25 * 4 + 4)) * 2;
                  local_5b8[uVar25 + 0x10] = uVar27;
                  local_608[uVar25] = iVar10;
                  uVar25 = 0;
                  do {
                    if ((byte)_Memory[uVar25 + 0xc] == uVar20) {
                      lVar22 = (longlong)(int)uVar27;
                      uVar27 = uVar27 + 1;
                      local_538[lVar22] = (byte)uVar25;
                    }
                    uVar35 = (int)uVar25 + 1;
                    uVar25 = (ulonglong)uVar35;
                  } while ((int)uVar35 < 0x100);
                  uVar20 = uVar20 + 1;
                } while ((int)uVar20 < 0x10);
                _Memory_00 = malloc((ulonglong)uVar29);
                if (_Memory_00 == (void *)0x0) {
                  iVar10 = 5;
                }
                else {
                  uVar30 = 0;
                  uVar25 = 0;
                  iVar10 = 0;
                  if (uVar29 != 0) {
                    do {
                      uVar20 = 0;
                      iVar32 = 1;
                      iVar15 = iVar10;
                      while( true ) {
                        if (sVar37 - 0x10c <= uVar25) {
                          free(_Memory_00);
                          iVar10 = 2;
                          goto LAB_1400024b7;
                        }
                        lVar22 = uVar25 + 0x10c;
                        uVar24 = uVar25 + 1;
                        if (iVar15 != 7) {
                          uVar24 = uVar25;
                        }
                        uVar25 = uVar24;
                        iVar10 = 0;
                        if (iVar15 != 7) {
                          iVar10 = iVar15 + 1;
                        }
                        uVar20 = (byte)_Memory[lVar22] >> (7U - (char)iVar15 & 0x1f) & 1 |
                                 uVar20 * 2;
                        if (((0 < (int)local_5b8[iVar32]) &&
                            (iVar15 = local_608[iVar32], iVar15 <= (int)uVar20)) &&
                           ((int)(uVar20 - iVar15) < (int)local_5b8[iVar32])) break;
                        iVar32 = iVar32 + 1;
                        iVar15 = iVar10;
                        if (0xf < iVar32) {
                          free(_Memory_00);
                          iVar10 = 4;
                          goto LAB_1400024b7;
                        }
                      }
                      *(byte *)(uVar30 + (longlong)_Memory_00) =
                           local_538[(int)((local_5b8[(longlong)iVar32 + 0x10] - iVar15) + uVar20)];
                      uVar20 = (int)uVar30 + 1;
                      uVar30 = (ulonglong)uVar20;
                    } while (uVar20 < uVar29);
                  }
                  if ((iVar10 != 0) + uVar25 == sVar37 - 0x10c) goto LAB_140001ed0;
                  free(_Memory_00);
                  iVar10 = 3;
                }
              }
              else {
                iVar10 = 4;
              }
            }
            else {
              if (DAT_140005008 < 5) {
                iVar10 = 0;
                iVar15 = 1;
              }
              else {
                auVar3._4_4_ = local_5b8[6];
                auVar3._0_4_ = local_5b8[5];
                auVar3._8_4_ = local_5b8[7];
                auVar3._12_4_ = local_5b8[8];
                iVar15 = 0xd;
                auVar3 = vpsllvd_avx2(auVar3,_DAT_1400042a0);
                auVar4._4_4_ = local_5b8[10];
                auVar4._0_4_ = local_5b8[9];
                auVar4._8_4_ = local_5b8[0xb];
                auVar4._12_4_ = local_5b8[0xc];
                auVar4 = vpsllvd_avx2(auVar4,_DAT_140004290);
                auVar5._4_4_ = local_5b8[2];
                auVar5._0_4_ = local_5b8[1];
                auVar5._8_4_ = local_5b8[3];
                auVar5._12_4_ = local_5b8[4];
                auVar5 = vpsllvd_avx2(auVar5,_DAT_1400042b0);
                iVar10 = auVar3._0_4_ + auVar4._0_4_ + auVar5._0_4_ +
                         auVar3._8_4_ + auVar4._8_4_ + auVar5._8_4_ +
                         auVar3._4_4_ + auVar4._4_4_ + auVar5._4_4_ +
                         auVar3._12_4_ + auVar4._12_4_ + auVar5._12_4_;
              }
              iVar32 = 0;
              iVar34 = 0;
              do {
                cVar1 = (char)iVar15;
                iVar32 = iVar32 + (local_5b8[iVar15] << (0xfU - cVar1 & 0x1f));
                lVar22 = (longlong)iVar15;
                iVar15 = iVar15 + 2;
                iVar34 = iVar34 + (local_5b8[lVar22 + 1] << (0xeU - cVar1 & 0x1f));
              } while (iVar15 < 0xf);
              if (iVar15 < 0x10) {
                iVar10 = iVar10 + (local_5b8[iVar15] << (0xfU - (char)iVar15 & 0x1f));
              }
              if (iVar34 + iVar32 + iVar10 < 0x8001) goto LAB_140001d01;
              iVar10 = 4;
            }
          }
        }
        else {
          iVar10 = 3;
        }
      }
    }
    else {
      iVar10 = 1;
    }
  }
LAB_1400024b7:
  _Memory_01 = (undefined4 *)0x0;
  _Count = _Memory_01;
LAB_1400024ba:
  free(local_628);
  if (iVar10 == 0) {
    if (_Count != (undefined4 *)0x0) {
      pFVar11 = (FILE *)__acrt_iob_func(1);
      fwrite(_Memory_01,1,(size_t)_Count,pFVar11);
    }
    free(_Memory_01);
    return 0;
  }
  if (iVar10 == 1) {
    pcVar19 = "ERR magic";
  }
  else {
    if (iVar10 != 2) {
      if (iVar10 == 3) {
        puts("ERR len");
        return 3;
      }
      if (iVar10 != 4) {
        if (iVar10 != 5) {
          puts("ERR code");
          return 4;
        }
        puts("ERR mem");
        return 3;
      }
      puts("ERR code");
      return 4;
    }
    pcVar19 = "ERR trunc";
  }
  puts(pcVar19);
  return 2;
}

