#include "obj20.h"

void sub_08068C28(struct Player *o)
{
    if (o->x00 == 0x87) {
        struct World *w = gUnk_030006E4;
        if (o->x < w->x108 * 0x100 - 0x20) return;
        if (o->x > w->x108 * 0x100 + 0x20) return;
        if (o->y < w->x10A * 0x100 - 0x20) return;
        if (o->y > w->x10A * 0x100 + 0x20) return;
        sub_0804A748((u8 *)w + 0x18, o, 7, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
    } else {
        struct World *w = gUnk_030006E4;
        if (o->x < w->x10C * 0x100 - 0x20) return;
        if (o->x > w->x10C * 0x100 + 0x20) return;
        if (o->y < w->x10E * 0x100 - 0x20) return;
        if (o->y > w->x10E * 0x100 + 0x20) return;
        sub_0804A748((u8 *)w + 0x18, o, 7, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
    }
}
