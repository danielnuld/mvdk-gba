#include "snd.h"

s32 sub_08071D28(u32 h, u32 a, u32 b)
{
    s32 n = gUnk_03001F10->count;
    struct SndV *v = gUnk_03001F10->v;
    s32 i;

    for (i = 0; i < n; i++, v++) {
        if ((v->x00 & 3) && v->x04 == h)
            goto found;
    }
    v = 0;
found:
    if (v == 0)
        return -1;
    if (!(gUnk_03001F10->flags & 0x10)) {
        a = 0x40;
        b = 0;
    }
    v->x01 = a;
    v->x02 = b;
    return h;
}
