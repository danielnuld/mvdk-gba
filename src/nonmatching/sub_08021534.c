/* NONMATCHING: the ROM loads the s8 global once with ldrb and sign-extends it (lsls/asrs) for the second test (== 1); agbcc folds that compare into a plain byte compare. */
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
    } else {
        if (*(s8 *)&gUnk_03000B80 != 1) {
            sub_080070E8(8, 1);
            return;
        }
        if ((gUnk_03000B90.x20 & 4) == 0 || sub_080148F0(gUnk_080788C8[gUnk_03000B90.x12 + 1]) != 0) {
            v = 8;
        } else {
            sub_080148A4(gUnk_080788C8[gUnk_03000B90.x12 + 1], 1);
            v = 0x20;
        }
    }
    sub_080070E8(v, 1);
}
