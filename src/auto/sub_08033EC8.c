#include "global.h"

extern u8 gUnk_04000202[];
extern u8 gUnk_03001700[];

void sub_08033EC8(void)

{
  *(u16 *)gUnk_04000202 = 1;
  *(s16 *)gUnk_03001700 = *(s16 *)gUnk_03001700 + 1;
  return;
}
