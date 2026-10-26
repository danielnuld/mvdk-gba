#include "global.h"

extern u8 gUnk_030008E8;

void sub_0800667C(s32 x, s32 y, s32 w, s32 h, u16 *base, s32 unused, u16 val)
{
    s32 xx;

    h += y;
    w += x;
    for (; y < h; y++) {
        for (xx = x; xx < w; xx++) {
            s32 a = ((((y >> 5) << (gUnk_030008E8 + 5)) + (y & 0x1f)) << 5);
            s32 b = ((xx >> 5) << 10) + (xx & 0x1f);
            base[a + b] = val;
        }
    }
}
