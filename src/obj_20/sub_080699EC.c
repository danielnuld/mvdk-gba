#include "obj20.h"

void sub_0806B2E8(void);

void sub_080699EC(struct Player *o)
{
    if (((o->x5C & 0xF0) >> 4) & 4) {
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x2D, x1AC);
        } else {
            OBJ20_CALL(0x2D, x1AD);
        }
        if (!(gUnk_03001938 & 0x200)) {
            gUnk_03001938 |= 0x200;
            sub_0806B2E8();
            gUnk_030006E4->x11C = 0;
        }
        o->x5C = 0x500000;
    }
}
