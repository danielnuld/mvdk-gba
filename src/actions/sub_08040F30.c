#include "player.h"

struct Player *sub_08040F30(s16 slot)
{
    struct Player *r;
    if ((u16)slot <= 0x13)
        r = &gPlayer[slot];
    else
        r = 0;
    return r;
}
