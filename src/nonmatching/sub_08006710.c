/* NONMATCHING: matches only with register asm("rN") pins (kept below); needs a pin-free form */
#include "global.h"

extern u32 gUnk_0807820C;

u32 sub_08006710(s32 *p)
{
    u32 y = (u32)(p[1] >> 11) << 6;
    u32 ye = (u32)(p[3] >> 11) << 6;
    u32 x1 = p[0] >> 11;
    u32 x2 = p[2] >> 11;

    if (x2 > 0x3f)
        x2 = 0x3f;
    if (ye > 0xFBF)
        ye = 0xFC0;
    for (; y <= ye; y += 0x40) {
        u32 i = y + x1;
        register u32 end asm("r3") = y + x2;
        if (i <= end) {
            u32 b = gUnk_0807820C;
            u32 o = i * 2 + 0x400C;
            u16 *q = (u16 *)(o + b);

            do {
                if (*q == 4)
                    return 1;
                q++;
                i++;
            } while (i <= end);
        }
    }
    return 0;
}
