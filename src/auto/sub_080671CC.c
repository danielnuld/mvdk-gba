#include "global.h"

extern u8 gUnk_030006E0[];
extern u8 gUnk_08664FE4[];
extern u8 gUnk_030006E0[];
s32 sub_080410B4();
s32 sub_0804110C();
s32 sub_0804A748();
s32 sub_08071E14();

void sub_080671CC(s32 param_1)

{
  
  if (*(s32 *)(param_1 + 0x20) >> 8 == 0x58) {
    sub_08071E14(0x99);
    sub_080410B4(*(u8 *)(param_1 + 0x3d),0x9a,0);
    sub_0804A748(*(s32 *)gUnk_030006E0 + 0x6c,param_1,1,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E0 + 0x68),gUnk_08664FE4);
  }
  else {
    sub_0804110C(*(u8 *)(param_1 + 0x3d),*(u32 *)(*(s32 *)gUnk_030006E0 + 100));
  }
  return;
}
