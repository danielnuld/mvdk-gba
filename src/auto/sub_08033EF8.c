#include "global.h"

extern u8 gUnk_030012FC[];
void sub_08034138();

void sub_08033EF8(s32 param_1)

{
  u8 *puVar1;
  
  puVar1 = gUnk_030012FC;
  *(s32 *)gUnk_030012FC = param_1;
  if (param_1 == 0) {
    *(u8 **)puVar1 = sub_08034138;
  }
  return;
}
