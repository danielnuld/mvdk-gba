#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0800EFD8(u32 a, u32 b, u8 c)
{
    if (gUnk_03000A10[0x44] == 0) {
        *(u32 *)&gUnk_03000A10[0x3C] = a;
        *(u32 *)&gUnk_03000A10[0x40] = b;
    }
    gUnk_03000A10[0x44] = c;
}
