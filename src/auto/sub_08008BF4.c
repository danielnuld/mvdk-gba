#include "global.h"

extern u8 gUnk_030009C4[];
extern u8 gUnk_030009C0[];
s32 sub_08071C6C();
s32 sub_080720AC();
s32 sub_080720E4();

void sub_08008BF4(void)

{
  
  if ((*(s32 *)gUnk_030009C4 - 0x10U < 2) || (*(s32 *)gUnk_030009C4 == 0x21)) {
    sub_080720E4();
  }
  else {
    sub_08071C6C(0x16);
    if ((*(s32 *)gUnk_030009C0 != 5) && (*(s32 *)gUnk_030009C0 != 2)) {
      sub_080720AC();
    }
  }
  return;
}
