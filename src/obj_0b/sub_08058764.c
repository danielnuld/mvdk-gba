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

struct Unk030003F8 {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03[5];
    u32 x08;
    u32 x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 pad_14[0xC];
    u32 x20;
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Unk03000B90 gUnk_03000B90;
extern struct AnimEntry gUnk_08660A68[];
extern u8 gUnk_03000422;
extern u8 gUnk_030003CA;
extern struct Unk030003F8 gUnk_030003F8;

void sub_08059324(struct Player *);
void sub_080593A0(struct Player *);
void sub_0804A424(struct Player *p);

void sub_08058764(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;

    o->xA4 = (u32)sub_08059324;
    o->xA8 = (u32)sub_080593A0;
    o->x99 = 0;
    p->x00 = type;
    p->x04 = (gUnk_03000B90.x20 & 3) == 0 ? 0xB : 2;
    p->x06 = 0xD;
    e = &gUnk_08660A68[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_03000422 = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = 0;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = e->x00;
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    p->x0A = gUnk_030003CA;
    gUnk_030003F8.x00 = 0;
    gUnk_030003F8.x01 = e->x16;
    gUnk_030003F8.x02 = e->x17;
    gUnk_030003F8.x10 = 0;
    gUnk_030003F8.x08 = 0;
    gUnk_030003F8.x0C = 0x8000;
    gUnk_030003F8.x13 = 0;
    gUnk_030003F8.x11 = 0;
    gUnk_030003F8.x12 = 2;
    gUnk_030003F8.x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x900000;
    p->x60 = 0x8000;
}
