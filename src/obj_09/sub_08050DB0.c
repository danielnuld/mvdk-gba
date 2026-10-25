#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08050DB0(struct Player *p)
{
    if (p->x0C & 1) {
        if (p->x04 == 8)
            sub_0804A644(p, 7, p->x40 ^ 1, gUnk_030003AD, gUnk_080B77F4);
        else if (p->x04 == 0x2E)
            sub_0804A644(p, 0x2F, p->x40 ^ 1, gUnk_030003AD, gUnk_080B77F4);
        else if (p->x04 == 0x30)
            sub_0804A644(p, 0x31, p->x40 ^ 1, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 10, p->x40 ^ 1, gUnk_030003AD, gUnk_080B77F4);
    }
}
