#include "obj20.h"

void sub_08068D24(struct Player *o)
{
    u32 t;
    if ((o->x54 == 0x14 && ({ s32 c = o->x04; t = (u16)o->x04; c; }) != 0x1A) || (o->x54 == 0x1E && ({ s32 c = o->x04; t = (u16)o->x04; c; }) == 0x1A)) {
        if (o->x00 == 0x87) {
            if (({ u32 m = t; asm("" : "=r"(m) : "0"(m)); (s16)m; }) == 0x1A) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1B, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x11, o->x40, w->x11, &gUnk_086660E0[w->x1AC]);
            }
        } else {
            if (({ u32 m = t; asm("" : "=r"(m) : "0"(m)); (s16)m; }) == 0x1A) {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x1B, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            } else {
                struct World *w = gUnk_030006E4;
                sub_0804A748((u8 *)w + 0x18, o, 0x11, o->x40, w->x11, &gUnk_086660E0[w->x1AD]);
            }
        }
    }
}
