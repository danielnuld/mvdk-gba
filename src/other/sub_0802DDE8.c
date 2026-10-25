#include "global.h"

extern u8 gUnk_030001B4[];
s32 sub_0802EE54();
s32 sub_08034898();
s32 sub_080382A8();

void sub_0802DDE8(void)

{
  
  sub_080382A8();
  sub_08034898(3);
  *(u32 *)gUnk_030001B4 = 0;
  sub_0802EE54();
  return;
}
