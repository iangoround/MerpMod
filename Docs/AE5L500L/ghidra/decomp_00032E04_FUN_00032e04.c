/* FUN_00032e04 @ 00032e04 */

void FUN_00032e04(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  char cVar1;
  char cVar2;
  uint uVar3;
  undefined *puVar4;
  undefined8 *puVar5;
  undefined1 uVar8;
  int iVar6;
  char cVar9;
  undefined2 uVar7;
  uint uVar10;
  undefined8 *puVar11;
  float fVar12;
  undefined4 extraout_fr1;
  double dVar13;
  ulonglong uVar14;
  undefined4 uVar17;
  longlong lVar15;
  undefined8 uVar16;
  undefined4 uVar19;
  undefined8 uVar18;
  double dVar20;
  undefined4 uVar22;
  double dVar21;
  undefined8 in_dr12;
  ulonglong uVar23;
  float fVar24;
  undefined8 in_dr14;
  double dVar25;
  undefined4 uVar26;
  undefined8 in_xd8;
  undefined8 in_xd12;
  undefined8 in_xd14;
  bool bVar27;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_34 [16];
  undefined8 uStack_24;
  undefined8 uStack_1c;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_1c = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar11 = &uStack_24;
    uStack_24 = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar11 = (undefined8 *)auStack_34;
    uStack_1c = in_dr12;
    uStack_24 = in_xd12;
  }
  cVar1 = *DAT_00032f3c;
  if (in_FPSCR_SZ == '\0') {
    dVar25 = (double)CONCAT44(*(undefined4 *)DAT_00032f10,(int)in_dr14);
    uVar23 = CONCAT44(*(undefined4 *)DAT_00032f40,*(undefined4 *)DAT_00032f44);
  }
  else {
    dVar25 = *DAT_00032f10;
    uVar23 = *DAT_00032f40;
    in_xd12 = *DAT_00032f44;
  }
  uVar8 = FUN_00032cc4();
  *(undefined1 *)((int)puVar11 + -8) = uVar8;
  uVar8 = FUN_00032d2e();
  *(undefined1 *)((int)puVar11 + -4) = uVar8;
  cVar2 = *DAT_00032f38;
  cVar9 = *DAT_00032f48;
  if (in_FPSCR_SZ == '\0') {
    param_2 = *(undefined4 *)DAT_00032f4c;
  }
  else {
    in_xd8 = *DAT_00032f4c;
  }
  if (in_FPSCR_PR == '\0') {
    dVar20 = (double)CONCAT44(0x40000000,param_2);
  }
  else {
    dVar20 = (double)CONCAT44(0x3f800000,param_2) + (double)CONCAT44(0x3f800000,param_2);
  }
  if (in_FPSCR_PR != '\0' || (float)((ulonglong)dVar20 >> 0x20) <= SUB84(dVar20,0)) {
    if (in_FPSCR_SZ == '\0') {
      dVar20 = (double)CONCAT44(*(undefined4 *)((uint)(byte)*PTR_DAT_00032f50 * 4 + param_3[3]),
                                SUB84(dVar20,0));
    }
    else {
      dVar20 = *(double *)((uint)(byte)*PTR_DAT_00032f50 * 4 + param_3[3]);
    }
    if (in_FPSCR_PR == '\0') {
      dVar20 = (double)CONCAT44((float)((ulonglong)dVar20 >> 0x20) / SUB84(dVar20,0),SUB84(dVar20,0)
                               );
    }
    else {
      dVar20 = dVar20 / dVar20;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_3[2] = (int)((ulonglong)dVar20 >> 0x20);
  }
  else {
    *(double *)param_3[2] = dVar20;
  }
  for (uVar10 = (uint)(char)*PTR_DAT_00032f50; (uVar10 & 0xff) != 0; uVar10 = uVar10 - 1) {
    uVar10 = uVar10 & 0xff;
    iVar6 = (uVar10 - 1) * 4;
    if (in_FPSCR_SZ == '\0') {
      dVar20 = (double)CONCAT44(*(undefined4 *)(iVar6 + param_3[3]),SUB84(dVar20,0));
    }
    else {
      dVar20 = *(double *)(iVar6 + param_3[3]);
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)(uVar10 * 4 + param_3[3]) = (int)((ulonglong)dVar20 >> 0x20);
    }
    else {
      *(double *)(uVar10 * 4 + param_3[3]) = dVar20;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_3[3] = SUB84(dVar20,0);
  }
  else {
    *(undefined8 *)param_3[3] = in_xd8;
  }
  if (cVar1 == '\0') {
LAB_00032f60:
    *(undefined1 *)param_3[6] = 0;
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar20 = (double)CONCAT44(*(undefined4 *)param_3[2],*(undefined4 *)PTR_DAT_00032f54);
    }
    else {
      dVar20 = *(double *)param_3[2];
    }
    if (in_FPSCR_PR == '\0' && (float)((ulonglong)dVar20 >> 0x20) < SUB84(dVar20,0))
    goto LAB_00032f60;
    if (in_FPSCR_SZ == '\0') {
      dVar20 = (double)CONCAT44(*(undefined4 *)param_3[2],*(undefined4 *)PTR_DAT_00032f58);
    }
    else {
      dVar20 = *(double *)param_3[2];
    }
    if (((in_FPSCR_PR != '\0' || SUB84(dVar20,0) <= (float)((ulonglong)dVar20 >> 0x20)) ||
        (cVar9 == '\x01')) || (cVar2 == '\x01')) goto LAB_00032f60;
    if (*(char *)((int)puVar11 + -8) == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        dVar20 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00032f5c,SUB84(dVar20,0));
      }
      else {
        dVar20 = *(double *)PTR_DAT_00032f5c;
      }
      if (in_FPSCR_PR == '\0') {
        bVar27 = (float)((ulonglong)dVar20 >> 0x20) < (float)((ulonglong)dVar25 >> 0x20);
      }
      else {
        bVar27 = dVar20 < dVar25;
      }
      if (!bVar27) {
        *(undefined1 *)param_3[6] = 1;
      }
    }
  }
  puVar4 = PTR_FUN_000331dc;
  uVar22 = SUB84(dVar20,0);
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(DAT_000331e0,param_1);
    uVar26 = DAT_000331e0;
    uVar14 = uVar23 & 0xffffffff00000000;
  }
  else {
    uVar16 = CONCAT44(DAT_000331e0,PTR_DAT_000331e4);
    uVar26 = SUB84(dVar25,0);
    in_xd14 = uVar16;
    uVar14 = uVar23;
  }
  uVar14 = uVar14 & 0xffffffff00000000;
  cVar9 = (*(code *)PTR_FUN_000331dc)(uVar14,uVar16);
  uVar19 = (undefined4)uVar16;
  uVar17 = (undefined4)uVar14;
  if (cVar9 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      uVar10 = *(uint *)param_3[4];
      uVar16 = CONCAT44(uVar26,uVar19);
    }
    else {
      uVar10 = (uint)((ulonglong)*(undefined8 *)param_3[4] >> 0x20);
      uVar16 = in_xd14;
    }
    lVar15 = (ulonglong)uVar10 << 0x20;
    cVar9 = (*(code *)puVar4)(lVar15,uVar16);
    uVar19 = (undefined4)uVar16;
    uVar17 = (undefined4)lVar15;
    if (cVar9 != '\0') {
      if (in_FPSCR_SZ == '\0') {
        in_xd12 = CONCAT44((int)uVar23,uVar17);
      }
      uVar7 = (*(code *)PTR_FUN_000331e8)(in_xd12,PTR_DAT_000331e4);
      uVar17 = (undefined4)in_xd12;
      *(undefined2 *)param_3[5] = uVar7;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    uVar16 = CONCAT44(*(undefined4 *)DAT_000331f4,uVar17);
  }
  else {
    uVar16 = *DAT_000331f4;
  }
  uVar16 = (*(code *)PTR_SBR_PULL2D_FLOAT_000331f0)(uVar16,PTR_DAT_000331ec);
  puVar5 = DAT_000331f8;
  if (in_FPSCR_SZ == '\0') {
    *(int *)DAT_000331f8 = (int)((ulonglong)uVar16 >> 0x20);
    uVar16 = CONCAT44(*(undefined4 *)puVar5,*DAT_00033200);
  }
  else {
    *DAT_000331f8 = uVar16;
    uVar16 = *puVar5;
  }
  dVar25 = (double)(*(code *)PTR_FUN_000331fc)(uVar16);
  if (in_FPSCR_SZ == '\0') {
    dVar25 = (double)CONCAT44((int)((ulonglong)dVar25 >> 0x20),uVar26);
    uVar16 = CONCAT44(uVar26,uVar19);
    uVar14 = uVar23 & 0xffffffff00000000;
  }
  else {
    uVar16 = in_xd14;
    uVar14 = uVar23;
  }
  uVar14 = uVar14 & 0xffffffff00000000;
  cVar9 = (*(code *)puVar4)(uVar14,uVar16);
  uVar10 = (uint)uVar16;
  fVar24 = (float)((ulonglong)dVar25 >> 0x20);
  if ((cVar9 == '\0') && (*(short *)param_3[5] != 0)) {
    dVar20 = dVar25;
    if (in_FPSCR_SZ == '\0') {
      dVar20 = (double)CONCAT44(fVar24,*(undefined4 *)PTR_DAT_00033204);
    }
    dVar20 = (double)(*(code *)PTR_FUN_000331fc)(dVar20);
    if (in_FPSCR_SZ == '\0') {
      dVar20 = (double)((ulonglong)dVar25 & 0xffffffff);
    }
  }
  else {
    if ((*(char *)param_3[6] != '\0') || (*(char *)((int)puVar11 + -4) != '\0')) {
      if (in_FPSCR_SZ == '\0') {
        dVar20 = (double)CONCAT44(0x3f800000,(int)uVar14);
      }
      else {
        dVar20 = (double)CONCAT44(0x3f800000,uVar22);
      }
      if (in_FPSCR_SZ == '\0') {
        dVar13 = (double)CONCAT44(*(undefined4 *)param_3[2],extraout_fr1);
      }
      else {
        dVar13 = *(double *)param_3[2];
      }
      if (in_FPSCR_PR == '\0') {
        dVar21 = (double)CONCAT44(1.0 - fVar24,uVar22);
        fVar12 = -((float)((ulonglong)dVar13 >> 0x20) * (1.0 - fVar24));
      }
      else {
        dVar21 = (double)CONCAT44(0x3f800000,uVar22) - dVar25;
        fVar12 = (float)((ulonglong)-(dVar13 * dVar21) >> 0x20);
      }
      if (in_FPSCR_SZ == '\0') {
        uVar16 = CONCAT44(*(undefined4 *)PTR_DAT_00033214,SUB84(dVar21,0));
      }
      else {
        uVar16 = *(undefined8 *)PTR_DAT_00033214;
      }
      if (in_FPSCR_PR == '\0') {
        dVar20 = (double)CONCAT44(fVar12 * (float)((ulonglong)uVar16 >> 0x20) +
                                  (float)((ulonglong)dVar20 >> 0x20),SUB84(dVar20,0));
      }
      if (in_FPSCR_SZ == '\0') {
        dVar25 = (double)CONCAT44(fVar24,DAT_0003320c);
        uVar18 = CONCAT44(DAT_0003320c,uVar10);
        uVar23 = CONCAT44((int)(uVar23 >> 0x20),DAT_00033210);
        dVar20 = (double)CONCAT44((int)((ulonglong)dVar20 >> 0x20),DAT_00033210);
      }
      else {
        uVar18 = CONCAT44(DAT_0003320c,DAT_00033210);
        in_xd14 = uVar18;
      }
      uVar16 = (*(code *)PTR_FUN_00033208)(dVar20,uVar18,uVar16);
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[1] = (int)((ulonglong)uVar16 >> 0x20);
      }
      else {
        *(undefined8 *)param_3[1] = uVar16;
      }
      if (in_FPSCR_SZ == '\0') {
        uVar16 = CONCAT44(*(undefined4 *)param_3[1],(int)((ulonglong)dVar25 >> 0x20));
        uVar18 = CONCAT44(*(undefined4 *)PTR_DAT_00033218,(int)uVar18);
      }
      else {
        uVar16 = *(undefined8 *)param_3[1];
        uVar18 = *(undefined8 *)PTR_DAT_00033218;
      }
      uVar14 = (*(code *)PTR_FUN_00033208)(uVar16,uVar18);
      if (in_FPSCR_SZ == '\0') {
        in_xd14 = CONCAT44(SUB84(dVar25,0),(int)uVar18);
        uVar14 = uVar23 & 0xffffffff;
      }
      uVar16 = (*(code *)PTR_FUN_00033208)(uVar14,in_xd14);
      if (in_FPSCR_SZ == '\0') {
        *(int *)*param_3 = (int)((ulonglong)uVar16 >> 0x20);
      }
      else {
        *(undefined8 *)*param_3 = uVar16;
      }
      goto LAB_00033050;
    }
    dVar20 = dVar25;
    if ((cVar1 == '\x01') && (cVar2 == '\x01')) {
      if (in_FPSCR_SZ == '\0') {
        dVar25 = (double)CONCAT44(fVar24,(int)uVar14);
      }
      FUN_00033104(dVar25);
      goto LAB_00033050;
    }
  }
  uVar3 = DAT_00033210;
  if (in_FPSCR_SZ == '\0') {
    dVar20 = (double)(ulonglong)DAT_00033210;
    uVar3 = uVar10;
  }
  uVar16 = (*(code *)PTR_FUN_00033208)(dVar20,CONCAT44(DAT_0003320c,uVar3));
  if (in_FPSCR_SZ == '\0') {
    *(int *)*param_3 = (int)((ulonglong)uVar16 >> 0x20);
  }
  else {
    *(undefined8 *)*param_3 = uVar16;
  }
LAB_00033050:
  if (in_FPSCR_SZ == '\0') {
    *(int *)param_3[4] = (int)(uVar23 >> 0x20);
  }
  else {
    *(ulonglong *)param_3[4] = uVar23;
  }
  return;
}


