#include "obj19.h"

void sub_0806C544(struct Player *o)
{
    if (o->x00 == 0x87) {
        o->x = gUnk_030006E4->x108 << 8;
        o->y = gUnk_030006E4->x10A << 8;
    } else {
        o->x = gUnk_030006E4->x10C << 8;
        o->y = gUnk_030006E4->x10E << 8;
    }
}
