/* sWgdc0 @ 00013d58 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sWgdc0(undefined *param_1,undefined4 param_2)

{
  char cVar1;
  char cVar2;
  undefined *puVar3;
  code *pcVar4;
  int iVar5;
  undefined1 uVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  int iVar10;
  undefined *puVar11;
  undefined8 *puVar12;
  undefined4 *puVar13;
  undefined8 uVar14;
  float fVar15;
  undefined8 uVar16;
  double dVar17;
  longlong lVar18;
  double dVar19;
  undefined4 uVar20;
  double dVar21;
  undefined *puVar22;
  undefined8 in_dr12;
  uint uVar24;
  ulonglong uVar23;
  undefined8 in_dr14;
  ulonglong uVar25;
  undefined4 uVar26;
  undefined8 in_xd4;
  undefined8 in_xd12;
  ulonglong in_xd14;
  undefined4 in_GBR;
  int iVar27;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_40 [16];
  undefined8 uStack_30;
  undefined8 uStack_28;
  
  uVar24 = (uint)in_dr12;
  if (in_FPSCR_SZ == '\0') {
    uStack_28 = CONCAT44(uVar24,(int)((ulonglong)in_dr12 >> 0x20));
    puVar12 = &uStack_30;
    uStack_30 = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar12 = (undefined8 *)auStack_40;
    uStack_28 = in_dr12;
    uStack_30 = in_xd12;
  }
  *(undefined4 *)((int)puVar12 + -4) = in_GBR;
  puVar13 = (undefined4 *)((int)puVar12 + -0x60);
  if (in_FPSCR_SZ == '\0') {
    uVar24 = *DAT_00013f88;
    param_2 = *(undefined4 *)DAT_00013f8c;
    *(undefined4 *)((int)puVar12 + -0x34) = param_2;
  }
  else {
    in_xd12 = *(undefined8 *)DAT_00013f88;
    *(undefined8 *)((int)puVar12 + -0x34) = *DAT_00013f8c;
  }
  cVar9 = *DAT_00013f90;
  iVar27 = DAT_00013f84;
  uVar6 = (*(code *)PTR_FUN_00013f94)();
  *(undefined1 *)((int)puVar12 + -0x30) = uVar6;
  uVar6 = (*(code *)PTR_FUN_00013f98)();
  *(undefined1 *)((int)puVar12 + -0x2c) = uVar6;
  cVar7 = (*(code *)PTR_FUN_00013f9c)();
  uVar6 = (*(code *)PTR_FUN_00013fa0)();
  *(undefined1 *)((int)puVar12 + -0x28) = uVar6;
  cVar8 = (*(code *)PTR_FUN_00013fa4)();
  (*(code *)PTR_FUN_00013fa8)();
  if (in_FPSCR_SZ == '\0') {
    uVar25 = (ulonglong)*(uint *)DAT_00013fb0;
    uVar23 = (ulonglong)uVar24;
  }
  else {
    uVar25 = *DAT_00013fac;
    in_xd14 = *DAT_00013fb0;
    uVar23 = *DAT_00013fb4;
  }
  uVar6 = (*(code *)PTR_FUN_00013fb8)();
  puVar11 = HOOKPULL_WGDC;
  *(undefined1 *)((int)puVar12 + -0x24) = uVar6;
  *(undefined1 *)((int)puVar12 + -0x20) = *DAT_00013fbc;
  *(undefined1 *)((int)puVar12 + -0x1c) = *DAT_00013fc0;
  cVar1 = *DAT_00013fc4;
  *(undefined1 *)((int)puVar12 + -0x18) = *DAT_00013fc8;
  cVar2 = *DAT_00013fcc;
  *(undefined1 *)((int)puVar12 + -0x14) = *(undefined1 *)(iVar27 + 0x6c);
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)((int)puVar12 + -0x34),(int)uVar23);
  }
  else {
    uVar16 = *(undefined8 *)((int)puVar12 + -0x34);
    in_xd4 = in_xd12;
  }
  uVar16 = (*(code *)HOOKPULL_WGDC)(uVar16,HOOKTABLE_WGDC_INITIAL);
  uVar26 = (undefined4)uVar25;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x5c) = (int)((ulonglong)uVar16 >> 0x20);
    uVar25 = uVar23 & 0xffffffff;
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x5c) = uVar16;
    in_xd4 = in_xd12;
  }
  uVar20 = (undefined4)uVar25;
  uVar16 = (*(code *)puVar11)(uVar25,PTR_DAT_00013fdc);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x48) = (int)((ulonglong)uVar16 >> 0x20);
    uVar25 = CONCAT44(uVar26,uVar20);
    pcVar4 = (code *)PTR_SBR_PULL2D_FLOAT_00013fe4;
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x48) = uVar16;
    uVar25 = in_xd14;
    pcVar4 = (code *)PTR_SBR_PULL2D_FLOAT_00013fe4;
  }
  PTR_SBR_PULL2D_FLOAT_00013fe4 = pcVar4;
  uVar16 = (*pcVar4)(uVar25,PTR_DAT_00013fe0);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x44) = (int)((ulonglong)uVar16 >> 0x20);
    in_xd14 = CONCAT44(uVar26,(int)uVar25);
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x44) = uVar16;
  }
  uVar16 = (*pcVar4)(in_xd14,PTR_DAT_00013fe8);
  uVar26 = (undefined4)uVar23;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x40) = (int)((ulonglong)uVar16 >> 0x20);
    uVar23 = in_xd14 & 0xffffffff;
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x40) = uVar16;
  }
  uVar16 = (*pcVar4)(uVar23,PTR_DAT_00013fec);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x3c) = (int)((ulonglong)uVar16 >> 0x20);
    uVar16 = CONCAT44(*(undefined4 *)((int)puVar12 + -0x34),uVar26);
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x3c) = uVar16;
    uVar16 = *(undefined8 *)((int)puVar12 + -0x34);
    in_xd4 = in_xd12;
  }
  uVar14 = (*(code *)puVar11)(uVar16,HOOKTABLE_WGDC_MAX);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x4c) = (int)((ulonglong)uVar14 >> 0x20);
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x4c) = uVar14;
  }
  if (*(char *)((int)puVar12 + -0x24) == '\x01') {
    puVar11 = PTR_DAT_00013ff4;
  }
  else {
    puVar11 = PTR_DAT_00013ff8;
    if (cVar2 == '\x04') {
      puVar11 = PTR_DAT_00013ffc;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    in_xd12 = CONCAT44(uVar26,(int)uVar16);
  }
  uVar16 = (*pcVar4)(in_xd12,puVar11);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00013fd8 + -0x30) = (int)((ulonglong)uVar16 >> 0x20);
  }
  else {
    *(undefined8 *)(DAT_00013fd8 + -0x30) = uVar16;
  }
  iVar5 = DAT_00013fd8;
  for (iVar10 = 0; iVar10 < 0xb; iVar10 = iVar10 + 1) {
    *puVar13 = 0;
    puVar13 = puVar13 + 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar17 = (double)CONCAT44(*(undefined4 *)(DAT_00013fd8 + -0x4c),(int)in_xd12);
    dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00013fd8 + -0x48),param_2);
  }
  else {
    dVar17 = *(double *)(DAT_00013fd8 + -0x4c);
    dVar21 = *(double *)(DAT_00013fd8 + -0x48);
  }
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                              (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
  }
  else {
    dVar17 = dVar17 * dVar21;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00013fd8 + -0x44),SUB84(dVar21,0));
  }
  else {
    dVar21 = *(double *)(DAT_00013fd8 + -0x44);
  }
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                              (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
  }
  else {
    dVar17 = dVar17 * dVar21;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00013fd8 + -0x3c),SUB84(dVar21,0));
  }
  else {
    dVar21 = *(double *)(DAT_00013fd8 + -0x3c);
  }
  if (in_FPSCR_PR == '\0') {
    fVar15 = (float)((ulonglong)dVar17 >> 0x20) * (float)((ulonglong)dVar21 >> 0x20);
  }
  else {
    fVar15 = (float)((ulonglong)(dVar17 * dVar21) >> 0x20);
  }
  puVar11 = PTR_DAT_00014008;
  if (in_FPSCR_SZ == '\0') {
    puVar11 = param_1;
  }
  uVar14 = CONCAT44(Max_Wastegate_Duty_Limit_PostCompensation,puVar11);
  lVar18 = (ulonglong)(uint)fVar15 << 0x20;
  uVar16 = (*(code *)PTR_FUN_00014000)(lVar18,uVar14);
  uVar26 = (undefined4)uVar14;
  uVar20 = (undefined4)lVar18;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -0x50) = (int)((ulonglong)uVar16 >> 0x20);
  }
  else {
    *(undefined8 *)(iVar5 + -0x50) = uVar16;
  }
  if (((((cVar9 == '\x01') || (*(char *)((int)puVar12 + -0x30) == '\x01')) ||
       (*(char *)(iVar27 + 0x6f) == '\x01')) ||
      ((*(char *)((int)puVar12 + -0x2c) == '\x02' || (cVar7 == '\x02')))) ||
     ((*(char *)((int)puVar12 + -0x28) == '\x02' ||
      ((cVar9 = *(char *)(iVar27 + 0x70), *(int *)((int)puVar12 + -0x10) = (int)cVar9,
       cVar9 == '\x01' || (cVar8 == '\x02')))))) {
    *(undefined4 *)((int)puVar12 + -0x3c) = 1;
    *(undefined4 *)((int)puVar12 + -0x54) = 1;
    *(undefined4 *)((int)puVar12 + -0x58) = 1;
    *(undefined4 *)((int)puVar12 + -0x5c) = 1;
  }
  else if (*PTR_DAT_00014008 == '\0') {
LAB_00013f7a:
    *(undefined4 *)((int)puVar12 + -0x4c) = 1;
    *(undefined4 *)((int)puVar12 + -0x50) = 1;
  }
  else {
    cVar9 = *(char *)((int)puVar12 + -0x20);
    if (cVar9 == '\x01') {
      *(undefined4 *)((int)puVar12 + -0x38) = 1;
      *(undefined4 *)((int)puVar12 + -0x40) = 1;
      *(undefined4 *)((int)puVar12 + -0x48) = 1;
    }
    else {
      cVar7 = *(char *)(iVar27 + 0x7e);
      *(int *)((int)puVar12 + -0xc) = (int)cVar7;
      if ((cVar7 == '\x01') && (cVar9 == '\0')) {
        if (*(char *)((int)puVar12 + -0x1c) == '\x01') {
LAB_00013f6c:
          *(undefined4 *)((int)puVar12 + -0x3c) = 1;
          *(undefined4 *)((int)puVar12 + -0x4c) = 1;
          goto LAB_00013f72;
        }
      }
      else {
        if ((cVar9 != '\0') ||
           (cVar9 = *(char *)(iVar27 + 0x71), *(int *)((int)puVar12 + -8) = (int)cVar9,
           cVar9 != '\x01')) goto LAB_00013f7a;
        if (in_FPSCR_SZ == '\0') {
          dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00013fd8 + -0x34),
                                    *(undefined4 *)(DAT_00013fd8 + -0x38));
        }
        else {
          dVar21 = *(double *)(DAT_00013fd8 + -0x34);
        }
        if (in_FPSCR_PR != '\0' || SUB84(dVar21,0) <= (float)((ulonglong)dVar21 >> 0x20))
        goto LAB_00013f6c;
      }
      *(undefined4 *)((int)puVar12 + -0x38) = 1;
      *(undefined4 *)((int)puVar12 + -0x44) = 1;
    }
LAB_00013f72:
    *(undefined4 *)((int)puVar12 + -0x50) = 1;
    *(undefined4 *)((int)puVar12 + -0x54) = 1;
    *(undefined4 *)((int)puVar12 + -0x58) = 1;
  }
  if (*(int *)((int)puVar12 + -0x5c) == 1) {
    uVar20 = 0;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_00014228 + -0x60) = 0;
    }
    else {
      *(undefined8 *)(DAT_00014228 + -0x60) = in_xd4;
    }
  }
  if (*(int *)((int)puVar12 + -0x58) == 1) {
    uVar20 = 0;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_00014228 + -0x68) = 0;
    }
    else {
      *(undefined8 *)(DAT_00014228 + -0x68) = in_xd4;
    }
  }
  if (*(int *)((int)puVar12 + -0x54) == 1) {
    uVar20 = 0;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_00014228 + -100) = 0;
    }
    else {
      *(undefined8 *)(DAT_00014228 + -100) = in_xd4;
    }
  }
  iVar5 = DAT_00014228;
  if (*(int *)((int)puVar12 + -0x50) == 1) {
    if (in_FPSCR_SZ == '\0') {
      dVar19 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x68),uVar20);
      dVar17 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x5c),(int)uVar16);
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x48),SUB84(dVar21,0));
    }
    else {
      dVar19 = *(double *)(DAT_00014228 + -0x68);
      dVar17 = *(double *)(DAT_00014228 + -0x5c);
      dVar21 = *(double *)(DAT_00014228 + -0x48);
    }
    if (in_FPSCR_PR == '\0') {
      dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                                (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
    }
    else {
      dVar17 = dVar17 * dVar21;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x44),SUB84(dVar21,0));
    }
    else {
      dVar21 = *(double *)(DAT_00014228 + -0x44);
    }
    if (in_FPSCR_PR == '\0') {
      fVar15 = (float)((ulonglong)dVar17 >> 0x20) * (float)((ulonglong)dVar21 >> 0x20);
    }
    else {
      fVar15 = (float)((ulonglong)(dVar17 * dVar21) >> 0x20);
    }
    if (in_FPSCR_SZ == '\0') {
      uVar16 = CONCAT44(*(undefined4 *)(DAT_00014228 + -0x3c),SUB84(dVar21,0));
    }
    else {
      uVar16 = *(undefined8 *)(DAT_00014228 + -0x3c);
    }
    if (in_FPSCR_PR == '\0') {
      dVar19 = (double)CONCAT44(fVar15 * (float)((ulonglong)uVar16 >> 0x20) +
                                (float)((ulonglong)dVar19 >> 0x20),SUB84(dVar19,0));
    }
    if (in_FPSCR_SZ == '\0') {
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -100),(int)uVar16);
    }
    else {
      dVar21 = *(double *)(DAT_00014228 + -100);
    }
    if (in_FPSCR_PR == '\0') {
      fVar15 = (float)((ulonglong)dVar19 >> 0x20) + (float)((ulonglong)dVar21 >> 0x20);
    }
    else {
      fVar15 = (float)((ulonglong)(dVar19 + dVar21) >> 0x20);
    }
    lVar18 = (ulonglong)(uint)fVar15 << 0x20;
    if (in_FPSCR_SZ == '\0') {
      uVar16 = CONCAT44(*(undefined4 *)(DAT_00014228 + -0x50),uVar26);
    }
    else {
      uVar16 = *(undefined8 *)(DAT_00014228 + -0x50);
    }
    uVar14 = (*(code *)PTR_FUN_0001422c)(lVar18,uVar16);
    uVar26 = (undefined4)uVar16;
    uVar20 = (undefined4)lVar18;
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar5 + -0x38) = (int)((ulonglong)uVar14 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar5 + -0x38) = uVar14;
    }
  }
  if (*(int *)((int)puVar12 + -0x4c) == 1) {
    if (in_FPSCR_SZ == '\0') {
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x38),SUB84(dVar21,0));
      *(undefined4 *)(DAT_00014228 + -0x60) = *(undefined4 *)(DAT_00014228 + -0x38);
    }
    else {
      dVar21 = *(double *)(DAT_00014228 + -0x38);
      *(double *)(DAT_00014228 + -0x60) = dVar21;
    }
  }
  iVar5 = DAT_00014228;
  if (*(int *)((int)puVar12 + -0x48) == 1) {
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x30),uVar20);
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x48),SUB84(dVar21,0));
    }
    else {
      dVar17 = *(double *)(DAT_00014228 + -0x30);
      dVar21 = *(double *)(DAT_00014228 + -0x48);
    }
    if (in_FPSCR_PR == '\0') {
      dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                                (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
    }
    else {
      dVar17 = dVar17 * dVar21;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x40),SUB84(dVar21,0));
    }
    else {
      dVar21 = *(double *)(DAT_00014228 + -0x40);
    }
    if (in_FPSCR_PR == '\0') {
      dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                                (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
    }
    else {
      dVar17 = dVar17 * dVar21;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x3c),SUB84(dVar21,0));
    }
    else {
      dVar21 = *(double *)(DAT_00014228 + -0x3c);
    }
    if (in_FPSCR_PR == '\0') {
      dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                                (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
    }
    else {
      dVar17 = dVar17 * dVar21;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),
                                *(undefined4 *)(DAT_00014228 + -0x38));
    }
    uVar16 = (*(code *)PTR_FUN_00014230)(dVar17);
    uVar20 = SUB84(dVar17,0);
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar5 + -0x34) = (int)((ulonglong)uVar16 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar5 + -0x34) = uVar16;
    }
  }
  puVar11 = PTR_FUN_00014230;
  iVar5 = DAT_00014228;
  if (*(int *)((int)puVar12 + -0x44) == 1) {
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x34),uVar20);
      dVar21 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00014234,SUB84(dVar21,0));
    }
    else {
      dVar17 = *(double *)(DAT_00014228 + -0x34);
      dVar21 = *(double *)PTR_DAT_00014234;
    }
    if (in_FPSCR_PR == '\0') {
      dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) +
                                (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
    }
    else {
      dVar17 = dVar17 + dVar21;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),
                                *(undefined4 *)(DAT_00014228 + -0x38));
    }
    uVar16 = (*(code *)PTR_FUN_00014230)(dVar17);
    uVar20 = SUB84(dVar17,0);
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar5 + -0x34) = (int)((ulonglong)uVar16 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar5 + -0x34) = uVar16;
    }
  }
  if (*(int *)((int)puVar12 + -0x40) == 1) {
    *(undefined1 *)(iVar27 + 0x71) = 1;
  }
  if (*(int *)((int)puVar12 + -0x3c) == 1) {
    *(undefined1 *)(iVar27 + 0x71) = 0;
  }
  if (*(int *)((int)puVar12 + -0x38) == 1) {
    if (in_FPSCR_SZ == '\0') {
      dVar21 = (double)CONCAT44(*(undefined4 *)(DAT_00014228 + -0x34),SUB84(dVar21,0));
      *(undefined4 *)(DAT_00014228 + -0x60) = *(undefined4 *)(DAT_00014228 + -0x34);
    }
    else {
      dVar21 = *(double *)(DAT_00014228 + -0x34);
      *(double *)(DAT_00014228 + -0x60) = dVar21;
    }
  }
  iVar5 = DAT_00014228;
  puVar22 = SUB84(dVar21,0);
  if (*(char *)(iVar27 + 0x6c) == '\x01') {
    if (in_FPSCR_SZ == '\0') {
      uVar16 = CONCAT44(*(undefined4 *)(DAT_00014228 + -0x58),puVar22);
      *(undefined4 *)(DAT_00014228 + -0x54) = *(undefined4 *)(DAT_00014228 + -0x58);
    }
    else {
      uVar16 = *(undefined8 *)(DAT_00014228 + -0x58);
      *(undefined8 *)(DAT_00014228 + -0x54) = uVar16;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44(*(undefined4 *)(iVar5 + -0x54),uVar20);
    }
    else {
      dVar17 = *(double *)(iVar5 + -0x54);
    }
    fVar15 = (float)((ulonglong)dVar17 >> 0x20);
    if (cVar1 == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        dVar21 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00014238,(int)uVar16);
      }
      else {
        dVar21 = *(double *)PTR_DAT_00014238;
      }
      if (in_FPSCR_PR == '\0') {
        dVar17 = (double)CONCAT44(fVar15 - (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
      }
      else {
        dVar17 = dVar17 - dVar21;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),*(undefined4 *)PTR_DAT_00014240);
      }
      uVar16 = (*(code *)PTR_FUN_0001423c)(dVar17);
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar5 + -0x58) = (int)((ulonglong)uVar16 >> 0x20);
      }
      else {
        *(undefined8 *)(iVar5 + -0x58) = uVar16;
      }
    }
    else {
      if (in_FPSCR_SZ == '\0') {
        dVar21 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00014248,(int)uVar16);
      }
      else {
        dVar21 = *(double *)PTR_DAT_00014248;
      }
      if (in_FPSCR_PR == '\0') {
        dVar17 = (double)CONCAT44(fVar15 + (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
      }
      else {
        dVar17 = dVar17 + dVar21;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),*(undefined4 *)(iVar5 + -0x60));
      }
      uVar16 = (*(code *)puVar11)(dVar17);
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar5 + -0x58) = (int)((ulonglong)uVar16 >> 0x20);
      }
      else {
        *(undefined8 *)(iVar5 + -0x58) = uVar16;
      }
    }
  }
  else {
    if ((cVar1 == '\x01') && (*(char *)((int)puVar12 + -0x18) == '\x01')) {
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)(DAT_00014228 + -0x54) = *(undefined4 *)(DAT_00014228 + -0x60);
        dVar17 = (double)CONCAT44(*(undefined4 *)(iVar5 + -0x54),uVar20);
        dVar21 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00014238,puVar22);
      }
      else {
        *(undefined8 *)(DAT_00014228 + -0x54) = *(undefined8 *)(DAT_00014228 + -0x60);
        dVar17 = *(double *)(iVar5 + -0x54);
        dVar21 = *(double *)PTR_DAT_00014238;
      }
      if (in_FPSCR_PR == '\0') {
        dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) -
                                  (float)((ulonglong)dVar21 >> 0x20),SUB84(dVar17,0));
      }
      else {
        dVar17 = dVar17 - dVar21;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),*(undefined4 *)PTR_DAT_00014240);
      }
      uVar16 = (*(code *)PTR_FUN_0001423c)(dVar17);
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar5 + -0x58) = (int)((ulonglong)uVar16 >> 0x20);
        uVar16 = CONCAT44(*(undefined4 *)(iVar5 + -0x60),*(undefined4 *)(iVar5 + -0x58));
      }
      else {
        *(undefined8 *)(iVar5 + -0x58) = uVar16;
        uVar16 = *(undefined8 *)(iVar5 + -0x60);
      }
      uVar16 = (*(code *)puVar11)(uVar16);
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar5 + -0x7c) = (int)((ulonglong)uVar16 >> 0x20);
      }
      else {
        *(undefined8 *)(iVar5 + -0x7c) = uVar16;
      }
      *(undefined1 *)((int)puVar12 + -0x14) = 1;
      goto LAB_0001418e;
    }
    puVar3 = PTR_DAT_00014248;
    if (in_FPSCR_SZ == '\0') {
      puVar3 = puVar22;
    }
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_00014228 + -0x58) = DAT_00014244;
    }
    else {
      *(ulonglong *)(DAT_00014228 + -0x58) = CONCAT44(DAT_00014244,puVar3);
    }
  }
  iVar5 = DAT_00014228;
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)(DAT_00014228 + -0x60),*(undefined4 *)(DAT_00014228 + -0x58));
  }
  else {
    uVar16 = *(undefined8 *)(DAT_00014228 + -0x60);
  }
  uVar16 = (*(code *)puVar11)(uVar16);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -0x7c) = (int)((ulonglong)uVar16 >> 0x20);
  }
  else {
    *(undefined8 *)(iVar5 + -0x7c) = uVar16;
  }
LAB_0001418e:
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)(DAT_00014228 + -0x58),*(undefined4 *)(DAT_00014228 + -0x60));
  }
  else {
    uVar16 = *(undefined8 *)(DAT_00014228 + -0x58);
    uVar26 = _DAT_00014254;
  }
  cVar9 = (*(code *)PTR_FUN_0001424c)(uVar16,CONCAT44(DAT_00014250,uVar26));
  if (cVar9 == '\0') {
    *(undefined1 *)((int)puVar12 + -0x14) = 0;
  }
  *(undefined1 *)(iVar27 + 0x6c) = *(undefined1 *)((int)puVar12 + -0x14);
  *(undefined1 *)(iVar27 + 0x7e) = *(undefined1 *)((int)puVar12 + -0x20);
  return;
}


