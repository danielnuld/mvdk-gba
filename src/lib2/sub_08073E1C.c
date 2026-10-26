#include "snd.h"

void sub_08073E1C(void)
{
    gUnk_03000840.state = 0;
    REG_SOUNDCNT_L &= 0xFF00;
}
