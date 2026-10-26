#include "gba.h"

extern u8 gUnk_03000110;
extern u8 gUnk_03000111;

void sub_08029D80(void)
{
    gUnk_03000110 = 0x1F;
    gUnk_03000111 = 0;
    *(volatile u16 *)0x04000000 &= 0x7FFF;
    REG_BLDCNT = 0xFF;
    REG_BLDY = 0x1F;
}
