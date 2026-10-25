#include "global.h"

extern u8 gUnk_030006B9[];
extern u8 gUnk_08663C88[];
s32 sub_0804A644();

void sub_08063960(s32 param_1)

{
  
  if ((*(u8 *)(param_1 + 0xc) & 1) != 0) {
    sub_0804A644(param_1,10,0,*gUnk_030006B9,gUnk_08663C88);
  }
  return;
}
