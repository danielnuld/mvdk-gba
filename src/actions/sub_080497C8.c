#include "player.h"

extern u8 gUnk_03000938;
extern u8 gUnk_0300196C;

u8 sub_080497C8(struct Player *p, void *a)
{
    u8 r;
    if (gUnk_03000938 == 2)
        return 0;
    r = 0;
    if (gUnk_0300196C == 1)
        r = 1;
    return r;
}
