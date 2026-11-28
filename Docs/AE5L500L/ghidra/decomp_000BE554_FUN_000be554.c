/* FUN_000be554 @ 000be554 */

undefined * FUN_000be554(uint param_1,uint param_2)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)((param_1 & 0xffff) + (param_2 & 0xffff));
  if (PTR_DAT_000be568 <= puVar1) {
    puVar1 = PTR_DAT_000be568;
  }
  return puVar1;
}


