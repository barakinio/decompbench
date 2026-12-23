// ---- 0x140001070 FUN_140001070 (size=480) ----

void FUN_140001070(int param_1,longlong param_2)

{
  byte *pbVar1;
  byte bVar2;
  char *_Str;
  size_t sVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  undefined1 auStack_58 [40];
  byte abStack_30 [24];
  ulonglong local_18;
  
  local_18 = DAT_140003000 ^ (ulonglong)auStack_58;
  if (param_1 != 2) {
    puts("ERR usage");
    FUN_140001260(local_18 ^ (ulonglong)auStack_58);
    return;
  }
  _Str = *(char **)(param_2 + 8);
  sVar3 = strlen(_Str);
  if (((sVar3 == 0) || ((sVar3 & 1) != 0)) || (0x28 < sVar3)) {
LAB_140001227:
    puts("ERR hex");
  }
  else {
    uVar8 = sVar3 >> 1;
    uVar6 = 0;
    if (uVar8 != 0) {
      do {
        bVar2 = _Str[uVar6 * 2];
        if (bVar2 - 0x30 < 10) {
          iVar4 = bVar2 - 0x30;
        }
        else if (bVar2 - 0x61 < 6) {
          iVar4 = bVar2 - 0x57;
        }
        else if (bVar2 - 0x41 < 6) {
          iVar4 = bVar2 - 0x37;
        }
        else {
          iVar4 = -1;
        }
        bVar2 = _Str[uVar6 * 2 + 1];
        if (bVar2 - 0x30 < 10) {
          iVar5 = bVar2 - 0x30;
        }
        else if (bVar2 - 0x61 < 6) {
          iVar5 = bVar2 - 0x57;
        }
        else if (bVar2 - 0x41 < 6) {
          iVar5 = bVar2 - 0x37;
        }
        else {
          iVar5 = -1;
        }
        if ((iVar4 < 0) || (iVar5 < 0)) goto LAB_140001227;
        abStack_30[uVar6] = (char)iVar4 << 4 | (byte)iVar5;
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar8);
      uVar9 = 0;
      iVar4 = 0;
      uVar6 = 0;
      do {
        if ((9 < uVar6) || ((bVar2 = abStack_30[uVar6], iVar4 == 0x3f && (1 < (bVar2 & 0x7f)))))
        break;
        uVar9 = uVar9 | (ulonglong)(bVar2 & 0x7f) << ((byte)iVar4 & 0x3f);
        if (-1 < (char)bVar2) {
          if (((uVar6 == 0) || (bVar2 != 0)) && (uVar6 != 0xffffffffffffffff)) {
            uVar6 = 0;
            uVar7 = 0x9e3779b97f4a7c15;
            do {
              pbVar1 = abStack_30 + uVar6;
              uVar6 = uVar6 + 1;
              uVar7 = (uVar7 ^ *pbVar1) * 0x100000001b3;
            } while (uVar6 < uVar8);
            FUN_140001010("%llu %016llx\n",uVar9,uVar7,uVar8);
            goto LAB_140001239;
          }
          break;
        }
        iVar4 = iVar4 + 7;
        uVar6 = uVar6 + 1;
      } while (uVar6 < uVar8);
    }
    puts("ERR varint");
  }
LAB_140001239:
  FUN_140001260(local_18 ^ (ulonglong)auStack_58);
  return;
}

