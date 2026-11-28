/* FUN_00034284 @ 00034284 */

void FUN_00034284(undefined4 param_1,double param_2)

{
  char cVar1;
  int iVar2;
  double dVar3;
  undefined8 uVar4;
  float fVar5;
  undefined4 uVar6;
  double dVar7;
  undefined8 in_xd4;
  double *pdVar8;
  bool bVar9;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined8 local_14;
  
  pdVar8 = DAT_00034418;
  if (in_FPSCR_SZ == '\0') {
    local_14 = (double)CONCAT44(*(undefined4 *)DAT_0003441c,param_1);
  }
  else {
    local_14 = *DAT_0003441c;
  }
  cVar1 = *DAT_00034420;
  iVar2 = 0xff;
  if (cVar1 == '\x01') {
    if (*(char *)((int)DAT_00034418 + 0x9d) == '\0') {
      if (*(char *)(DAT_00034418 + 0xc) == '\x01') {
        if (in_FPSCR_SZ == '\0') {
          dVar7 = (double)CONCAT44(*(undefined4 *)DAT_00034418,SUB84(param_2,0));
        }
        else {
          dVar7 = *DAT_00034418;
        }
        if (in_FPSCR_PR == '\0') {
          local_14 = (double)CONCAT44((float)((ulonglong)local_14 >> 0x20) -
                                      (float)((ulonglong)dVar7 >> 0x20),SUB84(local_14,0));
        }
        else {
          local_14 = local_14 - dVar7;
        }
        if (in_FPSCR_SZ == '\0') {
          local_14 = (double)CONCAT44((int)((ulonglong)local_14 >> 0x20),1);
        }
        uVar6 = 0;
        dVar3 = (double)(*(code *)PTR_FUN_00034424)();
        if (in_FPSCR_SZ == '\0') {
          param_2 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00034428,SUB84(dVar7,0));
        }
        else {
          param_2 = *(double *)PTR_DAT_00034428;
        }
        if (in_FPSCR_PR == '\0') {
          bVar9 = (float)((ulonglong)dVar3 >> 0x20) < (float)((ulonglong)param_2 >> 0x20);
        }
        else {
          bVar9 = dVar3 < param_2;
        }
        if (bVar9) {
          local_14 = 0.0;
          if (in_FPSCR_SZ == '\0') {
            *(undefined4 *)(DAT_0003442c + -0x50) = 0;
          }
          else {
            *(undefined8 *)(DAT_0003442c + -0x50) = in_xd4;
          }
        }
        else if (in_FPSCR_SZ == '\0') {
          local_14 = (double)CONCAT44(local_14._0_4_,uVar6);
          *(undefined4 *)(DAT_0003442c + -0x50) = local_14._0_4_;
        }
        else {
          *(double *)(DAT_0003442c + -0x50) = local_14;
        }
        iVar2 = 1;
      }
      goto LAB_0003430e;
    }
    if (in_FPSCR_SZ == '\0') {
      param_2 = (double)CONCAT44(*(undefined4 *)(DAT_0003442c + -0x4c),*DAT_00034430);
    }
    else {
      param_2 = *(double *)(DAT_0003442c + -0x4c);
    }
    if (in_FPSCR_PR != '\0' || SUB84(param_2,0) <= (float)((ulonglong)param_2 >> 0x20)) {
      iVar2 = 2;
      goto LAB_0003430e;
    }
    if (in_FPSCR_SZ == '\0') {
      param_2 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00034434,
                                 *(undefined4 *)(DAT_0003442c + -0x4c));
    }
    else {
      param_2 = *(double *)PTR_DAT_00034434;
    }
    if (in_FPSCR_PR == '\0' && SUB84(param_2,0) < (float)((ulonglong)param_2 >> 0x20)) {
      iVar2 = 3;
      goto LAB_0003430e;
    }
  }
  else if (*(char *)(DAT_00034418 + 0xc) == '\x01') {
    local_14 = 0.0;
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_0003442c + -0x50) = 0;
    }
    else {
      *(undefined8 *)(DAT_0003442c + -0x50) = in_xd4;
    }
  }
  iVar2 = 4;
LAB_0003430e:
  if (iVar2 == 1) {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_0003442c + -0x4c) = *(undefined4 *)(DAT_0003442c + -0x50);
    }
    else {
      *(undefined8 *)(DAT_0003442c + -0x4c) = *(undefined8 *)(DAT_0003442c + -0x50);
    }
    *(undefined1 *)((int)pdVar8 + 0x62) = 1;
  }
  else if (iVar2 == 2) {
    if (in_FPSCR_SZ == '\0') {
      dVar7 = (double)CONCAT44(*(undefined4 *)(DAT_0003442c + -0x4c),SUB84(local_14,0));
      dVar3 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00034438,SUB84(param_2,0));
    }
    else {
      dVar7 = *(double *)(DAT_0003442c + -0x4c);
      dVar3 = *(double *)PTR_DAT_00034438;
    }
    if (in_FPSCR_PR == '\0') {
      fVar5 = (float)((ulonglong)dVar7 >> 0x20) - (float)((ulonglong)dVar3 >> 0x20);
    }
    else {
      fVar5 = (float)((ulonglong)(dVar7 - dVar3) >> 0x20);
    }
    uVar4 = (*(code *)PTR_FUN_00034410)((ulonglong)(uint)fVar5 << 0x20,dVar3);
    if (in_FPSCR_SZ == '\0') {
      *(int *)(DAT_0003442c + -0x4c) = (int)((ulonglong)uVar4 >> 0x20);
    }
    else {
      *(undefined8 *)(DAT_0003442c + -0x4c) = uVar4;
    }
  }
  else if (iVar2 == 3) {
    if (in_FPSCR_SZ == '\0') {
      dVar7 = (double)CONCAT44(*(undefined4 *)(DAT_0003442c + -0x4c),SUB84(local_14,0));
      dVar3 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00034438,SUB84(param_2,0));
    }
    else {
      dVar7 = *(double *)(DAT_0003442c + -0x4c);
      dVar3 = *(double *)PTR_DAT_00034438;
    }
    if (in_FPSCR_PR == '\0') {
      fVar5 = (float)((ulonglong)dVar7 >> 0x20) + (float)((ulonglong)dVar3 >> 0x20);
    }
    else {
      fVar5 = (float)((ulonglong)(dVar7 + dVar3) >> 0x20);
    }
    uVar4 = (*(code *)PTR_FUN_00034408)((ulonglong)(uint)fVar5 << 0x20,dVar3);
    if (in_FPSCR_SZ == '\0') {
      *(int *)(DAT_0003442c + -0x4c) = (int)((ulonglong)uVar4 >> 0x20);
    }
    else {
      *(undefined8 *)(DAT_0003442c + -0x4c) = uVar4;
    }
  }
  else if (iVar2 == 4) {
    if (in_FPSCR_SZ == '\0') {
      *(undefined4 *)(DAT_0003442c + -0x4c) = 0;
    }
    else {
      *(undefined8 *)(DAT_0003442c + -0x4c) = in_xd4;
    }
  }
  *(char *)((int)pdVar8 + 0x9d) = cVar1;
  return;
}


