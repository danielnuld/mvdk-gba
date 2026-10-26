#include "player.h"

struct Ent {
    s8 x00;
    u8 x01;
    u16 x02;
};

extern struct Ent *gUnk_030005E4;
extern s16 gUnk_030005EA;
extern u8 gUnk_0300196C;
extern u16 gUnk_030005E0;
extern u8 gUnk_030005E9;
extern u8 gUnk_08662CA4[];
extern u16 gUnk_030005F2;
extern u16 gUnk_030005EC;

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

static inline void adv(s16 *q)
{
    *q = *q < gUnk_030005E0 - 1 ? *q + 1 : 0;
}

void sub_0805F0FC(struct Player *o)
{
    struct Ent *e;

    e = &gUnk_030005E4[gUnk_030005EA];
    if (e->x00 == 5 && gUnk_0300196C == 2)
        adv(&gUnk_030005EA);
    else if (e->x00 == 6 && gUnk_0300196C == 1)
        adv(&gUnk_030005EA);
    else if (e->x00 == 7 && gUnk_0300196C == 3)
        adv(&gUnk_030005EA);
    e = &gUnk_030005E4[gUnk_030005EA];
    sub_0804A644(o, e->x00, e->x01, gUnk_030005E9, gUnk_08662CA4);
    gUnk_030005F2 = e->x02;
    o->x0A = 0;
    gUnk_030005EC = gUnk_030005EA;
    adv(&gUnk_030005EA);
}
