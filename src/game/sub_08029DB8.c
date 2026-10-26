#include "gba.h"

extern u8 gUnk_03000110;
extern u8 gUnk_03000C28;

void sub_08029DB8(void)
{
    *(volatile u16 *)0x04000000 |= 0x8000;
    *(volatile u16 *)0x04000048 = 0x1010;
    *(volatile u16 *)0x0400004A = 0x103F;
    *(volatile u16 *)0x04000050 = 0xFF;
    REG_BLDALPHA = 0;
    gUnk_03000110 = 0x1F;
    REG_BLDY = 0x1F;
    gUnk_03000C28 = 0;
}
