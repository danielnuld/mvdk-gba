#include "global.h"

extern u32 gUnk_03001714;

void sub_08033C38(void)
{
    *(volatile u16 *)0x04000208 = 0;
    *(volatile u16 *)0x04000200 |= 0x20;
    gUnk_03001714 = 0;
    *(volatile u32 *)0x04000108 = 0x800000;
    *(volatile u32 *)0x0400010C = 0x840000;
    *(volatile u16 *)0x04000208 = 1;
}
