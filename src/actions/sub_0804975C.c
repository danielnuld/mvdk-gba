#include "player.h"

u8 sub_0804975C(struct Player *p)
{
    struct Player *o;
    if (p->x4C != -1 && (p->x5C & 0xF) == 1) {
        o = &gPlayer[p->x4C];
        if (o->x00 == 0 && o->x32 >= 0)
            return 1;
    }
    return 0;
}
