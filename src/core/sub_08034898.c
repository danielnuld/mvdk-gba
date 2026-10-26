#include "global.h"

struct Heap {
    u32 base;
    u32 cur;
    u32 end;
    u32 size;
    u32 mark[4];
};
extern struct Heap gUnk_03001750;

void sub_08034898(s32 i)
{
    if (i == -1)
        gUnk_03001750.cur = gUnk_03001750.base;
    else
        gUnk_03001750.cur = gUnk_03001750.mark[i];
}
