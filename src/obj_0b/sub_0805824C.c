#include "player.h"

struct Slot {
    void *list;
    s8 x04;
    u8 x05;
    u16 x06;
};

extern struct Slot *gUnk_030003C4;
extern s16 gUnk_030003DA;
extern s16 gUnk_030003DC;
extern u16 gUnk_030003C0;
extern u8 gUnk_030003CB;
extern u8 gUnk_0300196C;
extern u8 gUnk_030003C9;
extern u8 gUnk_086604B8[];
extern u16 gUnk_030003E2;

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_0805824C(struct Player *o)
{
    struct Slot *e = &gUnk_030003C4[gUnk_030003DA];

    gUnk_030003CB = 1;
    if (e->x04 == 5 && gUnk_0300196C == 2)
        gUnk_030003DA = gUnk_030003DA < gUnk_030003C0 - 1 ? gUnk_030003DA + 1 : 0;
    else if (e->x04 == 6 && gUnk_0300196C == 1)
        gUnk_030003DA = gUnk_030003DA < gUnk_030003C0 - 1 ? gUnk_030003DA + 1 : 0;
    else if (e->x04 == 7 && gUnk_0300196C == 3)
        gUnk_030003DA = gUnk_030003DA < gUnk_030003C0 - 1 ? gUnk_030003DA + 1 : 0;
    e = &gUnk_030003C4[gUnk_030003DA];
    sub_0804A644(o, e->x04, e->x05, gUnk_030003C9, gUnk_086604B8);
    gUnk_030003E2 = e->x06;
    o->x0A = 0;
    gUnk_030003DC = gUnk_030003DA;
    gUnk_030003DA = gUnk_030003DA < gUnk_030003C0 - 1 ? gUnk_030003DA + 1 : 0;
}
