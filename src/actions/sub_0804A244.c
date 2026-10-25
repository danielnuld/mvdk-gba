#include "player.h"

extern u32 gUnk_03001718;

/* linear congruential random number, 15 bits */
u32 sub_0804A244(void)
{
    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    return (gUnk_03001718 >> 16) & 0x7FFF;
}
