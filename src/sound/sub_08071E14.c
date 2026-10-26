#include "snd.h"

extern struct SndDef gUnk_08B3A4E0[];

void sub_08073914(void *, s32);

void sub_08071E14(u32 id)
{
    u32 one = 1;
    struct SndDef *d = &gUnk_08B3A4E0[id];
    struct SndV *v = gUnk_03001F10->v;
    s32 n = gUnk_03001F10->count;
    s32 i;

    for (i = 0; i < n; i++, v++) {
        if ((v->x00 & one) == one && v->x10 == d) {
            v->x00 = 0;
            sub_08073914(PLAYER, i);
        }
    }
}
