#include "global.h"

extern u8 gUnk_030006E4[];
extern u8 gUnk_08668D38[];
s32 sub_0804A748();

void sub_0806CB60(s32 param_1)

{
  
  if (((*(u32 *)(param_1 + 0x5c) & 0xf0) >> 4 & 4) != 0) {
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,0xd,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x12),gUnk_08668D38);
    *(u32 *)(param_1 + 0x5c) = *(u32 *)(param_1 + 0x5c) | 0x100000;
  }
  return;
}
