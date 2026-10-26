#include "global.h"

struct Cell {
    u16 v;
    u8 pad[5];
    u8 f;
};

struct Ctx {
    u8 pad_00[0xC];
    struct Cell a[0x30];
    struct Cell b[0x30];
    struct Cell d[2];
    struct Cell t2[6];
    struct Cell t3[6];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Ctx *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern u32 gUnk_03000B6C;
extern u32 gUnk_03000B4C;
extern struct Unk03000B90 gUnk_03000B90;

void sub_0802F1AC(u8 a, u16 b);

void sub_080107E8(u8 a, u8 b, u16 c)
{
    struct Ctx *x = &gUnk_08078900[*gUnk_080788F4];
    u32 flags;
    s32 mode;

    if (gUnk_03000BB4 != 0) {
        sub_0802F1AC(b, c);
        return;
    }
    gUnk_03000B6C = 0;
    mode = gUnk_03000B80;
    if (mode == 0) {
        flags = gUnk_03000B90.x20;
        if (flags & 1) {
            if (x->a[a * 8 + 6].v <= c) {
                gUnk_03000B4C = x->a[a * 8 + 6].v = c;
                x->a[a * 8 + 6].f |= 0x40;
                return;
            }
            gUnk_03000B4C = c;
        } else if (flags & 2) {
            if (x->a[a * 8 + 7].v <= c) {
                gUnk_03000B4C = x->a[a * 8 + 7].v = c;
                x->a[a * 8 + 7].f |= 0x40;
                return;
            }
            gUnk_03000B4C = c;
        } else {
            b >>= 1;
            if (x->a[a * 8 + b].v <= c) {
                gUnk_03000B4C = x->a[a * 8 + b].v = c;
                x->a[a * 8 + b].f |= 0x40;
                return;
            }
            gUnk_03000B4C = c;
        }
    } else if (mode == 1) {
        if (x->b[a * 8 + b].v <= c) {
            gUnk_03000B4C = x->b[a * 8 + b].v = c;
            x->b[a * 8 + b].f |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else if (mode == 2) {
        if (x->t2[a].v <= c) {
            gUnk_03000B4C = x->t2[a].v = c;
            x->t2[a].f |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else if (mode == 3) {
        if (x->t3[a].v <= c) {
            gUnk_03000B4C = x->t3[a].v = c;
            x->t3[a].f |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else {
        gUnk_03000B4C = 0;
    }
}
