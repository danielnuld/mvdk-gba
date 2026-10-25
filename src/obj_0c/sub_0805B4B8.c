#include "player.h"

extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_0805A304(struct Player *o);

void sub_0805B4B8(struct Player *o)
{
    if (!sub_0805A304(o) && (o->x0C & 1))
        sub_0804A644(o, 0x15, 0, gUnk_0300042F, gUnk_08660EA8);
}
