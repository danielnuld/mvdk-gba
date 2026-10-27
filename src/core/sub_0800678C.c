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
    u32 i = p[1] >> 11;
    s32 y = i << 6;
    s32 x2 = p[2] >> 11;
    u16 *t = gUnk_0807820C->l0;

    if (x1 == x2)
        return 0;
    i = x1 + y;
    if ((u32)i > 0xFFF || (i = t[i] & 0x7f) != id)
        return 0;
    i = x2 + y;
    if ((u32)i > 0xFFF || (i = t[i] & 0x7f) != id)
        return 0;
    return 1;
}
