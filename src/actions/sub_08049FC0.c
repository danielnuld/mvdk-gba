#include "player.h"

extern u8 gUnk_03001A50;

u8 sub_08049FC0(void)
{
    if (gUnk_03001A50 != 1)
        return 1;
    return 0;
}
