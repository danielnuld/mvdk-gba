/* NONMATCHING: ROM keeps i<<16 in r4 across the body and steps it by 0x10000 (lsrs for the u16 i, asrs for the signed compare), hoists the 0 stack argument into r7 and &gUnk_03000DA0 into r6 while reloading gPlayer; ours (s16 i or u16 i with (s16) casts) recomputes i+1 and hoists gPlayer instead. Callee prototype variants do not help. */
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
