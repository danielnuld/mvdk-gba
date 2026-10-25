#include "global.h"

extern u8 gUnk_030018C0[];

void sub_08038280(void)

{
  u8 *puVar1;
  
  puVar1 = gUnk_030018C0;
  *(u32 *)(gUnk_030018C0 + 0x34) = 3;
  *(u32 *)(puVar1 + 0x4c) = 0;
  *(u32 *)(puVar1 + 0x48) = 0;
  return;
}
