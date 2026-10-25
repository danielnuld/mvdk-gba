#include "player.h"

extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

u8 sub_0804FA30(struct Player *a, struct Player *b)
{
    u8 i, ia, ib;

    for (i = 0; i < gUnk_03001BC8; i++) {
        if (gUnk_03001BB0[i]->x3D == a->x3D)
            ia = i;
    }
    for (i = 0; i < gUnk_03001BC8; i++) {
        if (gUnk_03001BB0[i]->x3D == b->x3D)
            ib = i;
    }
    if (ia < ib)
        return 1;
    return 0;
}
