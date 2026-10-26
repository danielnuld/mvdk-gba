#include "global.h"

struct Cnt {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[6];
};

extern struct Cnt *gUnk_03000DD8;

s32 sub_0802FC88(void)
{
    s32 r = 0;

    if (gUnk_03000DD8->x4 >= gUnk_03000DD8->x8) r = 1;
    return r;
}
