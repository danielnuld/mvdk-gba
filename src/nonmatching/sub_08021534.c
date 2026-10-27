/* NONMATCHING: only the s8 test: the ROM keeps the ldrb'd value and sign-extends it (lsls/asrs) before cmp #1; combine folds ours to a plain cmp r1, #1 (the upper bits are known zero). Layout fixed by the else-if chain and the inner test written positively (v = 8 in the else). Tried: s8 global with ||, switch, s32/s8/u8 locals, (s32) casts, inline compares with s32/s8 parameters: all fold or reload with ldrsb.. Round 7: the sign extension survives only when the byte pseudo is set twice (m = g; ... (m = (s8)m) == 1), but then lands in r1 not r0 (10 lines); reusing v for the byte (nonzero bits still <= 0xFF) folds */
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

    sub_0801488C();
    if ((u8)(gUnk_03000B80 - 2) <= 1) {
        v = 9;
    } else if ((s8)gUnk_03000B80 == 1) {
        if ((gUnk_03000B90.x20 & 4) && sub_080148F0(gUnk_080788C8[gUnk_03000B90.x12 + 1]) == 0) {
            sub_080148A4(gUnk_080788C8[gUnk_03000B90.x12 + 1], 1);
            v = 0x20;
        } else {
            v = 8;
        }
    } else {
        sub_080070E8(8, 1);
        return;
    }
    sub_080070E8(v, 1);
}
