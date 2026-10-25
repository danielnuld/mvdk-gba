#include "global.h"

extern u8 gUnk_03001730[];
extern u8 gUnk_03000C04[];
extern u8 gUnk_03000C0C[];

void sub_080088C4(void)

{
  u8 *puVar1;
  
  puVar1 = gUnk_03001730;
  *(u16 *)(gUnk_03001730 + 4) = 0;
  *(u16 *)puVar1 = 0;
  *(u16 *)(puVar1 + 8) = *(u16 *)gUnk_03000C04;
  *(u16 *)(puVar1 + 0xc) = 0;
  *(u16 *)(puVar1 + 6) = 0;
  *(u16 *)(puVar1 + 2) = 0;
  *(u16 *)(puVar1 + 10) = *(u16 *)gUnk_03000C0C;
  *(u16 *)(puVar1 + 0xe) = 0;
  return;
}
