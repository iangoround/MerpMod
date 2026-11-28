/* FUN_00036416 @ 00036416 */

void FUN_00036416(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  char cVar2;
  char cVar3;
  ushort uVar4;
  char cVar7;
  undefined2 uVar6;
  uint uVar5;
  byte bVar8;
  undefined1 uVar9;
  undefined8 *puVar10;
  double dVar11;
  double dVar12;
  undefined8 in_dr12;
  undefined4 uVar14;
  double dVar13;
  float fVar15;
  undefined4 uVar16;
  float fVar17;
  undefined8 in_dr14;
  double dVar18;
  undefined8 in_xd12;
  undefined4 in_GBR;
  int iVar19;
  bool bVar20;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 local_30 [16];
  undefined8 uStack_20;
  undefined8 uStack_18;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_18 = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar10 = &uStack_20;
    uStack_20 = CONCAT44((int)in_dr14,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar10 = (undefined8 *)local_30;
    uStack_18 = in_dr12;
    uStack_20 = in_xd12;
  }
  *(undefined4 *)((int)puVar10 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    uVar16 = *(undefined4 *)DAT_00036534;
    uVar14 = *DAT_00036538;
    *(undefined4 *)((int)puVar10 + -0x30) = *(undefined4 *)DAT_0003653c;
    dVar18 = (double)CONCAT44(uVar16,*DAT_00036540);
    dVar13 = (double)CONCAT44(*(undefined4 *)DAT_00036544,uVar14);
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_00036548,param_2);
    *(undefined4 *)((int)puVar10 + -0x2c) = *(undefined4 *)DAT_00036548;
  }
  else {
    dVar18 = *DAT_00036534;
    *(undefined8 *)((int)puVar10 + -0x30) = *DAT_0003653c;
    dVar13 = *DAT_00036544;
    dVar12 = *DAT_00036548;
    *(double *)((int)puVar10 + -0x2c) = dVar12;
  }
  iVar19 = DAT_00036530;
  cVar7 = (*(code *)PTR_FUN_0003654c)();
  cVar1 = *DAT_00036550;
  cVar2 = *DAT_00036554;
  cVar3 = *DAT_00036560;
  uVar14 = (undefined4)((ulonglong)dVar12 >> 0x20);
  if (cVar7 == '\x01') {
    if (cVar2 == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)
                                          PTR_CL_Delay_Maximum_Engine_Speed_Per_Gear_00036564);
        dVar11 = (double)CONCAT44(*(undefined4 *)DAT_00036568,param_1);
      }
      else {
        dVar11 = *DAT_00036568;
      }
    }
    else if (cVar2 == '\x02') {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_0003656c);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036570,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00036570;
      }
    }
    else if (cVar2 == '\x03') {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_00036574);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036578,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00036578;
      }
    }
    else if (cVar2 == '\x04') {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_0003657c);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036580,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00036580;
      }
    }
    else if (cVar2 == '\x05') {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_00036584);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036588,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00036588;
      }
    }
    else {
LAB_000365b4:
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)
                                          PTR_CL_Delay_Maximum_Engine_Speed_Neutral_00036794);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036798,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00036798;
      }
    }
  }
  else {
    bVar8 = *DAT_00036558;
    if (*DAT_0003655c <= *DAT_00036558) {
      bVar8 = *DAT_0003655c;
    }
    if (bVar8 == 1) {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_0003658c);
        dVar11 = (double)CONCAT44(*(undefined4 *)DAT_00036590,param_1);
      }
      else {
        dVar11 = *DAT_00036590;
      }
    }
    else if (bVar8 == 2) {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_00036594);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00036598,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00036598;
      }
    }
    else if (bVar8 == 3) {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_0003659c);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000365a0,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_000365a0;
      }
    }
    else if (bVar8 == 4) {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_000365a4);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000365a8,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_000365a8;
      }
    }
    else {
      if (bVar8 != 5) goto LAB_000365b4;
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(uVar14,*(undefined4 *)PTR_DAT_000365ac);
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000365b0,param_1);
      }
      else {
        dVar11 = *(double *)PTR_DAT_000365b0;
      }
    }
  }
  fVar17 = (float)((ulonglong)dVar18 >> 0x20);
  if (in_FPSCR_PR == '\0') {
    bVar20 = fVar17 < (float)((ulonglong)dVar11 >> 0x20);
  }
  else {
    bVar20 = dVar18 < dVar11;
  }
  if (bVar20) {
    if (in_FPSCR_PR == '\0') {
      bVar20 = fVar17 < SUB84(dVar12,0);
    }
    else {
      bVar20 = dVar18 < dVar12;
    }
    if (bVar20) {
      *(undefined1 *)(iVar19 + 0x5c) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x5c) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_0003679c,SUB84(dVar12,0));
  }
  else {
    dVar12 = *DAT_0003679c;
  }
  fVar15 = SUB84(dVar13,0);
  if (in_FPSCR_PR == '\0') {
    bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar20 = dVar13 < dVar12;
  }
  if (bVar20) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367a0,SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_DAT_000367a0;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
    }
    else {
      bVar20 = dVar13 < dVar12;
    }
    if (bVar20) {
      *(undefined1 *)(iVar19 + 0x5d) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x5d) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_000367a4,SUB84(dVar12,0));
  }
  else {
    dVar12 = *DAT_000367a4;
  }
  if (in_FPSCR_PR == '\0') {
    bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar20 = dVar13 < dVar12;
  }
  if (bVar20) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367a8,SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_DAT_000367a8;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
    }
    else {
      bVar20 = dVar13 < dVar12;
    }
    if (bVar20) {
      *(undefined1 *)(iVar19 + 0x5e) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x5e) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_000367ac,SUB84(dVar12,0));
  }
  else {
    dVar12 = *DAT_000367ac;
  }
  if (in_FPSCR_PR == '\0') {
    bVar20 = SUB84(dVar18,0) < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar20 = dVar18 < dVar12;
  }
  if (bVar20) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_CL_Delay_Maximum_Vehicle_Speed_000367b0,
                                SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_CL_Delay_Maximum_Vehicle_Speed_000367b0;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = SUB84(dVar18,0) < (float)((ulonglong)dVar12 >> 0x20);
    }
    else {
      bVar20 = dVar18 < dVar12;
    }
    if (bVar20) {
      *(undefined1 *)(iVar19 + 0x60) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x60) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367b4,SUB84(dVar12,0));
  }
  else {
    dVar12 = *(double *)PTR_DAT_000367b4;
  }
  fVar15 = (float)((ulonglong)dVar13 >> 0x20);
  if (in_FPSCR_PR == '\0') {
    bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar20 = dVar13 < dVar12;
  }
  if (bVar20) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367b8,SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_DAT_000367b8;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
    }
    else {
      bVar20 = dVar13 < dVar12;
    }
    if (bVar20) {
      *(undefined1 *)(iVar19 + 0x61) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x61) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar11 = (double)CONCAT44(*(undefined4 *)((int)puVar10 + -0x2c),SUB84(dVar11,0));
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_000367bc,SUB84(dVar12,0));
  }
  else {
    dVar11 = *(double *)((int)puVar10 + -0x2c);
    dVar12 = *DAT_000367bc;
  }
  fVar15 = (float)((ulonglong)dVar11 >> 0x20);
  if (in_FPSCR_PR == '\0') {
    bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar20 = dVar11 < dVar12;
  }
  if (bVar20) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_CL_Delay_Maximum_Engine_Load_000367c0,
                                SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_CL_Delay_Maximum_Engine_Load_000367c0;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = fVar15 < (float)((ulonglong)dVar12 >> 0x20);
    }
    else {
      bVar20 = dVar11 < dVar12;
    }
    if (bVar20) {
      *(undefined1 *)(iVar19 + 0x62) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x62) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367c4,SUB84(dVar12,0));
  }
  else {
    dVar12 = *(double *)PTR_DAT_000367c4;
  }
  if (in_FPSCR_PR == '\0') {
    bVar20 = fVar17 < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar20 = dVar18 < dVar12;
  }
  if (bVar20) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367c8,SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_DAT_000367c8;
    }
  }
  else if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_000367cc,SUB84(dVar12,0));
  }
  else {
    dVar12 = *(double *)PTR_DAT_000367cc;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44((int)((ulonglong)dVar12 >> 0x20),*(undefined4 *)(DAT_000367d0 + -0x60)
                             );
  }
  fVar17 = (float)((ulonglong)dVar12 >> 0x20);
  if (in_FPSCR_PR == '\0' && SUB84(dVar12,0) < fVar17) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(fVar17,*(undefined4 *)PTR_DAT_000367d4);
    }
    if (in_FPSCR_PR == '\0') {
      dVar12 = (double)CONCAT44((float)((ulonglong)dVar12 >> 0x20) - SUB84(dVar12,0),SUB84(dVar12,0)
                               );
    }
    else {
      dVar12 = dVar12 - dVar12;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44((int)((ulonglong)dVar12 >> 0x20),
                                *(undefined4 *)(DAT_000367d0 + -0x60));
    }
    if (in_FPSCR_PR == '\0' && SUB84(dVar12,0) < (float)((ulonglong)dVar12 >> 0x20)) {
      *(undefined1 *)(iVar19 + 0x58) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x58) = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)(DAT_000367d0 + -0x5c),*(undefined4 *)PTR_DAT_000367d8)
    ;
  }
  else {
    dVar12 = *(double *)(DAT_000367d0 + -0x5c);
  }
  if (in_FPSCR_PR == '\0' && (float)((ulonglong)dVar12 >> 0x20) < SUB84(dVar12,0)) {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)DAT_000367dc,*(undefined4 *)(DAT_000367d0 + -0x5c));
    }
    else {
      dVar12 = *DAT_000367dc;
    }
    if (in_FPSCR_PR == '\0' && SUB84(dVar12,0) < (float)((ulonglong)dVar12 >> 0x20)) {
      *(undefined1 *)(iVar19 + 0x59) = 0;
    }
  }
  else {
    *(undefined1 *)(iVar19 + 0x59) = 1;
  }
  uVar6 = 0;
  if (*(char *)(iVar19 + 0x62) == '\x01') {
    uVar6 = (*(code *)PTR_FUN_000367e0)(*(undefined2 *)(iVar19 + 0x4a),1);
  }
  *(undefined2 *)(iVar19 + 0x4a) = uVar6;
  uVar6 = 0;
  if (*(char *)(iVar19 + 0x58) == '\x01') {
    uVar6 = (*(code *)PTR_FUN_000367e0)(*(undefined2 *)(iVar19 + 0x4c),1);
  }
  *(undefined2 *)(iVar19 + 0x4c) = uVar6;
  uVar9 = 0;
  if (cVar7 == '\0') {
    if (*(char *)(iVar19 + 0x61) == '\0') {
      uVar5 = (uint)*(char *)(iVar19 + 0x5d);
      *(uint *)((int)puVar10 + -0x28) = uVar5;
    }
    else {
      uVar5 = (uint)*(char *)(iVar19 + 0x5e);
      *(uint *)((int)puVar10 + -0x24) = uVar5;
    }
    if ((uVar5 & 0xff) != 1) goto LAB_000366fe;
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_CL_Delay_Maximum_Throttle_000367e4,
                                SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_CL_Delay_Maximum_Throttle_000367e4;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = (float)((ulonglong)dVar12 >> 0x20) < SUB84(dVar13,0);
    }
    else {
      bVar20 = dVar12 < dVar13;
    }
    if (!bVar20) goto LAB_000366fe;
  }
  uVar9 = 1;
LAB_000366fe:
  *(undefined1 *)(iVar19 + 0x5f) = uVar9;
  if (*(char *)(iVar19 + 0x5f) == '\x01') {
    *(undefined2 *)(iVar19 + 0x20) = 0;
    uVar9 = 1;
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar11 = (double)CONCAT44((int)((ulonglong)dVar11 >> 0x20),
                                *(undefined4 *)((int)puVar10 + -0x30));
      dVar12 = (double)CONCAT44(*(undefined4 *)PTR_CL_Delay_Minimum_ECT_000367e8,SUB84(dVar12,0));
    }
    else {
      dVar12 = *(double *)PTR_CL_Delay_Minimum_ECT_000367e8;
    }
    if (in_FPSCR_PR == '\0') {
      bVar20 = SUB84(dVar11,0) < (float)((ulonglong)dVar12 >> 0x20);
    }
    else {
      bVar20 = dVar11 < dVar12;
    }
    if ((((((bVar20) ||
           (cVar2 = *(char *)(iVar19 + 0x5c), *(int *)((int)puVar10 + -0x20) = (int)cVar2,
           cVar2 == '\x01')) ||
          (cVar2 = *(char *)(iVar19 + 0x60), *(int *)((int)puVar10 + -0x1c) = (int)cVar2,
          cVar2 == '\x01')) ||
         ((cVar2 = *(char *)(iVar19 + 0x62), *(int *)((int)puVar10 + -0x18) = (int)cVar2,
          cVar2 == '\x01' &&
          (uVar4 = *(ushort *)(iVar19 + 0x4a), *(int *)((int)puVar10 + -0x14) = (int)(short)uVar4,
          *(ushort *)PTR_CL_Delay_Engine_Load_Counter_Threshold_000367ec <= uVar4)))) ||
        ((cVar2 = *(char *)(iVar19 + 0x58), *(int *)((int)puVar10 + -0x10) = (int)cVar2,
         cVar2 == '\x01' &&
         (uVar4 = *(ushort *)(iVar19 + 0x4c), *(int *)((int)puVar10 + -0xc) = (int)(short)uVar4,
         *(ushort *)PTR_DAT_000367f0 <= uVar4)))) ||
       (cVar2 = *(char *)(iVar19 + 0x59), *(int *)((int)puVar10 + -8) = (int)cVar2, cVar2 == '\x01')
       ) {
      uVar6 = 0;
    }
    else if ((cVar3 == '\x03') &&
            (*(short *)PTR_CL_to_OL_DelaySwitch_SIDRIVE_Intelligent_000367f4 != 0)) {
      uVar6 = *(undefined2 *)PTR_CL_to_OL_DelaySwitch_SIDRIVE_Intelligent_000367f4;
    }
    else if (cVar7 == '\x01') {
      uVar6 = *(undefined2 *)PTR_CL_to_OL_Delay__000367f8;
    }
    else if (cVar1 == '\0') {
      uVar6 = *(undefined2 *)PTR_DAT_000367fc;
    }
    else {
      uVar6 = *(undefined2 *)PTR_DAT_000369ec;
    }
    *(undefined2 *)(iVar19 + 0x20) = uVar6;
    uVar9 = 0;
  }
  *(undefined1 *)(iVar19 + 0x23) = uVar9;
  return;
}


