/* NONMATCHING: register allocation only. The result temp lives across the join, so global alloc puts the
 * subs/asrs chain in r1 and ends with `asrs r0, r1, #3`; the ROM computes it in r0 (`subs r0, r1, r0` ...).
 * `if (slot > 19) return 0; return ...;` keeps r0 but swaps the hitbox base/right/left registers. */
#include "player.h"

/* the width of object slot's hitbox in 8-pixel tiles, rounded up; 0 for a bad slot */
s32 sub_08040D94(u8 slot)
{
    struct Player *p = &gPlayer[slot];
    s32 r;

    if (slot < 20)
        r = (((((s16 *)p->x64)[3] - ((s16 *)p->x64)[2]) >> 8) + 7) >> 3;
    else
        r = 0;
    return r;
}
