#include "player.h"

extern u16 gUnk_030003DC;
extern s16 gUnk_030003DA;
extern u16 gUnk_030003C0;

void sub_0805824C(struct Player *o);

void sub_080592DC(struct Player *o)
{
    if (o->x0C & 1) {
        gUnk_030003DC = gUnk_030003DA;
        gUnk_030003DA = gUnk_030003DA < gUnk_030003C0 - 1 ? gUnk_030003DA + 1 : 0;
        sub_0805824C(o);
    }
}
