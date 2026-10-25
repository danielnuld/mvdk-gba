#include "global.h"

extern u8 gUnk_03000D84[];
extern u8 gUnk_03000D68[];

void sub_0802CF08(void)

{
  *gUnk_03000D84 = 0;
  *(u16 *)gUnk_03000D68 = 0;
  return;
}
