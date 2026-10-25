#include "global.h"

extern u8 gUnk_03001A1C[];
s32 sub_08071E14();

void sub_08067170(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    if ((*(u32 *)gUnk_03001A1C & 0x4300) == 0) {
      *(u32 *)gUnk_03001A1C = *(u32 *)gUnk_03001A1C | 0x4300;
      sub_08071E14(0x12);
    }
  }
  return;
}
