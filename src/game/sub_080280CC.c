#include "global.h"

struct AnimFrame {
    u8 x0;
    u8 x1;
    u8 pad2[0x22];
};

struct AnimDef {
    u16 x0;
    u8 pad2[0xA];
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

void sub_080280CC(struct AnimState *a, s32 n)
{
    struct AnimDef *d;
    s32 t;
    if (a->xD != 0)
        return;
    t = --a->x8;
    if ((s16)t > 0)
        return;
    d = a->def;
    if (n < 0)
        n = d->x0;
    if (*(s16 *)&a->xA < n - 1) {
        a->xA = a->xA + 1;
    } else if (a->xE & 1) {
        a->xE |= 2;
    } else {
        a->xA = 0;
    }
    a->x8 = d->frames[*(s16 *)&a->xA].x1;
}
