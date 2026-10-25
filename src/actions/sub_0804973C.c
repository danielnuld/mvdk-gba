#include "player.h"

extern u32 gUnk_03001938;

u8 sub_0804973C(void)
{
    if (!(gUnk_03001938 & 0x200))
        return 1;
    return 0;
}
