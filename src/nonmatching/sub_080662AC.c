/* NONMATCHING: correct values and order; register allocation differs (ROM keeps the OAM pointer, the descriptor and a shared zero in r8/sl/sb) */
#include "gameworld.h"

extern struct AnimEntry gUnk_08664DE8[];

void sub_08066774(struct Player *);
void sub_080671A0(struct Player *);
void sub_0804A424(struct Player *p);

void sub_080662AC(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    struct World *w;
    struct OamData *oam;

    o->xA4 = (u32)sub_08066774;
    o->xA8 = (u32)sub_080671A0;
    o->x99 = 1;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 3;
    e = &gUnk_08664DE8[p->x04];
    o->xA0 = (u32)e;
    oam = &p->oam;
    *oam = *e->x08;
    w = gUnk_030006E0;
    p->oam.paletteNum = desc->x06;
    w->x50 = desc->x06;
    p->oam.x = p->x >> 8;
    oam->y = p->y >> 8;
    p->x0F = 0;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)&gUnk_030006E0->subs[e->x00];
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    p->x0A = gUnk_030006E0->x12;
    gUnk_030006E0->subs[6].x00 = 0;
    gUnk_030006E0->subs[6].x01 = e->x16;
    gUnk_030006E0->subs[6].x02 = e->x17;
    gUnk_030006E0->subs[6].x10 = 1;
    gUnk_030006E0->subs[6].x08 = 0;
    gUnk_030006E0->subs[6].x0C = 0x8000;
    ((struct WorldSub *)p->x84)->x13 = 0x13;
    gUnk_030006E0->subs[6].x13 = 0x13;
    gUnk_030006E0->subs[6].x11 = 2;
    gUnk_030006E0->subs[6].x12 = 2;
    gUnk_030006E0->subs[6].x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0;
    p->x60 = 0x8000;
    gUnk_030006E0->x44 = p;
}
