#include "player.h"

#define ABS(v) ((v) >= 0 ? (v) : -(v))

extern struct Player *gUnk_03001BD4;

u8 sub_0805321C(s32 x, s32 y, s16 w, s16 h)
{
    struct Player *o = gUnk_03001BD4;
    s32 cx = (o->x >> 8) + (((u8 *)o->x84)[1] >> 1);
    s32 oy = o->y >> 8;

    if (oy <= y || (oy - y < h && ABS(cx - x) < w))
        return 0;
    return 1;
}
