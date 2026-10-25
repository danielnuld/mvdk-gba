#include "player.h"

u8 sub_0804957C(struct Player *p)
{
    if (((p->x >> 8) & 3) == 0)
        return 1;
    return 0;
}
