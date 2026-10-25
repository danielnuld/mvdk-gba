#include "player.h"

u8 sub_08049264(struct Player *p)
{
    if ((p->x60 & 0x50000) == 0x50000) {
        p->x60 &= ~0x40000;
        p->x60 &= ~0x10000;
        return 1;
    }
    return 0;
}
