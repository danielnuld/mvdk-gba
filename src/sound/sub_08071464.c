#include "snd.h"

extern u16 gUnk_08669D6C[];

void sub_08071464(u8 idx, s32 v)
{
    struct SndEnt *e = (struct SndEnt *)((u8 *)gUnk_03001E50.tbl + idx * 0x18);

    if (e->x00 != v) {
        e->x00 = v;
        e->x14->x08 = gUnk_03001E50.ramp[v];
        e->x04 = gUnk_08669D6C[v];
    }
}
