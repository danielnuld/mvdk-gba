#include "global.h"

struct Heap {
    u32 base;
    u32 cur;
    u32 end;
    u32 size;
    u32 mark[4];
};
extern struct Heap gUnk_03001750;

void sub_08034884(s32 i)
{
    gUnk_03001750.mark[i] = gUnk_03001750.cur;
}
