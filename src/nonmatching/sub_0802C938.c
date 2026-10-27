/* NONMATCHING: loop shape, hoisted 0 (r7) and &gUnk_03000DA0 (r6) now match (s32 i shifted in place, z and d set in the body). Left: the s16 index (i >> 16) is block-local, so local-alloc gives it r4 before global alloc places i; ROM has i in r4, index in r5 (and r/address temps in r1/r2 after the call). Tried round 9: do-while(0) on i (up to 3 levels), a separate t = i << 16 (gets r4 with do-while but i then lands in r2), (s16)i at one use, an &&label to split the block (deleted) */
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
    for (i = 0; (s16)i < gUnk_03000D88[gUnk_03000B90.x10];) {
        u32 z = 0;
        u8 r;
        struct Player **d = gUnk_03000DA0;
        i <<= 16;
        r = sub_08038DF4(0xFF, 0xAB, -1, (gUnk_03000D78[i >> 16].x >> 8) + 0xC, gUnk_030009E0 - 8, z);
        d[i >> 16] = &gPlayer[r];
        i = (u32)(i + 0x10000) >> 16;
    }
}
