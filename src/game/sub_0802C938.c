#include "player.h"

struct Pos {
    s32 x;
    u8 pad[20];
};

struct Sel {
    u8 pad[0x10];
    s16 x10;
};

extern struct Sel gUnk_03000B90;
extern u8 *gUnk_03000D88;
extern struct Pos *gUnk_03000D78;
extern struct Player *gUnk_03000DA0[];
extern u16 gUnk_030009E0;

u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0802C938(void)
{
    s32 i;
    s32 j;
    for (i = 0; (s16)i < gUnk_03000D88[gUnk_03000B90.x10];) {
        u32 z = 0;
        u8 r;
        struct Player **d = gUnk_03000DA0;
        do { do { i <<= 16; } while (0); } while (0);
        j = i >> 16;
        r = sub_08038DF4(0xFF, 0xAB, -1, (gUnk_03000D78[j].x >> 8) + 0xC, gUnk_030009E0 - 8, z);
        { u32 t = r << 24; u32 q = t >> 24; asm("" :: "r"(t)); d[j] = &gPlayer[q]; };
        do { do { i = (u32)(i + 0x10000) >> 16; } while (0); } while (0);
    }
    asm("" :: "r"(j));
}
