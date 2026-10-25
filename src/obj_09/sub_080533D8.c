#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

void sub_080533D8(struct Player *p)
{
    if (!sub_080527DC(p) && !sub_08052A64(p) && (p->x0C & 1))
        sub_0804A644(p, 10, p->x40, gUnk_030003AD, gUnk_080B77F4);
}
