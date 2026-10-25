#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

u8 sub_0804FAB0(struct Player *p, s32 w)
{
    s16 i;

    for (i = 0; i < gUnk_03001BC8; i++) {
        struct Player *o = gUnk_03001BB0[i];

        if (o->x3D != p->x3D) {
            if (o->x - p->x >= 0 ? o->x - p->x < w : p->x - o->x < w)
                return 0;
        }
    }
    return 1;
}
