#include "global.h"

extern u8 gUnk_03001F10[];

void sub_0807220C(s32 param_1)

{
  u8 *puVar1;
  
  puVar1 = gUnk_03001F10;
  *(u8 *)(*(s32 *)gUnk_03001F10 + 1) = *(u8 *)(*(s32 *)gUnk_03001F10 + 1) & 0xef;
  *(u8 *)(*(s32 *)puVar1 + 1) = (u8)(param_1 << 4) | *(u8 *)(*(s32 *)puVar1 + 1);
  return;
}
