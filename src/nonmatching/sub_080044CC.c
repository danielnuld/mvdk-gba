/* NONMATCHING: the four box values must be stack spills at sp+0x14 (xs at sp+0); we get registers or arrays at the wrong slots */
#include "global.h"

struct HB {
    s16 top;
    s16 bottom;
    s16 left;
    s16 right;
};

struct Obj44 {
    u8 pad_00[0x20];
    s32 x;
    s32 y;
    u8 pad_28[8];
    s16 x30;
    s16 x32;
    u8 pad_34[0x30];
    struct HB *hb;
};

struct Tile {
    u8 pad[4];
    u8 type;
};

struct Tile *sub_08002390(s32 *a, s32 *b, s32 *c);

u8 sub_080044CC(struct Obj44 *o)
{
    s32 xs[2];
    s32 buf1[2];
    s32 buf2;
    s32 left, top, right, bottom;
    struct Tile *t;
    u32 ty;
    s32 *yp = &xs[1];

    left = (o->x + o->hb->left + o->x30) >> 8;
    top = (o->y + o->hb->top + o->x32) >> 8;
    right = (o->x + o->hb->right + o->x30) >> 8;
    bottom = (o->y + o->hb->bottom + o->x32) >> 8;
    *yp = top;
    for (; *yp < bottom; *yp += 8) {
        for (xs[0] = left; xs[0] < right; xs[0] += 8) {
            t = sub_08002390(xs, buf1, &buf2);
            ty = t->type;
            if ((u8)(ty - 0x15) <= 1 || ty == 0x22 || ty == 0x27)
                return 1;
        }
    }
    return 0;
}
