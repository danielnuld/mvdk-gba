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
extern u8 gUnk_03000DD0;
extern u8 gUnk_030001D4;

u8 sub_0800F76C(u8 a, u8 b);
u8 sub_0800FCE4(u8 a, u8 b, u8 c);
void sub_0802FCDC(struct Ent *e, s32 a, s32 b, s32 c);

void sub_080302FC(void)
{
    s32 v = gUnk_03000DF8;
    s32 n;
    s32 i;
    struct Ent *e;
    u8 *dst;

    if (gUnk_03000BB4 == 0 && (u8)gUnk_03000B80 <= 1) {
        dst = &gUnk_030001D4;
        *dst = sub_0800F76C(gUnk_03000B80, gUnk_03000DD0);
        if (gUnk_03000B80 == 0) {
            v >>= 1;
            if (gUnk_03000B90.x20 & 2) v = 7;
        }
        n = gUnk_03000B80 == 0 ? 8 : 7;
        for (i = 0; i < n; i++) {
            e = &gUnk_030001D8[gUnk_030001D0];
            e->x3E = i;
            if (i == v) {
                sub_0802FCDC(e, 0x2D, -1, n);
            } else {
                if (i >= gUnk_030001D4) return;
                if (sub_0800FCE4(gUnk_03000B80, gUnk_03000DD0, i)) {
                    sub_0802FCDC(e, 0x29, -1, n);
                } else {
                    sub_0802FCDC(e, 0x2A, -1, n);
                }
            }
            gUnk_030001D0++;
        }
    }
}
