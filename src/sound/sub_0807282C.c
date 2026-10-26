#include "snd.h"

struct Song {
    u8 pad00[0x94];
    u8 x94[0x30];
    u8 xC4[5];
    u8 xC9;
    u8 padCA[0x1A];
    u8 xE4[0x35];
    u8 x119;
};

struct Chan {
    u8 pad00[8];
    u8 x08[0xC];
    u8 x14;
    u8 pad15[0x17];
    u8 x2C;
    u8 x2D;
    u8 pad2E[2];
    u16 x30;
    u16 x32;
    u8 pad34[8];
    struct Song *x3C;
};

void sub_08072750(void *, void *, u32);

void sub_0807282C(struct Chan *c)
{
    u8 v = c->x14;
    s32 t;
    s32 d;

    d = c->x32 >> 1;
    if (d) {
        t = c->x30;
        t -= d;
        if (t < 0)
            c->x30 = 0;
        else
            c->x30 = t;
    }
    switch (v & 0xF0) {
    case 0x70:
        c->x2C += v & 0xF;
        break;
    case 0x60:
        c->x2C -= v & 0xF;
        break;
    case 0xD0:
        c->x2D -= v & 0xF;
        break;
    case 0xE0:
        c->x2D += v & 0xF;
        break;
    case 0xF0:
        break;
    }
    if (c->x3C->xC9 & 1)
        sub_08072750(c, c->x3C->x94, c->x32 & 1);
    if (c->x3C->x119 & 1)
        sub_08072750(c->x08, c->x3C->xE4, c->x32 & 1);
}
