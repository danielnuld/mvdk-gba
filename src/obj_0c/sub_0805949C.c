#include "player.h"

/* an animation entry (0x38 bytes, as sub_0804A644's table) */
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

struct Unk03001C50 {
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

extern u16 gUnk_0300042C;
extern u16 gUnk_03001C48;
extern u16 gUnk_03001C40;
extern u8 gUnk_03000432;
extern u16 gUnk_03000444;
extern u16 gUnk_03000446;
extern u8 gUnk_03000435;
extern u8 gUnk_03000434;
extern u8 gUnk_03000437;
extern u8 gUnk_03000450;
extern u8 gUnk_03001C80;
extern u8 gUnk_03001C84;
extern struct Player *gUnk_03001C78;
extern struct AnimEntry gUnk_08660EA8[];
extern u8 gUnk_0300042F;
extern struct Unk03001C50 gUnk_03001C50;
extern u16 gUnk_0300043C;
extern u8 gUnk_03001C90[];

void sub_08059968(struct Player *);
void sub_08059AD0(struct Player *);
void sub_0804A424(struct Player *p);

void sub_0805949C(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    s16 i;

    gUnk_0300042C = 0;
    gUnk_03001C48 = 0;
    gUnk_03001C40 = 0;
    gUnk_03000432 = 1;
    gUnk_03000444 = 0;
    gUnk_03000446 = 0;
    gUnk_03000435 = 0;
    gUnk_03000434 = 0;
    gUnk_03000437 = 0;
    gUnk_03000450 = 1;
    gUnk_03001C80 = 0;
    gUnk_03001C84 = 0;
    o->xA4 = (u32)sub_08059968;
    o->xA8 = (u32)sub_08059AD0;
    gUnk_03001C78 = p;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 0x16;
    e = &gUnk_08660EA8[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_0300042F = p->oam.paletteNum = desc->x06;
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
    gUnk_03001C50.x00 = 0;
    gUnk_03001C50.x01 = e->x16;
    gUnk_03001C50.x02 = e->x17;
    gUnk_03001C50.x10 = 0;
    gUnk_03001C50.x08 = 0;
    gUnk_03001C50.x0C = 0x8000;
    gUnk_03001C50.x13 = 2;
    gUnk_03001C50.x11 = 0;
    gUnk_03001C50.x12 = 0;
    gUnk_03001C50.x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0x800000;
    p->x60 = 0x8000;
    gUnk_0300043C = 0;
    for (i = 0; i < 20; i++)
        gUnk_03001C90[i] = 0;
}
