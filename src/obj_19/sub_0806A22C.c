#include "obj19ctx.h"

void sub_0806A22C(struct Player *o, struct Player *p, u8 type, u8 slot, struct Obj19Desc *desc)
{
    struct Obj19Anim *e;

    o->xA4 = (u32)sub_0806A3A8;
    o->xA8 = (u32)sub_0806CCF0;
    gUnk_030006E4->x00 = (struct Obj19Mario *)p;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 0xC;
    e = &gUnk_086691BC[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E4->x10 = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = 0;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)&gUnk_030006E4->x18 + e->x00 * 0x28;
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    p->x0A = 0;
    gUnk_030006E4->x18.x00 = 0;
    gUnk_030006E4->x18.x01 = e->x16;
    gUnk_030006E4->x18.x02 = e->x17;
    gUnk_030006E4->x18.x10 = 0;
    gUnk_030006E4->x18.x08 = 0;
    gUnk_030006E4->x18.x0C = 0x8000;
    gUnk_030006E4->x18.x13 = 0x12;
    gUnk_030006E4->x18.x11 = 2;
    gUnk_030006E4->x18.x12 = 0;
    gUnk_030006E4->x18.x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x40 = 0;
    p->oam.hFlip = 0;
    p->x5C = 0x800000;
    p->x60 = 0x8000;
    p->y = 0xA800;
    p->x34 = 7;
}
