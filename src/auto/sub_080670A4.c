#include "global.h"

extern u8 gUnk_030006E0[];
extern u8 gUnk_086641E8[];
s32 sub_0804A748();

void sub_080670A4(s32 param_1)

{
  
  if ((*(s16 *)(param_1 + 4) == 0x10) && ((*(u8 *)(param_1 + 0xc) & 1) != 0)) {
    sub_0804A748(*(s32 *)gUnk_030006E0 + 0x6c,param_1,0x11,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E0 + 0x11),gUnk_086641E8);
  }
  return;
}
