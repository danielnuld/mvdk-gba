#include "player.h"

extern struct Player *gUnk_030019AC;

/* the other object is farther away horizontally than vertically (spawn y, +28) */
u8 sub_080496E4(struct Player *p)
{
    struct Player *o = gUnk_030019AC;
    s32 dx = o->x - p->x;
    s32 dy = o->x28 - p->x28;

    dy >>= 8;
    dx >>= 8;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    if (dx > dy)
        return 1;
    return 0;
}
