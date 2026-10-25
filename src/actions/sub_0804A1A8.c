#include "player.h"

extern u32 gUnk_030019A0;

/* consumes flag 0x4000000 of gUnk_030019A0 */
u8 sub_0804A1A8(void)
{
    if (gUnk_030019A0 & 0x4000000) {
        gUnk_030019A0 &= ~0x4000000;
        return 1;
    }
    return 0;
}
