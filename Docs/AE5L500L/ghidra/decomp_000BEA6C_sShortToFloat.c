/* sShortToFloat @ 000bea6c */

/* WARNING: Removing unreachable block (ram,0x000bea76) */
/* WARNING: Removing unreachable block (ram,0x000bea7e) */

int sShortToFloat(int param_1,int param_2,ushort param_3)

{
  undefined8 in_dr0;
  float fVar2;
  double dVar1;
  int iVar3;
  char in_FPSCR_PR;
  
  dVar1 = (double)CONCAT44(DAT_000bea94._0_4_,(float)param_3);
  if (in_FPSCR_PR == '\0') {
    fVar2 = (float)param_3 * DAT_000bea94._0_4_;
    dVar1 = (double)CONCAT44(DAT_000bea94._0_4_,fVar2);
    fVar2 = 1.0 - fVar2;
  }
  else {
    dVar1 = dVar1 * dVar1;
    fVar2 = SUB84((double)CONCAT44((int)((ulonglong)in_dr0 >> 0x20),0x3f800000) - dVar1,0);
  }
  if (in_FPSCR_PR == '\0') {
    iVar3 = (int)(fVar2 * ((float)param_2 - (float)param_1));
  }
  else {
    iVar3 = (int)((double)param_1 *
                 ((double)CONCAT44((int)((ulonglong)dVar1 >> 0x20),(float)param_2) - (double)param_1
                 ));
  }
  return param_1 + iVar3;
}


