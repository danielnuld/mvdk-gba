#include "obj20.h"

/* an entry of the table at gUnk_08668D38 (0x38 bytes) */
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

struct Pal {
    u8 pad_00[6];
    u16 x06;
};

extern struct AnimEntry gUnk_08668D38[];

void sub_0806A0FC(struct Player *p);
void sub_0806C848(struct Player *p);
void sub_0804A424(struct Player *p);

void sub_08069F0C(struct Player *o, struct Player *s, u8 flag, u32 unused, struct Pal *t)
{
    struct AnimEntry *d;
    s32 a;
    u32 off;
    u32 *q;

    o->xA4 = (u32)sub_0806A0FC;
    o->xA8 = (u32)sub_0806C848;
    s->x00 = flag;
    a = gUnk_030006E4->x00->x04;
    if (a > 5)
        s->x04 = 0xE;
    else if (a <= 2)
        s->x04 = 0;
    else
        s->x04 = 0xC;
    s->x06 = 0x11;
    d = &gUnk_08668D38[s->x04];
    o->xA0 = (u32)d;
    s->oam = *d->x08;
    gUnk_030006E4->x12 = s->oam.paletteNum = t->x06;
    s->oam.x = s->x >> 8;
    s->oam.y = s->y >> 8;
    s->x0F = 0;
    s->x88 = d->x04;
    s->x94 = d->x0C;
    s->x8C = (u32)d->x08;
    q = &s->x84;
    off = d->x00 * 0x28 + 0x18;
    *q = (u32)gUnk_030006E4 + off;
    s->x03 = d->x15;
    s->x56 = d->x10;
    s->x58 = d->x14;
    s->x5A = d->x12;
    s->x0A = 0;
    gUnk_030006E4->x68 = 0;
    gUnk_030006E4->x69 = d->x16;
    gUnk_030006E4->x6A = d->x17;
    if (s->x04 == 0xC)
        gUnk_030006E4->x70 = 0x600000;
    else
        gUnk_030006E4->x70 = 0x700000;
    gUnk_030006E4->x74 = 0x8000;
    gUnk_030006E4->x7B = 2;
    gUnk_030006E4->x79 = 2;
    gUnk_030006E4->x7A = 2;
    gUnk_030006E4->x88 = 0;
    if (s->x04 == 0xC || (s->x04 == 0 && s->x > 0x7800)) {
        gUnk_030006E4->x78 = 0;
        s->x40 = 0;
        s->oam.hFlip = 0;
    } else {
        gUnk_030006E4->x78 = 1;
        s->x40 = 1;
        s->oam.hFlip = 1;
    }
    s->hitbox = s->x64;
    sub_0804A424(s);
    if (s->x04 == 0xC) {
        s->x5C = 0x600000;
    } else {
        s->x5C = 0x700000;
        if (s->x04 == 0xE)
            s->x = -s->x;
    }
    s->x60 = 0x8000;
}
