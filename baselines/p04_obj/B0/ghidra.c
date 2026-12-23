// ---- 0x140001000 FUN_140001000 (size=71) ----

void FUN_140001000(longlong param_1)

{
  undefined4 local_18;
  
  for (local_18 = 0; local_18 < 0x40; local_18 = local_18 + 1) {
    *(undefined8 *)(param_1 + (longlong)local_18 * 8) = 0;
  }
  *(undefined4 *)(param_1 + 0x200) = 0;
  return;
}

// ---- 0x140001050 FUN_140001050 (size=158) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001050(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = param_1;
    _DAT_140007260 = s_scale_140007000;
    _DAT_140007268 = FUN_140001480;
    _DAT_140007270 = FUN_1400014c0;
    _DAT_140007278 = FUN_1400014d0;
    puVar1 = FUN_140001730(&DAT_140007260,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x140001100 FUN_140001100 (size=158) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001100(undefined8 param_1)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = param_1;
    _DAT_140007280 = s_offset_140007008;
    _DAT_140007288 = FUN_140001520;
    _DAT_140007290 = FUN_1400014c0;
    _DAT_140007298 = FUN_1400014d0;
    puVar1 = FUN_140001730(&DAT_140007280,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x1400011B0 FUN_1400011b0 (size=152) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_1400011b0(void)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(8);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = 0;
    _DAT_1400072a0 = s_accum_140007010;
    _DAT_1400072a8 = FUN_140001560;
    _DAT_1400072b0 = FUN_1400015a0;
    _DAT_1400072b8 = FUN_1400014d0;
    puVar1 = FUN_140001730(&DAT_1400072a0,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x140001250 FUN_140001250 (size=225) ----

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_140001250(longlong *param_1,longlong *param_2)

{
  undefined8 *_Memory;
  undefined8 *puVar1;
  
  _Memory = (undefined8 *)malloc(0x10);
  if (_Memory == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *_Memory = param_1;
    _Memory[1] = param_2;
    _DAT_1400072c0 = &DAT_140007018;
    _DAT_1400072c8 = FUN_1400015d0;
    _DAT_1400072d0 = FUN_140001650;
    _DAT_1400072d8 = FUN_1400016b0;
    FUN_140001340((longlong)param_1);
    FUN_140001340((longlong)param_2);
    puVar1 = FUN_140001730(&DAT_1400072c0,_Memory);
    if (puVar1 == (undefined8 *)0x0) {
      FUN_140001380(param_1,0);
      FUN_140001380(param_2,0);
      free(_Memory);
    }
  }
  return puVar1;
}

// ---- 0x140001340 FUN_140001340 (size=47) ----

void FUN_140001340(longlong param_1)

{
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  if (*(int *)(param_1 + 8) == 0) {
    *(undefined4 *)(param_1 + 8) = 1;
  }
  return;
}

// ---- 0x140001380 FUN_140001380 (size=139) ----

void FUN_140001380(longlong *param_1,longlong param_2)

{
  if (((param_1 != (longlong *)0x0) && ((int)param_1[1] != 0)) &&
     (*(int *)(param_1 + 1) = (int)param_1[1] + -1, (int)param_1[1] == 0)) {
    if ((param_2 != 0) && (*(int *)(param_2 + 0x200) != 0)) {
      *(int *)(param_2 + 0x200) = *(int *)(param_2 + 0x200) + -1;
    }
    (**(code **)(*param_1 + 0x18))(param_1,param_2);
  }
  return;
}

// ---- 0x140001420 FUN_140001420 (size=40) ----

void FUN_140001420(longlong *param_1,undefined8 param_2)

{
  (**(code **)(*param_1 + 8))(param_1,param_2);
  return;
}

// ---- 0x140001450 FUN_140001450 (size=31) ----

void FUN_140001450(longlong *param_1)

{
  (**(code **)(*param_1 + 0x10))(param_1);
  return;
}

// ---- 0x140001480 FUN_140001480 (size=48) ----

longlong FUN_140001480(longlong param_1,longlong param_2)

{
  return param_2 * **(longlong **)(param_1 + 0x10);
}

// ---- 0x1400014C0 FUN_1400014c0 (size=6) ----

void FUN_1400014c0(void)

{
  return;
}

// ---- 0x1400014D0 FUN_1400014d0 (size=59) ----

void FUN_1400014d0(void *param_1)

{
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
  free(param_1);
  return;
}

// ---- 0x140001520 FUN_140001520 (size=50) ----

longlong FUN_140001520(longlong param_1,longlong param_2)

{
  return param_2 + **(longlong **)(param_1 + 0x10);
}

// ---- 0x140001560 FUN_140001560 (size=58) ----

longlong FUN_140001560(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  *plVar1 = *plVar1 + param_2;
  return *plVar1;
}

// ---- 0x1400015A0 FUN_1400015a0 (size=38) ----

void FUN_1400015a0(longlong param_1)

{
  **(undefined8 **)(param_1 + 0x10) = 0;
  return;
}

// ---- 0x1400015D0 FUN_1400015d0 (size=115) ----

longlong FUN_1400015d0(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  longlong lVar2;
  longlong lVar3;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  lVar2 = (**(code **)(*(longlong *)*puVar1 + 8))(*puVar1,param_2);
  lVar3 = (**(code **)(*(longlong *)puVar1[1] + 8))(puVar1[1],param_2);
  return lVar2 + lVar3;
}

// ---- 0x140001650 FUN_140001650 (size=75) ----

void FUN_140001650(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  (**(code **)(*(longlong *)*puVar1 + 0x10))(*puVar1);
  (**(code **)(*(longlong *)puVar1[1] + 0x10))(puVar1[1]);
  return;
}

// ---- 0x1400016B0 FUN_1400016b0 (size=110) ----

void FUN_1400016b0(void *param_1,longlong param_2)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)((longlong)param_1 + 0x10);
  FUN_140001380((longlong *)*puVar1,param_2);
  FUN_140001380((longlong *)puVar1[1],param_2);
  free(*(void **)((longlong)param_1 + 0x10));
  *(undefined8 *)((longlong)param_1 + 0x10) = 0;
  free(param_1);
  return;
}

// ---- 0x140001730 FUN_140001730 (size=91) ----

undefined8 * FUN_140001730(undefined8 param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)malloc(0x18);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *puVar1 = param_1;
    *(undefined4 *)(puVar1 + 1) = 1;
    puVar1[2] = param_2;
  }
  return puVar1;
}

// ---- 0x140001790 FUN_140001790 (size=148) ----

undefined8 FUN_140001790(char *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 uVar2;
  char *local_18;
  undefined8 local_10;
  
  local_18 = (char *)0x0;
  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar2 = 0;
  }
  else {
    piVar1 = _errno();
    *piVar1 = 0;
    local_10 = strtoll(param_1,&local_18,10);
    piVar1 = _errno();
    if ((*piVar1 == 0x22) || ((local_18 == param_1 || (*local_18 != '\0')))) {
      uVar2 = 0;
    }
    else {
      *param_2 = local_10;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x140001830 FUN_140001830 (size=274) ----

void * FUN_140001830(size_t *param_1)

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

// ---- 0x140001950 FUN_140001950 (size=65) ----

int FUN_140001950(longlong param_1)

{
  int local_18;
  
  local_18 = 0;
  while( true ) {
    if (0x3f < local_18) {
      return -1;
    }
    if (*(longlong *)(param_1 + (longlong)local_18 * 8) == 0) break;
    local_18 = local_18 + 1;
  }
  return local_18;
}

// ---- 0x1400019A0 FUN_1400019a0 (size=2886) ----

undefined4 FUN_1400019a0(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar1;
  uint uVar2;
  size_t sVar3;
  undefined8 uVar4;
  undefined4 local_328;
  char *local_320;
  ulonglong local_318;
  ulonglong local_310;
  int local_300;
  uint local_2f8;
  longlong *local_2f0;
  longlong local_2e8;
  longlong local_2e0;
  int local_2d8;
  uint local_2d4;
  longlong local_2d0;
  longlong local_2c8;
  longlong local_2c0;
  void *local_2b8;
  size_t local_2b0;
  longlong local_2a8;
  longlong local_2a0;
  uint local_298;
  size_t local_290;
  longlong local_288;
  undefined8 local_280;
  longlong *local_278;
  longlong *local_270;
  char *apcStack_268 [8];
  undefined8 local_228;
  undefined8 local_220;
  longlong local_218 [64];
  uint local_18;
  
  local_2b0 = 0;
  local_310 = 0;
  local_2b8 = FUN_140001830(&local_2b0);
  local_2d8 = 0;
  local_328 = 0;
  if (local_2b8 == (void *)0x0) {
    puts(s_ERR_mem_140007020);
    local_328 = 3;
  }
  else {
    FUN_140001000((longlong)local_218);
    while (local_310 < local_2b0) {
      local_318 = 0;
      local_220 = 0;
      local_2d8 = local_2d8 + 1;
      local_320 = (char *)((longlong)local_2b8 + local_310);
      for (; (local_310 < local_2b0 && (*(char *)((longlong)local_2b8 + local_310) != '\n'));
          local_310 = local_310 + 1) {
      }
      if (local_310 < local_2b0) {
        *(undefined1 *)((longlong)local_2b8 + local_310) = 0;
        local_310 = local_310 + 1;
      }
      sVar3 = strlen(local_320);
      if (sVar3 == 0) {
        local_288 = 0;
      }
      else {
        sVar3 = strlen(local_320);
        local_288 = sVar3 - 1;
      }
      local_290 = strlen(local_320);
      if ((local_290 != 0) && (local_320[local_290 - 1] == '\r')) {
        local_320[local_290 - 1] = '\0';
      }
      for (local_2d0 = 0; local_320[local_2d0] != '\0'; local_2d0 = local_2d0 + 1) {
        if (local_320[local_2d0] == '\r') {
          local_320[local_2d0] = '\0';
        }
      }
      while ((*local_320 != '\0' && (local_318 < 8))) {
        for (; (*local_320 == ' ' || (*local_320 == '\t')); local_320 = local_320 + 1) {
        }
        if (*local_320 == '\0') break;
        apcStack_268[local_318] = local_320;
        local_318 = local_318 + 1;
        for (; ((*local_320 != '\0' && (*local_320 != ' ')) && (*local_320 != '\t'));
            local_320 = local_320 + 1) {
        }
        if (*local_320 != '\0') {
          *local_320 = '\0';
          local_320 = local_320 + 1;
        }
      }
      if (local_318 != 0) {
        iVar1 = strcmp(apcStack_268[0],&DAT_140007028);
        if (iVar1 == 0) {
          if (local_318 < 2) {
            puts(s_ERR_cmd_140007030);
            local_328 = 2;
            break;
          }
          iVar1 = strcmp(apcStack_268[1],s_scale_140007038);
          if ((iVar1 == 0) || (iVar1 = strcmp(apcStack_268[1],s_offset_140007040), iVar1 == 0)) {
            if ((local_318 != 3) ||
               (uVar4 = FUN_140001790(apcStack_268[2],&local_280), (int)uVar4 == 0)) {
              puts(s_ERR_cmd_140007048);
              local_328 = 2;
              break;
            }
            if (*apcStack_268[1] == 's') {
              local_278 = FUN_140001050(local_280);
            }
            else {
              local_278 = FUN_140001100(local_280);
            }
            local_2f0 = local_278;
          }
          else {
            iVar1 = strcmp(apcStack_268[1],s_accum_140007050);
            if (iVar1 == 0) {
              if (local_318 != 2) {
                puts(s_ERR_cmd_140007058);
                local_328 = 2;
                break;
              }
              local_2f0 = FUN_1400011b0();
            }
            else {
              iVar1 = strcmp(apcStack_268[1],&DAT_14000702c);
              if (iVar1 != 0) {
                puts(s_ERR_cmd_140007088);
                local_328 = 2;
                break;
              }
              if (((local_318 != 4) ||
                  (uVar4 = FUN_140001790(apcStack_268[2],&local_2a0), (int)uVar4 == 0)) ||
                 (uVar4 = FUN_140001790(apcStack_268[3],&local_2a8), (int)uVar4 == 0)) {
                puts(s_ERR_cmd_140007060);
                local_328 = 2;
                break;
              }
              if ((((local_2a0 < 0) || (0x3f < local_2a0)) || (local_2a8 < 0)) || (0x3f < local_2a8)
                 ) {
                puts(s_ERR_handle_140007068);
                local_328 = 2;
                break;
              }
              if ((local_218[local_2a0] == 0) || (local_218[local_2a8] == 0)) {
                puts(s_ERR_handle_140007078);
                local_328 = 2;
                break;
              }
              local_2f0 = FUN_140001250((longlong *)local_218[local_2a0],
                                        (longlong *)local_218[local_2a8]);
            }
          }
          if (local_2f0 == (longlong *)0x0) {
            puts(s_ERR_mem_140007090);
            local_328 = 5;
            break;
          }
          uVar2 = FUN_140001950((longlong)local_218);
          if ((int)uVar2 < 0) {
            FUN_140001380(local_2f0,(longlong)local_218);
            puts(s_ERR_mem_140007098);
            local_328 = 5;
            break;
          }
          local_218[(int)uVar2] = (longlong)local_2f0;
          local_18 = local_18 + 1;
          param_3 = *(ulonglong *)*local_2f0;
          FUN_140002550(s_new__d__s_1400070a0,(ulonglong)uVar2,param_3,param_4);
        }
        else {
          iVar1 = strcmp(apcStack_268[0],&DAT_1400070ac);
          if (iVar1 == 0) {
            if (((local_318 != 3) ||
                (uVar4 = FUN_140001790(apcStack_268[1],&local_2c8), (int)uVar4 == 0)) ||
               (uVar4 = FUN_140001790(apcStack_268[2],&local_228), (int)uVar4 == 0)) {
              puts(s_ERR_cmd_1400070b8);
              local_328 = 2;
              break;
            }
            if (((local_2c8 < 0) || (0x3f < local_2c8)) || (local_218[local_2c8] == 0)) {
              puts(s_ERR_handle_1400070c0);
              local_328 = 2;
              break;
            }
            param_3 = FUN_140001420((longlong *)local_218[local_2c8],local_228);
            FUN_140002550(s__lld_step__lld_1400070d0,local_2c8,param_3,param_4);
          }
          else {
            iVar1 = strcmp(apcStack_268[0],s_reset_1400070e0);
            if (iVar1 == 0) {
              if ((local_318 != 2) ||
                 (uVar4 = FUN_140001790(apcStack_268[1],&local_2c0), (int)uVar4 == 0)) {
                puts(s_ERR_cmd_1400070e8);
                local_328 = 2;
                break;
              }
              if (((local_2c0 < 0) || (0x3f < local_2c0)) || (local_218[local_2c0] == 0)) {
                puts(s_ERR_handle_1400070f0);
                local_328 = 2;
                break;
              }
              FUN_140001450((longlong *)local_218[local_2c0]);
              FUN_140002550(s__lld_reset_140007100,local_2c0,param_3,param_4);
            }
            else {
              iVar1 = strcmp(apcStack_268[0],&DAT_14000710c);
              if (iVar1 == 0) {
                if ((local_318 != 2) ||
                   (uVar4 = FUN_140001790(apcStack_268[1],&local_2e8), (int)uVar4 == 0)) {
                  puts(s_ERR_cmd_140007118);
                  local_328 = 2;
                  break;
                }
                if (((local_2e8 < 0) || (0x3f < local_2e8)) || (local_218[local_2e8] == 0)) {
                  puts(s_ERR_handle_140007120);
                  local_328 = 2;
                  break;
                }
                param_4 = (ulonglong)*(uint *)(local_218[local_2e8] + 8);
                param_3 = **(ulonglong **)local_218[local_2e8];
                FUN_140002550(s__lld__s_refs__u_140007130,local_2e8,param_3,param_4);
              }
              else {
                iVar1 = strcmp(apcStack_268[0],s_release_140007148);
                if (iVar1 == 0) {
                  if ((local_318 != 2) ||
                     (uVar4 = FUN_140001790(apcStack_268[1],&local_2e0), (int)uVar4 == 0)) {
                    puts(s_ERR_cmd_140007150);
                    local_328 = 2;
                    break;
                  }
                  if (((local_2e0 < 0) || (0x3f < local_2e0)) || (local_218[local_2e0] == 0)) {
                    puts(s_ERR_handle_140007158);
                    local_328 = 2;
                    break;
                  }
                  local_270 = (longlong *)local_218[local_2e0];
                  local_218[local_2e0] = 0;
                  local_2d4 = (uint)((int)local_270[1] == 1);
                  local_298 = local_2d4;
                  FUN_140001380(local_270,(longlong)local_218);
                  param_4 = (ulonglong)local_18;
                  param_3 = (ulonglong)local_298;
                  FUN_140002550(s_release__lld_freed__d_live__u_140007168,local_2e0,param_3,param_4)
                  ;
                }
                else {
                  iVar1 = strcmp(apcStack_268[0],s_stats_140007188);
                  if (iVar1 != 0) {
                    puts(s_ERR_cmd_1400071b0);
                    local_328 = 2;
                    break;
                  }
                  local_2f8 = 0;
                  if (local_318 != 1) {
                    puts(s_ERR_cmd_140007190);
                    local_328 = 2;
                    break;
                  }
                  for (local_300 = 0; local_300 < 0x40; local_300 = local_300 + 1) {
                    if (local_218[local_300] != 0) {
                      local_2f8 = local_2f8 + 1;
                    }
                  }
                  param_3 = (ulonglong)local_2f8;
                  FUN_140002550(s_stats_live__u_slots__d_140007198,(ulonglong)local_18,param_3,
                                param_4);
                }
              }
            }
          }
        }
      }
    }
    free(local_2b8);
  }
  return local_328;
}

