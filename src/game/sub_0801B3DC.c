#include "global.h"

struct Hdr {
    u8 pad0[8];
    u32 x8;
    u8 pad1[0x20];
    u16 x2C;
    u8 pad2[0x20];
    u32 x50[4];
    u32 x60;
};

extern u8 gUnk_030000A0[];
extern u32 gUnk_0300009C;

void sub_0801B430(void *, void *, u32, u32);

void sub_0801B3DC(struct Hdr *h, s32 flag, s32 slot)
{
    u32 *p;
    u8 *q;
    u32 n;

    gUnk_030000A0[slot] = gUnk_0300009C;
    if (h->x8 > 0x60 && h->x60 != 0) {
        p = (u32 *)((u8 *)h + h->x60);
        q = (u8 *)p + (*p + 4);
        n = 0x40;
        if (flag != 0)
            n = 0x20;
        sub_0801B430(q, p + 1, h->x50[slot] + h->x2C * 0x40, n);
    }
}
