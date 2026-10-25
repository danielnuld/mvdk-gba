#include "global.h"

extern u8 gUnk_03001938[];
extern u8 gUnk_030006E4[];
extern u8 gUnk_086691BC[];
s32 sub_0804A748();

void sub_0806CD84(s32 param_1)

{
  
  *(u32 *)(param_1 + 0x5c) = *(u32 *)(param_1 + 0x5c) | 0x900000;
  if (*(s16 *)(param_1 + 0x54) == 1) {
    *(u32 *)gUnk_03001938 = *(u32 *)gUnk_03001938 | 0x400;
  }
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,7,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x10),gUnk_086691BC);
  }
  return;
}
