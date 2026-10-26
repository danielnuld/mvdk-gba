/* NONMATCHING: registers only. With (x >> 3) recomputed in the loop body (sy kept), loop.c hoists it and cse2 turns it into the ROM's mov ip copy at the loop head; left: the ip copy lands before movs r6, #0x1f (ROM: after) and sy lives in sl from its definition instead of an r3 copy at the loop head. Both shifts in the body: only the first gets hoisted (register threshold). sx/sy/pos[] forms and body orders tried. */
#include "global.h"

extern u8 *gUnk_08078210;
extern u32 gUnk_0807820C;
extern u8 gUnk_030008E8;

void sub_08006A6C(s32 x, s32 y)
{
    volatile s32 pos[2];
    s32 sx, sy;
    u8 *s;
    u32 tiles;
    u8 *p, *end;

    sx = x >> 3;
    pos[0] = sx;
    sy = y >> 3;
    pos[1] = sy;
    s = *(u8 **)(gUnk_08078210 + 0x308);
    tiles = 0x800C + gUnk_0807820C;
    p = s + (*(u16 *)(s + 0x1c) + 0x20);
    end = p + *(u16 *)(s + 0x18) * 8;

    for (; p < end; p += 8) {
        s32 ty = *(s16 *)(p + 6) + sy;
        s32 tx = *(s16 *)(p + 4) + (x >> 3);
        s32 a = ((((ty >> 5) << (gUnk_030008E8 + 5)) + (ty & 0x1f)) << 5);
        s32 b = ((tx >> 5) << 10) + (tx & 0x1f);
        *(u16 *)(tiles + (a + b) * 2) = *(u16 *)p;
    }
}
