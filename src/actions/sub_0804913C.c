#include "player.h"

u8 sub_0804913C(struct Player *p)
{
    if (p->x5C & 0x200) {
        p->x5C &= ~0x200;
        return 1;
    }
    return 0;
}
