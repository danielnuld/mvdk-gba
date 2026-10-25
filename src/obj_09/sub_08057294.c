#include "global.h"

extern u8 gUnk_030009F4[];
extern u8 gUnk_080572B5[];
extern u8 gUnk_030009F8[];
void sub_08057324();

void sub_08057294(void)

{
  *(u8 **)gUnk_030009F4 = gUnk_080572B5;
  *(u8 **)gUnk_030009F8 = sub_08057324;
  return;
}
