/* FUN_00031d90 @ 00031d90 */

void FUN_00031d90(uint param_1,undefined4 *param_2,char param_3)

{
  char cVar1;
  ushort uVar2;
  undefined *puVar3;
  code *pcVar4;
  double *pdVar5;
  undefined8 *puVar6;
  undefined4 uVar9;
  double dVar7;
  undefined8 uVar8;
  undefined4 uVar10;
  float fVar11;
  ulonglong uVar12;
  undefined *puVar14;
  double dVar13;
  undefined4 in_fr13;
  double dVar15;
  ulonglong uVar16;
  double dVar17;
  double in_xd12;
  undefined8 in_xd14;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  pdVar5 = DAT_00031f28;
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)DAT_00031f18,*(undefined4 *)DAT_00031f04);
    dVar15 = (double)CONCAT44(*(undefined4 *)DAT_00031f1c,in_fr13);
  }
  else {
    uVar16 = *DAT_00031f18;
    in_xd14 = *DAT_00031f04;
    dVar15 = *DAT_00031f1c;
  }
  uVar2 = *DAT_00031f20;
  cVar1 = *DAT_00031f24;
  if (in_FPSCR_SZ == '\0') {
    dVar15 = (double)CONCAT44((int)((ulonglong)dVar15 >> 0x20),
                              *(undefined4 *)((int)DAT_00031f28 + -0xc));
  }
  else {
    in_xd12 = *(double *)((int)DAT_00031f28 + -0xc);
  }
  uVar12 = (ulonglong)param_1;
  if (param_3 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      uVar12 = CONCAT44(*(undefined4 *)DAT_00031f2c,param_1);
    }
    else {
      uVar12 = *DAT_00031f2c;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    uVar12 = CONCAT44((int)(uVar12 >> 0x20),*(undefined4 *)PTR_DAT_00031f30);
  }
  fVar11 = (float)(uVar12 >> 0x20);
  if (in_FPSCR_PR == '\0' && (float)uVar12 < fVar11) {
    if (in_FPSCR_SZ == '\0') {
      uVar12 = CONCAT44(fVar11,*(undefined4 *)PTR_DAT_00031f34);
    }
    if (in_FPSCR_PR == '\0' && (float)uVar12 < (float)(uVar12 >> 0x20)) {
      *(undefined1 *)param_2[2] = 0;
    }
  }
  else {
    *(undefined1 *)param_2[2] = 1;
  }
  puVar14 = PTR_SBR_PULL3D_FLOAT_00031f3c;
  uVar9 = (*(code *)PTR_SBR_PULL3D_FLOAT_00031f3c)(uVar16,PTR_PTR_00031f38);
  if (in_FPSCR_SZ == '\0') {
    uVar9 = DAT_00031f44;
  }
  dVar7 = (double)(*(code *)PTR_FUN_00031f40)(uVar9);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(pdVar5 + -1) = (int)((ulonglong)dVar7 >> 0x20);
    in_xd12 = (double)CONCAT44(SUB84(dVar15,0),*(undefined4 *)(pdVar5 + -1));
  }
  else {
    pdVar5[-1] = dVar7;
  }
  if (in_FPSCR_PR == '\0') {
    in_xd12 = (double)CONCAT44((float)((ulonglong)in_xd12 >> 0x20) * SUB84(in_xd12,0),
                               SUB84(in_xd12,0));
  }
  else {
    in_xd12 = in_xd12 * in_xd12;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)((int)pdVar5 + -4) = (int)((ulonglong)in_xd12 >> 0x20);
  }
  else {
    *(double *)((int)pdVar5 + -4) = in_xd12;
  }
  uVar12 = uVar16;
  uVar8 = (*(code *)puVar14)(uVar16,PTR_PTR_00031f48);
  puVar6 = DAT_00031f4c;
  if (in_FPSCR_SZ == '\0') {
    *(int *)((int)DAT_00031f4c + -0xc) = (int)((ulonglong)uVar8 >> 0x20);
    dVar7 = (double)(uVar16 & 0xffffffff);
    pcVar4 = (code *)PTR_SBR_PULL2D_FLOAT_00031f54;
  }
  else {
    *(undefined8 *)((int)DAT_00031f4c + -0xc) = uVar8;
    dVar7 = dVar15;
    pcVar4 = (code *)PTR_SBR_PULL2D_FLOAT_00031f54;
  }
  uVar9 = SUB84(dVar7,0);
  PTR_SBR_PULL2D_FLOAT_00031f54 = pcVar4;
  uVar8 = (*pcVar4)(dVar7,PTR_DAT_00031f50);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(puVar6 + -1) = (int)((ulonglong)uVar8 >> 0x20);
    dVar7 = *(double *)((int)puVar6 + -0xc);
  }
  else {
    puVar6[-1] = uVar8;
    dVar7 = *(double *)((int)puVar6 + -0xc);
  }
  if (in_FPSCR_PR == '\0') {
    dVar7 = (double)CONCAT44((float)((ulonglong)dVar7 >> 0x20) * SUB84(dVar7,0),SUB84(dVar7,0));
  }
  else {
    dVar7 = dVar7 * dVar7;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)pdVar5 = (int)((ulonglong)dVar7 >> 0x20);
  }
  else {
    *pdVar5 = dVar7;
  }
  if ((cVar1 == '\x01') || (*(char *)param_2[2] == '\0')) {
    if (in_FPSCR_SZ == '\0') {
      dVar7 = (double)CONCAT44(*(undefined4 *)pdVar5,uVar9);
    }
    else {
      dVar7 = *pdVar5;
    }
    uVar8 = (*pcVar4)(dVar7,PTR_PTR_00031f6c);
    uVar9 = (undefined4)uVar12;
    if (in_FPSCR_SZ == '\0') {
      *(int *)((int)puVar6 + -4) = (int)((ulonglong)uVar8 >> 0x20);
      dVar7 = (double)((ulonglong)dVar7 & 0xffffffff);
    }
    else {
      *(undefined8 *)((int)puVar6 + -4) = uVar8;
      dVar7 = dVar15;
    }
    uVar8 = (*pcVar4)(dVar7,PTR_DAT_00031f70);
    uVar10 = (undefined4)uVar8;
    if (in_FPSCR_SZ == '\0') {
      *(int *)puVar6 = (int)((ulonglong)uVar8 >> 0x20);
    }
    else {
      *puVar6 = uVar8;
    }
    dVar7 = (double)CONCAT44(0x3f800000,uVar10);
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44(0x3f800000,uVar9);
      dVar7 = (double)CONCAT44(0x3f800000,uVar10);
    }
    else {
      dVar17 = (double)CONCAT44(0x3f800000,uVar10);
    }
  }
  else {
    uVar16 = uVar12;
    uVar8 = (*(code *)puVar14)(uVar12,PTR_DAT_00031f58);
    uVar9 = (undefined4)uVar16;
    puVar14 = SUB84(dVar7,0);
    if (in_FPSCR_SZ == '\0') {
      *(int *)((int)puVar6 + -4) = (int)((ulonglong)uVar8 >> 0x20);
      dVar7 = (double)(uVar12 & 0xffffffff);
    }
    else {
      *(undefined8 *)((int)puVar6 + -4) = uVar8;
      dVar7 = dVar15;
    }
    uVar10 = SUB84(dVar7,0);
    uVar8 = (*pcVar4)(dVar7,PTR_DAT_00031f5c);
    if (in_FPSCR_SZ == '\0') {
      *(int *)puVar6 = (int)((ulonglong)uVar8 >> 0x20);
    }
    else {
      *puVar6 = uVar8;
    }
    if (in_FPSCR_PR == '\0') {
      dVar7 = (double)CONCAT44((float)uVar2,uVar10);
    }
    else {
      dVar7 = (double)uVar2;
    }
    puVar3 = PTR_DAT_00031f64;
    if (in_FPSCR_SZ == '\0') {
      puVar3 = puVar14;
    }
    if (in_FPSCR_PR == '\0') {
      dVar7 = (double)CONCAT44((float)((ulonglong)dVar7 >> 0x20) * DAT_00031f60,SUB84(dVar7,0));
    }
    else {
      dVar7 = dVar7 * (double)CONCAT44(DAT_00031f60,puVar3);
    }
    uVar8 = (*pcVar4)(dVar7,PTR_DAT_00031f64);
    uVar10 = (undefined4)uVar8;
    if (in_FPSCR_SZ == '\0') {
      uVar10 = uVar9;
    }
    dVar17 = (double)CONCAT44((int)((ulonglong)uVar8 >> 0x20),uVar10);
    if (in_FPSCR_SZ == '\0') {
      in_xd14 = CONCAT44(uVar10,SUB84(dVar7,0));
    }
    dVar7 = (double)(*pcVar4)(in_xd14,PTR_DAT_00031f68);
  }
  if (in_FPSCR_SZ == '\0') {
    dVar13 = (double)CONCAT44(*(undefined4 *)((int)puVar6 + -4),*(undefined4 *)puVar6);
  }
  else {
    dVar13 = *(double *)((int)puVar6 + -4);
  }
  if (in_FPSCR_PR == '\0') {
    dVar7 = (double)CONCAT44((float)((ulonglong)dVar13 >> 0x20) * SUB84(dVar13,0) *
                             (float)((ulonglong)dVar17 >> 0x20) * (float)((ulonglong)dVar7 >> 0x20),
                             SUB84(dVar13,0));
  }
  else {
    dVar7 = dVar13 * dVar13 * dVar17 * dVar7;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)*param_2 = (int)((ulonglong)dVar7 >> 0x20);
  }
  else {
    *(double *)*param_2 = dVar7;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar7 = (double)CONCAT44(*(undefined4 *)*param_2,SUB84(dVar7,0));
  }
  else {
    dVar7 = *(double *)*param_2;
  }
  if (in_FPSCR_PR == '\0') {
    dVar7 = (double)CONCAT44((float)((ulonglong)dVar7 >> 0x20) * SUB84(dVar15,0),SUB84(dVar7,0));
  }
  else {
    dVar7 = dVar7 * dVar15;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_2[1] = (int)((ulonglong)dVar7 >> 0x20);
  }
  else {
    *(double *)param_2[1] = dVar7;
  }
  return;
}


