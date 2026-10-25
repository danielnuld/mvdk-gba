#include "player.h"

struct Action {
    u8 pad_00[6];
    u8 x06;
};

u8 sub_08047FA8(struct Player *p, struct Action *a)
{
    if (((p->x5C & 0xF0) >> 4) & a->x06) {
        if (p->x5C & 0xF)
            p->x50 = 0;
        return 1;
    }
    return 0;
}
