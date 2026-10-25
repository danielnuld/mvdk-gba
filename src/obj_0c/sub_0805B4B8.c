#include "global.h"

extern u8 gUnk_0300042F[];
extern u8 gUnk_08660EA8[];
s32 sub_0804A644();
s32 sub_0805A304();

void sub_0805B4B8(s32 param_1)

{
  s8 cVar1;
  
  cVar1 = sub_0805A304();
  if ((cVar1 == '\0') && ((*(u8 *)(param_1 + 0xc) & 1) != 0)) {
    sub_0804A644(param_1,0x15,0,*gUnk_0300042F,gUnk_08660EA8);
  }
  return;
}
