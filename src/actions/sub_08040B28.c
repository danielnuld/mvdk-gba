#include "player.h"

struct Unk03000B90 {
    u8 pad_00[0x10];
    s16 x10;
    s16 x12;
    u8 pad_14[0xC];
    u32 x20;
};

extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03001BDC;

void sub_080559D0(s32, s32, u8);

void sub_08040B28(void)
{
    if (gUnk_03000B80 == 0) {
        if (gUnk_03000B90.x20 & 3)
            return;
        if (gUnk_03000B90.x20 & 8)
            return;
        sub_080559D0(gUnk_03000B90.x12, gUnk_03000B90.x10 * 2, gUnk_03001BDC);
        gUnk_03001BDC = 1;
    } else if ((u8)(gUnk_03000B80 - 4) > 1) {
        if (gUnk_03000B80 == 1) {
            if (!(gUnk_03000B90.x20 & 2))
                sub_080559D0(gUnk_03000B90.x12, gUnk_03000B90.x10 * 4 + 2, gUnk_03001BDC);
        } else if (gUnk_03000B80 == 2) {
            sub_080559D0(gUnk_03000B90.x12, gUnk_03000B90.x10 + 3, gUnk_03001BDC);
        } else if (gUnk_03000B80 == 3) {
            sub_080559D0(gUnk_03000B90.x12, gUnk_03000B90.x10 + 7, gUnk_03001BDC);
        } else {
            sub_080559D0(gUnk_03000B90.x12, gUnk_03000B90.x10, gUnk_03001BDC);
        }
        gUnk_03001BDC = 1;
    }
}
