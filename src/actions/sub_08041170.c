#include "player.h"

struct ActionList {
    u8 pad_00[0x18];
    s16 *x18;
    s16 *x1C;
};

void sub_08041170(struct Player *p)
{
    if (p->x40 == 0)
        p->x30 = -((struct ActionList *)p->x84)->x18[p->x08];
    else
        p->x30 = ((struct ActionList *)p->x84)->x18[p->x08];
    p->x32 = -((struct ActionList *)p->x84)->x1C[p->x08];
    p->x50 += p->x32;
}
