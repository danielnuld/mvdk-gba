#include "player.h"

extern u32 gUnk_030019A0;

u8 sub_0804A160(void)
{
    if (gUnk_030019A0 & 0x2000000)
        return 1;
    return 0;
}
