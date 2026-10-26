/* NONMATCHING: ROM keeps lsls/asrs #0x18 before the cmp #1 (and lays out the else-arm call last); every u8/s8/s32 form folds it to cmp r1,#1. Also tried (agent11): extern s8 gUnk_03000B80, an inline s8/u8/s32 getter, reusing a as the mode variable, a single-case switch in the else (keeps the extend but reloads the byte) */
#include "global.h"

struct Cur {
    u8 pad0[0x12];
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern u8 gUnk_03000B80;
extern struct Cur gUnk_03000B90;
extern u32 gUnk_080788C8[];

void sub_0801488C(void);
u8 sub_080148F0(u32 bits);
void sub_080148A4(u32 bits, u8 set);
void sub_080070E8(u32 a, u32 b);

void sub_08026FE8(void)
{
    u32 a;

    sub_0801488C();
    if ((u8)(gUnk_03000B80 - 2) < 2) {
        a = 9;
    } else if ((s8)gUnk_03000B80 == 1) {
        if ((gUnk_03000B90.x20 & 4) && !sub_080148F0(gUnk_080788C8[gUnk_03000B90.x12 + 1])) {
            sub_080148A4(gUnk_080788C8[gUnk_03000B90.x12 + 1], 1);
            a = 0x20;
        } else {
            a = 8;
        }
    } else {
        sub_080070E8(8, 1);
        return;
    }
    sub_080070E8(a, 1);
}
