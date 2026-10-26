#include "global.h"

extern u32 gUnk_03000008[];

u8 sub_08006DC0(void)
{
    u8 r = 0;
    if (gUnk_03000008[5] == 0)
        r = 1;
    return r;
}
