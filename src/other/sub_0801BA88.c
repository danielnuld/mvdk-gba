#include "global.h"

extern u8 gUnk_03000BE0[];
extern u8 gUnk_030009C4[];
s32 sub_08008238();
s32 sub_08029C20();
s32 sub_0802D468();

void sub_0801BA88(void)

{
  u8 *puVar1;
  s32 iVar2;
  
  sub_08029C20();
  puVar1 = gUnk_03000BE0;
  iVar2 = *(s32 *)gUnk_03000BE0;
  *(u32 *)gUnk_03000BE0 = iVar2 + 1U;
  if (0xb4 < iVar2 + 1U) {
    sub_0802D468(3,0x17,7,0);
    *(u32 *)gUnk_030009C4 = 0x1e;
  }
  sub_08008238();
  *(u32 *)puVar1 = (u32)*(u16 *)puVar1;
  return;
}
