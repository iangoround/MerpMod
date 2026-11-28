/* FUN_00036824 @ 00036824 */

void FUN_00036824(undefined4 param_1)

{
  int iVar1;
  char cVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined4 uVar8;
  undefined8 uVar7;
  double dVar9;
  double dVar10;
  undefined4 uVar11;
  undefined8 in_dr12;
  undefined4 uVar12;
  undefined8 in_dr14;
  double dVar13;
  undefined8 in_xd14;
  undefined4 in_GBR;
  int iVar14;
  bool bVar15;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_20 [8];
  undefined8 local_18;
  undefined8 uStack_10;
  
  iVar1 = DAT_000369fc;
  iVar14 = DAT_000369f0;
  if (in_FPSCR_SZ == '\0') {
    uStack_10 = CONCAT44((int)((ulonglong)in_dr14 >> 0x20),(int)((ulonglong)in_dr12 >> 0x20));
    puVar4 = (undefined1 *)((int)&local_18 + 4);
    local_18 = CONCAT44(local_18._0_4_,(int)in_dr14);
  }
  else {
    puVar4 = auStack_20;
    uStack_10 = in_dr12;
    local_18 = in_dr14;
  }
  *(undefined4 *)(puVar4 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    uVar11 = *(undefined4 *)DAT_000369f4;
    dVar13 = (double)CONCAT44(*(undefined4 *)(DAT_000369fc + -0x4c),*(undefined4 *)DAT_000369f8);
    dVar9 = (double)CONCAT44(*(undefined4 *)DAT_00036a04,param_1);
    dVar10 = (double)CONCAT44(*(undefined4 *)DAT_00036a00,*DAT_00036a08);
  }
  else {
    uVar11 = (undefined4)((ulonglong)*DAT_000369f4 >> 0x20);
    in_xd14 = *DAT_000369f8;
    dVar13 = *(double *)(DAT_000369fc + -0x4c);
    dVar10 = *DAT_00036a00;
    dVar9 = *DAT_00036a04;
  }
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44(((float)((ulonglong)dVar10 >> 0x20) +
                              (float)((ulonglong)dVar9 >> 0x20)) - SUB84(dVar10,0),SUB84(dVar10,0));
  }
  else {
    dVar10 = (dVar10 + dVar9) - (dVar10 + dVar9);
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_000369fc + -0x44) = (int)((ulonglong)dVar10 >> 0x20);
    lVar6 = (ulonglong)*(uint *)(iVar1 + -0x6c) << 0x20;
    puVar3 = SUB84(dVar9,0);
  }
  else {
    *(double *)(DAT_000369fc + -0x44) = dVar10;
    lVar6 = *(longlong *)(iVar1 + -0x6c);
    puVar3 = PTR_PTR_00036a14;
  }
  cVar2 = (*(code *)PTR_FUN_00036a0c)(lVar6,CONCAT44(DAT_00036a10,puVar3));
  if (cVar2 == '\0') {
    *(undefined **)(puVar4 + -8) = PTR_SBR_PULL3D_FLOAT_00036a18;
    if (in_FPSCR_SZ == '\0') {
      uVar7 = CONCAT44(SUB84(dVar13,0),uVar11);
    }
    else {
      uVar7 = in_xd14;
    }
    uVar5 = (*(code *)PTR_SBR_PULL3D_FLOAT_00036a18)(uVar7,PTR_PTR_00036a20);
    uVar8 = (undefined4)uVar7;
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar1 + -0x24) = (int)((ulonglong)uVar5 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar1 + -0x24) = uVar5;
    }
    puVar3 = PTR_DAT_00036a24;
  }
  else {
    *(undefined **)(puVar4 + -8) = PTR_SBR_PULL3D_FLOAT_00036a18;
    if (in_FPSCR_SZ == '\0') {
      uVar7 = CONCAT44(SUB84(dVar13,0),uVar11);
    }
    else {
      uVar7 = in_xd14;
    }
    uVar5 = (*(code *)PTR_SBR_PULL3D_FLOAT_00036a18)(uVar7,PTR_PTR_00036a14);
    puVar3 = PTR_DAT_00036a1c;
    uVar8 = (undefined4)uVar7;
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar1 + -0x24) = (int)((ulonglong)uVar5 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar1 + -0x24) = uVar5;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    uVar7 = CONCAT44(*(undefined4 *)(iVar1 + -0x44),uVar8);
  }
  else {
    uVar7 = *(undefined8 *)(iVar1 + -0x44);
  }
  uVar7 = (*(code *)PTR_SBR_PULL2D_FLOAT_00036a28)(uVar7,puVar3);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar1 + -0x20) = (int)((ulonglong)uVar7 >> 0x20);
    dVar9 = *(double *)(iVar1 + -0x24);
  }
  else {
    *(undefined8 *)(iVar1 + -0x20) = uVar7;
    dVar9 = *(double *)(iVar1 + -0x24);
  }
  if (in_FPSCR_PR == '\0') {
    dVar9 = (double)CONCAT44((float)((ulonglong)dVar9 >> 0x20) * SUB84(dVar9,0),SUB84(dVar9,0));
  }
  else {
    dVar9 = dVar9 * dVar9;
  }
  uVar8 = (undefined4)((ulonglong)dVar13 >> 0x20);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar1 + -0x4c) = (int)((ulonglong)dVar9 >> 0x20);
    dVar9 = (double)CONCAT44(uVar8,*(undefined4 *)PTR_DAT_00036a2c);
  }
  else {
    *(double *)(iVar1 + -0x4c) = dVar9;
    dVar9 = dVar13;
  }
  if (in_FPSCR_PR == '\0') {
    dVar9 = (double)CONCAT44((float)((ulonglong)dVar9 >> 0x20) + SUB84(dVar9,0),SUB84(dVar9,0));
  }
  else {
    dVar9 = dVar9 + dVar9;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar9 = (double)CONCAT44((int)((ulonglong)dVar9 >> 0x20),*(undefined4 *)(iVar1 + -0x4c));
  }
  if (in_FPSCR_PR != '\0' || SUB84(dVar9,0) <= (float)((ulonglong)dVar9 >> 0x20)) {
    if (in_FPSCR_SZ == '\0') {
      uVar7 = CONCAT44(*(undefined4 *)(iVar1 + -0x4c),uVar8);
    }
    else {
      uVar7 = *(undefined8 *)(iVar1 + -0x4c);
    }
    dVar10 = (double)(*(code *)PTR_FUN_00036a34)(uVar7);
    if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036a2c,SUB84(dVar9,0));
    }
    else {
      dVar9 = *(double *)PTR_DAT_00036a2c;
    }
    if (in_FPSCR_PR == '\0') {
      bVar15 = (float)((ulonglong)dVar9 >> 0x20) < (float)((ulonglong)dVar10 >> 0x20);
    }
    else {
      bVar15 = dVar9 < dVar10;
    }
    if (bVar15) {
      if (in_FPSCR_SZ == '\0') {
        dVar9 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036a2c,SUB84(dVar9,0));
      }
      else {
        dVar9 = *(double *)PTR_DAT_00036a2c;
      }
      if (in_FPSCR_PR == '\0') {
        dVar13 = (double)CONCAT44((float)((ulonglong)dVar13 >> 0x20) -
                                  (float)((ulonglong)dVar9 >> 0x20),SUB84(dVar13,0));
      }
      else {
        dVar13 = dVar13 - dVar9;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar9 = (double)CONCAT44(*(undefined4 *)(iVar1 + -0x4c),SUB84(dVar9,0));
      }
      else {
        dVar9 = *(double *)(iVar1 + -0x4c);
      }
      if (in_FPSCR_PR == '\0') {
        bVar15 = (float)((ulonglong)dVar9 >> 0x20) < (float)((ulonglong)dVar13 >> 0x20);
      }
      else {
        bVar15 = dVar9 < dVar13;
      }
      if (bVar15) {
        *(undefined **)(iVar14 + 0x6c) = PTR_PTR_00036a38;
      }
    }
  }
  else {
    *(undefined **)(iVar14 + 0x6c) = PTR_PTR_00036a30;
  }
  puVar3 = SUB84(dVar13,0);
  if (in_FPSCR_SZ == '\0') {
    uVar7 = CONCAT44(puVar3,uVar11);
  }
  else {
    uVar7 = in_xd14;
  }
  uVar7 = (**(code **)(puVar4 + -8))(uVar7,*(undefined4 *)(iVar14 + 0x6c));
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar1 + -0x48) = (int)((ulonglong)uVar7 >> 0x20);
    uVar7 = CONCAT44(*(undefined4 *)(iVar1 + -0x48),DAT_00036a40);
    uVar5 = CONCAT44(*(undefined4 *)(iVar1 + -0x4c),*(undefined4 *)(iVar1 + -0x54));
  }
  else {
    *(undefined8 *)(iVar1 + -0x48) = uVar7;
    uVar5 = *(undefined8 *)(iVar1 + -0x4c);
    uVar7 = *(undefined8 *)(iVar1 + -0x48);
    puVar3 = PTR_PTR_00036a44;
  }
  uVar12 = DAT_00036a40;
  uVar7 = (*(code *)PTR_FUN_00036a3c)(uVar5,uVar7);
  uVar8 = (undefined4)uVar5;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar1 + -0x54) = (int)((ulonglong)uVar7 >> 0x20);
    uVar8 = uVar11;
  }
  else {
    *(undefined8 *)(iVar1 + -0x54) = uVar7;
  }
  if (in_FPSCR_SZ == '\0') {
    in_xd14 = CONCAT44(puVar3,uVar8);
  }
  uVar7 = (**(code **)(puVar4 + -8))(in_xd14,PTR_PTR_00036a44);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar1 + -0x1c) = (int)((ulonglong)uVar7 >> 0x20);
    uVar7 = CONCAT44(*(undefined4 *)(iVar1 + -0x1c),uVar12);
    uVar5 = *(undefined8 *)(iVar1 + -0x54);
  }
  else {
    *(undefined8 *)(iVar1 + -0x1c) = uVar7;
    uVar5 = *(undefined8 *)(iVar1 + -0x54);
    uVar7 = *(undefined8 *)(iVar1 + -0x1c);
  }
  uVar7 = (*(code *)PTR_FUN_00036a3c)(uVar5,uVar7);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar1 + -0x50) = (int)((ulonglong)uVar7 >> 0x20);
  }
  else {
    *(undefined8 *)(iVar1 + -0x50) = uVar7;
  }
  return;
}


