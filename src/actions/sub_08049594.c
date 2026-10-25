#include "player.h"

/* x is on a whole 8-pixel tile boundary */
u8 sub_08049594(struct Player *p)
{
    if (((p->x >> 8) & 7) == 0)
        return 1;
    return 0;
}
