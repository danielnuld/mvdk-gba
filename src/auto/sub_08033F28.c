#include "global.h"

extern u8 gUnk_04000202[];
extern u8 gUnk_0300171C[];

void sub_08033F28(void)

{
  *(u16 *)gUnk_04000202 = 2;
  *(u16 *)gUnk_0300171C = 2;
  return;
}
