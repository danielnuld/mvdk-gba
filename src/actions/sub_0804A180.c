#include "player.h"

extern u32 gUnk_030019A0;

u8 sub_0804A180(void)
{
    if (gUnk_030019A0 & 0x8000000) {
        gUnk_030019A0 &= ~0x8000000;
        return 1;
    }
    return 0;
}
