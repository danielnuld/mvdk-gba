#include "global.h"

extern u8 gUnk_03000280[];
extern u8 gUnk_03000280[];
extern u8 gUnk_0807DC8C[];
s32 CpuSet();
s32 sub_08034790();

void sub_08031978(s32 param_1)

{
  u8 *puVar1;
  
  if (param_1 == 0) {
    *(u32 *)gUnk_03000280 = 0;
  }
  else {
    *(u32 *)gUnk_03000280 = 1;
    puVar1 = gUnk_0807DC8C;
    CpuSet(param_1,*(u32 *)gUnk_0807DC8C,0x14);
    sub_08034790(param_1 + 0x28,*(s32 *)puVar1 + 0x28,0);
  }
  return;
}
