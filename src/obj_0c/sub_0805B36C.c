#include "player.h"

extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805B36C(struct Player *o)
{
    u16 t;

    if (o->x0C & 1) {
        t = o->x54;
        sub_0804A644(o, 4, o->x40, gUnk_0300042F, gUnk_08660EA8);
        o->x54 = t;
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}
