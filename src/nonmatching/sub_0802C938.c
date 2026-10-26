/* NONMATCHING: i++ of the s16 loop counter keeps i extended in one register, the ROM keeps two (i<<16 and the sign-extended copy) */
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
    s16 i;

    for (i = 0; i < gUnk_03000D88[gUnk_03000B90.x10]; i++)
        gUnk_03000DA0[i] = &gPlayer[sub_08038DF4(0xFF, 0xAB, -1, (gUnk_03000D78[i].x >> 8) + 0xC, gUnk_030009E0 - 8, 0)];
}
