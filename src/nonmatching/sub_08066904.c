/* NONMATCHING: values and statement order right; register allocation differs (ROM keeps OAM ptr/desc/zero in r8/sl/sb) */
#include "gameworld.h"

extern struct AnimEntry gUnk_08664FE4[];
extern u8 gUnk_03001D54;

u32 sub_08066B04(struct Player *);
u32 sub_080671B8(struct Player *);
void sub_0804A424(struct Player *p);
u32 sub_080410B4(u32 slot, u32 a, u32 b);

void sub_08066904(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;

    o->xA4 = (u32)sub_08066B04;
    o->xA8 = (u32)sub_080671B8;
    o->x99 = 1;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 3;
    e = &gUnk_08664FE4[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    p->oam.paletteNum = desc->x06;
    gUnk_030006E0->x68 = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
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
    gUnk_030006E0->subs[9].x00 = 0;
    gUnk_030006E0->subs[9].x01 = e->x16;
    gUnk_030006E0->subs[9].x02 = e->x17;
    if (gUnk_03001D54 == 1) {
        gUnk_030006E0->subs[9].x10 = 0;
        p->x40 = 0;
        p->oam.hFlip = 0;
        p->x = 0xFFFFC000;
    } else {
        gUnk_030006E0->subs[9].x10 = 1;
        p->x40 = 1;
        p->oam.hFlip = 1;
        p->x = 0xF000;
    }
    p->x5C = gUnk_030006E0->subs[9].x08 = 0x100000;
    gUnk_030006E0->subs[9].x0C = 0x8000;
    ((struct WorldSub *)p->x84)->x13 = 0;
    gUnk_030006E0->subs[9].x13 = 0;
    gUnk_030006E0->subs[9].x11 = 2;
    gUnk_030006E0->subs[9].x12 = 2;
    gUnk_030006E0->subs[9].x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x60 = 0x8000;
    gUnk_030006E0->x64 = sub_080410B4(p->x3D, 0x99, 4);
    gUnk_030006E0->x0C = p;
}
