#include "global.h"

extern u16 (*gUnk_03001F38)(u16, s32);

u32 sub_08074224(u16, s32, s32);

u32 sub_08074300(u16 a, s32 b, s32 c)
{
    u8 i;
    u32 r;

    for (i = 0; i <= 2; i++) {
        r = gUnk_03001F38(a, b);
        if (r != 0)
            continue;
        r = sub_08074224(a, b, c);
        if (r == 0)
            break;
    }
    return r;
}
