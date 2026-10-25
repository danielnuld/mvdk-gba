#include "global.h"

s32 sub_08039B64();

void sub_08059480(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_08039B64(*(u8 *)(param_1 + 0x3d));
  }
  return;
}
