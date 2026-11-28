/* SBR_PULL3D_FLOAT @ 000be8e4 */

undefined8 SBR_PULL3D_FLOAT(int param_1)

{
  int iVar1;
  ulonglong uVar2;
  float extraout_fr2;
  undefined4 extraout_fr3;
  undefined8 in_xd0;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  FUN_000bed98();
  iVar1 = (int)*(char *)(param_1 + 0x10);
  uVar2 = (**(code **)((int)&PTR_LAB_000be914 + iVar1))();
  if (in_FPSCR_SZ == '\0') {
    uVar2 = (ulonglong)(uint)extraout_fr2;
  }
  else {
    in_xd0 = CONCAT44(extraout_fr2,extraout_fr3);
  }
  if (iVar1 != 0) {
    if (in_FPSCR_SZ == '\0') {
      uVar2 = *(ulonglong *)(param_1 + 0x14);
    }
    else {
      uVar2 = *(ulonglong *)(param_1 + 0x14);
      in_xd0 = *(undefined8 *)(param_1 + 0x1c);
    }
    if (in_FPSCR_PR == '\0') {
      uVar2 = (ulonglong)(uint)((float)(uVar2 >> 0x20) * extraout_fr2 + (float)uVar2);
    }
  }
  if (in_FPSCR_SZ == '\0') {
    in_xd0 = CONCAT44((int)uVar2,(int)uVar2);
  }
  return in_xd0;
}


