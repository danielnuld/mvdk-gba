#include "player.h"

struct PlayerAnim {
    u8 pad[0x18];
    u16 *x18;
    u16 *x1C;
};

void sub_0803D910(struct Player *p)
{
    struct PlayerAnim *a;

    if ((s8)p->x40 == 0)
        p->x30 = -(((struct PlayerAnim *)p->x84)->x18[p->x08] << 8);
    else
        p->x30 = ((struct PlayerAnim *)p->x84)->x18[p->x08] << 8;
    p->x32 = -(((struct PlayerAnim *)p->x84)->x1C[p->x08] << 8);
    p->x50 += p->x32;
}
