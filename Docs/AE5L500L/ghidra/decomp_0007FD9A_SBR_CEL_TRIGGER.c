/* SBR_CEL_TRIGGER @ 0007fd9a */

void SBR_CEL_TRIGGER(undefined4 param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort *puVar3;
  undefined8 uVar4;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  puVar3 = DAT_0007feec;
  if (in_FPSCR_SZ == '\0') {
    uVar4 = CONCAT44(*(undefined4 *)DAT_0007fee8,param_1);
  }
  else {
    uVar4 = *DAT_0007fee8;
  }
  if (*(char *)(DAT_0007feec + 4) == '\x01') {
    if (in_FPSCR_SZ == '\0') {
      uVar4 = CONCAT44((int)((ulonglong)uVar4 >> 0x20),*(undefined4 *)PTR_DAT_0007fef0);
    }
    if (in_FPSCR_PR == '\0' && (float)uVar4 < (float)((ulonglong)uVar4 >> 0x20)) {
      if (*(ushort *)PTR_DAT_0007fefc <= DAT_0007feec[1]) {
        *(undefined1 *)(DAT_0007feec + 5) = 1;
        *puVar3 = 0;
      }
      uVar1 = (*(code *)PTR_FUN_0007fef4)(puVar3[1],1);
      puVar3 = DAT_0007feec;
      goto LAB_0007fdfe;
    }
    uVar1 = (*(code *)PTR_FUN_0007fef4)(*DAT_0007feec,1);
    puVar3 = DAT_0007feec;
    *DAT_0007feec = uVar1;
    if (*(ushort *)PTR_DAT_0007fef8 <= *puVar3) {
      uVar2 = (*(code *)PTR_FUN_0007feb4)(1);
      *DAT_0007feb8 = uVar2;
      puVar3 = DAT_0007feec;
      *(undefined1 *)((int)DAT_0007feec + 0xd) = 1;
    }
  }
  uVar1 = 0;
LAB_0007fdfe:
  puVar3[1] = uVar1;
  return;
}


