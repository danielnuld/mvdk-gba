#include "obj20.h"

extern struct Player *gUnk_030019AC;

#define CALLA() do { struct World *w = gUnk_030006E4; \
    sub_0804A748((u8 *)w + 0x18, o, 9, o->x40, w->x11, &gUnk_086660E0[w->x1AC]); } while (0)
#define CALLB() do { struct World *w = gUnk_030006E4; \
    sub_0804A748((u8 *)w + 0x18, o, 9, o->x40, w->x11, &gUnk_086660E0[w->x1AD]); } while (0)

void sub_080690D0(struct Player *o)
{
    if (o->x54 <= 10) return;
    if (o->x54 == 0x14) {
        if (o->x00 == 0x87) {
            CALLA();
        } else {
            CALLB();
        }
    } else {
        s32 x = gUnk_030019AC->x + 0x800;
        if (o->x > x) return;
        if (o->x + 0x2000 < x) return;
        if (o->y + 0x2000 >= gUnk_030019AC->y) return;
        if (o->x00 == 0x87) {
            CALLA();
        } else {
            CALLB();
        }
    }
}
