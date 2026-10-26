/* NONMATCHING: the (x00 & 0xF0) test: ROM ands into the constant register (movs r0,#0xf0; ands r0,r1), ours into x's register */
#include "../sound/snd.h"

void sub_08073914(void *, s32);

void sub_08071E7C(u32 prio, u8 flag)
{
    u32 mask = 1;
    struct SndV *v = gUnk_03001F10->v;
    s32 n = gUnk_03001F10->count;
    u32 p = (prio << 28) >> 24;
    s32 i;

    if (!flag)
        mask = 5;
    for (i = 0; i < n; i++, v++) {
        if ((mask & v->x00) == mask && (v->x00 & 0xF0) == p) {
            v->x00 = 0;
            sub_08073914(PLAYER, i);
        }
    }
}
