#include "player.h"

extern s16 gUnk_030012E4;

void sub_08039B64(u8 index);

void sub_080593B4(struct Player *o)
{
    if (o->x54 > 0xC7)
        sub_08039B64(o->x3D);
    else if (o->y >> 8 >= gUnk_030012E4)
        sub_08039B64(o->x3D);
}
