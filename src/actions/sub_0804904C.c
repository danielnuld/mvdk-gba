#include "player.h"

extern struct Player *gUnk_030019AC;

/* the other object is in state 1 (+40) and left of p */
u8 sub_0804904C(struct Player *p)
{
    struct Player *o = gUnk_030019AC;

    if (o->x40 == 1 && o->x < p->x)
        return 1;
    return 0;
}
