/* FUN_00031cfa @ 00031cfa */

void FUN_00031cfa(void)

{
  char cVar1;
  undefined *puVar2;
  
  cVar1 = *DAT_00031edc;
  if ((((cVar1 == *PTR_DAT_00031ee0) || (cVar1 == *PTR_DAT_00031ee4)) ||
      (cVar1 == *PTR_DAT_00031ee8)) || (cVar1 == *PTR_DAT_00031eec)) {
    FUN_00031d64();
    FUN_00031d90(PTR_DAT_00031ef0,0);
    puVar2 = PTR_DAT_00031ef4;
    FUN_00031f74(PTR_DAT_00031ef4);
    FUN_0003201e(PTR_DAT_00031ef8,PTR_DAT_00031ef0);
    FUN_00032088(PTR_DAT_00031efc,puVar2,PTR_DAT_00031ef8);
    FUN_000321e0(PTR_DAT_00031f00,PTR_DAT_00031efc,puVar2,0);
    return;
  }
  return;
}


