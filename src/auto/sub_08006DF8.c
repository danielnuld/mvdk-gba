#include "global.h"

extern u8 gUnk_03000B64[];
extern u8 gUnk_03000B78[];
extern u8 gUnk_030009C4[];
s32 sub_08006FF0();
s32 sub_08033C38();
s32 sub_08033CE0();

void sub_08006DF8(void)

{
  
  sub_08033CE0();
  *gUnk_03000B64 = 0;
  *gUnk_03000B78 = 0;
  *(u32 *)gUnk_030009C4 = 0x22;
  sub_08033C38();
  sub_08006FF0();
  return;
}
