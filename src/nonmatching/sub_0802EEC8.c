/* NONMATCHING: the search loop is for (i = 0; i < cnt - 1 && x4C[i] != id; i++); (gives the ROM loop shape). With i reused as the second loop counter the first half matches; left: the second loop counter shares r4 with i (ROM: separate j in r3, adds r3,r4,#1) and &gUnk_0807CA94 gets r3/r5 copies instead of ip. A separate j instead makes i take the zero register r2 of the two stores */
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
    gUnk_0807CA94->x66 &= ~(1 << gUnk_0807CA94->x58[i]);
    for (i++; i < cnt; i++) {
        gUnk_0807CA94->x4C[i - 1] = gUnk_0807CA94->x4C[i];
        gUnk_0807CA94->x58[i - 1] = gUnk_0807CA94->x58[i];
    }
    gUnk_0807CA94->x64 &= ~(1 << id);
    gUnk_0807CA94->cnt--;
}
