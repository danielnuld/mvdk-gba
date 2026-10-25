#include "global.h"

extern u8 gUnk_03000924[];
s32 sub_08034854();

void sub_080069E8(void)

{
  u8 *puVar1;
  u32 uVar2;
  
  puVar1 = gUnk_03000924;
  uVar2 = sub_08034854(0x438);
  *(u32 *)puVar1 = uVar2;
  return;
}
