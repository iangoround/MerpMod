/* FUN_00044cc6 @ 00044cc6 */

void FUN_00044cc6(void)

{
  undefined1 uVar1;
  
  if (*DAT_00044d74 == '\x01') {
    *DAT_00044d78 = 0;
  }
  else {
    uVar1 = (*(code *)PTR_FUN_00044d7c)(*DAT_00044d78,1);
    *DAT_00044d78 = uVar1;
  }
  return;
}


