/* FUN_00033faa @ 00033faa */

void FUN_00033faa(double param_1,undefined4 *param_2)

{
  undefined2 uVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  undefined8 *puVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  double dVar8;
  longlong lVar9;
  undefined4 uVar10;
  double dVar11;
  undefined4 uVar12;
  double dVar13;
  float fVar14;
  undefined8 in_dr12;
  ulonglong uVar15;
  undefined8 in_dr14;
  undefined8 uVar16;
  uint uVar17;
  undefined8 in_xd12;
  bool bVar18;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_2c [16];
  undefined8 uStack_1c;
  undefined8 uStack_14;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_14 = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar5 = &uStack_1c;
    uStack_1c = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar5 = (undefined8 *)auStack_2c;
    uStack_14 = in_dr12;
    uStack_1c = in_xd12;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)DAT_00034194,*DAT_0003419c);
    uVar15 = (ulonglong)*DAT_000341a0;
    uVar12 = *(undefined4 *)(DAT_000341a4 + -0x58);
    *(undefined4 *)((int)puVar5 + -8) = uVar12;
    dVar13 = (double)CONCAT44(uVar12,*(undefined4 *)(DAT_000341a4 + -0x34));
    *(undefined4 *)((int)puVar5 + -4) = *(undefined4 *)(DAT_000341a4 + -0x34);
  }
  else {
    uVar16 = *DAT_00034194;
    uVar15 = *DAT_00034198;
    in_xd12 = *(undefined8 *)DAT_000341a0;
    dVar13 = *(double *)(DAT_000341a4 + -0x58);
    *(double *)((int)puVar5 + -8) = dVar13;
    *(undefined8 *)((int)puVar5 + -4) = *(undefined8 *)(DAT_000341a4 + -0x34);
  }
  uVar1 = *DAT_000341a8;
  cVar2 = (*(code *)PTR_FUN_000341ac)();
  puVar4 = DAT_000341a4;
  if ((cVar2 == '\x01') || (*PTR_DAT_000341b0 == -1)) {
    if (in_FPSCR_SZ == '\0') {
      lVar9 = (ulonglong)DAT_000341b8 << 0x20;
    }
    else {
      lVar9 = CONCAT44(DAT_000341b8,PTR_DAT_000341bc);
    }
    uVar12 = (*(code *)PTR_FUN_000341b4)(lVar9,uVar1);
    if (in_FPSCR_SZ == '\0') {
      uVar12 = (undefined4)((ulonglong)uVar16 >> 0x20);
    }
    uVar7 = (*(code *)PTR_SBR_PULL3D_FLOAT_000341c0)(uVar12,PTR_DAT_000341bc);
    uVar12 = (undefined4)uVar15;
    uVar17 = (uint)uVar7;
    if (in_FPSCR_SZ == '\0') {
      uVar17 = (uint)uVar16;
    }
    dVar11 = (double)CONCAT44((int)((ulonglong)uVar7 >> 0x20),uVar17);
    if (in_FPSCR_SZ == '\0') {
      uVar15 = (ulonglong)uVar17;
    }
    uVar10 = (undefined4)uVar15;
    uVar6 = (*(code *)PTR_SBR_PULL3D_FLOAT_000341c0)(uVar15,PTR_DAT_000341c4);
    if (in_FPSCR_SZ == '\0') {
      dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),uVar6);
      in_xd12 = CONCAT44(uVar12,uVar10);
    }
    dVar8 = (double)(*(code *)PTR_SBR_PULL2D_FLOAT_00034174)(in_xd12,PTR_DAT_000341c8);
    puVar4 = DAT_000341a4;
    if (in_FPSCR_PR == '\0') {
      dVar8 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) * SUB84(dVar11,0) *
                               (float)((ulonglong)dVar8 >> 0x20),SUB84(dVar11,0));
    }
    else {
      dVar8 = dVar11 * dVar11 * dVar8;
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)(DAT_000341a4 + -0x30) = (int)((ulonglong)dVar8 >> 0x20);
    }
    else {
      *(double *)(DAT_000341a4 + -0x30) = dVar8;
    }
  }
  else {
    param_1 = (double)((ulonglong)param_1 & 0xffffffff);
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_000341a4 + -0x30) = 0;
    }
    else {
      *(double *)(DAT_000341a4 + -0x30) = param_1;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),*(undefined4 *)*param_2);
    param_1 = (double)CONCAT44((int)((ulonglong)param_1 >> 0x20),*(undefined4 *)((int)puVar5 + -8));
  }
  if (in_FPSCR_PR == '\0') {
    fVar14 = SUB84(dVar13,0) - SUB84(param_1,0);
  }
  else {
    fVar14 = SUB84(dVar13 - param_1,0);
  }
  if (in_FPSCR_SZ == '\0') {
    dVar13 = (double)CONCAT44(*(undefined4 *)((int)puVar5 + -4),fVar14);
  }
  else {
    dVar13 = *(double *)((int)puVar5 + -4);
  }
  if (in_FPSCR_PR == '\0') {
    fVar14 = (float)((ulonglong)dVar13 >> 0x20);
    dVar13 = (double)CONCAT44(fVar14,SUB84(dVar13,0) - fVar14);
  }
  else {
    dVar13 = dVar13 - dVar13;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44(*(undefined4 *)(puVar4 + -0x30),SUB84(param_1,0));
  }
  else {
    dVar11 = *(double *)(puVar4 + -0x30);
  }
  if (in_FPSCR_PR == '\0') {
    fVar14 = -(float)((ulonglong)dVar11 >> 0x20);
    dVar11 = (double)CONCAT44(fVar14,SUB84(dVar11,0));
    bVar18 = fVar14 < SUB84(dVar13,0);
  }
  else {
    dVar11 = -dVar11;
    bVar18 = dVar11 < dVar13;
  }
  if ((!bVar18) || (*PTR_DAT_000341b0 != -1)) {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(puVar4 + -0x2c) = 0;
    }
    else {
      *(ulonglong *)(puVar4 + -0x2c) = (ulonglong)dVar11 & 0xffffffff;
    }
    uVar3 = 0;
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(puVar4 + -0x2c) = *(undefined4 *)(puVar4 + -0x30);
    }
    else {
      *(undefined8 *)(puVar4 + -0x2c) = *(undefined8 *)(puVar4 + -0x30);
    }
    uVar3 = 1;
  }
  *puVar4 = uVar3;
  return;
}


