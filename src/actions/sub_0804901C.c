#include "player.h"

extern struct Player *gUnk_030019AC;

u8 sub_0804901C(struct Player *p, void *a)
{
    if (gUnk_030019AC->x40 == 0 && gUnk_030019AC->x > p->x)
        return 1;
    return 0;
}
