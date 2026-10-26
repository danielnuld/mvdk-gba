#include "global.h"

extern u16 gUnk_04000050;

void sub_0801B2CC(u32 v)
{
    u32 a = (v & 0xF00) >> 8;
    u32 b = (v & 0xF000) >> 12;

    if (a == 0xF && b == 0)
        a = 0x10;
    else if (a == 0 && b == 0xF)
        b = 0x10;
    *(u16 *)0x04000050 = 0x3F40;
    *(u16 *)0x04000052 = b | (a << 8);
}
