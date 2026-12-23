// ---- 0x140001000 FUN_140001000 (size=1577) ----

uint FUN_140001000(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4,
                  int *param_5,undefined4 *param_6)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar7;
  size_t sVar8;
  byte *pbVar9;
  ulonglong uVar10;
  int iVar12;
  byte *_Str;
  undefined1 uVar13;
  undefined2 uVar15;
  longlong lVar16;
  byte *pbVar17;
  longlong lVar18;
  int iVar19;
  ulonglong uVar20;
  bool bVar21;
  uint local_be8;
  int local_be4;
  byte *local_bd8 [2];
  byte local_bc8 [256];
  char local_ac8 [24];
  uint auStack_ab0 [668];
  ulonglong uVar11;
  undefined1 uVar14;
  
  iVar19 = 0;
  local_be4 = 0;
  *param_5 = 0;
  *param_6 = 0;
  do {
    uVar7 = 0;
    iVar12 = 0;
    local_be8 = 0;
    uVar6 = 0;
    if (param_2 != 0) {
      do {
        iVar12 = iVar12 + 1;
        uVar10 = 0;
        for (uVar20 = uVar7; (uVar20 < param_2 && (*(byte *)(param_1 + uVar20) != 10));
            uVar20 = uVar20 + 1) {
          if (0xff < uVar10 + 1) goto LAB_140001617;
          local_bc8[uVar10] = *(byte *)(param_1 + uVar20);
          uVar10 = uVar10 + 1;
        }
        local_bc8[uVar10] = 0;
        uVar7 = uVar20 + 1;
        if (param_2 <= uVar20) {
          uVar7 = uVar20;
        }
        uVar20 = 0;
        if (uVar10 != 0) {
          do {
            if ((local_bc8[uVar20] == 0x3b) || (local_bc8[uVar20] == 0x23)) {
              local_bc8[uVar20] = 0;
              break;
            }
            uVar20 = uVar20 + 1;
          } while (uVar20 < uVar10);
        }
        _Str = local_bc8;
        while ((*_Str < 0x21 && ((0x100002600U >> ((longlong)(char)*_Str & 0x3fU) & 1) != 0))) {
          _Str = _Str + 1;
        }
        sVar8 = strlen((char *)_Str);
        pbVar9 = _Str + sVar8;
        while (pbVar17 = pbVar9, _Str < pbVar17) {
          if ((0x20 < pbVar17[-1]) ||
             (pbVar9 = pbVar17 + -1,
             (0x100002600U >> ((longlong)(char)pbVar17[-1] & 0x3fU) & 1) == 0)) break;
        }
        *pbVar17 = 0;
        if (*_Str != 0) {
          pbVar9 = (byte *)strchr((char *)_Str,0x3a);
          if (pbVar9 != (byte *)0x0) {
            *pbVar9 = 0;
            if ((*_Str == 0) || ((iVar3 = isalpha((uint)*_Str), iVar3 == 0 && (*_Str != 0x5f))))
            goto LAB_140001617;
            lVar16 = 1;
            bVar2 = _Str[1];
            while (bVar2 != 0) {
              iVar3 = isalnum((uint)_Str[lVar16]);
              if ((iVar3 == 0) && (_Str[lVar16] != 0x5f)) goto LAB_140001617;
              lVar16 = lVar16 + 1;
              bVar2 = _Str[lVar16];
            }
            sVar8 = strlen((char *)_Str);
            if (0x17 < sVar8) goto LAB_140001617;
            if (local_be4 == 0) {
              if (0x5f < iVar19) goto LAB_140001617;
              lVar16 = (longlong)iVar19;
              strcpy(local_ac8 + lVar16 * 0x1c,(char *)_Str);
              iVar19 = iVar19 + 1;
              auStack_ab0[lVar16 * 7] = local_be8;
            }
            do {
              _Str = pbVar9 + 1;
              if (0x20 < *_Str) break;
              pbVar9 = _Str;
            } while ((0x100002600U >> ((longlong)(char)*_Str & 0x3fU) & 1) != 0);
            sVar8 = strlen((char *)_Str);
            pbVar9 = _Str + sVar8;
            while (pbVar17 = pbVar9, _Str < pbVar17) {
              if ((0x20 < pbVar17[-1]) ||
                 (pbVar9 = pbVar17 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar17[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar17 = 0;
            if (*_Str == 0) goto LAB_1400015c6;
          }
          bVar2 = *_Str;
          pbVar9 = _Str;
          while (((bVar2 != 0 && (bVar2 != 0x20)) && (bVar2 != 9))) {
            pbVar17 = pbVar9 + 1;
            pbVar9 = pbVar9 + 1;
            bVar2 = *pbVar17;
          }
          if (*pbVar9 == 0) {
            bVar2 = 0;
          }
          else {
            *pbVar9 = 0;
            do {
              pbVar9 = pbVar9 + 1;
              if (0x20 < *pbVar9) break;
            } while ((0x100002600U >> ((longlong)(char)*pbVar9 & 0x3fU) & 1) != 0);
            sVar8 = strlen((char *)pbVar9);
            pbVar17 = pbVar9 + sVar8;
            while (pbVar1 = pbVar17, pbVar9 < pbVar1) {
              if ((0x20 < pbVar1[-1]) ||
                 (pbVar17 = pbVar1 + -1,
                 (0x100002600U >> ((longlong)(char)pbVar1[-1] & 0x3fU) & 1) == 0)) break;
            }
            *pbVar1 = 0;
            bVar2 = *pbVar9;
          }
          pbVar17 = (byte *)0x0;
          if (bVar2 != 0) {
            pbVar17 = pbVar9;
          }
          iVar3 = 0;
          while( true ) {
            lVar16 = (longlong)iVar3;
            iVar4 = strcmp((char *)_Str,(&PTR_DAT_140003270)[lVar16 * 2]);
            if (iVar4 == 0) break;
            iVar3 = iVar3 + 1;
            if (0x1d < iVar3) {
              *param_5 = iVar12;
              return 0;
            }
          }
          if (iVar3 < 0) goto LAB_140001617;
          iVar3 = (&DAT_14000327c)[lVar16 * 4];
          uVar10 = 0;
          uVar6 = 0;
          uVar15 = 0;
          if (iVar3 == 0) {
            if (pbVar17 != (byte *)0x0) goto LAB_140001617;
            lVar18 = 1;
          }
          else if (iVar3 - 1U < 2) {
            if (pbVar17 == (byte *)0x0) goto LAB_140001617;
            local_bd8[0] = (byte *)0x0;
            if (((*pbVar17 < 0x2e) &&
                ((0x280000000001U >> ((longlong)(char)*pbVar17 & 0x3fU) & 1) != 0)) ||
               ((uVar10 = strtoull(pbVar17,local_bd8,0), local_bd8[0] == pbVar17 ||
                (*local_bd8[0] != 0)))) goto LAB_140001617;
            uVar20 = 0xffff;
            iVar4 = (&DAT_140003278)[lVar16 * 4];
            if ((1 < iVar4 - 1U) && (uVar20 = 0xffff, iVar3 == 1)) {
              uVar20 = 0xf;
            }
            if (uVar20 < uVar10) goto LAB_140001617;
            if (iVar4 == 1) {
              bVar21 = 0xff < uVar10;
            }
            else {
              if (iVar4 == 2) {
                lVar18 = 3;
                goto LAB_1400014e3;
              }
              bVar21 = iVar3 != 1;
            }
            lVar18 = (ulonglong)bVar21 + 2;
          }
          else {
            if (((pbVar17 == (byte *)0x0) || (*pbVar17 == 0)) ||
               ((iVar4 = isalpha((uint)*pbVar17), iVar4 == 0 && (*pbVar17 != 0x5f))))
            goto LAB_140001617;
            lVar18 = 1;
            bVar2 = pbVar17[1];
            while (bVar2 != 0) {
              iVar4 = isalnum((uint)pbVar17[lVar18]);
              if ((iVar4 == 0) && (pbVar17[lVar18] != 0x5f)) goto LAB_140001617;
              lVar18 = lVar18 + 1;
              bVar2 = pbVar17[lVar18];
            }
            if (local_be4 == 1) {
              iVar4 = 0;
              if (iVar19 < 1) goto LAB_140001617;
              while( true ) {
                iVar5 = strcmp(local_ac8 + (longlong)iVar4 * 0x1c,(char *)pbVar17);
                if (iVar5 == 0) break;
                iVar4 = iVar4 + 1;
                if (iVar19 <= iVar4) {
                  *param_5 = iVar12;
                  return 0;
                }
              }
              uVar6 = auStack_ab0[(longlong)iVar4 * 7];
              if (0xffff < uVar6) goto LAB_140001617;
            }
            uVar15 = (undefined2)uVar6;
            lVar18 = 3;
          }
LAB_1400014e3:
          if (local_be4 == 1) {
            uVar20 = (ulonglong)local_be8;
            if (param_4 < lVar18 + uVar20) {
              *param_6 = 1;
              goto LAB_140001617;
            }
            *(undefined1 *)(uVar20 + param_3) = *(undefined1 *)(&DAT_140003278 + lVar16 * 4);
            uVar6 = local_be8 + 1;
            uVar11 = (ulonglong)uVar6;
            uVar13 = (undefined1)uVar10;
            uVar14 = (undefined1)(uVar10 >> 8);
            if ((&DAT_140003278)[lVar16 * 4] == 1) {
              if (lVar18 != 2) {
                *(undefined1 *)(uVar20 + param_3) = 2;
                *(undefined1 *)((ulonglong)(local_be8 + 2) + param_3) = uVar14;
              }
              *(undefined1 *)(param_3 + uVar11) = uVar13;
            }
            else if ((&DAT_140003278)[lVar16 * 4] == 2) {
              *(undefined1 *)(uVar11 + param_3) = uVar13;
              *(undefined1 *)((ulonglong)(local_be8 + 2) + param_3) = uVar14;
            }
            else if (iVar3 == 1) {
              *(undefined1 *)(param_3 + uVar11) = uVar13;
            }
            else if (iVar3 == 2) {
              *(undefined1 *)(param_3 + (ulonglong)uVar6) = uVar13;
              *(undefined1 *)((ulonglong)(local_be8 + 2) + param_3) = uVar14;
            }
            else {
              *(char *)(param_3 + (ulonglong)uVar6) = (char)uVar15;
              *(char *)((ulonglong)(local_be8 + 2) + param_3) = (char)((ushort)uVar15 >> 8);
            }
          }
          local_be8 = local_be8 + (int)lVar18;
          if (0xffff < local_be8) {
LAB_140001617:
            *param_5 = iVar12;
            return 0;
          }
        }
LAB_1400015c6:
        uVar6 = local_be8;
      } while (uVar7 < param_2);
    }
    local_be4 = local_be4 + 1;
    if (1 < local_be4) {
      return uVar6;
    }
  } while( true );
}

// ---- 0x140001630 FUN_140001630 (size=1209) ----

undefined8 FUN_140001630(longlong param_1,ulonglong param_2,undefined *param_3,undefined8 param_4)

{
  ulonglong *puVar1;
  ushort *puVar2;
  byte bVar3;
  ulonglong uVar4;
  ushort uVar5;
  uint uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  ulonglong uVar12;
  bool bVar13;
  ulonglong local_9c8 [272];
  uint auStack_148 [66];
  
  uVar7 = 0;
  uVar12 = 0;
  uVar8 = 0;
  local_9c8[0] = 0;
  local_9c8[1] = 0;
  local_9c8[2] = 0;
  local_9c8[3] = 0;
  local_9c8[4] = 0;
  local_9c8[5] = 0;
  local_9c8[6] = 0;
  local_9c8[7] = 0;
  local_9c8[8] = 0;
  local_9c8[9] = 0;
  local_9c8[10] = 0;
  local_9c8[0xb] = 0;
  local_9c8[0xc] = 0;
  local_9c8[0xd] = 0;
  local_9c8[0xe] = 0;
  local_9c8[0xf] = 0;
  if (param_2 != 0) {
    do {
      bVar3 = *(byte *)(uVar8 + param_1);
      if (0x1d < bVar3) {
        return 6;
      }
      uVar9 = uVar8 + 1;
      uVar6 = (uint)uVar7;
      uVar11 = (uint)uVar12;
      switch(bVar3) {
      case 0:
        return 0;
      case 1:
        if (param_2 < uVar8 + 2) {
          return 1;
        }
        if (0xff < uVar6) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = (ulonglong)*(byte *)(uVar9 + param_1);
        uVar7 = (ulonglong)(uVar6 + 1);
        uVar9 = uVar8 + 2;
        break;
      case 2:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        if (0xff < uVar6) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = (ulonglong)*(ushort *)(uVar9 + param_1);
        uVar7 = (ulonglong)(uVar6 + 1);
        uVar9 = uVar8 + 3;
        break;
      case 3:
        if (0xfe < uVar6 - 1) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        uVar7 = (ulonglong)(uVar6 + 1);
        break;
      case 4:
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        break;
      default:
        if (uVar6 < 2) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        uVar8 = local_9c8[uVar7 + 0x10];
        uVar4 = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        puVar1 = local_9c8 + (ulonglong)(uVar6 - 2) + 0x10;
        switch(bVar3) {
        case 5:
          *puVar1 = uVar4 + uVar8;
          break;
        case 6:
          *puVar1 = uVar4 - uVar8;
          break;
        case 7:
          *puVar1 = uVar4 * uVar8;
          break;
        case 8:
          if (uVar8 == 0) {
            return 3;
          }
          *puVar1 = uVar4 / uVar8;
          break;
        case 9:
          if (uVar8 == 0) {
            return 3;
          }
          *puVar1 = uVar4 % uVar8;
          break;
        default:
          *puVar1 = (ulonglong)(uVar4 == uVar8);
          break;
        case 0xb:
          *puVar1 = uVar4 & uVar8;
          break;
        case 0xc:
          *puVar1 = uVar4 | uVar8;
          break;
        case 0xd:
          *puVar1 = uVar4 ^ uVar8;
          break;
        case 0xe:
          uVar10 = 0;
          if (uVar8 < 0x40) {
            uVar10 = uVar4 << ((byte)uVar8 & 0x3f);
          }
          *puVar1 = uVar10;
          break;
        case 0xf:
          uVar10 = 0;
          if (uVar8 < 0x40) {
            uVar10 = uVar4 >> ((byte)uVar8 & 0x3f);
          }
          *puVar1 = uVar10;
          break;
        case 0x11:
          *puVar1 = (ulonglong)(uVar4 < uVar8);
        }
        break;
      case 10:
        if (uVar6 == 0) {
          return 2;
        }
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = -local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        break;
      case 0x10:
        if (uVar6 == 0) {
          return 2;
        }
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = ~local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        break;
      case 0x13:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        uVar5 = CONCAT11(*(undefined1 *)(uVar8 + 2 + param_1),*(undefined1 *)(uVar9 + param_1));
joined_r0x00014000192a:
        uVar9 = (ulonglong)uVar5;
        if (param_2 < uVar5) {
          return 1;
        }
        break;
      case 0x14:
      case 0x15:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        puVar2 = (ushort *)(uVar9 + param_1);
        if (bVar3 == 0x14) {
          bVar13 = local_9c8[uVar7 + 0x10] == 0;
        }
        else {
          bVar13 = local_9c8[uVar7 + 0x10] != 0;
        }
        uVar9 = uVar8 + 3;
        if (bVar13) {
          uVar5 = *puVar2;
          goto joined_r0x00014000192a;
        }
        break;
      case 0x16:
        if (param_2 < uVar8 + 2) {
          return 1;
        }
        if (0xf < *(byte *)(uVar9 + param_1)) {
          return 5;
        }
        if (0xff < uVar6) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = local_9c8[*(byte *)(uVar9 + param_1)];
        uVar7 = (ulonglong)(uVar6 + 1);
        uVar9 = uVar8 + 2;
        break;
      case 0x17:
        if (param_2 < uVar8 + 2) {
          return 1;
        }
        if (0xf < *(byte *)(uVar9 + param_1)) {
          return 5;
        }
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        local_9c8[*(byte *)(uVar9 + param_1)] = local_9c8[uVar7 + 0x10];
        uVar9 = uVar8 + 2;
        break;
      case 0x18:
        if (uVar6 == 0) {
          return 2;
        }
        uVar7 = (ulonglong)(uVar6 - 1);
        if (param_3 != (undefined *)0x0) {
          (*(code *)param_3)(param_4,local_9c8[uVar7 + 0x10]);
        }
        break;
      case 0x19:
        if (param_2 < uVar8 + 3) {
          return 1;
        }
        uVar9 = (ulonglong)
                CONCAT11(*(undefined1 *)(uVar8 + 2 + param_1),*(undefined1 *)(uVar9 + param_1));
        if (param_2 < uVar9) {
          return 1;
        }
        if (0x3f < uVar11) {
          return 4;
        }
        auStack_148[uVar12] = (int)uVar8 + 3;
        uVar12 = (ulonglong)(uVar11 + 1);
        break;
      case 0x1a:
        if (uVar11 == 0) {
          return 4;
        }
        uVar12 = (ulonglong)(uVar11 - 1);
        uVar9 = (ulonglong)auStack_148[uVar12];
        break;
      case 0x1b:
        if (uVar6 < 2) {
          return 2;
        }
        uVar8 = local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 2) + 0x10] = uVar8;
        break;
      case 0x1c:
        if (0xfd < uVar6 - 2) {
          return 2;
        }
        local_9c8[uVar7 + 0x10] = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        uVar7 = (ulonglong)(uVar6 + 1);
        break;
      case 0x1d:
        if (uVar6 < 3) {
          return 2;
        }
        uVar8 = local_9c8[(ulonglong)(uVar6 - 3) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 3) + 0x10] = local_9c8[(ulonglong)(uVar6 - 2) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 2) + 0x10] = local_9c8[(ulonglong)(uVar6 - 1) + 0x10];
        local_9c8[(ulonglong)(uVar6 - 1) + 0x10] = uVar8;
      }
      uVar8 = uVar9;
    } while (uVar9 < param_2);
  }
  return 1;
}

// ---- 0x140001BB0 FUN_140001bb0 (size=721) ----

undefined8 FUN_140001bb0(int param_1,longlong param_2)

{
  int iVar1;
  uint uVar2;
  FILE *pFVar3;
  void *pvVar4;
  void *_Memory;
  undefined4 extraout_var;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  void *pvVar8;
  undefined8 uVar9;
  int local_res8 [4];
  undefined8 local_res18;
  size_t local_res20;
  
  pFVar3 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  pFVar3 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar3);
  _setmode(iVar1,0x8000);
  if (param_1 != 2) {
LAB_140001e67:
    puts("ERR usage");
    return 2;
  }
  lVar6 = 0;
  lVar7 = lVar6;
  do {
    lVar5 = lVar7 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar7) != (&DAT_1400034f8)[lVar7])
    goto LAB_140001d50;
    lVar7 = lVar5;
  } while (lVar5 != 4);
  local_res20 = 0;
  pvVar4 = FUN_140001f00(&local_res20);
  local_res18 = (ulonglong)local_res18._4_4_ << 0x20;
  local_res8[0] = 0;
  if (pvVar4 == (void *)0x0) goto LAB_140001c72;
  _Memory = malloc(0x10000);
  if (_Memory == (void *)0x0) {
    free(pvVar4);
    goto LAB_140001c72;
  }
  uVar9 = 0x10000;
  pvVar8 = _Memory;
  uVar2 = FUN_140001000((longlong)pvVar4,local_res20,(longlong)_Memory,0x10000,(int *)&local_res18,
                        local_res8);
  if (CONCAT44(extraout_var,uVar2) != 0) {
LAB_140001cc9:
    pFVar3 = (FILE *)__acrt_iob_func(1);
    fwrite(_Memory,1,CONCAT44(extraout_var,uVar2),pFVar3);
    free(pvVar4);
    free(_Memory);
    return 0;
  }
  if ((int)local_res18 == 0) {
    if (local_res8[0] == 0) goto LAB_140001cc9;
  }
  else if (local_res8[0] == 0) {
    FUN_140001e90("ERR asm %d\n",local_res18 & 0xffffffff,pvVar8,uVar9);
    goto LAB_140001d26;
  }
  puts("ERR big");
LAB_140001d26:
  free(pvVar4);
  free(_Memory);
  return 2;
  while (lVar6 = lVar7, lVar7 != 4) {
LAB_140001d50:
    lVar7 = lVar6 + 1;
    if (*(char *)(*(longlong *)(param_2 + 8) + lVar6) != (&DAT_14000351c)[lVar6])
    goto LAB_140001e67;
  }
  local_res18 = 0;
  pvVar4 = FUN_140001f00(&local_res18);
  if (pvVar4 != (void *)0x0) {
    uVar9 = FUN_140001630((longlong)pvVar4,local_res18,&LAB_140001ef0,0);
    free(pvVar4);
    iVar1 = (int)uVar9;
    if (iVar1 == 0) {
      return 0;
    }
    if (iVar1 == 1) {
      puts("ERR ip");
      return 4;
    }
    if (iVar1 == 2) {
      puts("ERR stack");
      return 5;
    }
    if (iVar1 != 3) {
      if (iVar1 == 4) {
        puts("ERR call");
        return 5;
      }
      if (iVar1 != 5) {
        puts("ERR op");
        return 2;
      }
      puts("ERR local");
      return 2;
    }
    puts("ERR div");
    return 6;
  }
LAB_140001c72:
  puts("ERR mem");
  return 3;
}

// ---- 0x140001F00 FUN_140001f00 (size=173) ----

void * FUN_140001f00(size_t *param_1)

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

