#include "global.h"

extern u8 gUnk_030006E4[];
extern u8 gUnk_08668D38[];
s32 sub_0804A748();

void sub_0806A180(s32 param_1)

{
  s32 iVar1;
  
  iVar1 = *(s32 *)(param_1 + 0x20);
  if ((((iVar1 == 0x2400) && (0x5e < *(s16 *)(param_1 + 0x54))) ||
      ((iVar1 == 0x2c00 && (99 < *(s16 *)(param_1 + 0x54))))) ||
     ((((iVar1 == 0x3400 && (0x77 < *(s16 *)(param_1 + 0x54))) ||
       ((iVar1 == 0xac00 && (0x6a < *(s16 *)(param_1 + 0x54))))) ||
      (((iVar1 == 0xb400 && (0x72 < *(s16 *)(param_1 + 0x54))) ||
       ((iVar1 == 0xbc00 && (0x65 < *(s16 *)(param_1 + 0x54))))))))) {
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,1,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x12),gUnk_08668D38);
  }
  return;
}
