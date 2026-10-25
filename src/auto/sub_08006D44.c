#include "global.h"

extern u8 gUnk_03000008[];
extern u8 gUnk_03000968[];

void sub_08006D44(void)

{
  u8 *puVar1;
  s32 iVar2;
  
  puVar1 = gUnk_03000008;
  if ((*(s32 *)(gUnk_03000008 + 8) < 1) || (*(s32 *)(gUnk_03000008 + 0x14) == 0)) {
    *(u32 *)(gUnk_03000008 + 0x14) = 0;
  }
  else {
    iVar2 = *(s32 *)(gUnk_03000008 + 8) + -1;
    *(s32 *)(gUnk_03000008 + 8) = iVar2;
    if (iVar2 == 0) {
      memcpy(*(u32 *)(puVar1 + 0x10),*(u32 *)(puVar1 + 4),0x200);
    }
    else {
      ((s32 (*)())(*(u32 *)gUnk_03000968))(puVar1);
    }
  }
  return;
}
