#include "global.h"

extern u8 gUnk_03001C40[];
extern u8 gUnk_030006B9[];
extern u8 gUnk_08663C88[];
s32 sub_0804A644();

void sub_080638E0(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    *(s16 *)gUnk_03001C40 = *(s16 *)gUnk_03001C40 + 0x100;
    sub_0804A644(param_1,0x14,*(u8 *)(param_1 + 0x40),*gUnk_030006B9,gUnk_08663C88);
  }
  return;
}
