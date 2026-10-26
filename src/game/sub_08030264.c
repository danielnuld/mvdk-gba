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

struct Cur {
    u8 pad[0x20];
    u32 x20;
};

extern struct Cur gUnk_03000B90;
extern s8 gUnk_03000BB4;
extern u8 gUnk_03000B80;
extern u8 gUnk_03001A30[];
extern s32 gUnk_030001D0;
extern struct Ent *gUnk_030001D8;

void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);

void sub_08030264(void)
{
    s32 i;
    struct Ent *e;

    if ((gUnk_03000B90.x20 & 3) == 0 && gUnk_03000BB4 == 0 && (u8)(gUnk_03000B80 - 2) > 1) {
        for (i = 0; i <= 2; i++) {
            if (gUnk_03001A30[i] == 0) {
                return;
            }
        }
        e = &gUnk_030001D8[gUnk_030001D0];
        sub_0802FCDC(e, 0x30, -1, 0);
        e->oam.x = e->x28 >> 8;
        e->oam.y = e->x2C >> 8;
        gUnk_030001D0++;
    }
}
