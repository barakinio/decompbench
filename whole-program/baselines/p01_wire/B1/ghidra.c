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

// ---- 0x1400010C0 FUN_1400010c0 (size=451) ----

undefined8
FUN_1400010c0(byte *param_1,ulonglong param_2,longlong *param_3,byte *param_4,byte *param_5,
             void *param_6,ulonglong *param_7)

{
  longlong lVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  undefined8 uVar5;
  byte bVar6;
  ulonglong uVar7;
  ulonglong _Size;
  bool bVar8;
  
  if (param_2 == 0) {
    return 3;
  }
  bVar2 = *param_1;
  if ((bVar2 & 0xc0) == 0) {
    if (5 < (bVar2 & 7)) {
      return 2;
    }
    if (param_2 < 2) {
      return 3;
    }
    _Size = 0;
    bVar6 = 0;
    uVar7 = 0;
    if (param_2 != 1) {
      while (uVar7 < 5) {
        bVar3 = param_1[uVar7 + 1];
        _Size = _Size | (ulonglong)(bVar3 & 0x7f) << (bVar6 & 0x3f);
        if (-1 < (char)bVar3) {
          if ((uVar7 != 0) && (bVar3 == 0)) {
            return 1;
          }
          if (uVar7 == 0xffffffffffffffff) {
            return 1;
          }
          if (_Size < 0x10001) {
            bVar8 = (bool)(bVar2 >> 5 & 1);
            if (0xff < _Size != bVar8) {
              return 1;
            }
            lVar1 = uVar7 + 2;
            if (param_2 - lVar1 < _Size) {
              return 3;
            }
            if ((param_2 - lVar1) - _Size < 2) {
              return 3;
            }
            uVar7 = lVar1 + _Size;
            sVar4 = FUN_140001000((longlong)param_1,uVar7);
            if (sVar4 == CONCAT11(param_1[uVar7 + 1],param_1[uVar7])) {
              if (_Size != 0) {
                memcpy(param_6,param_1 + lVar1,_Size);
              }
              *param_4 = bVar2 & 7;
              *param_5 = (bVar8 * '\x02' | bVar2 >> 4 & 1) * '\x02' | bVar2 >> 3 & 1;
              *param_7 = _Size;
              *param_3 = uVar7 + 2;
              uVar5 = 0;
            }
            else {
              uVar5 = 4;
            }
            return uVar5;
          }
          return 5;
        }
        bVar6 = bVar6 + 7;
        uVar7 = uVar7 + 1;
        if (param_2 - 1 <= uVar7) {
          return 1;
        }
      }
    }
  }
  return 1;
}

// ---- 0x140001290 FUN_140001290 (size=246) ----

longlong FUN_140001290(byte param_1,byte param_2,byte param_3,void *param_4,ulonglong param_5,
                      byte *param_6)

{
  longlong lVar1;
  byte bVar2;
  undefined2 uVar3;
  ulonglong uVar4;
  byte bVar5;
  longlong lVar6;
  
  if ((((param_1 < 6) && (param_2 < 2)) && (param_3 < 2)) && (param_5 < 0x10001)) {
    bVar2 = 0;
    if (0xff < param_5) {
      bVar2 = 0x20;
    }
    *param_6 = ((param_3 & 1) * '\x02' | param_2 & 1) << 3 | bVar2 | param_1 & 7;
    uVar4 = param_5;
    lVar1 = 0;
    do {
      lVar6 = lVar1;
      lVar1 = lVar6 + 1;
      bVar5 = (byte)uVar4 & 0x7f;
      uVar4 = uVar4 >> 7;
      bVar2 = bVar5 | 0x80;
      if (uVar4 == 0) {
        bVar2 = bVar5;
      }
      param_6[lVar1] = bVar2;
    } while (uVar4 != 0);
    uVar4 = lVar6 + 2;
    if (param_5 != 0) {
      memcpy(param_6 + uVar4,param_4,param_5);
      uVar4 = uVar4 + param_5;
    }
    uVar3 = FUN_140001000((longlong)param_6,uVar4);
    param_6[uVar4] = (byte)uVar3;
    param_6[uVar4 + 1] = (byte)((ushort)uVar3 >> 8);
    return uVar4 + 2;
  }
  return 0;
}

// ---- 0x140001390 FUN_140001390 (size=101) ----

longlong FUN_140001390(longlong param_1,ulonglong param_2,ulonglong *param_3)

{
  byte bVar1;
  ulonglong uVar2;
  byte bVar3;
  ulonglong uVar4;
  
  uVar4 = 0;
  bVar3 = 0;
  uVar2 = 0;
  if (param_2 != 0) {
    do {
      if (4 < uVar2) {
        return 0;
      }
      bVar1 = *(byte *)(param_1 + uVar2);
      uVar4 = uVar4 | (ulonglong)(bVar1 & 0x7f) << (bVar3 & 0x3f);
      if (-1 < (char)bVar1) {
        if ((uVar2 != 0) && (bVar1 == 0)) {
          return 0;
        }
        *param_3 = uVar4;
        return uVar2 + 1;
      }
      bVar3 = bVar3 + 7;
      uVar2 = uVar2 + 1;
    } while (uVar2 < param_2);
  }
  return 0;
}

// ---- 0x140001490 FUN_140001490 (size=526) ----

ulonglong FUN_140001490(void)

{
  size_t sVar1;
  int iVar2;
  void *_Memory;
  void *_Memory_00;
  ulonglong uVar3;
  char *_Str;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  size_t local_res8;
  byte local_res10 [8];
  ulonglong local_res18;
  longlong local_res20;
  
  uVar5 = 0;
  local_res8 = 0;
  _Memory = FUN_140001e00(&local_res8);
  _Memory_00 = malloc(0x10000);
  sVar1 = local_res8;
  if ((_Memory == (void *)0x0) || (_Memory_00 == (void *)0x0)) {
    free(_Memory);
    free(_Memory_00);
    puts("ERR mem");
    return 3;
  }
  uVar6 = uVar5;
  if (local_res8 != 0) {
    do {
      local_res20 = 0;
      local_res18 = 0;
      local_res10[0] = 0;
      local_res8 = local_res8 & 0xffffffffffffff00;
      uVar3 = FUN_1400010c0((byte *)((longlong)_Memory + uVar6),sVar1 - uVar6,&local_res20,
                            local_res10,(byte *)&local_res8,_Memory_00,&local_res18);
      iVar2 = (int)uVar3;
      if (iVar2 != 0) {
        _Str = "ERR type";
        if (iVar2 != 2) {
          _Str = "ERR hdr";
        }
        if (iVar2 == 3) {
          _Str = "ERR trunc";
          uVar5 = 4;
        }
        else if (iVar2 == 4) {
          _Str = "ERR crc";
          uVar5 = 3;
        }
        else if (iVar2 == 5) {
          _Str = "ERR len";
          uVar5 = uVar3 & 0xffffffff;
        }
        else {
          uVar5 = 2;
        }
        puts(_Str);
        break;
      }
      uVar7 = local_res8 & 0xff;
      uVar3 = local_res18;
      FUN_140001da0("type=%u flags=%u len=%zu data=",(ulonglong)local_res10[0],uVar7,local_res18);
      if (local_res18 == 0) {
        putchar(0x2d);
      }
      else {
        uVar4 = uVar5;
        if (local_res18 != 0) {
          do {
            FUN_140001da0(&DAT_1400032e0,(ulonglong)*(byte *)((longlong)_Memory_00 + uVar4),uVar7,
                          uVar3);
            uVar4 = uVar4 + 1;
          } while (uVar4 < local_res18);
        }
      }
      putchar(10);
      uVar6 = uVar6 + local_res20;
    } while (uVar6 < sVar1);
  }
  free(_Memory);
  free(_Memory_00);
  return uVar5;
}

// ---- 0x1400016A0 FUN_1400016a0 (size=1006) ----

char * FUN_1400016a0(void)

{
  byte bVar1;
  char *pcVar2;
  longlong lVar3;
  longlong lVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  void *_Memory;
  byte *pbVar8;
  FILE *pFVar9;
  char *pcVar10;
  size_t _Count;
  int iVar11;
  FILE *pFVar12;
  int iVar13;
  char *pcVar14;
  char *pcVar15;
  FILE *pFVar16;
  FILE *in_R9;
  char *pcVar17;
  char *local_res8;
  FILE *local_res10;
  byte *local_res18;
  longlong local_98 [6];
  char *local_68 [6];
  
  pcVar17 = (char *)0x0;
  local_res8 = (char *)0x0;
  _Memory = FUN_140001e00((size_t *)&local_res8);
  pbVar8 = (byte *)malloc(0x10008);
  local_res18 = pbVar8;
  pFVar9 = (FILE *)malloc(0x10000);
  pcVar2 = local_res8;
  local_res10 = pFVar9;
  if (((_Memory == (void *)0x0) || (pbVar8 == (byte *)0x0)) || (pFVar9 == (FILE *)0x0)) {
    free(_Memory);
    free(pbVar8);
    free(pFVar9);
    puts("ERR mem");
    return (char *)0x3;
  }
  pcVar10 = pcVar17;
  pcVar14 = pcVar17;
  if (local_res8 != (char *)0x0) {
    do {
      pFVar9 = (FILE *)0x0;
      pcVar17 = pcVar17 + 1;
      for (pcVar14 = pcVar10;
          (pcVar14 < pcVar2 && (*(char *)((longlong)_Memory + (longlong)pcVar14) != '\n'));
          pcVar14 = pcVar14 + 1) {
      }
      pcVar15 = pcVar14;
      if (pcVar14 < pcVar2) {
        pcVar15 = pcVar14 + 1;
      }
      if (pcVar10 < pcVar14) {
        if ((pcVar14 + -1)[(longlong)_Memory] == '\r') {
          pcVar14 = pcVar14 + -1;
          goto LAB_14000177b;
        }
LAB_140001781:
        pFVar16 = pFVar9;
        if (pcVar10 < pcVar14) {
          while (pFVar16 < (FILE *)0x6) {
            while (*(char *)((longlong)_Memory + (longlong)pcVar10) == ' ') {
              pcVar10 = pcVar10 + 1;
              if (pcVar14 <= pcVar10) goto LAB_1400017d5;
            }
            local_68[(longlong)pFVar16] = (char *)((longlong)_Memory + (longlong)pcVar10);
            local_98[(longlong)pFVar16] = 0;
            pFVar12 = pFVar9;
            do {
              if (*(char *)((longlong)_Memory + (longlong)pcVar10) == ' ') break;
              pFVar12 = (FILE *)((longlong)&pFVar12->_ptr + 1);
              pcVar10 = pcVar10 + 1;
              local_98[(longlong)pFVar16] = (longlong)pFVar12;
            } while (pcVar10 < pcVar14);
            pFVar16 = (FILE *)((longlong)&pFVar16->_ptr + 1);
            if (pcVar14 <= pcVar10) break;
          }
LAB_1400017d5:
          pFVar9 = pFVar16;
          lVar3 = local_98[0];
          if (pFVar9 == (FILE *)0x4) {
            pFVar9 = (FILE *)0xa;
            local_68[0][local_98[0]] = '\0';
            uVar5 = strtoul(local_68[0],&local_res8,10);
            lVar4 = local_98[1];
            if (((*local_res8 == '\0') && (lVar3 != 0)) && (uVar5 < 6)) {
              pFVar9 = (FILE *)0xa;
              local_68[1][local_98[1]] = '\0';
              uVar6 = strtoul(local_68[1],&local_res8,10);
              lVar3 = local_98[2];
              if (((*local_res8 == '\0') && (lVar4 != 0)) && (uVar6 < 2)) {
                pFVar9 = (FILE *)0xa;
                local_68[2][local_98[2]] = '\0';
                uVar7 = strtoul(local_68[2],&local_res8,10);
                pbVar8 = local_res18;
                if (((*local_res8 == '\0') && (lVar3 != 0)) && (uVar7 < 2)) {
                  if ((local_98[3] != 1) ||
                     (in_R9 = (FILE *)0x0, pFVar16 = in_R9, *local_68[3] != '-')) {
                    if (((local_98[3] & 1U) != 0) ||
                       (in_R9 = (FILE *)((ulonglong)local_98[3] >> 1), (FILE *)0x10000 < in_R9))
                    goto LAB_1400019ea;
                    pFVar16 = in_R9;
                    if (in_R9 != (FILE *)0x0) {
                      pFVar9 = (FILE *)0x0;
                      do {
                        bVar1 = local_68[3][(longlong)pFVar9 * 2];
                        if (bVar1 - 0x30 < 10) {
                          iVar13 = bVar1 - 0x30;
                        }
                        else if (bVar1 - 0x61 < 6) {
                          iVar13 = bVar1 - 0x57;
                        }
                        else {
                          iVar13 = bVar1 - 0x37;
                          if (5 < bVar1 - 0x41) {
                            iVar13 = -1;
                          }
                        }
                        bVar1 = local_68[3][(longlong)pFVar9 * 2 + 1];
                        if (bVar1 - 0x30 < 10) {
                          iVar11 = bVar1 - 0x30;
                        }
                        else if (bVar1 - 0x61 < 6) {
                          iVar11 = bVar1 - 0x57;
                        }
                        else if (bVar1 - 0x41 < 6) {
                          iVar11 = bVar1 - 0x37;
                        }
                        else {
                          iVar11 = -1;
                        }
                        if ((iVar13 < 0) || (iVar11 < 0)) goto LAB_1400019ea;
                        *(byte *)((longlong)&pFVar9->_ptr + (longlong)&local_res10->_ptr) =
                             (char)iVar13 << 4 | (byte)iVar11;
                        pFVar9 = (FILE *)((longlong)&pFVar9->_ptr + 1);
                      } while (pFVar9 < in_R9);
                    }
                  }
                  pFVar9 = (FILE *)((ulonglong)uVar7 & 0xff);
                  in_R9 = local_res10;
                  _Count = FUN_140001290((byte)uVar5,(byte)uVar6,(byte)uVar7,local_res10,
                                         (ulonglong)pFVar16,local_res18);
                  if (_Count != 0) {
                    in_R9 = (FILE *)__acrt_iob_func(1);
                    fwrite(pbVar8,1,_Count,in_R9);
                    goto LAB_1400019df;
                  }
                }
              }
            }
          }
        }
LAB_1400019ea:
        FUN_140001da0("ERR line %lu\n",(ulonglong)pcVar17 & 0xffffffff,pFVar9,in_R9);
        pcVar14 = (char *)0x2;
        break;
      }
LAB_14000177b:
      if (pcVar14 != pcVar10) goto LAB_140001781;
LAB_1400019df:
      pcVar10 = pcVar15;
      pcVar14 = (char *)0x0;
    } while (pcVar15 < pcVar2);
  }
  free(_Memory);
  free(local_res18);
  free(local_res10);
  return pcVar14;
}

// ---- 0x140001AC0 FUN_140001ac0 (size=732) ----

char * FUN_140001ac0(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  char *pcVar3;
  void *_Memory;
  void *_Memory_00;
  ulonglong uVar4;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  byte local_res8 [16];
  char *local_res18;
  char *local_res20;
  longlong local_48 [2];
  
  pFVar2 = (FILE *)__acrt_iob_func(0);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  pFVar2 = (FILE *)__acrt_iob_func(1);
  iVar1 = _fileno(pFVar2);
  _setmode(iVar1,0x8000);
  if (param_1 != 2) {
LAB_140001d80:
    puts("ERR usage");
    return (char *)0x2;
  }
  pcVar8 = (char *)0x0;
  pcVar3 = pcVar8;
  while (pcVar5 = pcVar3 + 1, pcVar7 = pcVar8,
        pcVar3[*(longlong *)(param_2 + 8)] == pcVar3[0x1400032e8]) {
    pcVar3 = pcVar5;
    if (pcVar5 == (char *)0x4) {
      pcVar3 = FUN_1400016a0();
      return pcVar3;
    }
  }
  do {
    pcVar3 = pcVar7 + 1;
    if (pcVar7[*(longlong *)(param_2 + 8)] != pcVar7[0x1400032ec]) goto LAB_140001d80;
    pcVar7 = pcVar3;
  } while (pcVar3 != (char *)0x4);
  local_res18 = (char *)0x0;
  _Memory = FUN_140001e00((size_t *)&local_res18);
  _Memory_00 = malloc(0x10000);
  pcVar3 = local_res18;
  if ((_Memory == (void *)0x0) || (_Memory_00 == (void *)0x0)) {
    free(_Memory);
    free(_Memory_00);
    puts("ERR mem");
    return (char *)0x3;
  }
  pcVar7 = pcVar8;
  pcVar5 = pcVar8;
  if (local_res18 != (char *)0x0) {
    do {
      local_48[0] = 0;
      local_res20 = (char *)0x0;
      local_res18 = (char *)((ulonglong)local_res18 & 0xffffffffffffff00);
      local_res8[0] = 0;
      uVar4 = FUN_1400010c0((byte *)((longlong)_Memory + (longlong)pcVar7),
                            (longlong)pcVar3 - (longlong)pcVar7,local_48,(byte *)&local_res18,
                            local_res8,_Memory_00,(ulonglong *)&local_res20);
      iVar1 = (int)uVar4;
      if (iVar1 != 0) {
        pcVar3 = "ERR type";
        if (iVar1 != 2) {
          pcVar3 = "ERR hdr";
        }
        if (iVar1 == 3) {
          pcVar3 = "ERR trunc";
          pcVar5 = (char *)0x4;
        }
        else if (iVar1 == 4) {
          pcVar3 = "ERR crc";
          pcVar5 = (char *)0x3;
        }
        else if (iVar1 == 5) {
          pcVar3 = "ERR len";
          pcVar5 = (char *)(uVar4 & 0xffffffff);
        }
        else {
          pcVar5 = (char *)0x2;
        }
        puts(pcVar3);
        break;
      }
      uVar4 = (ulonglong)local_res8[0];
      pcVar5 = local_res20;
      FUN_140001da0("type=%u flags=%u len=%zu data=",(ulonglong)local_res18 & 0xff,uVar4,local_res20
                   );
      if (local_res20 == (char *)0x0) {
        putchar(0x2d);
      }
      else {
        pcVar6 = pcVar8;
        if (local_res20 != (char *)0x0) {
          do {
            FUN_140001da0(&DAT_1400032e0,
                          (ulonglong)*(byte *)((longlong)_Memory_00 + (longlong)pcVar6),uVar4,pcVar5
                         );
            pcVar6 = pcVar6 + 1;
          } while (pcVar6 < local_res20);
        }
      }
      putchar(10);
      pcVar7 = pcVar7 + local_48[0];
      pcVar5 = (char *)0x0;
    } while (pcVar7 < pcVar3);
  }
  free(_Memory);
  free(_Memory_00);
  return pcVar5;
}

// ---- 0x140001E00 FUN_140001e00 (size=173) ----

void * FUN_140001e00(size_t *param_1)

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

