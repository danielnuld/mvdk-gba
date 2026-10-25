#include "player.h"

/* the width of object slot's hitbox in 8-pixel tiles, rounded up; 0 for a bad slot */
s32 sub_08040D94(u8 slot)
{
    struct Player *o = &gPlayer[slot];
    s16 *hb;
    s32 r;

    if (slot < 20) {
        hb = (s16 *)o->x64;
        r = hb[3] - hb[2];
        r = ((r >> 8) + 7) >> 3;
    } else
        r = 0;
    return r;
}
