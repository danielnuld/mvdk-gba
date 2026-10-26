#include "obj20.h"

extern struct Tbl gUnk_086691BC;

void sub_0806CDE8(struct Player *o)
{
    if (*((u8 *)gUnk_030006E4 + 0x1B1) != 0) {
        struct World *w;
        sub_08071990(0xB4, 0xC, 0x10, 0x40, 0, 0x80, 0);
        w = gUnk_030006E4;
        sub_0804A748((u8 *)w + 0x18, o, 9, o->x40, w->pad_10, &gUnk_086691BC);
        o->y = 0xFFFFE000;
    }
}
