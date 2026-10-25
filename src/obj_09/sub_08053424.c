#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

void sub_08053424(struct Player *p)
{
    if (((p->x5C & 0xF0) >> 4) & 4) {
        p->x5C &= ~0xFF;
        sub_0804A644(p, 0, p->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
