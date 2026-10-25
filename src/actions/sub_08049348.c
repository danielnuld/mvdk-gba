#include "player.h"

u8 sub_08049348(struct Player *p)
{
    if ((p->x60 & 0x40000) && (p->x5C & 0x800)) {
        p->x60 &= ~0x40000;
        p->x5C &= ~0x800;
        return 1;
    }
    return 0;
}
