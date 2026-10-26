#include "global.h"

struct Cell {
    u16 v;
    u8 pad_02[5];
    u8 x07;
};

struct Ctx {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03;
    u32 x04;
    u32 x08;
    struct Cell a[48];
    struct Cell b[48];
    struct Cell t[14];
};

extern struct Ctx *gUnk_08078900;

void sub_0800F84C(s32 a);

void sub_08010E90(void)
{
    struct Ctx *c = gUnk_08078900 + 1;
    s16 i;
    s16 j;

    c->x01 = 0x10;
    c->x02 = 0x10;
    c->x00 = 5;
    c->x04 = 0;
    for (i = 0; i < 1; i++) {
        for (j = 0; j < 6; j++)
            c->a[i * 8 + j].x07 = 0x80;
        c->a[i * 8 + j].x07 = 0x86;
        c->a[i * 8 + j + 1].x07 = 0x80;
    }
    sub_0800F84C(1);
    c = gUnk_08078900 + 2;
    c->x01 = 0x30;
    c->x02 = 0x30;
    c->x00 = 5;
    c->x04 = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 6; j++)
            c->a[i * 8 + j].x07 = 0x80;
        c->a[i * 8 + j].x07 = 0x86;
        c->a[i * 8 + j + 1].x07 = 0x80;
    }
    sub_0800F84C(2);
}
