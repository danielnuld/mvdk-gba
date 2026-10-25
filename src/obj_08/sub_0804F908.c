#include "player.h"

extern u8 gUnk_03000387;

u8 sub_0804F908(void)
{
    u8 r = 0;

    if (gUnk_03000387 == 1)
        r = 1;
    return r;
}
