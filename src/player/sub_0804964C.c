#include "player.h"

extern u8 gUnk_03001990;

u8 sub_0804964C(void)
{
    if (gUnk_03001990 & 0x10)
        return 1;
    return 0;
}
