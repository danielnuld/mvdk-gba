#include "player.h"

extern struct Player *gUnk_030019AC;

u8 sub_0804907C(struct Player *p)
{
    if (gUnk_030019AC->x40 == 1 && gUnk_030019AC->x > p->x)
        return 1;
    return 0;
}
