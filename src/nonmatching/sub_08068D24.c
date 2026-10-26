/* NONMATCHING: ldrh r1 + lsls/asrs of x04 (hoisted copy) not reproduced */
#include "obj20.h"

void sub_08068D24(struct Player *o)
{
    if ((o->x54 == 0x14 && o->x04 != 0x1A) || (o->x54 == 0x1E && o->x04 == 0x1A)) {
        s16 v = o->x04;
        s32 e = v;
        if (o->x00 == 0x87) {
            if (e == 0x1A) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1B, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x11, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            }
        } else {
            if (e == 0x1A) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1B, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x11, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            }
        }
    }
}
