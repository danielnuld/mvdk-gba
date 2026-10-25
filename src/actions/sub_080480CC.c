#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

u8 sub_080480CC(struct Player *p, struct Action *a)
{
    if (p->x54 >= a->x0C + p->x41)
        return 1;
    return 0;
}
