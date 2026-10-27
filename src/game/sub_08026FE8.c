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
    sub_0801488C();
    if ((u8)(gUnk_03000B80 - 2) < 2) {
        sub_080070E8(9, 1);
    } else {
        if ((s8)gUnk_03000B80 == 1) {
            if ((gUnk_03000B90.x20 & 4) && !sub_080148F0(gUnk_080788C8[gUnk_03000B90.x12 + 1])) {
                sub_080148A4(gUnk_080788C8[gUnk_03000B90.x12 + 1], 1);
                sub_080070E8(0x20, 1);
            } else {
                sub_080070E8(8, 1);
            }
        } else {
            sub_080070E8(8, 1);
        }
    }
}
