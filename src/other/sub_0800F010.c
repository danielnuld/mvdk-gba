#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0800F010(void)

{
  u8 *puVar1;
  
  puVar1 = gUnk_03000A10;
  gUnk_03000A10[0x7c] = 0;
  puVar1[0x7d] = 0;
  puVar1[0x7b] = 1;
  return;
}
