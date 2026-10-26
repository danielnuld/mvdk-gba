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

extern s8 gUnk_03000DF8;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern struct Cur gUnk_03000B90;
extern s32 gUnk_030001D0;
extern struct Ent *gUnk_030001D8;
extern struct Entry gUnk_0807D270[];
extern u8 gUnk_03000DD0;
extern u8 gUnk_030001D4;

u8 sub_0800FCE4(u8 a, u8 b, u8 c);
void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080300CC(s32 flag)
{
    s32 v = gUnk_03000DF8;
    s32 i;
    struct Ent *e;

    if (gUnk_03000BB4 != 0) return;
    if (gUnk_03000B80 == 0) {
        v >>= 1;
        if (gUnk_03000B90.x20 & 2) v = 7;
    }
    for (i = 0; i < gUnk_030001D0; i++) {
        e = &gUnk_030001D8[i];
        if (e->x14 == &gUnk_0807D270[0] || e->x14 == &gUnk_0807D270[1] || e->x14 == &gUnk_0807D270[2]) break;
    }
    if (i >= gUnk_030001D0) return;
    e = &gUnk_030001D8[i];
    if (sub_0800FCE4(gUnk_03000B80, gUnk_03000DD0, v) == 0) {
        if (flag) {
            if (e->x14 == &gUnk_0807D270[1] || v < gUnk_030001D4) {
                sub_0802FCDC(e, 0x2a, 0, -1);
            } else {
                sub_0802FCDC(e, 0x2e, 0, -1);
            }
        }
    } else if (flag) {
        if (e->x14 == &gUnk_0807D270[1] || e->x14 == &gUnk_0807D270[2]) {
            sub_08071990(0xe9, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0802FCDC(e, 0x2b, 0, -1);
        } else if (v < gUnk_030001D4) {
            sub_0802FCDC(e, 0x2f, 0, -1);
        } else {
            sub_0802FCDC(e, 0x2e, 0, -1);
        }
    } else {
        sub_0802FCDC(e, 0x2c, 0, -1);
    }
    e->oam.x = e->x28 >> 8;
    e->oam.y = e->x2C >> 8;
}
