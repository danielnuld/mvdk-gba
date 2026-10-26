#include "global.h"

struct T {
    u8 pad_00[0x1A];
    u8 x1A;
    u8 pad_1B[9];
    u8 x24;
    u8 pad_25;
    s16 x26;
    s16 x28;
    s16 x2A;
    s8 x2C;
    s8 x2D;
};

extern s32 gUnk_03000824;
extern s32 gUnk_03000820;
extern struct { u8 x00; u8 x01; } *gUnk_03001F10;
extern struct T *gUnk_03001F28;
extern void (*gUnk_03001EFC)(struct T *, s32, s32, s32);

void sub_08072F2C(struct T *p, s32 a, s32 b)
{
    s32 d;
    s32 saved;
    u32 v = p->x1A;

    if (v & 0xF0)
        d = v >> 4;
    else
        d = -(v & 0xF);
    if (gUnk_03000824) {
        p->x2C += d;
        if (p->x2C < 0)
            p->x2C = 0;
        else if (p->x2C > 0x40)
            p->x2C = 0x40;
        p->x24 = p->x2C;
    }
    saved = p->x2D;
    if (!(gUnk_03001F10->x01 & 0x10))
        p->x2D = 0x20;
    gUnk_03001F28 = p;
    gUnk_03001EFC(p, a, b, gUnk_03000820 == 0);
    p->x2D = saved;
}
