#include "player.h"

struct Action {
    u8 pad00[0xC];
    s16 x0C;
};

u8 sub_080480B0(struct Player *p, struct Action *a)
{
    if (p->x54 >= a->x0C)
        return 1;
    return 0;
}
