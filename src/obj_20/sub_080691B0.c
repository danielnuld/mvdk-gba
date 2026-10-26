#include "obj20.h"

void sub_080691B0(struct Player *o)
{
    if (o->x54 == 0xF) {
        sub_08071990(0xAC, 8, 0x10, 0x40, 0, 0x80, 0);
        o->x5C = 0x400000;
        if (o->x00 == 0x87) {
            OBJ20_CALL(0xA, x1AC);
        } else {
            OBJ20_CALL(0xA, x1AD);
        }
    }
}
