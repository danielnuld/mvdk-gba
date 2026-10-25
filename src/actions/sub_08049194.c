#include "player.h"

u8 sub_08049194(struct Player *p)
{
    if ((p->x5C & 0x800) && !(p->x60 & 0x40000000)) {
        p->x5C &= ~0x800;
        return 1;
    }
    return 0;
}
