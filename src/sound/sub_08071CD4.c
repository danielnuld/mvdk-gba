#include "snd.h"

void sub_08073914(void *, s32);

void sub_08071CD4(void)
{
    s32 i;

    for (i = 0; i < gUnk_03001F10->count; i++) {
        if (gUnk_03001F10->v[i].x00 & 4) {
            gUnk_03001F10->v[i].x00 = 0;
            sub_08073914(PLAYER, i);
        }
    }
}
