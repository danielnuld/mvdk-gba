/* NONMATCHING: ROM keeps i<<16 in r4 across the body and steps it by 0x10000, hoists the 0 stack argument (r7) and &gUnk_03000DA0 (r6) out of the loop and reloads gPlayer; this form (u16 i, a u32 z = 0 argument) gets the 0 in r7 but loads it before the entry test, hoists gPlayer instead of gUnk_03000DA0 and recomputes i+1. A `t = i << 16` temp gives the ROM increment but loses the rest. Round 7: literal 0 argument, s16 i, s16/s32 j block copies, i = j + 1, u8 r temp, the t = i << 16 form, a struct Player **d: all 50+ lines; the permuter only cheats */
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
    u16 i;
    u32 z = 0;
    for (i = 0; (s16)i < gUnk_03000D88[gUnk_03000B90.x10]; i++)
        gUnk_03000DA0[(s16)i] = &gPlayer[sub_08038DF4(0xFF, 0xAB, -1, (gUnk_03000D78[(s16)i].x >> 8) + 0xC, gUnk_030009E0 - 8, z)];
}
