/* FUN_00021a18 @ 00021a18 */

void FUN_00021a18(undefined4 param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined1 uVar4;
  undefined8 *puVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  undefined4 uVar12;
  undefined8 in_dr12;
  undefined8 in_dr14;
  undefined8 in_xd12;
  undefined4 in_GBR;
  int iVar13;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 local_2c [16];
  undefined8 uStack_1c;
  undefined8 uStack_14;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_14 = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar5 = &uStack_1c;
    uStack_1c = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar5 = (undefined8 *)local_2c;
    uStack_14 = in_dr12;
    uStack_1c = in_xd12;
  }
  *(undefined4 *)((int)puVar5 + -4) = in_GBR;
  iVar13 = DAT_00021c68;
  uVar4 = (*(code *)PTR_FUN_00021c6c)();
  *(undefined1 *)((int)puVar5 + -0x10) = uVar4;
  cVar1 = *DAT_00021c70;
  uVar6 = (*(code *)PTR_SBR_PULL2D_FLOAT_00021c78)(PTR_PTR_00021c74);
  if (in_FPSCR_SZ == '\0') {
    uVar9 = CONCAT44(*(undefined4 *)DAT_00021c80,Front_Oxygen_Sensor_Rich_Limit);
    uVar11 = CONCAT44(*(undefined4 *)DAT_00021c80,uVar6);
  }
  else {
    uVar9 = *DAT_00021c80;
    uVar11 = uVar9;
  }
  uVar12 = Front_Oxygen_Sensor_Rich_Limit;
  uVar7 = (*(code *)PTR_FUN_00021c84)(uVar9);
  uVar6 = (undefined4)uVar7;
  if (in_FPSCR_SZ == '\0') {
    *(int *)((int)puVar5 + -0xc) = (int)((ulonglong)uVar7 >> 0x20);
    uVar6 = (undefined4)uVar9;
  }
  else {
    *(undefined8 *)((int)puVar5 + -0xc) = uVar7;
  }
  uVar9 = CONCAT44(0x3f800000,uVar6);
  if (in_FPSCR_PR == '\0') {
    uVar9 = CONCAT44(((float)((ulonglong)uVar11 >> 0x20) + -1.0) * (float)uVar11 + 1.0,uVar6);
  }
  if (in_FPSCR_SZ == '\0') {
    uVar9 = CONCAT44((int)((ulonglong)uVar9 >> 0x20),uVar12);
  }
  uVar8 = (*(code *)PTR_FUN_00021c84)(uVar9);
  iVar3 = DAT_00021c94;
  cVar2 = *(char *)((int)puVar5 + -0x10);
  if (in_FPSCR_SZ == '\0') {
    uVar8 = CONCAT44((int)(uVar8 >> 0x20),(int)uVar11);
  }
  uVar6 = (undefined4)(uVar8 >> 0x20);
  if (*PTR_DAT_00021c8c != -1) {
    if ((*DAT_00021c90 == '\x01') || (cVar1 == '\0')) {
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)(DAT_00021c94 + -0x18) = 0x3f800000;
        *(undefined4 *)(iVar3 + -0x14) = 0x3f800000;
        *(undefined4 *)(iVar3 + -0x10) = 0x3f800000;
        *(undefined4 *)(iVar3 + -0xc) = 0x3f800000;
        *(undefined4 *)(iVar3 + -8) = 0x3f800000;
      }
      else {
        *(ulonglong *)(DAT_00021c94 + -0x18) = CONCAT44(0x3f800000,param_1);
        *(ulonglong *)(iVar3 + -0x14) = CONCAT44(0x3f800000,param_1);
        *(ulonglong *)(iVar3 + -0x10) = CONCAT44(0x3f800000,param_1);
        *(ulonglong *)(iVar3 + -0xc) = CONCAT44(0x3f800000,param_1);
        *(ulonglong *)(iVar3 + -8) = CONCAT44(0x3f800000,param_1);
      }
      goto LAB_00021b24;
    }
    cVar1 = *(char *)(iVar13 + 0x19);
    *(int *)((int)puVar5 + -8) = (int)cVar1;
    if ((cVar1 == '\x01') || (cVar2 == '\x01')) {
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)(DAT_00021c94 + -0x18) = uVar6;
        *(undefined4 *)(iVar3 + -8) = *(undefined4 *)((int)puVar5 + -0xc);
        *(undefined4 *)(iVar3 + -0x14) = uVar6;
        *(undefined4 *)(iVar3 + -0x10) = uVar6;
        *(undefined4 *)(iVar3 + -0xc) = uVar6;
      }
      else {
        *(ulonglong *)(DAT_00021c94 + -0x18) = uVar8;
        *(undefined8 *)(iVar3 + -8) = *(undefined8 *)((int)puVar5 + -0xc);
        *(ulonglong *)(iVar3 + -0x14) = uVar8;
        *(ulonglong *)(iVar3 + -0x10) = uVar8;
        *(ulonglong *)(iVar3 + -0xc) = uVar8;
      }
      goto LAB_00021b24;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    *(undefined4 *)(DAT_00021c94 + -0x18) = uVar6;
    *(undefined4 *)(iVar3 + -8) = *(undefined4 *)((int)puVar5 + -0xc);
    uVar11 = CONCAT44(*(undefined4 *)PTR_DAT_00021ca0,DAT_00021c9c);
    uVar8 = CONCAT44(uVar6,*(undefined4 *)(iVar3 + -0x14));
    uVar10 = CONCAT44(uVar6,DAT_00021c9c);
  }
  else {
    *(ulonglong *)(DAT_00021c94 + -0x18) = uVar8;
    *(undefined8 *)(iVar3 + -8) = *(undefined8 *)((int)puVar5 + -0xc);
    uVar11 = *(undefined8 *)PTR_DAT_00021ca0;
    uVar10 = uVar8;
  }
  uVar11 = (*(code *)PTR_FUN_00021c98)(uVar8,uVar11);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar3 + -0x14) = (int)((ulonglong)uVar11 >> 0x20);
    uVar11 = CONCAT44(*(undefined4 *)PTR_DAT_00021ca4,(int)uVar10);
    uVar8 = (ulonglong)*(uint *)(iVar3 + -0x10);
  }
  else {
    *(undefined8 *)(iVar3 + -0x14) = uVar11;
    uVar11 = *(undefined8 *)PTR_DAT_00021ca4;
    uVar8 = uVar10;
  }
  uVar11 = (*(code *)PTR_FUN_00021c98)(uVar8,uVar11);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar3 + -0x10) = (int)((ulonglong)uVar11 >> 0x20);
    uVar11 = CONCAT44(*(undefined4 *)PTR_DAT_00021ca8,(int)uVar10);
    uVar10 = (ulonglong)*(uint *)(iVar3 + -0xc);
  }
  else {
    *(undefined8 *)(iVar3 + -0x10) = uVar11;
    uVar11 = *(undefined8 *)PTR_DAT_00021ca8;
  }
  uVar11 = (*(code *)PTR_FUN_00021c98)(uVar10,uVar11);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar3 + -0xc) = (int)((ulonglong)uVar11 >> 0x20);
  }
  else {
    *(undefined8 *)(iVar3 + -0xc) = uVar11;
  }
LAB_00021b24:
  *(bool *)(iVar13 + 0x19) = cVar2 == '\x01';
  return;
}


