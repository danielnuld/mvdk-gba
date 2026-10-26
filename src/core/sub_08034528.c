#include "global.h"

extern u16 gUnk_03001710;

u32 sub_08034528(s32 x)
{
    s32 h = (s16)gUnk_03001710 >> 1;
    x >>= 8;
    if (x < h + 0x18)
        return 1;
    if (x > h + 0x6A)
        return 2;
    return 0;
}
