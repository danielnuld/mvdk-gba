#include "global.h"

extern u8 gUnk_030006DE[];
extern u8 gUnk_030006B0[];
extern u8 gUnk_030006B4[];
extern u8 gUnk_08663C70[];

void sub_0806360C(void)

{
  *(u16 *)gUnk_030006DE = 0;
  *(u16 *)gUnk_030006B0 = 1;
  *(u8 **)gUnk_030006B4 = gUnk_08663C70;
  return;
}
