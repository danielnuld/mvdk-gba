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
    for (i = 0; i < cnt - 1 && gUnk_0807CA94->x4C[i] != id; i++)
        ;
    do {
        s32 m = gUnk_0807CA94->x58[i];
        gUnk_0807CA94->x66 &= ~(1 << m);
    } while (0);
    for (j = i + 1; j < cnt; j++) {
        gUnk_0807CA94->x4C[j - 1] = gUnk_0807CA94->x4C[j];
        gUnk_0807CA94->x58[j - 1] = gUnk_0807CA94->x58[j];
    }
    gUnk_0807CA94->x64 &= ~(1 << id);
    gUnk_0807CA94->cnt--;
}
