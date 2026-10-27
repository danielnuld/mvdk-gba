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
    s32 xs[2];
    s32 buf1[2];
    s32 buf2;
    s32 st[2];
    s32 en[2];
    struct HB *hb = o->hb;
    s32 x30, x32;
    struct Tile *t;

    st[0] = (o->x + hb->left + (x30 = o->x30) + dx) >> 8;
    st[1] = (hb->top + o->y + (x32 = o->x32) + dy) >> 8;
    en[0] = (o->x + hb->right + x30 + dx) >> 8;
    en[1] = (o->y + hb->bottom + x32 + dy) >> 8;
    for (xs[1] = st[1]; xs[1] < en[1]; xs[1] += 8) {
        for (xs[0] = st[0]; xs[0] < en[0]; xs[0] += 8) {
            t = sub_08002390(xs, buf1, &buf2);
            if ((u8)(t->type - 0x15) <= 1 || t->type == 0x22 || t->type == 0x27)
                return 1;
        }
    }
    return 0;
}
