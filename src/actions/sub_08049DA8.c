#include "player.h"

extern s8 gUnk_03001934;

u8 sub_08049DA8(void)
{
    u8 r = 0;

    if (gUnk_03001934 == -1)
        r = 1;
    return r;
}
