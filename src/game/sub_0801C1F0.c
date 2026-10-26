#include "global.h"

struct Unk90 {
    u32 *p;
    u8 pad4[0xC];
    s16 x10;
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern u8 gUnk_03000BBC;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000B58;
extern struct Unk90 gUnk_03000B90;
extern s8 gUnk_03000B74;

void sub_080149F8(u32);
s32 sub_080103C8(s32, s32, s32);
void sub_0800F6EC(s32, s32);
void sub_08004428(u32);
void sub_08010A3C(s32, s32);

void sub_0801C1F0(void)
{
    gUnk_03000BBC = 5;
    sub_080149F8(5);
    if (sub_080103C8(gUnk_03000B80, gUnk_03000B58, 0) == 0) {
        if (!(gUnk_03000B90.x20 & 1)) {
            if (gUnk_03000B80 == 0) {
                gUnk_03000B90.x10 = gUnk_03000B74 &= ~1;
            }
            sub_0800F6EC(gUnk_03000B90.x12, gUnk_03000B90.x10);
            sub_08004428(gUnk_03000B90.p[1]);
        }
        sub_08010A3C(gUnk_03000B90.x12, gUnk_03000B90.x10);
    }
}
