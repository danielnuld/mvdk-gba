#include "snd.h"

struct SndEnt *sub_08034854(u32);
void CpuSet(void *, void *, u32);

#define E ((struct SndEnt *)((u8 *)gUnk_03001E50.tbl + gUnk_0300199C * 0x18 - 0x18))

struct Pt { s32 x, y; };

void sub_08071338(struct Pt p, u8 flag)
{
    u16 zero;

    if (gUnk_03001E50.tbl == 0) {
        gUnk_03001E50.tbl = sub_08034854(0xC0);
        zero = 0;
        CpuSet(&zero, gUnk_03001E50.tbl, 0x01000060);
        gUnk_03001E50.x88 = 0;
    }
    E->x08 = 1;
    if (flag)
        E->x0E = 1;
    else
        E->x0E = flag;
    E->x0A = p.x << 3;
    E->x0C = p.y << 3;
    E->x10 = 1;
}
