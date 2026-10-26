/* NONMATCHING: 0x11C store is movs/lsls (ROM derives it from the pooled 0x1B1 with subs r3,#0x95); register choice differs */
#include "obj20.h"

extern struct Tbl gUnk_086691BC;

void sub_0806CE4C(struct Player *o)
{
    if (o->x54 > 0x1E) {
        o->x5C &= 0xFF6FFFFF;
        if (((o->x5C & 0xF0) >> 4) & 4) {
            struct World *w;
            *((u8 *)gUnk_030006E4 + 0x1B1) = 0;
            w = gUnk_030006E4;
            w->x11C = 0;
            sub_0804A748((u8 *)w + 0x18, o, 10, o->x40, w->pad_10, &gUnk_086691BC);
        }
    }
}
