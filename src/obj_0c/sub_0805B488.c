#include "player.h"

extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805B488(struct Player *o)
{
    if (o->x0C & 1)
        sub_0804A644(o, 0x13, 0, gUnk_0300042F, gUnk_08660EA8);
}
