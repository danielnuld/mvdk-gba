#include "player.h"

extern struct Player *gUnk_030019AC;

u8 sub_08049B24(struct Player *p, void *a)
{
    if (gUnk_030019AC->x > p->x && gUnk_030019AC->y == p->y - 0x1000
        && (((u32 *)gUnk_030019AC->x84)[3] & 0x4000))
        return 1;
    return 0;
}
