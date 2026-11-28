/* SBR_REVLIM_START @ 0003b644 */

void SBR_REVLIM_START(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  char cVar4;
  char *pcVar5;
  double dVar6;
  double dVar7;
  undefined8 in_dr12;
  double dVar8;
  undefined8 in_dr14;
  double dVar9;
  float fVar10;
  bool bVar11;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  char acStack_30 [20];
  undefined8 local_1c;
  undefined8 uStack_14;
  
  if (in_FPSCR_SZ == '\0') {
    uStack_14 = CONCAT44((int)((ulonglong)in_dr14 >> 0x20),(int)((ulonglong)in_dr12 >> 0x20));
    pcVar5 = (char *)((int)&local_1c + 4);
    local_1c = CONCAT44(local_1c._0_4_,(int)in_dr14);
  }
  else {
    pcVar5 = acStack_30 + 0xc;
    uStack_14 = in_dr12;
    local_1c = in_dr14;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar9 = (double)CONCAT44(*(undefined4 *)DAT_0003b758,*DAT_0003b754);
    dVar8 = (double)CONCAT44(*(undefined4 *)DAT_0003b75c,(int)in_dr12);
  }
  else {
    dVar9 = *DAT_0003b758;
    dVar8 = *DAT_0003b75c;
  }
  uVar2 = (*(code *)PTR_FUN_0003b760)();
  pcVar5[-0xc] = uVar2;
  cVar4 = *DAT_0003b764;
  uVar2 = (*(code *)PTR_FUN_0003b768)();
  pcVar5[-8] = uVar2;
  uVar2 = (*(code *)PTR_FUN_0003b76c)();
  pcVar5[-4] = uVar2;
  cVar1 = *DAT_0003b770;
  if (in_FPSCR_SZ == '\0') {
    dVar6 = (double)((ulonglong)dVar9 & 0xffffffff00000000);
  }
  else {
    dVar6 = dVar9;
  }
  cVar3 = (*(code *)PTR_FUN_0003b774)((ulonglong)dVar6 & 0xffffffff00000000);
  if (cVar3 == '\0') {
    if (in_FPSCR_SZ == '\0') {
      dVar7 = (double)CONCAT44(*(undefined4 *)PTR_DAT_0003b780,param_2);
      dVar6 = (double)CONCAT44(*(undefined4 *)DAT_0003b784,param_1);
    }
    else {
      dVar7 = *(double *)PTR_DAT_0003b780;
      dVar6 = *DAT_0003b784;
    }
  }
  else if (in_FPSCR_SZ == '\0') {
    dVar7 = (double)CONCAT44(*(undefined4 *)PTR_Rev_Limit_Fuel_Cut_0003b778,param_2);
    dVar6 = (double)CONCAT44(*(undefined4 *)DAT_0003b77c,param_1);
  }
  else {
    dVar7 = *(double *)PTR_Rev_Limit_Fuel_Cut_0003b778;
    dVar6 = *DAT_0003b77c;
  }
  fVar10 = SUB84(dVar9,0);
  if (in_FPSCR_PR == '\0') {
    bVar11 = fVar10 < (float)((ulonglong)dVar7 >> 0x20);
  }
  else {
    bVar11 = dVar9 < dVar7;
  }
  if (bVar11) {
    if (in_FPSCR_PR == '\0') {
      bVar11 = fVar10 < (float)((ulonglong)dVar6 >> 0x20);
    }
    else {
      bVar11 = dVar9 < dVar6;
    }
    if (bVar11) {
      DAT_0003b788[1] = 0;
    }
  }
  else {
    DAT_0003b788[1] = 1;
  }
  if (in_FPSCR_SZ == '\0') {
    dVar6 = (double)CONCAT44(*(undefined4 *)PTR_DAT_0003b78c,SUB84(dVar7,0));
  }
  else {
    dVar6 = *(double *)PTR_DAT_0003b78c;
  }
  if (in_FPSCR_PR == '\0') {
    bVar11 = fVar10 < (float)((ulonglong)dVar6 >> 0x20);
  }
  else {
    bVar11 = dVar9 < dVar6;
  }
  if (bVar11) {
    if (in_FPSCR_SZ == '\0') {
      dVar6 = (double)CONCAT44(*(undefined4 *)PTR_DAT_0003b790,SUB84(dVar6,0));
    }
    else {
      dVar6 = *(double *)PTR_DAT_0003b790;
    }
    if (in_FPSCR_PR == '\0') {
      bVar11 = fVar10 < (float)((ulonglong)dVar6 >> 0x20);
    }
    else {
      bVar11 = dVar9 < dVar6;
    }
    if (bVar11) {
      DAT_0003b788[2] = 0;
    }
  }
  else {
    DAT_0003b788[2] = 1;
  }
  if (((pcVar5[-0xc] == '\0') && ((cVar4 == '\x01' || (pcVar5[-8] == '\x02')))) &&
     ((cVar1 == '\x05' || ((cVar1 == '\a' || (pcVar5[-4] == '\x02')))))) {
    cVar4 = DAT_0003b788[2];
  }
  else {
    cVar4 = DAT_0003b788[1];
  }
  if (cVar4 == '\x01') {
    *DAT_0003b788 = 1;
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      dVar9 = (double)CONCAT44(*(undefined4 *)PTR_Rev_Limit_Fuel_Resume_Boost_0003b794,
                               SUB84(dVar6,0));
    }
    else {
      dVar9 = *(double *)PTR_Rev_Limit_Fuel_Resume_Boost_0003b794;
    }
    if (in_FPSCR_PR == '\0') {
      bVar11 = (float)((ulonglong)dVar8 >> 0x20) < (float)((ulonglong)dVar9 >> 0x20);
    }
    else {
      bVar11 = dVar8 < dVar9;
    }
    if (bVar11) {
      *DAT_0003b788 = 0;
    }
  }
  (*(code *)PTR_REVLIM_END_0003b798)();
  return;
}


