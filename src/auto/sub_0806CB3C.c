#include "global.h"

extern u8 gUnk_030006E4[];
s32 sub_08039B64();

void sub_0806CB3C(s32 param_1)

{
  
  if (*(s16 *)(*(s32 *)(*(s32 *)gUnk_030006E4 + 0xc) + 4) == 6) {
    sub_08039B64(*(u8 *)(param_1 + 0x3d));
  }
  return;
}
