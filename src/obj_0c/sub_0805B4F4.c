#include "player.h"

extern u32 gUnk_03001A1C;

u8 sub_0805A304(struct Player *o);
void sub_0805A594(struct Player *o);

void sub_0805B4F4(struct Player *o)
{
    if ((!sub_0805A304(o) || !(gUnk_03001A1C & 0x20000000)) && (o->x0C & 1))
        sub_0805A594(o);
}
