#include "player.h"

struct Entry {
    u8 pad[0x16];
    u16 x16;
    u8 pad_18[0x10];
};

struct Ent {
    u32 x00;
    u8 pad04[4];
    u16 x08;
    u16 x0A;
    u8 pad0C[2];
    u16 x0E;
    u8 pad10[4];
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
    s16 x3C;
    s16 x3E;
    s16 x40;
    s16 x42;
    u32 x44;
};

extern s8 gUnk_03000DDC;
extern s32 gUnk_030001D0;
extern struct Ent *gUnk_030001D8;
extern struct OamData gUnk_03000EA0[];
extern u16 gUnk_030009D8;

void sub_0800A2B8(s32 x, s32 y, u16 *a, u16 *b, u16 *c);
void sub_0800A4B4(s32 x, s32 y, u16 *a, u16 *b, u16 *c, s32 f);
void sub_0803095C(struct Ent *e, u16 *a, u16 *b, u16 *c);
void sub_08009878(void);

void sub_08030C84(u16 *a, u16 *b, u16 *c)
{
    s32 v = gUnk_03000DDC;
    s32 i;
    s32 t;
    struct Ent *e;
    struct Entry *d;
    struct OamData *o;

    for (i = 0; i < gUnk_030001D0; i++) {
        e = &gUnk_030001D8[i];
        d = e->x14;
        t = d->x16 & 0xF0;
        if ((d->x16 & 0x1000) == 0) {
            switch (t) {
            case 0x10:
                sub_0800A2B8(e->x28 >> 8, e->x2C >> 8, a, b, c);
                break;
            case 0x20:
                sub_0800A4B4(e->x28 >> 8, e->x2C >> 8, a, b, c, 1);
                break;
            case 0:
            default:
                o = &gUnk_03000EA0[*a];
                sub_0803095C(e, a, b, c);
                if ((d->x16 & 0x200) && (e->x0E & 2)) {
                    if ((gUnk_030009D8 & 0xF) <= 3) {
                        o->paletteNum = 8;
                    } else {
                        o->paletteNum = 6;
                    }
                }
                break;
            }
        }
    }
    if (v) {
        sub_08009878();
    }
}
