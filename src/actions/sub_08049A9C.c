#include "player.h"

extern struct Player *gUnk_030019AC;

u8 sub_08049A9C(struct Player *p)
{
    if (p->y > gUnk_030019AC->y && p->y - gUnk_030019AC->y <= 0x1FFF)
        return 0;
    if (p->x >= gUnk_030019AC->x && p->x - gUnk_030019AC->x > 0x4000)
        return 1;
    return 0;
}
