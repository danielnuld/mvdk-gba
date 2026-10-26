#include "obj19.h"

void sub_08039B64(u8 slot);

void sub_0806C89C(struct Player *o)
{
    if (o->x <= 0x77FF && gUnk_030006E4->x08->x04 == 6) {
        sub_08039B64(o->x3D);
    } else {
        if (gUnk_030006E4->x0C->x04 == 6)
            sub_08039B64(o->x3D);
    }
}
