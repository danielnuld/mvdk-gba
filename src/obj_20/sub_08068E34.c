#include "obj20.h"

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08068E34(struct Player *o)
{
    if (o->x54 == 0x3C) {
        sub_08071990(0xAF, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x00 == 0x87) {
            if (o->x04 == 0x1E) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1F, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x12, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            }
        } else {
            if (o->x04 == 0x1E) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1F, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x12, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            }
        }
    }
}
