#include "player.h"

extern u8 gUnk_03001B68;

s8 sub_0804604C(struct Player *p, void *a);

s32 sub_080488F8(struct Player *p, void *a)
{
    s32 r;

    if (gUnk_03001B68)
        r = sub_0804604C(p, a);
    else
        r = 0;
    return r;
}
