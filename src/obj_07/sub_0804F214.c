#include "player.h"

extern u8 gUnk_03001BA0;
extern u32 gUnk_03001A1C;

u8 sub_0804F214(void)
{
    if (!gUnk_03001BA0)
        return 0;
    gUnk_03001A1C |= 0x800000;
    return 1;
}
