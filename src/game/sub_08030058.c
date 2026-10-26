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

extern struct Ent *gUnk_030001D8;
extern s32 gUnk_030001D0;
extern struct Entry gUnk_0807CB68[];

void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);

void sub_08030058(s32 id)
{
    struct Ent *e = &gUnk_030001D8[gUnk_030001D0];

    e->x3E = 0;
    e->x34 = 0;
    e->x30 = 0;
    e->x38 = 0;
    e->x3A = 0;
    e->x44 = id;
    e->x14 = &gUnk_0807CB68[id];
    e->oam.hFlip = 1;
    e->oam.x = e->x28 >> 8;
    e->oam.y = e->x2C >> 8;
    sub_0802FCDC(e, 0x1F, -1, 0);
    gUnk_030001D0++;
}
