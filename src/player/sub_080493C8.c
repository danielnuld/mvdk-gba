#include "player.h"

struct Action {
    u8 pad00[0xC];
    s16 x0C;
};

u8 sub_080493C8(struct Player *p, struct Action *a)
{
    if ((s32)p->x50 >= a->x0C << 8 && (p->x5C & 0x40))
        return 1;
    return 0;
}
