/* NONMATCHING: struct-index form folds (a*8+k)*8; ROM uses byte offsets p+(a*8+k)*8+0x13 and r7 flag pointer; many insns differ */
#include "global.h"

struct Cell {
    u16 v;
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    u8 x06;
    u8 x07;
};

struct Ctx {
    u8 pad_00[0xC];
    struct Cell a[48];
    struct Cell b[48];
    u8 pad_30C[7];
    u8 x313;
    u8 pad_314[7];
    u8 x31B;
    struct Cell t[12];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Ctx *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03001BA0;
extern u8 gUnk_03000C20;

void sub_0802F168(u8 a, u8 *b);

void sub_08010534(u8 a, u8 b, u8 *f)
{
    struct Ctx *c = gUnk_08078900 + *gUnk_080788F4;
    struct Cell *e;
    s32 mode;

    if (gUnk_03000BB4 != 0) {
        sub_0802F168(b, f);
        return;
    }
    mode = gUnk_03000B80;
    if (mode == 0) {
        if (gUnk_03000B90.x20 & 1) {
            e = &c->a[a * 8 + 6];
            if ((e->x07 & 7) <= 5) {
                e->x07 &= 0xF8;
                e->x07 |= gUnk_03001BA0;
            }
            e->x07 |= 0x80;
        } else if (gUnk_03000B90.x20 & 2) {
            e = &c->a[a * 8 + 7];
            if ((e->x07 & 7) <= 5) {
                e->x07 &= 0xF8;
                e->x07 |= gUnk_03000C20;
            }
            e->x07 |= 0x80;
        } else {
            u32 h = b >> 1;

            e = &c->a[a * 8 + h];
            if (e->x04 == 0 || e->x05 == 0 || e->x06 == 0) {
                e = &c->a[a * 8 + h];
                e->x04 = -*f >> 31;
                e->x05 = -f[1] >> 31;
                e->x06 = -f[2] >> 31;
            }
            e = &c->a[a * 8 + h];
            e->x07 |= 0x80;
        }
    } else if (mode == 1) {
        if (b == 6) {
            e = &c->b[a * 8 + 6];
            if ((e->x07 & 7) <= 5) {
                e->x07 &= 0xF8;
                e->x07 |= gUnk_03000C20;
            }
            e->x07 |= 0x80;
        } else {
            e = &c->b[a * 8 + b];
            if (e->x04 == 0 || e->x05 == 0 || e->x06 == 0) {
                e = &c->b[a * 8 + b];
                e->x04 = -*f >> 31;
                e->x05 = -f[1] >> 31;
                e->x06 = -f[2] >> 31;
            }
            e = &c->b[a * 8 + b];
            e->x07 |= 0x80;
        }
    } else if (mode == 4) {
        c->x313 |= 0x80;
    } else if (mode == 5) {
        c->x31B |= 0x80;
    } else if (mode == 2) {
        e = &c->t[a];
        if (e->x04 == 0 || e->x05 == 0 || e->x06 == 0) {
            e = &c->t[a];
            e->x04 = -*f >> 31;
            e->x05 = -f[1] >> 31;
            e->x06 = -f[2] >> 31;
        }
        e = &c->t[a];
        e->x07 |= 0x80;
    } else if (mode == 3) {
        e = &c->t[6 + a];
        if (e->x04 == 0 || e->x05 == 0 || e->x06 == 0) {
            e = &c->t[6 + a];
            e->x04 = -*f >> 31;
            e->x05 = -f[1] >> 31;
            e->x06 = -f[2] >> 31;
        }
        e = &c->t[6 + a];
        e->x07 |= 0x80;
    }
}
