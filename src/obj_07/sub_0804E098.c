#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

/* 1 if another object of the list (not in animation 0x28) is on the same row, between x and us, closer than dist */
u8 sub_0804E098(struct Player *p, s32 x, s32 dist)
{
    s16 i;
    struct Player *o;

    if (x - p->x < 0) {
        for (i = (s8)p->x0A + 1; i < gUnk_03001BC8; i++) {
            o = gUnk_03001BB0[i];
            if (o->x04 != 0x28 && o->x <= p->x && p->y == o->y && p->x - o->x < dist)
                return 1;
        }
    } else {
        for (i = gUnk_03001BC8 - 1; i >= (s8)p->x0A + 1; i--) {
            o = gUnk_03001BB0[i];
            if (o->x04 != 0x28 && o->x >= p->x && p->y == o->y && o->x - p->x < dist)
                return 1;
        }
    }
    return 0;
}
