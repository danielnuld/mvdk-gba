#include "global.h"

extern u8 gUnk_030009C0[];
s32 sub_080088F0();

void sub_080323CC(void)

{
  u8 *puVar1;
  u32 uVar2;
  
  puVar1 = gUnk_030009C0;
  uVar2 = *(u32 *)gUnk_030009C0;
  *(u32 *)gUnk_030009C0 = 0xd;
  sub_080088F0();
  *(u32 *)puVar1 = uVar2;
  return;
}
