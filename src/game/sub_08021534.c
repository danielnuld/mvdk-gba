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
    } else if (({ /* empty asm: hides m's zero-extension from combine, keeping the sign extension */
                   asm("" : "=r"(m) : "0"(m)); (s8)m; }) == 1) {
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
