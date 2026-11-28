/* FUN_00032088 @ 00032088 */

/* WARNING: Removing unreachable block (ram,0x00032112) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00032088(undefined4 param_1,double param_2,double param_3,undefined4 *param_4,int param_5,
                 int param_6)

{
  char cVar2;
  uint uVar1;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined8 *puVar8;
  undefined4 uVar9;
  undefined4 in_fr3;
  double dVar10;
  float fVar11;
  double dVar12;
  undefined8 uVar13;
  float fVar15;
  undefined8 uVar14;
  undefined8 in_dr12;
  double dVar16;
  ulonglong in_dr14;
  double in_xd8;
  double in_xd12;
  double in_xd14;
  int iVar17;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 auStack_40 [16];
  undefined8 uStack_30;
  undefined8 uStack_28;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_28 = CONCAT44((int)in_dr12,(int)((ulonglong)in_dr12 >> 0x20));
    puVar8 = &uStack_30;
    uStack_30 = (double)CONCAT44((int)in_dr14,(int)(in_dr14 >> 0x20));
  }
  else {
    puVar8 = (undefined8 *)auStack_40;
    uStack_28 = in_dr12;
    uStack_30 = in_xd12;
  }
  if (in_FPSCR_SZ == '\0') {
    in_dr14 = (ulonglong)*(uint *)*(double **)(param_6 + 8);
  }
  else {
    in_xd14 = **(double **)(param_6 + 8);
  }
  if (in_FPSCR_SZ == '\0') {
    dVar16 = (double)CONCAT44(*(undefined4 *)*(double **)(param_6 + 0xc),(int)in_dr12);
  }
  else {
    dVar16 = **(double **)(param_6 + 0xc);
  }
  if (in_FPSCR_SZ == '\0') {
    fVar11 = *(float *)*(double **)(param_5 + 0x14);
    dVar12 = (double)CONCAT44(fVar11,param_1);
    *(float *)((int)puVar8 + -0x14) = fVar11;
  }
  else {
    dVar12 = **(double **)(param_5 + 0x14);
    fVar11 = (float)((ulonglong)dVar12 >> 0x20);
    *(double *)((int)puVar8 + -0x14) = dVar12;
  }
  if (in_FPSCR_SZ == '\0') {
    fVar15 = **(float **)(param_5 + 0x18);
    param_2 = (double)CONCAT44((int)((ulonglong)param_2 >> 0x20),fVar15);
    *(float *)((int)puVar8 + -0x10) = fVar15;
  }
  else {
    fVar15 = SUB84(param_2,0);
    *(undefined8 *)((int)puVar8 + -0x10) = *(undefined8 *)*(float **)(param_5 + 0x18);
  }
  if (in_FPSCR_SZ == '\0') {
    uVar9 = *(undefined4 *)*(double **)(param_5 + 8);
    dVar10 = (double)CONCAT44(uVar9,in_fr3);
    *(undefined4 *)((int)puVar8 + -0xc) = uVar9;
  }
  else {
    dVar10 = **(double **)(param_5 + 8);
    *(double *)((int)puVar8 + -0xc) = dVar10;
  }
  if (in_FPSCR_SZ == '\0') {
    uVar9 = *(undefined4 *)*(double **)(param_5 + 4);
    param_3 = (double)CONCAT44((int)((ulonglong)param_3 >> 0x20),uVar9);
    *(undefined4 *)((int)puVar8 + -8) = uVar9;
  }
  else {
    in_xd8 = **(double **)(param_5 + 4);
    *(double *)((int)puVar8 + -8) = in_xd8;
  }
  if (in_FPSCR_PR == '\0') {
    dVar12 = (double)CONCAT44(fVar11 + fVar15,SUB84(dVar12,0));
  }
  else {
    dVar12 = dVar12 + param_2;
  }
  uVar7 = (uint)((ulonglong)dVar12 >> 0x20);
  fVar11 = _DAT_000321d8;
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(uVar7,(int)in_dr14);
    fVar11 = fVar15;
  }
  cVar2 = (*(code *)PTR_FUN_000321d0)((ulonglong)uVar7 << 0x20,CONCAT44(DAT_000321d4,fVar11));
  fVar15 = SUB84(dVar12,0);
  fVar11 = (float)((ulonglong)dVar16 >> 0x20);
  if (cVar2 != '\0') {
    if (in_FPSCR_SZ == '\0') {
      in_xd14 = (double)CONCAT44(fVar15,SUB84(param_3,0));
    }
    if (in_FPSCR_PR == '\0') {
      in_xd14 = (double)CONCAT44((float)((ulonglong)in_xd14 >> 0x20) + fVar11,SUB84(in_xd14,0));
    }
    else {
      in_xd14 = in_xd14 + dVar16;
    }
    dVar10 = (double)CONCAT44(0x3f800000,SUB84(dVar10,0));
    if (in_FPSCR_PR == '\0') {
      param_3 = (double)CONCAT44(((float)((ulonglong)in_xd14 >> 0x20) + 1.0) /
                                 (float)((ulonglong)dVar12 >> 0x20),SUB84(in_xd14,0));
    }
    else {
      param_3 = (in_xd14 + dVar10) / dVar12;
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)*param_4 = (int)((ulonglong)param_3 >> 0x20);
    }
    else {
      *(double *)*param_4 = param_3;
    }
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)((int)puVar8 + -0xc),SUB84(dVar10,0));
  }
  else {
    dVar12 = *(double *)((int)puVar8 + -0xc);
  }
  if (in_FPSCR_PR == '\0') {
    iVar17 = (int)(float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    iVar17 = (int)dVar12;
  }
  uVar7 = 1;
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44(-1.0 - fVar15,fVar15);
  }
  else {
    dVar10 = -(double)CONCAT44(0x3f800000,fVar15) - -(double)CONCAT44(0x3f800000,fVar15);
  }
  if (in_FPSCR_SZ == '\0') {
    param_3 = (double)CONCAT44((int)((ulonglong)param_3 >> 0x20),*(undefined4 *)((int)puVar8 + -8));
  }
  else {
    in_xd8 = *(double *)((int)puVar8 + -8);
  }
  fVar15 = SUB84(param_3,0);
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44((float)((ulonglong)dVar10 >> 0x20) - fVar15,SUB84(dVar10,0));
  }
  else {
    dVar10 = dVar10 - param_3;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar10 = (double)CONCAT44((int)((ulonglong)dVar10 >> 0x20),fVar15);
  }
  dVar12 = (double)CONCAT44(0x3f800000,SUB84(dVar12,0));
  if (in_FPSCR_PR == '\0') {
    dVar10 = (double)CONCAT44((int)((ulonglong)dVar10 >> 0x20),SUB84(dVar10,0) + 1.0);
  }
  else {
    dVar10 = dVar10 + dVar12;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar16 = (double)CONCAT44(fVar11,fVar15);
  }
  else {
    in_xd12 = in_xd8;
  }
  if (in_FPSCR_PR == '\0') {
    fVar11 = SUB84(dVar16,0) - (float)((ulonglong)dVar16 >> 0x20);
  }
  else {
    fVar11 = SUB84(dVar16 - dVar16,0);
  }
  *(uint *)((int)puVar8 + -4) = iVar17 + 3U & 0xff;
  dVar16 = (double)(ulonglong)(uint)-fVar15;
  if (in_FPSCR_SZ == '\0') {
    in_xd8 = (double)CONCAT44(-fVar15,fVar11);
  }
  uVar4 = iVar17 + 2;
  iVar6 = 4;
  iVar17 = 0;
  iVar5 = -4;
  do {
    uVar1 = uVar7 & 0xff;
    if (0x29 < uVar1) {
      return;
    }
    if (uVar1 == 1) {
      if (in_FPSCR_SZ == '\0') {
        *(int *)(iVar6 + param_4[4]) = (int)((ulonglong)dVar10 >> 0x20);
      }
      else {
        *(double *)(iVar6 + param_4[4]) = dVar10;
      }
    }
    else if (uVar1 == 2) {
      if (in_FPSCR_SZ == '\0') {
        fVar11 = *(float *)((int)puVar8 + -0xc);
      }
      else {
        fVar11 = (float)((ulonglong)*(undefined8 *)((int)puVar8 + -0xc) >> 0x20);
      }
      dVar12 = (double)CONCAT44(fVar11,0x3f800000);
      if (in_FPSCR_PR != '\0' || fVar11 <= 1.0) {
LAB_00032186:
        if (in_FPSCR_SZ == '\0') {
          uVar14 = *(undefined8 *)((int)puVar8 + -0x14);
          uVar13 = *(undefined8 *)((int)puVar8 + -0xc);
        }
        else {
          uVar14 = *(undefined8 *)((int)puVar8 + -0x14);
          uVar13 = *(undefined8 *)((int)puVar8 + -0xc);
        }
        uVar14 = FUN_0003286e(uVar13,uVar14,param_4);
        if (in_FPSCR_SZ == '\0') {
          *(int *)(iVar6 + param_4[4]) = (int)((ulonglong)uVar14 >> 0x20);
        }
        else {
          *(undefined8 *)(iVar6 + param_4[4]) = uVar14;
        }
      }
      else {
        if (in_FPSCR_SZ == '\0') {
          dVar16 = (double)CONCAT44(SUB84(in_xd8,0),SUB84(dVar16,0));
        }
        else {
          dVar16 = in_xd12;
        }
        if (in_FPSCR_SZ == '\0') {
          fVar11 = *(float *)(param_4[4] + 4);
        }
        else {
          fVar11 = (float)((ulonglong)*(undefined8 *)(param_4[4] + 4) >> 0x20);
        }
        if (in_FPSCR_PR == '\0') {
          dVar16 = (double)CONCAT44(fVar11 * SUB84(dVar10,0) + (float)((ulonglong)dVar16 >> 0x20),
                                    SUB84(dVar16,0));
        }
        if (in_FPSCR_SZ == '\0') {
          *(int *)(iVar6 + param_4[4]) = (int)((ulonglong)dVar16 >> 0x20);
        }
        else {
          *(double *)(iVar6 + param_4[4]) = dVar16;
        }
      }
    }
    else {
      uVar3 = uVar4;
      if (*(int *)((int)puVar8 + -4) <= (int)uVar1) {
        uVar3 = 0;
      }
      if ((uVar3 & 0xff) < 2) {
        dVar12 = (double)((ulonglong)dVar12 & 0xffffffff);
        if (in_FPSCR_SZ == '\0') {
          *(undefined4 *)(iVar6 + param_4[4]) = 0;
        }
        else {
          *(double *)(iVar6 + param_4[4]) = dVar12;
        }
      }
      else {
        if ((uVar3 & 0xff) == 2) goto LAB_00032186;
        if (in_FPSCR_SZ == '\0') {
          dVar16 = (double)CONCAT44(*(undefined4 *)(iVar5 + param_4[4]),SUB84(dVar16,0));
        }
        else {
          dVar16 = *(double *)(iVar5 + param_4[4]);
        }
        if (in_FPSCR_PR == '\0') {
          dVar16 = (double)CONCAT44((float)((ulonglong)dVar16 >> 0x20) *
                                    (float)((ulonglong)in_xd8 >> 0x20),SUB84(dVar16,0));
        }
        else {
          dVar16 = dVar16 * in_xd8;
        }
        if (in_FPSCR_SZ == '\0') {
          fVar11 = *(float *)(iVar17 + param_4[4]);
        }
        else {
          fVar11 = (float)((ulonglong)*(undefined8 *)(iVar17 + param_4[4]) >> 0x20);
        }
        if (in_FPSCR_PR == '\0') {
          dVar16 = (double)CONCAT44(fVar11 * SUB84(dVar10,0) + (float)((ulonglong)dVar16 >> 0x20),
                                    SUB84(dVar16,0));
        }
        if (in_FPSCR_SZ == '\0') {
          *(int *)(iVar6 + param_4[4]) = (int)((ulonglong)dVar16 >> 0x20);
        }
        else {
          *(double *)(iVar6 + param_4[4]) = dVar16;
        }
      }
    }
    uVar7 = uVar7 + 1;
    iVar6 = iVar6 + 4;
    uVar4 = (uVar4 & 0xff) - 1;
    iVar5 = iVar5 + 4;
    iVar17 = iVar17 + 4;
  } while( true );
}


