#include "player.h"

extern u8 gUnk_03001A50;

u8 sub_08049FDC(struct Player *p)
{
    if (p->x00 == 0xA1) {
        if (gUnk_03001A50 == 0)
            return 1;
    } else if (gUnk_03001A50 == 1)
        return 1;
    return 0;
}
