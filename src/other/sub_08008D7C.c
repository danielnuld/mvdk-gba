#include "global.h"

extern u8 gUnk_0400000A[];
extern u8 gUnk_03000A0C[];
s32 sub_080062D0();
s32 sub_08006A00();
s32 sub_080720AC();

void sub_08008D7C(void)

{
  
  *(u16 *)gUnk_0400000A = *(u16 *)gUnk_03000A0C;
  sub_080062D0();
  sub_080720AC();
  sub_08006A00();
  return;
}
