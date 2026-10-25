#include "player.h"

struct Action {
    u8 pad00[7];
    u8 x07;
    u8 pad08[4];
    s16 x0C;
};

extern u8 gUnk_030019A4;
extern u8 gUnk_030019F4;

u8 sub_08044680(struct Player *p, struct Action *a)
{
    if (p->x0E != 0)
        return 0;
    if ((p->y - (s32)p->x14 >= 0 ? p->y - (s32)p->x14 : (s32)p->x14 - p->y) >> 8 > 3)
        return 0;
    if ((p->x - (s32)p->x10 >= 0 ? p->x - (s32)p->x10 : (s32)p->x10 - p->x) >> 8 > 5)
        return 0;
    gUnk_030019A4 = 0;
    if (p->x54 < a->x0C && gUnk_030019F4 == a->x07)
        return 1;
    return 0;
}
