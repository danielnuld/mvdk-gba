#include "player.h"

struct ActionList {
    u8 pad_00[2];
    u8 x02;
    u8 pad_03[5];
    u32 x08;
    u8 pad_0C[5];
    s8 x11;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern struct Player *gUnk_030019AC;

/* the two collision boxes overlap, a's narrowed by m on each side */
static inline u8 boxes_overlap(struct Player *a, struct Player *b, s32 m)
{
    s32 l1 = a->boxLeft + m;
    s32 r1 = a->boxRight - m;
    s32 t1 = a->boxTop;
    s32 b1 = a->boxBottom;
    s32 l2 = b->boxLeft;
    s32 r2 = b->boxRight;
    s32 t2 = b->boxTop;
    s32 b2 = b->boxBottom;

    if (r1 > l2 && l1 < r2 && t1 < b2 && b1 > t2)
        return 1;
    return 0;
}

s8 sub_08043B48(struct Player *p)
{
    struct Player *o = gPlayer;
    s32 y = (gUnk_030019AC->y >> 8) + 0x20;
    s32 i;

    for (i = 1; i < 20; i++, o++) {
        if (o->x98) {
            struct Player *e = o;

            if (e->x00 != 0 && (LIST(e)->x08 & 0x1000) && LIST(e)->x11 != 2 && e->x00 != 5
                && y == (e->y >> 8) + LIST(e)->x02
                && boxes_overlap(p, e, 0x200))
                return e->x3D;
        }
    }
    return -1;
}
