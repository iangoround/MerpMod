/* FUN_000321e0 @ 000321e0 */

/* WARNING: Removing unreachable block (ram,0x00032332) */
/* WARNING: Removing unreachable block (ram,0x00032348) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000321e0(undefined *param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4,
                 int param_5,uint param_6)

{
  undefined *puVar1;
  char cVar3;
  int iVar2;
  char cVar4;
  undefined8 *puVar5;
  int iVar6;
  byte bVar7;
  int iVar8;
  double *pdVar9;
  double *pdVar10;
  int iVar11;
  char cVar12;
  undefined8 *puVar13;
  float extraout_fr1;
  double dVar14;
  uint uVar15;
  longlong lVar16;
  float fVar18;
  undefined8 uVar17;
  undefined *puVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  undefined8 uVar23;
  undefined4 uVar27;
  double dVar24;
  double dVar25;
  ulonglong uVar26;
  undefined4 uVar28;
  ulonglong in_dr12;
  double dVar29;
  undefined8 in_dr14;
  undefined4 uVar30;
  double in_xd0;
  double in_xd6;
  double in_xd8;
  double in_xd12;
  double in_xd14;
  bool bVar31;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  char acStack_7f68 [20];
  char acStack_7f54 [8];
  char acStack_7f4c [32532];
  undefined1 auStack_38 [16];
  undefined8 uStack_28;
  ulonglong uStack_20;
  
  puVar1 = PTR_FUN_0003245c;
  if (in_FPSCR_SZ == '\0') {
    uStack_20 = CONCAT44((int)in_dr12,(int)(in_dr12 >> 0x20));
    puVar13 = &uStack_28;
    uStack_28 = (double)CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar13 = (undefined8 *)auStack_38;
    uStack_20 = in_dr12;
    uStack_28 = in_xd12;
  }
  iVar6 = (int)DAT_00032368;
  pdVar9 = (double *)((int)puVar13 + iVar6);
  pdVar10 = (double *)((int)puVar13 + iVar6);
  *(uint *)((int)puVar13 + iVar6 + 0xb4) = param_6;
  *(int *)((int)puVar13 + iVar6 + 0xb0) = param_5;
  *(undefined4 **)((int)puVar13 + iVar6 + 0xac) = param_4;
  *(undefined4 **)((int)puVar13 + iVar6 + 0xa8) = param_3;
  if (in_FPSCR_SZ == '\0') {
    *(undefined4 *)((int)puVar13 + iVar6 + 0xb8) = *(undefined4 *)DAT_00032418;
    uVar23 = CONCAT44(*(undefined4 *)DAT_0003241c,param_2);
  }
  else {
    *(undefined8 *)((int)puVar13 + iVar6 + 0xb8) = *DAT_00032418;
    uVar23 = *DAT_0003241c;
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)((int)puVar13 + iVar6 + 0xbc) = (int)((ulonglong)uVar23 >> 0x20);
  }
  else {
    *(undefined8 *)((int)puVar13 + iVar6 + 0xbc) = uVar23;
  }
  if ((param_6 & 0xff) == 0) {
    if (in_FPSCR_SZ == '\0') {
      param_1 = *(undefined **)DAT_00032424;
      *(undefined **)((int)puVar13 + iVar6 + 0xc0) = param_1;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xc4) = *(undefined4 *)DAT_00032428;
      *(undefined4 *)((int)puVar13 + iVar6 + 200) = *(undefined4 *)DAT_0003242c;
      uVar30 = *(undefined4 *)DAT_00032430;
      uVar27 = *(undefined4 *)DAT_00032434;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xcc) = uVar27;
      in_dr12 = (ulonglong)*DAT_00032438;
    }
    else {
      uVar30 = (undefined4)*DAT_00032420;
      in_xd6 = *DAT_00032424;
      *(double *)((int)puVar13 + iVar6 + 0xc0) = in_xd6;
      *(undefined8 *)((int)puVar13 + iVar6 + 0xc4) = *DAT_00032428;
      uVar23 = *DAT_0003242c;
      *(undefined8 *)((int)puVar13 + iVar6 + 200) = uVar23;
      in_xd14 = *DAT_00032430;
      in_xd8 = *DAT_00032434;
      uVar27 = (undefined4)uVar23;
      *(double *)((int)puVar13 + iVar6 + 0xcc) = in_xd8;
    }
    uVar28 = (undefined4)in_dr12;
    *(undefined1 *)((int)puVar13 + iVar6 + 0xd0) = *DAT_0003243c;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)((int)puVar13 + iVar6 + 0xd4) = *(undefined4 *)DAT_00032440;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xd8) = *(undefined4 *)DAT_00032444;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xdc) = *(undefined4 *)DAT_00032448;
      uVar23 = CONCAT44(*(undefined4 *)DAT_0003244c,uVar27);
      *(undefined4 *)((int)puVar13 + iVar6 + 0xe0) = *(undefined4 *)DAT_0003244c;
    }
    else {
      *(undefined8 *)((int)puVar13 + iVar6 + 0xd4) = *DAT_00032440;
      *(undefined8 *)((int)puVar13 + iVar6 + 0xd8) = *DAT_00032444;
      *(undefined8 *)((int)puVar13 + iVar6 + 0xdc) = *DAT_00032448;
      uVar23 = *DAT_0003244c;
      *(undefined8 *)((int)puVar13 + iVar6 + 0xe0) = uVar23;
    }
    cVar4 = *DAT_00032450;
    cVar12 = *DAT_00032454;
    *(undefined1 *)((int)puVar13 + iVar6 + 0xe4) = *DAT_00032458;
  }
  else {
    uVar28 = 0;
    if (in_FPSCR_SZ == '\0') {
      param_1 = (undefined *)0x0;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xc0) = 0;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xc4) = 0;
      *(undefined4 *)((int)puVar13 + iVar6 + 200) = 0;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xcc) = 0;
      dVar29 = 0.0;
    }
    else {
      *(double *)((int)puVar13 + iVar6 + 0xc0) = in_xd12;
      *(double *)((int)puVar13 + iVar6 + 0xc4) = in_xd12;
      *(double *)((int)puVar13 + iVar6 + 200) = in_xd12;
      *(double *)((int)puVar13 + iVar6 + 0xcc) = in_xd12;
      dVar29 = in_xd12;
      in_xd14 = in_xd12;
      in_xd6 = in_xd12;
    }
    uVar30 = SUB84(dVar29,0);
    cVar12 = '\0';
    *(undefined1 *)((int)puVar13 + iVar6 + 0xd0) = 0;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)((int)puVar13 + iVar6 + 0xd4) = 0;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xd8) = 0;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xdc) = 0;
      *(undefined4 *)((int)puVar13 + iVar6 + 0xe0) = 0;
    }
    else {
      *(double *)((int)puVar13 + iVar6 + 0xd4) = in_xd12;
      *(double *)((int)puVar13 + iVar6 + 0xd8) = in_xd12;
      *(double *)((int)puVar13 + iVar6 + 0xdc) = in_xd12;
      *(double *)((int)puVar13 + iVar6 + 0xe0) = in_xd12;
    }
    cVar4 = '\0';
    *(undefined1 *)((int)puVar13 + iVar6 + 0xe4) = 0;
  }
  uVar27 = (undefined4)uVar23;
  if (in_FPSCR_SZ == '\0') {
    dVar29 = (double)CONCAT44(*(undefined4 *)*(double **)(param_5 + 8),uVar28);
  }
  else {
    dVar29 = **(double **)(param_5 + 8);
    param_1 = PTR_FUN_00032464;
  }
  cVar3 = (*(code *)PTR_FUN_0003245c)();
  if (cVar3 != '\0') {
    uVar23 = (*(code *)PTR_FUN_00032464)();
    if (in_FPSCR_SZ == '\0') {
      *(int *)*param_3 = (int)((ulonglong)uVar23 >> 0x20);
    }
    else {
      *(undefined8 *)*param_3 = uVar23;
    }
  }
  if (*PTR_DAT_00032468 == '\x01') {
    dVar24 = (double)(*(code *)PTR_FUN_0003246c)();
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44((int)((ulonglong)dVar24 >> 0x20),uVar30);
      dVar14 = (double)CONCAT44(*(undefined4 *)DAT_00032474,uVar27);
    }
    else {
      dVar14 = *DAT_00032474;
    }
    if (in_FPSCR_PR == '\0') {
      dVar29 = (double)CONCAT44((int)((ulonglong)dVar29 >> 0x20),
                                SUB84(dVar29,0) - (float)((ulonglong)dVar14 >> 0x20));
    }
    else {
      dVar29 = dVar29 - dVar14;
    }
    (*(code *)PTR_FUN_0003246c)();
    uVar28 = SUB84(dVar14,0);
    fVar18 = extraout_fr1;
    if (in_FPSCR_SZ == '\0') {
      fVar18 = *DAT_00032478;
    }
    fVar18 = -fVar18;
    dVar14 = (double)(*(code *)PTR_FUN_0003246c)();
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44((int)((ulonglong)dVar24 >> 0x20),
                                *(undefined4 *)((int)puVar13 + iVar6 + 0xc4));
    }
    else {
      in_xd14 = *(double *)((int)puVar13 + iVar6 + 0xc4);
    }
    if (in_FPSCR_PR == '\0') {
      fVar21 = (float)((ulonglong)dVar24 >> 0x20);
      dVar24 = (double)CONCAT44(fVar21,SUB84(dVar24,0) + fVar21);
    }
    else {
      dVar24 = dVar24 + dVar24;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar25 = (double)CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xcc),uVar28);
    }
    else {
      dVar25 = *(double *)((int)puVar13 + iVar6 + 0xcc);
    }
    if (in_FPSCR_PR == '\0') {
      dVar24 = (double)CONCAT44((int)((ulonglong)dVar24 >> 0x20),
                                SUB84(dVar24,0) - (float)((ulonglong)dVar25 >> 0x20));
    }
    else {
      dVar24 = dVar24 - dVar25;
    }
    puVar19 = PTR_FUN_00032480;
    if (in_FPSCR_SZ == '\0') {
      puVar19 = SUB84(dVar25,0);
    }
    dVar25 = (double)CONCAT44(DAT_0003247c,puVar19);
    if (in_FPSCR_PR == '\0') {
      bVar31 = DAT_0003247c < (float)((ulonglong)dVar29 >> 0x20);
      dVar24 = (double)CONCAT44((int)((ulonglong)dVar24 >> 0x20),
                                SUB84(dVar24,0) + (float)((ulonglong)dVar14 >> 0x20));
    }
    else {
      bVar31 = dVar25 < dVar29;
      dVar24 = dVar24 + dVar14;
    }
    if (bVar31) {
      uVar15 = 0x28;
    }
    else {
      fVar18 = 1.0;
      uVar15 = (*(code *)PTR_FUN_00032480)();
      uVar15 = uVar15 & 0xff;
    }
    uVar28 = SUB84(dVar25,0);
    iVar8 = *(int *)((int)puVar13 + iVar6 + 0xb0);
    if (in_FPSCR_SZ == '\0') {
      uVar28 = *(undefined4 *)*(double **)(iVar8 + 4);
    }
    else {
      in_xd8 = **(double **)(iVar8 + 4);
    }
    if (in_FPSCR_SZ == '\0') {
      dVar29 = (double)CONCAT44(*(undefined4 *)param_3[4],uVar28);
    }
    else {
      dVar29 = *(double *)param_3[4];
    }
    if (in_FPSCR_PR == '\0') {
      fVar21 = SUB84(dVar29,0) * (float)((ulonglong)dVar29 >> 0x20);
    }
    else {
      fVar21 = SUB84(dVar29 * dVar29,0);
    }
    if (in_FPSCR_SZ == '\0') {
      fVar20 = *(float *)(uVar15 * 4 + param_3[3]);
    }
    else {
      fVar20 = (float)((ulonglong)*(undefined8 *)(uVar15 * 4 + param_3[3]) >> 0x20);
    }
    if (in_FPSCR_SZ == '\0') {
      uVar26 = CONCAT44(*(undefined4 *)*(ulonglong **)(iVar8 + 0x14),fVar21);
    }
    else {
      uVar26 = **(ulonglong **)(iVar8 + 0x14);
    }
    if (in_FPSCR_PR == '\0') {
      uVar26 = (ulonglong)(uint)(fVar20 * (float)(uVar26 >> 0x20) + (float)uVar26);
    }
    if (in_FPSCR_SZ == '\0') {
      uVar26 = CONCAT44(*(undefined4 *)*(ulonglong **)(iVar8 + 0x18),(int)uVar26);
    }
    else {
      uVar26 = **(ulonglong **)(iVar8 + 0x18);
    }
    iVar8 = (uVar15 + 1 & 0xff) * 4;
    if (in_FPSCR_SZ == '\0') {
      fVar21 = *(float *)(iVar8 + param_3[3]);
    }
    else {
      fVar21 = (float)((ulonglong)*(undefined8 *)(iVar8 + param_3[3]) >> 0x20);
    }
    if (in_FPSCR_PR == '\0') {
      uVar26 = (ulonglong)(uint)(fVar21 * (float)(uVar26 >> 0x20) + (float)uVar26);
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[4] = (int)uVar26;
      param_1 = *(undefined **)((int)puVar13 + iVar6 + 0xc0);
      dVar29 = (double)CONCAT44(param_1,(int)uVar26);
    }
    else {
      *(double *)param_3[4] = in_xd8;
      dVar29 = *(double *)((int)puVar13 + iVar6 + 0xc0);
      in_xd6 = dVar29;
    }
    if (in_FPSCR_PR == '\0') {
      dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) - SUB84(dVar24,0),SUB84(dVar29,0)
                               );
    }
    else {
      dVar29 = dVar29 - dVar24;
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[5] = (int)((ulonglong)dVar29 >> 0x20);
    }
    else {
      *(double *)param_3[5] = dVar29;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar14 = (double)CONCAT44(*(undefined4 *)param_3[5],fVar18);
    }
    else {
      dVar14 = *(double *)param_3[5];
    }
    if (in_FPSCR_SZ == '\0') {
      dVar29 = (double)CONCAT44(*(undefined4 *)param_3[4],SUB84(dVar29,0));
    }
    else {
      dVar29 = *(double *)param_3[4];
    }
    if (in_FPSCR_PR == '\0') {
      dVar14 = (double)CONCAT44((float)((ulonglong)dVar14 >> 0x20) +
                                (float)((ulonglong)dVar29 >> 0x20),SUB84(dVar14,0));
    }
    else {
      dVar14 = dVar14 + dVar29;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar14 = (double)CONCAT44((int)((ulonglong)dVar14 >> 0x20),SUB84(dVar24,0));
    }
    uVar28 = 0;
    if (in_FPSCR_SZ == '\0') {
    }
    else {
      param_1 = PTR_FUN_00032464;
    }
    cVar3 = (*(code *)puVar1)();
    uVar30 = (undefined4)((ulonglong)dVar29 >> 0x20);
    if (cVar3 != '\0') {
      if (in_FPSCR_SZ == '\0') {
        uVar28 = (undefined4)((ulonglong)dVar14 >> 0x20);
      }
      uVar23 = (*(code *)PTR_FUN_00032464)();
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[1] = (int)((ulonglong)uVar23 >> 0x20);
      }
      else {
        *(undefined8 *)param_3[1] = uVar23;
      }
    }
    if (in_FPSCR_SZ == '\0') {
      dVar29 = (double)CONCAT44(*(undefined4 *)param_3[4],uVar28);
    }
    else {
      dVar29 = *(double *)param_3[4];
    }
    dVar24 = (double)CONCAT44(uVar30,0x3f800000);
    if (in_FPSCR_PR == '\0') {
      dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) + 1.0,SUB84(dVar29,0));
    }
    else {
      dVar29 = dVar29 + dVar24;
    }
    uVar15 = (uint)((ulonglong)dVar29 >> 0x20);
    if (in_FPSCR_SZ == '\0') {
      dVar29 = (double)CONCAT44(uVar15,SUB84(dVar14,0));
    }
    lVar16 = (ulonglong)uVar15 << 0x20;
    if (in_FPSCR_SZ == '\0') {
    }
    else {
      param_1 = PTR_FUN_00032464;
    }
    cVar3 = (*(code *)puVar1)(lVar16);
    if (cVar3 != '\0') {
      uVar28 = (undefined4)lVar16;
      if (in_FPSCR_SZ == '\0') {
        uVar30 = SUB84(dVar24,0);
        *(undefined4 *)((int)puVar13 + iVar6 + 0xe8) = *(undefined4 *)*param_3;
        uVar28 = (undefined4)((ulonglong)dVar29 >> 0x20);
      }
      else {
        uVar23 = *(undefined8 *)*param_3;
        *(undefined8 *)((int)puVar13 + iVar6 + 0xe8) = uVar23;
        uVar30 = (undefined4)uVar23;
      }
      dVar14 = (double)(*(code *)PTR_FUN_00032464)(CONCAT44(0x3f800000,uVar28));
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xe8),uVar30);
      }
      else {
        dVar24 = *(double *)((int)puVar13 + iVar6 + 0xe8);
      }
      if (in_FPSCR_PR == '\0') {
        dVar24 = (double)CONCAT44((float)((ulonglong)dVar24 >> 0x20) -
                                  (float)((ulonglong)dVar14 >> 0x20),SUB84(dVar24,0));
      }
      else {
        dVar24 = dVar24 - dVar14;
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[2] = (int)((ulonglong)dVar24 >> 0x20);
      }
      else {
        *(double *)param_3[2] = dVar24;
      }
    }
    for (uVar15 = 0x29; (uVar15 & 0xff) != 0; uVar15 = uVar15 - 1) {
      uVar15 = uVar15 & 0xff;
      iVar8 = (uVar15 - 1) * 4;
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)(iVar8 + param_3[3]),SUB84(dVar24,0));
      }
      else {
        dVar24 = *(double *)(iVar8 + param_3[3]);
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)(uVar15 * 4 + param_3[3]) = (int)((ulonglong)dVar24 >> 0x20);
      }
      else {
        *(double *)(uVar15 * 4 + param_3[3]) = dVar24;
      }
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[3] = SUB84(dVar29,0);
    }
    else {
      *(double *)param_3[3] = in_xd14;
    }
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      param_1 = *(undefined **)((int)puVar13 + iVar6 + 0xc0);
      dVar29 = (double)(ZEXT48(param_1) << 0x20);
    }
    else {
      dVar29 = *(double *)((int)puVar13 + iVar6 + 0xc0);
      in_xd6 = dVar29;
    }
    uVar26 = (ulonglong)dVar29 & 0xffffffff00000000;
    if (in_FPSCR_SZ == '\0') {
    }
    else {
      param_1 = PTR_FUN_00032464;
    }
    cVar3 = (*(code *)puVar1)(uVar26);
    puVar19 = (undefined *)uVar26;
    if (cVar3 != '\0') {
      if (in_FPSCR_SZ == '\0') {
        puVar19 = *(undefined **)((int)puVar13 + iVar6 + 0xc0);
        param_1 = puVar19;
      }
      else {
        in_xd6 = *(double *)((int)puVar13 + iVar6 + 0xc0);
      }
      uVar23 = (*(code *)PTR_FUN_00032464)(CONCAT44(0x3f800000,puVar19));
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[1] = (int)((ulonglong)uVar23 >> 0x20);
      }
      else {
        *(undefined8 *)param_3[1] = uVar23;
      }
    }
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44(*(undefined4 *)*param_3,uVar27);
    }
    else {
      dVar24 = *(double *)*param_3;
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[2] = (int)((ulonglong)dVar24 >> 0x20);
    }
    else {
      *(double *)param_3[2] = dVar24;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    uVar15 = *(uint *)param_3[1];
  }
  else {
    uVar15 = (uint)((ulonglong)*(undefined8 *)param_3[1] >> 0x20);
  }
  lVar16 = (ulonglong)uVar15 << 0x20;
  puVar19 = PTR_FUN_00032714;
  if (in_FPSCR_SZ == '\0') {
    puVar19 = param_1;
  }
  dVar29 = (double)CONCAT44(DAT_00032710,puVar19);
  cVar3 = (*(code *)puVar1)(lVar16);
  fVar18 = (float)lVar16;
  if (cVar3 != '\0') {
    if (in_FPSCR_SZ == '\0') {
      fVar18 = *(float *)param_3[1];
    }
    uVar17 = CONCAT44(0x3f800000,fVar18);
    uVar23 = (*(code *)PTR_FUN_00032714)(uVar17);
    fVar18 = (float)uVar17;
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[6] = (int)((ulonglong)uVar23 >> 0x20);
    }
    else {
      *(undefined8 *)param_3[6] = uVar23;
    }
  }
  if ((cVar4 == '\0') || (cVar12 == '\x01')) {
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xe0),
                                *(undefined4 *)((int)puVar13 + iVar6 + 0xdc));
    }
    else {
      in_xd8 = *(double *)((int)puVar13 + iVar6 + 0xdc);
      dVar24 = *(double *)((int)puVar13 + iVar6 + 0xe0);
    }
    if (in_FPSCR_PR == '\0') {
      fVar21 = SUB84(dVar24,0) + (float)((ulonglong)dVar24 >> 0x20);
    }
    else {
      fVar21 = SUB84(dVar24 + dVar24,0);
    }
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00032718,fVar21);
    }
    else {
      dVar24 = *(double *)PTR_DAT_00032718;
    }
    if (in_FPSCR_PR == '\0') {
      fVar21 = SUB84(dVar24,0) + (float)((ulonglong)dVar24 >> 0x20);
    }
    else {
      fVar21 = SUB84(dVar24 + dVar24,0);
    }
    if (in_FPSCR_SZ == '\0') {
      *(float *)param_3[9] = fVar21;
    }
    else {
      *(double *)param_3[9] = in_xd8;
    }
    dVar24 = 5.26354424712089e-315;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)param_3[10] = 0x3f800000;
    }
    else {
      *(double *)param_3[10] = in_xd8;
    }
  }
  else {
    cVar3 = *(char *)((int)puVar13 + iVar6 + 0xe4);
    if (cVar3 != *(char *)param_3[0xe]) {
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44((int)((ulonglong)dVar29 >> 0x20),
                                  *(undefined4 *)((int)puVar13 + iVar6 + 0xdc));
        dVar24 = (double)CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xe0),SUB84(dVar24,0));
      }
      else {
        in_xd6 = *(double *)((int)puVar13 + iVar6 + 0xdc);
        dVar24 = *(double *)((int)puVar13 + iVar6 + 0xe0);
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)CONCAT44((int)((ulonglong)dVar29 >> 0x20),
                                  SUB84(dVar29,0) + (float)((ulonglong)dVar24 >> 0x20));
      }
      else {
        dVar29 = dVar29 + dVar24;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00032718,SUB84(dVar24,0));
      }
      else {
        dVar24 = *(double *)PTR_DAT_00032718;
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)(ulonglong)(uint)(SUB84(dVar29,0) + (float)((ulonglong)dVar24 >> 0x20));
      }
      else {
        dVar29 = dVar29 + dVar24;
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[9] = SUB84(dVar29,0);
      }
      else {
        *(double *)param_3[9] = in_xd6;
      }
    }
    uVar28 = SUB84(dVar24,0);
    if (in_FPSCR_SZ == '\0') {
      uVar23 = CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xb8),
                        *(undefined4 *)((int)puVar13 + iVar6 + 0xbc));
    }
    else {
      uVar23 = *(undefined8 *)((int)puVar13 + iVar6 + 0xb8);
    }
    dVar14 = (double)(*(code *)PTR_SBR_PULL3D_FLOAT_00032720)(uVar23,PTR_PTR_0003271c);
    fVar18 = (float)uVar23;
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44(*(undefined4 *)param_3[9],uVar28);
    }
    else {
      dVar24 = *(double *)param_3[9];
    }
    fVar21 = (float)((ulonglong)dVar14 >> 0x20);
    fVar20 = (float)((ulonglong)dVar24 >> 0x20);
    if (cVar3 == '\0') {
      if (in_FPSCR_PR == '\0') {
        dVar24 = (double)CONCAT44(fVar20 + fVar21,SUB84(dVar24,0));
      }
      else {
        dVar24 = dVar24 + dVar14;
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[10] = (int)((ulonglong)dVar24 >> 0x20);
      }
      else {
        *(double *)param_3[10] = dVar24;
      }
    }
    else {
      if (in_FPSCR_PR == '\0') {
        dVar24 = (double)CONCAT44(fVar20 - fVar21,SUB84(dVar24,0));
      }
      else {
        dVar24 = dVar24 - dVar14;
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[10] = (int)((ulonglong)dVar24 >> 0x20);
      }
      else {
        *(double *)param_3[10] = dVar24;
      }
    }
  }
  fVar21 = SUB84(dVar29,0);
  iVar8 = 0;
  for (bVar7 = 0; bVar7 < 0x29; bVar7 = bVar7 + 1) {
    if (in_FPSCR_SZ == '\0') {
      uVar28 = *(undefined4 *)(iVar8 + param_3[7]);
      dVar24 = (double)CONCAT44(uVar28,SUB84(dVar24,0));
      *(undefined4 *)((int)puVar13 + iVar8 + iVar6) = uVar28;
    }
    else {
      dVar24 = *(double *)(iVar8 + param_3[7]);
      *(double *)((int)puVar13 + iVar8 + iVar6) = dVar24;
    }
    iVar8 = iVar8 + 4;
  }
  if ((cVar4 == '\x01') && (cVar12 == '\0')) {
    cVar12 = '\x01';
  }
  else {
    cVar12 = '\0';
  }
  *(char *)((int)puVar13 + iVar6 + 0xec) = cVar12;
  if (*(char *)((int)puVar13 + iVar6 + 0xd0) == '\0') {
    iVar8 = 0;
    for (bVar7 = 0; bVar7 < 0x29; bVar7 = bVar7 + 1) {
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)(iVar8 + param_3[7]) = 0;
      }
      else {
        *(double *)(iVar8 + param_3[7]) = in_xd0;
      }
      iVar8 = iVar8 + 4;
    }
    uVar28 = 0x3f800000;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)param_3[0xc] = 0x3f800000;
    }
    else {
      *(double *)param_3[0xc] = in_xd8;
    }
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)param_3[8] = 0x3f800000;
    }
    else {
      *(double *)param_3[8] = in_xd8;
    }
  }
  else if (cVar12 == '\0') {
    if (*(char *)param_3[0xf] == '\x01') {
      uVar23 = 0;
      for (bVar7 = 0; bVar7 < 0x29; bVar7 = bVar7 + 1) {
        if (in_FPSCR_SZ == '\0') {
          *(undefined4 *)pdVar10 = 0;
        }
        else {
          *pdVar10 = in_xd0;
        }
        pdVar10 = (double *)((int)pdVar10 + 4);
      }
      uVar26 = 0x3f800000;
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)param_3[0xc] = 0x3f800000;
        uVar26 = 0;
        in_xd0 = in_xd8;
      }
      else {
        *(double *)param_3[0xc] = in_xd8;
      }
      bVar7 = 1;
      iVar8 = 4;
      while( true ) {
        if (0x28 < bVar7) break;
        if (in_FPSCR_SZ == '\0') {
          uVar23 = CONCAT44(*(undefined4 *)(iVar8 + param_4[4]),(int)uVar23);
          uVar26 = CONCAT44(*(undefined4 *)((int)puVar13 + iVar8 + iVar6),(int)uVar26);
        }
        else {
          uVar23 = *(undefined8 *)(iVar8 + param_4[4]);
          uVar26 = *(ulonglong *)((int)puVar13 + iVar8 + iVar6);
        }
        if (in_FPSCR_PR == '\0') {
          uVar26 = (ulonglong)
                   (uint)((float)((ulonglong)uVar23 >> 0x20) * (float)(uVar26 >> 0x20) +
                         (float)uVar26);
        }
        bVar7 = bVar7 + 1;
        iVar8 = iVar8 + 4;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44(*(undefined4 *)param_3[2],(int)uVar23);
      }
      else {
        dVar29 = *(double *)param_3[2];
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)param_3[0xb],(int)uVar26);
      }
      else {
        dVar24 = *(double *)param_3[0xb];
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) -
                                  (float)((ulonglong)dVar24 >> 0x20),SUB84(dVar29,0));
      }
      else {
        dVar29 = dVar29 - dVar24;
      }
      if (in_FPSCR_SZ == '\0') {
        uVar26 = CONCAT44(*(undefined4 *)param_4[2],SUB84(dVar24,0));
      }
      else {
        uVar26 = *(ulonglong *)param_4[2];
      }
      if (in_FPSCR_PR == '\0') {
        uVar26 = (ulonglong)
                 (uint)((float)((ulonglong)dVar29 >> 0x20) * (float)(uVar26 >> 0x20) + (float)uVar26
                       );
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44(*(undefined4 *)param_3[1],SUB84(dVar29,0));
      }
      else {
        dVar29 = *(double *)param_3[1];
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)*param_3,(int)uVar26);
      }
      else {
        dVar24 = *(double *)*param_3;
      }
      if (in_FPSCR_PR == '\0') {
        fVar20 = (float)((ulonglong)dVar29 >> 0x20) - (float)((ulonglong)dVar24 >> 0x20);
      }
      else {
        fVar20 = (float)((ulonglong)(dVar29 - dVar24) >> 0x20);
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44(*(undefined4 *)*param_4,SUB84(dVar24,0));
      }
      else {
        dVar29 = *(double *)*param_4;
      }
      if (in_FPSCR_PR == '\0') {
        fVar22 = (float)((ulonglong)dVar29 >> 0x20);
        dVar29 = (double)CONCAT44(fVar22,fVar20 * fVar22 + SUB84(dVar29,0));
      }
      fVar20 = SUB84(dVar29,0);
      if (in_FPSCR_SZ == '\0') {
        *(float *)((int)puVar13 + iVar6 + 0xf4) = fVar20;
        *(float *)((int)puVar13 + iVar6) = fVar20;
      }
      else {
        *(double *)((int)puVar13 + iVar6 + 0xf4) = in_xd0;
        *(double *)((int)puVar13 + iVar6) = in_xd0;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)param_3[0xc],fVar18);
      }
      else {
        dVar24 = *(double *)param_3[0xc];
      }
      if (in_FPSCR_PR == '\0') {
        dVar24 = (double)CONCAT44((float)((ulonglong)dVar24 >> 0x20) + fVar20,SUB84(dVar24,0));
      }
      else {
        dVar24 = dVar24 + dVar29;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44((int)((ulonglong)dVar24 >> 0x20),
                                  *(undefined4 *)((int)puVar13 + iVar6 + 0xd4));
        uVar23 = CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xd8),fVar21);
      }
      else {
        uVar23 = *(undefined8 *)((int)puVar13 + iVar6 + 0xd8);
      }
      uVar26 = (*(code *)PTR_FUN_00032724)(dVar24,uVar23);
      fVar18 = DAT_0003272c;
      if (in_FPSCR_SZ == '\0') {
        uVar26 = (ulonglong)dVar24 & 0xffffffff;
        fVar18 = (float)uVar23;
      }
      uVar23 = CONCAT44(DAT_00032728,fVar18);
      if (in_FPSCR_SZ == '\0') {
        uVar26 = (ulonglong)(uint)DAT_0003272c;
      }
      fVar18 = (float)uVar26;
      uVar17 = (*(code *)PTR_FUN_00032724)(uVar26,uVar23);
      fVar21 = (float)uVar23;
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[8] = (int)((ulonglong)uVar17 >> 0x20);
      }
      else {
        *(undefined8 *)param_3[8] = uVar17;
      }
      for (uVar15 = 0x28; uVar28 = SUB84(dVar29,0), (uVar15 & 0xff) != 0; uVar15 = uVar15 - 1) {
        uVar15 = uVar15 & 0xff;
        iVar8 = (uVar15 - 1) * 4;
        if (in_FPSCR_SZ == '\0') {
          dVar29 = (double)CONCAT44(*(undefined4 *)((int)puVar13 + iVar8 + iVar6),uVar28);
        }
        else {
          dVar29 = *(double *)((int)puVar13 + iVar8 + iVar6);
        }
        if (in_FPSCR_SZ == '\0') {
          *(int *)(uVar15 * 4 + param_3[7]) = (int)((ulonglong)dVar29 >> 0x20);
        }
        else {
          *(double *)(uVar15 * 4 + param_3[7]) = dVar29;
        }
      }
      if (in_FPSCR_SZ == '\0') {
        uVar28 = *(undefined4 *)((int)puVar13 + iVar6 + 0xf4);
        *(undefined4 *)param_3[7] = uVar28;
      }
      else {
        *(undefined8 *)param_3[7] = *(undefined8 *)((int)puVar13 + iVar6 + 0xf4);
      }
    }
    else {
      uVar26 = 0;
      bVar7 = 1;
      iVar8 = 4;
      while( true ) {
        if (0x28 < bVar7) break;
        if (in_FPSCR_SZ == '\0') {
          uVar26 = CONCAT44(*(undefined4 *)(iVar8 + param_3[7]),(int)uVar26);
        }
        else {
          uVar26 = *(ulonglong *)(iVar8 + param_3[7]);
        }
        if (in_FPSCR_SZ == '\0') {
          dVar24 = (double)CONCAT44(*(undefined4 *)(iVar8 + param_4[4]),SUB84(dVar24,0));
        }
        else {
          dVar24 = *(double *)(iVar8 + param_4[4]);
        }
        if (in_FPSCR_PR == '\0') {
          uVar26 = (ulonglong)
                   (uint)((float)(uVar26 >> 0x20) * (float)((ulonglong)dVar24 >> 0x20) +
                         (float)uVar26);
        }
        bVar7 = bVar7 + 1;
        iVar8 = iVar8 + 4;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44(*(undefined4 *)param_3[2],(int)uVar26);
      }
      else {
        dVar29 = *(double *)param_3[2];
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)param_3[0xb],SUB84(dVar24,0));
      }
      else {
        dVar24 = *(double *)param_3[0xb];
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) -
                                  (float)((ulonglong)dVar24 >> 0x20),SUB84(dVar29,0));
      }
      else {
        dVar29 = dVar29 - dVar24;
      }
      if (in_FPSCR_SZ == '\0') {
        uVar23 = CONCAT44(*(undefined4 *)param_4[2],SUB84(dVar24,0));
      }
      else {
        uVar23 = *(undefined8 *)param_4[2];
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)(ulonglong)
                         (uint)((float)((ulonglong)dVar29 >> 0x20) *
                                (float)((ulonglong)uVar23 >> 0x20) + SUB84(dVar29,0));
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44(*(undefined4 *)param_3[1],SUB84(dVar29,0));
      }
      else {
        dVar29 = *(double *)param_3[1];
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)*param_3,(int)uVar23);
      }
      else {
        dVar24 = *(double *)*param_3;
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) -
                                  (float)((ulonglong)dVar24 >> 0x20),SUB84(dVar29,0));
      }
      else {
        dVar29 = dVar29 - dVar24;
      }
      if (in_FPSCR_SZ == '\0') {
        uVar23 = CONCAT44(*(undefined4 *)*param_4,SUB84(dVar24,0));
      }
      else {
        uVar23 = *(undefined8 *)*param_4;
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)(ulonglong)
                         (uint)((float)((ulonglong)dVar29 >> 0x20) *
                                (float)((ulonglong)uVar23 >> 0x20) + SUB84(dVar29,0));
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[7] = SUB84(dVar29,0);
      }
      else {
        *(double *)param_3[7] = in_xd0;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44(*(undefined4 *)param_3[0xc],fVar18);
      }
      else {
        dVar29 = *(double *)param_3[0xc];
      }
      if (in_FPSCR_SZ == '\0') {
        dVar24 = (double)CONCAT44(*(undefined4 *)param_3[7],(int)uVar23);
      }
      else {
        dVar24 = *(double *)param_3[7];
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) +
                                  (float)((ulonglong)dVar24 >> 0x20),SUB84(dVar29,0));
      }
      else {
        dVar29 = dVar29 + dVar24;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar29 = (double)CONCAT44((int)((ulonglong)dVar29 >> 0x20),
                                  *(undefined4 *)((int)puVar13 + iVar6 + 0xd4));
        uVar23 = CONCAT44(*(undefined4 *)((int)puVar13 + iVar6 + 0xd8),fVar21);
      }
      else {
        uVar23 = *(undefined8 *)((int)puVar13 + iVar6 + 0xd8);
      }
      uVar26 = (*(code *)PTR_FUN_00032904)(dVar29,uVar23);
      uVar15 = DAT_0003290c;
      if (in_FPSCR_SZ == '\0') {
        uVar26 = (ulonglong)dVar29 & 0xffffffff;
        uVar15 = (uint)uVar23;
      }
      uVar23 = CONCAT44(DAT_00032908,uVar15);
      if (in_FPSCR_SZ == '\0') {
        uVar26 = (ulonglong)DAT_0003290c;
      }
      fVar18 = (float)uVar26;
      uVar17 = (*(code *)PTR_FUN_00032904)(uVar26,uVar23);
      fVar21 = (float)uVar23;
      if (in_FPSCR_SZ == '\0') {
        *(int *)param_3[8] = (int)((ulonglong)uVar17 >> 0x20);
      }
      else {
        *(undefined8 *)param_3[8] = uVar17;
      }
      iVar8 = *(int *)((int)puVar13 + iVar6 + 0xa8);
      for (uVar15 = 0x28; uVar28 = SUB84(dVar24,0), (uVar15 & 0xff) != 0; uVar15 = uVar15 - 1) {
        iVar11 = *(int *)(iVar8 + 0x1c);
        uVar15 = uVar15 & 0xff;
        iVar2 = (uVar15 - 1) * 4;
        if (in_FPSCR_SZ == '\0') {
          dVar24 = (double)CONCAT44(*(undefined4 *)(iVar2 + iVar11),uVar28);
        }
        else {
          dVar24 = *(double *)(iVar2 + iVar11);
        }
        iVar2 = *(int *)(iVar8 + 0x1c);
        if (in_FPSCR_SZ == '\0') {
          *(int *)(uVar15 * 4 + iVar2) = (int)((ulonglong)dVar24 >> 0x20);
        }
        else {
          *(double *)(uVar15 * 4 + iVar2) = dVar24;
        }
      }
    }
  }
  else {
    uVar23 = 0;
    for (bVar7 = 0; bVar7 < 0x29; bVar7 = bVar7 + 1) {
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)pdVar9 = 0;
      }
      else {
        *pdVar9 = in_xd0;
      }
      pdVar9 = (double *)((int)pdVar9 + 4);
    }
    uVar17 = 0x3f800000;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)param_3[0xc] = 0x3f800000;
      dVar29 = 0.0;
      in_xd0 = in_xd6;
    }
    else {
      *(double *)param_3[0xc] = in_xd8;
    }
    bVar7 = 1;
    iVar8 = 4;
    while( true ) {
      fVar20 = SUB84(dVar29,0);
      if (0x28 < bVar7) break;
      if (in_FPSCR_SZ == '\0') {
        uVar23 = CONCAT44(*(undefined4 *)(iVar8 + param_4[4]),(int)uVar23);
        uVar17 = CONCAT44(*(undefined4 *)((int)puVar13 + iVar8 + iVar6),(int)uVar17);
      }
      else {
        uVar23 = *(undefined8 *)(iVar8 + param_4[4]);
        uVar17 = *(undefined8 *)((int)puVar13 + iVar8 + iVar6);
      }
      if (in_FPSCR_PR == '\0') {
        dVar29 = (double)(ulonglong)
                         (uint)((float)((ulonglong)uVar23 >> 0x20) *
                                (float)((ulonglong)uVar17 >> 0x20) + fVar20);
      }
      bVar7 = bVar7 + 1;
      iVar8 = iVar8 + 4;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar29 = (double)CONCAT44(*(undefined4 *)param_3[2],(int)uVar23);
    }
    else {
      dVar29 = *(double *)param_3[2];
    }
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44(*(undefined4 *)param_3[0xb],(int)uVar17);
    }
    else {
      dVar24 = *(double *)param_3[0xb];
    }
    if (in_FPSCR_PR == '\0') {
      dVar29 = (double)CONCAT44((float)((ulonglong)dVar29 >> 0x20) -
                                (float)((ulonglong)dVar24 >> 0x20),SUB84(dVar29,0));
    }
    else {
      dVar29 = dVar29 - dVar24;
    }
    if (in_FPSCR_SZ == '\0') {
      uVar23 = CONCAT44(*(undefined4 *)param_4[2],SUB84(dVar24,0));
    }
    else {
      uVar23 = *(undefined8 *)param_4[2];
    }
    if (in_FPSCR_PR == '\0') {
      fVar20 = (float)((ulonglong)dVar29 >> 0x20) * (float)((ulonglong)uVar23 >> 0x20) + fVar20;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar29 = (double)CONCAT44(*(undefined4 *)param_3[1],SUB84(dVar29,0));
    }
    else {
      dVar29 = *(double *)param_3[1];
    }
    if (in_FPSCR_SZ == '\0') {
      dVar24 = (double)CONCAT44(*(undefined4 *)*param_3,(int)uVar23);
    }
    else {
      dVar24 = *(double *)*param_3;
    }
    if (in_FPSCR_PR == '\0') {
      fVar18 = (float)((ulonglong)dVar29 >> 0x20) - (float)((ulonglong)dVar24 >> 0x20);
    }
    else {
      fVar18 = (float)((ulonglong)(dVar29 - dVar24) >> 0x20);
    }
    if (in_FPSCR_SZ == '\0') {
      uVar23 = CONCAT44(*(undefined4 *)*param_4,SUB84(dVar24,0));
    }
    else {
      uVar23 = *(undefined8 *)*param_4;
    }
    if (in_FPSCR_PR == '\0') {
      fVar20 = fVar18 * (float)((ulonglong)uVar23 >> 0x20) + fVar20;
    }
    if (in_FPSCR_SZ == '\0') {
      *(float *)((int)puVar13 + iVar6 + 0xf0) = fVar20;
      *(float *)((int)puVar13 + iVar6) = fVar20;
    }
    else {
      *(double *)((int)puVar13 + iVar6 + 0xf0) = in_xd0;
      *(double *)((int)puVar13 + iVar6) = in_xd0;
    }
    if (in_FPSCR_SZ == '\0') {
      uVar17 = CONCAT44(*(undefined4 *)param_3[10],*(undefined4 *)((int)puVar13 + iVar6 + 0xd4));
    }
    else {
      uVar17 = *(undefined8 *)param_3[10];
      fVar20 = (float)*(undefined8 *)((int)puVar13 + iVar6 + 0xd8);
    }
    fVar18 = (float)(*(code *)PTR_FUN_00032724)(uVar17);
    fVar21 = DAT_0003272c;
    if (in_FPSCR_SZ == '\0') {
      fVar21 = fVar20;
      fVar18 = DAT_0003272c;
    }
    uVar17 = (*(code *)PTR_FUN_00032724)(fVar18);
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[8] = (int)((ulonglong)uVar17 >> 0x20);
    }
    else {
      *(undefined8 *)param_3[8] = uVar17;
    }
    for (uVar15 = 0x28; uVar28 = (undefined4)uVar23, (uVar15 & 0xff) != 0; uVar15 = uVar15 - 1) {
      uVar15 = uVar15 & 0xff;
      iVar8 = (uVar15 - 1) * 4;
      if (in_FPSCR_SZ == '\0') {
        uVar23 = CONCAT44(*(undefined4 *)((int)puVar13 + iVar8 + iVar6),uVar28);
      }
      else {
        uVar23 = *(undefined8 *)((int)puVar13 + iVar8 + iVar6);
      }
      if (in_FPSCR_SZ == '\0') {
        *(int *)(uVar15 * 4 + param_3[7]) = (int)((ulonglong)uVar23 >> 0x20);
      }
      else {
        *(undefined8 *)(uVar15 * 4 + param_3[7]) = uVar23;
      }
    }
    if (in_FPSCR_SZ == '\0') {
      fVar21 = *(float *)((int)puVar13 + iVar6 + 0xf0);
      *(float *)param_3[7] = fVar21;
    }
    else {
      *(undefined8 *)param_3[7] = *(undefined8 *)((int)puVar13 + iVar6 + 0xf0);
    }
  }
  cVar12 = *(char *)((int)puVar13 + iVar6 + 0xec);
  if ((*(char *)((int)puVar13 + iVar6 + 0xd0) == '\x01') && (cVar12 == '\x01')) {
    if (in_FPSCR_SZ == '\0') {
      fVar18 = **(float **)(*(int *)((int)puVar13 + iVar6 + 0xa8) + 0x28);
    }
    puVar5 = *(undefined8 **)(*(int *)((int)puVar13 + iVar6 + 0xa8) + 0x20);
    if (in_FPSCR_SZ == '\0') {
      uVar23 = CONCAT44(*(undefined4 *)puVar5,fVar18);
    }
    else {
      uVar23 = *puVar5;
      fVar21 = _DAT_00032918;
    }
    cVar4 = (*(code *)PTR_FUN_00032910)(uVar23,CONCAT44(DAT_00032914,fVar21));
    if (cVar4 != '\0') {
      **(undefined1 **)(*(int *)((int)puVar13 + iVar6 + 0xa8) + 0x34) = 1;
      goto LAB_0003280c;
    }
  }
  if (cVar12 == '\0') {
    **(undefined1 **)(*(int *)((int)puVar13 + iVar6 + 0xa8) + 0x34) = 0;
  }
LAB_0003280c:
  iVar8 = *(int *)((int)puVar13 + iVar6 + 0xa8);
  if (in_FPSCR_SZ == '\0') {
    uVar23 = CONCAT44(*(undefined4 *)*(undefined8 **)(iVar8 + 8),uVar28);
  }
  else {
    uVar23 = **(undefined8 **)(iVar8 + 8);
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)*(undefined8 **)(iVar8 + 0x2c) = (int)((ulonglong)uVar23 >> 0x20);
  }
  else {
    **(undefined8 **)(iVar8 + 0x2c) = uVar23;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar23 = CONCAT44(*(undefined4 *)*(undefined8 **)(iVar8 + 0x20),(int)uVar23);
  }
  else {
    uVar23 = **(undefined8 **)(iVar8 + 0x20);
  }
  if (in_FPSCR_SZ == '\0') {
    *(int *)*(undefined8 **)(iVar8 + 0x30) = (int)((ulonglong)uVar23 >> 0x20);
  }
  else {
    **(undefined8 **)(iVar8 + 0x30) = uVar23;
  }
  **(undefined1 **)(iVar8 + 0x38) = *(undefined1 *)((int)puVar13 + iVar6 + 0xe4);
  **(char **)(iVar8 + 0x3c) = cVar12;
  return;
}


