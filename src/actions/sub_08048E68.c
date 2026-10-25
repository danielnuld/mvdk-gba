#include "player.h"

extern u32 gUnk_03001A1C;

u8 sub_08048E68(void)
{
    if (gUnk_03001A1C & 0x400)
        return 1;
    return 0;
}
