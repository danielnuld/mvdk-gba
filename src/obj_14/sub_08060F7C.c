#include "player.h"

extern s16 gUnk_030005F2;

u8 sub_0805EE00(struct Player *o);
void sub_0805F0FC(struct Player *o);

void sub_08060F7C(struct Player *o)
{
    if (sub_0805EE00(o) == 0) {
        if (o->x54 >= gUnk_030005F2)
            sub_0805F0FC(o);
    }
}
