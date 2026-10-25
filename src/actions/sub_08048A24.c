#include "player.h"

struct Action {
    u8 pad_00[0x6];
    u8 x06;
    u8 pad_07[0x5];
    s16 x0C;
};

u8 sub_08048A24(struct Player *p, struct Action *a)
{
    if (p->x54 >= a->x0C && (((p->x5C & 0xF0) >> 4) & a->x06))
        return 1;
    return 0;
}
