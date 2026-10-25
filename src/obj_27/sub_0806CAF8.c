#include "global.h"

extern u8 gUnk_030006E4[];
extern u8 gUnk_08668D38[];
s32 sub_0804A748();

void sub_0806CAF8(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,0xb,*(u8 *)(param_1 + 0x40) ^ 1,
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x12),gUnk_08668D38);
  }
  return;
}
