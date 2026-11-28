/* FUN_00033c9c @ 00033c9c */

void FUN_00033c9c(undefined4 *param_1,char param_2)

{
  char cVar1;
  char cVar2;
  undefined *puVar3;
  undefined8 uVar4;
  char in_FPSCR_SZ;
  
  if (in_FPSCR_SZ == '\0') {
    uVar4 = CONCAT44(*(undefined4 *)DAT_00033e68,*DAT_00033e64);
  }
  else {
    uVar4 = *DAT_00033e68;
  }
  cVar1 = (*(code *)PTR_FUN_00033e6c)();
  cVar2 = '\0';
  if (param_2 == '\0') {
    cVar2 = *DAT_00033e70;
  }
  if (cVar2 == '\0') {
    puVar3 = PTR_LAB_00033e74;
    if (cVar1 == '\x01') {
      puVar3 = PTR_LAB_00033e78;
    }
  }
  else {
    puVar3 = PTR_PTR_00033e7c;
    if (cVar1 == '\x01') {
      puVar3 = PTR_PTR_00033e80;
    }
  }
  uVar4 = (*(code *)PTR_SBR_PULL3D_FLOAT_00033e84)(uVar4,puVar3);
  if (in_FPSCR_SZ == '\0') {
    *(int *)*param_1 = (int)((ulonglong)uVar4 >> 0x20);
  }
  else {
    *(undefined8 *)*param_1 = uVar4;
  }
  return;
}


