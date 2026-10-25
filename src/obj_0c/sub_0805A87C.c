#include "player.h"

/* an entry of the table at gUnk_08661EB8 (0x38 bytes) */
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

struct Unk458 {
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

struct Pal {
    u8 pad_00[6];
    u16 x06;
};

extern u16 gUnk_0300042C;
extern struct Player *gUnk_03001C78;
extern struct AnimEntry gUnk_08661EB8[];
extern u8 gUnk_03000480;
extern u8 gUnk_03000430;
extern struct Unk458 gUnk_03000458;
extern u8 gUnk_03000433;
extern u8 gUnk_03000436;
extern u8 gUnk_03000437;

void sub_0805AA50(struct Player *p);
void sub_0805B52C(struct Player *p);
void sub_0804A424(struct Player *p);

void sub_0805A87C(struct Player *o, struct Player *s, u8 flag, u32 unused, struct Pal *t)
{
    struct AnimEntry *d;
    struct Unk458 *u;
    u8 f;

    o->xA4 = (u32)sub_0805AA50;
    o->xA8 = (u32)sub_0805B52C;
    o->x99 = 1;
    s->x00 = flag;
    if (gUnk_0300042C != 0) {
        s->x04 = 9;
        gUnk_0300042C--;
    } else {
        switch ((s8)gUnk_03001C78->x34) {
        case 4:
            s->x04 = 6;
            break;
        case 3:
            s->x04 = 7;
            break;
        case 2:
            s->x04 = 8;
            break;
        case 1:
            s->x04 = 9;
            break;
        }
    }
    s->x06 = 0x12;
    d = &gUnk_08661EB8[s->x04];
    o->xA0 = (u32)d;
    s->oam = *d->x08;
    gUnk_03000480 = s->oam.paletteNum = t->x06;
    s->oam.x = s->x >> 8;
    s->oam.y = s->y >> 8;
    s->x0F = 0;
    s->x88 = d->x04;
    s->x94 = d->x0C;
    s->x8C = (u32)d->x08;
    s->x84 = d->x00;
    s->x03 = d->x15;
    s->x56 = d->x10;
    s->x58 = d->x14;
    s->x5A = d->x12;
    s->x0A = gUnk_03000430;
    gUnk_03000458.x00 = 0;
    gUnk_03000458.x01 = d->x16;
    gUnk_03000458.x02 = d->x17;
    f = gUnk_03000433;
    u = &gUnk_03000458;
    if (f != 0 && gUnk_03000436 != 4) {
        u->x10 = 0;
        s->x40 = 0;
        s->oam.hFlip = 0;
    } else {
        u->x10 = 1;
        s->x40 = 1;
        s->oam.hFlip = 1;
    }
    u->x08 = 0;
    u->x0C = 0x8000;
    u->x13 = 0;
    u->x11 = 0;
    *(u8 *)(s->x84 + 0x12) = u->x12 = 0;
    u->x20 = 0;
    s->hitbox = s->x64;
    sub_0804A424(s);
    s->x5C = 0x100000;
    s->x60 = 0x8000;
    gUnk_03000437++;
}
