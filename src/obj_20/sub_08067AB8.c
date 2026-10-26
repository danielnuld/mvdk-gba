#include "player.h"

struct AnimEntry {
    u32 x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u16 x10;
    u16 x12;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 pad_18[0x20];
};

struct Desc {
    u8 pad_00[6];
    u16 x06;
};

struct Res {
    u8 pad_00[0x14];
    u8 pad_14[2];
    u8 x16;
    u8 pad_17[0x79];
    u8 x90;
    u8 x91;
    u8 x92;
    u8 pad_93[5];
    u32 x98;
    u32 x9C;
    u8 xA0;
    u8 xA1;
    u8 xA2;
    u8 xA3;
    u8 pad_A4[0xC];
    u32 xB0;
    u8 pad_B4[0x5F];
    u8 x113;
};

extern struct Res *gUnk_030006E4;
extern struct AnimEntry gUnk_08665968[];

void sub_08067C30(struct Player *);
void sub_0806C2F8(struct Player *);
void sub_0804A424(struct Player *p);

void sub_08067AB8(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;

    p->x += -0x800;
    o->xA4 = (u32)sub_08067C30;
    o->xA8 = (u32)sub_0806C2F8;
    o->x99 = 0;
    p->x00 = type;
    p->x04 = 3;
    p->x06 = 0xE;
    e = &gUnk_08665968[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E4->x16 = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = 0;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)gUnk_030006E4 + 0x18 + e->x00 * 0x28;
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    p->x0A = gUnk_030006E4->x113;
    gUnk_030006E4->x90 = 0;
    gUnk_030006E4->x91 = e->x16;
    gUnk_030006E4->x92 = e->x17;
    gUnk_030006E4->xA0 = 0;
    gUnk_030006E4->x98 = 0x100000;
    gUnk_030006E4->x9C = 0x8000;
    gUnk_030006E4->xA3 = 0;
    gUnk_030006E4->xA1 = 0;
    gUnk_030006E4->xA2 = 2;
    gUnk_030006E4->xB0 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x100000;
    p->x60 = 0x8000;
}
