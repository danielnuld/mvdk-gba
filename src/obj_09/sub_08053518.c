#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

void sub_08053518(struct Player *p)
{
    sub_0804A644(p, 0xE, p->x40, gUnk_030003AD, gUnk_080B77F4);
    p->x5C &= ~0xF;
    p->x4C = -1;
}
