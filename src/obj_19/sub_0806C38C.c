#include "global.h"

extern u8 gUnk_030006E4[];
extern u8 gUnk_08665968[];
s32 sub_0804A748();

void sub_0806C38C(s32 param_1)

{
  u8 uVar1;
  u8 uVar2;
  
  if ((*(u8 *)(param_1 + 0xc) & 2) != 0) {
    uVar1 = *(u8 *)(param_1 + 0x3c);
    uVar2 = *(u8 *)(param_1 + 2);
    *(u8 *)(param_1 + 0xc) = 0;
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,4,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x13),gUnk_08665968);
    *(u8 *)(param_1 + 2) = uVar2;
    *(u8 *)(param_1 + 0x3c) = uVar1;
  }
  return;
}
