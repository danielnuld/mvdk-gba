#include "player.h"

/* x5C bits 4..7 = the sides touching something: snap the position 4 px toward that side to the 8 px grid */
void sub_080411C8(struct Player *p)
{
    u32 side = (p->x5C & 0xF0) >> 4;

    if (side & 1)
        p->y = (p->y + 0x400) & ~0x7FF;
    else if (side & 4)
        p->y = (p->y - 0x400) & ~0x7FF;
    else if (side & 2)
        p->x = (p->x + 0x400) & ~0x7FF;
    else if (side & 8)
        p->x = (p->x - 0x400) & ~0x7FF;
}
