#include "global.h"

extern u8 gUnk_030006E4[];
extern u8 gUnk_08668D38[];
s32 sub_08039B64();
s32 sub_0804A748();

void sub_0806C988(s32 param_1)

{
  s32 iVar1;
  
  iVar1 = *(s32 *)gUnk_030006E4;
  if (*(s16 *)(*(s32 *)(iVar1 + 8) + 4) == 6) {
    if (*(s32 *)(param_1 + 0x20) < *(s32 *)(*(s32 *)(iVar1 + 8) + 0x20) + 0x1000) {
      sub_08039B64(*(u8 *)(param_1 + 0x3d));
    }
    else {
      sub_0804A748(iVar1 + 0x18,param_1,6,*(u8 *)(param_1 + 0x40),
                   *(u8 *)(iVar1 + 0x12),gUnk_08668D38);
    }
  }
  return;
}
