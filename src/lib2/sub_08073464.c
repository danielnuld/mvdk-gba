#include "mus.h"

void sub_08073464(struct Trk *t)
{
    u32 b = t->x14;
    u32 hi = b & 0xF0;
    u32 lo = b & 0xF;

    switch (hi) {
    case 0x10:
    default:
        if (hi - 0x10 < 0x40)
            t->x24 = b - 0x10;
        break;
    case 0x80:
        t->x24 -= lo;
        break;
    case 0x90:
        t->x24 += lo;
        break;
    case 0xA0:
        t->x37 = (t->x37 & 0xF) | (lo << 4);
        break;
    case 0xB0:
        if (lo < 4)
            t->x48 = 0;
        lo &= 3;
        if (lo == 3)
            lo = 0;
        t->x44 = lo;
        break;
    case 0xC0:
        t->x2D = lo;
        break;
    }
}
