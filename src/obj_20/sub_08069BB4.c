#include "obj20.h"

void sub_08069BB4(struct Player *o)
{
    if (o->x54 == 0x3C) {
        sub_08071990(0xAF, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x2C, x1AC);
        } else {
            OBJ20_CALL(0x2C, x1AD);
        }
    }
}
