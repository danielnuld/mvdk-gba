#include "mus.h"

void sub_08073A34(struct Trk *t, s32 a, s32 b)
{
    s32 saved;
    s32 v = t->x1A;

    if (v == 0)
        v = t->x3B;
    if (gUnk_03000824 == v) {
        t->x2C = 0;
        t->x24 = 0;
    }
    saved = t->x2D;
    if (!(gUnk_03001F10->x01 & 0x10))
        t->x2D = 0x20;
    gUnk_03001F28 = t;
    gUnk_03001EFC(t, a, b, gUnk_03000820 == 0);
    t->x2D = saved;
}
