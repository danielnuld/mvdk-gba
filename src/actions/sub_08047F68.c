#include "player.h"

struct Action {
    u8 pad00[0x6];
    u8 x06;
    u8 pad07;
    s16 x08;
};

u8 sub_08047F68(struct Player *p, struct Action *a)
{
    if (p->x4C != -1 && (p->x5C & 0xF) == a->x06 && gPlayer[p->x4C].x00 == a->x08)
        return 1;
    return 0;
}
