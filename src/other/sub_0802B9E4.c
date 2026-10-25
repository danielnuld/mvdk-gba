#include "global.h"

extern u8 gUnk_03000C30[];
s32 sub_08034854();

void sub_0802B9E4(void)

{
  u8 *puVar1;
  u32 uVar2;
  
  uVar2 = sub_08034854(0x1e0);
  puVar1 = gUnk_03000C30;
  *(u32 *)(gUnk_03000C30 + 4) = uVar2;
  *(u32 *)puVar1 = 0;
  return;
}
