/* NONMATCHING: only i (x1 + y, x2 + y) lands in r0 instead of r1 (so the ldrh lands in r1); robust to s32/u32 types, index form (t[i], m->l0[i], integer base), an i local or not, a tile-value local. Flat early-return form fixes the return layout.
 * Round 7: .lreg: i is global (r0 by lowest free), the block-3 locals (ldrh HI value r1, and-result r0) come from local-alloc; (0x7f & t[i]), % 128, (u32)/(s32) casts, (u8)(...): no change; permuter outputs all worse or cheating. */
#include "global.h"

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
};

extern struct Map *gUnk_0807820C;

u32 sub_0800678C(s32 *p, u32 id)
{
    s32 x1 = p[0] >> 11;
    s32 y = (p[1] >> 11) << 6;
    s32 x2 = p[2] >> 11;
    u16 *t = gUnk_0807820C->l0;
    u32 i;

    if (x1 == x2)
        return 0;
    i = x1 + y;
    if ((u32)i > 0xFFF || (t[i] & 0x7f) != id)
        return 0;
    i = x2 + y;
    if ((u32)i > 0xFFF || (t[i] & 0x7f) != id)
        return 0;
    return 1;
}
