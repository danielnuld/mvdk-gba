#include "obj18.h"

extern u32 gUnk_03001D50;

u32 sub_08063CAC(struct Player *o);
void sub_08066F28(struct Player *o);
void sub_0804A424(struct Player *p);

void sub_08063B20(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    struct Boss *b = gUnk_030006E0;
    u8 z = 0;

    b->x2C = 0xB4;
    b->x2E = 0;
    o->xA4 = (u32)sub_08063CAC;
    o->xA8 = (u32)sub_08066F28;
    gUnk_03001D50 = 0;
    b->x08 = p;
    b->x24 = p->x >> 8;
    b->x28 = p->y >> 8;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 0x13;
    e = &gUnk_086641E8[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    b->x11 = p->oam.paletteNum = desc->x06;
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
    p->x0A = z;
    gUnk_030006E0->act[0].x00 = z;
    gUnk_030006E0->act[0].x01 = e->x16;
    gUnk_030006E0->act[0].x02 = e->x17;
    gUnk_030006E0->act[0].x10 = z;
    gUnk_030006E0->act[0].x08 = 0x800000;
    gUnk_030006E0->act[0].x0C = 0x8000;
    gUnk_030006E0->act[0].x13 = 2;
    gUnk_030006E0->act[0].x11 = z;
    gUnk_030006E0->act[0].x12 = z;
    gUnk_030006E0->act[0].x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x800000;
    p->x60 = 0x8000;
    p->x34 = 3;
    gUnk_030006E0->x14 = 0;
    gUnk_030006E0->x00 = 6;
}
