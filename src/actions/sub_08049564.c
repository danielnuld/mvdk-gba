#include "player.h"

u8 sub_08049564(struct Player *p)
{
    if (p->x0C & 0x40)
        return 1;
    return 0;
}
