#include "global.h"

extern u8 gUnk_030019AC[];
extern u8 gUnk_03001A1C[];
s32 sub_0805FC7C();

void sub_08061140(s32 param_1)

{
  
  if ((*(s32 *)(param_1 + 0x4c) == 0) ||
     (*(u32 *)(*(s32 *)gUnk_030019AC + 0x4c) == (u32)*(u8 *)(param_1 + 0x3d))) {
    if ((*(u32 *)gUnk_03001A1C & 0x10000000) == 0) {
      sub_0805FC7C();
    }
    *(u32 *)(param_1 + 0x4c) = 0xffffffff;
    *(u32 *)(*(s32 *)gUnk_030019AC + 0x4c) = 0xffffffff;
  }
  return;
}
