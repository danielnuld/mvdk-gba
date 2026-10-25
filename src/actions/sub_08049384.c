#include "player.h"

u8 sub_08049384(struct Player *p)
{
    if (p->x0C & 2)
        return 1;
    return 0;
}
