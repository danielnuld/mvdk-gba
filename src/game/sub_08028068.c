#include "global.h"

struct AnimFrame {
    u8 x0;
    u8 x1;
    u8 pad2[0x22];
};

struct AnimDef {
    u16 x0;
    u16 x2;
    u16 x4;
    u8 pad6[6];
    struct AnimFrame *frames;
    u8 pad10[8];
};

struct AnimState {
    struct AnimDef *def;
    u16 x4;
    u16 x6;
    u16 x8;
    u16 xA;
    u8 xC;
    u8 xD;
    u16 xE;
};

extern struct AnimDef gUnk_086593A0[];
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;

void sub_08028068(struct AnimState *a, s32 idx)
{
    struct AnimDef *d = &gUnk_086593A0[idx];
    a->def = d;
    a->xA = 0;
    a->x8 = d->frames[0].x1;
    a->x6 = gUnk_03001930;
    a->x4 = gUnk_0300192C;
    if (a->xD) {
        gUnk_03001930 = a->x6 + d->x4 * d->x0;
        gUnk_0300192C = a->x4 + d->x2 * d->x0;
    } else {
        gUnk_03001930 = a->x6 + d->x4;
        gUnk_0300192C = a->x4 + d->x2;
    }
}
