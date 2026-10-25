#include "player.h"

u8 sub_08047DDC(struct Player *p)
{
    s32 d;

    if ((p->x5C & 0xF) == 2 && p->x4C > 0) {
        d = p->boxBottom - gPlayer[p->x4C].y;
        if (d < 0)
            d = gPlayer[p->x4C].y - p->boxBottom;
        if (d > 0x800) {
            p->x5C &= ~0xF;
            return 1;
        }
    }
    return 0;
}
