#include "global.h"

extern u8 gUnk_03001A1C[];
extern u8 gUnk_03001968[];
extern u8 gUnk_030006E4[];
extern u8 gUnk_086691BC[];
s32 sub_0804A748();

void sub_0806CEB8(u16 *param_1)

{
  
  if ((*(u8 *)(param_1 + 6) & 1) != 0) {
    *(u32 *)gUnk_03001A1C = *(u32 *)gUnk_03001A1C | 0x300;
    *(u32 *)gUnk_03001968 = (u32)*param_1;
    sub_0804A748(*(s32 *)gUnk_030006E4 + 0x18,param_1,0xb,*(u8 *)(param_1 + 0x20),
                 *(u8 *)(*(s32 *)gUnk_030006E4 + 0x10),gUnk_086691BC);
  }
  return;
}
