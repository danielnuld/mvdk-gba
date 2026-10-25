#include "player.h"

extern u16 gUnk_03000428;
extern u16 gUnk_0300042C;

void sub_0805A594(struct Player *o);

void sub_0805B3BC(struct Player *o)
{
    if (o->x0C & 1) {
        gUnk_03000428 = 0;
        gUnk_0300042C = 3;
        sub_0805A594(o);
    }
}
