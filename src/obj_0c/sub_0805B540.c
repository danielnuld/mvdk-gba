#include "global.h"

extern u8 gUnk_03000480[];
extern u8 gUnk_08661EB8[];
s32 sub_0804A644();
s32 sub_0805AD54();

void sub_0805B540(s32 param_1)

{
  s8 cVar1;
  
  cVar1 = sub_0805AD54();
  if ((cVar1 == '\0') && (((*(u32 *)(param_1 + 0x5c) & 0xf0) >> 4 & 4) != 0)) {
    sub_0804A644(param_1,0x11,*(u8 *)(param_1 + 0x40),*gUnk_03000480,gUnk_08661EB8);
    *(u32 *)(param_1 + 0x5c) = 0x100000;
  }
  return;
}
