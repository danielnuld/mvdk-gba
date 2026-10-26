#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0800F070(u8 a)
{
    if (a != gUnk_03000A10[0x122]) {
        gUnk_03000A10[0x120] = 0;
        gUnk_03000A10[0x121] = 0;
    }
    gUnk_03000A10[0x122] = a;
}
