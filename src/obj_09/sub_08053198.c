#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08053198(struct Player *p)
{
    sub_0804A644(p, 0x12, p->x40, gUnk_030003AD, gUnk_080B77F4);
}
