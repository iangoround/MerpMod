/* FUN_00032aec @ 00032aec */

void FUN_00032aec(undefined4 param_1)

{
  char cVar1;
  undefined8 uVar2;
  char in_FPSCR_SZ;
  
  cVar1 = *DAT_00032c6c;
  if (in_FPSCR_SZ == '\0') {
    uVar2 = CONCAT44(*(undefined4 *)DAT_00032c70,param_1);
  }
  else {
    uVar2 = *DAT_00032c70;
  }
  if ((((cVar1 != *PTR_DAT_00032c74) && (cVar1 != *PTR_DAT_00032c78)) &&
      (cVar1 != *PTR_DAT_00032c7c)) && (cVar1 != *PTR_DAT_00032c80)) {
    return;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)DAT_00032c84 = (int)((ulonglong)uVar2 >> 0x20);
  }
  else {
    *DAT_00032c84 = uVar2;
  }
  FUN_000331a2();
  FUN_00032b3a();
  FUN_00032e04(PTR_DAT_00032c88);
  return;
}


