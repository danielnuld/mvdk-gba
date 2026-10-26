/* NONMATCHING: same code as sub_08065730 (which matches) but the ROM allocates the B-flag in r1 and merges the A-branch tail; registers only */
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
    u8 pad_13[0x2D];
    u8 pad_40;
    u8 x41;
    u8 pad_42[0x12];
    u32 x54;
    u8 pad_58[0x14];
    struct Box box[1];
    u8 pad_94[0x78];
    u8 xE4;
    u8 xE5;
    u8 xE6;
    u8 pad_E7[5];
    u32 xEC;
    u32 xF0;
    u8 xF4;
    u8 xF5;
    u8 xF6;
    u8 xF7;
    u8 pad_F8[8];
    u32 x100;
    u32 x104;
};

extern struct Mario *gUnk_030006E0;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001D54;
extern struct AnimEntry gUnk_08664A68[];

void sub_080659C0(struct Player *);
void sub_0806715C(struct Player *);
void sub_0804A424(struct Player *p);

void sub_080654AC(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    struct Mario *m;

    o->xA4 = (u32)sub_080659C0;
    o->xA8 = (u32)sub_0806715C;
    o->x99 = 1;
    p->x00 = type;
    if (gUnk_030019A0 & 0x40000)
        p->x04 = 5;
    else if (gUnk_03001D54 != 0)
        p->x04 = 3;
    else
        p->x04 = 0;
    p->x06 = 8;
    e = &gUnk_08664A68[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030006E0->x41 = p->oam.paletteNum = desc->x06;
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
    gUnk_030006E0->xE4 = 0;
    gUnk_030006E0->xE5 = e->x16;
    gUnk_030006E0->xE6 = e->x17;
    if (gUnk_030019A0 & 0x40000) {
        gUnk_030006E0->xF4 = 1;
        p->x40 = 1;
        p->oam.hFlip = 1;
        gUnk_030006E0->xEC = 0x100000;
        p->x5C = 0x100000;
    } else if (gUnk_03001D54 != 0) {
        if (gUnk_03001D54 == 1) {
            gUnk_030006E0->xF4 = 1;
            p->x40 = 1;
            p->oam.hFlip = 1;
        } else {
            gUnk_030006E0->xF4 = 0;
            p->x40 = 0;
            p->oam.hFlip = 0;
        }
        gUnk_030006E0->xEC = 0x100000;
        p->x5C = 0x100000;
    } else {
        gUnk_030006E0->xF4 = 1;
        gUnk_030006E0->xEC = 0;
    }
    m = gUnk_030006E0;
    m->xF0 = 0x8000;
    if (gUnk_03001D54 != 0 || (gUnk_030019A0 & 0x40000)) {
        ((struct Box *)p->x84)->x13 = 7;
        m->xF7 = 7;
    } else {
        ((struct Box *)p->x84)->x13 = 0x14;
        m->xF7 = 0x14;
    }
    gUnk_030006E0->xF5 = 2;
    gUnk_030006E0->xF6 = 2;
    gUnk_030006E0->x104 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    p->x5C = 0;
    p->x60 = 0x8000;
}
