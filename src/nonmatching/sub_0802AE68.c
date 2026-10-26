/* NONMATCHING: registers only (u8 param kept in r0 in the ROM, copy in r2 for the second arm; &gUnk_03000150 in r4 vs r5) Tried +=, n + old, no locals, s8 param, switch: none closer (26+). Note the ROM loads gUnk_03000155/153 twice (ldrb r2 for the store, ldrb r0 for the compare). */
#include "global.h"

extern u8 gUnk_03000150;
extern u8 gUnk_03000151;
extern u8 gUnk_03000153;
extern u8 gUnk_03000155;
extern u8 gUnk_03000157;

void sub_0802AE68(u8 d)
{
    if (gUnk_03000150 == 1) {
        u32 old = gUnk_03000157;
        s32 n = (s8)d;
        gUnk_03000157 = old + n;
        if (n > 0) {
            if ((s8)gUnk_03000157 < (s8)gUnk_03000155)
                return;
            gUnk_03000157 = gUnk_03000155;
        } else {
            if ((s8)gUnk_03000157 > (s8)gUnk_03000153)
                return;
            gUnk_03000157 = gUnk_03000153;
        }
        gUnk_03000150 = 2;
        gUnk_03000151 = 0;
    } else if (gUnk_03000150 == 3) {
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
        gUnk_03000150 = 0;
    }
}
