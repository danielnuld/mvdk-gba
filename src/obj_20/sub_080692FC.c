#include "obj20.h"

void sub_080692FC(struct Player *o)
{
    if (o->x54 == 0x1E) {
        sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
        o->x5C = 0x400000;
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x1A, x1AC);
        } else {
            OBJ20_CALL(0x1A, x1AD);
        }
    }
}
