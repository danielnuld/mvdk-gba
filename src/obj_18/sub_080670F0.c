#include "gameworld.h"

extern struct Player *gUnk_030019AC;

u8 sub_080670F0(void)
{
    u8 r = 0;

    if ((u16)(*(u16 *)&gUnk_030019AC->x04 - 0x198) <= 1)
        r = 1;
    return r;
}
