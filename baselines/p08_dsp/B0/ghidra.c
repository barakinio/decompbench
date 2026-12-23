// ---- 0x140001000 FUN_140001000 (size=47) ----

ulonglong FUN_140001000(ulonglong param_1)

{
  ulonglong uVar1;
  
  if ((longlong)param_1 < 0x8000) {
    if ((longlong)param_1 < -0x8000) {
      uVar1 = 0xffff8000;
    }
    else {
      uVar1 = param_1 & 0xffff;
    }
  }
  else {
    uVar1 = 0x7fff;
  }
  return uVar1;
}

// ---- 0x140001040 FUN_140001040 (size=219) ----

void FUN_140001040(longlong param_1,int param_2,longlong param_3,ulonglong param_4,longlong param_5)

{
  ulonglong uVar1;
  undefined4 local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  for (local_20 = 0; local_20 < param_4; local_20 = local_20 + 1) {
    local_18 = 0;
    for (local_28 = 0; local_28 < param_2; local_28 = local_28 + 1) {
      if ((ulonglong)(longlong)local_28 <= local_20) {
        local_18 = local_18 +
                   (longlong)*(short *)(param_1 + (longlong)local_28 * 2) *
                   (longlong)*(short *)(param_3 + (local_20 - (longlong)local_28) * 2);
      }
    }
    uVar1 = FUN_140001750(local_18);
    uVar1 = FUN_140001000(uVar1);
    *(short *)(param_5 + local_20 * 2) = (short)uVar1;
  }
  return;
}

// ---- 0x140001130 FUN_140001130 (size=314) ----

void FUN_140001130(short param_1,short param_2,short param_3,short param_4,short param_5,
                  longlong param_6,ulonglong param_7,longlong param_8)

{
  short sVar1;
  ulonglong uVar2;
  undefined2 local_38;
  undefined2 local_34;
  undefined2 local_30;
  undefined2 local_28;
  undefined8 local_20;
  
  local_38 = 0;
  local_30 = 0;
  local_34 = 0;
  local_28 = 0;
  for (local_20 = 0; local_20 < param_7; local_20 = local_20 + 1) {
    sVar1 = *(short *)(param_6 + local_20 * 2);
    uVar2 = FUN_140001750((((longlong)param_3 * (longlong)sVar1 +
                            (longlong)param_4 * (longlong)local_38 +
                           (longlong)param_5 * (longlong)local_30) -
                          (longlong)param_1 * (longlong)local_34) -
                          (longlong)param_2 * (longlong)local_28);
    uVar2 = FUN_140001000(uVar2);
    *(short *)(param_8 + local_20 * 2) = (short)uVar2;
    local_30 = local_38;
    local_28 = local_34;
    local_38 = sVar1;
    local_34 = (short)uVar2;
  }
  return;
}

// ---- 0x140001270 FUN_140001270 (size=1162) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001270(int param_1,longlong param_2,longlong param_3,longlong param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  int local_1068;
  uint local_1064;
  int local_1060;
  uint local_105c;
  int local_1058;
  int aiStack_1008 [512];
  int aiStack_808 [512];
  undefined8 uStack_8;
  
  uStack_8 = 0x14000128d;
  for (local_1060 = 0; local_1060 < param_1 / 2; local_1060 = local_1060 + 1) {
    dVar10 = ((double)local_1060 * -6.283185307179586) / (double)param_1;
    dVar11 = cos(dVar10);
    iVar4 = llround(dVar11 * 32768.0);
    aiStack_1008[local_1060] = iVar4;
    dVar10 = sin(dVar10);
    iVar4 = llround(dVar10 * 32768.0);
    aiStack_808[local_1060] = iVar4;
  }
  for (local_1068 = 0; local_1068 < param_1; local_1068 = local_1068 + 1) {
    *(int *)(param_3 + (longlong)local_1068 * 4) =
         (int)*(short *)(param_2 + (longlong)local_1068 * 2);
    *(undefined4 *)(param_4 + (longlong)local_1068 * 4) = 0;
  }
  local_1064 = 0;
  for (local_1068 = 0; local_1068 < param_1; local_1068 = local_1068 + 1) {
    if (local_1068 < (int)local_1064) {
      uVar1 = *(undefined4 *)(param_3 + (longlong)local_1068 * 4);
      *(undefined4 *)(param_3 + (longlong)local_1068 * 4) =
           *(undefined4 *)(param_3 + (longlong)(int)local_1064 * 4);
      *(undefined4 *)(param_3 + (longlong)(int)local_1064 * 4) = uVar1;
      uVar1 = *(undefined4 *)(param_4 + (longlong)local_1068 * 4);
      *(undefined4 *)(param_4 + (longlong)local_1068 * 4) =
           *(undefined4 *)(param_4 + (longlong)(int)local_1064 * 4);
      *(undefined4 *)(param_4 + (longlong)(int)local_1064 * 4) = uVar1;
    }
    local_105c = param_1 >> 1;
    while ((local_105c != 0 && ((local_1064 & local_105c) != 0))) {
      local_1064 = local_1064 ^ local_105c;
      local_105c = (int)local_105c >> 1;
    }
    local_1064 = local_1064 ^ local_105c;
  }
  for (local_1058 = 2; local_1058 <= param_1; local_1058 = local_1058 << 1) {
    for (local_1068 = 0; local_1068 < param_1; local_1068 = local_1068 + local_1058) {
      for (local_1064 = 0; (int)local_1064 < local_1058 >> 1; local_1064 = local_1064 + 1) {
        iVar8 = local_1068 + local_1064;
        iVar9 = iVar8 + (local_1058 >> 1);
        iVar4 = aiStack_1008[(int)(local_1064 * (param_1 / local_1058))];
        iVar2 = aiStack_808[(int)(local_1064 * (param_1 / local_1058))];
        iVar6 = *(int *)(param_3 + (longlong)iVar9 * 4);
        iVar3 = *(int *)(param_4 + (longlong)iVar9 * 4);
        iVar5 = FUN_140001750((longlong)*(int *)(param_3 + (longlong)iVar9 * 4) * (longlong)iVar4 -
                              (longlong)*(int *)(param_4 + (longlong)iVar9 * 4) * (longlong)iVar2);
        iVar6 = FUN_140001750((longlong)iVar6 * (longlong)iVar2 + (longlong)iVar3 * (longlong)iVar4)
        ;
        iVar4 = *(int *)(param_3 + (longlong)iVar8 * 4);
        iVar2 = *(int *)(param_4 + (longlong)iVar8 * 4);
        lVar7 = FUN_140001700((longlong)iVar4 + (longlong)iVar5,1);
        *(int *)(param_3 + (longlong)iVar8 * 4) = (int)lVar7;
        lVar7 = FUN_140001700((longlong)iVar2 + (longlong)iVar6,1);
        *(int *)(param_4 + (longlong)iVar8 * 4) = (int)lVar7;
        lVar7 = FUN_140001700((longlong)iVar4 - (longlong)iVar5,1);
        *(int *)(param_3 + (longlong)iVar9 * 4) = (int)lVar7;
        lVar7 = FUN_140001700((longlong)iVar2 - (longlong)iVar6,1);
        *(int *)(param_4 + (longlong)iVar9 * 4) = (int)lVar7;
      }
    }
  }
  return;
}

// ---- 0x140001700 FUN_140001700 (size=73) ----

longlong FUN_140001700(longlong param_1,byte param_2)

{
  longlong lVar1;
  
  if (param_1 < 0) {
    lVar1 = -((-1 - param_1) + (1L << (param_2 & 0x3f)) >> (param_2 & 0x3f));
  }
  else {
    lVar1 = param_1 >> (param_2 & 0x3f);
  }
  return lVar1;
}

// ---- 0x140001750 FUN_140001750 (size=38) ----

void FUN_140001750(longlong param_1)

{
  FUN_140001700(param_1 + 0x4000,0xf);
  return;
}

// ---- 0x140001780 FUN_140001780 (size=274) ----

void * FUN_140001780(size_t *param_1)

{
  void *pvVar1;
  FILE *_File;
  size_t sVar2;
  size_t local_38;
  size_t local_30;
  void *local_28;
  
  local_38 = 0x1000;
  local_30 = 0;
  local_28 = malloc(0x1000);
  if (local_28 == (void *)0x0) {
    local_28 = (void *)0x0;
  }
  else {
    do {
      pvVar1 = local_28;
      if (local_30 == local_38) {
        local_38 = local_38 << 1;
        pvVar1 = realloc(local_28,local_38);
        if (pvVar1 == (void *)0x0) {
          free(local_28);
          return (void *)0x0;
        }
      }
      local_28 = pvVar1;
      _File = (FILE *)__acrt_iob_func(0);
      sVar2 = fread((void *)((longlong)local_28 + local_30),1,local_38 - local_30,_File);
      local_30 = local_30 + sVar2;
    } while (sVar2 != 0);
    *param_1 = local_30;
  }
  return local_28;
}

// ---- 0x1400018A0 FUN_1400018a0 (size=179) ----

undefined8 FUN_1400018a0(void *param_1,ulonglong param_2,undefined2 *param_3)

{
  long lVar1;
  undefined8 uVar2;
  undefined2 local_38;
  char *local_30;
  char local_28 [40];
  
  local_30 = (char *)0x0;
  if ((param_2 == 0) || (0x17 < param_2)) {
    uVar2 = 0;
  }
  else {
    memcpy(local_28,param_1,param_2);
    local_28[param_2] = '\0';
    lVar1 = strtol(local_28,&local_30,10);
    if ((local_30 == local_28) || (*local_30 != '\0')) {
      uVar2 = 0;
    }
    else if ((lVar1 < -0x8000) || (0x7fff < lVar1)) {
      uVar2 = 0;
    }
    else {
      local_38 = (undefined2)lVar1;
      *param_3 = local_38;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140001960 FUN_140001960 (size=452) ----

int FUN_140001960(longlong param_1,ulonglong param_2,longlong param_3,int param_4)

{
  ulonglong uVar1;
  undefined8 uVar2;
  int local_28;
  ulonglong local_20;
  
  local_20 = 0;
  local_28 = 0;
  while( true ) {
    if (param_2 <= local_20) {
      return local_28;
    }
    for (; (uVar1 = local_20, local_20 < param_2 &&
           ((((*(char *)(param_1 + local_20) == ' ' || (*(char *)(param_1 + local_20) == '\t')) ||
             (*(char *)(param_1 + local_20) == '\n')) || (*(char *)(param_1 + local_20) == '\r'))));
        local_20 = local_20 + 1) {
    }
    if (param_2 <= local_20) break;
    for (; ((local_20 < param_2 && (*(char *)(param_1 + local_20) != ' ')) &&
           ((*(char *)(param_1 + local_20) != '\t' &&
            ((*(char *)(param_1 + local_20) != '\n' && (*(char *)(param_1 + local_20) != '\r'))))));
        local_20 = local_20 + 1) {
    }
    if (param_4 <= local_28) {
      return -2;
    }
    uVar2 = FUN_1400018a0((void *)(param_1 + uVar1),local_20 - uVar1,
                          (undefined2 *)(param_3 + (longlong)local_28 * 2));
    if ((int)uVar2 == 0) {
      return -1;
    }
    local_28 = local_28 + 1;
  }
  return local_28;
}

// ---- 0x140001B30 FUN_140001b30 (size=67) ----

bool FUN_140001b30(char *param_1,undefined2 *param_2)

{
  size_t sVar1;
  undefined8 uVar2;
  
  sVar1 = strlen(param_1);
  uVar2 = FUN_1400018a0(param_1,sVar1,param_2);
  return (int)uVar2 != 0;
}

// ---- 0x140001B80 FUN_140001b80 (size=2190) ----

undefined8 FUN_140001b80(int param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined8 uVar6;
  void *_Memory;
  undefined7 extraout_var;
  void *pvVar7;
  void *pvVar8;
  ulonglong uVar9;
  undefined7 extraout_var_00;
  void *pvVar10;
  ulonglong uVar11;
  void *pvVar12;
  int local_a4;
  int local_a0;
  int local_90;
  size_t local_40;
  short asStack_38 [4];
  short sStack_30;
  char *local_28;
  undefined8 local_20;
  undefined2 local_18 [12];
  
  local_40 = 0;
  if (param_1 < 2) {
    puts(s_ERR_usage_140007000);
    uVar6 = 2;
  }
  else {
    _Memory = FUN_140001780(&local_40);
    if (_Memory == (void *)0x0) {
      puts(s_ERR_mem_140007010);
      uVar6 = 3;
    }
    else {
      iVar2 = strcmp(*(char **)(param_2 + 8),&DAT_140007018);
      if (iVar2 == 0) {
        iVar2 = param_1 + -2;
        if ((iVar2 < 1) || (8 < iVar2)) {
          free(_Memory);
          puts(s_ERR_usage_140007020);
          uVar6 = 2;
        }
        else {
          for (local_a4 = 0; local_a4 < iVar2; local_a4 = local_a4 + 1) {
            bVar1 = FUN_140001b30(*(char **)(param_2 + (longlong)(local_a4 + 2) * 8),
                                  local_18 + local_a4);
            if ((int)CONCAT71(extraout_var,bVar1) == 0) {
              free(_Memory);
              puts(s_ERR_input_140007030);
              return 2;
            }
          }
          pvVar7 = malloc(200000);
          pvVar8 = malloc(200000);
          if ((pvVar7 == (void *)0x0) || (pvVar8 == (void *)0x0)) {
            free(_Memory);
            free(pvVar7);
            free(pvVar8);
            puts(s_ERR_mem_140007040);
            uVar6 = 3;
          }
          else {
            iVar3 = FUN_140001960((longlong)_Memory,local_40,(longlong)pvVar7,100000);
            if (iVar3 == -2) {
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              puts(s_ERR_input_140007048);
              uVar6 = 2;
            }
            else if (iVar3 < 0) {
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              puts(s_ERR_input_140007058);
              uVar6 = 2;
            }
            else {
              uVar9 = (ulonglong)iVar3;
              pvVar10 = pvVar7;
              FUN_140001040((longlong)local_18,iVar2,(longlong)pvVar7,uVar9,(longlong)pvVar8);
              for (local_a4 = 0; local_a4 < iVar3; local_a4 = local_a4 + 1) {
                FUN_140002470(&DAT_140007064,
                              (ulonglong)
                              (uint)(int)*(short *)((longlong)pvVar8 + (longlong)local_a4 * 2),
                              pvVar10,uVar9);
              }
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              uVar6 = 0;
            }
          }
        }
      }
      else {
        iVar2 = strcmp(*(char **)(param_2 + 8),&DAT_140007068);
        if (iVar2 == 0) {
          if (param_1 == 7) {
            for (local_a0 = 0; local_a0 < 5; local_a0 = local_a0 + 1) {
              bVar1 = FUN_140001b30(*(char **)(param_2 + (longlong)(local_a0 + 2) * 8),
                                    asStack_38 + local_a0);
              if ((int)CONCAT71(extraout_var_00,bVar1) == 0) {
                free(_Memory);
                puts(s_ERR_input_140007080);
                return 2;
              }
            }
            pvVar7 = malloc(200000);
            pvVar8 = malloc(200000);
            if ((pvVar7 == (void *)0x0) || (pvVar8 == (void *)0x0)) {
              free(_Memory);
              free(pvVar7);
              free(pvVar8);
              puts(s_ERR_mem_140007090);
              uVar6 = 3;
            }
            else {
              iVar2 = FUN_140001960((longlong)_Memory,local_40,(longlong)pvVar7,100000);
              if (iVar2 < 0) {
                free(_Memory);
                free(pvVar7);
                free(pvVar8);
                puts(s_ERR_input_140007098);
                uVar6 = 2;
              }
              else {
                local_20 = 2;
                uVar11 = (ulonglong)(ushort)asStack_38[3];
                uVar9 = (ulonglong)(ushort)asStack_38[2];
                FUN_140001130(asStack_38[0],asStack_38[1],asStack_38[2],asStack_38[3],sStack_30,
                              (longlong)pvVar7,(longlong)iVar2,(longlong)pvVar8);
                for (local_a0 = 0; local_a0 < iVar2; local_a0 = local_a0 + 1) {
                  FUN_140002470(&DAT_1400070a4,
                                (ulonglong)
                                (uint)(int)*(short *)((longlong)pvVar8 + (longlong)local_a0 * 2),
                                uVar9,uVar11);
                }
                free(_Memory);
                free(pvVar7);
                free(pvVar8);
                uVar6 = 0;
              }
            }
          }
          else {
            free(_Memory);
            puts(s_ERR_usage_140007070);
            uVar6 = 2;
          }
        }
        else {
          iVar2 = strcmp(*(char **)(param_2 + 8),&DAT_1400070a8);
          if (iVar2 == 0) {
            local_28 = (char *)0x0;
            if (param_1 == 3) {
              uVar4 = strtol(*(char **)(param_2 + 0x10),&local_28,10);
              if ((((local_28 == *(char **)(param_2 + 0x10)) || (*local_28 != '\0')) ||
                  ((int)uVar4 < 2)) || ((0x400 < (int)uVar4 || ((uVar4 & uVar4 - 1) != 0)))) {
                free(_Memory);
                puts(s_ERR_usage_1400070c0);
                uVar6 = 2;
              }
              else {
                pvVar7 = malloc((longlong)(int)uVar4 << 1);
                pvVar8 = malloc((longlong)(int)uVar4 << 2);
                pvVar10 = malloc((longlong)(int)uVar4 << 2);
                if (((pvVar7 == (void *)0x0) || (pvVar8 == (void *)0x0)) || (pvVar10 == (void *)0x0)
                   ) {
                  free(_Memory);
                  free(pvVar7);
                  free(pvVar8);
                  free(pvVar10);
                  puts(s_ERR_mem_1400070d0);
                  uVar6 = 3;
                }
                else {
                  uVar5 = FUN_140001960((longlong)_Memory,local_40,(longlong)pvVar7,uVar4);
                  if (((int)uVar5 < 0) || (uVar5 != uVar4)) {
                    free(_Memory);
                    free(pvVar7);
                    free(pvVar8);
                    free(pvVar10);
                    puts(s_ERR_input_1400070d8);
                    uVar6 = 2;
                  }
                  else {
                    pvVar12 = pvVar10;
                    FUN_140001270(uVar4,(longlong)pvVar7,(longlong)pvVar8,(longlong)pvVar10);
                    for (local_90 = 0; local_90 < (int)uVar4; local_90 = local_90 + 1) {
                      FUN_140002470(s__d__d_1400070e4,
                                    (ulonglong)*(uint *)((longlong)pvVar8 + (longlong)local_90 * 4),
                                    (ulonglong)*(uint *)((longlong)pvVar10 + (longlong)local_90 * 4)
                                    ,pvVar12);
                    }
                    free(_Memory);
                    free(pvVar7);
                    free(pvVar8);
                    free(pvVar10);
                    uVar6 = 0;
                  }
                }
              }
            }
            else {
              free(_Memory);
              puts(s_ERR_usage_1400070b0);
              uVar6 = 2;
            }
          }
          else {
            free(_Memory);
            puts(s_ERR_usage_1400070f0);
            uVar6 = 2;
          }
        }
      }
    }
  }
  return uVar6;
}

