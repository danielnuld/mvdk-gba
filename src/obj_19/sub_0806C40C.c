#include "obj19.h"

void sub_0806C40C(struct Player *o)
{
    s32 y = gUnk_030006E4->x10A << 8;

    if (o->y <= y) {
        o->y = y;
        sub_0804A748(&gUnk_030006E4->x18, o, 3, *(u8 *)&o->x40, gUnk_030006E4->x11,
                     gUnk_086660E0 + gUnk_030006E4->x1AC * 0xAF0);
    }
}
