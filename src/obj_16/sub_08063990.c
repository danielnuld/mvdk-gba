#include "global.h"

extern u8 gUnk_030006B9[];
extern u8 gUnk_08663C88[];
s32 sub_0804A644();
s32 sub_08062D8C();

void sub_08063990(s32 param_1)

{
  s8 cVar1;
  
  cVar1 = sub_08062D8C();
  if ((cVar1 == '\0') && ((*(u8 *)(param_1 + 0xc) & 1) != 0)) {
    sub_0804A644(param_1,0xc,0,*gUnk_030006B9,gUnk_08663C88);
  }
  return;
}
