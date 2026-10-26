#include "global.h"

extern u16 (*gUnk_03001F38)(u16, s32);

u32 sub_0807418C(u16, s32);

u32 sub_080742BC(u16 a, s32 b)
{
    u8 i;
    u32 r;

    for (i = 0; i <= 2; i++) {
        r = gUnk_03001F38(a, b);
        if (r != 0)
            continue;
        r = sub_0807418C(a, b);
        if (r == 0)
            break;
    }
    return r;
}
