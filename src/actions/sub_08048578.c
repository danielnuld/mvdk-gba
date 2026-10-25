#include "player.h"

extern u32 gUnk_03001718;

u8 sub_08048578(void)
{
    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    if ((s32)((gUnk_03001718 << 7) >> 23) <= 0x1FD)
        return 0;
    return 1;
}
