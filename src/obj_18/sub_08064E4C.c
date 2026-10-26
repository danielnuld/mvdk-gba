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

struct Box {
    u8 pad_00[0x13];
    u8 x13;
    u8 pad_14[0x14];
};

struct Mario {
    u8 pad_00[0x12];
    u8 x12;
    u8 pad_13[0x1D];
    u8 x30;
    u8 pad_31[0xE];
    u8 x3F;
    u8 pad_40[0x2C];
    struct Box box[1];
    u8 pad_94[0x28];
    u8 xBC;
    u8 xBD;
    u8 xBE;
    u8 pad_BF[5];
    u32 xC4;
    u32 xC8;
    u8 xCC;
    u8 xCD;
    u8 xCE;
    u8 xCF;
    u8 pad_D0[0xC];
    u32 xDC;
};

extern struct Mario *gUnk_030006E0;
extern struct AnimEntry gUnk_086647BC[];

void sub_08064FFC(struct Player *);
void sub_08067148(struct Player *);
void sub_0804A424(struct Player *p);

void sub_08064E4C(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    struct Mario *m;
    u32 v;

    o->xA4 = (u32)sub_08064FFC;
    o->xA8 = (u32)sub_08067148;
    o->x99 = 1;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 2;
    e = &gUnk_086647BC[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E0->x3F = p->oam.paletteNum = desc->x06;
    p->oam.x = p->x >> 8;
    p->oam.y = p->y >> 8;
    p->x0F = 0;
    p->x88 = e->x04;
    p->x94 = e->x0C;
    p->x8C = (u32)e->x08;
    p->x84 = (u32)&gUnk_030006E0->box[e->x00];
    p->x03 = e->x15;
    p->x56 = e->x10;
    p->x58 = e->x14;
    p->x5A = e->x12;
    p->x0A = gUnk_030006E0->x12;
    gUnk_030006E0->xBC = 0;
    gUnk_030006E0->xBD = e->x16;
    gUnk_030006E0->xBE = e->x17;
    if (gUnk_030006E0->x30 != 0) {
        gUnk_030006E0->xCC = 0;
        p->x40 = 0;
        p->oam.hFlip = 0;
    } else {
        gUnk_030006E0->xCC = 1;
        p->x40 = 1;
        p->oam.hFlip = 1;
    }
    m = gUnk_030006E0;
    m->xC4 = 0;
    m->xC8 = 0x208000;
    ((struct Box *)p->x84)->x13 = 8;
    m->xCF = 8;
    gUnk_030006E0->xCD = 0;
    gUnk_030006E0->xCE = 0;
    gUnk_030006E0->xDC = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0;
    p->x60 = 0x208000;
}
