/* FUN_000362fe @ 000362fe */

void FUN_000362fe(uint param_1)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar4;
  ushort uVar3;
  undefined8 *puVar5;
  ulonglong uVar6;
  ulonglong in_dr14;
  ulonglong uVar7;
  undefined4 in_GBR;
  ushort *puVar8;
  char in_FPSCR_SZ;
  undefined8 local_c;
  
  if (in_FPSCR_SZ == '\0') {
    puVar5 = (undefined8 *)((int)&local_c + 4);
    local_c = CONCAT44(local_c._0_4_,(int)(in_dr14 >> 0x20));
  }
  else {
    puVar5 = &local_c;
    local_c = in_dr14;
  }
  *(undefined4 *)((int)puVar5 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    uVar7 = in_dr14 & 0xffffffff;
  }
  else {
    uVar7 = *DAT_00036514;
  }
  puVar8 = DAT_00036510;
  uVar4 = FUN_00036954();
  *(undefined1 *)((int)puVar8 + 0x33) = uVar4;
  if (puVar8[2] == 0) {
    puVar8[1] = 0xffff;
    *(undefined **)((int)puVar5 + -0x4c) = PTR_FUN_00036518;
LAB_000363bc:
    if (in_FPSCR_SZ == '\0') {
      uVar7 = (ulonglong)param_1;
    }
    uVar3 = (**(code **)((int)puVar5 + -0x4c))(uVar7,PTR_PTR_0003652c);
    puVar8[0x15] = uVar3;
    if (puVar8[0x15] <= *puVar8) {
      uVar3 = *puVar8;
      *(int *)((int)puVar5 + -0xc) = (int)(short)uVar3;
      uVar2 = puVar8[0x15];
      *(int *)((int)puVar5 + -8) = (int)(short)uVar2;
      *puVar8 = uVar3 - uVar2;
      goto LAB_000363ec;
    }
  }
  else {
    if (*(char *)((int)puVar8 + 0x33) != '\x01') {
      cVar1 = *(char *)(puVar8 + 0x1a);
      *(int *)((int)puVar5 + -0x38) = (int)cVar1;
      if (cVar1 == '\x01') {
        uVar3 = *puVar8;
        *(int *)((int)puVar5 + -0x34) = (int)(short)uVar3;
        puVar8[1] = uVar3;
        goto LAB_000363ec;
      }
      *(undefined **)((int)puVar5 + -0x4c) = PTR_FUN_00036518;
      if (in_FPSCR_SZ == '\0') {
        uVar6 = (ulonglong)param_1;
      }
      else {
        uVar6 = uVar7;
      }
      param_1 = (uint)uVar6;
      uVar3 = (*(code *)PTR_FUN_00036518)(uVar6,PTR_PTR_00036524);
      puVar8[0x14] = uVar3;
      uVar3 = puVar8[1];
      *(int *)((int)puVar5 + -0x30) = (int)(short)uVar3;
      uVar2 = puVar8[2];
      *(int *)((int)puVar5 + -0x2c) = (int)(short)uVar2;
      if (uVar3 < uVar2) {
        uVar3 = puVar8[1];
        *(int *)((int)puVar5 + -0x28) = (int)(short)uVar3;
        *(uint *)((int)puVar5 + -0x24) = (uint)uVar3;
        uVar3 = puVar8[0x14];
        *(int *)((int)puVar5 + -0x20) = (int)(short)uVar3;
        uVar3 = (*(code *)PTR_FUN_00036528)(uVar3);
        puVar8[1] = uVar3;
        uVar3 = puVar8[1];
        *(int *)((int)puVar5 + -0x1c) = (int)(short)uVar3;
        *puVar8 = uVar3;
        goto LAB_000363ec;
      }
      uVar3 = puVar8[1];
      *(int *)((int)puVar5 + -0x18) = (int)(short)uVar3;
      *(uint *)((int)puVar5 + -0x14) = (uint)uVar3;
      uVar3 = puVar8[0x14];
      *(int *)((int)puVar5 + -0x10) = (int)(short)uVar3;
      uVar3 = (*(code *)PTR_FUN_00036528)(uVar3);
      puVar8[1] = uVar3;
      goto LAB_000363bc;
    }
    cVar1 = *DAT_0003651c;
    puVar8[1] = 0;
    if (cVar1 == '\x01') goto LAB_000363ec;
    if (in_FPSCR_SZ == '\0') {
      uVar7 = (ulonglong)param_1;
    }
    uVar3 = (*(code *)PTR_FUN_00036518)(uVar7,PTR_PTR_00036520);
    puVar8[0x16] = uVar3;
    uVar3 = *puVar8;
    *(int *)((int)puVar5 + -0x48) = (int)(short)uVar3;
    uVar2 = puVar8[0x16];
    *(int *)((int)puVar5 + -0x44) = (int)(short)uVar2;
    if (uVar2 <= uVar3) {
      uVar3 = puVar8[0x16];
      *(int *)((int)puVar5 + -0x40) = (int)(short)uVar3;
      uVar2 = *puVar8;
      *(int *)((int)puVar5 + -0x3c) = (int)(short)uVar2;
      *puVar8 = uVar2 - uVar3;
      goto LAB_000363ec;
    }
  }
  *puVar8 = 0;
LAB_000363ec:
  if ((puVar8[1] == 0) || (puVar8[2] <= puVar8[1])) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  *(undefined1 *)(puVar8 + 4) = uVar4;
  *(undefined1 *)(puVar8 + 0x1a) = *(undefined1 *)((int)puVar8 + 0x33);
  return;
}


