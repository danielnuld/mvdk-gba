#include "player.h"

extern u8 gUnk_03000420;
extern u8 gUnk_03000421;
extern u8 gUnk_03000422;
extern u8 gUnk_08660A68[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_080593F0(struct Player *o)
{
    if (o->x54 < o->x41)
        return;
    if (o->x04 == 9)
        sub_0804A644(o, 3, 0, gUnk_03000420, gUnk_08660A68);
    else if (o->x04 == 10)
        sub_0804A644(o, 4, 0, gUnk_03000421, gUnk_08660A68);
    else
        sub_0804A644(o, 5, 0, gUnk_03000422, gUnk_08660A68);
    gPlayer[o->x3D].x99 = 1;
}
