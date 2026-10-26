#include "global.h"

extern u8 gUnk_03000150;
extern u8 gUnk_03000151;
extern u8 gUnk_03000152;
extern u8 gUnk_03000154;
extern u8 gUnk_03000156;

void sub_0802ADAC(u8 d)
{
    u8 *st = &gUnk_03000150;
    if (*st == 1) {
        u32 old = gUnk_03000156;
        s32 n = (s8)d;
        gUnk_03000156 = n + old;
        if (n > 0) {
            if ((s8)gUnk_03000156 < (s8)gUnk_03000154)
                return;
            gUnk_03000156 = gUnk_03000154;
        } else {
            if ((s8)gUnk_03000156 > (s8)gUnk_03000152)
                return;
            gUnk_03000156 = gUnk_03000152;
        }
        *st = 2;
        gUnk_03000151 = 0;
    } else if (*st == 3) {
        u32 old = gUnk_03000156;
        s32 n = (s8)d;
        gUnk_03000156 = old - n;
        if (n > 0) {
            if ((s8)gUnk_03000156 > (s8)gUnk_03000152)
                return;
            gUnk_03000156 = gUnk_03000152;
        } else {
            if ((s8)gUnk_03000156 < (s8)gUnk_03000154)
                return;
            gUnk_03000156 = gUnk_03000154;
        }
        *st = 0;
    }
}
