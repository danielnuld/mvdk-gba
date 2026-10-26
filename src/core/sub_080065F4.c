#include "global.h"

extern u8 gUnk_030008E8;

void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val)
{
    s32 y = p[1];
    s32 xx;

    h += y;
    w += p[0];
    for (; y < h; y++) {
        for (xx = p[0]; xx < w; xx++) {
            s32 a = ((((y >> 5) << (gUnk_030008E8 + 5)) + (y & 0x1f)) << 5);
            s32 b = ((xx >> 5) << 10) + (xx & 0x1f);
            base[a + b] = val;
        }
    }
}
