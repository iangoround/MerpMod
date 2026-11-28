/* FUN_000be8ac @ 000be8ac */

uint FUN_000be8ac(void)

{
  float extraout_fr2;
  undefined4 extraout_fr3;
  uint uVar1;
  char in_FPSCR_PR;
  
  FUN_000beca8();
  FUN_000beb6c();
  if (in_FPSCR_PR == '\0') {
    uVar1 = (uint)extraout_fr2;
  }
  else {
    uVar1 = (uint)(double)CONCAT44(extraout_fr2,extraout_fr3);
  }
  return uVar1 & 0xffff;
}


