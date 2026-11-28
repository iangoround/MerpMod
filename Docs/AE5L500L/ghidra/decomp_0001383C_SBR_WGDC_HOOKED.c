/* SBR_WGDC_HOOKED @ 0001383c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SBR_WGDC_HOOKED(undefined4 param_1,double param_2,undefined4 param_3)

{
  short sVar1;
  ushort uVar2;
  uint *puVar3;
  undefined1 uVar5;
  char cVar6;
  undefined2 uVar4;
  undefined8 *puVar7;
  longlong lVar8;
  undefined8 uVar9;
  uint *puVar10;
  double dVar11;
  undefined8 in_dr14;
  double dVar12;
  double in_xd4;
  undefined4 in_GBR;
  double *pdVar13;
  bool bVar14;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  undefined8 local_c;
  
  if (in_FPSCR_SZ == '\0') {
    puVar7 = (undefined8 *)((int)&local_c + 4);
    local_c = CONCAT44(local_c._0_4_,(int)((ulonglong)in_dr14 >> 0x20));
  }
  else {
    puVar7 = &local_c;
    local_c = in_dr14;
  }
  *(undefined4 *)((int)puVar7 + -4) = in_GBR;
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_00013a78,(int)in_dr14);
  }
  else {
    dVar12 = *DAT_00013a78;
  }
  pdVar13 = DAT_00013a74;
  uVar5 = (*(code *)PTR_FUN_00013a7c)();
  *(undefined1 *)((int)puVar7 + -0x24) = uVar5;
  uVar5 = (*(code *)PTR_FUN_00013a80)();
  *(undefined1 *)((int)puVar7 + -0x20) = uVar5;
  uVar5 = (*(code *)PTR_FUN_00013a84)();
  *(undefined1 *)((int)puVar7 + -0x1c) = uVar5;
  cVar6 = (*(code *)PTR_FUN_00013a88)();
  puVar10 = SUB84(param_2,0);
  if (*(char *)(pdVar13 + 0xd) == 'Z') {
    puVar3 = _DAT_00013a94;
    if (in_FPSCR_SZ == '\0') {
      puVar3 = puVar10;
    }
    uVar9 = CONCAT44(DAT_00013a90,puVar3);
    if (in_FPSCR_SZ == '\0') {
      lVar8 = (ulonglong)*_DAT_00013a94 << 0x20;
    }
    else {
      lVar8 = *(longlong *)_DAT_00013a94;
    }
    dVar12 = (double)(*(code *)PTR_FUN_00013a8c)(lVar8,uVar9);
    puVar10 = (uint *)uVar9;
    param_1 = (undefined4)lVar8;
    if (in_FPSCR_SZ == '\0') {
      *(int *)DAT_00013a74 = (int)((ulonglong)dVar12 >> 0x20);
    }
    else {
      *DAT_00013a74 = dVar12;
    }
  }
  else {
    if (*(char *)((int)puVar7 + -0x24) == '\x02') {
      if (in_FPSCR_SZ == '\0') {
        dVar11 = (double)CONCAT44(*(undefined4 *)PTR_DAT_00013a98,param_3);
      }
      else {
        dVar11 = *(double *)PTR_DAT_00013a98;
      }
      if (in_FPSCR_PR == '\0') {
        bVar14 = (float)((ulonglong)dVar12 >> 0x20) < (float)((ulonglong)dVar11 >> 0x20);
      }
      else {
        bVar14 = dVar12 < dVar11;
      }
      if (bVar14) {
        if (in_FPSCR_SZ == '\0') {
          *(undefined4 *)DAT_00013a74 = *(undefined4 *)DAT_00013a9c;
        }
        else {
          *DAT_00013a74 = *DAT_00013a9c;
        }
        goto LAB_0001391c;
      }
    }
    if ((*(char *)((int)puVar7 + -0x20) == '\x01') && (*(char *)((int)puVar7 + -0x1c) == '\x01')) {
      cVar6 = *(char *)((int)pdVar13 + 0x7f);
      *(int *)((int)puVar7 + -0x18) = (int)cVar6;
      if (cVar6 == 0) {
        *(undefined2 *)((int)pdVar13 + 0x7c) = 0;
LAB_000138de:
        *(undefined1 *)(pdVar13 + 0x10) = 0;
      }
      else {
        sVar1 = *(short *)((int)pdVar13 + 0x7c);
        *(int *)((int)puVar7 + -0x14) = (int)sVar1;
        uVar4 = (*(code *)PTR_FUN_00013aa0)(sVar1,1);
        *(undefined2 *)((int)pdVar13 + 0x7c) = uVar4;
        uVar2 = *(ushort *)((int)pdVar13 + 0x7c);
        *(int *)((int)puVar7 + -0x10) = (int)(short)uVar2;
        if (0x16 < uVar2) {
          *(undefined2 *)((int)pdVar13 + 0x7c) = 0;
          cVar6 = *(char *)(pdVar13 + 0x10);
          *(int *)((int)puVar7 + -0xc) = (int)cVar6;
          if (cVar6 != 0) goto LAB_000138de;
          *(undefined1 *)(pdVar13 + 0x10) = 1;
        }
      }
      cVar6 = *(char *)(pdVar13 + 0x10);
      *(int *)((int)puVar7 + -8) = (int)cVar6;
      if (cVar6 == 0) {
        param_1 = 0;
        if (in_FPSCR_SZ == '\0') {
          *(undefined4 *)DAT_00013a74 = 0;
        }
        else {
          *DAT_00013a74 = in_xd4;
        }
      }
      else {
        puVar10 = _DAT_00013a94;
        if (in_FPSCR_SZ == '\0') {
          puVar10 = SUB84(param_2,0);
        }
        param_2 = (double)CONCAT44(DAT_00013a90,puVar10);
        if (in_FPSCR_SZ == '\0') {
          *(float *)DAT_00013a74 = DAT_00013a90;
        }
        else {
          *DAT_00013a74 = param_2;
        }
      }
      puVar10 = SUB84(param_2,0);
      uVar5 = 1;
      goto LAB_0001391e;
    }
    if (cVar6 == '\x01') {
      param_1 = 0;
      if (in_FPSCR_SZ == '\0') {
        *(undefined4 *)DAT_00013a74 = 0;
      }
      else {
        *DAT_00013a74 = in_xd4;
      }
    }
    else {
      FUN_00013b88();
      FUN_00013b98();
      FUN_000141d6();
      sWgdc0();
    }
  }
LAB_0001391c:
  uVar5 = 0;
LAB_0001391e:
  *(undefined1 *)((int)pdVar13 + 0x7f) = uVar5;
  if (in_FPSCR_SZ == '\0') {
    dVar12 = (double)CONCAT44(*(undefined4 *)DAT_00013a74,param_1);
  }
  else {
    dVar12 = *DAT_00013a74;
    puVar10 = _DAT_00013a94;
  }
  if (in_FPSCR_PR == '\0') {
    dVar12 = (double)CONCAT44((float)((ulonglong)dVar12 >> 0x20) / DAT_00013a90,SUB84(dVar12,0));
  }
  else {
    dVar12 = dVar12 / (double)CONCAT44(DAT_00013a90,puVar10);
  }
  (*(code *)PTR_FUN_00013aa4)(dVar12);
  return;
}


