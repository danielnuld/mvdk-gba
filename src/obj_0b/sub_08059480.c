#include "player.h"

void sub_08039B64(u8 index);

void sub_08059480(struct Player *o)
{
    if (o->x0C & 1)
        sub_08039B64(o->x3D);
}
