#include "global.h"

extern u16 gKeysHeld;
extern u16 gKeysPressed;
extern u16 gUnk_080788E0[];
extern u8 gUnk_03000065;

void sub_08071990(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

void sub_0801138C(void)
{
    u16 held = gKeysHeld;
    u16 v = held & 4;

    if (v != 0) {
        v = held & 0xFFFB;
        gKeysHeld = v;
        if (v == gUnk_080788E0[gUnk_03000065]) {
            gUnk_03000065++;
            if (gUnk_03000065 == 10)
                sub_08071990(0x14, 8, 0x10, 0x40, 0, 0x80, 0);
        } else if (gUnk_03000065 != 0 && v != 0 && v != gUnk_080788E0[gUnk_03000065 - 1]) {
            gUnk_03000065 = 0;
        }
        gKeysPressed = 0;
        gKeysHeld = 0;
    } else {
        gUnk_03000065 = v;
    }
}
