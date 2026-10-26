#include "obj20.h"

extern struct Tbl gUnk_08668D38;

void sub_0806CC68(struct Player *o)
{
    struct World *w = gUnk_030006E4;
    if (*((u8 *)w + 0x1B1) != 0)
        sub_0804A748((u8 *)w + 0x18, o, 0x10, o->x40, w->x12, &gUnk_08668D38);
}
