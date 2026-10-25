#include "player.h"

u8 sub_080491EC(struct Player *p)
{
    if ((p->x5C & 0x400) && (p->x60 & 0x10000)) {
        p->x5C &= ~0x400;
        p->x60 &= ~0x10000;
        return 1;
    }
    return 0;
}
