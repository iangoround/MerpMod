/* SBR_POLF_HOOKED @ 00036048 */

void SBR_POLF_HOOKED(double param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined1 uVar3;
  undefined *puVar4;
  undefined8 *puVar5;
  float fVar6;
  float fVar7;
  uint in_fr1;
  undefined8 uVar8;
  double dVar9;
  undefined4 uVar12;
  longlong lVar10;
  undefined8 uVar11;
  double dVar13;
  double dVar14;
  undefined8 in_dr12;
  undefined4 uVar16;
  double dVar15;
  ulonglong in_dr14;
  uint uVar17;
  double in_xd4;
  double in_xd6;
  undefined8 in_xd12;
  longlong in_xd14;
  undefined4 in_GBR;
  int iVar18;
  bool bVar19;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_2c [16];
  undefined8 uStack_1c;
  undefined8 uStack_14;
  
  uVar17 = (uint)in_dr14;
  if (in_FPSCR_SZ == '\0') {
    uStack_14 = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar5 = &uStack_1c;
    uStack_1c = CONCAT44(uVar17,(int)(in_dr14 >> 0x20));
  }
  else {
    puVar5 = (undefined8 *)auStack_2c;
    uStack_14 = in_dr12;
    uStack_1c = in_xd12;
  }
  *(undefined4 *)((int)puVar5 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    *(undefined4 *)((int)puVar5 + -0x30) = *(undefined4 *)DAT_00036268;
    param_1 = (double)(ulonglong)*(uint *)DAT_0003626c;
    *(uint *)((int)puVar5 + -0x2c) = *(uint *)DAT_0003626c;
    uVar16 = *DAT_00036270;
    uVar17 = *DAT_00036278;
    in_dr14 = (ulonglong)uVar17;
    dVar14 = (double)CONCAT44(*(undefined4 *)DAT_0003627c,param_2);
    *(undefined4 *)((int)puVar5 + -0x28) = *(undefined4 *)DAT_0003627c;
    dVar15 = (double)CONCAT44(*(undefined4 *)DAT_00036280,uVar16);
  }
  else {
    *(undefined8 *)((int)puVar5 + -0x30) = *DAT_00036268;
    in_xd6 = *DAT_0003626c;
    *(double *)((int)puVar5 + -0x2c) = in_xd6;
    in_xd14 = *(longlong *)DAT_00036278;
    dVar14 = *DAT_0003627c;
    *(double *)((int)puVar5 + -0x28) = dVar14;
    dVar15 = *DAT_00036280;
  }
  iVar18 = DAT_00036264;
  if (*(ushort *)(DAT_00036264 + 0x36) < *(ushort *)(DAT_00036264 + 0x38)) {
    if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)(ulonglong)in_fr1;
      dVar13 = (double)(in_dr14 & 0xffffffff);
    }
    else {
      dVar9 = in_xd4;
      dVar13 = in_xd4;
    }
    *(undefined **)((int)puVar5 + -0x24) = PTR_SBR_PULL2D_FLOAT_00036284;
  }
  else {
    *(undefined **)((int)puVar5 + -0x24) = PTR_SBR_PULL2D_FLOAT_00036284;
    dVar13 = (double)(*(code *)PTR_SBR_PULL2D_FLOAT_00036284)(PTR_DAT_00036288);
    if (in_FPSCR_SZ == '\0') {
      dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),uVar17);
    }
    dVar9 = (double)(*(code *)PTR_SBR_PULL2D_FLOAT_00036284)(PTR_DAT_0003628c);
  }
  iVar2 = DAT_00036260;
  uVar16 = SUB84(param_1,0);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(DAT_00036260 + -0x58) = (int)((ulonglong)dVar13 >> 0x20);
    *(int *)(iVar2 + -0x54) = (int)((ulonglong)dVar9 >> 0x20);
  }
  else {
    *(double *)(DAT_00036260 + -0x58) = dVar13;
    *(double *)(iVar2 + -0x54) = dVar9;
  }
  if (*(ushort *)(iVar18 + 0x38) <= *(ushort *)(iVar18 + 0x36)) {
    if (*PTR_DAT_00036290 == '\0') {
      if (*PTR_DAT_00036294 == 'Z') {
        uVar8 = (**(code **)((int)puVar5 + -0x24))(PTR_DAT_000362a4);
        if (in_FPSCR_SZ == '\0') {
          *(int *)((int)puVar5 + -0x1c) = (int)((ulonglong)uVar8 >> 0x20);
          dVar14 = (double)CONCAT44(*(undefined4 *)
                                     PTR_Primary_Open_Loop_Fuel_Map_Switch_IAM_000362a8,
                                    SUB84(dVar14,0));
        }
        else {
          *(undefined8 *)((int)puVar5 + -0x1c) = uVar8;
          dVar14 = *(double *)PTR_Primary_Open_Loop_Fuel_Map_Switch_IAM_000362a8;
        }
        if (in_FPSCR_PR == '\0') {
          bVar19 = SUB84(dVar15,0) < (float)((ulonglong)dVar14 >> 0x20);
        }
        else {
          bVar19 = dVar15 < dVar14;
        }
        puVar4 = PTR_DAT_000362ac;
        if (!bVar19) {
          puVar4 = HOOKTABLE_Table_Primary_Open_Loop_Fueling_KCA_Alternate_Mode;
        }
        if (in_FPSCR_SZ == '\0') {
          param_1 = (double)(ulonglong)*(uint *)((int)puVar5 + -0x2c);
          dVar13 = (double)CONCAT44(*(uint *)((int)puVar5 + -0x2c),
                                    *(undefined4 *)((int)puVar5 + -0x30));
          dVar15 = in_xd4;
        }
        else {
          dVar15 = *(double *)((int)puVar5 + -0x30);
          dVar13 = *(double *)((int)puVar5 + -0x2c);
        }
        dVar9 = (double)(*(code *)hPull3DPolf)(puVar4);
        if (in_FPSCR_SZ == '\0') {
          dVar14 = (double)CONCAT44(*(undefined4 *)((int)puVar5 + -0x1c),SUB84(dVar14,0));
        }
        else {
          dVar14 = *(double *)((int)puVar5 + -0x1c);
        }
        if (in_FPSCR_PR == '\0') {
          in_xd4 = (double)CONCAT44((float)((ulonglong)dVar9 >> 0x20) +
                                    (float)((ulonglong)dVar14 >> 0x20),SUB84(dVar9,0));
        }
        else {
          in_xd4 = dVar9 + dVar14;
        }
        if (in_FPSCR_SZ == '\0') {
          dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),
                                    (int)((ulonglong)in_xd4 >> 0x20));
          in_xd4 = dVar15;
        }
      }
      else {
        if (in_FPSCR_SZ != '\0') {
          in_xd4 = *(double *)((int)puVar5 + -0x30);
        }
        uVar8 = (*(code *)hPull3DPolf)(HOOKTABLE_Table_Primary_Open_Loop_Fueling_KCA_Alternate_Mode)
        ;
        if (in_FPSCR_SZ == '\0') {
          *(int *)((int)puVar5 + -0x20) = (int)((ulonglong)uVar8 >> 0x20);
          dVar13 = (double)CONCAT44(*(undefined4 *)((int)puVar5 + -0x2c),
                                    *(undefined4 *)((int)puVar5 + -0x30));
        }
        else {
          *(undefined8 *)((int)puVar5 + -0x20) = uVar8;
          in_xd4 = *(double *)((int)puVar5 + -0x30);
          dVar13 = *(double *)((int)puVar5 + -0x2c);
        }
        uVar8 = (*(code *)hPull3DPolf)(PTR_PTR_000362a0);
        if (in_FPSCR_SZ == '\0') {
          *(int *)(iVar2 + -0xc) = (int)((ulonglong)uVar8 >> 0x20);
        }
        else {
          *(undefined8 *)(iVar2 + -0xc) = uVar8;
        }
        param_1 = 5.26354424712089e-315;
        if (in_FPSCR_SZ == '\0') {
          in_xd6 = (double)CONCAT44(0x3f800000,(int)uVar8);
        }
        if (in_FPSCR_PR == '\0') {
          fVar6 = (float)((ulonglong)in_xd6 >> 0x20) - SUB84(dVar15,0);
        }
        else {
          fVar6 = (float)((ulonglong)(in_xd6 - dVar15) >> 0x20);
        }
        if (in_FPSCR_SZ == '\0') {
          dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),
                                    *(undefined4 *)((int)puVar5 + -0x20));
          dVar14 = (double)(ulonglong)*(uint *)(iVar2 + -0xc);
        }
        else {
          in_xd4 = *(double *)((int)puVar5 + -0x20);
        }
        if (in_FPSCR_PR == '\0') {
          dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),
                                    fVar6 * SUB84(dVar14,0) + SUB84(dVar13,0));
        }
      }
    }
    else {
      uVar8 = (**(code **)((int)puVar5 + -0x24))(PTR_DAT_000362a4);
      if (in_FPSCR_SZ == '\0') {
        *(int *)((int)puVar5 + -0x18) = (int)((ulonglong)uVar8 >> 0x20);
        dVar14 = (double)CONCAT44(*(undefined4 *)PTR_Primary_Open_Loop_Fuel_Map_Switch_IAM_000362a8,
                                  SUB84(dVar14,0));
      }
      else {
        *(undefined8 *)((int)puVar5 + -0x18) = uVar8;
        dVar14 = *(double *)PTR_Primary_Open_Loop_Fuel_Map_Switch_IAM_000362a8;
      }
      if (in_FPSCR_PR == '\0') {
        bVar19 = SUB84(dVar15,0) < (float)((ulonglong)dVar14 >> 0x20);
      }
      else {
        bVar19 = dVar15 < dVar14;
      }
      if (bVar19) {
        if (in_FPSCR_SZ != '\0') {
          in_xd4 = *(double *)((int)puVar5 + -0x30);
        }
        uVar8 = (*(code *)hPull3DPolf)(PTR_DAT_000362b8);
        uVar12 = SUB84(dVar14,0);
        if (in_FPSCR_SZ == '\0') {
          *(int *)((int)puVar5 + -0x14) = (int)((ulonglong)uVar8 >> 0x20);
        }
        else {
          *(undefined8 *)((int)puVar5 + -0x14) = uVar8;
        }
        puVar4 = HOOKTABLE_Table_Primary_Open_Loop_Fueling_KCA_Additive_B_Low;
      }
      else {
        if (in_FPSCR_SZ != '\0') {
          in_xd4 = *(double *)((int)puVar5 + -0x30);
        }
        uVar8 = (*(code *)hPull3DPolf)(HOOKTABLE_Table_Primary_Open_Loop_Fueling_KCA_Additive_B_Low)
        ;
        uVar12 = SUB84(dVar14,0);
        puVar4 = HOOKTABLE_Table_Primary_Open_Loop_Fueling_KCA_Additive_B_High;
        if (in_FPSCR_SZ == '\0') {
          *(int *)((int)puVar5 + -0x14) = (int)((ulonglong)uVar8 >> 0x20);
        }
        else {
          *(undefined8 *)((int)puVar5 + -0x14) = uVar8;
        }
      }
      if (in_FPSCR_SZ == '\0') {
        dVar13 = (double)CONCAT44(*(undefined4 *)((int)puVar5 + -0x2c),
                                  *(undefined4 *)((int)puVar5 + -0x30));
      }
      else {
        in_xd4 = *(double *)((int)puVar5 + -0x30);
        dVar13 = *(double *)((int)puVar5 + -0x2c);
      }
      dVar15 = (double)(*(code *)hPull3DPolf)(puVar4);
      if (in_FPSCR_SZ == '\0') {
        dVar14 = (double)CONCAT44((int)((ulonglong)dVar15 >> 0x20),uVar12);
      }
      else {
        dVar14 = dVar15;
      }
      if (in_FPSCR_SZ == '\0') {
        param_1 = (double)CONCAT44(*(undefined4 *)((int)puVar5 + -0x28),uVar16);
      }
      else {
        param_1 = *(double *)((int)puVar5 + -0x28);
      }
      fVar6 = (float)((ulonglong)param_1 >> 0x20);
      if (in_FPSCR_PR == '\0') {
        fVar7 = 1.0 - fVar6;
      }
      else {
        fVar7 = (float)((ulonglong)((double)CONCAT44(0x3f800000,SUB84(dVar15,0)) - param_1) >> 0x20)
        ;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),
                                  *(undefined4 *)((int)puVar5 + -0x18));
        param_1 = (double)CONCAT44(fVar6,*(undefined4 *)((int)puVar5 + -0x14));
      }
      else {
        in_xd4 = *(double *)((int)puVar5 + -0x18);
      }
      if (in_FPSCR_PR == '\0') {
        dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),
                                  fVar7 * SUB84(param_1,0) + SUB84(dVar13,0));
      }
      if (in_FPSCR_SZ == '\0') {
        dVar15 = (double)((ulonglong)param_1 & 0xffffffff00000000);
      }
      else {
        dVar15 = param_1;
      }
      if (in_FPSCR_PR == '\0') {
        dVar13 = (double)CONCAT44((int)((ulonglong)dVar13 >> 0x20),
                                  (float)((ulonglong)dVar15 >> 0x20) *
                                  (float)((ulonglong)dVar14 >> 0x20) + SUB84(dVar13,0));
      }
    }
    uVar16 = SUB84(param_1,0);
    if (in_FPSCR_SZ == '\0') {
      dVar14 = (double)CONCAT44(*(undefined4 *)
                                 PTR_Minimum_Active_Primary_Open_Loop_Enrichment_000362bc,
                                SUB84(dVar14,0));
    }
    else {
      dVar14 = *(double *)PTR_Minimum_Active_Primary_Open_Loop_Enrichment_000362bc;
    }
    if (in_FPSCR_PR == '\0') {
      bVar19 = SUB84(dVar13,0) < (float)((ulonglong)dVar14 >> 0x20);
    }
    else {
      bVar19 = dVar13 < dVar14;
    }
    if (!bVar19) goto LAB_00036198;
  }
  dVar13 = 0.0;
LAB_00036198:
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar2 + -0x5c) = SUB84(dVar13,0);
  }
  else {
    *(double *)(iVar2 + -0x5c) = in_xd4;
  }
  uVar12 = (*(code *)PTR_FUN_000362c0)(*(undefined8 *)(iVar2 + -0x5c));
  if (in_FPSCR_SZ == '\0') {
    uVar12 = *(undefined4 *)(iVar2 + -0x54);
  }
  lVar10 = (*(code *)PTR_FUN_000362c0)(uVar12);
  uVar17 = (uint)((ulonglong)lVar10 >> 0x20);
  if (in_FPSCR_SZ == '\0') {
    dVar15 = (double)CONCAT44(DAT_000362c8,uVar16);
    lVar10 = (ulonglong)uVar17 << 0x20;
    dVar13 = (double)CONCAT44(DAT_000362c8,uVar17);
  }
  else {
    dVar15 = (double)CONCAT44(DAT_000362c8,PTR_DAT_000362cc);
    dVar13 = dVar15;
    in_xd14 = lVar10;
  }
  uVar3 = (*(code *)PTR_FUN_000362c4)(lVar10,dVar15);
  *(undefined1 *)((int)puVar5 + -0x10) = uVar3;
  cVar1 = *(char *)(iVar18 + 0x3a);
  dVar9 = dVar13;
  if (in_FPSCR_SZ == '\0') {
    dVar9 = (double)((ulonglong)dVar15 & 0xffffffff);
  }
  uVar8 = *(undefined8 *)(iVar2 + -100);
  uVar3 = (*(code *)PTR_FUN_000362c4)(uVar8,dVar9);
  *(undefined1 *)((int)puVar5 + -0xc) = uVar3;
  if (in_FPSCR_SZ == '\0') {
    uVar8 = CONCAT44(*(undefined4 *)((int)puVar5 + -0x30),(int)uVar8);
  }
  else {
    uVar8 = *(undefined8 *)((int)puVar5 + -0x30);
  }
  uVar11 = (**(code **)((int)puVar5 + -0x24))(uVar8,PTR_DAT_000362cc);
  if (in_FPSCR_SZ == '\0') {
    *(int *)(iVar2 + -0x10) = (int)((ulonglong)uVar11 >> 0x20);
  }
  else {
    *(undefined8 *)(iVar2 + -0x10) = uVar11;
  }
  if (cVar1 == '\x01') {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(iVar2 + -100) = *(undefined4 *)(iVar2 + -0x38);
    }
    else {
      *(undefined8 *)(iVar2 + -100) = *(undefined8 *)(iVar2 + -0x38);
    }
  }
  else if (cVar1 == '\x02') {
    if (in_FPSCR_SZ == '\0') {
      fVar6 = *(float *)(iVar2 + -0x5c);
      uVar8 = CONCAT44(*(undefined4 *)(iVar2 + -0x34),*(undefined4 *)(iVar2 + -0x50));
    }
    else {
      uVar8 = *(undefined8 *)(iVar2 + -0x34);
      fVar6 = (float)((ulonglong)*(undefined8 *)(iVar2 + -0x5c) >> 0x20);
    }
    if (in_FPSCR_PR == '\0') {
      uVar8 = CONCAT44(fVar6 * (float)uVar8 + (float)((ulonglong)uVar8 >> 0x20),(float)uVar8);
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)(iVar2 + -100) = (int)((ulonglong)uVar8 >> 0x20);
    }
    else {
      *(undefined8 *)(iVar2 + -100) = uVar8;
    }
  }
  else {
    uVar16 = (undefined4)((ulonglong)dVar14 >> 0x20);
    if (((*(char *)((int)puVar5 + -0x10) == '\0') ||
        (cVar1 = *(char *)(iVar18 + 0x66), *(int *)((int)puVar5 + -8) = (int)cVar1, cVar1 != 0)) &&
       (*(char *)((int)puVar5 + -0xc) == '\0')) {
      if (in_FPSCR_SZ == '\0') {
        dVar14 = (double)CONCAT44(uVar16,*(undefined4 *)(iVar2 + -0x50));
      }
      if (in_FPSCR_PR == '\0') {
        fVar6 = SUB84(dVar13,0) * SUB84(dVar14,0);
      }
      else {
        fVar6 = SUB84(dVar13 * dVar14,0);
      }
      if (in_FPSCR_SZ == '\0') {
        *(float *)(iVar2 + -0x60) = fVar6;
        *(undefined4 *)(iVar2 + -100) = *(undefined4 *)(iVar2 + -0x60);
      }
      else {
        *(longlong *)(iVar2 + -0x60) = in_xd14;
        *(undefined8 *)(iVar2 + -100) = *(undefined8 *)(iVar2 + -0x60);
      }
    }
    else {
      if (in_FPSCR_SZ == '\0') {
        dVar14 = (double)CONCAT44(uVar16,*(undefined4 *)(iVar2 + -0x50));
      }
      if (in_FPSCR_PR == '\0') {
        fVar6 = SUB84(dVar13,0) * SUB84(dVar14,0);
      }
      else {
        fVar6 = SUB84(dVar13 * dVar14,0);
      }
      if (in_FPSCR_SZ == '\0') {
        *(float *)(iVar2 + -0x60) = fVar6;
        dVar15 = (double)CONCAT44(*(undefined4 *)(iVar2 + -100),(int)uVar8);
        dVar14 = (double)CONCAT44(*(undefined4 *)(iVar2 + -0x10),SUB84(dVar14,0));
      }
      else {
        *(longlong *)(iVar2 + -0x60) = in_xd14;
        dVar15 = *(double *)(iVar2 + -100);
        dVar14 = *(double *)(iVar2 + -0x10);
      }
      if (in_FPSCR_PR == '\0') {
        dVar15 = (double)CONCAT44((float)((ulonglong)dVar15 >> 0x20) +
                                  (float)((ulonglong)dVar14 >> 0x20),SUB84(dVar15,0));
      }
      else {
        dVar15 = dVar15 + dVar14;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar15 = (double)CONCAT44((int)((ulonglong)dVar15 >> 0x20),*(undefined4 *)(iVar2 + -0x60));
      }
      uVar8 = (*(code *)PTR_FUN_000362d0)(dVar15);
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar2 + -100) = (int)((ulonglong)uVar8 >> 0x20);
      }
      else {
        *(undefined8 *)(iVar2 + -100) = uVar8;
      }
    }
  }
  *(undefined1 *)(iVar18 + 0x66) = *(undefined1 *)((int)puVar5 + -0x10);
  return;
}


