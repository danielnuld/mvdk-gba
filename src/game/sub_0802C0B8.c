#include "global.h"

struct Unk0D20 {
    u32 x00;
    u32 x04;
    u32 x08;
    u32 x0C;
    u16 x10;
    u16 x12;
};

extern struct Unk0D20 gUnk_03000D20;

void sub_0802C0B8(u32 *p)
{
    struct Unk0D20 *g = &gUnk_03000D20;

    if (p == 0 || (s32)p[0] >= 0 || (p[0] & 0x7FFFFFFF) <= 0x6C || p[0x6C / 4] == 0) {
        g->x10 = 0x400;
    } else {
        u8 *q = (u8 *)p + p[0x6C / 4];
        g->x08 = (u32)(q + 4);
        g->x0C = (u32)(q + 0x204);
        g->x10 = *(u16 *)q;
        g->x12 = *(u16 *)(q + 2);
    }
}
