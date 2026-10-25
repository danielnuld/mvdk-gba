#include "global.h"

s32 sub_08006C5C();

void sub_08006B04(s32 param_1,u32 param_2)

{
  s32 iVar1;
  s32 iVar2;
  
  iVar2 = *(s32 *)(param_1 + 0x20) >> 0xb;
  iVar1 = *(s32 *)(param_1 + 0x24) >> 0xb;
  sub_08006C5C(iVar2,iVar1,iVar2 + (u32)(*(u8 *)(*(s32 *)(param_1 + 0x84) + 1) >> 3),
               iVar1 + (u32)(*(u8 *)(*(s32 *)(param_1 + 0x84) + 2) >> 3),param_2);
  return;
}
