/* NONMATCHING: register allocation: ROM keeps &gUnk_030003DA in r0 plus a copy in r3; ours one reg */
#include "player.h"

extern u16 gUnk_030003DC;
extern s16 gUnk_030003DA;
extern u16 gUnk_030003C0;

void sub_0805824C(struct Player *o);

void sub_080592DC(struct Player *o)
{
    if (o->x0C & 1) {
        gUnk_030003DC = gUnk_030003DA;
        if (gUnk_030003DA < gUnk_030003C0 - 1)
            gUnk_030003DA = gUnk_030003DC + 1;
        else
            gUnk_030003DA = 0;
        sub_0805824C(o);
    }
}
