/* FUN_00033cf8 @ 00033cf8 */

void FUN_00033cf8(undefined4 param_1,undefined4 param_2,undefined4 *param_3,int param_4,char param_5
                 )

{
  undefined8 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  double dVar6;
  float fVar7;
  uint in_fr15;
  double dVar8;
  bool bVar9;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  puVar1 = DAT_00033e90;
  if (param_5 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      dVar8 = (double)CONCAT44(*(undefined4 *)DAT_00033e88,in_fr15);
    }
    else {
      dVar8 = *DAT_00033e88;
    }
    cVar2 = *DAT_00033e70;
  }
  else {
    dVar8 = (double)(ulonglong)in_fr15;
    cVar2 = '\0';
  }
  if (cVar2 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_00033e90 + -1) = *(undefined4 *)PTR_DAT_00033e8c;
      *(undefined4 *)((int)puVar1 + -4) = *(undefined4 *)PTR_DAT_00033e94;
      uVar5 = CONCAT44(*(undefined4 *)PTR_DAT_00033e98,param_2);
    }
    else {
      DAT_00033e90[-1] = *(undefined8 *)PTR_DAT_00033e8c;
      *(undefined8 *)((int)puVar1 + -4) = *(undefined8 *)PTR_DAT_00033e94;
      uVar5 = *(undefined8 *)PTR_DAT_00033e98;
    }
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      uVar5 = CONCAT44(*(undefined4 *)PTR_DAT_00033e9c,param_2);
      *(undefined4 *)(DAT_00033e90 + -1) = *(undefined4 *)PTR_DAT_00033e9c;
      dVar6 = (double)CONCAT44((int)((ulonglong)dVar8 >> 0x20),param_1);
    }
    else {
      uVar5 = *(undefined8 *)PTR_DAT_00033e9c;
      DAT_00033e90[-1] = uVar5;
      dVar6 = dVar8;
    }
    uVar3 = (undefined4)uVar5;
    uVar5 = (*(code *)PTR_SBR_PULL2D_FLOAT_00033ea4)(dVar6,PTR_DAT_00033ea0);
    param_1 = SUB84(dVar6,0);
    if (in_FPSCR_SZ == '\0') {
      *(int *)((int)puVar1 + -4) = (int)((ulonglong)uVar5 >> 0x20);
      uVar5 = CONCAT44(*(undefined4 *)PTR_DAT_00033ea8,uVar3);
    }
    else {
      *(undefined8 *)((int)puVar1 + -4) = uVar5;
      uVar5 = *(undefined8 *)PTR_DAT_00033ea8;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)puVar1 = (int)((ulonglong)uVar5 >> 0x20);
    dVar6 = (double)CONCAT44(*(undefined4 *)(puVar1 + -1),(int)uVar5);
  }
  else {
    *puVar1 = uVar5;
    dVar6 = (double)puVar1[-1];
  }
  fVar7 = (float)((ulonglong)dVar8 >> 0x20);
  if (in_FPSCR_PR == '\0') {
    bVar9 = fVar7 < (float)((ulonglong)dVar6 >> 0x20);
  }
  else {
    bVar9 = dVar8 < dVar6;
  }
  if (bVar9) {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)*param_3 = 0;
    }
    else {
      *(ulonglong *)*param_3 = (ulonglong)dVar6 & 0xffffffff;
    }
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar6 = (double)CONCAT44(*(undefined4 *)((int)puVar1 + -4),SUB84(dVar6,0));
    }
    else {
      dVar6 = *(double *)((int)puVar1 + -4);
    }
    if (in_FPSCR_PR == '\0') {
      dVar8 = (double)CONCAT44(fVar7 * (float)((ulonglong)dVar6 >> 0x20),SUB84(dVar8,0));
    }
    else {
      dVar8 = dVar8 * dVar6;
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)*param_3 = (int)((ulonglong)dVar8 >> 0x20);
    }
    else {
      *(double *)*param_3 = dVar8;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    param_1 = **(undefined4 **)(param_4 + 0xc);
  }
  if (in_FPSCR_SZ == '\0') {
    uVar5 = CONCAT44(*(undefined4 *)*param_3,param_1);
    uVar4 = CONCAT44(*(undefined4 *)PTR_DAT_00033eb4,DAT_00033eb0);
  }
  else {
    uVar5 = *(undefined8 *)*param_3;
    uVar4 = *(undefined8 *)PTR_DAT_00033eb4;
  }
  uVar3 = (*(code *)PTR_FUN_00033eac)(uVar5,uVar4);
  if (in_FPSCR_SZ == '\0') {
    uVar3 = *(undefined4 *)puVar1;
  }
  uVar5 = (*(code *)PTR_FUN_00033eb8)(uVar3);
  if (in_FPSCR_SZ == '\0') {
    *(int *)*(undefined8 **)(param_4 + 0xc) = (int)((ulonglong)uVar5 >> 0x20);
  }
  else {
    **(undefined8 **)(param_4 + 0xc) = uVar5;
  }
  return;
}


