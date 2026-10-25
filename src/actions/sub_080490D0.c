#include "player.h"

extern u32 gUnk_03001A1C;
extern u8 gUnk_03001B60;

u8 sub_080490D0(struct Player *p)
{
    if ((gUnk_03001A1C & 0x400000) && (p->x5C & 0x100) && gUnk_03001B60 == 0) {
        gUnk_03001B60 = 1;
        p->x5C &= ~0x100;
        return 1;
    }
    return 0;
}
