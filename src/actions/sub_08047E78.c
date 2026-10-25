#include "player.h"

struct Action {
    u8 pad_00[0x8];
    s16 x08;
};

u8 sub_08047E78(struct Player *p, struct Action *a)
{
    if (p->x4C == -1 || gPlayer[p->x4C].x00 != a->x08)
        return 1;
    p->x4C = -1;
    return 0;
}
