#include "player.h"

extern struct Player *gUnk_030019AC;
extern s8 gUnk_03001924;

u8 sub_080499E0(struct Player *p, void *a)
{
    if (gUnk_030019AC->x0B != p->x3D && gUnk_03001924 != p->x3D)
        return 1;
    return 0;
}
