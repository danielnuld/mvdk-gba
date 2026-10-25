#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

u8 sub_0804954C(struct Player *p, struct Action *a)
{
    if (((s32)p->x50 >> 8) <= -a->x0C)
        return 1;
    return 0;
}
