#include "player.h"

struct Anim {
    u16 frame;
    u16 timer;
    u32 state;
};

/* an animation entry (0x38 bytes) */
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

extern struct Anim gUnk_03001D20[];
extern u32 gUnk_030005D8;
extern u8 gUnk_030005DC;
extern u8 gUnk_030005CC[];
extern u32 gUnk_03000550[], gUnk_03000560[], gUnk_03000570[], gUnk_03000580[];
extern u32 gUnk_03000590[], gUnk_030005A0[], gUnk_030005B0[], gUnk_030005C0[];
extern u16 gUnk_030005D0[];
extern u8 gUnk_03000548;
extern u16 gUnk_030005DE;
extern struct Player *gUnk_03001D38;
extern u16 gUnk_030005E0;
extern u32 gUnk_030005E4;
extern u8 gUnk_08662C30[];
extern u16 gUnk_03001C48, gUnk_03001C40;
extern s8 gUnk_03000B80;
extern u8 gUnk_03001D40, gUnk_03001D3C, gUnk_03001D44;
extern struct Player *gUnk_03001C78;
extern s32 gUnk_030005F8, gUnk_030005FC;
extern struct AnimEntry gUnk_08662CA4[];
extern u8 gUnk_030005E9;
extern struct Unk03001C50 gUnk_03001C50;
extern u16 gUnk_030005EA;

u32 sub_0805E628(struct Player *p);
u32 sub_08060E78(struct Player *p);
void sub_0804A424(struct Player *p);

void sub_0805E360(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;
    u8 i;

    for (i = 0; i < 3; i++) {
        gUnk_03001D20[i].timer = 0;
        gUnk_03001D20[i].frame = 0;
        gUnk_03001D20[i].state = 0;
    }
    gUnk_03001D20[0].timer = 0;
    gUnk_03001D20[0].frame = 0;
    gUnk_03001D20[0].state = 1;
    gUnk_030005D8 = 0x7800;
    gUnk_030005DC = 0;
    gUnk_030005CC[0] = 2;
    gUnk_030005CC[1] = 3;
    for (i = 0; i < 3; i++) {
        gUnk_03000550[i] = 0;
        gUnk_03000560[i] = 0;
        gUnk_03000570[i] = 0;
        gUnk_03000580[i] = 0;
        gUnk_03000590[i] = 0;
        gUnk_030005A0[i] = 0;
        gUnk_030005B0[i] = 0;
        gUnk_030005C0[i] = 0;
        gUnk_030005D0[i] = 0;
    }
    gUnk_03000548 = 0;
    gUnk_030005DE = 0;
    gUnk_03001D38 = p;
    gUnk_030005E0 = 5;
    gUnk_030005E4 = (u32)gUnk_08662C30;
    gUnk_03001C48 = 0;
    if (gUnk_03000B80 == 1)
        gUnk_03001C40 = 0x40;
    else
        gUnk_03001C40 = 0x38;
    o->xA4 = (u32)sub_0805E628;
    o->xA8 = (u32)sub_08060E78;
    gUnk_03001D40 = 0;
    gUnk_03001D3C = 0;
    gUnk_03001D44 = 0;
    gUnk_03001C78 = p;
    gUnk_030005F8 = p->x >> 8;
    gUnk_030005FC = p->y >> 8;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 0x16;
    e = &gUnk_08662CA4[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030005E9 = p->oam.paletteNum = desc->x06;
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
    gUnk_030005EA = 0;
}
