#include "player.h"

u8 sub_080490AC(struct Player *p, void *a)
{
    if (p->x5C & 0x100) {
        p->x5C &= ~0x100;
        return 1;
    }
    return 0;
}
