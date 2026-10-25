#include "global.h"

extern u8 gUnk_0300042F[];
extern u8 gUnk_08660EA8[];
s32 sub_0804A644();

void sub_0805B488(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A644(param_1,0x13,0,*gUnk_0300042F,gUnk_08660EA8);
  }
  return;
}
