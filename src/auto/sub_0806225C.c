#include "global.h"

extern u8 gUnk_030006AC[];
extern u8 gUnk_03000684[];
extern u8 gUnk_03000688[];
extern u8 gUnk_08663728[];

void sub_0806225C(void)

{
  *(u16 *)gUnk_030006AC = 0;
  *(u16 *)gUnk_03000684 = 3;
  *(u8 **)gUnk_03000688 = gUnk_08663728;
  return;
}
