#include "player.h"

extern u32 gUnk_03001A1C;

void sub_08039B64(u8 index);

void sub_08041234(struct Player *p)
{
    p->x5C &= ~0x2000000;
    if (p->x00 == 0) {
        if (gUnk_03001A1C & 1)
            gUnk_03001A1C |= 4;
        if (gUnk_03001A1C & 0x10)
            gUnk_03001A1C &= ~0x10;
    }
    sub_08039B64(p->x48);
    p->x48 = -1;
}
