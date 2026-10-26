#include "snd.h"

void sub_08073B18(void)
{
    s32 i;

    REG_SOUNDCNT_L |= 0xCC00;
    REG_SOUNDCNT_L &= 0xFF00;
    REG_SOUNDCNT_H |= 2;
    for (i = 0; i < 4; i++) {
        *gUnk_08B3A4AC[i].p0 = 0;
        *gUnk_08B3A4AC[i].p1 = 0;
    }
    gUnk_03000840.state = 0;
    gUnk_03000840.song = 0;
    gUnk_03000840.idx = 0;
    gUnk_03000840.delay = 0;
    *(u32 *)0x04000100 = 0x00C1FC00;
    REG_IE |= 8;
}
