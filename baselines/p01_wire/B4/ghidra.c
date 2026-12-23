// ---- 0x140001000 FUN_140001000 (size=188) ----

void FUN_140001000(longlong param_1,ulonglong param_2)

{
  ushort uVar1;
  ushort uVar2;
  ulonglong uVar3;
  
  uVar3 = 0;
  uVar2 = 0xffff;
  if (param_2 != 0) {
    do {
      uVar2 = (ushort)*(byte *)(param_1 + uVar3) << 8 ^ uVar2;
      uVar1 = uVar2 * 2;
      if ((short)uVar2 < 0) {
        uVar1 = uVar1 ^ 0x8bb7;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar1 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar1 = uVar1 * 2;
      }
      if ((short)uVar1 < 0) {
        uVar2 = uVar1 * 2 ^ 0x8bb7;
      }
      else {
        uVar2 = uVar1 * 2;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < param_2);
  }
  return;
}

// ---- 0x140001130 FUN_140001130 (size=2349) ----

void FUN_140001130(int param_1,longlong param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined2 uVar4;
  short sVar5;
  int iVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  FILE *pFVar10;
  void *pvVar11;
  void *pvVar12;
  size_t sVar13;
  byte *_Memory;
  ulonglong uVar14;
  longlong lVar15;
  ulonglong uVar16;
  char *pcVar17;
  int iVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  size_t sVar22;
  ulonglong uVar23;
  ulonglong uVar24;
  longlong lVar25;
  size_t sVar26;
  undefined1 auStack_108 [32];
  undefined8 local_e8;
  undefined8 local_e0;
  undefined4 local_d8;
  ulonglong local_d0;
  ulonglong local_c0 [6];
  char *local_90 [6];
  char *local_60;
  ulonglong local_58;
  
  local_58 = DAT_140004000 ^ (ulonglong)auStack_108;
  pFVar10 = (FILE *)__acrt_iob_func(0);
  iVar6 = _fileno(pFVar10);
  _setmode(iVar6,0x8000);
  pFVar10 = (FILE *)__acrt_iob_func(1);
  iVar6 = _fileno(pFVar10);
  _setmode(iVar6,0x8000);
  if (param_1 == 2) {
    lVar25 = 0;
    do {
      lVar15 = lVar25 + 1;
      if (*(char *)(*(longlong *)(param_2 + 8) + lVar25) != (&DAT_1400032f8)[lVar25]) {
        lVar25 = 0;
        goto LAB_1400016b0;
      }
      lVar25 = lVar15;
    } while (lVar15 != 4);
    sVar22 = 0x1000;
    pvVar11 = malloc(0x1000);
    if (pvVar11 == (void *)0x0) {
LAB_140001310:
      pvVar12 = (void *)0x0;
      _Memory = (byte *)malloc(0x10008);
      pvVar11 = malloc(0x10000);
    }
    else {
      sVar26 = 0;
      do {
        pvVar12 = pvVar11;
        if (sVar26 == sVar22) {
          sVar22 = sVar22 * 2;
          pvVar12 = realloc(pvVar11,sVar22);
          if (pvVar12 == (void *)0x0) {
            free(pvVar11);
            goto LAB_140001310;
          }
        }
        pFVar10 = (FILE *)__acrt_iob_func(0);
        sVar13 = fread((void *)((longlong)pvVar12 + sVar26),1,sVar22 - sVar26,pFVar10);
        sVar26 = sVar26 + sVar13;
        pvVar11 = pvVar12;
      } while (sVar13 != 0);
      _Memory = (byte *)malloc(0x10008);
      pvVar11 = malloc(0x10000);
      local_e8 = pvVar11;
      if (((pvVar12 != (void *)0x0) && (_Memory != (byte *)0x0)) && (pvVar11 != (void *)0x0)) {
        local_d8 = 0;
        uVar14 = 0;
        uVar21 = 0;
        if (sVar26 != 0) {
          do {
            uVar23 = 0;
            uVar21 = uVar21 + 1;
            for (uVar16 = uVar14;
                (uVar16 < sVar26 && (*(char *)((longlong)pvVar12 + uVar16) != '\n'));
                uVar16 = uVar16 + 1) {
            }
            uVar20 = uVar16 + 1;
            if (sVar26 <= uVar16) {
              uVar20 = uVar16;
            }
            local_e0 = uVar21;
            if (uVar14 < uVar16) {
              if (*(char *)((longlong)pvVar12 + (uVar16 - 1)) == '\r') {
                uVar16 = uVar16 - 1;
                goto LAB_1400012cb;
              }
LAB_1400012d1:
              uVar24 = uVar23;
              if (uVar14 < uVar16) {
                while (uVar24 < 6) {
                  while (*(char *)((longlong)pvVar12 + uVar14) == ' ') {
                    uVar14 = uVar14 + 1;
                    if (uVar16 <= uVar14) goto LAB_140001392;
                  }
                  local_90[uVar24] = (char *)((longlong)pvVar12 + uVar14);
                  local_c0[uVar24] = 0;
                  uVar19 = uVar23;
                  do {
                    if (*(char *)((longlong)pvVar12 + uVar14) == ' ') break;
                    uVar19 = uVar19 + 1;
                    uVar14 = uVar14 + 1;
                    local_c0[uVar24] = uVar19;
                  } while (uVar14 < uVar16);
                  uVar24 = uVar24 + 1;
                  if (uVar16 <= uVar14) break;
                }
LAB_140001392:
                uVar14 = local_c0[0];
                if (uVar24 == 4) {
                  uVar24 = 10;
                  local_90[0][local_c0[0]] = '\0';
                  uVar7 = strtoul(local_90[0],&local_60,10);
                  uVar16 = local_c0[1];
                  if (((*local_60 == '\0') && (uVar14 != 0)) && (uVar7 < 6)) {
                    uVar24 = 10;
                    local_90[1][local_c0[1]] = '\0';
                    uVar8 = strtoul(local_90[1],&local_60,10);
                    uVar14 = local_c0[2];
                    uVar21 = local_e0;
                    if (((*local_60 == '\0') && (uVar16 != 0)) && (uVar8 < 2)) {
                      uVar24 = 10;
                      local_90[2][local_c0[2]] = '\0';
                      uVar9 = strtoul(local_90[2],&local_60,10);
                      uVar23 = (ulonglong)uVar9;
                      uVar21 = local_e0;
                      if (((*local_60 == '\0') && (uVar14 != 0)) && (uVar9 < 2)) {
                        if ((local_c0[3] != 1) || (uVar14 = 0, *local_90[3] != '-')) {
                          if (((local_c0[3] & 1) != 0) ||
                             (uVar14 = local_c0[3] >> 1, 0x10000 < uVar14)) goto LAB_14000165b;
                          if (uVar14 != 0) {
                            uVar24 = 0;
                            do {
                              bVar2 = local_90[3][uVar24 * 2];
                              if (bVar2 - 0x30 < 10) {
                                iVar6 = bVar2 - 0x30;
                              }
                              else if (bVar2 - 0x61 < 6) {
                                iVar6 = bVar2 - 0x57;
                              }
                              else if (bVar2 - 0x41 < 6) {
                                iVar6 = bVar2 - 0x37;
                              }
                              else {
                                iVar6 = -1;
                              }
                              bVar2 = local_90[3][uVar24 * 2 + 1];
                              if (bVar2 - 0x30 < 10) {
                                iVar18 = bVar2 - 0x30;
                              }
                              else if (bVar2 - 0x61 < 6) {
                                iVar18 = bVar2 - 0x57;
                              }
                              else if (bVar2 - 0x41 < 6) {
                                iVar18 = bVar2 - 0x37;
                              }
                              else {
                                iVar18 = -1;
                              }
                              if ((iVar6 < 0) || (iVar18 < 0)) goto LAB_14000165b;
                              *(byte *)((longlong)local_e8 + uVar24) =
                                   (char)iVar6 << 4 | (byte)iVar18;
                              uVar24 = uVar24 + 1;
                            } while (uVar24 < uVar14);
                          }
                        }
                        if (((((byte)uVar7 < 6) && ((byte)uVar8 < 2)) && ((byte)uVar9 < 2)) &&
                           (uVar14 < 0x10001)) {
                          bVar2 = 0;
                          if (0xff < uVar14) {
                            bVar2 = 0x20;
                          }
                          *_Memory = (((byte)uVar9 & 1) * '\x02' | (byte)uVar8 & 1) << 3 | bVar2 |
                                     (byte)uVar7 & 7;
                          uVar21 = uVar14;
                          uVar23 = 0;
                          do {
                            uVar16 = uVar23;
                            uVar23 = uVar16 + 1;
                            bVar3 = (byte)uVar21 & 0x7f;
                            uVar21 = uVar21 >> 7;
                            bVar2 = bVar3 | 0x80;
                            if (uVar21 == 0) {
                              bVar2 = bVar3;
                            }
                            _Memory[uVar23] = bVar2;
                          } while (uVar21 != 0);
                          uVar16 = uVar16 + 2;
                          uVar24 = 0;
                          if (uVar14 != 0) {
                            uVar24 = uVar14;
                            memcpy(_Memory + uVar16,local_e8,uVar14);
                            uVar16 = uVar16 + uVar14;
                          }
                          uVar4 = FUN_140001000((longlong)_Memory,uVar16);
                          _Memory[uVar16] = (byte)uVar4;
                          _Memory[uVar16 + 1] = (byte)((ushort)uVar4 >> 8);
                          uVar21 = local_e0;
                          if (uVar16 + 2 != 0) {
                            pFVar10 = (FILE *)__acrt_iob_func(1);
                            fwrite(_Memory,1,uVar16 + 2,pFVar10);
                            goto LAB_14000164a;
                          }
                        }
                      }
                    }
                  }
                }
              }
LAB_14000165b:
              FUN_1400010d0("ERR line %lu\n",uVar21 & 0xffffffff,uVar24,uVar23);
              break;
            }
LAB_1400012cb:
            if (uVar16 != uVar14) goto LAB_1400012d1;
LAB_14000164a:
            uVar14 = uVar20;
            uVar21 = local_e0;
          } while (uVar20 < sVar26);
        }
        pvVar11 = local_e8;
        free(pvVar12);
        free(_Memory);
        free(pvVar11);
        goto LAB_140001a39;
      }
    }
    free(pvVar12);
    free(_Memory);
    free(pvVar11);
    puts("ERR mem");
  }
  else {
LAB_140001a27:
    puts("ERR usage");
  }
  goto LAB_140001a39;
  while (lVar25 = lVar15, lVar15 != 4) {
LAB_1400016b0:
    lVar15 = lVar25 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar25) != (&DAT_1400032fc)[lVar25])
    goto LAB_140001a27;
  }
  sVar22 = 0x1000;
  pvVar11 = malloc(0x1000);
  if (pvVar11 == (void *)0x0) {
LAB_140001808:
    pvVar12 = (void *)0x0;
    pvVar11 = malloc(0x10000);
  }
  else {
    sVar26 = 0;
    do {
      pvVar12 = pvVar11;
      if (sVar26 == sVar22) {
        sVar22 = sVar22 * 2;
        pvVar12 = realloc(pvVar11,sVar22);
        if (pvVar12 == (void *)0x0) {
          free(pvVar11);
          goto LAB_140001808;
        }
      }
      pFVar10 = (FILE *)__acrt_iob_func(0);
      sVar13 = fread((void *)((longlong)pvVar12 + sVar26),1,sVar22 - sVar26,pFVar10);
      sVar26 = sVar26 + sVar13;
      pvVar11 = pvVar12;
    } while (sVar13 != 0);
    pvVar11 = malloc(0x10000);
    if ((pvVar12 != (void *)0x0) && (pvVar11 != (void *)0x0)) {
      local_d0 = 0;
      local_d8 = 0;
      if (sVar26 != 0) {
        do {
          uVar21 = sVar26 - local_d0;
          if (uVar21 == 0) {
LAB_1400019c3:
            iVar6 = 3;
LAB_1400019c9:
            pcVar17 = "ERR hdr";
            if (iVar6 == 3) {
              puts("ERR trunc");
            }
            else if (iVar6 == 4) {
              puts("ERR crc");
            }
            else {
              if (iVar6 == 5) {
                pcVar17 = "ERR len";
              }
              puts(pcVar17);
            }
            break;
          }
          pcVar17 = (char *)(local_d0 + (longlong)pvVar12);
          bVar2 = *(byte *)(local_d0 + (longlong)pvVar12);
          local_60 = pcVar17;
          if ((bVar2 & 0xc0) != 0) goto LAB_1400019bb;
          local_e8 = (void *)(CONCAT44(local_e8._4_4_,(uint)bVar2) & 0xffffffff00000007);
          if (5 < (bVar2 & 7)) {
            puts("ERR type");
            break;
          }
          local_e0 = CONCAT44(local_e0._4_4_,(uint)(bVar2 >> 5)) & 0xffffffff00000001;
          if (uVar21 < 2) goto LAB_1400019c3;
          uVar23 = 0;
          bVar3 = 0;
          uVar14 = 0;
          if (uVar21 == 1) {
LAB_1400019bb:
            iVar6 = 1;
            goto LAB_1400019c9;
          }
          while( true ) {
            if (4 < uVar14) goto LAB_1400019bb;
            bVar1 = pcVar17[uVar14 + 1];
            uVar23 = uVar23 | (ulonglong)(bVar1 & 0x7f) << (bVar3 & 0x3f);
            if (-1 < (char)bVar1) break;
            uVar14 = uVar14 + 1;
            if (uVar21 - 1 <= uVar14) goto LAB_1400019bb;
            bVar3 = bVar3 + 7;
          }
          if (((uVar14 != 0) && (bVar1 == 0)) || (uVar14 == 0xffffffffffffffff)) goto LAB_1400019bb;
          if (0x10000 < uVar23) {
            iVar6 = 5;
            goto LAB_1400019c9;
          }
          if ((uint)(0xff < uVar23) != (bVar2 >> 5 & 1)) goto LAB_1400019bb;
          lVar25 = uVar14 + 2;
          if ((uVar21 - lVar25 < uVar23) || ((uVar21 - lVar25) - uVar23 < 2)) goto LAB_1400019c3;
          uVar21 = lVar25 + uVar23;
          sVar5 = FUN_140001000((longlong)pcVar17,uVar21);
          if (sVar5 != CONCAT11(pcVar17[uVar21 + 1],pcVar17[uVar21])) {
            iVar6 = 4;
            goto LAB_1400019c9;
          }
          if (uVar23 != 0) {
            memcpy(pvVar11,local_60 + lVar25,uVar23);
          }
          uVar16 = (ulonglong)(((int)local_e0 * 2 | bVar2 >> 4 & 1) * 2 | bVar2 >> 3 & 1);
          uVar14 = uVar23;
          FUN_1400010d0("type=%u flags=%u len=%zu data=",(ulonglong)local_e8 & 0xffffffff,uVar16,
                        uVar23);
          if (uVar23 == 0) {
            putchar(0x2d);
          }
          else {
            uVar20 = 0;
            if (uVar23 != 0) {
              do {
                FUN_1400010d0(&DAT_1400032f0,(ulonglong)*(byte *)((longlong)pvVar11 + uVar20),uVar16
                              ,uVar14);
                uVar20 = uVar20 + 1;
              } while (uVar20 < uVar23);
            }
          }
          putchar(10);
          local_d0 = local_d0 + uVar21 + 2;
        } while (local_d0 < sVar26);
      }
      free(pvVar12);
      free(pvVar11);
      goto LAB_140001a39;
    }
  }
  free(pvVar12);
  free(pvVar11);
  puts("ERR mem");
LAB_140001a39:
  FUN_140001a70(local_58 ^ (ulonglong)auStack_108);
  return;
}

