#include "player.h"

extern u8 gUnk_030003C9;
extern u8 gUnk_086604B8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_080592AC(struct Player *o)
{
    if (o->x0C & 1)
        sub_0804A644(o, 0xd, 0, gUnk_030003C9, gUnk_086604B8);
}
