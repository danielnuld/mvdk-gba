#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];
extern u8 gUnk_03001BA0;

u8 sub_0804F9D4(void)
{
    s16 i;

    for (i = 0; i < gUnk_03001BC8; i++) {
        if ((u16)(gUnk_03001BB0[i]->x04 - 0x25) <= 2)
            return 0;
    }
    if (gUnk_03001BA0 || !gUnk_03001BC8)
        return 1;
    return 0;
}
