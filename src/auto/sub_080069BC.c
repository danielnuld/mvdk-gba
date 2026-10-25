#include "global.h"

extern u8 gUnk_03000964[];
extern u8 sub_08000430[];
s32 CpuSet();
s32 sub_08034854();

void sub_080069BC(void)

{
  u32 uVar1;
  
  uVar1 = sub_08034854(700);
  CpuSet(sub_08000430,uVar1,0x15e);
  *(u32 *)gUnk_03000964 = uVar1;
  return;
}
