#include "player.h"

/* one animation of type 0x07 (0x38 bytes, table gUnk_080B5F80) */
struct Obj07Anim {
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
    u8 pad18[0x20];
};

struct Obj07Desc {
    u8 pad00[6];
    u16 x06;
};

struct Unk03000340 {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad03[5];
    u32 x08;
    u32 x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 pad14[0xC];
    u32 x20;
};

extern u8 gUnk_03000396;
extern s32 gUnk_030009C0;
extern struct Player *gUnk_03001BB0[];
extern u8 gUnk_03001BC8;
extern struct Obj07Anim gUnk_080B5F80[];
extern u8 gUnk_03000386;
extern struct Unk03000340 gUnk_03000340;
extern u32 gUnk_03001A1C;

void sub_0804B128(struct Player *);
void sub_0804B1E0(struct Player *);
void sub_0804A424(struct Player *);

void sub_0804ADB8(struct Player *obj, struct Player *p, u8 type, u8 slot, struct Obj07Desc *desc)
{
    struct Obj07Anim *e;

    gUnk_03000396 = 1;
    if (gUnk_030009C0 == 0xD || gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
        gUnk_03001BB0[gUnk_03001BC8] = obj;
        obj->x0A = gUnk_03001BC8;
        gUnk_03001BC8++;
    }
    obj->xA4 = (u32)sub_0804B128;
    obj->xA8 = (u32)sub_0804B1E0;
    p->x00 = type;
    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2)
        p->x04 = 0;
    else
        p->x04 = 7;
    p->x06 = 0x3A;
    e = &gUnk_080B5F80[p->x04];
    obj->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_03000386 = p->oam.paletteNum = desc->x06;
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
    gUnk_03000340.x00 = 0;
    gUnk_03000340.x01 = e->x16;
    gUnk_03000340.x02 = e->x17;
    if (gUnk_03001A1C & 0x8000000) {
        gUnk_03000340.x10 = 1;
        p->x40 = 1;
        p->oam.hFlip = 1;
    } else {
        gUnk_03000340.x10 = 0;
        p->x40 = 0;
        p->oam.hFlip = 0;
    }
    gUnk_03000340.x0C = 0;
    gUnk_03000340.x08 = 0;
    gUnk_03000340.x13 = 5;
    gUnk_03000340.x11 = 1;
    gUnk_03000340.x12 = 0;
    gUnk_03000340.x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2)
        obj->x99 = 0;
}
