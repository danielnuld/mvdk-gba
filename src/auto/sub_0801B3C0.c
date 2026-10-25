#include "global.h"

extern u8 gUnk_03000098[];
extern u8 gUnk_03000BDC[];
extern u8 gUnk_0300009C[];

void sub_0801B3C0(void)

{
  *(u32 *)gUnk_03000098 = 0;
  *gUnk_03000BDC = 0;
  *(u32 *)gUnk_0300009C = 0;
  return;
}
