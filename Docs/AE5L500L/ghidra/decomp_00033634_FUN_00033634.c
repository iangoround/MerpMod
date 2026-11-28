/* FUN_00033634 @ 00033634 */

void FUN_00033634(undefined4 param_1,undefined4 *param_2,undefined4 *param_3,char param_4)

{
  char cVar1;
  char cVar2;
  char cVar3;
  ushort uVar4;
  undefined1 uVar5;
  double *pdVar6;
  char cVar7;
  ulonglong *puVar8;
  double dVar9;
  float fVar10;
  undefined4 uVar11;
  double dVar12;
  undefined8 uVar13;
  ulonglong in_dr14;
  double dVar14;
  undefined8 in_xd4;
  undefined4 in_GBR;
  char *pcVar15;
  bool bVar16;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined1 local_28 [8];
  ulonglong uStack_20;
  
  if (in_FPSCR_SZ == '\0') {
    puVar8 = &uStack_20;
    uStack_20 = CONCAT44((int)in_dr14,(int)(in_dr14 >> 0x20));
  }
  else {
    puVar8 = (ulonglong *)local_28;
    uStack_20 = in_dr14;
  }
  *(undefined4 *)((int)puVar8 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    in_dr14 = (ulonglong)*DAT_000336f8;
  }
  cVar1 = *DAT_000336fc;
  cVar2 = *DAT_00033700;
  pcVar15 = DAT_00033680;
  uVar5 = (*(code *)PTR_FUN_00033704)();
  *(undefined1 *)((int)puVar8 + -0x18) = uVar5;
  if (param_4 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      dVar14 = (double)CONCAT44(*(undefined4 *)DAT_00033708,(int)in_dr14);
    }
    else {
      dVar14 = *DAT_00033708;
    }
    cVar7 = *DAT_0003370c;
  }
  else {
    dVar14 = (double)(in_dr14 & 0xffffffff);
    cVar7 = '\0';
  }
  if (in_FPSCR_SZ == '\0') {
    dVar9 = (double)(ulonglong)*(uint *)*param_3;
  }
  else {
    in_xd4 = *(undefined8 *)*param_3;
    dVar9 = dVar14;
  }
  uVar11 = SUB84(dVar9,0);
  dVar9 = (double)(*(code *)PTR_FUN_00033948)();
  if ((cVar7 != '\x01') || (*pcVar15 != '\0')) {
LAB_00033848:
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)param_3[1] = 0;
    }
    else {
      *(undefined8 *)param_3[1] = in_xd4;
    }
    goto LAB_0003384e;
  }
  if (*(char *)param_2[1] != '\0') {
    if (*(char *)((int)puVar8 + -0x18) == '\x01') {
      if (in_FPSCR_SZ == '\0') {
        dVar9 = (double)CONCAT44(*(undefined4 *)DAT_00033958,uVar11);
        dVar14 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00033960,*(undefined4 *)PTR_DAT_0003395c);
        param_1 = *(undefined4 *)PTR_DAT_00033964;
      }
      else {
        dVar9 = *DAT_00033958;
        dVar14 = *(double *)PTR_DAT_00033960;
      }
    }
    else if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00033968,uVar11);
      dVar14 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00033970,*(undefined4 *)PTR_DAT_0003396c);
      param_1 = *(undefined4 *)PTR_DAT_00033974;
    }
    else {
      dVar9 = *(double *)PTR_DAT_00033968;
      dVar14 = *(double *)PTR_DAT_00033970;
    }
    if (in_FPSCR_SZ == '\0') {
      dVar12 = (double)CONCAT44(*(undefined4 *)param_3[1],param_1);
      dVar9 = (double)CONCAT44((int)((ulonglong)dVar9 >> 0x20),*(undefined4 *)PTR_DAT_00033978);
    }
    else {
      dVar12 = *(double *)param_3[1];
      in_xd4 = *(undefined8 *)PTR_DAT_00033978;
    }
    if (in_FPSCR_PR == '\0') {
      bVar16 = (float)((ulonglong)dVar12 >> 0x20) < SUB84(dVar9,0);
    }
    else {
      bVar16 = dVar12 < dVar9;
    }
    if (bVar16) {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(*(undefined4 *)param_3[1],SUB84(dVar12,0));
        dVar9 = (double)CONCAT44((int)((ulonglong)dVar9 >> 0x20),*(undefined4 *)PTR_DAT_0003397c);
      }
      else {
        dVar12 = *(double *)param_3[1];
        in_xd4 = *(undefined8 *)PTR_DAT_0003397c;
      }
      if (in_FPSCR_PR == '\0') {
        bVar16 = (float)((ulonglong)dVar12 >> 0x20) < SUB84(dVar9,0);
      }
      else {
        bVar16 = dVar12 < dVar9;
      }
      if (!bVar16) goto LAB_00033848;
    }
    cVar3 = pcVar15[0x41];
    *(int *)((int)puVar8 + -0x14) = (int)cVar3;
    if ((((cVar3 == cVar1) &&
         (uVar4 = *(ushort *)(pcVar15 + 0x30), *(int *)((int)puVar8 + -0x10) = (int)(short)uVar4,
         *(ushort *)PTR_DAT_00033980 < uVar4)) &&
        (cVar1 = pcVar15[0x42], *(int *)((int)puVar8 + -0xc) = (int)cVar1, cVar1 == cVar2)) &&
       (uVar4 = *(ushort *)(pcVar15 + 0x32), *(int *)((int)puVar8 + -8) = (int)(short)uVar4,
       *(ushort *)PTR_DAT_00033980 < uVar4)) {
      if (in_FPSCR_SZ == '\0') {
        uVar13 = CONCAT44(*(undefined4 *)param_3[1],*(undefined4 *)PTR_DAT_00033978);
      }
      else {
        uVar13 = *(undefined8 *)param_3[1];
      }
      pdVar6 = (double *)param_3[1];
      if (in_FPSCR_PR == '\0' && (float)((ulonglong)uVar13 >> 0x20) < (float)uVar13) {
        if (in_FPSCR_SZ == '\0') {
          dVar9 = (double)CONCAT44(*(undefined4 *)pdVar6,SUB84(dVar9,0));
        }
        else {
          dVar9 = *pdVar6;
        }
        if (in_FPSCR_PR == '\0') {
          fVar10 = (float)((ulonglong)dVar9 >> 0x20) + SUB84(dVar14,0);
        }
        else {
          fVar10 = (float)((ulonglong)(dVar9 + dVar14) >> 0x20);
        }
        uVar13 = (*(code *)PTR_FUN_00033988)((ulonglong)(uint)fVar10 << 0x20);
        if (in_FPSCR_SZ == '\0') {
          *(int *)param_3[1] = (int)((ulonglong)uVar13 >> 0x20);
        }
        else {
          *(undefined8 *)param_3[1] = uVar13;
        }
      }
      else {
        if (in_FPSCR_SZ == '\0') {
          dVar14 = (double)CONCAT44(*(undefined4 *)pdVar6,(float)uVar13);
        }
        else {
          dVar14 = *pdVar6;
        }
        if (in_FPSCR_PR == '\0') {
          dVar14 = (double)CONCAT44((float)((ulonglong)dVar14 >> 0x20) -
                                    (float)((ulonglong)dVar9 >> 0x20),SUB84(dVar14,0));
        }
        else {
          dVar14 = dVar14 - dVar9;
        }
        if (in_FPSCR_SZ == '\0') {
          dVar14 = (double)((ulonglong)dVar14 & 0xffffffff00000000);
        }
        uVar13 = (*(code *)PTR_FUN_00033984)(dVar14);
        if (in_FPSCR_SZ == '\0') {
          *(int *)param_3[1] = (int)((ulonglong)uVar13 >> 0x20);
        }
        else {
          *(undefined8 *)param_3[1] = uVar13;
        }
      }
    }
    else {
      if (in_FPSCR_SZ == '\0') {
        dVar12 = (double)CONCAT44(*(undefined4 *)param_3[1],SUB84(dVar12,0));
        dVar14 = (double)CONCAT44((int)((ulonglong)dVar14 >> 0x20),*(undefined4 *)PTR_DAT_00033978);
      }
      else {
        dVar12 = *(double *)param_3[1];
      }
      if (in_FPSCR_PR == '\0') {
        bVar16 = (float)((ulonglong)dVar12 >> 0x20) < SUB84(dVar14,0);
      }
      else {
        bVar16 = dVar12 < dVar14;
      }
      if (in_FPSCR_SZ == '\0') {
        dVar9 = (double)CONCAT44(*(undefined4 *)param_3[1],SUB84(dVar9,0));
      }
      else {
        dVar9 = *(double *)param_3[1];
      }
      fVar10 = (float)((ulonglong)dVar9 >> 0x20);
      if (bVar16) {
        if (in_FPSCR_PR == '\0') {
          fVar10 = fVar10 + SUB84(dVar12,0);
        }
        else {
          fVar10 = (float)((ulonglong)(dVar9 + dVar12) >> 0x20);
        }
        uVar13 = (*(code *)PTR_FUN_00033988)((ulonglong)(uint)fVar10 << 0x20);
        if (in_FPSCR_SZ == '\0') {
          *(int *)param_3[1] = (int)((ulonglong)uVar13 >> 0x20);
        }
        else {
          *(undefined8 *)param_3[1] = uVar13;
        }
      }
      else {
        if (in_FPSCR_PR == '\0') {
          fVar10 = fVar10 - (float)((ulonglong)dVar14 >> 0x20);
        }
        else {
          fVar10 = (float)((ulonglong)(dVar9 - dVar14) >> 0x20);
        }
        uVar13 = (*(code *)PTR_FUN_00033984)((ulonglong)(uint)fVar10 << 0x20);
        if (in_FPSCR_SZ == '\0') {
          *(int *)param_3[1] = (int)((ulonglong)uVar13 >> 0x20);
        }
        else {
          *(undefined8 *)param_3[1] = uVar13;
        }
      }
    }
    goto LAB_0003384e;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)PTR_DAT_0003394c,param_1);
  }
  else {
    dVar12 = *(double *)PTR_DAT_0003394c;
  }
  if (in_FPSCR_PR == '\0') {
    bVar16 = (float)((ulonglong)dVar9 >> 0x20) < (float)((ulonglong)dVar12 >> 0x20);
  }
  else {
    bVar16 = dVar9 < dVar12;
  }
  if (bVar16) {
LAB_00033768:
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)param_3[1] = 0;
    }
    else {
      *(undefined8 *)param_3[1] = in_xd4;
    }
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)CONCAT44(*(undefined4 *)DAT_00033950,SUB84(dVar12,0));
    }
    else {
      dVar9 = *DAT_00033950;
    }
    if (in_FPSCR_PR == '\0') {
      bVar16 = SUB84(dVar14,0) < (float)((ulonglong)dVar9 >> 0x20);
    }
    else {
      bVar16 = dVar14 < dVar9;
    }
    if ((!bVar16) && ((*(char *)*param_2 != '\0' || (*PTR_DAT_00033954 != -1)))) goto LAB_00033768;
    if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)CONCAT44(*(undefined4 *)*param_3,SUB84(dVar9,0));
    }
    else {
      dVar9 = *(double *)*param_3;
    }
    if (in_FPSCR_PR == '\0') {
      dVar14 = (double)CONCAT44((float)((ulonglong)dVar14 >> 0x20) -
                                (float)((ulonglong)dVar9 >> 0x20),SUB84(dVar14,0));
    }
    else {
      dVar14 = dVar14 - dVar9;
    }
    if (in_FPSCR_SZ == '\0') {
      *(int *)param_3[1] = (int)((ulonglong)dVar14 >> 0x20);
    }
    else {
      *(double *)param_3[1] = dVar14;
    }
  }
  *(undefined1 *)*param_2 = 1;
LAB_0003384e:
  *(char *)param_2[1] = cVar7;
  return;
}


