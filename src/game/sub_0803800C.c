#include "global.h"

extern u8 gUnk_030017A0[];

void sub_0803800C(void)
{
    *(volatile u16 *)0x4000208 = 0;
    *(volatile u16 *)0x4000200 &= 0xFF3F;
    *(volatile u16 *)0x4000208 = 1;
    *(volatile u16 *)0x4000128 = 0x2003;
    *(volatile u32 *)0x400010C = 0xB1FC;
    *(volatile u16 *)0x4000202 = 0xC0;
    gUnk_030017A0[8] = 0;
}
