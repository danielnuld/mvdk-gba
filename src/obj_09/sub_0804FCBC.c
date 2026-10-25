#include "player.h"

/* an animation entry (0x38 bytes, as sub_0804A644's table) */
struct AnimEntry {
    u32 x00;              /* action list -> x84 */
    u32 x04;              /* frames -> x88 */
    struct OamData *x08;  /* OAM template -> x8C, copied to oam */
    u32 x0C;              /* -> x94 */
    u16 x10;              /* -> x56 */
    u16 x12;              /* -> x5A */
    u8 x14;               /* -> x58 */
    u8 x15;               /* frame count -> x03 */
    u8 x16;
    u8 x17;
    u8 pad_18[0x20];
};

struct Desc {
    u8 pad_00[6];
    u16 x06;  /* palette */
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

extern u8 gUnk_030003AC;
extern struct Player *gUnk_03001960;
extern struct Player *gUnk_03001BD4;
extern struct Player *gUnk_03001964;
extern struct AnimEntry gUnk_080B77F4[];
extern u8 gUnk_030003AD;
extern struct Unk03001C50 gUnk_03001C50;
extern u32 gUnk_03001A1C;

void sub_08050164(struct Player *);
void sub_08050200(struct Player *);
void sub_0804A424(struct Player *p);
void sub_0804FB18(void);

void sub_0804FCBC(struct Player *o, struct Player *p, u8 type, u8 slot, struct Desc *desc)
{
    struct AnimEntry *e;

    gUnk_030003AC = 0;
    gUnk_03001960 = gUnk_03001BD4 = p;
    o->xA4 = (u32)sub_08050164;
    o->xA8 = (u32)sub_08050200;
    p->x00 = type;
    p->x04 = 0;
    p->x06 = 0x3E;
    e = &gUnk_080B77F4[p->x04];
    o->xA0 = (u32)e;
    p->oam = *e->x08;
    gUnk_030003AD = p->oam.paletteNum = desc->x06;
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
    gUnk_03001C50.x00 = 0;
    gUnk_03001C50.x01 = e->x16;
    gUnk_03001C50.x02 = e->x17;
    if (gUnk_03001A1C & 0x8000000) {
        gUnk_03001C50.x10 = 1;
        p->x40 = 1;
        p->oam.hFlip = 0;
    } else {
        gUnk_03001C50.x10 = 0;
        p->x40 = 0;
        p->oam.hFlip = 1;
    }
    gUnk_03001C50.x0C = 0;
    gUnk_03001C50.x08 = 0;
    gUnk_03001C50.x13 = 5;
    gUnk_03001C50.x11 = 1;
    gUnk_03001C50.x12 = 0;
    gUnk_03001C50.x20 = 0;
    p->hitbox = p->x64;
    sub_0804A424(p);
    if (p->x40 == 0)
        gUnk_03001964->x = p->x + 0xC00;
    else
        gUnk_03001964->x = p->x - 0xC00;
    gUnk_03001964->y = p->y;
    sub_0804FB18();
}
