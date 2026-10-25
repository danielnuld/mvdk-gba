#include "player.h"

extern struct Player *gUnk_030019AC;

u8 sub_08048FAC(void)
{
    u8 r = 0;
    if (gUnk_030019AC->x40 == 0)
        r = 1;
    return r;
}
