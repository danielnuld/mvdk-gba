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

struct Unk030006F0 {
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

extern struct AnimEntry gUnk_086695D8[];
extern u8 gUnk_03000718;
extern struct Unk030006F0 gUnk_030006F0;
extern u8 gUnk_03001E38;
extern u8 gUnk_03001E3C;

u32 sub_0806EF54(struct Player *);
u32 sub_0806F474(struct Player *);
void sub_0804A424(struct Player *p);

void sub_0806EDD0(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;

    o->xA4 = (u32)sub_0806EF54;
    o->xA8 = (u32)sub_0806F474;
    p->x00 = type;
    p->x04 = gUnk_03001E38 + 1;
    p->x06 = 5;
    p->x41 = gUnk_03001E38 + 0x32;
    e = &gUnk_086695D8[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_03000718 = p->oam.paletteNum = desc->x06;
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
    p->x0A = 0;
    gUnk_030006F0.x00 = 0;
    gUnk_030006F0.x01 = e->x16;
    gUnk_030006F0.x02 = e->x17;
    if ((gUnk_03001E3C & 7) == 1) {
        p->x40 = 0;
        gUnk_030006F0.x10 = 0;
    } else {
        p->x40 = 1;
        gUnk_030006F0.x10 = 1;
    }
    if ((gUnk_03001E3C & 0x70) == 0x10)
        p->x0A = 0;
    else
        p->x0A = 1;
    if (p->x04 != 1)
        gUnk_030006F0.x08 = 0x8000;
    else
        gUnk_030006F0.x08 = 0;
    gUnk_030006F0.x0C = 0;
    gUnk_030006F0.x13 = 10;
    gUnk_030006F0.x11 = 1;
    gUnk_030006F0.x12 = 2;
    gUnk_030006F0.x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x102000;
    p->x60 = 0;
}
