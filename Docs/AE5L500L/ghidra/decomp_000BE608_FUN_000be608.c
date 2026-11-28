/* FUN_000be608 @ 000be608 */

undefined4 FUN_000be608(float param_1,undefined4 param_2,float param_3,undefined4 param_4)

{
  double in_dr2;
  float fVar2;
  double dVar1;
  bool bVar3;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  if (in_FPSCR_SZ == '\0') {
    in_dr2 = (double)CONCAT44((int)((ulonglong)in_dr2 >> 0x20),param_2);
  }
  if (in_FPSCR_PR == '\0') {
    fVar2 = SUB84(in_dr2,0) - param_3;
    dVar1 = (double)CONCAT44((int)((ulonglong)in_dr2 >> 0x20),fVar2);
    bVar3 = param_1 < fVar2;
  }
  else {
    dVar1 = in_dr2 - (double)CONCAT44(param_3,param_4);
    bVar3 = (double)CONCAT44(param_1,param_2) < dVar1;
  }
  if (!bVar3) {
    if (in_FPSCR_SZ == '\0') {
      dVar1 = (double)CONCAT44((int)((ulonglong)dVar1 >> 0x20),param_2);
    }
    if (in_FPSCR_PR == '\0') {
      bVar3 = SUB84(dVar1,0) + param_3 < param_1;
    }
    else {
      bVar3 = dVar1 + (double)CONCAT44(param_3,param_4) < (double)CONCAT44(param_1,param_2);
    }
    if (!bVar3) {
      return 0;
    }
  }
  return 1;
}


