#include "global.h"

extern u8 gUnk_040000BA[];
extern u8 gUnk_03000CB0[];

void sub_0802BFA4(void)

{
  u8 *puVar1;
  
  *(u16 *)gUnk_040000BA = 0;
  puVar1 = gUnk_03000CB0;
  *(u8 **)(gUnk_03000CB0 + 0x6c) = gUnk_03000CB0;
  *(u8 **)(puVar1 + 8) = puVar1;
  *(u32 *)(puVar1 + 100) = 1;
  return;
}
