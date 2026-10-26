#include "player.h"

extern s16 gUnk_030005EA;
extern s16 gUnk_030005EC;
extern u16 gUnk_030005E0;

void sub_0805F0FC(struct Player *o);

void sub_08060FAC(struct Player *o)
{
    if (o->x0C & 1) {
        gUnk_030005EC = gUnk_030005EA;
        gUnk_030005EA = gUnk_030005EA < gUnk_030005E0 - 1 ? gUnk_030005EA + 1 : 0;
        sub_0805F0FC(o);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}
