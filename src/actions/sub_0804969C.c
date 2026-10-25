#include "player.h"

struct Action {
    u8 pad_00[6];
    u8 x06;
};

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

u8 sub_0804969C(struct Player *p, struct Action *a)
{
    if (p->x4C != -1 && (p->x5C & (a->x06 % 16))) {
        struct Player *o = &gPlayer[p->x4C];
        if (((struct ActionList *)o->x84)->x0C & 0x2000)
            return 1;
    }
    return 0;
}
