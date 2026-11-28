/* SBR_PULL2D_FLOAT @ 000be830 */

undefined8 SBR_PULL2D_FLOAT(int param_1)

{
  int extraout_r3;
  ulonglong uVar1;
  float extraout_fr2;
  undefined4 extraout_fr3;
  undefined8 in_xd0;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  FUN_000beca8();
  uVar1 = (**(code **)((int)&PTR_FUN_000be860 + (uint)*(byte *)(param_1 + 2)))();
  if (in_FPSCR_SZ == '\0') {
    uVar1 = (ulonglong)(uint)extraout_fr2;
  }
  else {
    in_xd0 = CONCAT44(extraout_fr2,extraout_fr3);
  }
  if (extraout_r3 != 0) {
    if (in_FPSCR_SZ == '\0') {
      uVar1 = *(ulonglong *)(param_1 + 0xc);
    }
    else {
      uVar1 = *(ulonglong *)(param_1 + 0xc);
      in_xd0 = *(undefined8 *)(param_1 + 0x14);
    }
    if (in_FPSCR_PR == '\0') {
      uVar1 = (ulonglong)(uint)((float)(uVar1 >> 0x20) * extraout_fr2 + (float)uVar1);
    }
  }
  if (in_FPSCR_SZ == '\0') {
    in_xd0 = CONCAT44((int)uVar1,(int)uVar1);
  }
  return in_xd0;
}


