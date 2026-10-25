#include "player.h"

extern u32 gUnk_03001A1C;

u8 sub_08048D80(void)
{
    if ((gUnk_03001A1C & 5) != 1)
        return 1;
    return 0;
}
