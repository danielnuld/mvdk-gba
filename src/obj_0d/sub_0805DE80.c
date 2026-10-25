#include "global.h"

extern u8 gUnk_030004E9[];
extern u8 gUnk_086622A8[];
s32 sub_0804A644();

void sub_0805DE80(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A644(param_1,10,0,*gUnk_030004E9,gUnk_086622A8);
  }
  return;
}
