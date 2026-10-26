#include "obj20.h"

void sub_0806925C(struct Player *o)
{
    struct World *w;
    if (o->x54 <= 0x14) return;
    w = gUnk_030006E4;
    if (o->y < w->x10A * 0x100 - 0x1000) return;
    if (o->x00 == 0x87) {
        sub_0804A748((u8 *)w + 0x18, o, 0x19, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
    } else {
        sub_0804A748((u8 *)w + 0x18, o, 0x19, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
    }
}
