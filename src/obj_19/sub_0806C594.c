#include "obj19.h"

void sub_0806C594(struct Player *o)
{
    if (o->x54 == 0x28) {
        if (o->x00 == 0x87)
            sub_0804A748(&gUnk_030006E4->x18, o, 0x24, *(u8 *)&o->x40, gUnk_030006E4->x11,
                         gUnk_086660E0 + gUnk_030006E4->x1AC * 0xAF0);
        else
            sub_0804A748(&gUnk_030006E4->x18, o, 0x24, *(u8 *)&o->x40, gUnk_030006E4->x11,
                         gUnk_086660E0 + gUnk_030006E4->x1AD * 0xAF0);
    }
}
