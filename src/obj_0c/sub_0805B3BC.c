#include "global.h"

extern u8 gUnk_03000428[];
extern u8 gUnk_0300042C[];
s32 sub_0805A594();

void sub_0805B3BC(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    *(u16 *)gUnk_03000428 = 0;
    *(u16 *)gUnk_0300042C = 3;
    sub_0805A594(param_1);
  }
  return;
}
