/* NONMATCHING: registers only: the table pointer t (r0 in ROM, r1 and hoisted pool load in ours) and C7++ reusing r3 */
#include "global.h"

struct Pair {
    u16 a;
    u16 b;
};

struct Unk90 {
    u8 pad0[0x12];
    s16 x12;
};

extern s8 gUnk_03000B80;
extern struct Unk90 gUnk_03000B90;
extern struct Pair gUnk_080797C8[];
extern struct Pair gUnk_080797E0[];
extern s16 gUnk_0807976C[];
extern u8 gUnk_030000C7;
extern u8 gUnk_030000C8;

void sub_08071990(s32, s32, s32, s32, s32, s32, s32);
void sub_0801C5E0(u8, s16, s16);

void sub_0801C8B8(void)
{
    struct Pair *t;
    u16 a, b;
    s16 i;

    if (gUnk_03000B80 == 0) {
        t = gUnk_080797C8;
        a = t[gUnk_03000B90.x12].a;
        b = t[gUnk_03000B90.x12].b;
    } else {
        t = gUnk_080797E0;
        a = t[gUnk_03000B90.x12].a;
        b = t[gUnk_03000B90.x12].b;
    }
    if (gUnk_030000C7 == 0) {
        gUnk_030000C8--;
        if (gUnk_030000C8 == 0)
            gUnk_030000C7 = 1;
    } else if (gUnk_030000C8 <= 0x27) {
        gUnk_030000C8++;
        if (gUnk_030000C8 == 0x28)
            sub_08071990(gUnk_0807976C[gUnk_03000B90.x12], 8, 0x10, 0x40, 0, 0x80, 0);
    }
    if (gUnk_030000C7 != 0) {
        for (i = 0; i <= 12; i++)
            sub_0801C5E0(i, a, b);
    } else {
        for (i = 0; i <= 5; i++)
            sub_0801C5E0(i, a, b);
    }
}
