#include "global.h"

extern u8 gUnk_03000008[];
extern u8 gUnk_03000968[];
extern u8 sub_080003D0[];

void sub_08006CF0(u32 param_1,u32 param_2)

{
  u8 *puVar1;
  
  puVar1 = gUnk_03000008;
  *(u32 *)gUnk_03000008 = param_1;
  *(u32 *)(puVar1 + 4) = param_2;
  *(u32 *)(puVar1 + 0x14) = 0;
  if (*(s32 *)(puVar1 + 0x10) != 0) {
    memcpy(*(s32 *)(puVar1 + 0x10),param_1,0x200);
    *(u8 **)gUnk_03000968 = sub_080003D0;
  }
  return;
}
