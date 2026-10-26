#include "obj20.h"

extern struct Player *gUnk_030019AC;
extern u32 gUnk_030019A0;

void sub_08069C58(struct Player *o)
{
    if (o->x00 == 0x87) {
        struct Player *p;
        if (o->boxLeft < 0)
            OBJ20_CALL(0x2D, x1AC);
        p = gUnk_030019AC;
        if (((u32 *)p->x84)[3] & 0x1000000) return;
        if (o->y >= p->boxBottom - 0x200) return;
        if (o->boxBottom <= p->boxTop) return;
        if (p->boxLeft < 0) {
            gUnk_030019A0 |= 0x400000;
        } else {
            if (o->boxLeft + 0x200 > p->boxRight) return;
            if (o->boxRight - 0x200 <= p->boxLeft) return;
            p->x += o->boxLeft - p->boxRight;
        }
    } else {
        struct Player *p;
        if (o->boxRight > 0xEFFF)
            OBJ20_CALL(0x2D, x1AC);
        p = gUnk_030019AC;
        if (((u32 *)p->x84)[3] & 0x1000000) return;
        if (o->boxTop >= p->boxBottom - 0x200) return;
        if (o->boxBottom <= p->boxTop) return;
        if (p->boxRight > 0xF000) {
            gUnk_030019A0 |= 0x800000;
            p->x = 0xD000;
        } else {
            if (o->boxLeft + 0x200 > p->boxRight) return;
            if (o->boxRight - 0x200 <= p->boxLeft) return;
            p->x += o->boxRight - p->boxLeft;
        }
    }
}
