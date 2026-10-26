#include "obj20.h"

void sub_080694B8(struct Player *o)
{
    if (o->x54 > 0x3B) {
        sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x22, x1AC);
        } else {
            OBJ20_CALL(0x22, x1AD);
        }
    }
}
