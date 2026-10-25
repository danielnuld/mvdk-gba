#include "player.h"

extern u32 gUnk_030019A0;

u8 sub_0804990C(void)
{
    if (gUnk_030019A0 & 0x1000) {
        gUnk_030019A0 &= ~0x1000;
        return 1;
    }
    return 0;
}
