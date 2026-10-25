#include "player.h"

extern u32 gUnk_03001718;

u8 sub_08048540(void)
{
    gUnk_03001718 = gUnk_03001718 * 0x41C64E6D + 0x3039;
    if ((s32)((gUnk_03001718 >> 16) & 0x3FF) <= 0x3FD)
        return 0;
    return 1;
}
