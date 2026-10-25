#include "player.h"

extern s8 gUnk_03001924;
extern struct Player *gUnk_030019AC;

u8 sub_080499AC(struct Player *p)
{
    if (gUnk_03001924 != p->x3D && gUnk_030019AC->x0B != p->x3D)
        return 0;
    return 1;
}
