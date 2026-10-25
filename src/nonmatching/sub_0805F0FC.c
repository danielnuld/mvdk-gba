/* NONMATCHING: layout/registers: the three advance arms (alias copies of &gUnk_030005EA, shared tail) not reproduced */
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

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805F0FC(struct Player *o)
{
    struct Ent *e;
    s16 *p;
    s32 idx;

    idx = gUnk_030005EA;
    e = &gUnk_030005E4[idx];
    p = &gUnk_030005EA;
    if (e->x00 == 5 && gUnk_0300196C == 2) {
        s16 *q = p;
        if (idx < gUnk_030005E0 - 1)
            *q = *p + 1;
        else
            *q = 0;
    } else if (e->x00 == 6 && gUnk_0300196C == 1) {
        s16 *q = p;
        if (*p < gUnk_030005E0 - 1)
            *q = *p + 1;
        else
            *q = 0;
    } else if (e->x00 == 7 && gUnk_0300196C == 3) {
        s16 *q = p;
        if (*p < gUnk_030005E0 - 1)
            *q = *p + 1;
        else
            *q = 0;
    }
    e = &gUnk_030005E4[gUnk_030005EA];
    sub_0804A644(o, e->x00, e->x01, gUnk_030005E9, gUnk_08662CA4);
    gUnk_030005F2 = e->x02;
    o->x0A = 0;
    gUnk_030005EC = gUnk_030005EA;
    if (gUnk_030005EA < gUnk_030005E0 - 1)
        gUnk_030005EA = gUnk_030005EA + 1;
    else
        gUnk_030005EA = 0;
}
