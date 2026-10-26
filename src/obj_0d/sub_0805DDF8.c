#include "player.h"

extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805DDF8(struct Player *o)
{
    if (o->x0C & 1) {
        sub_0804A644(o, 4, o->x40, gUnk_030004E9, gUnk_086622A8);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}
