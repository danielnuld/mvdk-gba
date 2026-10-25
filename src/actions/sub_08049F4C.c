#include "player.h"

extern s8 gUnk_03001978;

u8 sub_08049F4C(void)
{
    if (gUnk_03001978) {
        gUnk_03001978 = 0;
        return 1;
    }
    return 0;
}
