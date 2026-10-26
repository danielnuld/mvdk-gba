#include "global.h"

struct Heap {
    u32 base;
    u32 cur;
    u32 end;
    u32 size;
    u32 mark[4];
};
extern struct Heap gUnk_03001750;
extern const char gUnk_08076D94[];
void sub_08037A04(const char *s);

u32 sub_08034854(u32 size)
{
    u32 p = gUnk_03001750.cur;

    gUnk_03001750.cur = p + ((size + 3) & ~3);
    if (gUnk_03001750.cur > gUnk_03001750.end)
        sub_08037A04(gUnk_08076D94);
    return p;
}
