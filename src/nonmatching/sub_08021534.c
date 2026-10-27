/* NONMATCHING: only one register: the ROM sign-extends the byte (r1) into r0 (lsls r0,r1; asrs r0,r0; cmp r0,#1); ours asrs r1,r0 (the result is m itself). Round 8: the tail order (v = 8 falling into the shared call, the default call last) comes from goto dflt; the sign extension survives only with m = (s8)m (m set twice, so combine has no nonzero_bits for it); a separate result local (v = (s8)m, k = (s8)m, s32/u8/u32 m, a parameter m, m live at entry, a switch, (s32)(m << 24) forms, statement-expression do/while(0)) folds back to cmp r1,#1 because m has a single zero_extend set. Earlier: s8 global with ||, switch, s32/s8/u8 locals, (s32) casts, inline compares with s32/s8 parameters */
#include "global.h"

struct Unk90 {
    u8 pad0[0x12];
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern u8 gUnk_03000B80;
extern struct Unk90 gUnk_03000B90;
extern u32 gUnk_080788C8[];

void sub_0801488C(void);
u8 sub_080148F0(u32 a);
void sub_080148A4(u32 a, u32 b);
void sub_080070E8(u32 a, u32 b);

void sub_08021534(void)
{
    u32 v;
    u32 m;

    sub_0801488C();
    m = gUnk_03000B80;
    if ((u8)(m - 2) <= 1) {
        v = 9;
    } else if ((m = (s8)m) == 1) {
        if ((gUnk_03000B90.x20 & 4) && sub_080148F0(gUnk_080788C8[gUnk_03000B90.x12 + 1]) == 0) {
            sub_080148A4(gUnk_080788C8[gUnk_03000B90.x12 + 1], 1);
            v = 0x20;
        } else {
            v = 8;
        }
    } else {
        goto dflt;
    }
    sub_080070E8(v, 1);
    return;
dflt:
    sub_080070E8(8, 1);
}
