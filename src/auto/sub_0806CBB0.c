#include "global.h"

s32 sub_08039B64();

void sub_0806CBB0(s32 param_1)

{
  
  if (0x100 < (*(s32 *)(param_1 + 0x20) >> 8) + 0x10U) {
    sub_08039B64(*(u8 *)(param_1 + 0x3d));
  }
  return;
}
