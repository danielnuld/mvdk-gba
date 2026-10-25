#include "global.h"

extern u8 gUnk_030009C4[];
extern u8 gUnk_030009CC[];
extern u8 gUnk_03000024[];

void sub_08007154(void)

{
  *(u32 *)gUnk_030009C4 = *(u32 *)gUnk_030009CC;
  *(u32 *)gUnk_03000024 = 1;
  return;
}
