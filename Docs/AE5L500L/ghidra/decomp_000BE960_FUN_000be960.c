/* FUN_000be960 @ 000be960 */

float FUN_000be960(float param_1,float param_2,float param_3)

{
  float in_fr1;
  float in_xf5;
  char in_FPSCR_PR;
  char in_FPSCR_SZ;
  
  if (in_FPSCR_PR != '\0' || param_1 <= param_2) {
    if (in_FPSCR_SZ == '\0') {
      in_xf5 = param_3;
    }
  }
  else {
    if (in_FPSCR_SZ == '\0') {
      param_2 = param_3;
    }
    in_xf5 = param_2;
  }
  if (in_FPSCR_SZ == '\0') {
    in_xf5 = in_fr1;
  }
  return in_xf5;
}


