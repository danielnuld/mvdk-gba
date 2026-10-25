#include "player.h"

extern u8 gUnk_03000387;

u8 sub_0804F1A4(void)
{
    if (gUnk_03000387 > 3)
        return 1;
    return 0;
}
