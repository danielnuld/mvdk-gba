#include "global.h"

extern u8 gUnk_030006E0[];
extern u8 gUnk_086641E8[];
s32 sub_0804A748();

void sub_08067030(s32 param_1)

{
  u8 *puVar1;
  u32 uVar2;
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    *(u32 *)(param_1 + 0x4c) = 0xffffffff;
    puVar1 = gUnk_030006E0;
    sub_0804A748(*(s32 *)gUnk_030006E0 + 0x6c,param_1,4,*(u8 *)(param_1 + 0x40),
                 *(u8 *)(*(s32 *)gUnk_030006E0 + 0x11),gUnk_086641E8);
    *(u8 *)(*(s32 *)puVar1 + 0x7d) = 0;
    *(u8 *)(*(s32 *)puVar1 + 0x7e) = 0;
    if (*(s8 *)(param_1 + 0x34) == '\x03') {
      uVar2 = 0x7800;
    }
    else {
      if (*(s8 *)(param_1 + 0x34) != '\x02') {
        return;
      }
      uVar2 = 0xd800;
    }
    *(u32 *)(param_1 + 0x24) = uVar2;
  }
  return;
}
