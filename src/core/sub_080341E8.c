#include "global.h"

extern u16 gUnk_03001710;
extern u16 gUnk_0300170C;
extern u16 gUnk_030012F4;

u32 sub_080341E8(u16 x)
{
    u32 r = 0;
    gUnk_03001710 = x;
    if ((s16)gUnk_03001710 < 0) {
        gUnk_03001710 = 0;
        r = 1;
    }
    if (((s16)gUnk_03001710 >> 1) + 0xA0 >= *(s16 *)&gUnk_0300170C) {
        gUnk_03001710 = (gUnk_0300170C - 0xA0) * 2;
        r = 1;
    }
    gUnk_030012F4 = (s16)gUnk_03001710 >> 1;
    return r;
}
