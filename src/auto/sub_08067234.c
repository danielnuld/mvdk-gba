#include "global.h"

s32 sub_08039B64();

void sub_08067234(s32 param_1)

{
  
  if (0x130 < (*(s32 *)(param_1 + 0x20) >> 8) + 0x20U) {
    sub_08039B64(*(u8 *)(param_1 + 0x3d));
  }
  return;
}
