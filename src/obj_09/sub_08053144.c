#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

/* toggles between animations 0x11 and 0x12 */
void sub_08053144(struct Player *o)
{
    if (o->x04 == 0x11)
        sub_0804A644(o, 0x12, o->x40, gUnk_030003AD, gUnk_080B77F4);
    else
        sub_0804A644(o, 0x11, o->x40, gUnk_030003AD, gUnk_080B77F4);
}
