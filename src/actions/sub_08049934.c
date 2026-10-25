#include "player.h"

u8 sub_08049934(struct Player *p)
{
    if ((p->x5C & 0x400) && (p->x60 & 0x80000)) {
        p->x5C &= ~0x400;
        p->x60 &= ~0x20000;
        return 1;
    }
    return 0;
}
