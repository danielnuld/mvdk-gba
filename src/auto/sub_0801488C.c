#include "global.h"

extern u8 gUnk_03000B50[];
s32 sub_0802A164();

void sub_0801488C(void)

{
  
  if (*gUnk_03000B50 == '\x01') {
    sub_0802A164();
  }
  return;
}
