#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0800F02C(void)

{
  u8 *puVar1;
  
  puVar1 = gUnk_03000A10;
  gUnk_03000A10[0xd6] = 1;
  puVar1[0x120] = 0;
  puVar1[0x121] = 0;
  puVar1[0x122] = 0;
  puVar1[0x123] = 0;
  puVar1[0x124] = 0;
  return;
}
