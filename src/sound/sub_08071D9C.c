#include "snd.h"

void sub_08073914(void *, s32);

void sub_08071D9C(u32 h)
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
    if (v != 0) {
        s32 idx = v - gUnk_03001F10->v;
        v->x00 = 0;
        sub_08073914(PLAYER, idx);
    }
}
