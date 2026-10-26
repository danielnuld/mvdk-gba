/* NONMATCHING: registers only (y lands in r4, t in r5; ROM has them swapped; CSE also folds the second id compare) */
#include "global.h"

extern u32 gUnk_0807820C;

u32 sub_0800678C(s32 *p, u32 id)
{
    s32 x1 = p[0] >> 11;
    s32 y = (p[1] >> 11) << 6;
    s32 x2 = p[2] >> 11;
    u16 *t = (u16 *)(gUnk_0807820C + 0x400C);
    u32 i;

    if (x1 != x2) {
        i = x1 + y;
        if (i <= 0xFFF && (t[i] & 0x7f) == id) {
            i = x2 + y;
            if (i <= 0xFFF && (t[i] & 0x7f) == id)
                return 1;
        }
    }
    return 0;
}
