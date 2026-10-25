#include "global.h"

extern u8 gUnk_030019A0[];

void sub_0802B984(void)

{
  *(u32 *)gUnk_030019A0 = *(u32 *)gUnk_030019A0 | 0x10000;
  return;
}
