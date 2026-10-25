#include "player.h"

s8 sub_08040EE8(s16 type)
{
    struct Player *o = gPlayer;
    s16 i;

    for (i = 0; i < 20; i++, o++) {
        if (o->x98 && o->x00 == type)
            return o->x3D;
    }
    return -1;
}
