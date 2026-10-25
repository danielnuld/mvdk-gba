#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern u8 gUnk_030003AC;

void sub_080537B4(struct Player *p)
{
    if (!sub_080527DC(p) && (p->x0C & 1)) {
        if (gUnk_030003AC == 0)
            sub_0804A644(p, 0, p->x40, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 7, p->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
