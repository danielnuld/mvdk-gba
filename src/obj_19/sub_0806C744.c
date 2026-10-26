#include "obj19.h"

extern struct Player *gUnk_030019AC;

void sub_0806C744(struct Player *o)
{
    gUnk_030019AC->x43 = -1;
    gUnk_030006E4->x51 = 2;
    gUnk_030006E4->x52 = 2;
    o->x5C = 0x700000;
    ((u32 *)o->x84)[2] = 0;
}
