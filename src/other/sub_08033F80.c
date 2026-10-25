#include "global.h"

extern u8 gUnk_030012A0[];
extern u8 gUnk_03001710[];
s32 sub_08033440();

void sub_08033F80(s16 param_1,s16 param_2)

{
  
  *(s16 *)gUnk_030012A0 = param_1 + *(s16 *)gUnk_030012A0;
  *(s16 *)gUnk_03001710 = param_2 + *(s16 *)gUnk_03001710;
  sub_08033440();
  return;
}
