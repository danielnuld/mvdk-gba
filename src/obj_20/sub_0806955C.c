#include "obj20.h"

void sub_0806955C(struct Player *o)
{
    if (o->y < gUnk_030006E4->x10A * 0x100) return;
    sub_08071990(0xAF, 8, 0x10, 0x40, 0, 0x80, 0);
    if (o->x00 == 0x87) {
        OBJ20_CALL(0x12, x1AC);
    } else {
        OBJ20_CALL(0x12, x1AD);
    }
}
