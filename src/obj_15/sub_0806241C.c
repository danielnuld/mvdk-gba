#include "player.h"

extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_0806241C(struct Player *o)
{
    if (o->x0C & 1) {
        sub_0804A644(o, 4, o->x40, gUnk_0300068D, gUnk_086637A0);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}