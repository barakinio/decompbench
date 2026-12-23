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

// ---- 0x140001120 FUN_140001120 (size=3397) ----

undefined8 FUN_140001120(int param_1,longlong param_2)

{
  ulonglong *puVar1;
  ushort *puVar2;
  byte bVar3;
  ushort uVar4;
  byte *pbVar5;
  byte bVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  FILE *pFVar12;
  void *pvVar13;
  void *_Str;
  byte *pbVar14;
  ulonglong uVar15;
  size_t sVar16;
  byte *pbVar17;
  ulonglong uVar18;
  ulonglong uVar20;
  longlong lVar21;
  undefined2 uVar22;
  longlong lVar23;
  byte *pbVar24;
  byte *pbVar25;
  undefined8 uVar26;
  byte *pbVar27;
  undefined1 uVar28;
  bool bVar30;
  byte *local_res18;
  int local_res20;
  int local_d60;
  byte *local_d50;
  byte *local_d48;
  ulonglong local_d38 [16];
  byte local_cb8 [256];
  ulonglong local_bb8 [3];
  uint auStack_ba0 [666];
  uint auStack_138 [64];
  ulonglong uVar19;
  undefined1 uVar29;
  
  pFVar12 = (FILE *)__acrt_iob_func(0);
  iVar7 = _fileno(pFVar12);
  _setmode(iVar7,0x8000);
  pFVar12 = (FILE *)__acrt_iob_func(1);
  iVar7 = _fileno(pFVar12);
  _setmode(iVar7,0x8000);
  if (param_1 != 2) {
LAB_140001e38:
    puts("ERR usage");
    return 2;
  }
  uVar18 = 0;
  uVar15 = uVar18;
  do {
    uVar20 = uVar15 + 1;
    uVar19 = uVar18;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar15) != (&DAT_140003508)[uVar15])
    goto LAB_1400018b1;
    uVar15 = uVar20;
  } while (uVar20 != 4);
  local_res18 = (byte *)0x0;
  pvVar13 = FUN_140001070((size_t *)&local_res18);
  if (pvVar13 != (void *)0x0) {
    _Str = malloc(0x10000);
    if (_Str != (void *)0x0) {
      iVar7 = 0;
      local_d48 = local_res18;
      local_res20 = 0;
      local_d60 = 0;
      pbVar25 = local_res18;
      do {
        uVar11 = 0;
        pbVar14 = (byte *)0x0;
        uVar8 = 0;
        local_res18 = (byte *)((ulonglong)local_res18 & 0xffffffff00000000);
        if (pbVar25 != (byte *)0x0) {
          do {
            uVar8 = uVar8 + 1;
            uVar18 = 0;
            for (pbVar27 = pbVar14;
                (pbVar27 < pbVar25 && (*(byte *)((longlong)pvVar13 + (longlong)pbVar27) != 10));
                pbVar27 = pbVar27 + 1) {
              if (0xff < uVar18 + 1) goto LAB_140001506;
              local_cb8[uVar18] = *(byte *)((longlong)pvVar13 + (longlong)pbVar27);
              uVar18 = uVar18 + 1;
            }
            local_cb8[uVar18] = 0;
            pbVar14 = pbVar27 + 1;
            if (pbVar25 <= pbVar27) {
              pbVar14 = pbVar27;
            }
            uVar15 = 0;
            if (uVar18 != 0) {
              do {
                pbVar25 = local_cb8;
                if ((pbVar25[uVar15] == 0x3b) || (pbVar25[uVar15] == 0x23)) {
                  pbVar25[uVar15] = 0;
                  break;
                }
                uVar15 = uVar15 + 1;
              } while (uVar15 < uVar18);
            }
            pbVar27 = local_cb8;
            while ((*pbVar27 < 0x21 &&
                   ((0x100002600U >> ((longlong)(char)*pbVar27 & 0x3fU) & 1) != 0))) {
              pbVar27 = pbVar27 + 1;
            }
            sVar16 = strlen((char *)pbVar27);
            pbVar17 = pbVar27 + sVar16;
            while (pbVar24 = pbVar17, pbVar27 < pbVar24) {
              if ((0x20 < pbVar24[-1]) ||
                 (pbVar17 = pbVar24 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar24 = 0;
            if (*pbVar27 != 0) {
              pbVar17 = (byte *)strchr((char *)pbVar27,0x3a);
              if (pbVar17 == (byte *)0x0) {
LAB_140001457:
                bVar6 = *pbVar27;
                pbVar17 = pbVar27;
                while (((bVar6 != 0 && (bVar6 != 0x20)) && (bVar6 != 9))) {
                  pbVar24 = pbVar17 + 1;
                  pbVar17 = pbVar17 + 1;
                  bVar6 = *pbVar24;
                }
                if (*pbVar17 == 0) {
                  bVar6 = 0;
                }
                else {
                  *pbVar17 = 0;
                  do {
                    pbVar17 = pbVar17 + 1;
                    if (0x20 < *pbVar17) break;
                  } while ((0x100002600U >> ((longlong)(char)*pbVar17 & 0x3fU) & 1) != 0);
                  sVar16 = strlen((char *)pbVar17);
                  pbVar24 = pbVar17 + sVar16;
                  while (pbVar5 = pbVar24, pbVar17 < pbVar5) {
                    if ((0x20 < pbVar5[-1]) ||
                       (pbVar24 = pbVar5 + -1,
                       (0x100002600U >> ((longlong)(char)pbVar5[-1] & 0x3fU) & 1) == 0)) break;
                  }
                  *pbVar5 = 0;
                  bVar6 = *pbVar17;
                }
                pbVar24 = (byte *)0x0;
                if (bVar6 != 0) {
                  pbVar24 = pbVar17;
                }
                iVar7 = 0;
                while( true ) {
                  lVar23 = (longlong)iVar7;
                  iVar9 = strcmp((char *)pbVar27,(&PTR_DAT_140003320)[lVar23 * 2]);
                  if (iVar9 == 0) break;
                  iVar7 = iVar7 + 1;
                  if (0x1d < iVar7) goto LAB_140001506;
                }
                if (iVar7 < 0) goto LAB_140001506;
                iVar7 = (&DAT_14000332c)[lVar23 * 4];
                uVar18 = 0;
                uVar11 = 0;
                uVar22 = 0;
                if (iVar7 == 0) {
                  if (pbVar24 == (byte *)0x0) {
                    pbVar25 = (byte *)0x1;
LAB_1400016e8:
                    if (local_d60 == 1) {
                      uVar15 = (ulonglong)local_res18 & 0xffffffff;
                      if ((byte *)0x10000 < pbVar25 + uVar15) {
                        uVar26 = 1;
                        goto LAB_14000150b;
                      }
                      *(undefined1 *)(uVar15 + (longlong)_Str) =
                           *(undefined1 *)(&DAT_140003328 + lVar23 * 4);
                      uVar11 = (uint)local_res18 + 1;
                      uVar19 = (ulonglong)uVar11;
                      uVar28 = (undefined1)uVar18;
                      uVar29 = (undefined1)(uVar18 >> 8);
                      if ((&DAT_140003328)[lVar23 * 4] == 1) {
                        if (pbVar25 != (byte *)0x2) {
                          *(undefined1 *)(uVar15 + (longlong)_Str) = 2;
                          *(undefined1 *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                               uVar29;
                        }
                        *(undefined1 *)(uVar19 + (longlong)_Str) = uVar28;
                      }
                      else if ((&DAT_140003328)[lVar23 * 4] == 2) {
                        *(undefined1 *)(uVar19 + (longlong)_Str) = uVar28;
                        *(undefined1 *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                             uVar29;
                      }
                      else if (iVar7 == 1) {
                        *(undefined1 *)((longlong)_Str + uVar19) = uVar28;
                      }
                      else if (iVar7 == 2) {
                        *(undefined1 *)((longlong)_Str + (ulonglong)uVar11) = uVar28;
                        *(undefined1 *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                             uVar29;
                      }
                      else {
                        *(char *)((longlong)_Str + (ulonglong)uVar11) = (char)uVar22;
                        *(char *)((ulonglong)((uint)local_res18 + 2) + (longlong)_Str) =
                             (char)((ushort)uVar22 >> 8);
                      }
                    }
                    uVar11 = (uint)local_res18 + (int)pbVar25;
                    local_res18 = (byte *)CONCAT44(local_res18._4_4_,uVar11);
                    iVar7 = local_res20;
                    if (uVar11 < 0x10000) goto LAB_1400017ea;
                  }
                  goto LAB_140001506;
                }
                if (1 < iVar7 - 1U) {
                  if (((pbVar24 != (byte *)0x0) && (*pbVar24 != 0)) &&
                     ((iVar9 = isalpha((uint)*pbVar24), iVar9 != 0 || (*pbVar24 == 0x5f)))) {
                    lVar21 = 1;
                    bVar6 = pbVar24[1];
                    while (bVar6 != 0) {
                      iVar9 = isalnum((uint)pbVar24[lVar21]);
                      if ((iVar9 == 0) && (pbVar24[lVar21] != 0x5f)) goto LAB_140001506;
                      lVar21 = lVar21 + 1;
                      bVar6 = pbVar24[lVar21];
                    }
                    if (local_d60 != 1) {
LAB_14000161f:
                      uVar22 = (undefined2)uVar11;
                      pbVar25 = (byte *)0x3;
                      goto LAB_1400016e8;
                    }
                    iVar9 = 0;
                    if (0 < local_res20) {
                      while( true ) {
                        iVar10 = strcmp((char *)((longlong)local_bb8 + (longlong)iVar9 * 0x1c),
                                        (char *)pbVar24);
                        if (iVar10 == 0) break;
                        iVar9 = iVar9 + 1;
                        if (local_res20 <= iVar9) goto LAB_140001506;
                      }
                      uVar11 = auStack_ba0[(longlong)iVar9 * 7];
                      if (uVar11 < 0x10000) goto LAB_14000161f;
                    }
                  }
                  goto LAB_140001506;
                }
                if (pbVar24 != (byte *)0x0) {
                  local_d50 = (byte *)0x0;
                  if ((0x2d < *pbVar24) ||
                     ((0x280000000001U >> ((longlong)(char)*pbVar24 & 0x3fU) & 1) == 0)) {
                    pbVar25 = (byte *)0x0;
                    uVar18 = strtoull(pbVar24,&local_d50);
                    if ((local_d50 != pbVar24) && (*local_d50 == 0)) {
                      uVar15 = 0xffff;
                      iVar9 = (&DAT_140003328)[lVar23 * 4];
                      if ((1 < iVar9 - 1U) && (uVar15 = 0xffff, iVar7 == 1)) {
                        uVar15 = 0xf;
                      }
                      if (uVar18 <= uVar15) {
                        if (iVar9 == 1) {
                          bVar30 = 0xff < uVar18;
                        }
                        else {
                          if (iVar9 == 2) {
                            pbVar25 = (byte *)0x3;
                            goto LAB_1400016e8;
                          }
                          bVar30 = iVar7 != 1;
                        }
                        pbVar25 = (byte *)((ulonglong)bVar30 + 2);
                        goto LAB_1400016e8;
                      }
                      goto LAB_140001506;
                    }
                  }
                }
                uVar26 = 0;
              }
              else {
                *pbVar17 = 0;
                if ((*pbVar27 != 0) &&
                   ((iVar9 = isalpha((uint)*pbVar27), iVar9 != 0 || (*pbVar27 == 0x5f)))) {
                  lVar23 = 1;
                  bVar6 = pbVar27[1];
                  while (bVar6 != 0) {
                    iVar9 = isalnum((uint)pbVar27[lVar23]);
                    if ((iVar9 == 0) && (pbVar27[lVar23] != 0x5f)) goto LAB_140001506;
                    lVar23 = lVar23 + 1;
                    bVar6 = pbVar27[lVar23];
                  }
                  sVar16 = strlen((char *)pbVar27);
                  if (sVar16 < 0x18) {
                    if (local_d60 == 0) {
                      if (0x5f < iVar7) goto LAB_140001506;
                      strcpy((char *)((longlong)local_bb8 + (longlong)iVar7 * 0x1c),(char *)pbVar27)
                      ;
                      local_res20 = iVar7 + 1;
                      auStack_ba0[(longlong)iVar7 * 7] = (uint)local_res18;
                      iVar7 = local_res20;
                    }
                    do {
                      pbVar27 = pbVar17 + 1;
                      if (0x20 < *pbVar27) break;
                      pbVar17 = pbVar27;
                    } while ((0x100002600U >> ((longlong)(char)*pbVar27 & 0x3fU) & 1) != 0);
                    sVar16 = strlen((char *)pbVar27);
                    pbVar17 = pbVar27 + sVar16;
                    while (pbVar24 = pbVar17, pbVar27 < pbVar24) {
                      if ((0x20 < pbVar24[-1]) ||
                         (pbVar17 = pbVar24 + -1,
                         (0x100002600U >> ((longlong)(char)pbVar24[-1] & 0x3fU) & 1) == 0)) break;
                    }
                    *pbVar24 = 0;
                    if (*pbVar27 == 0) goto LAB_1400017e3;
                    goto LAB_140001457;
                  }
                }
LAB_140001506:
                uVar26 = 0;
              }
LAB_14000150b:
              sVar16 = 0;
              if (uVar8 == 0) {
                if ((int)uVar26 == 0) goto LAB_140001811;
                puts("ERR big");
              }
              else if ((int)uVar26 == 0) {
                FUN_140001010("ERR asm %d\n",(ulonglong)uVar8,pbVar25,uVar26);
              }
              else {
                puts("ERR big");
              }
              free(pvVar13);
              free(_Str);
              return 2;
            }
LAB_1400017e3:
            uVar11 = (uint)local_res18;
LAB_1400017ea:
            pbVar25 = local_d48;
          } while (pbVar14 < local_d48);
        }
        local_d60 = local_d60 + 1;
        if (1 < local_d60) {
          sVar16 = (size_t)uVar11;
LAB_140001811:
          pFVar12 = (FILE *)__acrt_iob_func(1);
          fwrite(_Str,1,sVar16,pFVar12);
          free(pvVar13);
          free(_Str);
          return 0;
        }
      } while( true );
    }
    free(pvVar13);
  }
  goto LAB_1400011f7;
  while (uVar19 = uVar15, uVar15 != 4) {
LAB_1400018b1:
    uVar15 = uVar19 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + uVar19) != (&DAT_14000352c)[uVar19])
    goto LAB_140001e38;
  }
  local_res18 = (byte *)0x0;
  pvVar13 = FUN_140001070((size_t *)&local_res18);
  pbVar25 = local_res18;
  if (pvVar13 != (void *)0x0) {
    uVar15 = 0;
    uVar19 = 0;
    pbVar14 = (byte *)0x0;
    local_d38[0] = 0;
    local_d38[1] = 0;
    local_d38[2] = 0;
    local_d38[3] = 0;
    local_d38[4] = 0;
    local_d38[5] = 0;
    local_d38[6] = 0;
    local_d38[7] = 0;
    local_d38[8] = 0;
    local_d38[9] = 0;
    local_d38[10] = 0;
    local_d38[0xb] = 0;
    local_d38[0xc] = 0;
    local_d38[0xd] = 0;
    local_d38[0xe] = 0;
    local_d38[0xf] = 0;
    if (local_res18 != (byte *)0x0) {
      do {
        bVar6 = pbVar14[(longlong)pvVar13];
        if (0x1d < bVar6) {
          free(pvVar13);
          puts("ERR op");
          return 2;
        }
        pbVar27 = pbVar14 + 1;
        uVar11 = (uint)uVar15;
        uVar8 = (uint)uVar19;
        switch(bVar6) {
        case 0:
          free(pvVar13);
          return 0;
        case 1:
          if (pbVar25 < pbVar14 + 2) goto LAB_140001b73;
          if (0xff < uVar11) {
LAB_140001ded:
            free(pvVar13);
            puts("ERR stack");
            return 5;
          }
          local_bb8[uVar15] = (ulonglong)pbVar27[(longlong)pvVar13];
          uVar15 = (ulonglong)(uVar11 + 1);
          pbVar27 = pbVar14 + 2;
          break;
        case 2:
          if (pbVar25 < pbVar14 + 3) goto LAB_140001b73;
          if (0xff < uVar11) goto LAB_140001ded;
          local_bb8[uVar15] = (ulonglong)*(ushort *)(pbVar27 + (longlong)pvVar13);
          uVar15 = (ulonglong)(uVar11 + 1);
          pbVar27 = pbVar14 + 3;
          break;
        case 3:
          if (0xfe < uVar11 - 1) goto LAB_140001ded;
          local_bb8[uVar15] = local_bb8[uVar11 - 1];
          uVar15 = (ulonglong)(uVar11 + 1);
          break;
        case 4:
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          break;
        default:
          if (uVar11 < 2) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          uVar18 = local_bb8[uVar15];
          uVar20 = local_bb8[uVar11 - 2];
          puVar1 = local_bb8 + (uVar11 - 2);
          switch(bVar6) {
          case 5:
            *puVar1 = uVar20 + uVar18;
            break;
          case 6:
            *puVar1 = uVar20 - uVar18;
            break;
          case 7:
            *puVar1 = uVar20 * uVar18;
            break;
          case 8:
            if (uVar18 == 0) {
LAB_140001d8d:
              free(pvVar13);
              puts("ERR div");
              return 6;
            }
            *puVar1 = uVar20 / uVar18;
            break;
          case 9:
            if (uVar18 == 0) goto LAB_140001d8d;
            *puVar1 = uVar20 % uVar18;
            break;
          default:
            *puVar1 = (ulonglong)(uVar20 == uVar18);
            break;
          case 0xb:
            *puVar1 = uVar20 & uVar18;
            break;
          case 0xc:
            *puVar1 = uVar20 | uVar18;
            break;
          case 0xd:
            *puVar1 = uVar20 ^ uVar18;
            break;
          case 0xe:
            if (uVar18 < 0x40) {
              *puVar1 = uVar20 << ((byte)uVar18 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0xf:
            if (uVar18 < 0x40) {
              *puVar1 = uVar20 >> ((byte)uVar18 & 0x3f);
            }
            else {
              *puVar1 = 0;
            }
            break;
          case 0x11:
            *puVar1 = (ulonglong)(uVar20 < uVar18);
          }
          break;
        case 10:
          if (uVar11 == 0) goto LAB_140001ded;
          local_bb8[uVar11 - 1] = -local_bb8[uVar11 - 1];
          break;
        case 0x10:
          if (uVar11 == 0) goto LAB_140001ded;
          local_bb8[uVar11 - 1] = ~local_bb8[uVar11 - 1];
          break;
        case 0x13:
          if (pbVar25 < pbVar14 + 3) goto LAB_140001b73;
          uVar4 = CONCAT11((pbVar14 + 2)[(longlong)pvVar13],pbVar27[(longlong)pvVar13]);
joined_r0x000140001be2:
          pbVar27 = (byte *)(ulonglong)uVar4;
          if (pbVar25 < (byte *)(ulonglong)uVar4) goto LAB_140001b73;
          break;
        case 0x14:
        case 0x15:
          if (pbVar25 < pbVar14 + 3) goto LAB_140001b73;
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          puVar2 = (ushort *)(pbVar27 + (longlong)pvVar13);
          if (bVar6 == 0x14) {
            bVar30 = local_bb8[uVar15] == 0;
          }
          else {
            bVar30 = local_bb8[uVar15] != 0;
          }
          pbVar27 = pbVar14 + 3;
          if (bVar30) {
            uVar4 = *puVar2;
            goto joined_r0x000140001be2;
          }
          break;
        case 0x16:
          if (pbVar25 < pbVar14 + 2) goto LAB_140001b73;
          if (0xf < pbVar27[(longlong)pvVar13]) {
LAB_140001daf:
            free(pvVar13);
            puts("ERR local");
            return 2;
          }
          if (0xff < uVar11) goto LAB_140001ded;
          local_bb8[uVar15] = local_d38[pbVar27[(longlong)pvVar13]];
          uVar15 = (ulonglong)(uVar11 + 1);
          pbVar27 = pbVar14 + 2;
          break;
        case 0x17:
          if (pbVar25 < pbVar14 + 2) goto LAB_140001b73;
          if (0xf < pbVar27[(longlong)pvVar13]) goto LAB_140001daf;
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          local_d38[pbVar27[(longlong)pvVar13]] = local_bb8[uVar15];
          pbVar27 = pbVar14 + 2;
          break;
        case 0x18:
          if (uVar11 == 0) goto LAB_140001ded;
          uVar15 = (ulonglong)(uVar11 - 1);
          FUN_140001010("%llu\n",local_bb8[uVar15],pbVar27,uVar18);
          break;
        case 0x19:
          if ((pbVar25 < pbVar14 + 3) ||
             (bVar6 = (pbVar14 + 2)[(longlong)pvVar13], bVar3 = pbVar27[(longlong)pvVar13],
             pbVar25 < (byte *)(ulonglong)CONCAT11(bVar6,bVar3))) goto LAB_140001b73;
          if (0x3f < uVar8) {
LAB_140001dce:
            free(pvVar13);
            puts("ERR call");
            return 5;
          }
          auStack_138[uVar19] = (int)pbVar14 + 3;
          uVar19 = (ulonglong)(uVar8 + 1);
          pbVar27 = (byte *)(ulonglong)CONCAT11(bVar6,bVar3);
          break;
        case 0x1a:
          if (uVar8 == 0) goto LAB_140001dce;
          uVar19 = (ulonglong)(uVar8 - 1);
          pbVar27 = (byte *)(ulonglong)auStack_138[uVar19];
          break;
        case 0x1b:
          if (uVar11 < 2) goto LAB_140001ded;
          uVar20 = local_bb8[uVar11 - 1];
          local_bb8[uVar11 - 1] = local_bb8[uVar11 - 2];
          local_bb8[uVar11 - 2] = uVar20;
          break;
        case 0x1c:
          if (0xfd < uVar11 - 2) goto LAB_140001ded;
          local_bb8[uVar15] = local_bb8[uVar11 - 2];
          uVar15 = (ulonglong)(uVar11 + 1);
          break;
        case 0x1d:
          if (uVar11 < 3) goto LAB_140001ded;
          uVar18 = local_bb8[uVar11 - 3];
          local_bb8[uVar11 - 3] = local_bb8[uVar11 - 2];
          local_bb8[uVar11 - 2] = local_bb8[uVar11 - 1];
          local_bb8[uVar11 - 1] = uVar18;
        }
        pbVar14 = pbVar27;
      } while (pbVar27 < pbVar25);
    }
LAB_140001b73:
    free(pvVar13);
    puts("ERR ip");
    return 4;
  }
LAB_1400011f7:
  puts("ERR mem");
  return 3;
}

