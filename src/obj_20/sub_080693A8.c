#include "obj20.h"

void sub_080693A8(struct Player *o)
{
    if (o->x04 == 0x1D) {
        struct World *w = gUnk_030006E4;
        if (o->y > w->x10A * 0x100 - 0x2000) return;
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x1E, x1AC);
        } else {
            OBJ20_CALL(0x1E, x1AD);
        }
    } else {
        struct World *w = gUnk_030006E4;
        if (o->y > w->x10A * 0x100 - 0x1000) return;
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x11, x1AC);
        } else {
            OBJ20_CALL(0x11, x1AD);
        }
    }
}
