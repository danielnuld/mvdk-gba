#include "global.h"

extern u32 gUnk_03000124;

void sub_080740C0(u16, u32, u32, u32);

void sub_0802A430(u32 a, u32 b, u32 c)
{
    if (gUnk_03000124 != 0)
        sub_080740C0(a, 0, b, c);
}
