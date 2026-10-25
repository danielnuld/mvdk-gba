#include "global.h"

extern u8 gUnk_04000202[];
extern u8 gUnk_0300171C[];

void sub_08033F6C(void)

{
  *(u16 *)gUnk_04000202 = 4;
  *(u16 *)gUnk_0300171C = 4;
  return;
}
