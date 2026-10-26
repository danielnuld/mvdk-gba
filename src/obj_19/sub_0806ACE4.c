#include "obj19ctx.h"

void sub_0806ACE4(struct Player *o)
{
    if (o->x54 > 0xB3) {
        sub_0806CF2C();
        sub_08071990(0xB3, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_0804A748(&gUnk_030006E4->x18, o, 8, o->x40, gUnk_030006E4->x10, gUnk_086691BC);
        sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x08, 0x30, gUnk_030006E4->x08->x40, gUnk_030006E4->x11,
                     gUnk_086660E0[gUnk_030006E4->x1AC]);
        sub_0804A748(&gUnk_030006E4->x18, gUnk_030006E4->x0C, 0x31, gUnk_030006E4->x0C->x40, gUnk_030006E4->x11,
                     gUnk_086660E0[gUnk_030006E4->x1AD]);
    }
}
