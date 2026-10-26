#include "obj20.h"

extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

void sub_08068F40(struct Player *o)
{
    if (o->x00 == 0x87) {
        struct Player *p;
        struct Player *q;
        if ((o->x >> 8) < ((p = gUnk_030006E4->x0C)->x >> 8) - 0x28) return;
        q = gUnk_030019AC;
        if (!(((u32 *)q->x84)[3] & 0x1000000)
            && o->boxTop < q->boxBottom - 0x200
            && o->boxBottom > q->boxTop
            && o->boxLeft <= q->boxLeft
            && p->boxRight >= q->boxRight)
            gUnk_030019A0 |= 0x400000;
        if ((o->x >> 8) < (gUnk_030006E4->x0C->x >> 8) - 0x20) return;
        if (o->x04 == 0x1F)
            OBJ20_CALL(0x20, x1AC);
        else
            OBJ20_CALL(0xB, x1AC);
    } else {
        s32 s;
        if ((gUnk_030006E4->x08->x >> 8) < (o->x >> 8) - 0x28) return;
        s = gUnk_030006E4->x08->x04;
        if (s == 0x12 || s == 0x10 || s == 0x11 || s == 0x1C || s == 0x1D || s == 0x1E || s == 0x1F) return;
        if (o->x04 == 0x1F)
            OBJ20_CALL(0x20, x1AD);
        else
            OBJ20_CALL(0xB, x1AD);
    }
}
