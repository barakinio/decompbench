// ---- 0x140001000 FUN_140001000 (size=911) ----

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
  undefined1 auStack_3c48 [32];
  ulonglong local_3c28 [256];
  int aiStack_3428 [256];
  ulonglong uStack_3028;
  int aiStack_3020 [3070];
  ulonglong local_28;
  undefined8 uStack_20;
  
  uStack_20 = 0x140001020;
  local_28 = DAT_140005000 ^ (ulonglong)auStack_3c48;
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
          break;
        }
        uVar7 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar7;
      } while ((int)uVar7 < 0x100);
    }
    else {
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
            if ((((aiStack_3020[uVar5 * 6 + 2] == -1) &&
                 (iVar2 = iVar4, iVar3 = iVar13, -1 < iVar13)) &&
                ((&uStack_3028)[(longlong)iVar13 * 3] <= (&uStack_3028)[uVar5 * 3])) &&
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
  }
  FUN_140002690(local_28 ^ (ulonglong)auStack_3c48);
  return;
}

// ---- 0x140001390 FUN_140001390 (size=4840) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001390(int param_1,longlong param_2)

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
  char *pcVar12;
  size_t sVar13;
  void *_Memory;
  undefined8 *puVar14;
  longlong lVar15;
  int iVar16;
  undefined4 *puVar17;
  byte *pbVar18;
  uint uVar19;
  ulonglong uVar20;
  longlong lVar21;
  undefined4 *puVar22;
  char *pcVar23;
  char *pcVar24;
  undefined4 *puVar25;
  uint uVar26;
  uint uVar27;
  byte bVar28;
  uint uVar29;
  undefined4 *puVar30;
  ulonglong uVar31;
  int iVar32;
  ulonglong uVar33;
  int iVar34;
  uint uVar35;
  undefined4 *puVar36;
  char *pcVar37;
  bool bVar38;
  undefined1 auStack_668 [32];
  uint local_648;
  undefined4 *local_640;
  char *local_630;
  undefined4 local_628;
  int local_624;
  char *local_620;
  char *local_618;
  void *local_610;
  undefined4 *local_608;
  int local_5f8 [16];
  byte local_5b8 [256];
  uint auStack_4b8 [256];
  uint local_b8 [32];
  ulonglong local_38;
  
  local_38 = DAT_140005000 ^ (ulonglong)auStack_668;
  if ((param_1 != 2) ||
     (((pcVar37 = *(char **)(param_2 + 8), *pcVar37 != 'c' || (pcVar37[1] != '\0')) &&
      ((*pcVar37 != 'd' || (pcVar37[1] != '\0')))))) {
    puts("ERR usage");
    goto LAB_140001541;
  }
  pFVar11 = (FILE *)__acrt_iob_func(0);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  pFVar11 = (FILE *)__acrt_iob_func(1);
  iVar10 = _fileno(pFVar11);
  _setmode(iVar10,0x8000);
  cVar1 = **(char **)(param_2 + 8);
  local_630 = (char *)malloc(0x1000);
  if (local_630 != (char *)0x0) {
    puVar25 = (undefined4 *)0x0;
    puVar22 = (undefined4 *)0x1000;
    puVar36 = puVar25;
    pcVar37 = local_630;
    do {
      pcVar12 = pcVar37;
      pcVar24 = local_630;
      if (puVar36 == puVar22) {
        puVar22 = (undefined4 *)((longlong)puVar22 * 2);
        pcVar12 = (char *)realloc(pcVar37,(size_t)puVar22);
        pcVar24 = pcVar12;
        if (pcVar12 == (char *)0x0) {
          free(pcVar37);
          goto LAB_140001563;
        }
      }
      local_630 = pcVar24;
      pFVar11 = (FILE *)__acrt_iob_func(0);
      sVar13 = fread((char *)((longlong)puVar36 + (longlong)pcVar12),1,
                     (longlong)puVar22 - (longlong)puVar36,pFVar11);
      puVar36 = (undefined4 *)((longlong)puVar36 + sVar13);
      pcVar37 = pcVar12;
    } while (sVar13 != 0);
    if (pcVar12 != (char *)0x0) {
      local_628 = 4;
      iVar10 = 4;
      if (cVar1 == 'c') {
        if ((undefined4 *)0x1000000 < puVar36) {
          free(pcVar12);
          puts("ERR len");
          goto LAB_140001541;
        }
        local_640 = (undefined4 *)0x0;
        pcVar37 = (char *)(((longlong)puVar36 + 7U >> 3) + 8 + (longlong)puVar36);
        local_620 = pcVar37;
        _Memory = malloc((size_t)pcVar37);
        local_610 = _Memory;
        if (_Memory == (void *)0x0) {
          iVar10 = 5;
          puVar22 = puVar25;
        }
        else {
          pcVar12 = (char *)0x0;
          local_618 = (char *)0x0;
          local_648 = 0;
          pcVar24 = (char *)0x0;
          local_624 = 0;
          if (puVar36 != (undefined4 *)0x0) {
            do {
              local_608 = (undefined4 *)0x1000;
              if (puVar25 < (undefined4 *)0x1000) {
                local_608 = puVar25;
              }
              uVar33 = (longlong)puVar36 - (longlong)puVar25;
              if (uVar33 < 0x13) {
                if (2 < uVar33) goto LAB_14000160f;
LAB_140001713:
                pcVar23 = pcVar24;
                uVar26 = local_648;
                if (local_624 == 0) {
                  if (pcVar24 < pcVar37) {
                    pcVar23 = pcVar24 + 1;
                    uVar26 = 0;
                    pcVar12 = pcVar24;
                    local_618 = pcVar24;
                    goto LAB_14000172e;
                  }
                }
                else {
LAB_14000172e:
                  if (pcVar23 < pcVar37) {
                    uVar20 = 1;
                    local_648 = uVar26 | 0x80U >> ((byte)local_624 & 0x1f);
                    pcVar23[(longlong)_Memory] = local_630[(longlong)puVar25];
                    goto LAB_140001757;
                  }
                }
LAB_1400017be:
                pcVar24 = (char *)0x0;
                FUN_140001000((longlong)_Memory,0,local_5b8);
                sVar13 = 0x10c;
                goto LAB_1400017dd;
              }
              uVar33 = 0x12;
LAB_14000160f:
              uVar31 = 0;
              puVar22 = (undefined4 *)0x0;
              puVar30 = (undefined4 *)0x1;
              pcVar12 = local_618;
              if (local_608 == (undefined4 *)0x0) goto LAB_140001713;
              do {
                uVar20 = 0;
                puVar17 = puVar30;
                if (uVar33 != 0) {
                  do {
                    if ((local_630 + (longlong)puVar25)[uVar20 - (longlong)puVar30] !=
                        (local_630 + (longlong)puVar25)[uVar20]) break;
                    uVar20 = uVar20 + 1;
                  } while (uVar20 < uVar33);
                  if ((uVar31 < uVar20) && (uVar20 == uVar33)) break;
                }
                if (uVar20 <= uVar31) {
                  puVar17 = puVar22;
                }
                puVar30 = (undefined4 *)((longlong)puVar30 + 1);
                if (uVar20 <= uVar31) {
                  uVar20 = uVar31;
                }
                puVar22 = puVar17;
                uVar31 = uVar20;
              } while (puVar30 <= local_608);
              pcVar37 = local_620;
              if (uVar20 < 3) goto LAB_140001713;
              pcVar23 = pcVar24;
              if (local_624 == 0) {
                if (local_620 <= pcVar24) {
                  pcVar24 = (char *)0x0;
                  FUN_140001000((longlong)_Memory,0,local_5b8);
                  sVar13 = 0x10c;
                  goto LAB_1400017dd;
                }
                local_648 = 0;
                pcVar23 = pcVar24 + 1;
                local_618 = pcVar24;
              }
              if (local_620 < pcVar23 + 2) goto LAB_1400017be;
              iVar10 = (int)puVar17 + -1;
              pcVar23[(longlong)_Memory] = (char)iVar10;
              pcVar23 = pcVar23 + 1;
              pcVar23[(longlong)_Memory] =
                   (byte)((uint)iVar10 >> 8) & 0xf | ((char)uVar20 + -3) * '\x10';
              pcVar12 = local_618;
LAB_140001757:
              local_624 = local_624 + 1;
              pcVar24 = pcVar23 + 1;
              puVar25 = (undefined4 *)((longlong)puVar25 + uVar20);
              if (local_624 == 8) {
                pcVar12[(longlong)_Memory] = (char)local_648;
                local_624 = 0;
              }
            } while (puVar25 < puVar36);
            if (local_624 != 0) {
              pcVar12[(longlong)_Memory] = (char)local_648;
            }
          }
          FUN_140001000((longlong)_Memory,(int)pcVar24,local_5b8);
          if (pcVar24 == (char *)0x0) {
            sVar13 = 0x10c;
          }
          else {
            sVar13 = (longlong)pcVar24 * 2 + 0x10e;
          }
LAB_1400017dd:
          puVar25 = (undefined4 *)malloc(sVar13);
          if (puVar25 == (undefined4 *)0x0) {
LAB_1400017f1:
            free(_Memory);
            iVar10 = 5;
            puVar25 = local_640;
            puVar22 = local_640;
          }
          else {
            *(char *)(puVar25 + 1) = (char)puVar36;
            *puVar25 = 0x31484244;
            lVar21 = 2;
            *(char *)(puVar25 + 2) = (char)pcVar24;
            *(char *)((longlong)puVar25 + 5) = (char)((ulonglong)puVar36 >> 8);
            *(char *)((longlong)puVar25 + 6) = (char)((ulonglong)puVar36 >> 0x10);
            *(char *)((longlong)puVar25 + 9) = (char)((ulonglong)pcVar24 >> 8);
            *(char *)((longlong)puVar25 + 10) = (char)((ulonglong)pcVar24 >> 0x10);
            *(char *)((longlong)puVar25 + 0xb) = (char)((ulonglong)pcVar24 >> 0x18);
            *(char *)((longlong)puVar25 + 7) = (char)((ulonglong)puVar36 >> 0x18);
            puVar14 = (undefined8 *)(puVar25 + 3);
            pbVar18 = local_5b8;
            do {
              uVar6 = *(undefined8 *)(pbVar18 + 8);
              uVar7 = *(undefined8 *)(pbVar18 + 0x10);
              uVar8 = *(undefined8 *)(pbVar18 + 0x18);
              *puVar14 = *(undefined8 *)pbVar18;
              puVar14[1] = uVar6;
              uVar6 = *(undefined8 *)(pbVar18 + 0x20);
              uVar9 = *(undefined8 *)(pbVar18 + 0x28);
              puVar14[2] = uVar7;
              puVar14[3] = uVar8;
              uVar7 = *(undefined8 *)(pbVar18 + 0x30);
              uVar8 = *(undefined8 *)(pbVar18 + 0x38);
              puVar14[4] = uVar6;
              puVar14[5] = uVar9;
              uVar6 = *(undefined8 *)(pbVar18 + 0x40);
              uVar9 = *(undefined8 *)(pbVar18 + 0x48);
              puVar14[6] = uVar7;
              puVar14[7] = uVar8;
              uVar7 = *(undefined8 *)(pbVar18 + 0x50);
              uVar8 = *(undefined8 *)(pbVar18 + 0x58);
              puVar14[8] = uVar6;
              puVar14[9] = uVar9;
              uVar6 = *(undefined8 *)(pbVar18 + 0x60);
              uVar9 = *(undefined8 *)(pbVar18 + 0x68);
              puVar14[10] = uVar7;
              puVar14[0xb] = uVar8;
              uVar7 = *(undefined8 *)(pbVar18 + 0x70);
              uVar8 = *(undefined8 *)(pbVar18 + 0x78);
              puVar14[0xc] = uVar6;
              puVar14[0xd] = uVar9;
              puVar14[0xe] = uVar7;
              puVar14[0xf] = uVar8;
              lVar21 = lVar21 + -1;
              puVar14 = puVar14 + 0x10;
              pbVar18 = pbVar18 + 0x80;
            } while (lVar21 != 0);
            lVar21 = 0;
            if (pcVar24 != (char *)0x0) {
              local_b8[0x10] = 0;
              local_b8[0] = 0;
              local_b8[1] = 0;
              local_b8[2] = 0;
              local_b8[3] = 0;
              lVar21 = 0;
              local_b8[4] = 0;
              local_b8[5] = 0;
              local_b8[6] = 0;
              local_b8[7] = 0;
              local_b8[8] = 0;
              local_b8[9] = 0;
              local_b8[10] = 0;
              local_b8[0xb] = 0;
              local_b8[0xc] = 0;
              local_b8[0xd] = 0;
              local_b8[0xe] = 0;
              local_b8[0xf] = 0;
              do {
                if (local_5b8[lVar21] != 0) {
                  local_b8[local_5b8[lVar21]] = local_b8[local_5b8[lVar21]] + 1;
                }
                if (local_5b8[lVar21 + 1] != 0) {
                  local_b8[local_5b8[lVar21 + 1]] = local_b8[local_5b8[lVar21 + 1]] + 1;
                }
                if (local_5b8[lVar21 + 2] != 0) {
                  local_b8[local_5b8[lVar21 + 2]] = local_b8[local_5b8[lVar21 + 2]] + 1;
                }
                if (local_5b8[lVar21 + 3] != 0) {
                  local_b8[local_5b8[lVar21 + 3]] = local_b8[local_5b8[lVar21 + 3]] + 1;
                }
                lVar21 = lVar21 + 4;
              } while (lVar21 != 0x100);
              local_b8[0x11] = local_b8[0] * 2;
              local_b8[0x12] = (local_b8[0] * 2 + local_b8[1]) * 2;
              local_b8[0x13] = (local_b8[0x12] + local_b8[2]) * 2;
              local_b8[0x14] = (local_b8[0x13] + local_b8[3]) * 2;
              local_b8[0x15] = (local_b8[0x14] + local_b8[4]) * 2;
              local_b8[0x16] = (local_b8[0x15] + local_b8[5]) * 2;
              local_b8[0x17] = (local_b8[0x16] + local_b8[6]) * 2;
              local_b8[0x18] = (local_b8[0x17] + local_b8[7]) * 2;
              local_b8[0x19] = (local_b8[0x18] + local_b8[8]) * 2;
              local_b8[0x1a] = (local_b8[0x19] + local_b8[9]) * 2;
              local_b8[0x1b] = (local_b8[0x1a] + local_b8[10]) * 2;
              local_b8[0x1c] = (local_b8[0x1b] + local_b8[0xb]) * 2;
              local_b8[0x1d] = (local_b8[0x1c] + local_b8[0xc]) * 2;
              local_b8[0x1e] = (local_b8[0x1d] + local_b8[0xd]) * 2;
              local_b8[0x1f] = (local_b8[0x1e] + local_b8[0xe]) * 2;
              lVar21 = 0;
              do {
                bVar28 = local_5b8[lVar21];
                if (bVar28 == 0) {
                  uVar26 = 0;
                }
                else {
                  uVar26 = local_b8[(ulonglong)bVar28 + 0x10];
                  local_b8[(ulonglong)bVar28 + 0x10] = uVar26 + 1;
                }
                auStack_4b8[lVar21] = uVar26;
                lVar21 = lVar21 + 1;
              } while (lVar21 != 0x100);
              lVar21 = 0;
              iVar10 = 0;
              pcVar37 = (char *)0x0;
              if (pcVar24 != (char *)0x0) {
                do {
                  uVar29 = (uint)local_5b8[*(byte *)((longlong)_Memory + (longlong)pcVar37)];
                  uVar26 = auStack_4b8[*(byte *)((longlong)_Memory + (longlong)pcVar37)];
                  while (uVar29 = uVar29 - 1, -1 < (int)uVar29) {
                    /* WARNING: Read-only address (ram,0x0001400042b0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042c0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042d0) is written */
                    if (iVar10 == 0) {
                      *(undefined1 *)(lVar21 + 0x10c + (longlong)puVar25) = 0;
                    }
                    if ((uVar26 >> ((byte)uVar29 & 0x1f) & 1) != 0) {
                      pbVar18 = (byte *)(lVar21 + 0x10c + (longlong)puVar25);
                      *pbVar18 = *pbVar18 | (byte)(0x80 >> ((byte)iVar10 & 0x1f));
                    }
                    iVar16 = iVar10 + 1;
                    lVar15 = lVar21 + 1;
                    if (iVar10 != 7) {
                      lVar15 = lVar21;
                    }
                    bVar38 = iVar10 != 7;
                    lVar21 = lVar15;
                    iVar10 = 0;
                    if (bVar38) {
                      iVar10 = iVar16;
                    }
                  }
                    /* WARNING: Read-only address (ram,0x0001400042b0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042c0) is written */
                    /* WARNING: Read-only address (ram,0x0001400042d0) is written */
                  pcVar37 = pcVar37 + 1;
                } while (pcVar37 < pcVar24);
              }
              lVar21 = (ulonglong)(iVar10 != 0) + lVar21;
            }
            free(_Memory);
            iVar10 = 0;
            puVar22 = (undefined4 *)(lVar21 + 0x10c);
          }
        }
      }
      else {
        local_640 = (undefined4 *)0x0;
        puVar25 = local_640;
        puVar22 = local_640;
        local_630 = pcVar12;
        if (puVar36 < (undefined4 *)0x4) {
          iVar10 = 2;
        }
        else if ((((*pcVar12 == 'D') && (pcVar12[1] == 'B')) && (pcVar12[2] == 'H')) &&
                (pcVar12[3] == '1')) {
          if (puVar36 < (undefined4 *)0x10c) {
            iVar10 = 2;
          }
          else {
            uVar26 = *(uint *)(pcVar12 + 4);
            if (uVar26 < 0x1000001) {
              uVar29 = *(uint *)(pcVar12 + 8);
              if (((ulonglong)uVar26 + 7 >> 3) + (ulonglong)uVar26 * 2 < (ulonglong)uVar29) {
                iVar10 = 3;
                puVar25 = (undefined4 *)0x0;
                puVar22 = (undefined4 *)0x0;
              }
              else {
                iVar16 = 0;
                bVar28 = 0;
                local_b8[0x10] = 0;
                local_b8[0x11] = 0;
                local_b8[0x12] = 0;
                local_b8[0x13] = 0;
                uVar33 = 0;
                local_b8[0x14] = 0;
                local_b8[0x15] = 0;
                local_b8[0x16] = 0;
                local_b8[0x17] = 0;
                local_b8[0x18] = 0;
                local_b8[0x19] = 0;
                local_b8[0x1a] = 0;
                local_b8[0x1b] = 0;
                local_b8[0x1c] = 0;
                local_b8[0x1d] = 0;
                local_b8[0x1e] = 0;
                local_b8[0x1f] = 0;
                local_b8[0] = 0;
                local_b8[1] = 0;
                local_b8[2] = 0;
                local_b8[3] = 0;
                local_b8[4] = 0;
                local_b8[5] = 0;
                local_b8[6] = 0;
                local_b8[7] = 0;
                local_b8[8] = 0;
                local_b8[9] = 0;
                local_b8[10] = 0;
                local_b8[0xb] = 0;
                local_b8[0xc] = 0;
                local_b8[0xd] = 0;
                local_b8[0xe] = 0;
                local_b8[0xf] = 0;
                local_5f8[0] = 0;
                local_5f8[1] = 0;
                local_5f8[2] = 0;
                local_5f8[3] = 0;
                local_5f8[4] = 0;
                local_5f8[5] = 0;
                local_5f8[6] = 0;
                local_5f8[7] = 0;
                local_5f8[8] = 0;
                local_5f8[9] = 0;
                local_5f8[10] = 0;
                local_5f8[0xb] = 0;
                local_5f8[0xc] = 0;
                local_5f8[0xd] = 0;
                local_5f8[0xe] = 0;
                local_5f8[0xf] = 0;
                do {
                  bVar2 = pcVar12[uVar33 + 0xc];
                  if (0xf < bVar2) {
                    iVar10 = 4;
                    puVar25 = (undefined4 *)0x0;
                    puVar22 = (undefined4 *)0x0;
                    goto LAB_140002566;
                  }
                  if (bVar2 != 0) {
                    local_b8[(ulonglong)bVar2 + 0x10] = local_b8[(ulonglong)bVar2 + 0x10] + 1;
                    iVar16 = iVar16 + 1;
                    bVar28 = bVar2;
                  }
                  uVar19 = (int)uVar33 + 1;
                  uVar33 = (ulonglong)uVar19;
                } while ((int)uVar19 < 0x100);
                if (iVar16 == 0) {
                  if (uVar29 == 0) {
                    if (puVar36 == (undefined4 *)0x10c) {
                      _Memory = (void *)0x0;
LAB_140001f82:
                      puVar25 = (undefined4 *)0x0;
                      if ((uVar26 != 0) &&
                         (puVar25 = (undefined4 *)malloc((ulonglong)uVar26),
                         puVar25 == (undefined4 *)0x0)) goto LAB_1400017f1;
                      uVar33 = 0;
                      uVar20 = 0;
                      local_648 = 0;
                      uVar31 = uVar33;
                      if (uVar29 == 0) {
LAB_140002464:
                        bVar38 = (uint)uVar31 == uVar29;
LAB_140002467:
                        if ((bVar38) && ((uint)uVar20 == uVar26)) {
                          free(_Memory);
                          iVar10 = 0;
                          puVar22 = (undefined4 *)(ulonglong)uVar26;
                          goto LAB_140002566;
                        }
                      }
                      else {
                        do {
                          if (local_648 != 0) goto LAB_14000252a;
                          iVar10 = (int)uVar33;
                          uVar31 = (ulonglong)(iVar10 + 1U);
                          if (iVar10 + 1U < uVar29) {
                            bVar28 = *(byte *)(uVar33 + (longlong)_Memory);
                            iVar16 = 0;
                            uVar19 = (uint)uVar20;
                            if ((char)bVar28 < '\0') {
                              iVar16 = 0;
                              if (uVar26 <= uVar19) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar19 + 1);
                              uVar31 = (ulonglong)(iVar10 + 2);
LAB_140002067:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 1;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 0x40) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002106;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002106:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 2;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 0x20) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_1400021a6;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_1400021a6:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 3;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 0x10) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002246;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002246:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 4;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 8) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_1400022e6;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_1400022e6:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              uVar27 = (uint)uVar20;
                              iVar16 = 5;
                              if ((bVar28 & 4) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  iVar16 = 5;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002386;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002386:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 6;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 2) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar2 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002426;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
LAB_140002426:
                              uVar19 = (uint)uVar31;
                              bVar38 = uVar19 == uVar29;
                              if (uVar29 <= uVar19) goto LAB_140002467;
                              iVar16 = 7;
                              uVar27 = (uint)uVar20;
                              if ((bVar28 & 1) == 0) {
                                if (uVar19 + 2 <= uVar29) {
                                  pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                  bVar28 = *(byte *)((ulonglong)(uVar19 + 1) + (longlong)_Memory);
                                  uVar31 = (ulonglong)(uVar19 + 2);
                                  uVar19 = ((bVar28 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                  if ((uVar19 <= uVar27) &&
                                     (uVar35 = (bVar28 >> 4) + 3, uVar35 + uVar27 <= uVar26)) {
                                    uVar27 = 0;
                                    if (uVar35 != 0) {
                                      do {
                                        uVar27 = uVar27 + 1;
                                        *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                             *(undefined1 *)
                                              ((ulonglong)((int)uVar20 - uVar19) + (longlong)puVar25
                                              );
                                        uVar20 = (ulonglong)((int)uVar20 + 1);
                                      } while (uVar27 < uVar35);
                                    }
                                    goto LAB_140002453;
                                  }
                                }
                                goto LAB_14000250b;
                              }
                              if (uVar26 <= uVar27) goto LAB_14000250b;
                              *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                   *(undefined1 *)(uVar31 + (longlong)_Memory);
                              uVar20 = (ulonglong)(uVar27 + 1);
                              uVar31 = (ulonglong)(uVar19 + 1);
                            }
                            else {
                              if (iVar10 + 3U <= uVar29) {
                                pbVar18 = (byte *)(uVar31 + (longlong)_Memory);
                                bVar2 = *(byte *)((ulonglong)(iVar10 + 2) + (longlong)_Memory);
                                uVar31 = (ulonglong)(iVar10 + 3U);
                                uVar27 = ((bVar2 & 0xf) << 8 | (uint)*pbVar18) + 1;
                                if ((uVar27 <= uVar19) &&
                                   (uVar35 = (bVar2 >> 4) + 3, uVar35 + uVar19 <= uVar26)) {
                                  uVar19 = 0;
                                  if (uVar35 != 0) {
                                    do {
                                      uVar19 = uVar19 + 1;
                                      *(undefined1 *)(uVar20 + (longlong)puVar25) =
                                           *(undefined1 *)
                                            ((ulonglong)((int)uVar20 - uVar27) + (longlong)puVar25);
                                      uVar20 = (ulonglong)((int)uVar20 + 1);
                                    } while (uVar19 < uVar35);
                                  }
                                  goto LAB_140002067;
                                }
                              }
LAB_14000250b:
                              local_648 = 1;
                              if (iVar16 == 0) goto LAB_14000251c;
                            }
                          }
                          else {
LAB_14000251c:
                            local_648 = 1;
                          }
LAB_140002453:
                          uVar33 = uVar31;
                        } while ((uint)uVar31 < uVar29);
                        if (local_648 == 0) goto LAB_140002464;
                      }
LAB_14000252a:
                      free(_Memory);
                      free(puVar25);
                      iVar10 = 3;
                      puVar25 = local_640;
                      puVar22 = local_640;
                    }
                    else {
                      iVar10 = 3;
                      puVar25 = (undefined4 *)0x0;
                      puVar22 = (undefined4 *)0x0;
                    }
                  }
                  else {
                    puVar25 = (undefined4 *)0x0;
                    puVar22 = (undefined4 *)0x0;
                  }
                }
                else if (uVar29 == 0) {
                  iVar10 = 4;
                  puVar25 = (undefined4 *)0x0;
                  puVar22 = (undefined4 *)0x0;
                }
                else if (iVar16 == 1) {
                  if (bVar28 == 1) {
LAB_140001daa:
                    uVar19 = 0;
                    uVar27 = 1;
                    iVar10 = 0;
                    do {
                      uVar19 = (uVar19 + local_b8[(ulonglong)uVar27 + 0xf]) * 2;
                      local_5f8[uVar27] = iVar10;
                      local_b8[uVar27] = uVar19;
                      uVar33 = 0;
                      do {
                        if ((byte)pcVar12[uVar33 + 0xc] == uVar27) {
                          lVar21 = (longlong)iVar10;
                          iVar10 = iVar10 + 1;
                          local_5b8[lVar21] = (byte)uVar33;
                        }
                        uVar35 = (int)uVar33 + 1;
                        uVar33 = (ulonglong)uVar35;
                      } while ((int)uVar35 < 0x100);
                      uVar27 = uVar27 + 1;
                    } while ((int)uVar27 < 0x10);
                    _Memory = malloc((ulonglong)uVar29);
                    if (_Memory == (void *)0x0) {
                      iVar10 = 5;
                      puVar25 = local_640;
                      puVar22 = local_640;
                      local_630 = pcVar12;
                    }
                    else {
                      local_620 = pcVar12 + 0x10c;
                      uVar33 = 0;
                      puVar22 = (undefined4 *)0x0;
                      iVar10 = 0;
                      if (uVar29 != 0) {
                        do {
                          uVar19 = 0;
                          iVar32 = 1;
                          iVar16 = iVar10;
                          while( true ) {
                            if (puVar36 + -0x43 <= puVar22) {
                              free(_Memory);
                              iVar10 = 2;
                              puVar25 = local_640;
                              puVar22 = local_640;
                              goto LAB_140002566;
                            }
                            pbVar18 = (byte *)((longlong)puVar22 + (longlong)local_620);
                            puVar25 = (undefined4 *)((longlong)puVar22 + 1);
                            if (iVar16 != 7) {
                              puVar25 = puVar22;
                            }
                            puVar22 = puVar25;
                            iVar10 = 0;
                            if (iVar16 != 7) {
                              iVar10 = iVar16 + 1;
                            }
                            uVar19 = *pbVar18 >> (7U - (char)iVar16 & 0x1f) & 1 | uVar19 * 2;
                            if (((0 < (int)local_b8[(longlong)iVar32 + 0x10]) &&
                                (uVar27 = local_b8[iVar32], (int)uVar27 <= (int)uVar19)) &&
                               ((int)(uVar19 - uVar27) < (int)local_b8[(longlong)iVar32 + 0x10]))
                            break;
                            iVar32 = iVar32 + 1;
                            iVar16 = iVar10;
                            if (0xf < iVar32) {
                              free(_Memory);
                              iVar10 = 4;
                              puVar25 = local_640;
                              puVar22 = local_640;
                              goto LAB_140002566;
                            }
                          }
                          *(byte *)(uVar33 + (longlong)_Memory) =
                               local_5b8[(int)((local_5f8[iVar32] - uVar27) + uVar19)];
                          uVar19 = (int)uVar33 + 1;
                          uVar33 = (ulonglong)uVar19;
                        } while (uVar19 < uVar29);
                      }
                      if ((undefined4 *)((ulonglong)(iVar10 != 0) + (longlong)puVar22) ==
                          puVar36 + -0x43) goto LAB_140001f82;
                      free(_Memory);
                      iVar10 = 3;
                      puVar25 = local_640;
                      puVar22 = local_640;
                    }
                  }
                  else {
                    iVar10 = 4;
                    puVar25 = (undefined4 *)0x0;
                    puVar22 = (undefined4 *)0x0;
                  }
                }
                else {
                  if (DAT_140005050 < 5) {
                    iVar10 = 0;
                    iVar16 = 1;
                  }
                  else {
                    auVar3._4_4_ = local_b8[0x1a];
                    auVar3._0_4_ = local_b8[0x19];
                    auVar3._8_4_ = local_b8[0x1b];
                    auVar3._12_4_ = local_b8[0x1c];
                    iVar16 = 0xd;
                    auVar3 = vpsllvd_avx2(auVar3,_DAT_1400042b0);
                    auVar4._4_4_ = local_b8[0x16];
                    auVar4._0_4_ = local_b8[0x15];
                    auVar4._8_4_ = local_b8[0x17];
                    auVar4._12_4_ = local_b8[0x18];
                    auVar4 = vpsllvd_avx2(auVar4,_DAT_1400042c0);
                    auVar5._4_4_ = local_b8[0x12];
                    auVar5._0_4_ = local_b8[0x11];
                    auVar5._8_4_ = local_b8[0x13];
                    auVar5._12_4_ = local_b8[0x14];
                    auVar5 = vpsllvd_avx2(auVar5,_DAT_1400042d0);
                    iVar10 = auVar3._0_4_ + auVar4._0_4_ + auVar5._0_4_ +
                             auVar3._8_4_ + auVar4._8_4_ + auVar5._8_4_ +
                             auVar3._4_4_ + auVar4._4_4_ + auVar5._4_4_ +
                             auVar3._12_4_ + auVar4._12_4_ + auVar5._12_4_;
                  }
                  iVar32 = 0;
                  iVar34 = 0;
                  do {
                    cVar1 = (char)iVar16;
                    iVar32 = iVar32 + (local_b8[(longlong)iVar16 + 0x10] << (0xfU - cVar1 & 0x1f));
                    lVar21 = (longlong)iVar16;
                    iVar16 = iVar16 + 2;
                    iVar34 = iVar34 + (local_b8[lVar21 + 0x11] << (0xeU - cVar1 & 0x1f));
                  } while (iVar16 < 0xf);
                  if (iVar16 < 0x10) {
                    iVar10 = iVar10 + (local_b8[(longlong)iVar16 + 0x10] <<
                                      (0xfU - (char)iVar16 & 0x1f));
                  }
                  if (iVar34 + iVar32 + iVar10 < 0x8001) goto LAB_140001daa;
                  iVar10 = 4;
                  puVar25 = (undefined4 *)0x0;
                  puVar22 = (undefined4 *)0x0;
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
LAB_140002566:
      free(local_630);
      if (iVar10 == 0) {
        if (puVar22 != (undefined4 *)0x0) {
          pFVar11 = (FILE *)__acrt_iob_func(1);
          fwrite(puVar25,1,(size_t)puVar22,pFVar11);
        }
        free(puVar25);
      }
      else {
        if (iVar10 == 1) {
          pcVar37 = "ERR magic";
        }
        else {
          if (iVar10 != 2) {
            if (iVar10 == 3) {
              local_628 = 3;
              puts("ERR len");
            }
            else if (iVar10 == 4) {
              local_628 = 4;
              puts("ERR code");
            }
            else if (iVar10 == 5) {
              local_628 = 3;
              puts("ERR mem");
            }
            else {
              puts("ERR code");
            }
            goto LAB_140001541;
          }
          pcVar37 = "ERR trunc";
        }
        local_628 = 2;
        puts(pcVar37);
      }
      goto LAB_140001541;
    }
  }
LAB_140001563:
  puts("ERR mem");
LAB_140001541:
  FUN_140002690(local_38 ^ (ulonglong)auStack_668);
  return;
}

