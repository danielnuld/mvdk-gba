/* NONMATCHING: the ROM stores x43 = (early ldrb) | 0xFF and x0B = ldrb | 0xFF; agbcc folds both to constant stores
 * (0xFF / -1); everything else matches. In the RTL `p->x43 = id | 0xFF` is narrowed to a QImode reload of p->x43
 * ior QI 255 (combine folds it); x0B gets QI -1. In the ROM both ORs share one 0xFF register. Tried: Link u16:8 bitfield
 * (as in sub_0804434C, pointer local or cast), (u8) casts, u32 temp for x0B. */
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
