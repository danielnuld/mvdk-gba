#include "player.h"

extern u32 gUnk_03001A1C;

u8 sub_08048A54(void)
{
    if (gUnk_03001A1C & 2) {
        gUnk_03001A1C &= ~7;
        return 1;
    }
    return 0;
}
