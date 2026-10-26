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

struct Item {
    u32 x00;
    u32 x04;
    u32 x08;
};

struct Res {
    u8 pad_00[8];
    struct Player *x08;
    struct Player *x0C;
    u8 pad_10;
    u8 x11;
    u8 pad_12[0x2E];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 pad_43[5];
    u32 x48;
    u32 x4C;
    u8 x50;
    u8 x51;
    u8 x52;
    u8 x53;
    u8 pad_54[0xC];
    u32 x60;
};

extern struct Res *gUnk_030006E4;
extern struct AnimEntry gUnk_086660E0[];

void sub_08068310(struct Player *);
void sub_0806C3F8(struct Player *);
void sub_0804A424(struct Player *p);

void sub_08068160(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    struct Res *r;

    o->xA4 = (u32)sub_08068310;
    o->xA8 = (u32)sub_0806C3F8;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 0x32;
    e = &gUnk_086660E0[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E4->x11 = p->oam.paletteNum = desc->x06;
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
    p->x0A = 0;
    gUnk_030006E4->x40 = 0;
    gUnk_030006E4->x41 = e->x16;
    gUnk_030006E4->x42 = e->x17;
    gUnk_030006E4->x48 = 0x40;
    gUnk_030006E4->x4C = 0x8000;
    gUnk_030006E4->x53 = 3;
    gUnk_030006E4->x51 = 0;
    gUnk_030006E4->x52 = 2;
    r = gUnk_030006E4;
    r->x60 = 0;
    if (p->x00 == 0x87) {
        r->x08 = p;
        r->x50 = 1;
        p->x40 = 1;
        p->oam.hFlip = 1;
    } else {
        r->x0C = p;
        r->x50 = 0;
        p->x40 = 0;
        p->oam.hFlip = 0;
    }
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x500000;
    p->x60 = 0x8000;
    ((struct Item *)p->x84)->x08 |= 0x80040;
}
