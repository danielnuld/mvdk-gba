#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

extern struct Player *gUnk_030019AC;

u8 sub_08049B68(struct Player *p)
{
    struct Player *m = gUnk_030019AC;

    if (p->x >= m->x && m->y == p->y - 0x1000 && (((struct ActionList *)m->x84)->x0C & 0x4000))
        return 1;
    return 0;
}
