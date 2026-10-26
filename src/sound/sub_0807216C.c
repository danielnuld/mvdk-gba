#include "snd.h"

s32 sub_0807216C(void)
{
    s32 i;
    s32 n;
    s32 cnt = gUnk_03001F10->count;
    struct SndV *v;

    n = 0;
    v = gUnk_03001F10->v;
    for (i = 0; i < cnt; i++, v++) {
        if (v->x00 & 3)
            n++;
    }
    return n;
}
