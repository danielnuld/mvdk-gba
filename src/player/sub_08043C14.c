#include "player.h"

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

s8 sub_08043C14(struct Player *p)
{
    struct Player *o = gPlayer;
    s16 i;

    for (i = 1; i < 20; i++, o++) {
        if (o->x98) {
            struct Player *e = o;

            if (e->x00 != 0 && e->x00 != 7 && e->x00 != 9 && boxes_overlap(p, e, 0x200))
                return e->x3D;
        }
    }
    return -1;
}
