/* FUN_00042eb4 @ 00042eb4 */

void FUN_00042eb4(undefined4 param_1)

{
  undefined4 uVar1;
  float fVar2;
  undefined8 uVar3;
  double dVar4;
  double dVar5;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  if (in_FPSCR_SZ == '\0') {
    uVar3 = CONCAT44(*(undefined4 *)DAT_00042efc,*DAT_00042f00);
  }
  else {
    uVar3 = *DAT_00042efc;
  }
  if (*DAT_00042f04 == '\x01') {
    uVar1 = (*(code *)PTR_SBR_PULL3D_FLOAT_00042f0c)(uVar3,PTR_PTR_00042f08);
    if (in_FPSCR_SZ == '\0') {
      dVar4 = (double)CONCAT44(*(undefined4 *)DAT_00042f10,uVar1);
      dVar5 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00042f14,param_1);
    }
    else {
      dVar4 = *DAT_00042f10;
      dVar5 = *(double *)PTR_DAT_00042f14;
    }
    if (in_FPSCR_PR == '\0') {
      dVar4 = (double)CONCAT44((float)((ulonglong)dVar4 >> 0x20) - (float)((ulonglong)dVar5 >> 0x20)
                               ,SUB84(dVar4,0));
    }
    else {
      dVar4 = dVar4 - dVar5;
    }
    dVar4 = (double)(*(code *)PTR_FUN_00042f18)(dVar4);
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar4 = (double)CONCAT44(*(undefined4 *)DAT_00042f10,(int)uVar3);
      dVar5 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00042f1c,param_1);
    }
    else {
      dVar4 = *DAT_00042f10;
      dVar5 = *(double *)PTR_DAT_00042f1c;
    }
    if (in_FPSCR_PR == '\0') {
      fVar2 = (float)((ulonglong)dVar4 >> 0x20) + (float)((ulonglong)dVar5 >> 0x20);
    }
    else {
      fVar2 = (float)((ulonglong)(dVar4 + dVar5) >> 0x20);
    }
    dVar4 = (double)(*(code *)PTR_FUN_00042f20)((ulonglong)(uint)fVar2 << 0x20,dVar5);
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)DAT_00042f10 = (int)((ulonglong)dVar4 >> 0x20);
  }
  else {
    *DAT_00042f10 = dVar4;
  }
  return;
}


