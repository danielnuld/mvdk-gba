#include "global.h"

extern s32 gUnk_030009C4;
extern s32 gUnk_030009C8;
extern s32 gUnk_030009CC;
extern s8 gUnk_03000BB4;
extern s32 gUnk_03000024;
extern u16 gKeysPressed;
extern u16 gUnk_03001708;

void sub_080070E8(s32 a, s32 b)
{
    if (gUnk_030009C4 != 0x1f) {
        if (gUnk_03000BB4 != 0 && a == 8)
            a = 0x18;
        if (b == 0) {
            gUnk_030009C4 = a;
        } else {
            gUnk_030009CC = a;
            gUnk_030009C8 = gUnk_030009C4;
            gUnk_030009C4 = 0x1f;
        }
        gUnk_03000024 = 1;
        gKeysPressed = gUnk_03001708 = 0;
    }
}
