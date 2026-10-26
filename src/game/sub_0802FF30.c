#include "player.h"

struct Entry {
    u8 pad[0x28];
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

extern s8 gUnk_03000B80;
extern u8 gUnk_03001BC8;
extern s32 gUnk_030001CC;
extern s32 gUnk_030001E0;
extern s32 gUnk_030001D0;
extern u8 gUnk_03001A30[];
extern struct Ent *gUnk_030001D8;

void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);

void sub_0802FF30(void)
{
    s32 kind = 0x35;
    s32 i;

    if (gUnk_03000B80 == 1 && gUnk_03001BC8 == 6) kind = 0x15;
    gUnk_030001CC = 0;
    for (i = 0; i < 3; i++) {
        if (gUnk_03001A30[i]) gUnk_030001CC++;
    }
    if (gUnk_030001CC == 3) gUnk_030001CC = 1;
    else gUnk_030001CC = 0;
    gUnk_030001E0 = gUnk_030001D0;
    for (i = 0; i < gUnk_03001BC8; i++) {
        struct Ent *e = &gUnk_030001D8[i + gUnk_030001E0];

        if (kind == 0x15) {
            e->x3E = i;
            e->x42 = 1000;
            if (i == 5) e->x42 = 5000;
        } else {
            e->x3E = gUnk_03001BC8 - 1 - i;
        }
        sub_0802FCDC(e, kind, -1, gUnk_03001BC8);
        if (kind == 0x15) e->x38 += i * 0x14;
        e->oam.x = e->x28 >> 8;
        e->oam.y = e->x2C >> 8;
    }
    gUnk_030001D0 += gUnk_03001BC8;
}
