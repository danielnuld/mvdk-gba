#include "obj19.h"

extern struct Player *gUnk_030019AC;

void sub_0806C8E8(struct Player *o)
{
    if (gUnk_030019AC->x04 == 0x23F)
        sub_0804A748(&gUnk_030006E4->x18, o, 4, *(u8 *)&o->x40, gUnk_030006E4->x12, gUnk_08668D38);
}
