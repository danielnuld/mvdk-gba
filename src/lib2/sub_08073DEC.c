#include "snd.h"

void sub_08073DEC(void)
{
    if (gUnk_03000840.state == 1) {
        gUnk_03000840.state = 2;
        REG_SOUNDCNT_L &= 0xFF00;
        REG_SOUNDCNT_L |= gUnk_03000840.x02;
    }
}
