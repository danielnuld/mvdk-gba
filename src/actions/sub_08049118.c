#include "player.h"

u8 sub_08049118(struct Player *p)
{
    if (p->x5C & 0x100) {
        p->x5C &= ~0x100;
        return 1;
    }
    return 0;
}
