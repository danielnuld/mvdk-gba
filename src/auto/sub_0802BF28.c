#include "global.h"

extern u8 gUnk_04000200[];
extern u8 gUnk_04000005[];
extern u8 gUnk_04000004[];
extern u8 gUnk_040000BA[];
extern u8 gUnk_03000CB0[];
void sub_0802C080();

void sub_0802BF28(void)

{
  u8 *puVar1;
  
  *(u16 *)gUnk_04000200 = *(u16 *)gUnk_04000200 | 4;
  *gUnk_04000005 = 0;
  *(u16 *)gUnk_04000004 = *(u16 *)gUnk_04000004 | 0x20;
  *(u16 *)gUnk_040000BA = 0;
  puVar1 = gUnk_03000CB0;
  gUnk_03000CB0[4] = 0xe3;
  *(u8 **)puVar1 = sub_0802C080;
  *(u8 **)(puVar1 + 8) = puVar1;
  return;
}
