#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

extern s8 gUnk_03001924;

void sub_080534BC(struct Player *p)
{
    struct Player *o = &gPlayer[p->x4C];

    if (((u32 *)o->x84)[3] & 0x800000) {
        sub_0804A644(p, 0x29, p->x40, gUnk_030003AD, gUnk_080B77F4);
        gUnk_03001924 = -1;
    }
}
