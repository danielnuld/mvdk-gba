#include "obj20.h"

extern struct Tbl gUnk_08668D38;

void sub_0806CAB8(struct Player *o)
{
    if (o->x > 0xC1FF) {
        struct World *w = gUnk_030006E4;
        sub_0804A748((u8 *)w + 0x18, o, 10, o->x40, w->x12, &gUnk_08668D38);
    }
}
