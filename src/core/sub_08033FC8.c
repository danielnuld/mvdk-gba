#include "global.h"

extern u16 gKeysHeld;
extern u16 gKeysPressed;
extern u16 gUnk_03001708;
extern u8 gUnk_030012B0[16];

void sub_08033FC8(void)
{
    s32 i;
    gKeysHeld = 0xFFFF;
    gKeysPressed = 0;
    gUnk_03001708 = 0;
    for (i = 0; i < 16; i++)
        gUnk_030012B0[i] = 20;
}
