#include "global.h"

extern u8 gUnk_03001C18[];
s32 sub_08034854();

void sub_0805727C(void)

{
  u8 *puVar1;
  u32 uVar2;
  
  puVar1 = gUnk_03001C18;
  uVar2 = sub_08034854(0x280);
  *(u32 *)puVar1 = uVar2;
  return;
}
