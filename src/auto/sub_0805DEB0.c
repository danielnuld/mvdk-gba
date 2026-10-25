#include "global.h"

extern u8 gUnk_030004E9[];
extern u8 gUnk_086622A8[];
s32 sub_0804A644();
s32 sub_0805C718();

void sub_0805DEB0(s32 param_1)

{
  s8 cVar1;
  
  cVar1 = sub_0805C718();
  if ((cVar1 == '\0') && ((*(u8 *)(param_1 + 0xc) & 1) != 0)) {
    sub_0804A644(param_1,0xc,0,*gUnk_030004E9,gUnk_086622A8);
  }
  return;
}
