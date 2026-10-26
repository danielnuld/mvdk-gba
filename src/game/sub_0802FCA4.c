#include "global.h"

struct Cnt {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[6];
};

extern struct Cnt *gUnk_03000DD8;
extern struct Cnt *gUnk_03000E54;
extern u8 gUnk_03000DD0;
extern u8 gUnk_03000DF8;

void sub_080107E8(u32 a, u32 b, u32 c);

void sub_0802FCA4(void)
{
    struct Cnt *c = gUnk_03000DD8;
    struct Cnt *d = gUnk_03000E54;
    s32 v = c->x8;

    if (v >= d->x4) {
        sub_080107E8(gUnk_03000DD0, gUnk_03000DF8, (u16)v);
    }
}
