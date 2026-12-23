// ---- 0x1400010A0 FUN_1400010a0 (size=136) ----

void FUN_1400010a0(longlong *param_1,uint param_2,int param_3)

{
  int iVar1;
  int iVar2;
  longlong *plVar3;
  
  for (iVar2 = param_3 + -1; -1 < iVar2; iVar2 = iVar2 + -1) {
    plVar3 = param_1 + 2;
    iVar1 = (int)param_1[3];
    if (iVar1 == 0) {
      *(undefined1 *)(*plVar3 + *param_1) = 0;
      iVar1 = (int)param_1[3];
    }
    if ((param_2 >> ((byte)iVar2 & 0x1f) & 1) != 0) {
      *(byte *)(*plVar3 + *param_1) =
           *(byte *)(*plVar3 + *param_1) | (byte)(0x80 >> ((byte)iVar1 & 0x1f));
    }
    iVar1 = (int)param_1[3] + 1;
    *(int *)(param_1 + 3) = iVar1;
    if (iVar1 == 8) {
      *plVar3 = *plVar3 + 1;
      *(undefined4 *)(param_1 + 3) = 0;
    }
  }
  return;
}

// ---- 0x140001130 FUN_140001130 (size=292) ----

void FUN_140001130(longlong param_1,longlong param_2)

{
  byte bVar1;
  longlong lVar2;
  longlong lVar3;
  int local_88 [18];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  lVar2 = 0;
  local_88[0] = 0;
  local_88[1] = 0;
  local_88[2] = 0;
  local_88[3] = 0;
  local_88[0x10] = 0;
  local_88[4] = 0;
  local_88[5] = 0;
  local_88[6] = 0;
  local_88[7] = 0;
  local_88[8] = 0;
  local_88[9] = 0;
  local_88[10] = 0;
  local_88[0xb] = 0;
  local_88[0xc] = 0;
  local_88[0xd] = 0;
  local_88[0xe] = 0;
  local_88[0xf] = 0;
  lVar3 = lVar2;
  do {
    if (*(byte *)(lVar3 + param_1) != 0) {
      local_88[*(byte *)(lVar3 + param_1)] = local_88[*(byte *)(lVar3 + param_1)] + 1;
    }
    bVar1 = *(byte *)(lVar3 + 1 + param_1);
    if (bVar1 != 0) {
      local_88[bVar1] = local_88[bVar1] + 1;
    }
    bVar1 = *(byte *)(lVar3 + 2 + param_1);
    if (bVar1 != 0) {
      local_88[bVar1] = local_88[bVar1] + 1;
    }
    bVar1 = *(byte *)(lVar3 + 3 + param_1);
    if (bVar1 != 0) {
      local_88[bVar1] = local_88[bVar1] + 1;
    }
    lVar3 = lVar3 + 4;
  } while (lVar3 != 0x100);
  local_88[0x11] = local_88[0] * 2;
  local_40 = (local_88[0] * 2 + local_88[1]) * 2;
  local_3c = (local_40 + local_88[2]) * 2;
  local_38 = (local_3c + local_88[3]) * 2;
  local_34 = (local_38 + local_88[4]) * 2;
  local_30 = (local_34 + local_88[5]) * 2;
  local_2c = (local_30 + local_88[6]) * 2;
  local_28 = (local_2c + local_88[7]) * 2;
  local_24 = (local_28 + local_88[8]) * 2;
  local_20 = (local_24 + local_88[9]) * 2;
  local_1c = (local_20 + local_88[10]) * 2;
  local_18 = (local_1c + local_88[0xb]) * 2;
  local_14 = (local_18 + local_88[0xc]) * 2;
  local_10 = (local_14 + local_88[0xd]) * 2;
  local_c = (local_10 + local_88[0xe]) * 2;
  do {
    if (*(byte *)(lVar2 + param_1) == 0) {
      *(undefined4 *)(param_2 + lVar2 * 4) = 0;
    }
    else {
      *(int *)(param_2 + lVar2 * 4) = local_88[(ulonglong)*(byte *)(lVar2 + param_1) + 0x10];
      local_88[(ulonglong)*(byte *)(lVar2 + param_1) + 0x10] =
           local_88[(ulonglong)*(byte *)(lVar2 + param_1) + 0x10] + 1;
    }
    lVar2 = lVar2 + 1;
  } while (lVar2 != 0x100);
  return;
}

// ---- 0x140001280 FUN_140001280 (size=870) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001280(longlong param_1,int param_2,void *param_3)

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
  
  uStack_30 = 0x140001299;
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

// ---- 0x1400015F0 FUN_1400015f0 (size=508) ----

ulonglong FUN_1400015f0(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  int local_58;
  ulonglong local_50;
  
  local_58 = 0;
  uVar5 = 0;
  uVar9 = 0;
  uVar7 = 0;
  local_50 = 0;
  uVar8 = 0;
  if (param_2 != 0) {
    do {
      uVar6 = 0x1000;
      if (uVar9 < 0x1000) {
        uVar6 = uVar9;
      }
      uVar10 = param_2 - uVar9;
      if (uVar10 < 0x13) {
        if (2 < uVar10) goto LAB_140001668;
LAB_140001754:
        uVar6 = uVar7;
        if (local_58 == 0) {
          if (param_4 <= uVar7) {
            return 0;
          }
          uVar6 = uVar7 + 1;
          uVar8 = 0;
          uVar5 = uVar7;
          local_50 = uVar7;
        }
        if (param_4 <= uVar6) {
          return 0;
        }
        uVar8 = uVar8 | 0x80U >> ((byte)local_58 & 0x1f);
        *(undefined1 *)(uVar6 + param_3) = *(undefined1 *)(param_1 + uVar9);
        uVar1 = 1;
      }
      else {
        uVar10 = 0x12;
LAB_140001668:
        uVar11 = 0;
        uVar3 = 0;
        uVar12 = 1;
        if (uVar6 == 0) goto LAB_140001754;
        do {
          uVar1 = 0;
          uVar4 = uVar12;
          if (uVar10 != 0) {
            do {
              if (*(char *)(((param_1 + uVar9) - uVar12) + uVar1) !=
                  *(char *)(param_1 + uVar9 + uVar1)) break;
              uVar1 = uVar1 + 1;
            } while (uVar1 < uVar10);
            if ((uVar11 < uVar1) && (uVar1 == uVar10)) break;
          }
          if (uVar1 <= uVar11) {
            uVar4 = uVar3;
          }
          uVar12 = uVar12 + 1;
          if (uVar1 <= uVar11) {
            uVar1 = uVar11;
          }
          uVar3 = uVar4;
          uVar11 = uVar1;
        } while (uVar12 <= uVar6);
        uVar5 = local_50;
        if (uVar1 < 3) goto LAB_140001754;
        uVar6 = uVar7;
        if (local_58 == 0) {
          if (param_4 <= uVar7) {
            return 0;
          }
          uVar8 = 0;
          uVar6 = uVar7 + 1;
          local_50 = uVar7;
        }
        if (param_4 < uVar6 + 2) {
          return 0;
        }
        iVar2 = (int)uVar4 + -1;
        *(char *)(uVar6 + param_3) = (char)iVar2;
        uVar6 = uVar6 + 1;
        *(byte *)(uVar6 + param_3) = (byte)((uint)iVar2 >> 8) & 0xf | ((char)uVar1 + -3) * '\x10';
        uVar5 = local_50;
      }
      local_58 = local_58 + 1;
      uVar7 = uVar6 + 1;
      uVar9 = uVar9 + uVar1;
      if (local_58 == 8) {
        *(char *)(uVar5 + param_3) = (char)uVar8;
        local_58 = 0;
      }
    } while (uVar9 < param_2);
    if (local_58 != 0) {
      *(char *)(uVar5 + param_3) = (char)uVar8;
    }
  }
  return uVar7;
}

// ---- 0x1400017F0 FUN_1400017f0 (size=568) ----

undefined8 FUN_1400017f0(longlong param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  int iVar10;
  undefined8 uVar11;
  void *_Memory;
  undefined4 *puVar12;
  undefined8 *puVar13;
  size_t _Size;
  byte *pbVar14;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  uint uVar18;
  ulonglong uVar19;
  bool bVar20;
  byte local_518 [256];
  uint local_418 [256];
  
  if (param_2 < 0x1000001) {
    uVar17 = param_2 + 7 >> 3;
    _Memory = malloc(param_2 + 8 + uVar17);
    if (_Memory != (void *)0x0) {
      uVar17 = FUN_1400015f0(param_1,param_2,(longlong)_Memory,param_2 + 8 + uVar17);
      FUN_140001280((longlong)_Memory,(int)uVar17,local_518);
      _Size = 0x10c;
      if (uVar17 != 0) {
        _Size = uVar17 * 2 + 0x10e;
      }
      puVar12 = (undefined4 *)malloc(_Size);
      if (puVar12 != (undefined4 *)0x0) {
        *(char *)(puVar12 + 1) = (char)param_2;
        *puVar12 = 0x31484244;
        lVar16 = 2;
        *(char *)(puVar12 + 2) = (char)uVar17;
        *(char *)((longlong)puVar12 + 5) = (char)(param_2 >> 8);
        *(char *)((longlong)puVar12 + 6) = (char)(param_2 >> 0x10);
        *(char *)((longlong)puVar12 + 9) = (char)(uVar17 >> 8);
        *(char *)((longlong)puVar12 + 10) = (char)(uVar17 >> 0x10);
        *(char *)((longlong)puVar12 + 0xb) = (char)(uVar17 >> 0x18);
        *(char *)((longlong)puVar12 + 7) = (char)(param_2 >> 0x18);
        puVar13 = (undefined8 *)(puVar12 + 3);
        pbVar14 = local_518;
        do {
          uVar11 = *(undefined8 *)(pbVar14 + 8);
          uVar7 = *(undefined8 *)(pbVar14 + 0x10);
          uVar8 = *(undefined8 *)(pbVar14 + 0x18);
          *puVar13 = *(undefined8 *)pbVar14;
          puVar13[1] = uVar11;
          uVar11 = *(undefined8 *)(pbVar14 + 0x20);
          uVar9 = *(undefined8 *)(pbVar14 + 0x28);
          puVar13[2] = uVar7;
          puVar13[3] = uVar8;
          uVar7 = *(undefined8 *)(pbVar14 + 0x30);
          uVar8 = *(undefined8 *)(pbVar14 + 0x38);
          puVar13[4] = uVar11;
          puVar13[5] = uVar9;
          uVar11 = *(undefined8 *)(pbVar14 + 0x40);
          uVar9 = *(undefined8 *)(pbVar14 + 0x48);
          puVar13[6] = uVar7;
          puVar13[7] = uVar8;
          uVar7 = *(undefined8 *)(pbVar14 + 0x50);
          uVar8 = *(undefined8 *)(pbVar14 + 0x58);
          puVar13[8] = uVar11;
          puVar13[9] = uVar9;
          uVar3 = *(undefined4 *)(pbVar14 + 0x60);
          uVar4 = *(undefined4 *)(pbVar14 + 100);
          uVar5 = *(undefined4 *)(pbVar14 + 0x68);
          uVar6 = *(undefined4 *)(pbVar14 + 0x6c);
          puVar13[10] = uVar7;
          puVar13[0xb] = uVar8;
          uVar11 = *(undefined8 *)(pbVar14 + 0x70);
          uVar7 = *(undefined8 *)(pbVar14 + 0x78);
          *(undefined4 *)(puVar13 + 0xc) = uVar3;
          *(undefined4 *)((longlong)puVar13 + 100) = uVar4;
          *(undefined4 *)(puVar13 + 0xd) = uVar5;
          *(undefined4 *)((longlong)puVar13 + 0x6c) = uVar6;
          puVar13[0xe] = uVar11;
          puVar13[0xf] = uVar7;
          lVar16 = lVar16 + -1;
          puVar13 = puVar13 + 0x10;
          pbVar14 = pbVar14 + 0x80;
        } while (lVar16 != 0);
        lVar16 = 0;
        if (uVar17 != 0) {
          FUN_140001130((longlong)local_518,(longlong)local_418);
          lVar16 = 0;
          iVar10 = 0;
          uVar19 = 0;
          if (uVar17 != 0) {
            do {
              uVar18 = (uint)local_518[*(byte *)(uVar19 + (longlong)_Memory)];
              uVar2 = local_418[*(byte *)(uVar19 + (longlong)_Memory)];
              while (uVar18 = uVar18 - 1, -1 < (int)uVar18) {
                if (iVar10 == 0) {
                  *(undefined1 *)(lVar16 + 0x10c + (longlong)puVar12) = 0;
                }
                if ((uVar2 >> ((byte)uVar18 & 0x1f) & 1) != 0) {
                  pbVar14 = (byte *)(lVar16 + 0x10c + (longlong)puVar12);
                  *pbVar14 = *pbVar14 | (byte)(0x80 >> ((byte)iVar10 & 0x1f));
                }
                iVar1 = iVar10 + 1;
                lVar15 = lVar16 + 1;
                if (iVar10 != 7) {
                  lVar15 = lVar16;
                }
                bVar20 = iVar10 != 7;
                lVar16 = lVar15;
                iVar10 = 0;
                if (bVar20) {
                  iVar10 = iVar1;
                }
              }
              uVar19 = uVar19 + 1;
            } while (uVar19 < uVar17);
          }
          lVar16 = (ulonglong)(iVar10 != 0) + lVar16;
        }
        free(_Memory);
        *param_3 = puVar12;
        *param_4 = lVar16 + 0x10c;
        return 0;
      }
      free(_Memory);
    }
    uVar11 = 5;
  }
  else {
    uVar11 = 3;
  }
  return uVar11;
}

// ---- 0x140001A30 FUN_140001a30 (size=2571) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140001a30(char *param_1,ulonglong param_2,undefined8 *param_3,ulonglong *param_4)

{
  byte *pbVar1;
  byte bVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  char cVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  longlong lVar10;
  void *_Memory;
  ulonglong uVar11;
  uint uVar12;
  ulonglong uVar13;
  void *_Memory_00;
  int iVar14;
  int iVar15;
  uint uVar16;
  byte bVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  ulonglong uVar21;
  bool bVar22;
  int aiStack_1fc [3];
  undefined8 uStack_1f0;
  undefined4 local_1e8;
  undefined4 uStack_1e4;
  undefined8 uStack_1e0;
  undefined4 local_1d8;
  undefined4 uStack_1d4;
  undefined8 uStack_1d0;
  undefined4 local_1c8;
  undefined4 uStack_1c4;
  undefined8 uStack_1c0;
  int local_1b8 [32];
  undefined1 auStack_138 [256];
  
  *param_3 = 0;
  *param_4 = 0;
  if (param_2 < 4) {
    return 2;
  }
  if ((((*param_1 != 'D') || (param_1[1] != 'B')) || (param_1[2] != 'H')) || (param_1[3] != '1')) {
    return 1;
  }
  if (param_2 < 0x10c) {
    return 2;
  }
  uVar8 = *(uint *)(param_1 + 4);
  if (0x1000000 < uVar8) {
    return 3;
  }
  uVar7 = *(uint *)(param_1 + 8);
  if (((ulonglong)uVar8 + 7 >> 3) + (ulonglong)uVar8 * 2 < (ulonglong)uVar7) {
    return 3;
  }
  iVar14 = 0;
  bVar17 = 0;
  aiStack_1fc[1] = 0;
  aiStack_1fc[2] = 0;
  uStack_1f0 = 0;
  uVar21 = 0;
  local_1e8 = 0;
  uStack_1e4 = 0;
  uStack_1e0 = 0;
  local_1d8 = 0;
  uStack_1d4 = 0;
  uStack_1d0 = 0;
  local_1c8 = 0;
  uStack_1c4 = 0;
  uStack_1c0 = 0;
  local_1b8[0] = 0;
  local_1b8[1] = 0;
  local_1b8[2] = 0;
  local_1b8[3] = 0;
  local_1b8[4] = 0;
  local_1b8[5] = 0;
  local_1b8[6] = 0;
  local_1b8[7] = 0;
  local_1b8[8] = 0;
  local_1b8[9] = 0;
  local_1b8[10] = 0;
  local_1b8[0xb] = 0;
  local_1b8[0xc] = 0;
  local_1b8[0xd] = 0;
  local_1b8[0xe] = 0;
  local_1b8[0xf] = 0;
  local_1b8[0x10] = 0;
  local_1b8[0x11] = 0;
  local_1b8[0x12] = 0;
  local_1b8[0x13] = 0;
  local_1b8[0x14] = 0;
  local_1b8[0x15] = 0;
  local_1b8[0x16] = 0;
  local_1b8[0x17] = 0;
  local_1b8[0x18] = 0;
  local_1b8[0x19] = 0;
  local_1b8[0x1a] = 0;
  local_1b8[0x1b] = 0;
  local_1b8[0x1c] = 0;
  local_1b8[0x1d] = 0;
  local_1b8[0x1e] = 0;
  local_1b8[0x1f] = 0;
  do {
    bVar2 = param_1[uVar21 + 0xc];
    if (0xf < bVar2) {
      return 4;
    }
    if (bVar2 != 0) {
      aiStack_1fc[(ulonglong)bVar2 + 1] = aiStack_1fc[(ulonglong)bVar2 + 1] + 1;
      iVar14 = iVar14 + 1;
      bVar17 = bVar2;
    }
    uVar12 = (int)uVar21 + 1;
    uVar21 = (ulonglong)uVar12;
  } while ((int)uVar12 < 0x100);
  if (iVar14 == 0) {
    if (uVar7 != 0) {
      return 4;
    }
    _Memory_00 = (void *)0x0;
    if (param_2 != 0x10c) {
      return 3;
    }
  }
  else {
    if (uVar7 == 0) {
      return 4;
    }
    if (iVar14 == 1) {
      if (bVar17 != 1) {
        return 4;
      }
    }
    else {
      if (DAT_140006000 < 5) {
        iVar14 = 0;
        iVar15 = 1;
      }
      else {
        auVar3._4_8_ = uStack_1e0;
        auVar3._0_4_ = uStack_1e4;
        auVar3._12_4_ = local_1d8;
        iVar15 = 0xd;
        auVar3 = vpsllvd_avx2(auVar3,_DAT_140004260);
        auVar4._4_8_ = uStack_1d0;
        auVar4._0_4_ = uStack_1d4;
        auVar4._12_4_ = local_1c8;
        auVar4 = vpsllvd_avx2(auVar4,_DAT_140004250);
        auVar5._4_8_ = uStack_1f0;
        auVar5._0_4_ = aiStack_1fc[2];
        auVar5._12_4_ = local_1e8;
        auVar5 = vpsllvd_avx2(auVar5,_DAT_140004270);
        iVar14 = auVar3._0_4_ + auVar4._0_4_ + auVar5._0_4_ +
                 auVar3._8_4_ + auVar4._8_4_ + auVar5._8_4_ +
                 auVar3._4_4_ + auVar4._4_4_ + auVar5._4_4_ +
                 auVar3._12_4_ + auVar4._12_4_ + auVar5._12_4_;
      }
      iVar19 = 0;
      iVar18 = 0;
      do {
        cVar6 = (char)iVar15;
        iVar19 = iVar19 + (aiStack_1fc[(longlong)iVar15 + 1] << (0xfU - cVar6 & 0x1f));
        lVar10 = (longlong)iVar15;
        iVar15 = iVar15 + 2;
        iVar18 = iVar18 + (aiStack_1fc[lVar10 + 2] << (0xeU - cVar6 & 0x1f));
      } while (iVar15 < 0xf);
      if (iVar15 < 0x10) {
        iVar14 = iVar14 + (aiStack_1fc[(longlong)iVar15 + 1] << (0xfU - (char)iVar15 & 0x1f));
      }
      if (0x8000 < iVar18 + iVar19 + iVar14) {
        return 4;
      }
    }
    iVar14 = 0;
    uVar21 = 1;
    iVar15 = 0;
    do {
      iVar14 = (iVar14 + aiStack_1fc[uVar21]) * 2;
      local_1b8[uVar21 + 0x10] = iVar15;
      local_1b8[uVar21] = iVar14;
      uVar13 = 0;
      do {
        if ((uint)(byte)param_1[uVar13 + 0xc] == (uint)uVar21) {
          lVar10 = (longlong)iVar15;
          iVar15 = iVar15 + 1;
          auStack_138[lVar10] = (char)uVar13;
        }
        uVar12 = (int)uVar13 + 1;
        uVar13 = (ulonglong)uVar12;
      } while ((int)uVar12 < 0x100);
      uVar12 = (uint)uVar21 + 1;
      uVar21 = (ulonglong)uVar12;
    } while ((int)uVar12 < 0x10);
    _Memory = malloc((ulonglong)uVar7);
    if (_Memory == (void *)0x0) {
      return 5;
    }
    uVar21 = 0;
    iVar14 = 0;
    uVar13 = 0;
    if (uVar7 != 0) {
      do {
        uVar12 = 0;
        iVar19 = 1;
        iVar15 = iVar14;
        while( true ) {
          if (param_2 - 0x10c <= uVar21) {
            free(_Memory);
            return 2;
          }
          lVar10 = uVar21 + 0x10c;
          uVar11 = uVar21 + 1;
          if (iVar15 != 7) {
            uVar11 = uVar21;
          }
          uVar21 = uVar11;
          iVar14 = 0;
          if (iVar15 != 7) {
            iVar14 = iVar15 + 1;
          }
          uVar12 = (byte)param_1[lVar10] >> (7U - (char)iVar15 & 0x1f) & 1 | uVar12 * 2;
          if (((0 < aiStack_1fc[(longlong)iVar19 + 1]) &&
              (iVar15 = local_1b8[iVar19], iVar15 <= (int)uVar12)) &&
             ((int)(uVar12 - iVar15) < aiStack_1fc[(longlong)iVar19 + 1])) break;
          iVar19 = iVar19 + 1;
          iVar15 = iVar14;
          if (0xf < iVar19) {
            free(_Memory);
            return 4;
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
          }
        }
        *(undefined1 *)(uVar13 + (longlong)_Memory) =
             auStack_138[(int)((local_1b8[(longlong)iVar19 + 0x10] - iVar15) + uVar12)];
        uVar12 = (int)uVar13 + 1;
        uVar13 = (ulonglong)uVar12;
      } while (uVar12 < uVar7);
    }
    _Memory_00 = _Memory;
    if ((iVar14 != 0) + uVar21 != param_2 - 0x10c) goto LAB_140001e2e;
  }
  _Memory = (void *)0x0;
  if ((uVar8 != 0) && (_Memory = malloc((ulonglong)uVar8), _Memory == (void *)0x0)) {
    free(_Memory_00);
    return 5;
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
  }
  uVar21 = 0;
  uVar11 = 0;
  bVar9 = false;
  uVar13 = uVar21;
  if (uVar7 == 0) {
LAB_1400023d7:
    bVar22 = (uint)uVar13 == uVar7;
LAB_1400023da:
    if ((bVar22) && ((uint)uVar11 == uVar8)) {
      free(_Memory_00);
      *param_3 = _Memory;
      *param_4 = (ulonglong)uVar8;
      return 0;
    }
  }
  else {
    do {
      if (bVar9) goto LAB_140002408;
      iVar14 = (int)uVar21;
      uVar13 = (ulonglong)(iVar14 + 1U);
      if (iVar14 + 1U < uVar7) {
        bVar17 = *(byte *)(uVar21 + (longlong)_Memory_00);
        iVar15 = 0;
        uVar12 = (uint)uVar11;
        if ((char)bVar17 < '\0') {
          if (uVar8 <= uVar12) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar12 + 1);
          uVar13 = (ulonglong)(iVar14 + 2);
LAB_140001f66:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 1;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 0x40) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002006;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002006:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 2;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 0x20) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_1400020a6;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_1400020a6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 3;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 0x10) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002146;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002146:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 4;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 8) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_1400021e6;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_1400021e6:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 5;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 4) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002286;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002286:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 6;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 2) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar2 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar2 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_140002326;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
LAB_140002326:
          uVar12 = (uint)uVar13;
          bVar22 = uVar12 == uVar7;
          if (uVar7 <= uVar12) goto LAB_1400023da;
          iVar15 = 7;
          uVar16 = (uint)uVar11;
          if ((bVar17 & 1) == 0) {
            if (uVar12 + 2 <= uVar7) {
              pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
              bVar17 = *(byte *)((ulonglong)(uVar12 + 1) + (longlong)_Memory_00);
              uVar13 = (ulonglong)(uVar12 + 2);
              uVar12 = ((bVar17 & 0xf) << 8 | (uint)*pbVar1) + 1;
              if ((uVar12 <= uVar16) && (uVar20 = (bVar17 >> 4) + 3, uVar20 + uVar16 <= uVar8)) {
                uVar16 = 0;
                if (uVar20 != 0) {
                  do {
                    uVar16 = uVar16 + 1;
                    *(undefined1 *)(uVar11 + (longlong)_Memory) =
                         *(undefined1 *)((ulonglong)((int)uVar11 - uVar12) + (longlong)_Memory);
                    uVar11 = (ulonglong)((int)uVar11 + 1);
                  } while (uVar16 < uVar20);
                }
                goto LAB_1400023c9;
              }
            }
            goto LAB_1400023b8;
          }
          if (uVar8 <= uVar16) goto LAB_1400023b8;
          *(undefined1 *)(uVar11 + (longlong)_Memory) =
               *(undefined1 *)(uVar13 + (longlong)_Memory_00);
          uVar11 = (ulonglong)(uVar16 + 1);
          uVar13 = (ulonglong)(uVar12 + 1);
        }
        else {
          if (iVar14 + 3U <= uVar7) {
            pbVar1 = (byte *)(uVar13 + (longlong)_Memory_00);
            bVar2 = *(byte *)((ulonglong)(iVar14 + 2) + (longlong)_Memory_00);
            uVar13 = (ulonglong)(iVar14 + 3U);
            uVar16 = ((bVar2 & 0xf) << 8 | (uint)*pbVar1) + 1;
            if ((uVar16 <= uVar12) &&
               (uVar20 = (bVar2 >> 4) + 3, iVar15 = 0, uVar20 + uVar12 <= uVar8)) {
              uVar12 = 0;
              if (uVar20 != 0) {
                do {
                  uVar12 = uVar12 + 1;
                  *(undefined1 *)(uVar11 + (longlong)_Memory) =
                       *(undefined1 *)((ulonglong)((int)uVar11 - uVar16) + (longlong)_Memory);
                  uVar11 = (ulonglong)((int)uVar11 + 1);
                } while (uVar12 < uVar20);
              }
              goto LAB_140001f66;
            }
          }
LAB_1400023b8:
          bVar9 = true;
          if (iVar15 == 0) goto LAB_1400023c3;
        }
      }
      else {
LAB_1400023c3:
        bVar9 = true;
      }
LAB_1400023c9:
      uVar21 = uVar13;
    } while ((uint)uVar13 < uVar7);
    if (!bVar9) goto LAB_1400023d7;
  }
LAB_140002408:
  free(_Memory_00);
LAB_140001e2e:
  free(_Memory);
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
                    /* WARNING: Read-only address (ram,0x000140004250) is written */
                    /* WARNING: Read-only address (ram,0x000140004260) is written */
                    /* WARNING: Read-only address (ram,0x000140004270) is written */
  return 3;
}

// ---- 0x140002460 FUN_140002460 (size=657) ----

undefined8 FUN_140002460(int param_1,longlong param_2)

{
  char cVar1;
  int iVar2;
  FILE *pFVar3;
  char *pcVar4;
  char *_Memory;
  size_t sVar5;
  undefined8 uVar6;
  size_t sVar7;
  size_t _NewSize;
  ulonglong local_res18;
  void *local_res20;
  
  local_res18 = 0;
  local_res20 = (void *)0x0;
  if ((param_1 != 2) ||
     (((pcVar4 = *(char **)(param_2 + 8), *pcVar4 != 'c' || (pcVar4[1] != '\0')) &&
      ((*pcVar4 != 'd' || (pcVar4[1] != '\0')))))) {
    puts("ERR usage");
    return 2;
  }
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar2 = _fileno(pFVar3);
  _setmode(iVar2,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar2 = _fileno(pFVar3);
  _setmode(iVar2,0x8000);
  _NewSize = 0x1000;
  cVar1 = **(char **)(param_2 + 8);
  pcVar4 = (char *)malloc(0x1000);
  if (pcVar4 != (char *)0x0) {
    sVar7 = 0;
    do {
      _Memory = pcVar4;
      if (sVar7 == _NewSize) {
        _NewSize = _NewSize * 2;
        _Memory = (char *)realloc(pcVar4,_NewSize);
        if (_Memory == (char *)0x0) {
          free(pcVar4);
          goto LAB_1400025a7;
        }
      }
      pFVar3 = (FILE *)__acrt_iob_func(0);
      sVar5 = fread(_Memory + sVar7,1,_NewSize - sVar7,pFVar3);
      sVar7 = sVar7 + sVar5;
      pcVar4 = _Memory;
    } while (sVar5 != 0);
    if (_Memory != (char *)0x0) {
      if (cVar1 != 'c') {
        uVar6 = FUN_140001a30(_Memory,sVar7,&local_res20,&local_res18);
        iVar2 = (int)uVar6;
LAB_1400025d6:
        free(_Memory);
        if (iVar2 == 0) {
          if (local_res18 != 0) {
            pFVar3 = (FILE *)__acrt_iob_func(1);
            fwrite(local_res20,1,local_res18,pFVar3);
          }
          free(local_res20);
          return 0;
        }
        if (iVar2 == 1) {
          puts("ERR magic");
          return 2;
        }
        if (iVar2 == 2) {
          puts("ERR trunc");
          return 2;
        }
        if (iVar2 != 3) {
          if (iVar2 == 4) {
            puts("ERR code");
            return 4;
          }
          if (iVar2 != 5) {
            puts("ERR code");
            return 4;
          }
          puts("ERR mem");
          return 3;
        }
        puts("ERR len");
        return 3;
      }
      if (sVar7 < 0x1000001) {
        uVar6 = FUN_1400017f0((longlong)_Memory,sVar7,&local_res20,(longlong *)&local_res18);
        iVar2 = (int)uVar6;
        goto LAB_1400025d6;
      }
      free(_Memory);
      pcVar4 = "ERR len";
      goto LAB_14000257e;
    }
  }
LAB_1400025a7:
  pcVar4 = "ERR mem";
LAB_14000257e:
  puts(pcVar4);
  return 3;
}

// ---- 0x140002700 FUN_140002700 (size=173) ----

void * FUN_140002700(size_t *param_1)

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

