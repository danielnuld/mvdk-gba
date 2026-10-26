#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

struct Act {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad03[9];
    u32 x0C;
};

struct Pos {
    s32 x;
    s32 y;
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];
extern struct Pos gUnk_03000398;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

u8 sub_08052C7C(struct Player *o, u8 type, s32 dist)
{
    struct Player *q;
    s32 i;
    s32 ox, oy;

    q = gPlayer;
    ox = o->x + (((struct Act *)o->x84)->x01 << 7);
    oy = o->y + (((struct Act *)o->x84)->x02 << 8);
    for (i = 0; i < 20; i++, q++) {
        if (q->x98 == 0)
            continue;
        if (q->x00 == type) {
            struct Act *a = (struct Act *)q->x84;
            s32 d;
            if (!(a->x0C & 2))
                continue;
            if (q->y + (a->x02 << 8) != oy)
                continue;
            d = ox - q->x;
            if (d - (a->x01 << 7) >= 0) {
                if (d - (a->x01 << 7) <= dist)
                    goto ok0;
            } else if ((a->x01 << 7) - d <= dist)
                goto ok0;
            continue;
        ok0:
            if (gUnk_03000398.y + 0x2000 > o->y)
                continue;
            sub_0804A644(o, 0x22, o->x40, gUnk_030003AD, gUnk_080B77F4);
            o->x3A = 0;
            return 1;
        } else if (q->x00 == 0x7B) {
            struct Act *b = (struct Act *)q->x84;
            s32 d;
            if (!(b->x0C & 0x4000))
                continue;
            if (q->y != o->y && q->y + 0x1000 < o->y)
                continue;
            d = ox - q->x;
            if (d - (b->x01 << 7) >= 0) {
                if (d - (b->x01 << 7) <= dist)
                    goto ok1;
            } else if ((b->x01 << 7) - d <= dist)
                goto ok1;
            continue;
        ok1:
            if (gUnk_03000398.y + 0x2000 > o->y)
                continue;
            sub_0804A644(o, 0x22, o->x40, gUnk_030003AD, gUnk_080B77F4);
            o->x3A = 0;
            return 1;
        } else if (q->x00 == 0x7D) {
            struct Act *a = (struct Act *)q->x84;
            s32 d;
            if (!(a->x0C & 0x400))
                continue;
            if (q->y != o->y && q->y - 0x1000 != o->y)
                continue;
            d = ox - q->x;
            if (d - (a->x01 << 7) >= 0) {
                if (d - (a->x01 << 7) <= dist)
                    goto ok2;
            } else if ((a->x01 << 7) - d <= dist)
                goto ok2;
            continue;
        ok2:
            sub_0804A644(o, 0x2A, o->x40, gUnk_030003AD, gUnk_080B77F4);
            o->x3A = 0;
            o->x5C &= ~0xFF;
            o->x4C = -1;
            return 1;
        } else if (q->x00 == 0x7E) {
            struct Act *a = (struct Act *)q->x84;
            s32 d;
            if (!(a->x0C & 0x400))
                continue;
            if (q->y != o->y && q->y + 0x1000 < o->y)
                continue;
            d = ox - q->x;
            if (d - (a->x01 << 7) >= 0) {
                if (d - (a->x01 << 7) <= dist)
                    goto ok3;
            } else if ((a->x01 << 7) - d <= dist)
                goto ok3;
            continue;
        ok3:
            sub_0804A644(o, 0x2A, o->x40, gUnk_030003AD, gUnk_080B77F4);
            o->x3A = 0;
            o->x5C &= ~0xFF;
            o->x4C = -1;
            return 1;
        } else if (q->x00 == 0x7F) {
            struct Act *a = (struct Act *)q->x84;
            s32 d;
            if (!(a->x0C & 0x400))
                continue;
            if (q->y - 0x1000 != o->y)
                continue;
            d = ox - q->x;
            if (d - (a->x01 << 7) >= 0) {
                if (d - (a->x01 << 7) <= dist)
                    goto ok4;
            } else if ((a->x01 << 7) - d <= dist)
                goto ok4;
            continue;
        ok4:
            sub_0804A644(o, 0x2A, o->x40, gUnk_030003AD, gUnk_080B77F4);
            o->x3A = 0;
            o->x5C &= ~0xFF;
            o->x4C = -1;
            return 1;
        }
    }
    return 0;
}
