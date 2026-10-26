#include "global.h"

struct Cnt {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[6];
};

extern struct Cnt *gUnk_03000DD8;
extern struct Cnt *gUnk_03000E54;
extern u8 gUnk_03000DE4;

void sub_0802FB18(u8 *buf, u32 n);

void sub_0802FC24(s32 a, s32 b)
{
    if (b) {
        gUnk_03000DD8->x8 += a;
    } else {
        gUnk_03000DD8->x4 += a;
        a = (gUnk_03000DD8->x0 += a);
        if (a > gUnk_03000E54->x0) {
            gUnk_03000E54->x0 = a;
            gUnk_03000DE4 = 1;
        }
        sub_0802FB18(gUnk_03000E54->d, gUnk_03000E54->x0);
        sub_0802FB18(gUnk_03000DD8->d, gUnk_03000DD8->x0);
    }
}
