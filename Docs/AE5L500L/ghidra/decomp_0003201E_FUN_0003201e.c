/* FUN_0003201e @ 0003201e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0003201e(undefined4 param_1,double param_2,undefined4 *param_3,int param_4)

{
  float fVar1;
  double dVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  double dVar5;
  float fVar6;
  undefined4 in_fr13;
  double dVar7;
  undefined4 in_fr15;
  double dVar8;
  double in_xd8;
  undefined8 in_xd14;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  if (in_FPSCR_SZ == '\0') {
    dVar8 = (double)CONCAT44(*(undefined4 *)*(double **)(param_4 + 4),in_fr15);
    param_2 = (double)CONCAT44((int)((ulonglong)param_2 >> 0x20),*(undefined4 *)_DAT_000321d8);
  }
  else {
    dVar8 = **(double **)(param_4 + 4);
    in_xd8 = *_DAT_000321d8;
  }
  fVar1 = (float)((ulonglong)dVar8 >> 0x20);
  if (in_FPSCR_PR == '\0') {
    fVar6 = SUB84(param_2,0) * fVar1;
  }
  else {
    fVar6 = SUB84(param_2 * dVar8,0);
  }
  if (in_FPSCR_SZ == '\0') {
    *(float *)*param_3 = fVar6;
  }
  else {
    *(double *)*param_3 = in_xd8;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar4 = *(undefined4 *)*param_3;
    dVar5 = (double)CONCAT44(uVar4,fVar6);
    dVar7 = (double)CONCAT44(uVar4,param_1);
  }
  else {
    dVar5 = *(double *)*param_3;
    dVar7 = dVar5;
  }
  uVar4 = SUB84(dVar7,0);
  if (in_FPSCR_PR == '\0') {
    dVar7 = (double)CONCAT44(0x40000000,in_fr13);
    dVar5 = (double)CONCAT44((float)((ulonglong)dVar5 >> 0x20) * 2.0,SUB84(dVar5,0));
  }
  else {
    dVar7 = (double)CONCAT44(0x3f800000,in_fr13) + (double)CONCAT44(0x3f800000,in_fr13);
    dVar5 = dVar5 * dVar7;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_3[1] = (int)((ulonglong)dVar5 >> 0x20);
  }
  else {
    *(double *)param_3[1] = dVar5;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar8 = (double)CONCAT44(fVar1,*(undefined4 *)param_3[1]);
  }
  else {
    in_xd14 = *(undefined8 *)param_3[1];
  }
  dVar5 = (double)FUN_00032848();
  if (in_FPSCR_SZ == '\0') {
    dVar2 = (double)CONCAT44(*(undefined4 *)_DAT_000321d8,SUB84(dVar5,0));
    dVar5 = (double)CONCAT44((int)((ulonglong)dVar5 >> 0x20),0x3f800000);
  }
  else {
    dVar2 = *_DAT_000321d8;
  }
  if (in_FPSCR_PR == '\0') {
    fVar1 = -(float)((ulonglong)dVar2 >> 0x20);
  }
  else {
    fVar1 = (float)((ulonglong)-dVar2 >> 0x20);
  }
  if (in_FPSCR_SZ == '\0') {
    dVar2 = (double)CONCAT44(*(undefined4 *)_DAT_000321d8,0x3f800000);
  }
  else {
    dVar2 = *_DAT_000321d8;
  }
  if (in_FPSCR_PR == '\0') {
    dVar2 = (double)(ulonglong)(uint)(fVar1 * (float)((ulonglong)dVar2 >> 0x20) + SUB84(dVar2,0));
  }
  fVar1 = (float)((ulonglong)dVar8 >> 0x20);
  if (in_FPSCR_SZ == '\0') {
    dVar2 = (double)CONCAT44(fVar1,SUB84(dVar2,0));
  }
  else {
    dVar2 = dVar8;
  }
  if (in_FPSCR_PR == '\0') {
    fVar1 = (SUB84(dVar2,0) * (float)((ulonglong)dVar2 >> 0x20) * fVar1) /
            (float)((ulonglong)dVar7 >> 0x20);
    fVar6 = SUB84(dVar5,0) - fVar1;
    dVar5 = (double)CONCAT44((float)((ulonglong)dVar5 >> 0x20) * fVar6,fVar6);
  }
  else {
    dVar7 = (dVar2 * dVar8 * dVar2 * dVar8) / dVar7;
    fVar1 = SUB84(dVar7,0);
    dVar5 = dVar5 - dVar7;
    dVar5 = dVar5 * dVar5;
  }
  fVar6 = _FUN_000321e0;
  if (in_FPSCR_SZ == '\0') {
    fVar6 = fVar1;
  }
  if (in_FPSCR_PR == '\0') {
    dVar5 = (double)CONCAT44((float)((ulonglong)dVar5 >> 0x20) * DAT_000321dc,SUB84(dVar5,0));
  }
  else {
    dVar5 = dVar5 * (double)CONCAT44(DAT_000321dc,fVar6);
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_3[2] = (int)((ulonglong)dVar5 >> 0x20);
    in_xd14 = CONCAT44(SUB84(dVar8,0),uVar4);
  }
  else {
    *(double *)param_3[2] = dVar5;
  }
  uVar3 = FUN_00032848(in_xd14);
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_3[3] = (int)((ulonglong)uVar3 >> 0x20);
  }
  else {
    *(undefined8 *)param_3[3] = uVar3;
  }
  return;
}


