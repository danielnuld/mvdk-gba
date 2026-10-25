#include "global.h"

extern u8 gUnk_0300068D[];
extern u8 gUnk_086637A0[];
s32 sub_0804A644();

void sub_080624A4(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A644(param_1,10,0,*gUnk_0300068D,gUnk_086637A0);
  }
  return;
}
