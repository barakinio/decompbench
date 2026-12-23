// ---- 0x140001000 FUN_140001000 (size=748) ----

undefined8 FUN_140001000(longlong param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  size_t _Size;
  undefined8 uVar1;
  void *_Memory;
  ulonglong extraout_RAX;
  undefined1 *puVar2;
  undefined4 local_res10;
  uint local_568;
  ulonglong local_560;
  longlong local_550;
  longlong local_540;
  undefined1 *local_530;
  longlong local_528;
  longlong local_520;
  int local_518;
  byte local_508 [256];
  uint local_408 [258];
  
  if (param_2 < 0x1000001) {
    _Size = param_2 + 8 + (param_2 + 7) / 8;
    _Memory = malloc(_Size);
    if (_Memory == (void *)0x0) {
      uVar1 = 5;
    }
    else {
      FUN_140001cd0(param_1,param_2,(longlong)_Memory,_Size);
      FUN_140002070((longlong)_Memory,(int)extraout_RAX,local_508);
      if (extraout_RAX == 0) {
        local_550 = 0;
      }
      else {
        local_550 = extraout_RAX * 2 + 2;
      }
      puVar2 = (undefined1 *)malloc(local_550 + 0x10c);
      if (puVar2 == (undefined1 *)0x0) {
        free(_Memory);
        uVar1 = 5;
      }
      else {
        *puVar2 = 0x44;
        puVar2[1] = 0x42;
        puVar2[2] = 0x48;
        puVar2[3] = 0x31;
        local_res10 = (undefined4)param_2;
        FUN_140001c40(puVar2 + 4,local_res10);
        FUN_140001c40(puVar2 + 8,(int)extraout_RAX);
        memcpy(puVar2 + 0xc,local_508,0x100);
        local_540 = 0;
        if (extraout_RAX != 0) {
          FUN_1400024e0((longlong)local_508,(longlong)local_408);
          local_530 = puVar2 + 0x10c;
          local_528 = local_550;
          local_520 = 0;
          local_518 = 0;
          for (local_560 = 0; local_560 < extraout_RAX; local_560 = local_560 + 1) {
            FUN_140002750((longlong *)&local_530,local_408[*(byte *)((longlong)_Memory + local_560)]
                          ,(uint)local_508[*(byte *)((longlong)_Memory + local_560)]);
          }
          local_568 = (uint)(local_518 != 0);
          local_540 = local_520 + (int)local_568;
        }
        free(_Memory);
        *param_3 = puVar2;
        *param_4 = local_540 + 0x10c;
        uVar1 = 0;
      }
    }
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}

// ---- 0x140001300 FUN_140001300 (size=2235) ----

undefined8 FUN_140001300(char *param_1,ulonglong param_2,undefined8 *param_3,ulonglong *param_4)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined8 uVar8;
  uint local_298;
  uint local_294;
  uint local_290;
  int local_28c;
  int local_284;
  void *local_270;
  uint local_264;
  int local_260;
  int local_25c;
  int local_258;
  uint local_254;
  int local_250;
  int local_24c;
  uint local_248;
  uint local_244;
  void *local_240;
  uint local_22c;
  uint local_228;
  uint local_224;
  uint local_220;
  longlong local_218;
  char *local_210;
  ulonglong local_208;
  ulonglong local_200;
  char *local_1f8;
  longlong local_1f0;
  char *local_1e8;
  longlong local_1e0;
  longlong local_1d8;
  int local_1d0;
  int local_1c8 [16];
  int local_188 [16];
  int local_148 [16];
  byte abStack_108 [264];
  
  local_270 = (void *)0x0;
  local_240 = (void *)0x0;
  local_25c = 0;
  local_22c = 0;
  *param_3 = 0;
  *param_4 = 0;
  if (param_2 < 4) {
    uVar8 = 2;
  }
  else if ((((*param_1 == 'D') && (param_1[1] == 'B')) && (param_1[2] == 'H')) &&
          (param_1[3] == '1')) {
    if (param_2 < 0x10c) {
      uVar8 = 2;
    }
    else {
      uVar4 = FUN_140001bd0((undefined4 *)(param_1 + 4));
      uVar5 = FUN_140001bd0((undefined4 *)(param_1 + 8));
      if (uVar4 < 0x1000001) {
        local_208 = (ulonglong)uVar4;
        local_200 = ((ulonglong)uVar4 + 7) / 8 + local_208 * 2;
        if (local_200 < uVar5) {
          uVar8 = 3;
        }
        else {
          local_210 = param_1 + 0xc;
          local_1f8 = param_1 + 0x10c;
          local_218 = param_2 - 0x10c;
          memset(local_1c8,0,0x40);
          memset(local_188,0,0x40);
          memset(local_148,0,0x40);
          for (local_28c = 0; local_28c < 0x100; local_28c = local_28c + 1) {
            uVar6 = (uint)(byte)local_210[local_28c];
            if (0xf < uVar6) {
              return 4;
            }
            if (uVar6 != 0) {
              local_1c8[(int)uVar6] = local_1c8[(int)uVar6] + 1;
              local_25c = local_25c + 1;
              local_22c = uVar6;
            }
          }
          if (local_25c == 0) {
            if (uVar5 != 0) {
              return 4;
            }
          }
          else {
            local_250 = 0;
            if (uVar5 == 0) {
              return 4;
            }
            if (local_25c == 1) {
              if (local_22c != 1) {
                return 4;
              }
            }
            else {
              for (local_294 = 1; (int)local_294 < 0x10; local_294 = local_294 + 1) {
                local_250 = local_250 +
                            local_1c8[(int)local_294] * (1 << (0xfU - (char)local_294 & 0x1f));
              }
              if (0x8000 < local_250) {
                return 4;
              }
            }
            local_24c = 0;
            local_258 = 0;
            for (local_294 = 1; (int)local_294 < 0x10; local_294 = local_294 + 1) {
              local_24c = (local_24c + local_1c8[(int)(local_294 - 1)]) * 2;
              local_188[(int)local_294] = local_24c;
              local_148[(int)local_294] = local_258;
              for (local_28c = 0; local_28c < 0x100; local_28c = local_28c + 1) {
                if ((byte)local_210[local_28c] == local_294) {
                  abStack_108[local_258] = (byte)local_28c;
                  local_258 = local_258 + 1;
                }
              }
            }
          }
          if (uVar5 == 0) {
            if (local_218 != 0) {
              return 3;
            }
          }
          else {
            local_270 = malloc((ulonglong)uVar5);
            if (local_270 == (void *)0x0) {
              return 5;
            }
            local_1e8 = local_1f8;
            local_1e0 = local_218;
            local_1d8 = 0;
            local_1d0 = 0;
            for (local_254 = 0; local_254 < uVar5; local_254 = local_254 + 1) {
              local_264 = 0;
              local_248 = 0xffffffff;
              for (local_284 = 1; local_284 < 0x10; local_284 = local_284 + 1) {
                uVar8 = FUN_1400027b0((longlong *)&local_1e8,&local_224);
                if ((int)uVar8 == 0) {
                  free(local_270);
                  return 2;
                }
                local_264 = local_264 << 1 | local_224;
                if (((0 < local_1c8[local_284]) && (local_188[local_284] <= (int)local_264)) &&
                   ((int)(local_264 - local_188[local_284]) < local_1c8[local_284])) {
                  local_248 = (uint)abStack_108
                                    [(int)(local_148[local_284] + (local_264 - local_188[local_284])
                                          )];
                  break;
                }
              }
              if ((int)local_248 < 0) {
                free(local_270);
                return 4;
              }
              *(undefined1 *)((longlong)local_270 + (ulonglong)local_254) = (undefined1)local_248;
            }
            local_228 = (uint)(local_1d0 != 0);
            local_1f0 = local_1d8 + (int)local_228;
            if (local_1f0 != local_218) {
              free(local_270);
              return 3;
            }
          }
          if ((uVar4 == 0) || (local_240 = malloc((ulonglong)uVar4), local_240 != (void *)0x0)) {
            local_298 = 0;
            local_290 = 0;
            bVar3 = false;
            while ((local_298 < uVar5 && (!bVar3))) {
              bVar1 = *(byte *)((longlong)local_270 + (ulonglong)local_298);
              local_298 = local_298 + 1;
              local_260 = 0;
LAB_1400019b2:
              if ((7 < local_260) || (uVar5 <= local_298)) goto LAB_140001b3b;
              if (((uint)bVar1 & 0x80U >> ((byte)local_260 & 0x1f)) != 0) {
                if (uVar4 <= local_290) {
                  bVar3 = true;
                  goto LAB_140001b3b;
                }
                *(undefined1 *)((longlong)local_240 + (ulonglong)local_290) =
                     *(undefined1 *)((longlong)local_270 + (ulonglong)local_298);
                local_290 = local_290 + 1;
                local_298 = local_298 + 1;
LAB_1400019a8:
                local_260 = local_260 + 1;
                goto LAB_1400019b2;
              }
              if (local_298 + 2 <= uVar5) {
                local_220 = (uint)*(byte *)((longlong)local_270 + (ulonglong)local_298);
                bVar2 = *(byte *)((longlong)local_270 + (ulonglong)(local_298 + 1));
                local_298 = local_298 + 2;
                uVar6 = (local_220 | (bVar2 & 0xf) << 8) + 1;
                uVar7 = (bVar2 >> 4) + 3;
                if ((local_290 < uVar6) || (uVar4 < local_290 + uVar7)) {
                  bVar3 = true;
                  goto LAB_140001b3b;
                }
                for (local_244 = 0; local_244 < uVar7; local_244 = local_244 + 1) {
                  *(undefined1 *)((longlong)local_240 + (ulonglong)local_290) =
                       *(undefined1 *)((longlong)local_240 + (ulonglong)(local_290 - uVar6));
                  local_290 = local_290 + 1;
                }
                goto LAB_1400019a8;
              }
              bVar3 = true;
LAB_140001b3b:
              if (local_260 == 0) {
                bVar3 = true;
              }
            }
            if (((bVar3) || (local_298 != uVar5)) || (local_290 != uVar4)) {
              free(local_270);
              free(local_240);
              uVar8 = 3;
            }
            else {
              free(local_270);
              *param_3 = local_240;
              *param_4 = (ulonglong)uVar4;
              uVar8 = 0;
            }
          }
          else {
            free(local_270);
            uVar8 = 5;
          }
        }
      }
      else {
        uVar8 = 3;
      }
    }
  }
  else {
    uVar8 = 1;
  }
  return uVar8;
}

// ---- 0x140001BD0 FUN_140001bd0 (size=93) ----

undefined4 FUN_140001bd0(undefined4 *param_1)

{
  return *param_1;
}

// ---- 0x140001C40 FUN_140001c40 (size=123) ----

void FUN_140001c40(undefined1 *param_1,undefined4 param_2)

{
  *param_1 = (char)param_2;
  param_1[1] = (char)((uint)param_2 >> 8);
  param_1[2] = (char)((uint)param_2 >> 0x10);
  param_1[3] = (char)((uint)param_2 >> 0x18);
  return;
}

// ---- 0x140001CD0 FUN_140001cd0 (size=910) ----

ulonglong FUN_140001cd0(longlong param_1,ulonglong param_2,longlong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_70;
  uint local_6c;
  ulonglong local_68;
  ulonglong local_60;
  ulonglong local_50;
  ulonglong local_48;
  ulonglong local_40;
  ulonglong local_38;
  undefined1 local_30;
  byte local_2c;
  ulonglong local_20;
  ulonglong local_18;
  
  local_68 = 0;
  uVar2 = 0;
  local_38 = 0;
  local_6c = 0;
  local_70 = 0;
  do {
    if (param_2 <= local_68) {
      if (local_70 != 0) {
        *(undefined1 *)(param_3 + local_38) = (undefined1)local_6c;
      }
      return uVar2;
    }
    local_40 = 0;
    local_18 = 0;
    local_18._0_4_ = 0;
    if (local_68 < 0x1000) {
      local_20 = local_68;
    }
    else {
      local_20 = 0x1000;
    }
    local_48 = param_2 - local_68;
    if (0x12 < local_48) {
      local_48 = 0x12;
    }
    if (2 < local_48) {
      for (local_50 = 1; local_50 <= local_20; local_50 = local_50 + 1) {
        for (local_60 = 0;
            (local_60 < local_48 &&
            (*(char *)(param_1 + (local_68 - local_50) + local_60) ==
             *(char *)(param_1 + local_68 + local_60))); local_60 = local_60 + 1) {
        }
        uVar1 = local_18;
        if (local_40 < local_60) {
          local_40 = local_60;
          local_18._0_4_ = (int)local_50;
          uVar1 = local_50;
          if (local_60 == local_48) break;
        }
        local_18 = uVar1;
      }
    }
    if (local_40 < 3) {
      uVar1 = uVar2;
      if (local_70 == 0) {
        if (param_4 <= uVar2) {
          return uVar2;
        }
        uVar1 = uVar2 + 1;
        local_6c = 0;
        local_38 = uVar2;
      }
      local_6c = local_6c | 0x80U >> ((byte)local_70 & 0x1f);
      if (param_4 <= uVar1) {
        return uVar1;
      }
      *(undefined1 *)(param_3 + uVar1) = *(undefined1 *)(param_1 + local_68);
      uVar2 = uVar1 + 1;
      local_68 = local_68 + 1;
    }
    else {
      local_2c = (byte)((uint)((int)local_18 + -1) >> 8) & 0xf |
                 (byte)(((int)local_40 - 3U & 0xf) << 4);
      uVar1 = uVar2;
      if (local_70 == 0) {
        if (param_4 <= uVar2) {
          return uVar2;
        }
        uVar1 = uVar2 + 1;
        local_6c = 0;
        local_38 = uVar2;
      }
      if (param_4 < uVar1 + 2) {
        return uVar1;
      }
      local_30 = (undefined1)((int)local_18 + -1);
      *(undefined1 *)(param_3 + uVar1) = local_30;
      *(byte *)(param_3 + uVar1 + 1) = local_2c;
      uVar2 = uVar1 + 2;
      local_68 = local_68 + local_40;
    }
    local_70 = local_70 + 1;
    if (local_70 == 8) {
      *(undefined1 *)(param_3 + local_38) = (undefined1)local_6c;
      local_70 = 0;
    }
  } while( true );
}

// ---- 0x140002070 FUN_140002070 (size=1121) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140002070(longlong param_1,int param_2,void *param_3)

{
  int local_3c38;
  int local_3c34;
  int local_3c30;
  int local_3c2c;
  int local_3c28;
  int local_3c24;
  int local_3c20;
  int local_3c1c;
  int local_3c18;
  int local_3c14;
  ulonglong local_3c08 [256];
  int aiStack_3408 [256];
  ulonglong uStack_3008;
  int aiStack_3000 [3070];
  undefined8 uStack_8;
  
  uStack_8 = 0x140002089;
  local_3c34 = 0;
  local_3c24 = 0;
  local_3c1c = 0;
  local_3c14 = 0;
  memset(param_3,0,0x100);
  memset(local_3c08,0,0x800);
  for (local_3c30 = 0; local_3c30 < param_2; local_3c30 = local_3c30 + 1) {
    local_3c08[*(byte *)(param_1 + local_3c30)] = local_3c08[*(byte *)(param_1 + local_3c30)] + 1;
  }
  for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
    if (local_3c08[local_3c38] != 0) {
      local_3c1c = local_3c1c + 1;
    }
  }
  if (local_3c1c != 0) {
    if (local_3c1c == 1) {
      for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
        if (local_3c08[local_3c38] != 0) {
          *(undefined1 *)((longlong)param_3 + (longlong)local_3c38) = 1;
          return;
        }
      }
    }
    else {
      for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
        if (local_3c08[local_3c38] != 0) {
          (&uStack_3008)[(longlong)local_3c34 * 3] = local_3c08[local_3c38];
          aiStack_3000[(longlong)local_3c34 * 6] = -1;
          aiStack_3000[(longlong)local_3c34 * 6 + 1] = -1;
          aiStack_3000[(longlong)local_3c34 * 6 + 2] = -1;
          aiStack_3408[local_3c38] = local_3c34;
          local_3c34 = local_3c34 + 1;
          local_3c24 = local_3c24 + 1;
        }
      }
      for (; 1 < local_3c24; local_3c24 = local_3c24 + -1) {
        local_3c2c = -1;
        local_3c28 = -1;
        for (local_3c30 = 0; local_3c30 < local_3c34; local_3c30 = local_3c30 + 1) {
          if (aiStack_3000[(longlong)local_3c30 * 6 + 2] == -1) {
            if ((local_3c2c < 0) ||
               ((&uStack_3008)[(longlong)local_3c30 * 3] < (&uStack_3008)[(longlong)local_3c2c * 3])
               ) {
              local_3c28 = local_3c2c;
              local_3c2c = local_3c30;
            }
            else if ((local_3c28 < 0) ||
                    ((&uStack_3008)[(longlong)local_3c30 * 3] <
                     (&uStack_3008)[(longlong)local_3c28 * 3])) {
              local_3c28 = local_3c30;
            }
          }
        }
        (&uStack_3008)[(longlong)local_3c34 * 3] =
             (&uStack_3008)[(longlong)local_3c2c * 3] + (&uStack_3008)[(longlong)local_3c28 * 3];
        aiStack_3000[(longlong)local_3c34 * 6] = local_3c2c;
        aiStack_3000[(longlong)local_3c34 * 6 + 1] = local_3c28;
        aiStack_3000[(longlong)local_3c34 * 6 + 2] = -1;
        aiStack_3000[(longlong)local_3c2c * 6 + 2] = local_3c34;
        aiStack_3000[(longlong)local_3c28 * 6 + 2] = local_3c34;
        local_3c34 = local_3c34 + 1;
      }
      for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
        if (local_3c08[local_3c38] != 0) {
          local_3c20 = 0;
          local_3c18 = aiStack_3408[local_3c38];
          while (aiStack_3000[(longlong)local_3c18 * 6 + 2] != -1) {
            local_3c20 = local_3c20 + 1;
            local_3c18 = aiStack_3000[(longlong)local_3c18 * 6 + 2];
          }
          *(undefined1 *)((longlong)param_3 + (longlong)local_3c38) = (undefined1)local_3c20;
          if (local_3c14 < local_3c20) {
            local_3c14 = local_3c20;
          }
        }
      }
      if (0xf < local_3c14) {
        for (local_3c38 = 0; local_3c38 < 0x100; local_3c38 = local_3c38 + 1) {
          if (local_3c08[local_3c38] != 0) {
            *(undefined1 *)((longlong)param_3 + (longlong)local_3c38) = 8;
          }
        }
      }
    }
  }
  return;
}

// ---- 0x1400024E0 FUN_1400024e0 (size=398) ----

void FUN_1400024e0(longlong param_1,longlong param_2)

{
  int local_98;
  int local_94;
  int local_90;
  int local_88 [16];
  int local_48 [18];
  
  local_90 = 0;
  memset(local_48,0,0x40);
  memset(local_88,0,0x40);
  for (local_98 = 0; local_98 < 0x100; local_98 = local_98 + 1) {
    if (*(char *)(param_1 + local_98) != '\0') {
      local_48[*(byte *)(param_1 + local_98)] = local_48[*(byte *)(param_1 + local_98)] + 1;
    }
  }
  for (local_94 = 1; local_94 < 0x10; local_94 = local_94 + 1) {
    local_90 = (local_90 + local_48[local_94 + -1]) * 2;
    local_88[local_94] = local_90;
  }
  for (local_98 = 0; local_98 < 0x100; local_98 = local_98 + 1) {
    if (*(char *)(param_1 + local_98) == '\0') {
      *(undefined4 *)(param_2 + (longlong)local_98 * 4) = 0;
    }
    else {
      *(int *)(param_2 + (longlong)local_98 * 4) = local_88[*(byte *)(param_1 + local_98)];
      local_88[*(byte *)(param_1 + local_98)] = local_88[*(byte *)(param_1 + local_98)] + 1;
    }
  }
  return;
}

// ---- 0x140002680 FUN_140002680 (size=197) ----

void FUN_140002680(longlong *param_1,int param_2)

{
  if ((int)param_1[3] == 0) {
    *(undefined1 *)(*param_1 + param_1[2]) = 0;
  }
  if (param_2 != 0) {
    *(byte *)(*param_1 + param_1[2]) =
         *(byte *)(*param_1 + param_1[2]) | (byte)(0x80 >> ((byte)(int)param_1[3] & 0x1f));
  }
  *(int *)(param_1 + 3) = (int)param_1[3] + 1;
  if ((int)param_1[3] == 8) {
    *(undefined4 *)(param_1 + 3) = 0;
    param_1[2] = param_1[2] + 1;
  }
  return;
}

// ---- 0x140002750 FUN_140002750 (size=83) ----

void FUN_140002750(longlong *param_1,uint param_2,int param_3)

{
  undefined4 local_18;
  
  for (local_18 = param_3 + -1; -1 < local_18; local_18 = local_18 + -1) {
    FUN_140002680(param_1,param_2 >> ((byte)local_18 & 0x1f) & 1);
  }
  return;
}

// ---- 0x1400027B0 FUN_1400027b0 (size=150) ----

undefined8 FUN_1400027b0(longlong *param_1,uint *param_2)

{
  undefined8 uVar1;
  
  if ((ulonglong)param_1[2] < (ulonglong)param_1[1]) {
    *param_2 = (int)(uint)*(byte *)(*param_1 + param_1[2]) >> (7U - (char)(int)param_1[3] & 0x1f) &
               1;
    *(int *)(param_1 + 3) = (int)param_1[3] + 1;
    if ((int)param_1[3] == 8) {
      *(undefined4 *)(param_1 + 3) = 0;
      param_1[2] = param_1[2] + 1;
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

// ---- 0x140002850 FUN_140002850 (size=274) ----

void * FUN_140002850(size_t *param_1)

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

// ---- 0x140002970 FUN_140002970 (size=707) ----

undefined4 FUN_140002970(int param_1,longlong param_2)

{
  int iVar1;
  FILE *pFVar2;
  char *_Memory;
  undefined8 uVar3;
  undefined4 local_58;
  int local_50;
  char *local_48;
  uint local_40;
  size_t local_30;
  ulonglong local_28;
  void *local_20;
  uint local_18;
  
  local_30 = 0;
  local_28 = 0;
  local_20 = (void *)0x0;
  if ((param_1 == 2) &&
     ((iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007000), iVar1 == 0 ||
      (iVar1 = strcmp(*(char **)(param_2 + 8),&DAT_140007004), iVar1 == 0)))) {
    pFVar2 = (FILE *)__acrt_iob_func(0);
    iVar1 = _fileno(pFVar2);
    _setmode(iVar1,0x8000);
    pFVar2 = (FILE *)__acrt_iob_func(1);
    iVar1 = _fileno(pFVar2);
    _setmode(iVar1,0x8000);
    local_40 = (uint)(**(char **)(param_2 + 8) == 'c');
    local_18 = local_40;
    _Memory = (char *)FUN_140002850(&local_30);
    if (_Memory == (char *)0x0) {
      puts(s_ERR_mem_140007018);
      local_58 = 3;
    }
    else {
      if (local_18 == 0) {
        uVar3 = FUN_140001300(_Memory,local_30,&local_20,&local_28);
        local_50 = (int)uVar3;
      }
      else {
        if (0x1000000 < local_30) {
          free(_Memory);
          puts(s_ERR_len_140007020);
          return 3;
        }
        uVar3 = FUN_140001000((longlong)_Memory,local_30,&local_20,(longlong *)&local_28);
        local_50 = (int)uVar3;
      }
      free(_Memory);
      if (local_50 == 0) {
        if (local_28 != 0) {
          pFVar2 = (FILE *)__acrt_iob_func(1);
          fwrite(local_20,1,local_28,pFVar2);
        }
        free(local_20);
        local_58 = 0;
      }
      else {
        local_48 = s_ERR_code_140007028;
        local_58 = 4;
        if (local_50 == 1) {
          local_48 = s_ERR_magic_140007038;
          local_58 = 2;
        }
        else if (local_50 == 2) {
          local_48 = s_ERR_trunc_140007048;
          local_58 = 2;
        }
        else if (local_50 == 3) {
          local_48 = s_ERR_len_140007058;
          local_58 = 3;
        }
        else if (local_50 == 4) {
          local_48 = s_ERR_code_140007060;
          local_58 = 4;
        }
        else if (local_50 == 5) {
          local_48 = s_ERR_mem_140007070;
          local_58 = 3;
        }
        puts(local_48);
      }
    }
  }
  else {
    puts(s_ERR_usage_140007008);
    local_58 = 2;
  }
  return local_58;
}

