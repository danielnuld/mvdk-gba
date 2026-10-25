#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

/* 1 if a comes before b in the list */
static inline u8 sub_0804E178_before(struct Player *a, struct Player *b)
{
    u8 i, ia, ib;

    for (i = 0; i < gUnk_03001BC8; i++)
        if (gUnk_03001BB0[i]->x3D == a->x3D)
            ia = i;
    for (i = 0; i < gUnk_03001BC8; i++)
        if (gUnk_03001BB0[i]->x3D == b->x3D)
            ib = i;
    if (ia < ib)
        return 1;
    return 0;
}

/* 1 if another object of the list (not in animation 0x28) is on our row closer than dist and comes after us */
u8 sub_0804E178(struct Player *p, s32 dist)
{
    s16 i;

    for (i = 0; i < gUnk_03001BC8; i++) {
        struct Player *o = gUnk_03001BB0[i];
        if (o->x04 != 0x28 && o->x3D != p->x3D && p->y == o->y && ABSDIFF(p->x, o->x) < dist
            && sub_0804E178_before(p, o))
            return 1;
    }
    return 0;
}
