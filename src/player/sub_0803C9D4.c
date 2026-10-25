#include "player.h"

struct Unk28 {
    u8 pad_00[0xB];
    u8 x0B;
    u8 pad_0C[0x10];
    u32 x1C;
    u8 pad_20[0x8];
};

struct Unk84 {
    u8 pad_00[0x24];
    struct Unk28 *x24;
};

extern u32 gUnk_03001958;
extern u32 gUnk_03001A1C;
extern u16 *gUnk_03001A54;
extern u8 gUnk_03001E40[];

void sub_080382EC(struct Player *, u8, u32, u32);
void sub_0803ED98(struct Player *, struct Unk28 *, s32);
void sub_08039B64(u8);

void sub_0803C9D4(struct Player *p)
{
    struct Unk28 *e = &((struct Unk84 *)p->x84)->x24[((u8 *)p)[0x3F]];

    sub_080382EC(gPlayer + p->x3D, e->x0B, e->x1C, p->x00 != 0);
    p->x0C &= 0xB1;
    sub_0803ED98(p, e, *(s16 *)((u8 *)p + 0x3A));
    if (e->x1C & 0x10) {
        u32 i = p->x3D;
        if (i == gUnk_03001958 && (gUnk_03001A1C & 1)) {
            gUnk_03001A1C &= ~7;
            gUnk_03001A54[i] = 0;
        }
        if (p->x00 == 0xBB)
            gUnk_03001E40[p->x48]--;
        sub_08039B64(p->x3D);
    }
}
