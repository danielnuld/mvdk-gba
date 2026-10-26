#include "global.h"

extern u8 gUnk_03000150;
extern u8 gUnk_03000151;
extern u8 gUnk_03000153;
extern u8 gUnk_03000155;
extern u8 gUnk_03000157;

void sub_0802AE68(u8 d)
{
    u8 *st = &gUnk_03000150;
    if (*st == 1) {
        u32 old = gUnk_03000157;
        s32 n = (s8)d;
        gUnk_03000157 = n + old;
        if (n > 0) {
            if ((s8)gUnk_03000157 < (s8)gUnk_03000155)
                return;
            gUnk_03000157 = gUnk_03000155;
        } else {
            if ((s8)gUnk_03000157 > (s8)gUnk_03000153)
                return;
            gUnk_03000157 = gUnk_03000153;
        }
        *st = 2;
        gUnk_03000151 = 0;
    } else if (*st == 3) {
        u32 old = gUnk_03000157;
        s32 n = (s8)d;
        gUnk_03000157 = old - n;
        if (n > 0) {
            if ((s8)gUnk_03000157 > (s8)gUnk_03000153)
                return;
            gUnk_03000157 = gUnk_03000153;
        } else {
            if ((s8)gUnk_03000157 < (s8)gUnk_03000155)
                return;
            gUnk_03000157 = gUnk_03000155;
        }
        *st = 0;
    }
}
