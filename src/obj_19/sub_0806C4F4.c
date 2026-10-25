#include "global.h"

extern u8 gUnk_030006E4[];
extern u8 gUnk_086660E0[];
s32 sub_0804A748();

void sub_0806C4F4(s32 param_1)

{
  s32 iVar1;
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    iVar1 = *(s32 *)gUnk_030006E4;
    sub_0804A748(iVar1 + 0x18,param_1,7,*(u8 *)(param_1 + 0x40),*(u8 *)(iVar1 + 0x11),
                 gUnk_086660E0 + (u32)*(u8 *)(iVar1 + 0x1ac) * 0xaf0);
  }
  return;
}
