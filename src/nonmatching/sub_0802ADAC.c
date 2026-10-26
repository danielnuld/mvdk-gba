/* NONMATCHING: registers only (u8 param kept in r0 in the ROM, copy in r2 for the second arm; &gUnk_03000150 in r4 vs r5) */
#include "global.h"

extern u8 gUnk_03000150;
extern u8 gUnk_03000151;
extern u8 gUnk_03000152;
extern u8 gUnk_03000154;
extern u8 gUnk_03000156;

void sub_0802ADAC(u8 d)
{
    if (gUnk_03000150 == 1) {
        u32 old = gUnk_03000156;
        s32 n = (s8)d;
        gUnk_03000156 = old + n;
        if (n > 0) {
            if ((s8)gUnk_03000156 < (s8)gUnk_03000154)
                return;
            gUnk_03000156 = gUnk_03000154;
        } else {
            if ((s8)gUnk_03000156 > (s8)gUnk_03000152)
                return;
            gUnk_03000156 = gUnk_03000152;
        }
        gUnk_03000150 = 2;
        gUnk_03000151 = 0;
    } else if (gUnk_03000150 == 3) {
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
        gUnk_03000150 = 0;
    }
}
