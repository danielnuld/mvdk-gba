#include "player.h"

u8 sub_080492D0(struct Player *p, void *a)
{
    if ((p->x5C & 0x800) && (p->x60 & 0x20000)) {
        p->x5C &= ~0x800;
        p->x60 &= ~0x20000;
        return 1;
    }
    return 0;
}
