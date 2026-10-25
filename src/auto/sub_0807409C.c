#include "global.h"



void sub_0807409C(u8 *param_1,u8 *param_2,s32 param_3)

{
  s32 iVar1;
  
  iVar1 = param_3 + -1;
  if (param_3 != 0) {
    do {
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != -1);
  }
  return;
}
