/* NONMATCHING: y/end swapped r3/r4 (global-alloc priority: y 3*12/40 beats end 2*7/16; ROM has end first); ROM adds (i*2+0x400C)+*g, we get (*g+0x400C)+i*2. gUnk as u32 + (i*2+0x400C) fixes the prologue (u16*/u8* types add sb). */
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
        u32 end = y + x2;
        if (i <= end) {
            u16 *q = (u16 *)(gUnk_0807820C + (i * 2 + 0x400C));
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
