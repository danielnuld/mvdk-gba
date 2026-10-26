#include "player.h"

struct Entry {
    u8 pad_00[0x0C];
    u8 x0C;
    u8 pad_0D[9];
    u16 x16;
    u8 pad_18[8];
    s16 *x20;
    s32 x24;
};

struct Row {
    u8 pad_00[3];
    u8 x03;
    u8 pad_04[32];
};

struct Tbl {
    u8 pad_00[0xC];
    struct Row *x0C;
};

struct Ent {
    struct Tbl *x00;
    u8 pad_04[6];
    s16 x0A;
    u8 pad_0C[8];
    struct Entry *x14;
    struct OamData oam;
    u32 x20;
    u32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
    s16 x38;
    s16 x3A;
    u8 pad_3C[8];
    u32 x44;
};

extern struct Ent *gUnk_030001DC;

void sub_080280CC(struct Ent *e, u32 a);
void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);

void sub_08030868(struct Ent *e, s32 i, s32 a)
{
    u32 ok = 1;
    struct Entry *d = e->x14;
    s32 y;

    if ((d->x16 & 0xF0) == 0) {
        sub_080280CC(e, d->x0C);
    }
    if (d->x16 & 0x2000) {
        if (gUnk_030001DC != 0) {
            if (gUnk_030001DC->x3A < gUnk_030001DC->x38) {
                ok = 0;
            }
        }
    }
    if (a != 0 || (d->x16 & 8)) {
        if (ok != 0) {
            if (e->x3A >= e->x38) {
                sub_0802FCDC(e, e->x44, 0, -1);
            } else {
                e->x3A++;
            }
            e->x28 += e->x30;
            if (d->x20 != 0) {
                e->x2C -= d->x20[e->x3A] >> d->x24;
            } else {
                e->x2C += e->x34;
            }
        }
    }
    if ((d->x16 & 0xF0) == 0 || (d->x16 & 0xF0) == 0x30) {
        e->oam.x = e->x28 >> 8;
        y = e->x2C >> 8;
        e->oam.y = y;
        if ((d->x16 & 4) == 0) {
            e->oam.y += e->x00->x0C[e->x0A].x03;
        }
    }
}
