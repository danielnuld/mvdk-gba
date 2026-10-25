#include "global.h"

extern u8 gUnk_030006E0[];
extern u8 gUnk_086641E8[];
s32 sub_0804A748();

void sub_08066FF8(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A748(*(s32 *)gUnk_030006E0 + 0x6c,param_1,0xc,0,
                 *(u8 *)(*(s32 *)gUnk_030006E0 + 0x11),gUnk_086641E8);
  }
  return;
}
