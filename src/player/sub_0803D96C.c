#include "player.h"

struct Unk84 {
    u8 pad_00[0x18];
    s16 *x18;
    s16 *x1C;
};

extern u8 gUnk_03001990;
extern u8 gUnk_030019F4;
extern u8 gUnk_0300194C;

void sub_0803D96C(struct Player *p)
{
    u8 t;
    u16 i;

    if (p->x00 == 0 && p->x04 > 0x247 && p->x04 <= 0x260) {
        if ((p->x60 & 0x100) && !(p->x0C & 0x30) && p->x54 > 5 && (gUnk_03001990 & 4))
            p->x0C |= 0x10;
        if ((p->x60 & 0x200) && !(p->x0C & 0x30) && p->x54 > 5 && (gUnk_03001990 & 8))
            p->x0C |= 0x20;
    } else {
        if ((p->x60 & 0x100) && !(p->x0C & 0x30) && p->x54 > 10 && (gUnk_03001990 & 4))
            p->x0C |= 0x10;
        if ((p->x60 & 0x200) && !(p->x0C & 0x30) && p->x54 > 10 && (gUnk_03001990 & 8))
            p->x0C |= 0x20;
    }

    if (p->x0C & 0x10) {
        if (p->x60 & 0x20000000) {
            if (gUnk_030019F4 & 4)
                p->x30 = -((struct Unk84 *)p->x84)->x18[p->x08];
            else
                p->x30 = -((struct Unk84 *)p->x84)->x18[p->x08] >> 1;
        } else {
            p->x30 = -((struct Unk84 *)p->x84)->x18[p->x08];
        }
    } else if ((t = p->x0C & 0x20) != 0) {
        if (!(p->x60 & 0x20000000) || (gUnk_030019F4 & 8))
            p->x30 = ((struct Unk84 *)p->x84)->x18[p->x08];
        else
            p->x30 = ((struct Unk84 *)p->x84)->x18[p->x08] >> 1;
    } else if (p->x60 & 0x300) {
        p->x30 = t;
    } else if (p->x60 & 0x20000000) {
        if ((s8)p->x40 == 0) {
            if (gUnk_030019F4 & 4)
                p->x30 = -((struct Unk84 *)p->x84)->x18[p->x08];
            else
                p->x30 = -((struct Unk84 *)p->x84)->x18[p->x08] >> 1;
        } else {
            if (gUnk_030019F4 & 8)
                p->x30 = ((struct Unk84 *)p->x84)->x18[p->x08];
            else
                p->x30 = ((struct Unk84 *)p->x84)->x18[p->x08] >> 1;
        }
    } else {
        if ((s8)p->x40 == 0)
            p->x30 = -((struct Unk84 *)p->x84)->x18[p->x08];
        else
            p->x30 = ((struct Unk84 *)p->x84)->x18[p->x08];
    }

    i = p->x08;
    if (p->x00 == 0)
        p->x30 >>= gUnk_0300194C;
    p->x32 = -((struct Unk84 *)p->x84)->x1C[i];
    p->x50 += p->x32;
}
