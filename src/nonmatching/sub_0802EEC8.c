/* NONMATCHING: register allocation: i takes the zero reg r2 of the two stores (ROM: separate movs r4,#0, &gUnk in ip, cnt r7, id r6). Reusing i as the second loop's counter (for (i++; i < cnt; i++)) gives i r4 and the ROM's first half, but then the second loop uses r4 not a separate r3 and &gUnk gets r5 not ip */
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
