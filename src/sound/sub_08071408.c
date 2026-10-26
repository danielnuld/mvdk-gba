#include "snd.h"

void sub_08071408(s32 a, s32 b)
{
    u32 *p;
    s32 i;

    gUnk_03001E50.x84 = b;
    p = gUnk_03001E50.ramp;
    i = 0x20;
    do {
        *p++ = a;
        a += b;
        i--;
    } while (i >= 0);
}
