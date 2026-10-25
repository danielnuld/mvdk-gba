#include "player.h"

struct Action {
    u8 pad_00[0x7];
    u8 x07;
};

extern u8 gUnk_03001990;

u8 sub_0804939C(struct Player *p, struct Action *a)
{
    if (p->x02 >= p->x03 - 1 && (gUnk_03001990 & a->x07))
        return 1;
    return 0;
}
