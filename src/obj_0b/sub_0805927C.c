#include "global.h"

extern u8 gUnk_030003C9[];
extern u8 gUnk_086604B8[];
s32 sub_0804A644();

void sub_0805927C(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A644(param_1,0xb,0,*gUnk_030003C9,gUnk_086604B8);
  }
  return;
}
