#include "global.h"

extern u8 gUnk_030000B4[];
extern u8 gUnk_03000BF0[];
extern u8 gUnk_03000B58[];
extern u8 gUnk_03000BF8[];
extern u8 gUnk_03000B74[];
extern u8 gUnk_03000BEC[];
extern u8 gUnk_030000B6[];
s32 sub_0800F02C();

void sub_0801BE34(void)

{
  
  *gUnk_030000B4 = 0;
  *gUnk_03000BF0 = *gUnk_03000B58;
  *gUnk_03000BF8 = *gUnk_03000B74;
  *gUnk_03000BEC = 0;
  *(u16 *)gUnk_030000B6 = 0;
  sub_0800F02C();
  return;
}
