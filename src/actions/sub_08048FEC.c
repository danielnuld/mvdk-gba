#include "player.h"

extern struct Player *gUnk_030019AC;

u8 sub_08048FEC(struct Player *p)
{
    if (gUnk_030019AC->x40 == 0 && gUnk_030019AC->x < p->x)
        return 1;
    return 0;
}
