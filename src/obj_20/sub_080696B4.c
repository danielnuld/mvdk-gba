#include "obj20.h"

void sub_0806C818(void);

void sub_080696B4(struct Player *o)
{
    if (((o->x5C & 0xF0) >> 4) & 4) {
        if (o->x00 == 0x87) {
            OBJ20_CALL(0x26, x1AC);
        } else {
            OBJ20_CALL(0x26, x1AD);
        }
        if (!(gUnk_03001938 & 0x200)) {
            gUnk_03001938 |= 0x200;
            sub_0806C818();
            gUnk_030006E4->x11C = 0;
        }
        o->x5C = 0x500000;
    }
}
