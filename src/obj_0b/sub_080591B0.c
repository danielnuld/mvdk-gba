#include "player.h"

extern s16 gUnk_030003E2;

u8 sub_08057E54(struct Player *o);
void sub_0805824C(struct Player *o);

void sub_080591B0(struct Player *o)
{
    if (!sub_08057E54(o) && o->x54 >= gUnk_030003E2)
        sub_0805824C(o);
}
