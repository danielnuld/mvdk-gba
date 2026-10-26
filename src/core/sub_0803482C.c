#include "global.h"

struct Heap {
    u32 base;
    u32 cur;
    u32 end;
    u32 size;
    u32 mark[4];
};
extern struct Heap gUnk_03001750;

void sub_0803482C(u32 a, u32 b)
{
    s32 i;
    u32 *d;

    gUnk_03001750.base = a;
    gUnk_03001750.end = b;
    gUnk_03001750.size = b - a;
    gUnk_03001750.cur = a;
    d = gUnk_03001750.mark;
    for (i = 3; i >= 0; i--)
        *d++ = gUnk_03001750.base;
}
