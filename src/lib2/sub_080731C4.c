#include "mus.h"

void sub_080731C4(struct Mus *p, struct Trk *t)
{
    u32 cmd = t->x18;
    s32 arg = t->x1A;

    switch (cmd) {
    case 0x08:
    case 0x21:
        t->x2D = arg;
        break;
    case 0x09:
        t->x20 = arg << 22;
        break;
    case 0x0C:
        t->x24 = arg;
        if (t->x24 > 0x40)
            t->x24 = 0x40;
        break;
    case 0x1A:
        t->x28 = t->x28 - (arg << 2);
        if (t->x28 < 0x28)
            t->x28 = 0x28;
        break;
    case 0x1B:
        t->x28 = (arg << 2) + t->x28;
        if (t->x28 > 0x1E00)
            t->x28 = 0x1E00;
        break;
    case 0x1D:
        if (arg <= 3)
            t->x48 = 0;
        arg &= 3;
        if (arg == 3)
            arg = 0;
        t->x44 = arg;
        break;
    case 0x20:
        if (arg <= 3)
            t->x4A = 0;
        arg &= 3;
        if (arg == 3)
            arg = 0;
        t->x45 = arg;
        break;
    case 0x23:
        t->x24 += arg;
        if (t->x24 > 0x40)
            t->x24 = 0x40;
        break;
    case 0x24:
        t->x24 -= arg;
        if (t->x24 < 0)
            t->x24 = 0;
        break;
    case 0x17:
        t->x28 -= arg;
        if (t->x28 < 0x28)
            t->x28 = 0x28;
        break;
    case 0x18:
        t->x28 += arg;
        if (t->x28 > 0x1E00)
            t->x28 = 0x1E00;
        break;
    case 0x0F:
        if (arg != 0) {
            if (arg <= 0x20) {
                p->x4EC = arg;
                p->x508 = (p->x4EC << 14) / p->x4EA;
                p->x50C = p->x508 / p->x4EC;
            } else {
                p->x4EA = arg * 50 / 125;
                p->x508 = (p->x4EC << 14) / p->x4EA;
                p->x50C = p->x508 / p->x4EC;
            }
        }
        if (p->x508 == 0x3B1 && p->x50C == 0x13B)
            p->x508 = 0x3B0;
        break;
    case 0x0B:
        if (p->x4EE & 1)
            p->x4F2 = arg;
        else
            p->x4F2 = 0xFFFE;
        p->x4F6 = 0;
        break;
    case 0x0D:
        p->x4F2 = p->x4F0 + 1;
        if (p->x4F2 >= p->x00->x34) {
            if (p->x4EE & 1)
                p->x4F2 = p->x00->x36;
            else
                p->x4F2 = 0xFFFE;
        }
        p->x4F6 = (arg >> 4) * 10 + (arg & 0xF);
        break;
    }
}
