#include "player.h"

u8 sub_08047D18(struct Player *p)
{
    if (p->x0C & 1)
        return 1;
    return 0;
}
