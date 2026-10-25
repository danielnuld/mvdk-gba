#include "player.h"

extern u32 gUnk_030019A0;

u8 sub_08048F8C(void)
{
    if (gUnk_030019A0 & 0x40000)
        return 1;
    return 0;
}
