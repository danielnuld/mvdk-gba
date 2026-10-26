#include "snd.h"

struct SndEnt *sub_08034854(u32);
void CpuSet(void *, void *, u32);

void sub_0807142C(void)
{
    volatile u16 zero;
    struct SndEnt *t = sub_08034854(0xC0);

    gUnk_03001E50.tbl = t;
    zero = 0;
    CpuSet((void *)&zero, t, 0x01000060);
    gUnk_03001E50.x88 = 0;
}
