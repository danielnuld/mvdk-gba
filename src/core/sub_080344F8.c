#include "global.h"

extern u16 gUnk_030012A0;

u32 sub_080344F8(s32 x)
{
    s32 h = (s16)gUnk_030012A0 >> 1;
    x >>= 8;
    if (x < h + 0x40)
        return 1;
    if (x > h + 0xB0)
        return 1;
    return 0;
}
