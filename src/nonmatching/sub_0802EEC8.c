/* NONMATCHING: register allocation (id/g/cnt/i land in r5/r4/r6/r2 instead of r6/r5/r7/r4; i=0 shares the zero reg of the stores) */
#include "global.h"

struct Gd {
    s32 cnt;
    u16 h4[12];
    u32 x1C[12];
    u8 x4C[12];
    u8 x58[12];
    u16 x64;
    u16 x66;
};

extern struct Gd *gUnk_0807CA94;

void sub_0802EEC8(s32 id)
{
    s32 cnt = gUnk_0807CA94->cnt;
    s32 i, j;

    gUnk_0807CA94->h4[id] = 0;
    gUnk_0807CA94->x1C[id] = 0;
    for (i = 0; i < cnt - 1; i++) {
        if (gUnk_0807CA94->x4C[i] == id) break;
    }
    gUnk_0807CA94->x66 &= ~(1 << gUnk_0807CA94->x58[i]);
    for (j = i + 1; j < cnt; j++) {
        gUnk_0807CA94->x4C[j - 1] = gUnk_0807CA94->x4C[j];
        gUnk_0807CA94->x58[j - 1] = gUnk_0807CA94->x58[j];
    }
    gUnk_0807CA94->x64 &= ~(1 << id);
    gUnk_0807CA94->cnt--;
}
