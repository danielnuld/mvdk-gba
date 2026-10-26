/* NONMATCHING: box values must be stack spills (not arrays); x30/x32 loaded once; slot order and registers differ */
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

u8 sub_0800456C(struct Obj44 *o, s16 dx, s16 dy)
{
    s32 box[4];
    s32 buf2;
    s32 buf1[2];
    s32 xs[2];
    struct Tile *t;
    u32 ty;

    box[0] = (o->x + o->hb->left + o->x30 + dx) >> 8;
    box[1] = (o->hb->top + o->y + o->x32 + dy) >> 8;
    box[2] = (o->x + o->hb->right + o->x30 + dx) >> 8;
    box[3] = (o->y + o->hb->bottom + o->x32 + dy) >> 8;
    xs[1] = box[1];
    for (; xs[1] < box[3]; xs[1] += 8) {
        for (xs[0] = box[0]; xs[0] < box[2]; xs[0] += 8) {
            t = sub_08002390(xs, buf1, &buf2);
            ty = t->type;
            if ((u8)(ty - 0x15) <= 1 || ty == 0x22 || ty == 0x27)
                return 1;
        }
    }
    return 0;
}
