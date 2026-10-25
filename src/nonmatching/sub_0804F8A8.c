/* NONMATCHING: the ROM stores x43 = (early ldrb) | 0xFF and x0B = ldrb | 0xFF; agbcc folds both to constant stores
 * (0xFF / -1); everything else matches */
#include "player.h"

u8 sub_0804F8A8(struct Player *p)
{
    struct Player *o = &gPlayer[p->x43];
    u32 id = (u8)p->x43;

    if (p->x43 < 0) {
        p->x0B = 0xFF;
    } else {
        if (p->boxRight >= o->boxLeft && p->boxLeft <= o->boxRight)
            return 1;
        p->x43 = id | 0xFF;
        p->x0B |= 0xFF;
    }
    p->x4C = -1;
    return 0;
}
