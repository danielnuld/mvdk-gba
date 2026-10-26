#include "global.h"

struct Unk08032C44e {
    u32 x00;
    u16 x04;
    u8 x06;
    u8 x07;
};

struct Unk08032814 {
    struct Unk08032C44e e[4];
    u8 x20[4];
    u8 x24[4];
    u32 x28;
    u8 x2C;
    u8 x2D;
    u8 x2E;
    u8 x2F;
    u8 x30;
    u8 x31;
    u8 x32;
    u8 x33;
};

struct Unk08032C44b {
    u8 pad_00[6];
    u16 x06;
};

struct Unk03000B90 {
    u32 *x00;
    u32 x04;
    struct Unk08032C44b *x08;
    u8 pad_0C[4];
    s16 x10;
    s16 x12;
};

extern u8 gUnk_030009D0;
extern struct Unk03000B90 gUnk_03000B90;

void *memset(void *, int, u32);
u16 sub_08032814(struct Unk08032814 *o, u32 a);
void sub_08032B30(s32 a, s32 b);
void sub_080319BC(u32 a, u32 *b, u32 c);

u32 sub_08032C44(struct Unk03000B90 *o)
{
    struct Unk08032814 l;
    u32 *p;
    u32 w;
    u32 f;

    memset(&l, 0, sizeof(l));
    p = o->x00;
    w = p[0];
    l.e[0].x00 = w;
    l.e[0].x04 = 2;
    l.e[1].x00 = o->x04;
    l.e[1].x04 = 1;
    l.x33 |= 1;
    l.x2E = 0;
    l.x20[3] = 0;
    l.x20[2] = 0;
    l.x20[1] = 0;
    l.x20[0] = 0;
    l.e[2].x04 = 0;
    l.e[2].x00 = o->x04;
    l.e[2].x06 = 1;
    if (gUnk_030009D0 & 0x18) {
        l.x24[0] = 0;
        l.x20[0] = 0;
        l.e[2].x04 = 0;
        l.e[2].x00 = w;
        l.e[2].x07 = 4;
        l.e[2].x06 = 1;
    }
    switch (o->x08->x06) {
    case 0:
        break;
    case 1:
        l.x24[2] = 2;
        l.x24[3] = 4;
        if (gUnk_030009D0 & 0x18) {
            l.x24[0] = 3;
        }
        break;
    }
    l.x28 = p[1];
    l.x2C = 1;
    l.x2D = 1;
    f = 0;
    if (gUnk_03000B90.x12 == 2) {
        f = 1;
    }
    *(volatile u16 *)0x04000000 |= sub_08032814(&l, f);
    sub_08032B30(o->x10, o->x12);
    sub_080319BC(o->x04, p, o->x12);
}
