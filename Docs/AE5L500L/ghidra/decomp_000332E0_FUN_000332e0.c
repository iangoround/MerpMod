/* FUN_000332e0 @ 000332e0 */

void FUN_000332e0(void)

{
  char cVar1;
  
  cVar1 = *DAT_000333ec;
  if ((((cVar1 == *PTR_DAT_000333f0) || (cVar1 == *PTR_DAT_000333f4)) ||
      (cVar1 == *PTR_DAT_000333f8)) || (cVar1 == *PTR_DAT_000333fc)) {
    FUN_00033cf8(PTR_DAT_00033404,PTR_DAT_00033400,0);
    FUN_00033c9c(PTR_DAT_00033408,0);
    FUN_00033634(PTR_DAT_0003340c,PTR_DAT_00033400,0);
    FUN_00033faa(PTR_DAT_00033408);
    FUN_0003407c();
    FUN_00034284();
    (*(code *)PTR_FUN_00033414)(DAT_00033410,0);
    (*(code *)PTR_FUN_00033418)();
    FUN_0003343c();
    return;
  }
  return;
}


