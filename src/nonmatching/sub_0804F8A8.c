/* NONMATCHING: x43 = (early ldrb) | 0xFF is still a constant 0xFF store (no ldrb r4 / push r4) and the ldr gPlayer comes after the mov ip. A shared `s8 *l = &p->x43` gives the ROM's ip address and keeps x0B = ldrb | 0xFF (the 0xFF register shared with the x43 store); (u8)*l | 0xFF is folded by the front end (all ones in u8), an s8 store becomes QI -1 (not shared). In the old form (p->x43 = id | 0xFF) the RTL reloads p->x43 through a fresh address pseudo, so gcse cannot reuse the early load and combine folds the ior. */
#include "player.h"

u8 sub_0804F8A8(struct Player *p)
{
    s8 *l = &p->x43;
    struct Player *o = &gPlayer[*l];

    if (*l < 0) {
        p->x0B = 0xFF;
    } else {
        if (p->boxRight >= o->boxLeft && p->boxLeft <= o->boxRight)
            return 1;
        *(u8 *)l = (u8)*l | 0xFF;
        p->x0B = (u8)p->x0B | 0xFF;
    }
    p->x4C = -1;
    return 0;
}
