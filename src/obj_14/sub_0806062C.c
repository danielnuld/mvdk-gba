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

struct Unk03000608 {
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
    u32 x24;
};

struct Act13 {
    u8 pad_00[0x11];
    u8 x11;
    u8 x12;
    u8 x13;
};

extern struct AnimEntry gUnk_08663568[];
extern u8 gUnk_03000680[];
extern struct Unk03000608 gUnk_03000608[];
extern s32 gUnk_030005A0[];
extern s32 gUnk_030005B0[];
extern s32 gUnk_030005C0[];

void sub_08060934(struct Player *);
void sub_080610F0(struct Player *);
void sub_0804A424(struct Player *p);

void sub_0806062C(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    u32 z;
    u8 y;

    o->xA4 = (u32)sub_08060934;
    o->xA8 = (u32)sub_080610F0;
    o->x99 = 1;
    z = 0;
    y = 0;
    p->x00 = type;
    p->x04 = z;
    p->x06 = 4;
    e = &gUnk_08663568[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_03000680[1] = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = y;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = e->x00;
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    gUnk_03000608[1].x00 = y;
    gUnk_03000608[1].x01 = e->x16;
    gUnk_03000608[1].x02 = e->x17;
    gUnk_03000608[1].x10 = y;
    p->x40 = y;
    p->oam.hFlip = 0;
    gUnk_03000608[1].x08 = z;
    gUnk_03000608[1].x0C = 0x8000;
    gUnk_03000608[1].x13 = ((struct Act13 *)p->x84)->x13 = 5;
    ((struct Act13 *)p->x84)->x11 = gUnk_03000608[1].x11 = 2;
    ((struct Act13 *)p->x84)->x12 = gUnk_03000608[1].x12 = 2;
    gUnk_03000608[1].x20 = z;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = z;
    p->x60 = 0x8000;
    gUnk_030005A0[1] = z;
    gUnk_030005B0[1] = z;
    gUnk_030005C0[1] = z;
}
