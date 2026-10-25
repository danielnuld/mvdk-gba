#include "player.h"

extern u32 gUnk_03001A1C;

u8 sub_08048E48(void)
{
    if (gUnk_03001A1C & 0x100)
        return 1;
    return 0;
}
