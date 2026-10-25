#include "global.h"

extern u8 gUnk_030019AC[];
extern u8 gUnk_030006E4[];
extern u8 gUnk_08668D38[];
s32 sub_0804A748();

void sub_0806C934(s32 param_1)

{
  
  if ((*(s16 *)(*(s32 *)gUnk_030019AC + 4) == 0x1e6) && (0x1e < *(s16 *)(param_1 + 0x54))) {
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,5,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x12),gUnk_08668D38);
  }
  return;
}
