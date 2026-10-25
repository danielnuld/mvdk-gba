#include "player.h"

u8 sub_08049160(struct Player *p, void *a)
{
    if ((p->x5C & 0x400) && !(p->x60 & 0x40000000)) {
        p->x5C &= ~0x400;
        return 1;
    }
    return 0;
}
