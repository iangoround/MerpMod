/* FUN_0003407c @ 0003407c */

void FUN_0003407c(undefined4 param_1)

{
  char cVar1;
  char cVar2;
  undefined *puVar3;
  int iVar4;
  undefined8 *puVar5;
  float fVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined4 uVar10;
  double dVar9;
  double dVar11;
  undefined8 in_dr12;
  ulonglong uVar12;
  undefined4 uVar13;
  undefined8 in_dr14;
  ulonglong uVar14;
  undefined4 uVar15;
  ulonglong in_xd4;
  undefined8 in_xd12;
  undefined8 in_xd14;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_34 [16];
  undefined8 uStack_24;
  undefined8 uStack_1c;
  
  iVar4 = DAT_00034414;
  puVar3 = PTR_SBR_PULL2D_FLOAT_00034174;
  if (in_FPSCR_SZ == '\0') {
    uStack_1c = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar5 = &uStack_24;
    uStack_24 = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar5 = (undefined8 *)auStack_34;
    uStack_1c = in_dr12;
    uStack_24 = in_xd12;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar14 = (ulonglong)*DAT_000341cc;
    uVar12 = CONCAT44(*(undefined4 *)DAT_0003419c,*(undefined4 *)DAT_000341d0);
    *(undefined4 *)((int)puVar5 + -8) = *(undefined4 *)DAT_000341d4;
    *(undefined4 *)((int)puVar5 + -4) = *(undefined4 *)DAT_00034180;
  }
  else {
    uVar12 = *DAT_0003419c;
    in_xd14 = *(undefined8 *)DAT_000341cc;
    uVar14 = *DAT_00034198;
    in_xd12 = *DAT_000341d0;
    *(undefined8 *)((int)puVar5 + -8) = *DAT_000341d4;
    *(undefined8 *)((int)puVar5 + -4) = *DAT_00034180;
  }
  cVar1 = *DAT_000341d8;
  cVar2 = *DAT_000341dc;
  if (cVar1 != '\x01') {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_00034414 + -0x60) = 0;
      *(undefined4 *)(iVar4 + -0x6c) = 0;
      *(undefined4 *)(iVar4 + -0x68) = 0;
    }
    else {
      *(ulonglong *)(DAT_00034414 + -0x60) = in_xd4;
      *(ulonglong *)(iVar4 + -0x6c) = in_xd4;
      *(ulonglong *)(iVar4 + -0x68) = in_xd4;
    }
    goto LAB_0003426a;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar8 = CONCAT44((int)uVar14,param_1);
  }
  else {
    uVar8 = in_xd14;
  }
  uVar7 = (*(code *)PTR_SBR_PULL2D_FLOAT_00034174)(uVar8,PTR_DAT_000341e0);
  iVar4 = DAT_000341e4;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_000341e4 + -0x38) = (int)((ulonglong)uVar7 >> 0x20);
    uVar8 = CONCAT44((int)uVar12,(int)uVar8);
  }
  else {
    *(undefined8 *)(DAT_000341e4 + -0x38) = uVar7;
    uVar8 = in_xd12;
  }
  uVar7 = (*(code *)puVar3)(uVar8,PTR_PTR_000341e8);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x34) = (int)((ulonglong)uVar7 >> 0x20);
    uVar8 = CONCAT44(*(undefined4 *)((int)puVar5 + -8),(int)uVar8);
  }
  else {
    *(undefined8 *)(iVar4 + -0x34) = uVar7;
    uVar8 = *(undefined8 *)((int)puVar5 + -8);
  }
  uVar8 = (*(code *)puVar3)(uVar8,PTR_PTR_000341ec);
  uVar15 = (undefined4)uVar14;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x30) = (int)((ulonglong)uVar8 >> 0x20);
    uVar14 = uVar12 >> 0x20;
  }
  else {
    *(undefined8 *)(iVar4 + -0x30) = uVar8;
    in_xd4 = uVar12;
  }
  uVar10 = (undefined4)uVar14;
  uVar8 = (*(code *)PTR_SBR_PULL3D_FLOAT_000341c0)(uVar14,PTR_LAB_000341f0);
  uVar13 = (undefined4)uVar12;
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x2c) = (int)((ulonglong)uVar8 >> 0x20);
    in_xd14 = CONCAT44(uVar15,uVar10);
  }
  else {
    *(undefined8 *)(iVar4 + -0x2c) = uVar8;
  }
  uVar8 = (*(code *)puVar3)(in_xd14,PTR_DAT_000341f4);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x28) = (int)((ulonglong)uVar8 >> 0x20);
    in_xd12 = CONCAT44(uVar13,(int)in_xd14);
  }
  else {
    *(undefined8 *)(iVar4 + -0x28) = uVar8;
  }
  uVar8 = (*(code *)puVar3)(in_xd12,PTR_PTR_000341f8);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x24) = (int)((ulonglong)uVar8 >> 0x20);
    uVar8 = CONCAT44(*(undefined4 *)((int)puVar5 + -8),(int)in_xd12);
  }
  else {
    *(undefined8 *)(iVar4 + -0x24) = uVar8;
    uVar8 = *(undefined8 *)((int)puVar5 + -8);
  }
  uVar7 = (*(code *)puVar3)(uVar8,PTR_PTR_000341fc);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x20) = (int)((ulonglong)uVar7 >> 0x20);
    dVar11 = *(double *)(iVar4 + -0x38);
  }
  else {
    *(undefined8 *)(iVar4 + -0x20) = uVar7;
    dVar11 = *(double *)(iVar4 + -0x38);
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) + SUB84(dVar11,0),SUB84(dVar11,0));
  }
  else {
    dVar11 = dVar11 + dVar11;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),*(undefined4 *)(iVar4 + -0x30));
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) * SUB84(dVar11,0),SUB84(dVar11,0));
  }
  else {
    dVar11 = dVar11 * dVar11;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x6c) = (int)((ulonglong)dVar11 >> 0x20);
    dVar11 = *(double *)(iVar4 + -0x2c);
  }
  else {
    *(double *)(iVar4 + -0x6c) = dVar11;
    dVar11 = *(double *)(iVar4 + -0x2c);
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) + SUB84(dVar11,0),SUB84(dVar11,0));
  }
  else {
    dVar11 = dVar11 + dVar11;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),*(undefined4 *)(iVar4 + -0x24));
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) + SUB84(dVar11,0),SUB84(dVar11,0));
  }
  else {
    dVar11 = dVar11 + dVar11;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),*(undefined4 *)(iVar4 + -0x20));
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) * SUB84(dVar11,0),SUB84(dVar11,0));
  }
  else {
    dVar11 = dVar11 * dVar11;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x68) = (int)((ulonglong)dVar11 >> 0x20);
  }
  else {
    *(double *)(iVar4 + -0x68) = dVar11;
  }
  if (*(char *)(iVar4 + 1) == '\0') {
    if (cVar2 == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        uVar8 = CONCAT44(*(undefined4 *)PTR_DAT_00034200,*(undefined4 *)((int)puVar5 + -4));
      }
      else {
        uVar8 = *(undefined8 *)PTR_DAT_00034200;
      }
      if (in_FPSCR_PR == '\0' && (float)uVar8 < (float)((ulonglong)uVar8 >> 0x20)) {
        if (in_FPSCR_SZ == '\0') {
          *(undefined4 *)(iVar4 + -100) = 0x3f800000;
        }
        else {
          *(ulonglong *)(iVar4 + -100) = in_xd4;
        }
        goto LAB_0003423e;
      }
    }
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(iVar4 + -100) = 0;
    }
    else {
      *(ulonglong *)(iVar4 + -100) = in_xd4;
    }
  }
  else {
    if (cVar2 == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00034400,*(undefined4 *)((int)puVar5 + -4))
        ;
      }
      else {
        dVar11 = *(double *)PTR_DAT_00034400;
      }
      if (in_FPSCR_PR == '\0' && SUB84(dVar11,0) < (float)((ulonglong)dVar11 >> 0x20)) {
        if (in_FPSCR_SZ == '\0') {
          dVar9 = (double)CONCAT44(*(undefined4 *)(iVar4 + -100),(int)uVar8);
          dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00034404,SUB84(dVar11,0));
        }
        else {
          dVar9 = *(double *)(iVar4 + -100);
          dVar11 = *(double *)PTR_DAT_00034404;
        }
        if (in_FPSCR_PR == '\0') {
          fVar6 = (float)((ulonglong)dVar9 >> 0x20) + (float)((ulonglong)dVar11 >> 0x20);
        }
        else {
          fVar6 = (float)((ulonglong)(dVar9 + dVar11) >> 0x20);
        }
        uVar7 = (*(code *)PTR_FUN_00034408)(CONCAT44(fVar6,0x3f800000));
        if (in_FPSCR_SZ == '\0') {
          *(int *)(iVar4 + -100) = (int)((ulonglong)uVar7 >> 0x20);
        }
        else {
          *(undefined8 *)(iVar4 + -100) = uVar7;
        }
        goto LAB_0003423e;
      }
    }
    if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)CONCAT44(*(undefined4 *)(iVar4 + -100),(int)uVar8);
      dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_0003440c,SUB84(dVar11,0));
    }
    else {
      dVar9 = *(double *)(iVar4 + -100);
      dVar11 = *(double *)PTR_DAT_0003440c;
    }
    if (in_FPSCR_PR == '\0') {
      fVar6 = (float)((ulonglong)dVar9 >> 0x20) - (float)((ulonglong)dVar11 >> 0x20);
    }
    else {
      fVar6 = (float)((ulonglong)(dVar9 - dVar11) >> 0x20);
    }
    uVar7 = (*(code *)PTR_FUN_00034410)((ulonglong)(uint)fVar6 << 0x20);
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar4 + -100) = (int)((ulonglong)uVar7 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar4 + -100) = uVar7;
    }
  }
LAB_0003423e:
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44(*(undefined4 *)(iVar4 + -0x6c),*(undefined4 *)(iVar4 + -100));
  }
  else {
    dVar11 = *(double *)(iVar4 + -0x6c);
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44((float)((ulonglong)dVar11 >> 0x20) * SUB84(dVar11,0),SUB84(dVar11,0));
  }
  else {
    dVar11 = dVar11 * dVar11;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),*(undefined4 *)(iVar4 + -100));
  }
  if (in_FPSCR_PR == '\0') {
    fVar6 = 1.0 - SUB84(dVar11,0);
  }
  else {
    fVar6 = (float)((ulonglong)((double)CONCAT44(0x3f800000,(int)uVar7) - dVar11) >> 0x20);
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),*(undefined4 *)(iVar4 + -0x68));
  }
  if (in_FPSCR_PR == '\0') {
    dVar11 = (double)CONCAT44(fVar6 * SUB84(dVar11,0) + (float)((ulonglong)dVar11 >> 0x20),
                              SUB84(dVar11,0));
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar4 + -0x60) = (int)((ulonglong)dVar11 >> 0x20);
  }
  else {
    *(double *)(iVar4 + -0x60) = dVar11;
  }
LAB_0003426a:
  *(char *)(iVar4 + 1) = cVar1;
  return;
}


