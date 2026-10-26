#include "snd.h"

static inline struct SndV *find(s32 h)
{
    struct SndV *v;
    s32 cnt = gUnk_03001F10->count;
    s32 i;

    v = gUnk_03001F10->v;
    for (i = 0; i < cnt; i++, v++) {
        if ((v->x00 & 3) && v->x04 == h)
            return v;
    }
    return 0;
}

u8 sub_080721A8(s32 h)
{
    struct SndV *v = find(h);
    u8 r = 0;

    if (v == 0)
        r = 1;
    return r;
}
