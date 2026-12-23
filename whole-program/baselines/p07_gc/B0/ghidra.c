// ---- 0x140001000 FUN_140001000 (size=92) ----

void FUN_140001000(void)

{
  memset(&DAT_140006220,0,0xe000);
  memset(&DAT_140014220,0,0x800);
  DAT_140014a20 = 0;
  DAT_140014a28 = 0;
  DAT_140014a30 = 0;
  DAT_140014a38 = 0;
  return;
}

// ---- 0x140001070 FUN_140001070 (size=405) ----

undefined8 FUN_140001070(int param_1,int param_2,longlong *param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  longlong *_Dst;
  undefined1 local_res10;
  int local_28;
  undefined1 local_20;
  
  if ((((param_1 < 0) || (0xff < param_1)) || (param_2 < 0)) || (0xc < param_2)) {
    uVar1 = 0;
  }
  else {
    local_28 = 0;
    while ((local_28 < 0x200 && ((&DAT_14000622c)[(longlong)local_28 * 0x70] != '\0'))) {
      local_28 = local_28 + 1;
    }
    if (local_28 == 0x200) {
      uVar1 = 0xffffffff;
    }
    else {
      lVar2 = (longlong)local_28 * 0x70;
      _Dst = (longlong *)(&DAT_140006220 + lVar2);
      memset(_Dst,0,0x70);
      (&DAT_14000622c)[lVar2] = 1;
      local_res10 = (undefined1)param_2;
      (&DAT_14000622e)[lVar2] = local_res10;
      if (param_2 < 3) {
        local_20 = 0;
      }
      else if (param_2 < 7) {
        local_20 = 1;
      }
      else {
        local_20 = 2;
      }
      (&DAT_14000622f)[lVar2] = local_20;
      DAT_140014a38 = DAT_140014a38 + 1;
      *_Dst = DAT_140014a38;
      DAT_140014a20 = DAT_140014a20 + 1;
      DAT_140014a28 =
           DAT_140014a28 +
           *(longlong *)(&DAT_140004240 + (ulonglong)(byte)(&DAT_14000622f)[lVar2] * 8);
      *(longlong **)(&DAT_140014220 + (longlong)param_1 * 8) = _Dst;
      if (param_3 != (longlong *)0x0) {
        *param_3 = *_Dst;
      }
      uVar1 = 1;
    }
  }
  return uVar1;
}

// ---- 0x140001210 FUN_140001210 (size=77) ----

undefined8 FUN_140001210(int param_1,undefined4 param_2)

{
  undefined8 uVar1;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar1 = 0;
  }
  else {
    *(undefined4 *)(*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) + 8) = param_2;
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140001270 FUN_140001270 (size=81) ----

undefined8 FUN_140001270(int param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar1 = 0;
  }
  else {
    *param_2 = *(undefined4 *)(*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) + 8);
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x1400012D0 FUN_1400012d0 (size=260) ----

undefined8 FUN_1400012d0(int param_1,int param_2,int param_3)

{
  longlong lVar1;
  undefined8 uVar2;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar2 = 0;
  }
  else {
    lVar1 = *(longlong *)(&DAT_140014220 + (longlong)param_1 * 8);
    if ((param_2 < 0) || ((int)(uint)*(byte *)(lVar1 + 0xe) <= param_2)) {
      uVar2 = 0xffffffff;
    }
    else if (param_3 == -1) {
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) = 0;
      DAT_140014a30 = DAT_140014a30 + 1;
      uVar2 = 1;
    }
    else if (((param_3 < 0) || (0xff < param_3)) ||
            (*(longlong *)(&DAT_140014220 + (longlong)param_3 * 8) == 0)) {
      uVar2 = 0xfffffffe;
    }
    else {
      *(undefined8 *)(lVar1 + 0x10 + (longlong)param_2 * 8) =
           *(undefined8 *)(&DAT_140014220 + (longlong)param_3 * 8);
      DAT_140014a30 = DAT_140014a30 + 1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

// ---- 0x1400013E0 FUN_1400013e0 (size=70) ----

undefined8 FUN_1400013e0(int param_1)

{
  undefined8 uVar1;
  
  if (((param_1 < 0) || (0xff < param_1)) ||
     (*(longlong *)(&DAT_140014220 + (longlong)param_1 * 8) == 0)) {
    uVar1 = 0;
  }
  else {
    *(undefined8 *)(&DAT_140014220 + (longlong)param_1 * 8) = 0;
    uVar1 = 1;
  }
  return uVar1;
}

// ---- 0x140001430 FUN_140001430 (size=528) ----

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void FUN_140001430(int *param_1,int *param_2)

{
  longlong lVar1;
  longlong lVar2;
  uint local_1048;
  int local_1044;
  int local_1040;
  int local_103c;
  int local_1038;
  longlong alStack_1008 [513];
  
  local_1048 = 0;
  local_1040 = 0;
  local_1038 = 0;
  for (local_1044 = 0; local_1044 < 0x100; local_1044 = local_1044 + 1) {
    lVar2 = *(longlong *)(&DAT_140014220 + (longlong)local_1044 * 8);
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0xd) == '\0')) {
      *(undefined1 *)(lVar2 + 0xd) = 1;
      alStack_1008[local_1048] = lVar2;
      local_1048 = local_1048 + 1;
      local_1040 = local_1040 + 1;
    }
  }
  while (local_1048 != 0) {
    local_1048 = local_1048 - 1;
    lVar2 = alStack_1008[local_1048];
    for (local_103c = 0; local_103c < (int)(uint)*(byte *)(lVar2 + 0xe); local_103c = local_103c + 1
        ) {
      lVar1 = *(longlong *)(lVar2 + 0x10 + (longlong)local_103c * 8);
      if ((lVar1 != 0) && (*(char *)(lVar1 + 0xd) == '\0')) {
        *(undefined1 *)(lVar1 + 0xd) = 1;
        alStack_1008[local_1048] = lVar1;
        local_1048 = local_1048 + 1;
        local_1040 = local_1040 + 1;
      }
    }
  }
  for (local_1044 = 0; local_1044 < 0x200; local_1044 = local_1044 + 1) {
    lVar2 = (longlong)local_1044 * 0x70;
    if ((&DAT_14000622c)[lVar2] != '\0') {
      if ((&DAT_14000622d)[lVar2] == '\0') {
        (&DAT_14000622c)[lVar2] = 0;
        local_1038 = local_1038 + 1;
        DAT_140014a20 = DAT_140014a20 + -1;
        DAT_140014a28 =
             DAT_140014a28 -
             *(longlong *)(&DAT_140004240 + (ulonglong)(byte)(&DAT_14000622f)[lVar2] * 8);
      }
      else {
        (&DAT_14000622d)[lVar2] = 0;
      }
    }
  }
  *param_1 = local_1040;
  *param_2 = local_1038;
  return;
}

// ---- 0x140001650 FUN_140001650 (size=59) ----

void FUN_140001650(undefined4 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  *param_1 = DAT_140014a20;
  *param_2 = DAT_140014a28;
  *param_3 = DAT_140014a30;
  return;
}

// ---- 0x140001690 FUN_140001690 (size=274) ----

void * FUN_140001690(size_t *param_1)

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

// ---- 0x1400017B0 FUN_1400017b0 (size=125) ----

undefined8 FUN_1400017b0(char *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  char *local_18 [3];
  
  local_18[0] = (char *)0x0;
  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar1 = 0;
  }
  else {
    uVar1 = strtoll(param_1,local_18,10);
    if ((local_18[0] == param_1) || (*local_18[0] != '\0')) {
      uVar1 = 0;
    }
    else {
      *param_2 = uVar1;
      uVar1 = 1;
    }
  }
  return uVar1;
}

// ---- 0x140001840 FUN_140001840 (size=2134) ----

undefined4 FUN_140001840(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 local_118;
  char *local_110;
  ulonglong local_108;
  ulonglong local_100;
  uint local_f4;
  uint local_f0;
  uint local_ec;
  uint local_e8;
  uint local_e4;
  void *local_e0;
  size_t local_d8;
  char *local_d0;
  size_t local_c8;
  undefined4 local_c0;
  int iStack_bc;
  longlong local_b8;
  ulonglong local_b0;
  int local_a8;
  undefined4 uStack_a4;
  int local_a0;
  undefined4 uStack_9c;
  int local_98;
  undefined4 uStack_94;
  undefined8 local_90;
  ulonglong local_88;
  ulonglong local_80;
  char *apcStack_78 [8];
  int local_38 [2];
  int local_30 [2];
  uint local_28 [2];
  int local_20 [2];
  int local_18 [2];
  undefined8 local_10 [2];
  
  local_d8 = 0;
  local_100 = 0;
  local_e0 = FUN_140001690(&local_d8);
  local_118 = 0;
  if (local_e0 == (void *)0x0) {
    puts(s_ERR_mem_140006000);
    local_118 = 3;
  }
  else {
    FUN_140001000();
LAB_140001895:
    do {
      if (local_d8 <= local_100) goto LAB_14000207f;
      local_108 = 0;
      local_d0 = (char *)((longlong)local_e0 + local_100);
      for (; (local_100 < local_d8 && (*(char *)((longlong)local_e0 + local_100) != '\n'));
          local_100 = local_100 + 1) {
      }
      if (local_100 < local_d8) {
        *(undefined1 *)((longlong)local_e0 + local_100) = 0;
        local_100 = local_100 + 1;
      }
      local_c8 = strlen(local_d0);
      if ((local_c8 != 0) && (local_d0[local_c8 - 1] == '\r')) {
        local_d0[local_c8 - 1] = '\0';
      }
      local_110 = local_d0;
      while ((*local_110 != '\0' && (local_108 < 8))) {
        for (; (*local_110 == ' ' || (*local_110 == '\t')); local_110 = local_110 + 1) {
        }
        if (*local_110 == '\0') break;
        apcStack_78[local_108] = local_110;
        local_108 = local_108 + 1;
        for (; ((*local_110 != '\0' && (*local_110 != ' ')) && (*local_110 != '\t'));
            local_110 = local_110 + 1) {
        }
        if (*local_110 != '\0') {
          *local_110 = '\0';
          local_110 = local_110 + 1;
        }
      }
    } while (local_108 == 0);
    iVar1 = strcmp(apcStack_78[0],&DAT_140006008);
    if (iVar1 == 0) {
      local_b0 = 0;
      if (((local_108 != 3) ||
          (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)&local_a8), (int)uVar2 == 0)) ||
         (uVar2 = FUN_1400017b0(apcStack_78[2],(undefined8 *)local_38), (int)uVar2 == 0)) {
        puts(s_ERR_cmd_140006010);
        local_118 = 2;
        goto LAB_14000207f;
      }
      uVar2 = FUN_140001070(local_a8,local_38[0],(longlong *)&local_b0);
      local_b8 = (longlong)(int)uVar2;
      if (local_b8 == 0) {
        puts(s_ERR_cmd_140006018);
        local_118 = 2;
        goto LAB_14000207f;
      }
      if (local_b8 < 0) {
        puts(s_ERR_oom_140006020);
        local_118 = 5;
        goto LAB_14000207f;
      }
      param_3 = local_b0;
      FUN_140002100(s_new__lld_id__llu_140006028,CONCAT44(uStack_a4,local_a8),local_b0,param_4);
      goto LAB_140001895;
    }
    iVar1 = strcmp(apcStack_78[0],&DAT_14000600c);
    if (iVar1 != 0) {
      iVar1 = strcmp(apcStack_78[0],&DAT_140006054);
      if (iVar1 == 0) {
        local_f4 = 0;
        if ((local_108 != 2) ||
           (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)&local_a0), (int)uVar2 == 0)) {
          puts(s_ERR_cmd_140006058);
          local_118 = 2;
          goto LAB_14000207f;
        }
        uVar2 = FUN_140001270(local_a0,&local_f4);
        if ((int)uVar2 == 0) {
          puts(s_ERR_slot_140006060);
          local_118 = 2;
          goto LAB_14000207f;
        }
        param_3 = (ulonglong)local_f4;
        FUN_140002100(s_get__lld__u_140006070,CONCAT44(uStack_9c,local_a0),param_3,param_4);
      }
      else {
        iVar1 = strcmp(apcStack_78[0],&DAT_140006080);
        if (iVar1 == 0) {
          if ((((local_108 != 4) ||
               (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)local_18), (int)uVar2 == 0)) ||
              (uVar2 = FUN_1400017b0(apcStack_78[2],(undefined8 *)local_20), (int)uVar2 == 0)) ||
             (uVar2 = FUN_1400017b0(apcStack_78[3],(undefined8 *)local_28), (int)uVar2 == 0)) {
            puts(s_ERR_cmd_140006088);
            local_118 = 2;
            goto LAB_14000207f;
          }
          param_3 = (ulonglong)local_28[0];
          uVar2 = FUN_1400012d0(local_18[0],local_20[0],local_28[0]);
          iVar1 = (int)uVar2;
          if (iVar1 == 0) {
            puts(s_ERR_slot_140006090);
            local_118 = 2;
            goto LAB_14000207f;
          }
          if (iVar1 == -1) {
            puts(s_ERR_child_1400060a0);
            local_118 = 2;
            goto LAB_14000207f;
          }
          if (iVar1 == -2) {
            puts(s_ERR_target_1400060b0);
            local_118 = 2;
            goto LAB_14000207f;
          }
        }
        else {
          iVar1 = strcmp(apcStack_78[0],&DAT_1400060bc);
          if (iVar1 == 0) {
            if ((local_108 != 2) ||
               (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)&local_98), (int)uVar2 == 0)) {
              puts(s_ERR_cmd_1400060c8);
              local_118 = 2;
              goto LAB_14000207f;
            }
            uVar2 = FUN_1400013e0(local_98);
            if ((int)uVar2 == 0) {
              puts(s_ERR_slot_1400060d0);
              local_118 = 2;
              goto LAB_14000207f;
            }
            FUN_140002100(s_drop__lld_1400060e0,CONCAT44(uStack_94,local_98),param_3,param_4);
          }
          else {
            iVar1 = strcmp(apcStack_78[0],s_collect_1400060f0);
            if (iVar1 == 0) {
              local_e8 = 0;
              local_ec = 0;
              local_f0 = 0;
              local_90 = 0;
              local_10[0] = 0;
              if (local_108 != 1) {
                puts(s_ERR_cmd_1400060f8);
                local_118 = 2;
                goto LAB_14000207f;
              }
              FUN_140001430((int *)&local_e8,(int *)&local_ec);
              FUN_140001650(&local_f0,&local_90,local_10);
              param_4 = (ulonglong)local_f0;
              param_3 = (ulonglong)local_ec;
              FUN_140002100(s_collect_marked__u_freed__u_live__140006100,(ulonglong)local_e8,param_3
                            ,param_4);
            }
            else {
              iVar1 = strcmp(apcStack_78[0],&DAT_140006130);
              if (iVar1 != 0) {
                puts(s_ERR_cmd_140006168);
                local_118 = 2;
                goto LAB_14000207f;
              }
              local_e4 = 0;
              local_80 = 0;
              local_88 = 0;
              if (local_108 != 1) {
                puts(s_ERR_cmd_140006138);
                local_118 = 2;
                goto LAB_14000207f;
              }
              FUN_140001650(&local_e4,&local_80,&local_88);
              param_3 = local_80;
              param_4 = local_88;
              FUN_140002100(s_stat_live__u_bytes__llu_barriers_140006140,(ulonglong)local_e4,
                            local_80,local_88);
            }
          }
        }
      }
      goto LAB_140001895;
    }
    if (((local_108 != 3) ||
        (uVar2 = FUN_1400017b0(apcStack_78[1],(undefined8 *)local_30), (int)uVar2 == 0)) ||
       ((uVar2 = FUN_1400017b0(apcStack_78[2],(undefined8 *)&local_c0), (int)uVar2 == 0 ||
        ((iStack_bc < 0 || (0xffffffff < CONCAT44(iStack_bc,local_c0))))))) {
      puts(s_ERR_cmd_140006040);
      local_118 = 2;
      goto LAB_14000207f;
    }
    uVar2 = FUN_140001210(local_30[0],local_c0);
    if ((int)uVar2 != 0) goto LAB_140001895;
    puts(s_ERR_slot_140006048);
    local_118 = 2;
LAB_14000207f:
    free(local_e0);
  }
  return local_118;
}

