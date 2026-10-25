#include "global.h"

extern u8 gUnk_0300068D[];
extern u8 gUnk_086637A0[];
s32 sub_0804A644();
s32 sub_08061AD0();

void sub_080624D4(s32 param_1)

{
  s8 cVar1;
  
  cVar1 = sub_08061AD0();
  if ((cVar1 == '\0') && ((*(u8 *)(param_1 + 0xc) & 1) != 0)) {
    sub_0804A644(param_1,0xc,0,*gUnk_0300068D,gUnk_086637A0);
  }
  return;
}
