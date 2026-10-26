#include "snd.h"

void sub_08073DC4(void)
{
    if (gUnk_03000840.state == 2) {
        gUnk_03000840.state = 1;
        REG_SOUNDCNT_L &= 0xFF00;
    }
}
