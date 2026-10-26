#include "snd.h"

extern struct SndDef gUnk_08B3A4E0[];

void sub_08073914(void *, s32);

void sub_08071C6C(u32 id)
{
    struct SndDef *d = &gUnk_08B3A4E0[id];
    s32 i;

    for (i = 0; i < gUnk_03001F10->count; i++) {
        if (gUnk_03001F10->v[i].x10 != d) {
            gUnk_03001F10->v[i].x00 = 0;
            sub_08073914(PLAYER, i);
        }
    }
}
