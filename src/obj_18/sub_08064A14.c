#include "obj18.h"

extern struct AnimEntry gUnk_08664698[];

u32 sub_08064BC4(struct Player *o);
void sub_08067118(struct Player *o);
void sub_0804A424(struct Player *p);

void sub_08064A14(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    u8 z;

    o->xA4 = (u32)sub_08064BC4;
    o->xA8 = (u32)sub_08067118;
    o->x99 = 1;
    z = 0;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 3;
    e = &gUnk_08664698[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E0->x3E = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = z;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)&gUnk_030006E0->act[e->x00];
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    p->x0A = gUnk_030006E0->x12;
    gUnk_030006E0->act[1].x00 = z;
    gUnk_030006E0->act[1].x01 = e->x16;
    gUnk_030006E0->act[1].x02 = e->x17;
    if (gUnk_030006E0->x30 != 0) {
        gUnk_030006E0->act[1].x10 = z;
        p->x40 = z;
        p->oam.hFlip = 0;
    } else {
        gUnk_030006E0->act[1].x10 = 1;
        p->x40 = 1;
        p->oam.hFlip = 1;
    }
    {
        struct Boss *b = gUnk_030006E0;
        u8 v;
        b->act[1].x08 = 0;
        b->act[1].x0C = 0x208000;
        *(u8 *)(p->x84 + 0x13) = v = 6;
        b->act[1].x13 = v;
    }
    gUnk_030006E0->act[1].x11 = 0;
    gUnk_030006E0->act[1].x12 = 0;
    gUnk_030006E0->act[1].x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0;
    p->x60 = 0x208000;
}
