/* SBR_BASE_TIMING_HOOKED @ 00040026 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SBR_BASE_TIMING_HOOKED(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined *puVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined4 uVar7;
  float fVar8;
  ulonglong uVar9;
  double dVar10;
  undefined4 uVar13;
  undefined8 uVar11;
  double dVar12;
  undefined8 in_dr12;
  double dVar14;
  undefined4 uVar15;
  undefined8 in_dr14;
  ulonglong uVar16;
  double dVar17;
  undefined8 in_xd12;
  double in_xd14;
  undefined4 in_GBR;
  int iVar18;
  bool bVar19;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 local_30 [16];
  undefined8 uStack_20;
  undefined8 uStack_18;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_18 = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar6 = &uStack_20;
    uStack_20 = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar6 = (undefined8 *)local_30;
    uStack_18 = in_dr12;
    uStack_20 = in_xd12;
  }
  *(undefined4 *)((int)puVar6 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    dVar14 = (double)CONCAT44(*(undefined4 *)DAT_0004010c,(int)in_dr12);
    dVar10 = (double)CONCAT44(*(undefined4 *)DAT_00040114,param_2);
    *(undefined4 *)((int)puVar6 + -0x10) = *(undefined4 *)DAT_00040114;
    uVar16 = (ulonglong)*(uint *)DAT_00040118;
  }
  else {
    dVar14 = *DAT_0004010c;
    uVar16 = *DAT_00040110;
    dVar10 = *DAT_00040114;
    *(double *)((int)puVar6 + -0x10) = dVar10;
    in_xd14 = *DAT_00040118;
  }
  iVar18 = DAT_00040108;
  cVar3 = (*(code *)PTR_FUN_0004011c)();
  iVar1 = DAT_00040330;
  iVar5 = DAT_00040138;
  cVar4 = *DAT_00040120;
  uVar13 = (undefined4)((ulonglong)dVar10 >> 0x20);
  if (cVar3 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      dVar10 = (double)CONCAT44(uVar13,*DAT_00040124);
    }
  }
  else if (in_FPSCR_SZ == '\0') {
    dVar10 = (double)CONCAT44(uVar13,*(undefined4 *)PTR_DAT_00040128);
  }
  if ((*(ushort *)(iVar18 + 0x54) <= *(ushort *)PTR_DAT_0004012c) && ((*DAT_00040130 & 2) != 0)) {
    if (in_FPSCR_PR == '\0') {
      bVar19 = (float)((ulonglong)dVar14 >> 0x20) < SUB84(dVar10,0);
    }
    else {
      bVar19 = dVar14 < dVar10;
    }
    if ((bVar19) && ((*DAT_00040130 & 1) != 0)) {
      if (in_FPSCR_SZ == '\0') {
        dVar10 = (double)CONCAT44(*(undefined4 *)DAT_00040134,SUB84(dVar10,0));
        *(undefined4 *)(DAT_00040138 + -0x14) = *(undefined4 *)DAT_00040134;
      }
      else {
        dVar10 = *DAT_00040134;
        *(double *)(DAT_00040138 + -0x14) = dVar10;
      }
      goto LAB_00040142;
    }
  }
  iVar5 = iVar1;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00040330 + -0x14) = (int)uVar16;
  }
  else {
    *(double *)(DAT_00040330 + -0x14) = in_xd14;
  }
LAB_00040142:
  puVar2 = HOOKPULL_BASE_TIMING;
  if (in_FPSCR_SZ == '\0') {
    uVar13 = SUB84(dVar10,0);
    *(undefined4 *)((int)puVar6 + -0xc) = *(undefined4 *)(iVar5 + -0x24);
    uVar9 = (ulonglong)*(uint *)(iVar5 + -0x14);
  }
  else {
    uVar11 = *(undefined8 *)(iVar5 + -0x24);
    *(undefined8 *)((int)puVar6 + -0xc) = uVar11;
    uVar13 = (undefined4)uVar11;
    uVar9 = uVar16;
  }
  dVar10 = (double)(*(code *)HOOKPULL_BASE_TIMING)(uVar9,HOOKTABLE_BASE_TIMING);
  uVar15 = SUB84(dVar14,0);
  uVar9 = uVar16;
  if (in_FPSCR_SZ == '\0') {
    uVar16 = (ulonglong)*(uint *)(iVar5 + -0x14);
    uVar9 = (ulonglong)dVar10 >> 0x20;
    dVar10 = in_xd14;
  }
  uVar7 = (*(code *)puVar2)(uVar16,PTR_DAT_0004033c);
  uVar16 = uVar9;
  if (in_FPSCR_SZ == '\0') {
    uVar16 = (ulonglong)*(uint *)(iVar5 + -0x14);
    uVar15 = uVar7;
  }
  dVar14 = (double)(*(code *)puVar2)(uVar16,PTR_DAT_00040340);
  uVar7 = (undefined4)uVar9;
  if (in_FPSCR_SZ == '\0') {
    dVar14 = (double)CONCAT44((int)((ulonglong)dVar14 >> 0x20),uVar15);
    uVar9 = (ulonglong)*(uint *)(iVar5 + -0x14);
  }
  uVar11 = (*(code *)puVar2)(uVar9,PTR_DAT_00040344);
  if (in_FPSCR_SZ == '\0') {
    *(int *)((int)puVar6 + -8) = (int)((ulonglong)uVar11 >> 0x20);
    dVar17 = (double)CONCAT44(uVar7,uVar7);
  }
  else {
    *(undefined8 *)((int)puVar6 + -8) = uVar11;
    dVar17 = dVar10;
  }
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),SUB84(dVar17,0) - SUB84(dVar14,0));
  }
  else {
    dVar17 = dVar17 - dVar14;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar10 = (double)((longlong)dVar17 << 0x20);
  }
  dVar10 = (double)(*(code *)PTR_FUN_00040348)((ulonglong)dVar10 & 0xffffffff00000000);
  if (in_FPSCR_PR == '\0') {
    fVar8 = -(float)((ulonglong)dVar10 >> 0x20);
  }
  else {
    fVar8 = (float)((ulonglong)-dVar10 >> 0x20);
  }
  if (in_FPSCR_SZ == '\0') {
    uVar11 = CONCAT44(*(undefined4 *)((int)puVar6 + -0xc),param_1);
  }
  else {
    uVar11 = *(undefined8 *)((int)puVar6 + -0xc);
  }
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44(fVar8 * (float)((ulonglong)uVar11 >> 0x20) +
                              (float)((ulonglong)dVar17 >> 0x20),SUB84(dVar17,0));
  }
  fVar8 = (float)((ulonglong)dVar14 >> 0x20);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -0x20) = (int)((ulonglong)dVar17 >> 0x20);
    dVar12 = (double)CONCAT44(*(undefined4 *)((int)puVar6 + -8),uVar13);
    dVar10 = (double)CONCAT44(fVar8,SUB84(dVar17,0));
  }
  else {
    *(double *)(iVar5 + -0x20) = dVar17;
    dVar12 = *(double *)((int)puVar6 + -8);
    dVar10 = dVar14;
  }
  if (in_FPSCR_PR == '\0') {
    dVar14 = (double)CONCAT44(fVar8 - (float)((ulonglong)dVar12 >> 0x20),SUB84(dVar14,0));
  }
  else {
    dVar14 = dVar14 - dVar12;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar17 = (double)((ulonglong)dVar14 & 0xffffffff00000000);
  }
  else {
    dVar17 = dVar14;
  }
  dVar17 = (double)(*(code *)PTR_FUN_00040348)((ulonglong)dVar17 & 0xffffffff00000000);
  uVar13 = SUB84(dVar14,0);
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44(-(float)((ulonglong)dVar17 >> 0x20),SUB84(dVar17,0));
  }
  else {
    dVar17 = -dVar17;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar11 = CONCAT44(*(undefined4 *)((int)puVar6 + -0xc),(int)uVar11);
  }
  else {
    uVar11 = *(undefined8 *)((int)puVar6 + -0xc);
  }
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) *
                              (float)((ulonglong)uVar11 >> 0x20) +
                              (float)((ulonglong)dVar10 >> 0x20),SUB84(dVar10,0));
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -0x1c) = (int)((ulonglong)dVar10 >> 0x20);
    dVar10 = (double)CONCAT44(*(undefined4 *)((int)puVar6 + -0x10),
                              *(undefined4 *)((int)puVar6 + -0x10));
    dVar14 = (double)CONCAT44(*(undefined4 *)(iVar5 + -0x1c),(int)uVar11);
  }
  else {
    *(double *)(iVar5 + -0x1c) = dVar10;
    dVar10 = *(double *)((int)puVar6 + -0x10);
    dVar14 = *(double *)(iVar5 + -0x1c);
  }
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44((float)((ulonglong)dVar10 >> 0x20) *
                              (float)((ulonglong)dVar14 >> 0x20),SUB84(dVar10,0));
  }
  else {
    dVar10 = dVar10 * dVar14;
  }
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44(1.0 - SUB84(dVar10,0),SUB84(dVar17,0));
  }
  else {
    dVar17 = (double)CONCAT44(0x3f800000,SUB84(dVar17,0)) - dVar10;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar10 = (double)CONCAT44((int)((ulonglong)dVar10 >> 0x20),*(undefined4 *)(iVar5 + -0x20));
  }
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) * SUB84(dVar10,0) +
                              (float)((ulonglong)dVar10 >> 0x20),SUB84(dVar10,0));
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -8) = (int)((ulonglong)dVar10 >> 0x20);
    dVar10 = (double)CONCAT44(*(undefined4 *)(iVar5 + -8),SUB84(dVar17,0));
  }
  else {
    *(double *)(iVar5 + -8) = dVar10;
    dVar10 = *(double *)(iVar5 + -8);
  }
  if (*(char *)(iVar18 + 0x56) == '\0') {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(iVar5 + -4) = *(undefined4 *)(iVar5 + -8);
    }
    else {
      *(undefined8 *)(iVar5 + -4) = *(undefined8 *)(iVar5 + -8);
    }
    *(undefined1 *)(iVar18 + 0x56) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar17 = (double)CONCAT44(*(undefined4 *)(iVar5 + -4),*(undefined4 *)(iVar5 + -8));
  }
  else {
    dVar17 = *(double *)(iVar5 + -4);
  }
  if (in_FPSCR_PR == '\0') {
    dVar17 = (double)CONCAT44((float)((ulonglong)dVar17 >> 0x20) - SUB84(dVar17,0),SUB84(dVar17,0));
  }
  else {
    dVar17 = dVar17 - dVar17;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),*(undefined4 *)PTR_DAT_0004034c);
  }
  fVar8 = (float)((ulonglong)dVar17 >> 0x20);
  if (in_FPSCR_PR == '\0' && fVar8 < SUB84(dVar17,0)) {
    if (cVar4 == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        dVar14 = (double)CONCAT44(*(undefined4 *)PTR_DAT_0004035c,DAT_00040358);
        uVar11 = CONCAT44(*(undefined4 *)(iVar5 + -8),*(undefined4 *)(iVar5 + -0x18));
      }
      else {
        uVar11 = *(undefined8 *)(iVar5 + -8);
        dVar14 = *(double *)PTR_DAT_0004035c;
      }
      dVar10 = (double)(*(code *)PTR_FUN_00040354)(uVar11,dVar14);
    }
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar10 = (double)CONCAT44(*(undefined4 *)(iVar5 + -4),SUB84(dVar10,0));
      dVar17 = (double)CONCAT44(fVar8,*(undefined4 *)(iVar5 + -8));
    }
    else {
      dVar10 = *(double *)(iVar5 + -4);
    }
    if (in_FPSCR_PR == '\0') {
      dVar10 = (double)CONCAT44((float)((ulonglong)dVar10 >> 0x20) + SUB84(dVar17,0),SUB84(dVar10,0)
                               );
    }
    else {
      dVar10 = dVar10 + dVar17;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar17 = (double)CONCAT44((int)((ulonglong)dVar17 >> 0x20),DAT_00040350);
    }
    if (in_FPSCR_PR == '\0') {
      dVar10 = (double)CONCAT44((float)((ulonglong)dVar10 >> 0x20) * SUB84(dVar17,0),SUB84(dVar10,0)
                               );
    }
    else {
      dVar10 = dVar10 * dVar17;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -0x18) = (int)((ulonglong)dVar10 >> 0x20);
    *(undefined4 *)(iVar5 + -4) = *(undefined4 *)(iVar5 + -8);
    uVar11 = CONCAT44(*(undefined4 *)(iVar5 + -0x18),*(undefined4 *)(iVar5 + -0x48));
  }
  else {
    *(double *)(iVar5 + -0x18) = dVar10;
    *(undefined8 *)(iVar5 + -4) = *(undefined8 *)(iVar5 + -8);
    uVar11 = *(undefined8 *)(iVar5 + -0x18);
  }
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)(iVar5 + -0x50),uVar13);
  }
  else {
    uVar16 = *(ulonglong *)(iVar5 + -0x50);
  }
  if (in_FPSCR_PR != '\0' || (float)((ulonglong)uVar11 >> 0x20) <= (float)uVar11) {
    uVar9 = uVar16;
    uVar13 = _DAT_00040368;
    if (in_FPSCR_SZ == '\0') {
      uVar9 = uVar16 & 0xffffffff00000000;
      uVar13 = SUB84(dVar14,0);
    }
    cVar4 = (*(code *)PTR_FUN_00040360)(uVar9,CONCAT44(DAT_00040364,uVar13));
    if (cVar4 != '\0') {
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar5 + -0x54) = (int)((ulonglong)uVar11 >> 0x20);
        return;
      }
      *(undefined8 *)(iVar5 + -0x54) = uVar11;
      return;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    uVar16 = (ulonglong)DAT_00040358;
  }
  uVar11 = (*(code *)PTR_FUN_00040354)(uVar11,uVar16);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar5 + -0x54) = (int)((ulonglong)uVar11 >> 0x20);
  }
  else {
    *(undefined8 *)(iVar5 + -0x54) = uVar11;
  }
  return;
}


