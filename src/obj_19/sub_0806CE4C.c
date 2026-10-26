#include "obj20.h"

extern struct Tbl gUnk_086691BC;

void sub_0806CE4C(struct Player *o)
{
    if (o->x54 > 0x1E) {
        o->x5C &= 0xFF6FFFFF;
        if (((o->x5C & 0xF0) >> 4) & 4) {
            gUnk_030006E4->pad_1AE[3] = 0;
            gUnk_030006E4->x11C = 0;
            sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, 10, o->x40, gUnk_030006E4->pad_10, &gUnk_086691BC);
        }
    }
}
