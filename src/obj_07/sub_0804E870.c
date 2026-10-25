#include "player.h"

struct Dims {
    u8 x00;
    u8 halfW;  /* width in px / 2 (<< 7: half the width in 8.8) */
    u8 h;      /* height in px */
};

u8 sub_0804E870(struct Player *p, u8 type, s32 dist)
{
    struct Player *o = gPlayer;
    struct Dims *d = (struct Dims *)p->x84;
    s32 cx = p->x + (d->halfW << 7);
    s32 by = p->y + (d->h << 8);
    s32 i;

    for (i = 0; i < 20; i++, o++) {
        if (o->x98 && o->x00 == type) {
            struct Dims *e = (struct Dims *)o->x84;
            if (o->y + (e->h << 8) == by) {
                s32 dx = cx - o->x;
                s32 w = e->halfW << 7;
                if ((dx - w >= 0 ? dx - w : w - dx) <= dist)
                    return 1;
            }
        }
    }
    return 0;
}
