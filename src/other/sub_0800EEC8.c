#include "global.h"

extern u8 gUnk_03000A10[];
s32 sub_08071990();

void sub_0800EEC8(u8 param_1)

{
  u8 *puVar1;
  u8 *pbVar2;
  
  puVar1 = gUnk_03000A10;
  pbVar2 = gUnk_03000A10 + 0x37;
  *pbVar2 = param_1 | *pbVar2;
  if (puVar1[0x38] == 0) {
    sub_08071990(0x1b,8,0x10,0x40,0,0x80,0);
  }
  puVar1[0x38] = *pbVar2;
  return;
}
