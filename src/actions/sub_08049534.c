#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

u8 sub_08049534(struct Player *p, struct Action *a)
{
    if ((s32)p->x50 >= a->x0C << 8)
        return 1;
    return 0;
}
