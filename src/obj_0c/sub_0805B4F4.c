#include "global.h"

extern u8 gUnk_03001A1C[];
s32 sub_0805A304();
s32 sub_0805A594();

void sub_0805B4F4(s32 param_1)

{
  s8 cVar1;
  
  cVar1 = sub_0805A304();
  if (((cVar1 == '\0') || ((*(u32 *)gUnk_03001A1C & 0x20000000) == 0)) &&
     ((*(u8 *)(param_1 + 0xc) & 1) != 0)) {
    sub_0805A594(param_1);
  }
  return;
}
