#include "obj18.h"

struct Step {
    s8 x00;
    u8 x01;
    u16 x02;
};

void sub_0806493C(struct Player *o)
{
    struct Step *e;

    e = &((struct Step *)gUnk_030006E0->x04)[gUnk_030006E0->x14];
    gUnk_030006E0->x13 = 1;
    if (e->x00 == 5 && gUnk_0300196C == 2) {
        gUnk_030006E0->x14 = gUnk_030006E0->x14 < gUnk_030006E0->x00 - 1 ? gUnk_030006E0->x14 + 1 : 0;
    } else if (e->x00 == 6 && gUnk_0300196C == 1) {
        gUnk_030006E0->x14 = gUnk_030006E0->x14 < gUnk_030006E0->x00 - 1 ? gUnk_030006E0->x14 + 1 : 0;
    } else if (e->x00 == 7 && gUnk_0300196C == 3) {
        gUnk_030006E0->x14 = gUnk_030006E0->x14 < gUnk_030006E0->x00 - 1 ? gUnk_030006E0->x14 + 1 : 0;
    }
    e = &((struct Step *)gUnk_030006E0->x04)[gUnk_030006E0->x14];
    sub_0804A748(&gUnk_030006E0->act[0], o, e->x00, e->x01, gUnk_030006E0->x11, gUnk_086641E8);
    gUnk_030006E0->x1C = e->x02;
    o->x0A = 0;
    gUnk_030006E0->x16 = gUnk_030006E0->x14;
    gUnk_030006E0->x14 = gUnk_030006E0->x14 < gUnk_030006E0->x00 - 1 ? gUnk_030006E0->x14 + 1 : 0;
}
