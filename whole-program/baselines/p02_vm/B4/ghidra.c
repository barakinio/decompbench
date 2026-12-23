// ---- 0x140001070 FUN_140001070 (size=173) ----

void * FUN_140001070(size_t *param_1)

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

// ---- 0x140001120 FUN_140001120 (size=3453) ----

void FUN_140001120(int param_1,longlong param_2)

{
  ulonglong *puVar1;
  ushort *puVar2;
  byte bVar3;
  code *pcVar4;
  ushort uVar5;
  byte *pbVar6;
  byte bVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  FILE *pFVar12;
  void *pvVar13;
  size_t sVar14;
  byte *pbVar15;
  ulonglong uVar16;
  ulonglong uVar18;
  ulonglong uVar19;
  byte *pbVar20;
  longlong lVar21;
  undefined2 uVar22;
  longlong lVar23;
  byte *pbVar24;
  ulonglong uVar25;
  undefined8 uVar26;
  uint uVar27;
  undefined1 uVar28;
  bool bVar30;
  undefined1 auStack_db8 [36];
  uint local_d94;
  void *local_d90;
  int local_d88;
  int local_d84;
  size_t local_d80;
  void *local_d78;
  ulonglong local_d70;
  ulonglong local_d68 [16];
  uint auStack_ce8 [64];
  byte *local_be8 [2];
  ulonglong local_bd8 [3];
  uint auStack_bc0 [666];
  byte local_158 [256];
  ulonglong local_58;
  ulonglong uVar17;
  undefined1 uVar29;
  
  local_58 = DAT_140005000 ^ (ulonglong)auStack_db8;
  pFVar12 = (FILE *)__acrt_iob_func(0);
  iVar8 = _fileno(pFVar12);
  _setmode(iVar8,0x8000);
  pFVar12 = (FILE *)__acrt_iob_func(1);
  iVar8 = _fileno(pFVar12);
  _setmode(iVar8,0x8000);
  if (param_1 != 2) {
LAB_140001e62:
    puts("ERR usage");
    goto LAB_140001e74;
  }
  uVar25 = 0;
  uVar19 = uVar25;
  do {
    uVar18 = uVar19 + 1;
    uVar16 = uVar25;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar19) != (&DAT_140003538)[uVar19])
    goto LAB_1400018e0;
    uVar19 = uVar18;
  } while (uVar18 != 4);
  local_d80 = 0;
  pvVar13 = FUN_140001070(&local_d80);
  local_d90 = pvVar13;
  if (pvVar13 != (void *)0x0) {
    local_d78 = malloc(0x10000);
    if (local_d78 != (void *)0x0) {
      iVar8 = 0;
      local_d70 = local_d80;
      local_d88 = 0;
      local_d84 = 0;
      uVar25 = local_d80;
      do {
        uVar19 = 0;
        iVar9 = 0;
        local_d94 = 0;
        iVar10 = local_d84;
        if (uVar25 != 0) {
          do {
            local_d80 = CONCAT44(local_d80._4_4_,iVar9 + 1);
            uVar16 = 0;
            for (uVar18 = uVar19; (uVar18 < uVar25 && (*(byte *)((longlong)pvVar13 + uVar18) != 10))
                ; uVar18 = uVar18 + 1) {
              if (0xff < uVar16 + 1) goto LAB_140001536;
              local_158[uVar16] = *(byte *)((longlong)pvVar13 + uVar18);
              uVar16 = uVar16 + 1;
            }
            uVar19 = uVar18 + 1;
            if (uVar25 <= uVar18) {
              uVar19 = uVar18;
            }
            if (0xff < uVar16) {
LAB_140001e97:
              FUN_140001f88();
              pcVar4 = (code *)swi(3);
              (*pcVar4)();
              return;
            }
            uVar18 = 0;
            local_158[uVar16] = 0;
            if (uVar16 != 0) {
              do {
                if ((local_158[uVar18] == 0x3b) || (local_158[uVar18] == 0x23)) {
                  if (0xff < uVar18) goto LAB_140001e97;
                  local_158[uVar18] = 0;
                  break;
                }
                uVar18 = uVar18 + 1;
              } while (uVar18 < uVar16);
            }
            pbVar20 = local_158;
            while ((*pbVar20 < 0x21 &&
                   ((0x100002600U >> ((longlong)(char)*pbVar20 & 0x3fU) & 1) != 0))) {
              pbVar20 = pbVar20 + 1;
            }
            sVar14 = strlen((char *)pbVar20);
            pbVar15 = pbVar20 + sVar14;
            while (pbVar24 = pbVar15, pbVar20 < pbVar24) {
              if ((0x20 < pbVar24[-1]) ||
                 (pbVar15 = pbVar24 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar24 = 0;
            if (*pbVar20 != 0) {
              pbVar15 = (byte *)strchr((char *)pbVar20,0x3a);
              if (pbVar15 == (byte *)0x0) {
LAB_140001487:
                bVar7 = *pbVar20;
                pbVar15 = pbVar20;
                while (((bVar7 != 0 && (bVar7 != 0x20)) && (bVar7 != 9))) {
                  pbVar24 = pbVar15 + 1;
                  pbVar15 = pbVar15 + 1;
                  bVar7 = *pbVar24;
                }
                if (*pbVar15 == 0) {
                  bVar7 = 0;
                }
                else {
                  *pbVar15 = 0;
                  do {
                    pbVar15 = pbVar15 + 1;
                    if (0x20 < *pbVar15) break;
                  } while ((0x100002600U >> ((longlong)(char)*pbVar15 & 0x3fU) & 1) != 0);
                  sVar14 = strlen((char *)pbVar15);
                  pbVar24 = pbVar15 + sVar14;
                  while (pbVar6 = pbVar24, pbVar15 < pbVar6) {
                    if ((0x20 < pbVar6[-1]) ||
                       (pbVar24 = pbVar6 + -1,
                       (0x100002600U >> ((longlong)(char)pbVar6[-1] & 0x3fU) & 1) == 0)) break;
                  }
                  *pbVar6 = 0;
                  bVar7 = *pbVar15;
                }
                pbVar24 = (byte *)0x0;
                if (bVar7 != 0) {
                  pbVar24 = pbVar15;
                }
                iVar8 = 0;
                while( true ) {
                  lVar23 = (longlong)iVar8;
                  iVar10 = strcmp((char *)pbVar20,(&PTR_DAT_140003350)[lVar23 * 2]);
                  pvVar13 = local_d90;
                  if (iVar10 == 0) break;
                  iVar8 = iVar8 + 1;
                  if (0x1d < iVar8) goto LAB_140001536;
                }
                if (iVar8 < 0) goto LAB_140001536;
                iVar8 = (&DAT_14000335c)[lVar23 * 4];
                uVar16 = 0;
                uVar11 = 0;
                uVar22 = 0;
                if (iVar8 == 0) {
                  if (pbVar24 == (byte *)0x0) {
                    uVar25 = 1;
LAB_14000171c:
                    pvVar13 = local_d90;
                    if (local_d84 == 1) {
                      uVar18 = (ulonglong)local_d94;
                      if (0x10000 < uVar18 + uVar25) {
                        uVar26 = 1;
                        goto LAB_14000153b;
                      }
                      *(undefined1 *)(uVar18 + (longlong)local_d78) =
                           *(undefined1 *)(&DAT_140003358 + lVar23 * 4);
                      uVar11 = local_d94 + 1;
                      uVar17 = (ulonglong)uVar11;
                      uVar28 = (undefined1)uVar16;
                      uVar29 = (undefined1)(uVar16 >> 8);
                      if ((&DAT_140003358)[lVar23 * 4] == 1) {
                        if (uVar25 != 2) {
                          *(undefined1 *)(uVar18 + (longlong)local_d78) = 2;
                          *(undefined1 *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) = uVar29
                          ;
                        }
                        *(undefined1 *)(uVar17 + (longlong)local_d78) = uVar28;
                      }
                      else if ((&DAT_140003358)[lVar23 * 4] == 2) {
                        *(undefined1 *)(uVar17 + (longlong)local_d78) = uVar28;
                        *(undefined1 *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) = uVar29;
                      }
                      else if (iVar8 == 1) {
                        *(undefined1 *)(uVar17 + (longlong)local_d78) = uVar28;
                      }
                      else if (iVar8 == 2) {
                        *(undefined1 *)((ulonglong)uVar11 + (longlong)local_d78) = uVar28;
                        *(undefined1 *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) = uVar29;
                      }
                      else {
                        *(char *)((ulonglong)uVar11 + (longlong)local_d78) = (char)uVar22;
                        *(char *)((ulonglong)(local_d94 + 2) + (longlong)local_d78) =
                             (char)((ushort)uVar22 >> 8);
                      }
                    }
                    local_d94 = local_d94 + (int)uVar25;
                    iVar8 = local_d88;
                    iVar10 = local_d84;
                    if (local_d94 < 0x10000) goto LAB_140001814;
                  }
                  goto LAB_140001536;
                }
                if (1 < iVar8 - 1U) {
                  if (((pbVar24 != (byte *)0x0) && (*pbVar24 != 0)) &&
                     ((iVar10 = isalpha((uint)*pbVar24), iVar10 != 0 ||
                      (pvVar13 = local_d90, *pbVar24 == 0x5f)))) {
                    lVar21 = 1;
                    bVar7 = pbVar24[1];
                    while (bVar7 != 0) {
                      iVar10 = isalnum((uint)pbVar24[lVar21]);
                      if ((iVar10 == 0) && (pvVar13 = local_d90, pbVar24[lVar21] != 0x5f))
                      goto LAB_140001536;
                      lVar21 = lVar21 + 1;
                      bVar7 = pbVar24[lVar21];
                    }
                    if (local_d84 != 1) {
LAB_14000164d:
                      uVar22 = (undefined2)uVar11;
                      uVar25 = 3;
                      goto LAB_14000171c;
                    }
                    iVar10 = 0;
                    pvVar13 = local_d90;
                    if (0 < local_d88) {
                      while( true ) {
                        iVar9 = strcmp((char *)((longlong)local_bd8 + (longlong)iVar10 * 0x1c),
                                       (char *)pbVar24);
                        pvVar13 = local_d90;
                        if (iVar9 == 0) break;
                        iVar10 = iVar10 + 1;
                        if (local_d88 <= iVar10) goto LAB_140001536;
                      }
                      uVar11 = auStack_bc0[(longlong)iVar10 * 7];
                      if (uVar11 < 0x10000) goto LAB_14000164d;
                    }
                  }
                  goto LAB_140001536;
                }
                if (pbVar24 != (byte *)0x0) {
                  local_be8[0] = (byte *)0x0;
                  if ((0x2d < *pbVar24) ||
                     ((0x280000000001U >> ((longlong)(char)*pbVar24 & 0x3fU) & 1) == 0)) {
                    uVar25 = 0;
                    uVar16 = strtoull(pbVar24,local_be8);
                    if ((local_be8[0] != pbVar24) && (*local_be8[0] == 0)) {
                      uVar18 = 0xffff;
                      iVar10 = (&DAT_140003358)[lVar23 * 4];
                      if ((1 < iVar10 - 1U) && (uVar18 = 0xffff, iVar8 == 1)) {
                        uVar18 = 0xf;
                      }
                      pvVar13 = local_d90;
                      if (uVar16 <= uVar18) {
                        if (iVar10 == 1) {
                          bVar30 = 0xff < uVar16;
                        }
                        else {
                          if (iVar10 == 2) {
                            uVar25 = 3;
                            goto LAB_14000171c;
                          }
                          bVar30 = iVar8 != 1;
                        }
                        uVar25 = (ulonglong)bVar30 + 2;
                        goto LAB_14000171c;
                      }
                      goto LAB_140001536;
                    }
                  }
                }
                uVar26 = 0;
                pvVar13 = local_d90;
              }
              else {
                *pbVar15 = 0;
                pvVar13 = local_d90;
                if ((*pbVar20 != 0) &&
                   ((iVar9 = isalpha((uint)*pbVar20), iVar9 != 0 ||
                    (pvVar13 = local_d90, *pbVar20 == 0x5f)))) {
                  lVar23 = 1;
                  bVar7 = pbVar20[1];
                  while (bVar7 != 0) {
                    iVar9 = isalnum((uint)pbVar20[lVar23]);
                    if ((iVar9 == 0) && (pvVar13 = local_d90, pbVar20[lVar23] != 0x5f))
                    goto LAB_140001536;
                    lVar23 = lVar23 + 1;
                    bVar7 = pbVar20[lVar23];
                  }
                  sVar14 = strlen((char *)pbVar20);
                  pvVar13 = local_d90;
                  if (sVar14 < 0x18) {
                    if (iVar10 == 0) {
                      if (0x5f < iVar8) goto LAB_140001536;
                      strcpy((char *)((longlong)local_bd8 + (longlong)iVar8 * 0x1c),(char *)pbVar20)
                      ;
                      local_d88 = iVar8 + 1;
                      auStack_bc0[(longlong)iVar8 * 7] = local_d94;
                      iVar8 = local_d88;
                    }
                    do {
                      pbVar20 = pbVar15 + 1;
                      if (0x20 < *pbVar20) break;
                      pbVar15 = pbVar20;
                    } while ((0x100002600U >> ((longlong)(char)*pbVar20 & 0x3fU) & 1) != 0);
                    sVar14 = strlen((char *)pbVar20);
                    pbVar15 = pbVar20 + sVar14;
                    while (pbVar24 = pbVar15, pbVar20 < pbVar24) {
                      if ((0x20 < pbVar24[-1]) ||
                         (pbVar15 = pbVar24 + -1,
                         (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
                    }
                    *pbVar24 = 0;
                    pvVar13 = local_d90;
                    if (*pbVar20 == 0) goto LAB_140001814;
                    goto LAB_140001487;
                  }
                }
LAB_140001536:
                uVar26 = 0;
              }
LAB_14000153b:
              sVar14 = 0;
              if ((int)local_d80 == 0) {
                if ((int)uVar26 == 0) goto LAB_14000183b;
                puts("ERR big");
              }
              else if ((int)uVar26 == 0) {
                FUN_140001010("ERR asm %d\n",local_d80 & 0xffffffff,uVar25,uVar26);
              }
              else {
                puts("ERR big");
              }
              free(pvVar13);
              free(local_d78);
              goto LAB_140001e74;
            }
LAB_140001814:
            uVar25 = local_d70;
            iVar9 = (int)local_d80;
          } while (uVar19 < local_d70);
        }
        local_d84 = iVar10 + 1;
      } while (local_d84 < 2);
      sVar14 = (size_t)local_d94;
LAB_14000183b:
      pFVar12 = (FILE *)__acrt_iob_func(1);
      fwrite(local_d78,1,sVar14,pFVar12);
      free(pvVar13);
      free(local_d78);
      goto LAB_140001e74;
    }
    free(pvVar13);
  }
  goto LAB_140001201;
  while (uVar16 = uVar19, uVar19 != 4) {
LAB_1400018e0:
    uVar19 = uVar16 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar16) != (&DAT_14000355c)[uVar16])
    goto LAB_140001e62;
  }
  local_be8[0] = (byte *)0x0;
  pvVar13 = FUN_140001070((size_t *)local_be8);
  pbVar20 = local_be8[0];
  if (pvVar13 != (void *)0x0) {
    uVar19 = 0;
    uVar16 = 0;
    pbVar15 = (byte *)0x0;
    local_d68[0] = 0;
    local_d68[1] = 0;
    local_d68[2] = 0;
    local_d68[3] = 0;
    local_d68[4] = 0;
    local_d68[5] = 0;
    local_d68[6] = 0;
    local_d68[7] = 0;
    local_d68[8] = 0;
    local_d68[9] = 0;
    local_d68[10] = 0;
    local_d68[0xb] = 0;
    local_d68[0xc] = 0;
    local_d68[0xd] = 0;
    local_d68[0xe] = 0;
    local_d68[0xf] = 0;
    if (local_be8[0] != (byte *)0x0) {
      do {
        bVar7 = pbVar15[(longlong)pvVar13];
        if (0x1d < bVar7) {
          free(pvVar13);
          puts("ERR op");
          goto LAB_140001e74;
        }
        pbVar24 = pbVar15 + 1;
        uVar11 = (uint)uVar19;
        uVar27 = (uint)uVar16;
        switch(bVar7) {
        case 0:
          free(pvVar13);
          goto LAB_140001e74;
        case 1:
          if (pbVar20 < pbVar15 + 2) goto LAB_140001ba3;
          if (0xff < uVar11) {
LAB_140001e17:
            free(pvVar13);
            puts("ERR stack");
            goto LAB_140001e74;
          }
          local_bd8[uVar19] = (ulonglong)pbVar24[(longlong)pvVar13];
          uVar19 = (ulonglong)(uVar11 + 1);
          pbVar24 = pbVar15 + 2;
          break;
        case 2:
          if (pbVar20 < pbVar15 + 3) goto LAB_140001ba3;
          if (0xff < uVar11) goto LAB_140001e17;
          local_bd8[uVar19] = (ulonglong)*(ushort *)(pbVar24 + (longlong)pvVar13);
          uVar19 = (ulonglong)(uVar11 + 1);
          pbVar24 = pbVar15 + 3;
          break;
        case 3:
          if (0xfe < uVar11 - 1) goto LAB_140001e17;
          local_bd8[uVar19] = local_bd8[uVar11 - 1];
          uVar19 = (ulonglong)(uVar11 + 1);
          break;
        case 4:
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          break;
        default:
          if (uVar11 < 2) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          uVar25 = local_bd8[uVar19];
          uVar18 = local_bd8[uVar11 - 2];
          puVar1 = local_bd8 + (uVar11 - 2);
          switch(bVar7) {
          case 5:
            *puVar1 = uVar18 + uVar25;
            break;
          case 6:
            *puVar1 = uVar18 - uVar25;
            break;
          case 7:
            *puVar1 = uVar18 * uVar25;
            break;
          case 8:
            if (uVar25 == 0) {
LAB_140001db7:
              free(pvVar13);
              puts("ERR div");
              goto LAB_140001e74;
            }
            *puVar1 = uVar18 / uVar25;
            break;
          case 9:
            if (uVar25 == 0) goto LAB_140001db7;
            *puVar1 = uVar18 % uVar25;
            break;
          default:
            *puVar1 = (ulonglong)(uVar18 == uVar25);
            break;
          case 0xb:
            *puVar1 = uVar18 & uVar25;
            break;
          case 0xc:
            *puVar1 = uVar18 | uVar25;
            break;
          case 0xd:
            *puVar1 = uVar18 ^ uVar25;
            break;
          case 0xe:
            if (uVar25 < 0x40) {
              *puVar1 = uVar18 << ((byte)uVar25 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0xf:
            if (uVar25 < 0x40) {
              *puVar1 = uVar18 >> ((byte)uVar25 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0x11:
            *puVar1 = (ulonglong)(uVar18 < uVar25);
          }
          break;
        case 10:
          if (uVar11 == 0) goto LAB_140001e17;
          local_bd8[uVar11 - 1] = -local_bd8[uVar11 - 1];
          break;
        case 0x10:
          if (uVar11 == 0) goto LAB_140001e17;
          local_bd8[uVar11 - 1] = ~local_bd8[uVar11 - 1];
          break;
        case 0x13:
          if (pbVar15 + 3 <= pbVar20) {
            uVar5 = CONCAT11((pbVar15 + 2)[(longlong)pvVar13],pbVar24[(longlong)pvVar13]);
            goto joined_r0x000140001c12;
          }
          goto LAB_140001ba3;
        case 0x14:
        case 0x15:
          if (pbVar20 < pbVar15 + 3) goto LAB_140001ba3;
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          puVar2 = (ushort *)(pbVar24 + (longlong)pvVar13);
          if (bVar7 == 0x14) {
            bVar30 = local_bd8[uVar19] == 0;
          }
          else {
            bVar30 = local_bd8[uVar19] != 0;
          }
          pbVar24 = pbVar15 + 3;
          if (!bVar30) break;
          uVar5 = *puVar2;
joined_r0x000140001c12:
          pbVar24 = (byte *)(ulonglong)uVar5;
          if (pbVar20 < (byte *)(ulonglong)uVar5) goto LAB_140001ba3;
          break;
        case 0x16:
          if (pbVar20 < pbVar15 + 2) goto LAB_140001ba3;
          if (0xf < pbVar24[(longlong)pvVar13]) {
LAB_140001dd9:
            free(pvVar13);
            puts("ERR local");
            goto LAB_140001e74;
          }
          if (0xff < uVar11) goto LAB_140001e17;
          local_bd8[uVar19] = local_d68[pbVar24[(longlong)pvVar13]];
          uVar19 = (ulonglong)(uVar11 + 1);
          pbVar24 = pbVar15 + 2;
          break;
        case 0x17:
          if (pbVar20 < pbVar15 + 2) goto LAB_140001ba3;
          if (0xf < pbVar24[(longlong)pvVar13]) goto LAB_140001dd9;
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          local_d68[pbVar24[(longlong)pvVar13]] = local_bd8[uVar19];
          pbVar24 = pbVar15 + 2;
          break;
        case 0x18:
          if (uVar11 == 0) goto LAB_140001e17;
          uVar19 = (ulonglong)(uVar11 - 1);
          FUN_140001010("%llu\n",local_bd8[uVar19],pbVar24,uVar25);
          break;
        case 0x19:
          if ((pbVar20 < pbVar15 + 3) ||
             (bVar7 = (pbVar15 + 2)[(longlong)pvVar13], bVar3 = pbVar24[(longlong)pvVar13],
             pbVar20 < (byte *)(ulonglong)CONCAT11(bVar7,bVar3))) goto LAB_140001ba3;
          if (0x3f < uVar27) {
LAB_140001df8:
            free(pvVar13);
            puts("ERR call");
            goto LAB_140001e74;
          }
          auStack_ce8[uVar16] = (int)pbVar15 + 3;
          uVar16 = (ulonglong)(uVar27 + 1);
          pbVar24 = (byte *)(ulonglong)CONCAT11(bVar7,bVar3);
          break;
        case 0x1a:
          if (uVar27 == 0) goto LAB_140001df8;
          uVar16 = (ulonglong)(uVar27 - 1);
          pbVar24 = (byte *)(ulonglong)auStack_ce8[uVar16];
          break;
        case 0x1b:
          if (uVar11 < 2) goto LAB_140001e17;
          uVar18 = local_bd8[uVar11 - 1];
          local_bd8[uVar11 - 1] = local_bd8[uVar11 - 2];
          local_bd8[uVar11 - 2] = uVar18;
          break;
        case 0x1c:
          if (0xfd < uVar11 - 2) goto LAB_140001e17;
          local_bd8[uVar19] = local_bd8[uVar11 - 2];
          uVar19 = (ulonglong)(uVar11 + 1);
          break;
        case 0x1d:
          if (uVar11 < 3) goto LAB_140001e17;
          uVar25 = local_bd8[uVar11 - 3];
          local_bd8[uVar11 - 3] = local_bd8[uVar11 - 2];
          local_bd8[uVar11 - 2] = local_bd8[uVar11 - 1];
          local_bd8[uVar11 - 1] = uVar25;
        }
        pbVar15 = pbVar24;
      } while (pbVar24 < pbVar20);
    }
LAB_140001ba3:
    free(pvVar13);
    puts("ERR ip");
    goto LAB_140001e74;
  }
LAB_140001201:
  puts("ERR mem");
LAB_140001e74:
  FUN_140001f60(local_58 ^ (ulonglong)auStack_db8);
  return;
}

