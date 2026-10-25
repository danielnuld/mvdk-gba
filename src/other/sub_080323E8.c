#include "global.h"

extern u8 gUnk_03000B78[];
extern u8 gUnk_03001A00[];
s32 sub_0800F060();

void sub_080323E8(void)

{
  
  *gUnk_03000B78 = 0;
  *gUnk_03001A00 = 1;
  sub_0800F060();
  return;
}
